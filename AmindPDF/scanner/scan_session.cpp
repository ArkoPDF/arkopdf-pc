#include "pch.h"
#include "scan_session.h"

#include "scan_twain.h"
#include "../PDSDK/include/ipdf_optimizer.h"

#include <thread>
#include <algorithm>
#include <chrono>

namespace scan {






DetectTask::DetectTask(std::shared_ptr<UiNotifier> notify, const CString& preferred)
{
	m_notify = notify;
	m_preferred = preferred;
	m_cancel = false;
}

std::shared_ptr<DetectTask> DetectTask::Start(std::shared_ptr<UiNotifier> notify, const CString& preferred)
{
	std::shared_ptr<DetectTask> self(new DetectTask(notify, preferred));
	std::thread([self]() { self->Run(); }).detach();
	return self;
}

void DetectTask::Cancel()
{
	m_cancel = true;
}

void DetectTask::Run()
{
	DeviceCaps caps;
	CString csErr;

	TwainSession tw;
	if (!tw.Load(csErr))
	{
		caps.status = DETECT_TWAIN_MISSING;
		caps.error = csErr;
	}
	else if (!tw.OpenDsm(csErr))
	{
		caps.status = DETECT_OPEN_FAILED;
		caps.error = csErr;
	}
	else
	{
		std::vector<CString> names;
		if (!tw.EnumerateSources(names, csErr))
		{
			caps.status = DETECT_OPEN_FAILED;
			caps.error = csErr;
		}
		else if (names.empty())
		{
			caps.status = DETECT_NO_SOURCE;
			caps.error = csErr;
		}
		else
		{
			caps.devices = names;
			CString csSel = m_preferred;
			bool exists = false;
			for (size_t i = 0; i < names.size(); ++i)
			{
				if (names[i].CompareNoCase(csSel) == 0) { exists = true; break; }
			}
			if (!exists) csSel = names[0];

			
			
			caps.selected = csSel;
			caps.status = DETECT_OK;
			caps.uiControllable = true;
			caps.colors.push_back(COLOR_RGB);
			caps.colors.push_back(COLOR_GRAY);
			caps.colors.push_back(COLOR_BW);
			{
				int defs[] = { 75, 100, 150, 200, 300, 400, 600 };
				for (int di = 0; di < 7; ++di) caps.dpis.push_back(defs[di]);
			}
			caps.papers.push_back(PAPER_A4);
			caps.papers.push_back(PAPER_LETTER);
			caps.papers.push_back(PAPER_LEGAL);
			caps.papers.push_back(PAPER_A5);
			ScanEvent found;
			found.type = ScanEvent::EV_DETECT_FOUND;
			found.caps = caps;
			m_notify->Post(found);

			if (!tw.OpenSource(csSel, csErr))
			{
				caps.status = DETECT_OPEN_FAILED;
				caps.error = csErr;
				caps.selected = csSel;
			}
			else
			{
				DeviceCaps read;
				tw.ReadCaps(read);
				read.devices = names;
				read.selected = csSel;
				read.status = DETECT_OK;
				read.error.Empty();
				caps = read;
				tw.CloseSource();
			}
		}
		tw.CloseDsm();
	}

	if (m_cancel) return;

	ScanEvent e;
	e.type = ScanEvent::EV_DETECT_DONE;
	e.caps = caps;
	m_notify->Post(e);
}





ScanSession::ScanSession(std::shared_ptr<UiNotifier> notify, const Settings& settings,
	const CString& tempDir, const std::vector<Page>& existingPages)
{
	m_notify = notify;
	m_settings = settings;
	m_tempDir = tempDir;
	m_pages = existingPages;
	m_cancel = false;
	m_hCancel = ::CreateEvent(NULL, TRUE, FALSE, NULL);
	m_moreDecision = 0;
	m_moreKeep = true;
}

ScanSession::~ScanSession()
{
	if (m_hCancel)
	{
		::CloseHandle(m_hCancel);
		m_hCancel = NULL;
	}
}

std::shared_ptr<ScanSession> ScanSession::Start(std::shared_ptr<UiNotifier> notify,
	const Settings& settings, const CString& tempDir, const std::vector<Page>& existingPages)
{
	std::shared_ptr<ScanSession> self(new ScanSession(notify, settings, tempDir, existingPages));
	std::thread([self]() { self->Run(); }).detach();
	return self;
}

void ScanSession::Cancel()
{
	m_cancel = true;
	if (m_hCancel) ::SetEvent(m_hCancel);
	{
		std::lock_guard<std::mutex> lk(m_moreMtx);
	}
	m_moreCv.notify_all();
}

void ScanSession::ContinueMore(bool keepSettings)
{
	{
		std::lock_guard<std::mutex> lk(m_moreMtx);
		m_moreDecision = 1;
		m_moreKeep = keepSettings;
	}
	m_moreCv.notify_all();
}

void ScanSession::FinishMore()
{
	{
		std::lock_guard<std::mutex> lk(m_moreMtx);
		m_moreDecision = 2;
	}
	m_moreCv.notify_all();
}

int ScanSession::WaitMore(bool& keepSettings)
{
	std::unique_lock<std::mutex> lk(m_moreMtx);
	while (m_moreDecision == 0 && !m_cancel)
	{
		m_moreCv.wait_for(lk, std::chrono::milliseconds(100));
		if (!m_notify->IsAlive())
			m_cancel = true;
	}
	if (m_cancel && m_moreDecision == 0)
		return 3;
	int d = m_moreDecision;
	m_moreDecision = 0;
	keepSettings = m_moreKeep;
	return d;
}

void ScanSession::Run()
{
	CString csErr;
	int errorCode = SCAN_ERR_NONE;
	CString csErrorText;
	bool batchEnd = false;

	int pageNo = (int)m_pages.size() + 1;


	while (!m_cancel && m_notify->IsAlive())
	{
		TwainSession tw;
		tw.SetExternalCancel(m_hCancel);

		if (!tw.OpenDsm(csErr))
		{
			errorCode = tw.LastError();
			if (errorCode == SCAN_ERR_NONE) errorCode = SCAN_ERR_TWAIN_MISSING;
			csErrorText = csErr;
			break;
		}
		if (!tw.OpenSource(m_settings.device, csErr))
		{
			errorCode = tw.LastError();
			if (errorCode == SCAN_ERR_NONE) errorCode = SCAN_ERR_OPEN;
			csErrorText = csErr;
			tw.CloseDsm();
			break;
		}

		bool forcedUi = false;
		if (!tw.Configure(m_settings, m_settings.useDriverUI, forcedUi, csErr))
		{
			errorCode = tw.LastError();
			if (errorCode == SCAN_ERR_NONE) errorCode = SCAN_ERR_TRANSFER;
			csErrorText = csErr;
			tw.CloseDsm();
			break;
		}

		bool showUI = m_settings.useDriverUI || forcedUi;
		batchEnd = false;
		if (!tw.Enable(showUI, csErr))
		{
			int err = tw.LastError();
			if ((err == SCAN_ERR_NOPAPER || err == SCAN_ERR_PAPERJAM) && !m_pages.empty())
			{
				batchEnd = true;	
			}
			else
			{
				errorCode = err;
				if (errorCode == SCAN_ERR_NONE) errorCode = SCAN_ERR_GENERIC;
				csErrorText = csErr;
				tw.CloseDsm();
				break;
			}
		}

		while (!batchEnd && !m_cancel && m_notify->IsAlive())
		{
			bool xferReady = false;
			bool closeReq = false;
			bool cancelled = false;
			if (!tw.Pump(100, xferReady, closeReq, cancelled))
				continue;

			if (cancelled || m_cancel)
				break;
			if (closeReq)
			{
				batchEnd = true;
				break;
			}
			if (!xferReady)
				continue;

			ScanEvent begin;
			begin.type = ScanEvent::EV_PAGE_BEGIN;
			begin.pageIndex = pageNo;
			m_notify->Post(begin);

			Page page;
			if (!tw.TransferPage(m_settings, m_tempDir, pageNo, page, csErr))
			{
				errorCode = tw.LastError();
				if (errorCode == SCAN_ERR_NONE) errorCode = SCAN_ERR_TRANSFER;
				csErrorText = csErr;
				break;
			}

			int pending = tw.EndXfer();
			m_pages.push_back(page);

			ScanEvent done;
			done.type = ScanEvent::EV_PAGE_DONE;
			done.page = page;
			done.pageIndex = pageNo;
			m_notify->Post(done);

			++pageNo;

			if (pending <= 0)
			{
				if (pending < 0)
				{
					errorCode = SCAN_ERR_TRANSFER;
					csErrorText = L"Cannot finish the page transfer.";
				}
				batchEnd = true;
				break;
			}
		}

		tw.Disable();
		tw.CloseSource();
		tw.CloseDsm();

		if (errorCode != SCAN_ERR_NONE) break;
		if (m_cancel || !m_notify->IsAlive()) break;
		if (!batchEnd) continue;	

		if (!m_settings.promptMore)
			break;

		if (m_pages.empty())
			break;

		ScanEvent more;
		more.type = ScanEvent::EV_BATCH_DONE;
		more.pageIndex = (int)m_pages.size();
		more.pages = m_pages;
		m_notify->Post(more);

		bool keepSettings = true;
		int decision = WaitMore(keepSettings);
		if (decision == 3) { m_cancel = true; break; }
		if (decision == 2) break;

		if (!keepSettings)
		{
			m_settings.color = COLOR_RGB;
			m_settings.dpi = 300;
			m_settings.paper = PAPER_A4;
			m_settings.customWmm = 210;
			m_settings.customHmm = 297;
			m_settings.quality = QUALITY_STD;
			m_settings.duplex = false;
		}
		
	}

	int status = SCAN_OK;
	if (m_cancel)
		status = m_pages.empty() ? SCAN_NO_PAGES : SCAN_CANCELLED;
	else if (errorCode != SCAN_ERR_NONE)
		status = SCAN_FAILED;
	else if (m_pages.empty())
		status = SCAN_NO_PAGES;

	ScanEvent finalEvent;
	finalEvent.type = ScanEvent::EV_SCAN_DONE;
	finalEvent.status = status;
	finalEvent.error = errorCode;
	finalEvent.text = csErrorText;
	finalEvent.pages = m_pages;
	m_notify->Post(finalEvent);
}





namespace {

struct BuildProgressCtx
{
	std::shared_ptr<UiNotifier> notify;
	HANDLE cancel;
};

int BuildProgressThunk(void* pUser, int percent, int* pCancel)
{
	BuildProgressCtx* ctx = (BuildProgressCtx*)pUser;
	if (ctx == NULL) return 0;
	if (ctx->cancel && ::WaitForSingleObject(ctx->cancel, 0) == WAIT_OBJECT_0)
	{
		if (pCancel) *pCancel = 1;
		return 1;
	}
	ScanEvent e;
	e.type = ScanEvent::EV_BUILD_PROGRESS;
	e.stage = 1;
	e.percent = 70 + percent * 25 / 100;
	ctx->notify->Post(e);
	return 0;
}

} 

BuildTask::BuildTask(std::shared_ptr<UiNotifier> notify, const std::vector<Page>& pages)
{
	m_notify = notify;
	m_pages = pages;
	m_hCancel = ::CreateEvent(NULL, TRUE, FALSE, NULL);
	m_status = BUILD_CANCELLED;
	m_pDoc = NULL;
}

BuildTask::~BuildTask()
{
	if (m_pDoc)
	{
		PDSDK_ReleaseDocument(m_pDoc);
		m_pDoc = NULL;
	}
	if (m_hCancel)
	{
		::CloseHandle(m_hCancel);
		m_hCancel = NULL;
	}
}

std::shared_ptr<BuildTask> BuildTask::Start(std::shared_ptr<UiNotifier> notify,
	const std::vector<Page>& pages)
{
	std::shared_ptr<BuildTask> self(new BuildTask(notify, pages));
	std::thread([self]() { self->Run(); }).detach();
	return self;
}

void BuildTask::Cancel()
{
	if (m_hCancel) ::SetEvent(m_hCancel);
}

IPDF_Document* BuildTask::TakeDocument()
{
	std::lock_guard<std::mutex> lk(m_docMtx);
	IPDF_Document* p = m_pDoc;
	m_pDoc = NULL;
	return p;
}

void BuildTask::Run()
{
	if (m_pages.empty())
	{
		m_status = BUILD_FAIL_NO_PAGES;
		ScanEvent e; e.type = ScanEvent::EV_BUILD_DONE; e.status = m_status;
		m_notify->Post(e);
		return;
	}

	bool anyBw = false;
	for (size_t i = 0; i < m_pages.size(); ++i)
	{
		if (m_pages[i].bw) { anyBw = true; break; }
	}

	int mergeEnd = anyBw ? 70 : 95;
	bool cancelled = false;
	bool failed = false;
	IPDF_Document* pDoc = NULL;

	IPDF_Combinner* pComb = PDSDK_NewPDFCombinner();
	if (NULL == pComb)
		failed = true;

	if (pComb)
	{
		for (size_t i = 0; i < m_pages.size(); ++i)
		{
			if (m_hCancel && ::WaitForSingleObject(m_hCancel, 0) == WAIT_OBJECT_0)
			{
				cancelled = true;
				break;
			}
			const Page& page = m_pages[i];
			pComb->SetDeviceDPI(page.dpi, page.dpi);
			if (0 != pComb->StartCombin((LPCWSTR)page.path, NULL, NULL))
			{
				failed = true;
				break;
			}

			ScanEvent e;
			e.type = ScanEvent::EV_BUILD_PROGRESS;
			e.stage = 0;
			e.percent = (int)((long long)mergeEnd * (i + 1) / m_pages.size());
			m_notify->Post(e);
		}

		if (!cancelled && !failed)
		{
			if (1 != pComb->EndCombin(0))
				failed = true;
			else
				pDoc = pComb->TakeDestDoc();
			if (NULL == pDoc)
				failed = true;
		}
		pComb->Release();
	}

	if (cancelled)
	{
		if (pDoc) PDSDK_ReleaseDocument(pDoc);
		m_status = BUILD_CANCELLED;
		ScanEvent e; e.type = ScanEvent::EV_BUILD_DONE; e.status = m_status;
		m_notify->Post(e);
		return;
	}
	if (failed || NULL == pDoc)
	{
		if (pDoc) PDSDK_ReleaseDocument(pDoc);
		m_status = BUILD_FAIL_MERGE;
		ScanEvent e; e.type = ScanEvent::EV_BUILD_DONE; e.status = m_status;
		m_notify->Post(e);
		return;
	}

	if (anyBw)
	{
		ScanEvent e; e.type = ScanEvent::EV_BUILD_PROGRESS; e.stage = 1; e.percent = 70;
		m_notify->Post(e);

		IPDF_Optimizer* pOpt = PDSDK_NewOptimizer();
		if (NULL == pOpt)
		{
			PDSDK_ReleaseDocument(pDoc);
			m_status = BUILD_FAIL_OPTIMIZE;
			ScanEvent d; d.type = ScanEvent::EV_BUILD_DONE; d.status = m_status;
			m_notify->Post(d);
			return;
		}

		PDSDK_OptimizeOptions options;
		memset(&options, 0, sizeof(options));
		options.image.compressionType = PDSDK_IMG_COMPRESS_RETAIN;
		options.image.monoCompressionType = PDSDK_IMG_COMPRESS_CCITT4;
		options.image.quality = 0;
		
		
		options.image.bMustReduceSize = 0;

		BuildProgressCtx ctx;
		ctx.notify = m_notify;
		ctx.cancel = m_hCancel;
		PDSDK_OptimizeProgress progress;
		progress.pUserData = &ctx;
		progress.OnProgress = &BuildProgressThunk;

		PDSDK_OptimizeAudit audit;
		memset(&audit, 0, sizeof(audit));
		int r = pOpt->Optimize(pDoc, &options, &audit, &progress);
		pOpt->Release();

		if (r == -1)
		{
			PDSDK_ReleaseDocument(pDoc);
			m_status = BUILD_CANCELLED;
			ScanEvent d; d.type = ScanEvent::EV_BUILD_DONE; d.status = m_status;
			m_notify->Post(d);
			return;
		}
		if (r != 0)
		{
			PDSDK_ReleaseDocument(pDoc);
			m_status = BUILD_FAIL_OPTIMIZE;
			ScanEvent d; d.type = ScanEvent::EV_BUILD_DONE; d.status = m_status;
			m_notify->Post(d);
			return;
		}
	}

	{
		ScanEvent e; e.type = ScanEvent::EV_BUILD_PROGRESS; e.stage = 2; e.percent = 100;
		m_notify->Post(e);
	}

	{
		std::lock_guard<std::mutex> lk(m_docMtx);
		m_pDoc = pDoc;
	}
	m_status = BUILD_OK;

	ScanEvent done;
	done.type = ScanEvent::EV_BUILD_DONE;
	done.status = m_status;
	m_notify->Post(done);
}

} 
