#include "pch.h"
#include "compare_ui.h"
#include "compare_engine.h"

#include "../AmdEdtLoginDlg.h"
#include "../MainFrm.h"
#include "../Amd_Language.h"
#include "../SkinMgr/SkinMgr.h"
#include "../Utilities.h"
#ifdef ARK_PROVIDER_OFFICIAL
#include "../ai-api.h"
#endif
#include "../ExternalModule/json/include/json/json.h"

#include <gdiplus.h>
#include <cmath>
#include <cwctype>
#include <mutex>
#include <string>
#include <vector>

using namespace Gdiplus;

namespace {

const COLORREF kColorDel = RGB(0xE5, 0x39, 0x35);   
const COLORREF kColorAdd = RGB(0x43, 0xA0, 0x47);   
const COLORREF kColorMod = RGB(0xFB, 0x8C, 0x00);   

#define kPanelBg (CSkinMgr::Get()->m_clrNavViewBg.ToCOLORREF())
#define kAccent  (CSkinMgr::Get()->m_clrAccent.ToCOLORREF())

#define WM_CMP_AI_DONE WM_COMPARE_AI_DONE

CString CmpStr(UINT id)
{
	return CAmdEdt_LanguageMgr::LoadString("AmindPDF", id);
}

CString W(const std::wstring& s)
{
	return CString(s.c_str());
}

COLORREF ColorForType(int type)
{
	if (type == compare::DIFF_DELETED) return kColorDel;
	if (type == compare::DIFF_ADDED) return kColorAdd;
	return kColorMod;
}

void SkinSecondaryBtn(CAmdEdt_LoginButton& btn)
{
	CSkinMgr* p = CSkinMgr::Get();
	if (NULL == p) return;
	btn.SetBgClr(p->m_clrDlgBg);
	btn.SetColors(p->m_clrDlgBg, p->m_clrDlgBg, p->m_clrDlgBg);
	btn.SetBorderColors(p->m_clrDlgEditBorder, p->m_clrDlgEditBorderHov, p->m_clrDlgEditBorder);
	btn.SetTextColors(p->m_clrText36, p->m_clrText36, p->m_clrText129);
}

std::string ToUtf8(const CString& s)
{
	int n = WideCharToMultiByte(CP_UTF8, 0, s, -1, NULL, 0, NULL, NULL);
	if (n <= 1) return std::string();
	std::string out((size_t)n - 1, '\0');
	WideCharToMultiByte(CP_UTF8, 0, s, -1, &out[0], n, NULL, NULL);
	return out;
}

CString FromUtf8(const std::string& s)
{
	if (s.empty()) return CString();
	int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), NULL, 0);
	CString out;
	if (n <= 0) return out;
	wchar_t* buf = out.GetBuffer(n + 1);
	MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), buf, n);
	buf[n] = 0;
	out.ReleaseBuffer(n);
	return out;
}

CString ErrorText(compare::CompareError err)
{
	switch (err) {
	case compare::CMP_ERR_INPUT: return CmpStr(IDS_CMP_ERR_INPUT);
	case compare::CMP_ERR_OLD_MISSING: return CmpStr(IDS_CMP_ERR_OLD_MISSING);
	case compare::CMP_ERR_OLD_FORMAT: return CmpStr(IDS_CMP_ERR_OLD_FORMAT);
	case compare::CMP_ERR_OLD_PASSWORD: return CmpStr(IDS_CMP_ERR_OLD_PASSWORD);
	case compare::CMP_ERR_OLD_OTHER: return CmpStr(IDS_CMP_ERR_OLD_OTHER);
	case compare::CMP_ERR_NEW_MISSING: return CmpStr(IDS_CMP_ERR_NEW_MISSING);
	case compare::CMP_ERR_NEW_FORMAT: return CmpStr(IDS_CMP_ERR_NEW_FORMAT);
	case compare::CMP_ERR_NEW_PASSWORD: return CmpStr(IDS_CMP_ERR_NEW_PASSWORD);
	case compare::CMP_ERR_NEW_OTHER: return CmpStr(IDS_CMP_ERR_NEW_OTHER);
	default: return CString();
	}
}



#ifdef ARK_PROVIDER_OFFICIAL

struct AiUnit {
	int page = 0;
	int part = 0;
	std::wstring oldText;
	std::wstring newText;
};

struct AiJob {
	HWND hWnd = NULL;
	volatile LONG cancel = 0;
	volatile LONG detached = 0;   
	std::vector<AiUnit> units;
	compare::AiCompareResult result;
};



static AiJob* volatile g_pAiJob = NULL;
static std::mutex g_aiJobMutex;

const int kAiMaxPages = 40;      






const int kAiChunkChars = 1500;  
const int kAiPromptLimit = 4000; 
const int kAiMaxUnits = 80;      


static void SplitTextChunks(const std::wstring& text, std::vector<std::wstring>* out)
{
	out->clear();
	if (text.empty()) {
		out->push_back(std::wstring());
		return;
	}
	std::wstring cur;
	size_t pos = 0;
	while (pos <= text.size()) {
		size_t nl = text.find(L'\n', pos);
		const size_t end = (nl == std::wstring::npos) ? text.size() : nl;
		std::wstring line = text.substr(pos, end - pos);
		
		while (line.size() > (size_t)kAiChunkChars) {
			if (!cur.empty()) { out->push_back(cur); cur.clear(); }
			out->push_back(line.substr(0, (size_t)kAiChunkChars));
			line = line.substr((size_t)kAiChunkChars);
		}
		if (!cur.empty() && cur.size() + line.size() + 1 > (size_t)kAiChunkChars) {
			out->push_back(cur);
			cur.clear();
		}
		if (!line.empty()) {
			if (!cur.empty()) cur += L'\n';
			cur += line;
		}
		if (nl == std::wstring::npos) break;
		pos = nl + 1;
	}
	if (!cur.empty()) out->push_back(cur);
	if (out->empty()) out->push_back(std::wstring());
}

void ParseAiJson(const CString& csRaw, int pageIndex, compare::AiCompareResult* out)
{
	CString cs = csRaw;
	int a = cs.Find(L'{');
	int b = cs.ReverseFind(L'}');
	if (a < 0 || b <= a) return;
	cs = cs.Mid(a, b - a + 1);

	Json::Reader reader;
	Json::Value root;
	if (!reader.parse(ToUtf8(cs), root) || !root.isObject()) return;

	if (root.isMember("summary") && root["summary"].isString()) {
		CString s = FromUtf8(root["summary"].asString());
		s.Trim();
		if (!s.IsEmpty()) {
			if (!out->summary.IsEmpty()) out->summary += L"\r\n";
			if (pageIndex >= 0) {
				CString csPage;
				csPage.Format(CmpStr(IDS_CMP_PAGE_FMT), pageIndex + 1);
				out->summary += csPage + L": ";
			}
			out->summary += s;
		}
	}

	if (root.isMember("changes") && root["changes"].isArray()) {
		const Json::Value& arr = root["changes"];
		for (Json::ArrayIndex i = 0; i < arr.size(); ++i) {
			const Json::Value& c = arr[i];
			if (!c.isObject()) continue;
			compare::AiChange ch;
			ch.type = FromUtf8(c.get("type", "").asString());
			ch.category = FromUtf8(c.get("category", "").asString());
			ch.oldText = FromUtf8(c.get("oldText", "").asString());
			ch.newText = FromUtf8(c.get("newText", "").asString());
			ch.summary = FromUtf8(c.get("summary", "").asString());
			ch.risk = FromUtf8(c.get("risk", "").asString());
			ch.pageIndex = pageIndex;
			if (ch.summary.IsEmpty() && ch.oldText.IsEmpty() && ch.newText.IsEmpty()) continue;
			out->changes.push_back(ch);
		}
	}

	if (root.isMember("risks") && root["risks"].isArray()) {
		const Json::Value& arr = root["risks"];
		for (Json::ArrayIndex i = 0; i < arr.size(); ++i) {
			if (!arr[i].isString()) continue;
			CString r = FromUtf8(arr[i].asString());
			r.Trim();
			if (!r.IsEmpty()) out->risks.push_back(r);
		}
	}
}

UINT AFX_CDECL AiThreadProc(LPVOID param)
{
	AiJob* job = (AiJob*)param;
	compare::AiCompareResult* res = &job->result;
	const int total = (int)job->units.size();

	CAmdAiApi api;
	AmdAiInitFromApp(api);
	if (!api.IsConfigured()) {
		res->ok = false;
		res->error = CmpStr(IDS_CMP_AI_NO_KEY);
	}
	else {
		BOOL any = FALSE;
		for (int i = 0; i < total; ++i) {
			if (InterlockedCompareExchange(&job->cancel, 0, 0) != 0) {
				res->cancelled = true;
				break;
			}
			const AiUnit& u = job->units[i];
			if (u.oldText.empty() && u.newText.empty()) {
				::PostMessage(job->hWnd, WM_COMPARE_AI_PROGRESS, (WPARAM)(i + 1), (LPARAM)total);
				continue;
			}

			CString csOldT(u.oldText.c_str());
			CString csNewT(u.newText.c_str());
			auto buildPrompt = [&]() {
				CString p;
				p.Format(
					L"You are a rigorous document comparison expert. Compare the OLD and NEW fragment below "
					L"(page %d, part %d of a document pair).\n"
					L"Return ONLY a JSON object (no markdown fences) with this schema:\n"
					L"{\"summary\":\"...\",\"changes\":[{\"type\":\"modified|added|deleted|rewritten|same\","
					L"\"category\":\"number|clause|text|format|other\",\"oldText\":\"...\",\"newText\":\"...\","
					L"\"summary\":\"...\",\"risk\":\"...\"}],\"risks\":[\"...\"]}\n"
					L"Rules: quote oldText/newText verbatim from the inputs; ignore pure whitespace or punctuation-only "
					L"differences; if nothing meaningful changed, return an empty changes array and an empty summary. "
					L"Write summary and risks in the same language as the document text.\n\nOLD:\n%s\n\nNEW:\n%s",
					u.page + 1, u.part + 1, (LPCTSTR)csOldT, (LPCTSTR)csNewT);
				return p;
			};
			CString csPrompt = buildPrompt();
			
			
			
			while (csPrompt.GetLength() > kAiPromptLimit
				&& (csOldT.GetLength() + csNewT.GetLength()) > 0) {
				csOldT = csOldT.Left(csOldT.GetLength() * 3 / 4);
				csNewT = csNewT.Left(csNewT.GetLength() * 3 / 4);
				csPrompt = buildPrompt();
			}

			AmdAiReply reply;
			CString csErr;
			int nErr = 0;
			if (!api.Chat(csPrompt, NULL, reply, csErr, &nErr)) {
				if (InterlockedCompareExchange(&job->cancel, 0, 0) != 0) {
					res->cancelled = true;
					break;
				}
				res->ok = FALSE;
				res->error = csErr.IsEmpty() ? CmpStr(IDS_CMP_AI_FAILED) : csErr;
				break;
			}
			if (InterlockedCompareExchange(&job->cancel, 0, 0) != 0) {
				res->cancelled = true;
				break;
			}
			ParseAiJson(reply.csContent, u.page, res);
			any = TRUE;
			::PostMessage(job->hWnd, WM_COMPARE_AI_PROGRESS, (WPARAM)(i + 1), (LPARAM)total);
		}
		if (!res->cancelled && res->error.IsEmpty()) {
			res->ok = TRUE;
			if (!any && res->summary.IsEmpty()) res->summary = CmpStr(IDS_CMP_NO_DIFF);
		}
	}

	
	
	
	{
		std::lock_guard<std::mutex> lk(g_aiJobMutex);
		if (g_pAiJob == job) {
			g_pAiJob = NULL;
		}
		if (InterlockedCompareExchange(&job->detached, 0, 0) == 0) {
			compare::AiCompareResult* pRes = new compare::AiCompareResult();
			*pRes = job->result;
			if (!::PostMessage(job->hWnd, WM_CMP_AI_DONE, 0, (LPARAM)pRes)) {
				delete pRes;
			}
		}
	}
	delete job;
	return 0;
}

#endif

} 

namespace compare {

bool StartAiCompare(HWND hNotify, const CString& oldPath, const CString& newPath)
{
#ifdef ARK_PROVIDER_OFFICIAL
	AiJob* job = new AiJob();
	job->hWnd = hNotify;

#ifdef _DEBUG
	
	CString csFake;
	if (csFake.GetEnvironmentVariable(L"ARKOPDF_COMPARE_AI_FAKE") && csFake == L"1") {
		job->result.ok = true;
		job->result.summary = L"测试摘要：共 2 处变化。";
		compare::AiChange c1;
		c1.type = L"modified";
		c1.category = L"文字";
		c1.oldText = L"original content number 10.11";
		c1.newText = L"changed content number 10.11";
		c1.summary = L"第 10 行内容修改";
		c1.pageIndex = 0;
		job->result.changes.push_back(c1);
		compare::AiChange c2;
		c2.type = L"added";
		c2.category = L"条款";
		c2.newText = L"全新增加的条款";
		c2.summary = L"新增条款（用于验证只跳页不高亮）";
		c2.pageIndex = 0;
		job->result.changes.push_back(c2);
		job->result.risks.push_back(L"付款期限变化（测试）");
		compare::AiCompareResult* pRes = new compare::AiCompareResult();
		*pRes = job->result;
		delete job;
		::PostMessage(hNotify, WM_CMP_AI_DONE, 0, (LPARAM)pRes);
		return true;
	}
#endif

	IPDF_Document* oldDoc = PDSDK_NewDocument();
	IPDF_Document* newDoc = PDSDK_NewDocument();
	int nPages = 0;
	if (oldDoc && newDoc && oldDoc->Open(oldPath) == PDF_OPEN_ERROR_SUCCESS
		&& newDoc->Open(newPath) == PDF_OPEN_ERROR_SUCCESS) {
		nPages = (std::max)(oldDoc->GetPageCount(), newDoc->GetPageCount());
		if (nPages > kAiMaxPages) nPages = kAiMaxPages;   
		for (int i = 0; i < nPages && (int)job->units.size() < kAiMaxUnits; ++i) {
			std::wstring oldT, newT;
			ExtractPageText(oldDoc, i, &oldT);
			ExtractPageText(newDoc, i, &newT);

			
			std::vector<std::wstring> oldParts, newParts;
			SplitTextChunks(oldT, &oldParts);
			SplitTextChunks(newT, &newParts);
			const size_t nParts = (std::max)(oldParts.size(), newParts.size());
			for (size_t k = 0; k < nParts && (int)job->units.size() < kAiMaxUnits; ++k) {
				AiUnit u;
				u.page = i;
				u.part = (int)k;
				if (k < oldParts.size()) u.oldText = oldParts[k];
				if (k < newParts.size()) u.newText = newParts[k];
				if (u.oldText.empty() && u.newText.empty()) continue;
				job->units.push_back(u);
			}
		}
	}
	if (oldDoc) PDSDK_ReleaseDocument(oldDoc);
	if (newDoc) PDSDK_ReleaseDocument(newDoc);

	if (job->units.empty()) {
		delete job;
		return false;
	}
	g_pAiJob = job;
	
	
	::PostMessage(job->hWnd, WM_COMPARE_AI_PROGRESS, 0, (LPARAM)job->units.size());
	CWinThread* pThread = AfxBeginThread(AiThreadProc, job);
	if (!pThread) {
		g_pAiJob = NULL;
		delete job;
		return false;
	}
	return true;
#else
	return false;
#endif
}

void CancelAiCompare(HWND hNotify)
{
#ifdef ARK_PROVIDER_OFFICIAL
	std::lock_guard<std::mutex> lk(g_aiJobMutex);
	AiJob* job = g_pAiJob;
	if (job && job->hWnd == hNotify) {
		InterlockedExchange(&job->cancel, 1);
		InterlockedExchange(&job->detached, 1);
		g_pAiJob = NULL;
	}
#else
	UNREFERENCED_PARAMETER(hNotify);
#endif
}

bool TakeAiCompareResult(LPARAM lParam, AiCompareResult* out)
{
#ifdef ARK_PROVIDER_OFFICIAL
	AiCompareResult* pRes = (AiCompareResult*)lParam;
	if (!pRes) return false;
	if (out) *out = *pRes;
	delete pRes;
	return true;
#else
	return false;
#endif
}


static std::wstring NormMatchText(const CString& cs)
{
	std::wstring out;
	out.reserve((size_t)cs.GetLength());
	for (int i = 0; i < cs.GetLength(); ++i) {
		wchar_t ch = cs[i];
		if (iswspace(ch)) continue;
		out.push_back((wchar_t)towlower(ch));
	}
	return out;
}

static int AiTypeOf(const CString& t)
{
	if (t.CompareNoCase(L"deleted") == 0) return compare::DIFF_DELETED;
	if (t.CompareNoCase(L"added") == 0) return compare::DIFF_ADDED;
	return compare::DIFF_MODIFIED;
}

void MatchAiChangesToRegions(std::vector<AiChange>& changes,
	const std::vector<compare::PageDiff>& pages)
{
	auto tryPage = [](const AiChange& ch, const compare::PageDiff& pd) -> int {
		const std::wstring o = NormMatchText(ch.oldText);
		const std::wstring n = NormMatchText(ch.newText);
		const int wantType = AiTypeOf(ch.type);
		int best = -1;
		size_t bestScore = 0;
		for (size_t i = 0; i < pd.regions.size(); ++i) {
			const compare::DiffRegion& r = pd.regions[i];
			const std::wstring rt = NormMatchText(CString(r.text.c_str()));
			if (rt.empty()) continue;
			size_t score = 0;
			if (!o.empty() && (rt.find(o) != std::wstring::npos || o.find(rt) != std::wstring::npos))
				score = (std::min)(o.size(), rt.size());
			if (!n.empty() && (rt.find(n) != std::wstring::npos || n.find(rt) != std::wstring::npos))
				score = (std::max)(score, (std::min)(n.size(), rt.size()));
			if (score == 0) continue;
			score += (r.type == wantType) ? 8 : 0;
			if (score > bestScore) {
				bestScore = score;
				best = (int)i;
			}
		}
		return bestScore >= 2 ? best : -1;
	};

	for (AiChange& ch : changes) {
		ch.region = -1;
		if (ch.pageIndex >= 0) {
			for (const compare::PageDiff& pd : pages) {
				if (pd.pageIndex != ch.pageIndex) continue;
				ch.region = tryPage(ch, pd);
				break;
			}
		}
		if (ch.region < 0) {
			
			for (const compare::PageDiff& pd : pages) {
				const int r = tryPage(ch, pd);
				if (r >= 0) {
					ch.pageIndex = pd.pageIndex;
					ch.region = r;
					break;
				}
			}
		}
	}
}

} 



BEGIN_MESSAGE_MAP(CCompareCanvas, CStatic)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_MOUSEWHEEL()
	ON_WM_SIZE()
END_MESSAGE_MAP()

CCompareCanvas::CCompareCanvas() {}
CCompareCanvas::~CCompareCanvas() { ReleaseBitmaps(); ReleaseDocs(); }

void CCompareCanvas::SetData(const CString& oldPath, const CString& newPath,
	const std::vector<compare::PageDiff>* pages, const compare::CompareOptions& opt)
{
	ReleaseBitmaps();
	ReleaseDocs();
	m_csOldPath = oldPath;
	m_csNewPath = newPath;
	m_pPages = pages;
	m_opt = opt;
	m_nPage = 0;
	m_nScrollY = 0;
	Invalidate();
}

void CCompareCanvas::SetViewMode(int mode)
{
	if (m_nView == mode) return;
	m_nView = mode;
	m_nScrollY = 0;
	ReleaseBitmaps();
	Invalidate();
}

void CCompareCanvas::SetFilter(int filter)
{
	m_nFilter = filter;
	Invalidate();
}

void CCompareCanvas::SetRevisions(const std::vector<compare::PageRevision>* revs)
{
	m_pRevisions = revs;
	Invalidate();
}

void CCompareCanvas::GotoRegion(int pageIndex)
{
	if (pageIndex < 0) return;
	m_nPage = pageIndex;
	m_nScrollY = 0;
	ReleaseBitmaps();
	Invalidate();
}

void CCompareCanvas::FocusRegion(int pageIndex, int region)
{
	m_nFocusPage = pageIndex;
	m_nFocusRegion = region;
	if (pageIndex != m_nPage) GotoRegion(pageIndex);
	else Invalidate();
}

void CCompareCanvas::EnsureDocs()
{
	if (!m_pOldDoc && !m_csOldPath.IsEmpty()) {
		m_pOldDoc = PDSDK_NewDocument();
		if (m_pOldDoc && m_pOldDoc->Open(m_csOldPath) != PDF_OPEN_ERROR_SUCCESS) {
			PDSDK_ReleaseDocument(m_pOldDoc);
			m_pOldDoc = NULL;
		}
	}
	if (!m_pNewDoc && !m_csNewPath.IsEmpty()) {
		m_pNewDoc = PDSDK_NewDocument();
		if (m_pNewDoc && m_pNewDoc->Open(m_csNewPath) != PDF_OPEN_ERROR_SUCCESS) {
			PDSDK_ReleaseDocument(m_pNewDoc);
			m_pNewDoc = NULL;
		}
	}
}

void CCompareCanvas::ReleaseDocs()
{
	if (m_pOldDoc) { PDSDK_ReleaseDocument(m_pOldDoc); m_pOldDoc = NULL; }
	if (m_pNewDoc) { PDSDK_ReleaseDocument(m_pNewDoc); m_pNewDoc = NULL; }
}

void CCompareCanvas::ReleaseBitmaps()
{
	if (m_pOldBmp) { m_pOldBmp->Release(); m_pOldBmp = NULL; }
	if (m_pNewBmp) { m_pNewBmp->Release(); m_pNewBmp = NULL; }
	m_nBmpPage = -1;
	m_nBmpView = -1;
	m_nBmpW = 0;
	m_nBmpH = 0;
}

int CCompareCanvas::PageCount() const
{
	int n = 0;
	if (m_pOldDoc) n = (std::max)(n, m_pOldDoc->GetPageCount());
	if (m_pNewDoc) n = (std::max)(n, m_pNewDoc->GetPageCount());
	if (m_pPages && (int)m_pPages->size() > n) n = (int)m_pPages->size();
	return n;
}

const compare::PageDiff* CCompareCanvas::PageDiffAt(int page) const
{
	if (!m_pPages) return NULL;
	for (const compare::PageDiff& pd : *m_pPages) {
		if (pd.pageIndex == page) return &pd;
	}
	return NULL;
}

static IPDF_DIBitmap* RenderPageBitmap(IPDF_Document* doc, int page, int targetW)
{
	if (!doc || targetW <= 0) return NULL;
	IPDF_Page* p = doc->GetPage(page);
	if (!p) return NULL;
	if (!p->IsParsed()) p->ParseContent();
	const float pw = p->GetWidth();
	const float ph = p->GetHeight();
	if (pw <= 0.f || ph <= 0.f) {
		p->Release();
		return NULL;
	}
	const int w = targetW;
	const int h = (int)(ph / pw * targetW + 0.5f);
	IPDF_Matrix* m = PDSDK_NewMatrix();
	p->GetDisplayMatrix(m, 0, 0, w, h, 0);
	IPDF_DIBitmap* bmp = PDSDK_NewDIBitmap(DIB_ARGB, w, h);
	if (bmp) {
		bmp->Clear(COLOR_ARGB_MAKE(0, 255, 255, 255));
		IPDF_RenderContext* rc = PDSDK_NewRenderContext();
		RENDER_OPTION opt = { 0 };
		opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
		opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
		opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
		opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
		rc->Create(p, m);
		rc->Render(bmp, m, &opt);
		rc->Release();
	}
	m->Release();
	p->Release();
	return bmp;
}

static void BlitDib(CDC& dc, IPDF_DIBitmap* bmp, int x, int y)
{
	if (!bmp) return;
	const int w = bmp->GetWidth();
	const int h = bmp->GetHeight();
	if (w <= 0 || h <= 0) return;
	CDC mem;
	mem.CreateCompatibleDC(&dc);
	CBitmap cb;
	cb.CreateCompatibleBitmap(&dc, w, h);
	CBitmap* pOld = mem.SelectObject(&cb);
	mem.FillSolidRect(0, 0, w, h, RGB(255, 255, 255));
	IPDF_WindowsDevice* dev = PDSDK_CreateWindowsDevice();
	if (dev) {
		dev->Attach(mem.GetSafeHdc());
		dev->SetDIBits(bmp, 0, 0);
		dev->Release();
	}
	dc.BitBlt(x, y, w, h, &mem, 0, 0, SRCCOPY);
	mem.SelectObject(pOld);
}

BOOL CCompareCanvas::RectFromPdf(const compare::DiffRegion& r, const CRect& pane,
	float scale, float pageH, CRect* out) const
{
	const int x1 = pane.left + (int)(r.left * scale);
	const int x2 = pane.left + (int)(r.right * scale + 0.5f);
	const int y1 = pane.top + (int)((pageH - r.top) * scale);
	const int y2 = pane.top + (int)((pageH - r.bottom) * scale + 0.5f);
	out->SetRect(x1, y1, (std::max)(x2, x1 + 2), (std::max)(y2, y1 + 2));
	return TRUE;
}

void CCompareCanvas::DrawOverlays(CDC& dc, int page, const CRect& pane, float scale,
	float pageH, int dropDoc)
{
	const compare::PageDiff* pd = PageDiffAt(page);
	Graphics g(dc.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeNone);

	if (pd) {
		int idx = 0;
		int badgeNo = 0;
		for (const compare::DiffRegion& r : pd->regions) {
			const int i = idx++;
			if (m_nFilter == 1 && r.type != compare::DIFF_DELETED) continue;
			if (m_nFilter == 2 && r.type != compare::DIFF_ADDED) continue;
			if (m_nFilter == 3 && r.type != compare::DIFF_MODIFIED) continue;

			
			if (m_nView == 0) {
				if (dropDoc == 0 && r.type == compare::DIFF_ADDED) continue;
				if (dropDoc == 1 && r.type == compare::DIFF_DELETED) continue;
			}
			else if (dropDoc != 0) {
				continue;
			}

			CRect rr;
			RectFromPdf(r, pane, scale, pageH, &rr);

			COLORREF clr = ColorForType(r.type);
			Color fill(56, GetRValue(clr), GetGValue(clr), GetBValue(clr));
			SolidBrush brush(fill);
			g.FillRectangle(&brush, rr.left, rr.top, rr.Width(), rr.Height());
			Pen pen(Color(255, GetRValue(clr), GetGValue(clr), GetBValue(clr)), 1.f);
			g.DrawRectangle(&pen, rr.left, rr.top, (std::max)(1, rr.Width() - 1), (std::max)(1, rr.Height() - 1));

			
			if (m_nFocusPage == page && m_nFocusRegion == i) {
				Pen focus(Color(255, GetRValue(kAccent), GetGValue(kAccent), GetBValue(kAccent)), 2.f);
				g.DrawRectangle(&focus, rr.left - 1, rr.top - 1, rr.Width() + 2, rr.Height() + 2);
			}

			
			if (m_nView == 2) {
				++badgeNo;
				CString cs;
				cs.Format(L"%d", badgeNo);
				CFont* pOldF = dc.SelectObject(GetFont());
				const int bw = 18;
				CRect rcBadge(rr.right - bw / 2, rr.top - bw / 2, rr.right + bw / 2, rr.top + bw / 2);
				GraphicsPath bp;
				bp.AddEllipse((float)rcBadge.left, (float)rcBadge.top, (float)bw, (float)bw);
				SolidBrush bf(Color(255, GetRValue(clr), GetGValue(clr), GetBValue(clr)));
				g.FillPath(&bf, &bp);
				dc.SetBkMode(TRANSPARENT);
				dc.SetTextColor(RGB(255, 255, 255));
				dc.DrawText(cs, rcBadge, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
				dc.SelectObject(pOldF);
			}

			
			if (m_nView == 1 && r.type == compare::DIFF_DELETED) {
				Pen strike(Color(220, GetRValue(clr), GetGValue(clr), GetBValue(clr)), 1.f);
				const int y = rr.top + rr.Height() / 2;
				g.DrawLine(&strike, rr.left, y, rr.right, y);
			}
		}
	}
}


void CCompareCanvas::DrawRevisionPage(CDC& dc, const CRect& pane, float scale, float pageH)
{
	if (!m_pRevisions || m_nPage < 0 || m_nPage >= (int)m_pRevisions->size()) return;
	const compare::PageRevision& rev = (*m_pRevisions)[m_nPage];

	dc.FillSolidRect(pane, RGB(255, 255, 255));
	dc.Draw3dRect(pane, RGB(0xC8, 0xCC, 0xD4), RGB(0xC8, 0xCC, 0xD4));

	const int pad = (int)(36 * scale) + 8;
	const int left = pane.left + pad;
	const int right = pane.right - pad;
	int y = pane.top + pad;
	dc.SetBkMode(TRANSPARENT);

	
	int i = 0;
	const std::vector<compare::RevChar>& chars = rev.chars;
	while (i < (int)chars.size()) {
		const float rowY = chars[i].y;
		float rowFs = chars[i].fs > 0.f ? chars[i].fs : 10.f;
		const float tol = (std::max)(0.6f, rowFs * 0.5f);

		int j = i;
		while (j < (int)chars.size() && std::fabs(chars[j].y - rowY) <= tol) {
			if (chars[j].fs > rowFs) rowFs = chars[j].fs;
			++j;
		}
		if (j <= i) { ++i; continue; }

		const int hpx = (int)(rowFs * scale + 0.5f);
		if (hpx < 6) { i = j; continue; }

		CFont fNorm, fDel, fIns;
		LOGFONT lf;
		memset(&lf, 0, sizeof(lf));
		lf.lfHeight = -hpx;
		lf.lfWeight = FW_NORMAL;
		lf.lfCharSet = DEFAULT_CHARSET;
		lf.lfQuality = CLEARTYPE_QUALITY;
		wcscpy_s(lf.lfFaceName, L"Segoe UI");
		fNorm.CreateFontIndirect(&lf);
		lf.lfStrikeOut = TRUE;
		fDel.CreateFontIndirect(&lf);
		lf.lfStrikeOut = FALSE;
		lf.lfUnderline = TRUE;
		fIns.CreateFontIndirect(&lf);

		const int lineH = (int)(hpx * 1.5f);
		int x = left;

		
		int k = i;
		while (k < j) {
			const int state = chars[k].state;
			CString run;
			int kk = k;
			while (kk < j && chars[kk].state == state) {
				run.AppendChar(chars[kk].ch);
				++kk;
			}
			CFont* pFont = state == 1 ? &fDel : (state == 2 ? &fIns : &fNorm);
			CFont* pOld = dc.SelectObject(pFont);
			CSize sz = dc.GetTextExtent(run);

			if (x + sz.cx > right && x > left) {
				x = left;
				y += lineH;
			}
			dc.SetTextColor(state == 1 ? RGB(0xB3, 0x26, 0x1E)
				: (state == 2 ? RGB(0x1B, 0x5E, 0x20) : RGB(0x3D, 0x3D, 0x3D)));
			dc.TextOut(x, y, run);
			x += sz.cx;
			dc.SelectObject(pOld);
			k = kk;
		}

		y += lineH;
		i = j;
		if (y > pane.bottom) break;
	}
}

void CCompareCanvas::DrawPage(CDC& dc, int docIndex, int page, const CRect& pane, BOOL )
{
	IPDF_Document* doc = (docIndex == 0) ? m_pOldDoc : m_pNewDoc;
	IPDF_DIBitmap* bmp = (docIndex == 0) ? m_pOldBmp : m_pNewBmp;
	if (!doc || page >= doc->GetPageCount()) return;

	IPDF_Page* p = doc->GetPage(page);
	if (!p) return;
	const float pw = p->GetWidth();
	const float ph = p->GetHeight();
	p->Release();
	if (pw <= 0.f || ph <= 0.f) return;

	const float scale = (float)m_nBmpW / pw;
	BlitDib(dc, bmp, pane.left, pane.top);

	DrawOverlays(dc, page, pane, scale, ph, docIndex);

	
	dc.Draw3dRect(CRect(pane.left - 1, pane.top - 1, pane.left + m_nBmpW + 1, pane.top + m_nBmpH + 1),
		RGB(0xC8, 0xCC, 0xD4), RGB(0xC8, 0xCC, 0xD4));
}

void CCompareCanvas::ClampScroll()
{
	CRect rc;
	GetClientRect(&rc);
	const int contentH = (m_nBmpH > 0 ? m_nBmpH : rc.Height()) + 24;
	const int maxScroll = (std::max)(0, contentH - rc.Height());
	if (m_nScrollY < 0) m_nScrollY = 0;
	if (m_nScrollY > maxScroll) m_nScrollY = maxScroll;
}

void CCompareCanvas::RenderBitmaps()
{
	CRect rc;
	GetClientRect(&rc);
	if (rc.Width() <= 0 || rc.Height() <= 0) return;

	const int pad = 12;
	int targetW = (m_nView == 0)
		? (rc.Width() - pad * 3) / 2
		: (rc.Width() - pad * 2);
	if (targetW < 50) targetW = 50;

	if (m_nBmpPage == m_nPage && m_nBmpView == m_nView && m_nBmpW == targetW && m_pOldBmp && m_pNewBmp)
		return;

	ReleaseBitmaps();
	m_pOldBmp = RenderPageBitmap(m_pOldDoc, m_nPage, targetW);
	m_pNewBmp = RenderPageBitmap(m_pNewDoc, m_nPage, targetW);
	m_nBmpPage = m_nPage;
	m_nBmpView = m_nView;
	m_nBmpW = targetW;
	m_nBmpH = 0;
	if (m_pOldBmp) m_nBmpH = (std::max)(m_nBmpH, m_pOldBmp->GetHeight());
	if (m_pNewBmp) m_nBmpH = (std::max)(m_nBmpH, m_pNewBmp->GetHeight());
}

void CCompareCanvas::OnPaint()
{
	
	CPaintDC dcPaint(this);
	CRect rc;
	GetClientRect(&rc);
	if (rc.Width() <= 0 || rc.Height() <= 0) return;

	CDC mem;
	mem.CreateCompatibleDC(&dcPaint);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dcPaint, rc.Width(), rc.Height());
	CBitmap* pOld = mem.SelectObject(&bmp);

	PaintContent(mem);

	dcPaint.BitBlt(0, 0, rc.Width(), rc.Height(), &mem, 0, 0, SRCCOPY);
	mem.SelectObject(pOld);
}

void CCompareCanvas::PaintContent(CDC& dc)
{
	CRect rc;
	GetClientRect(&rc);
	dc.FillSolidRect(rc, CSkinMgr::Get()->m_clrViewBg.ToCOLORREF());

	EnsureDocs();
	const int nPages = PageCount();
	if (nPages <= 0) return;
	if (m_nPage < 0) m_nPage = 0;
	if (m_nPage >= nPages) m_nPage = nPages - 1;

	
	if (m_nView == 1) {
		IPDF_Page* p = m_pOldDoc ? m_pOldDoc->GetPage(m_nPage) : NULL;
		if (!p) return;
		const float pw = p->GetWidth();
		const float ph = p->GetHeight();
		p->Release();
		if (pw <= 0.f || ph <= 0.f) return;

		const int pad = 12;
		const int labelH = 28;
		const int paneW = rc.Width() - pad * 2;
		const float scale = (float)paneW / pw;
		CRect pane(pad, pad + labelH - m_nScrollY, pad + paneW,
			pad + labelH - m_nScrollY + (int)(ph * scale + 0.5f));
		m_nBmpH = pane.Height();
		ClampScroll();

		
		dc.SetBkMode(TRANSPARENT);
		CFont* pOldF = dc.SelectObject(GetFont());
		CString csLabel = CmpStr(IDS_CMP_OLD_DOC);
		CSize sz = dc.GetTextExtent(csLabel);
		CRect rcLabel(pane.left + (pane.Width() - sz.cx - 24) / 2, pad - 2,
			pane.left + (pane.Width() + sz.cx + 24) / 2, pad + 20);
		dc.FillSolidRect(rcLabel, CSkinMgr::Get()->m_clrDlgEditBg.ToCOLORREF());
		dc.Draw3dRect(rcLabel, CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF(), CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF());
		dc.SetTextColor(CSkinMgr::Get()->m_clrText129.ToCOLORREF());
		dc.DrawText(csLabel, rcLabel, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
		dc.SelectObject(pOldF);

		DrawRevisionPage(dc, pane, scale, ph);
		return;
	}

	RenderBitmaps();
	if (!m_pOldBmp && !m_pNewBmp) return;
	ClampScroll();

	const int pad = 12;
	const int labelH = 28;   
	const int top = pad + labelH - m_nScrollY;
	CRect paneOld, paneNew;
	if (m_nView == 0) {
		const int paneW = m_nBmpW > 0 ? m_nBmpW : (rc.Width() - pad * 3) / 2;
		paneOld.SetRect(pad, top, pad + paneW, top + m_nBmpH);
		paneNew.SetRect(pad * 2 + paneW, top, pad * 2 + paneW * 2, top + m_nBmpH);
	}
	else {
		const int paneW = m_nBmpW > 0 ? m_nBmpW : rc.Width() - pad * 2;
		paneOld.SetRect(pad, top, pad + paneW, top + m_nBmpH);
		paneNew = paneOld;
	}

	
	{
		Graphics g(dc.GetSafeHdc());
		g.SetSmoothingMode(SmoothingModeAntiAlias);
		dc.SetBkMode(TRANSPARENT);
		CFont* pOldFont = dc.SelectObject(GetFont());
		const CRect panes[2] = { paneOld, paneNew };
		const UINT ids[2] = { IDS_CMP_OLD_DOC, IDS_CMP_NEW_DOC };
		const int count = (m_nView == 0) ? 2 : 1;
		for (int i = 0; i < count; ++i) {
			CString cs = CmpStr(ids[i]);
			CSize sz = dc.GetTextExtent(cs);
			const int w = sz.cx + 24;
			CRect rcLabel(panes[i].left + (panes[i].Width() - w) / 2, pad - 2,
				panes[i].left + (panes[i].Width() + w) / 2, pad + 20);
			GraphicsPath path;
			const float x = (float)rcLabel.left + 0.5f, y = (float)rcLabel.top + 0.5f;
			const float ww = (float)rcLabel.Width() - 1.f, hh = (float)rcLabel.Height() - 1.f;
			const float d = 22.f;
			path.AddArc(x, y, d, d, 180.f, 90.f);
			path.AddArc(x + ww - d, y, d, d, 270.f, 90.f);
			path.AddArc(x + ww - d, y + hh - d, d, d, 0.f, 90.f);
			path.AddArc(x, y + hh - d, d, d, 90.f, 90.f);
			path.CloseFigure();
			SolidBrush fill(CSkinMgr::Get()->m_clrDlgEditBg);
			g.FillPath(&fill, &path);
			Pen pen(CSkinMgr::Get()->m_clrDlgBlockBorder, 1.f);
			g.DrawPath(&pen, &path);
			dc.SetTextColor(CSkinMgr::Get()->m_clrText129.ToCOLORREF());
			dc.DrawText(cs, rcLabel, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
		}
		dc.SelectObject(pOldFont);
	}

	DrawPage(dc, 0, m_nPage, paneOld, TRUE);
	if (m_nView == 0) DrawPage(dc, 1, m_nPage, paneNew, FALSE);
}

BOOL CCompareCanvas::OnEraseBkgnd(CDC*)
{
	return TRUE;   
}

void CCompareCanvas::ScrollBy(int dy)
{
	const int old = m_nScrollY;
	m_nScrollY -= dy;
	ClampScroll();
	if (m_nScrollY != old) Invalidate(FALSE);
}

BOOL CCompareCanvas::OnMouseWheel(UINT , short zDelta, CPoint )
{
	ScrollBy(zDelta / 120 * 80);
	return TRUE;
}

void CCompareCanvas::OnSize(UINT nType, int cx, int cy)
{
	CStatic::OnSize(nType, cx, cy);
	ReleaseBitmaps();
}



BEGIN_MESSAGE_MAP(CCompareChangeList, CStatic)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEWHEEL()
END_MESSAGE_MAP()

CCompareChangeList::CCompareChangeList() {}
CCompareChangeList::~CCompareChangeList() {}

void CCompareChangeList::SetData(const std::vector<compare::PageDiff>* pages,
	const compare::CompareOptions& opt)
{
	m_pPages = pages;
	m_pAi = NULL;
	m_opt = opt;
	m_nScroll = 0;
	BuildRows();
	Invalidate();
}

void CCompareChangeList::SetAiResult(const compare::AiCompareResult* ai)
{
	m_pAi = ai;
	m_nScroll = 0;
	BuildRows();
	Invalidate();
}

void CCompareChangeList::SetFilter(int filter)
{
	m_nFilter = filter;
	m_nScroll = 0;
	BuildRows();
	Invalidate();
}

void CCompareChangeList::SetSelected(int pageIndex, int region)
{
	m_nSelPage = pageIndex;
	m_nSelRegion = region;
	Invalidate();
}

int CCompareChangeList::GetSelectedPage() const { return m_nSelPage; }
int CCompareChangeList::GetSelectedRegion() const { return m_nSelRegion; }

void CCompareChangeList::BuildRows()
{
	m_rows.clear();
	m_rowTop.clear();

	auto addRow = [this](BOOL header, int page, int region, int type,
		const CString& text, int h, int focus = -1) {
		Row r;
		r.header = header;
		r.page = page;
		r.region = region;
		r.focus = focus;
		r.type = type;
		r.text = text;
		r.height = h;
		m_rows.push_back(r);
	};

	if (m_pAi && m_pAi->ok) {
		if (!m_pAi->summary.IsEmpty()) {
			addRow(TRUE, -1, -1, -1, CmpStr(IDS_CMP_AI_SUMMARY), 22);
			CString s = m_pAi->summary;
			s.Replace(L"\r\n", L"  ");
			addRow(FALSE, -1, -1, -1, s, 36);
		}
		for (size_t i = 0; i < m_pAi->changes.size(); ++i) {
			const compare::AiChange& c = m_pAi->changes[i];
			CString label = c.category.IsEmpty() ? CString(L"") : (L"[" + c.category + L"] ");
			CString text = label + c.summary;
			if (text.IsEmpty()) text = label + c.oldText + L" → " + c.newText;
			addRow(FALSE, c.pageIndex, (int)i, -1, text, 22, c.region);
		}
		if (!m_pAi->risks.empty()) {
			addRow(TRUE, -1, -1, -1, CmpStr(IDS_CMP_AI_RISKS), 22);
			for (size_t i = 0; i < m_pAi->risks.size(); ++i) {
				addRow(FALSE, -1, -1, -1, m_pAi->risks[i], 22);
			}
		}
		return;
	}

	if (!m_pPages) return;
	for (const compare::PageDiff& pd : *m_pPages) {
		int del = 0, add = 0, mod = 0;
		std::vector<int> pass;
		for (size_t i = 0; i < pd.regions.size(); ++i) {
			const compare::DiffRegion& r = pd.regions[i];
			if (r.type == compare::DIFF_DELETED) ++del;
			else if (r.type == compare::DIFF_ADDED) ++add;
			else ++mod;
			if (m_nFilter == 1 && r.type != compare::DIFF_DELETED) continue;
			if (m_nFilter == 2 && r.type != compare::DIFF_ADDED) continue;
			if (m_nFilter == 3 && r.type != compare::DIFF_MODIFIED) continue;
			pass.push_back((int)i);
		}
		if (pass.empty()) continue;

		CString hdr;
		hdr.Format(CmpStr(IDS_CMP_PAGE_FMT), pd.pageIndex + 1);
		hdr += L"   ";
		hdr += CmpStr(IDS_CMP_DELETED) + L" " + CString(std::to_wstring(del).c_str());
		hdr += L"  ";
		hdr += CmpStr(IDS_CMP_ADDED) + L" " + CString(std::to_wstring(add).c_str());
		hdr += L"  ";
		hdr += CmpStr(IDS_CMP_MODIFIED) + L" " + CString(std::to_wstring(mod).c_str());
		addRow(TRUE, pd.pageIndex, -1, -1, hdr, 22);

		for (int ri : pass) {
			const compare::DiffRegion& r = pd.regions[ri];
			CString prefix = r.type == compare::DIFF_DELETED ? L"− "
				: (r.type == compare::DIFF_ADDED ? L"+ " : L"~ ");
			addRow(FALSE, pd.pageIndex, ri, r.type, prefix + W(r.text), 20, ri);
		}
	}
	if (m_rows.empty()) addRow(FALSE, -1, -1, -1, CmpStr(IDS_CMP_NO_DIFF), 22);
}

void CCompareChangeList::NotifyParent(int page, int region, int focus)
{
	m_nSelPage = page;
	m_nSelRegion = region;
	Invalidate();
	if (m_pNotify && m_uNotifyMsg) {
		
		m_pNotify->PostMessage(m_uNotifyMsg, (WPARAM)page,
			(LPARAM)(DWORD)MAKELONG((WORD)(short)region, (WORD)(short)focus));
	}
}

void CCompareChangeList::OnPaint()
{
	CPaintDC dcPaint(this);
	CRect rc;
	GetClientRect(&rc);
	if (rc.Width() <= 0 || rc.Height() <= 0) return;

	CDC mem;
	mem.CreateCompatibleDC(&dcPaint);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dcPaint, rc.Width(), rc.Height());
	CBitmap* pOld = mem.SelectObject(&bmp);

	PaintContent(mem);

	dcPaint.BitBlt(0, 0, rc.Width(), rc.Height(), &mem, 0, 0, SRCCOPY);
	mem.SelectObject(pOld);
}

void CCompareChangeList::PaintContent(CDC& dc)
{
	CRect rc;
	GetClientRect(&rc);
	dc.FillSolidRect(rc, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());

	
	CSkinMgr* pSkin = CSkinMgr::Get();
	const CString csFont = pSkin ? pSkin->m_csFontMain : CString(L"Segoe UI");
	const float fsBody = pSkin ? pSkin->m_fHomeBtnTitleFontSize4 : 9.f;

	Graphics g(dc.GetSafeHdc());
	g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);

	int y = 4 - m_nScroll;
	for (size_t i = 0; i < m_rows.size(); ++i) {
		const Row& r = m_rows[i];
		CRect rr(0, y, rc.Width(), y + r.height);
		if (rr.bottom >= 0 && rr.top <= rc.Height()) {
			if (r.header) {
				dc.FillSolidRect(rr, kPanelBg);
				CRect rcText(rr.left + 8, rr.top, rr.right - 8, rr.bottom);
				CSkinMgr::DrawText(g, r.text,
					RectF((float)rcText.left, (float)rcText.top,
						(float)rcText.Width(), (float)rcText.Height()),
					FALSE, TRUE, TRUE, pSkin->m_clrText36, csFont, fsBody, FontStyleBold);
			}
			else {
				const BOOL bSel = (r.page == m_nSelPage && r.region == m_nSelRegion
					&& m_nSelPage >= 0);
				if (bSel) dc.FillSolidRect(rr, CSkinMgr::Get()->m_clrNavAnnotItemBgHov.ToCOLORREF());
				else if (i % 2) dc.FillSolidRect(rr, CSkinMgr::Get()->m_clrDlgBtnN.ToCOLORREF());
				if (r.type >= 0) {
					CRect dot(rr.left + 6, rr.top + rr.Height() / 2 - 3, rr.left + 12, rr.top + rr.Height() / 2 + 3);
					dc.FillSolidRect(dot, ColorForType(r.type));
				}
				CRect rcText(rr.left + 16, rr.top, rr.right - 16, rr.bottom);
				CSkinMgr::DrawText(g, r.text,
					RectF((float)rcText.left, (float)rcText.top,
						(float)rcText.Width(), (float)rcText.Height()),
					FALSE, TRUE, TRUE, pSkin->m_clrText36, csFont, fsBody, FontStyleRegular);
			}
		}
		y += r.height;
		if (y > rc.Height()) break;
	}
	dc.Draw3dRect(rc, CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF(), CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF());
}

BOOL CCompareChangeList::OnEraseBkgnd(CDC*)
{
	return TRUE;
}

void CCompareChangeList::OnLButtonUp(UINT , CPoint point)
{
	SetFocus();
	CRect rc;
	GetClientRect(&rc);
	int y = 4 - m_nScroll;
	for (size_t i = 0; i < m_rows.size(); ++i) {
		const Row& r = m_rows[i];
		CRect rr(0, y, rc.Width(), y + r.height);
		if (rr.PtInRect(point)) {
			if (!r.header && r.page >= 0) NotifyParent(r.page, r.region, r.focus);
			return;
		}
		y += r.height;
	}
}

void CCompareChangeList::ScrollBy(int dz)
{
	const int old = m_nScroll;
	m_nScroll -= dz;
	CRect rc;
	GetClientRect(&rc);
	int total = 0;
	for (const Row& r : m_rows) total += r.height;
	total += 8;
	const int maxScroll = (std::max)(0, total - rc.Height());
	if (m_nScroll < 0) m_nScroll = 0;
	if (m_nScroll > maxScroll) m_nScroll = maxScroll;
	if (m_nScroll != old) Invalidate(FALSE);
}

BOOL CCompareChangeList::OnMouseWheel(UINT , short zDelta, CPoint )
{
	
	ScrollBy(zDelta / 120 * 60);
	return TRUE;
}



void ShowCompareFlow(CAmindPDFView* pView, const CString& currentDocPath)
{
	CWnd* pOwner = AfxGetMainWnd();
	if (!pOwner) pOwner = (CWnd*)pView;
	CCompareSetupDlg dlg(currentDocPath, pOwner);
	if (dlg.DoModal() != IDOK) return;

	std::vector<compare::PageDiff> pages;
	std::vector<compare::PageRevision> revisions;
	const compare::AiCompareResult* pAi = NULL;

	
	{
		CWaitCursor wait;
		compare::CCompareEngine engine;
		compare::CompareError err = engine.Compare(
			std::wstring((LPCTSTR)dlg.m_csOldPath),
			std::wstring((LPCTSTR)dlg.m_csNewPath), dlg.m_opt);
		if (err != compare::CMP_OK) {
			AfxMessageBox(ErrorText(err), MB_OK | MB_ICONWARNING);
			return;
		}
		pages = engine.GetPageDiffs();
		revisions = engine.GetRevisions();
	}

	if (dlg.m_nMode == 1) {
		if (!dlg.m_ai.ok) return;
		pAi = &dlg.m_ai;
		
		compare::MatchAiChangesToRegions(dlg.m_ai.changes, pages);
	}

	
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	if (pFrame) {
		pFrame->CreateCompareView(dlg.m_csOldPath, dlg.m_csNewPath, pages, revisions, dlg.m_opt, pAi);
	}
}
