#include "pch.h"
#include "arkopdf/SiteInfo.h"

namespace {
CString g_csSiteBaseUrl;
}

void AmdSetSiteBaseUrl(LPCTSTR pszUrl)
{
	g_csSiteBaseUrl = (pszUrl != NULL) ? pszUrl : L"";
	while (!g_csSiteBaseUrl.IsEmpty() && g_csSiteBaseUrl.Right(1) == L'/') {
		g_csSiteBaseUrl.Delete(g_csSiteBaseUrl.GetLength() - 1);
	}
}

CString AmdGetSiteBaseUrl()
{
	return g_csSiteBaseUrl;
}
