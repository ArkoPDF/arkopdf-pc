#include "pch.h"
#include "arkopdf/Log.h"

void AmdLogApi(LPCTSTR pszLine)
{
#ifdef _DEBUG
	if (pszLine == NULL) return;
	TCHAR szPath[MAX_PATH] = { 0 };
	if (::GetModuleFileName(NULL, szPath, MAX_PATH) <= 0) return;
	CString csPath(szPath);
	const int n = csPath.ReverseFind(_T('\\'));
	if (n <= 0) return;
	csPath = csPath.Left(n + 1) + _T("arkopdf-api.log");
	try {
		CFile f;
		if (f.Open(csPath, CFile::modeCreate | CFile::modeNoTruncate | CFile::modeWrite | CFile::shareDenyWrite)) {
			f.SeekToEnd();
			CString cs;
			cs.Format(_T("[%s] %s\r\n"),
			          (LPCTSTR)CTime::GetCurrentTime().Format(_T("%m-%d %H:%M:%S")), pszLine);
			CStringA a;
			const int nLen = ::WideCharToMultiByte(CP_UTF8, 0, cs, cs.GetLength(), NULL, 0, NULL, NULL);
			if (nLen > 0) {
				LPSTR p = a.GetBuffer(nLen);
				::WideCharToMultiByte(CP_UTF8, 0, cs, cs.GetLength(), p, nLen, NULL, NULL);
				a.ReleaseBuffer(nLen);
				f.Write(a.GetString(), (UINT)a.GetLength());
			}
			f.Close();
		}
	}
	catch (CFileException* e) { e->Delete(); }
	catch (...) { }
#endif
}
