#include "pch.h"
#include "arkopdf/UiConfig.h"
#include "arkopdf/Text.h"
#include "json/json.h"

namespace {

const TCHAR* const kSiteLocales[] = {
	_T("en"), _T("ja"), _T("de"), _T("fr"), _T("es"), _T("zh-TW"), _T("zh-HK"),
};

const TCHAR* MatchSiteLocale(const CString& strTag)
{
	for (int i = 0; i < (int)(sizeof(kSiteLocales) / sizeof(kSiteLocales[0])); ++i) {
		if (strTag.CompareNoCase(kSiteLocales[i]) == 0) {
			return kSiteLocales[i];
		}
	}
	return NULL;
}

CString W(const std::string& s)
{
	return _Utf8ToUnicode(CStringA(s.c_str()));
}

} 

CString AmdMapToSiteLocale(LPCTSTR pszAppLanguage)
{
	if (pszAppLanguage == NULL) {
		return CString();
	}
	CString strTag(pszAppLanguage);
	strTag.Trim();
	if (strTag.IsEmpty()) {
		return CString();
	}
	strTag.Replace(_T('_'), _T('-'));

	const TCHAR* pHit = MatchSiteLocale(strTag);
	if (pHit != NULL) {
		return CString(pHit);
	}
	const int nDash = strTag.Find(_T('-'));
	if (nDash > 0) {
		pHit = MatchSiteLocale(strTag.Left(nDash));
		if (pHit != NULL) {
			return CString(pHit);
		}
	}
	return CString();
}

BOOL AmdParseUiConfig(const CStringA& aBody, AmdUiConfigLayout& out)
{
	
	out.names.RemoveAll();
	out.homeParts.RemoveAll();
	out.sidebarOpen.RemoveAll();
	out.sidebarExpanded = 0;
	out.fileGroupRight = FALSE;
	out.mainRowHidden = FALSE;
	out.userRowHidden = FALSE;
	out.viewToolbarHidden = FALSE;
	out.pageBarHidden = FALSE;
	out.zoomHidden = FALSE;
	out.viewBackground.Empty();
	out.pageMode.Empty();
	out.pageZoom.Empty();
	out.hasTheme = FALSE;
	out.themeMode.Empty();
	out.themeAccent.Empty();
	out.revision = -1;
	out.aiPanelOpen = 0;
	out.aiPanelWidthRatio = 0.0;
	out.contextMenuAnnotateFirst = FALSE;
	out.contextMenuButtons.RemoveAll();
	out.hasContextMenuItems = FALSE;
	out.contextMenuItems.RemoveAll();

	Json::Reader reader;
	Json::Value root;
	if (aBody.IsEmpty() || !reader.parse((LPCSTR)aBody, root))
	{
		return FALSE;
	}

	const Json::Value& layout = root["config"]["layout"];
	static const char* const kNameKeys[] = { "toolbar_hidden", "sidebar_hidden" };
	for (int i = 0; i < _countof(kNameKeys); i++) {
		const Json::Value& arr = layout[kNameKeys[i]];
		if (!arr.isArray()) continue;
		for (Json::ArrayIndex j = 0; j < arr.size(); j++) {
			if (arr[j].isString()) {
				out.names.Add(W(arr[j].asString()));
			}
		}
	}

	const Json::Value& home = layout["home_hidden"];
	if (home.isArray()) {
		for (Json::ArrayIndex j = 0; j < home.size(); j++) {
			if (home[j].isString()) out.homeParts.Add(W(home[j].asString()));
		}
	}

	const Json::Value& open = layout["sidebar_default_open"];
	if (open.isArray()) {
		for (Json::ArrayIndex j = 0; j < open.size(); j++) {
			if (open[j].isString()) out.sidebarOpen.Add(W(open[j].asString()));
		}
	}

	const Json::Value& expanded = layout["sidebar_expanded"];
	if (expanded.isBool()) out.sidebarExpanded = expanded.asBool() ? 1 : -1;

	if (layout["file_group_right"].isBool())
		out.fileGroupRight = layout["file_group_right"].asBool() ? TRUE : FALSE;
	if (layout["main_row_hidden"].isBool())
		out.mainRowHidden = layout["main_row_hidden"].asBool() ? TRUE : FALSE;
	if (layout["user_row_hidden"].isBool())
		out.userRowHidden = layout["user_row_hidden"].asBool() ? TRUE : FALSE;
	if (layout["view_toolbar_hidden"].isBool())
		out.viewToolbarHidden = layout["view_toolbar_hidden"].asBool() ? TRUE : FALSE;
	if (layout["page_bar_hidden"].isBool())
		out.pageBarHidden = layout["page_bar_hidden"].asBool() ? TRUE : FALSE;
	if (layout["zoom_hidden"].isBool())
		out.zoomHidden = layout["zoom_hidden"].asBool() ? TRUE : FALSE;
	if (layout["view_background"].isString())
		out.viewBackground = W(layout["view_background"].asString());
	if (layout["page_mode"].isString())
		out.pageMode = W(layout["page_mode"].asString());
	if (layout["page_zoom"].isString())
		out.pageZoom = W(layout["page_zoom"].asString());

	
	const Json::Value& aiPanel = layout["ai_panel"];
	if (aiPanel.isObject()) {
		const Json::Value& open = aiPanel["open"];
		if (open.isBool()) out.aiPanelOpen = open.asBool() ? 1 : -1;
		const Json::Value& ratio = aiPanel["width_ratio"];
		if (ratio.isDouble() || ratio.isInt()) {
			const double d = ratio.asDouble();
			if (d >= 0.2 && d <= 0.6) out.aiPanelWidthRatio = d;
		}
	}

	
	const Json::Value& ctxMenu = layout["context_menu"];
	if (ctxMenu.isObject()) {
		if (ctxMenu["annotate_first"].isBool())
			out.contextMenuAnnotateFirst = ctxMenu["annotate_first"].asBool() ? TRUE : FALSE;
		const Json::Value& btns = ctxMenu["buttons"];
		if (btns.isArray()) {
			for (Json::ArrayIndex j = 0; j < btns.size(); j++) {
				if (btns[j].isString()) {
					CString cs = W(btns[j].asString());
					cs.Trim();
					
					BOOL bSeen = FALSE;
					for (INT_PTR k = 0; k < out.contextMenuButtons.GetSize(); ++k) {
						if (out.contextMenuButtons.GetAt(k).CompareNoCase(cs) == 0) {
							bSeen = TRUE;
							break;
						}
					}
					if (!bSeen && !cs.IsEmpty()) {
						out.contextMenuButtons.Add(cs);
					}
				}
			}
		}
		




		const Json::Value& items = ctxMenu["items"];
		if (items.isArray()) {
			out.hasContextMenuItems = TRUE;
			for (Json::ArrayIndex j = 0; j < items.size(); j++) {
				if (!items[j].isString()) continue;
				CString cs = W(items[j].asString());
				cs.Trim();
				if (!cs.IsEmpty()) out.contextMenuItems.Add(cs);
			}
		}
	}

	
	const Json::Value& rev = root["revision"];
	if (rev.isInt() || rev.isUInt()) {
		out.revision = rev.asInt();
	}

	const Json::Value& theme = root["config"]["theme"];
	if (theme.isObject()) {
		const Json::Value& mode = theme["mode"];
		if (mode.isString()) out.themeMode = W(mode.asString());
		const Json::Value& accent = theme["accent"];
		if (accent.isString()) out.themeAccent = W(accent.asString());
		out.hasTheme = !out.themeMode.IsEmpty() || !out.themeAccent.IsEmpty();
	}
	return TRUE;
}

BOOL AmdParseHiddenUiButtons(const CStringA& aBody,
                             CStringArray& arrNames,
                             CStringArray* pArrHomeParts,
                             CStringArray* pArrSidebarOpen,
                             int* pnSidebarExpanded,
                             BOOL* pbFileGroupRight)
{
	AmdUiConfigLayout cfg;
	if (!AmdParseUiConfig(aBody, cfg))
	{
		return FALSE;
	}

	arrNames.Copy(cfg.names);
	if (pArrHomeParts != NULL) pArrHomeParts->Copy(cfg.homeParts);
	if (pArrSidebarOpen != NULL) pArrSidebarOpen->Copy(cfg.sidebarOpen);
	if (pnSidebarExpanded != NULL) *pnSidebarExpanded = cfg.sidebarExpanded;
	if (pbFileGroupRight != NULL) *pbFileGroupRight = cfg.fileGroupRight;
	return TRUE;
}
