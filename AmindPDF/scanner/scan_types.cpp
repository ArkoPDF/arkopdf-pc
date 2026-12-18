#include "pch.h"
#include "scan_types.h"

namespace scan {

CString FormatBytes(long long nBytes)
{
	CString cs;
	if (nBytes < 0) nBytes = 0;
	if (nBytes < 1024)
	{
		cs.Format(L"%lld B", nBytes);
	}
	else if (nBytes < 1024LL * 1024LL)
	{
		cs.Format(L"%lld KB", (nBytes + 512) / 1024);
	}
	else
	{
		double mb = (double)nBytes / (1024.0 * 1024.0);
		if (mb >= 100.0)
			cs.Format(L"%.0f MB", mb);
		else
			cs.Format(L"%.1f MB", mb);
	}
	return cs;
}

CString FormatDuration(DWORD ms)
{
	DWORD total = ms / 1000;
	DWORD h = total / 3600;
	DWORD m = (total % 3600) / 60;
	DWORD s = total % 60;
	CString cs;
	if (h > 0)
		cs.Format(L"%u:%02u:%02u", h, m, s);
	else
		cs.Format(L"%u:%02u", m, s);
	return cs;
}

bool IsWiaSource(const CString& name)
{
	return name.Left(4).CompareNoCase(L"WIA-") == 0;
}

} 
