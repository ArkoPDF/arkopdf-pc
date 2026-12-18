#include "pch.h"
#include "AmdEdt_Updater.h"

CHttpDownloader::CHttpDownloader()
{
	m_nDownlength = 0;
	m_url = L"";
	m_download_pos = 0;
	m_download_count = 0;
	m_bCanceled = FALSE;
	m_pNotify = NULL;
}

CHttpDownloader::~CHttpDownloader()
{
}

UINT CHttpDownloader::DownloadFile()
{
	CInternetSession InternetSession;
	CHttpFile *pHttpFile = NULL;
	try
	{
		pHttpFile = (CHttpFile *)InternetSession.OpenURL(m_url);
		if (!pHttpFile)
			return -1;
		CString query = L"";
		pHttpFile->QueryInfo(HTTP_QUERY_CONTENT_LENGTH, query);
		DWORD nLength = _wtol(query);
		








		OnFileLength(nLength);
		if (m_pNotify) {
			m_pNotify->OnDownloadFileLen(nLength);
		}
		DWORD nthreadDownlength = 0;
		DWORD nReadelength = 0;
		DWORD dwStart = ::GetTickCount();
		if (m_nDownlength != 0)
		{
			pHttpFile->Seek(m_nDownlength, CFile::begin);
		}
		while (m_nDownlength < nLength)
		{
			if (m_bCanceled) {
				if (m_download_file.m_hFile != CFile::hFileNull)
					m_download_file.Close();
				break;
			}
			if (nLength - m_nDownlength > 1024)
			{
				nReadelength = pHttpFile->Read(m_Buffer, 1024);
			}
			else
			{
				nReadelength = pHttpFile->Read(m_Buffer, nLength - m_nDownlength);
			}
			if (m_bCanceled) {
				if (m_download_file.m_hFile != CFile::hFileNull)
					m_download_file.Close();
				break;
			}
			nthreadDownlength += nReadelength;
			DWORD dwMillisecspan = ::GetTickCount() - dwStart;
			double downrate = (double)nthreadDownlength / (double)dwMillisecspan * 1000;

			OnFileProgress(m_nDownlength, m_Buffer, nReadelength, (unsigned long)downrate);
			m_nDownlength += nReadelength;
		}
		pHttpFile->Close();
		delete pHttpFile;

		OnFileFinish();
		return 0;
	}
	catch (CInternetException *e)
	{
		int nError = e->m_dwError;
		e->Delete();
		if (pHttpFile)
		{
			pHttpFile->Close();
			delete pHttpFile;
		}
		return -1;
	}
	return -1;
}

void CHttpDownloader::OnFileLength(DWORD filelen)
{
	m_download_count = filelen;
}
void CHttpDownloader::OnFileProgress(DWORD offset, const BYTE* pData, DWORD size, DWORD downrate)
{
	ASSERT(m_download_pos <= (int)m_download_count);
	int nPos = size;
	if (m_download_pos == 0) {
		CString csDownloadPath = m_csDownPath;
		if (!csDownloadPath.IsEmpty()) {
			if (!m_download_file.Open(csDownloadPath, CFile::modeCreate | CFile::modeWrite)) { 
																							   
																							   
			}
		}
	}
	m_download_file.Write(pData, size);	

	m_download_pos += size; 
	if (m_pNotify) {
		m_pNotify->OnDownloadProgress(m_download_pos, downrate);
	}
	return;
}
void CHttpDownloader::OnFileFinish()
{
	if (m_download_file.m_hFile != CFile::hFileNull)
		m_download_file.Close();

	if (m_pNotify) {
		m_pNotify->OnFileFinish();
	}
	return;
}

BOOL	CHttpDownloader::StartDownload(LPCWSTR url, LPCWSTR pcsDestPath)
{
	m_csDownPath = pcsDestPath;
	m_url = url;
	DownloadFile();

	return TRUE;
}