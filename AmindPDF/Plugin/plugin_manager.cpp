




#include "pch.h"
#include "afxdialogex.h"

#include "plugin_manager.h"
#include "plugin_installer.h"			
#include "plugin_local_state.h"			
#include "plugin_loader.h"				
#include "plugin_manifest.h"			
#include "plugin_task_host.h"			
#include "plugin_catalog.h"				
#include "plugin_trust.h"				
#include "plugin_prompt_dlg.h"			

#include <afxdlgs.h>					
#include <shlobj.h>
#include <shellapi.h>
#include <commctrl.h>					
#include <windowsx.h>					
#include <uxtheme.h>					
#pragma comment(lib, "uxtheme.lib")
#include "../AmindPDF.h"				
#include "../MainFrm.h"					
#include "../Amd_Language.h"
#include "../AuthCpp/CTokenStore.h"
#include "../SkinMgr/SkinMgr.h"

#include <algorithm>
#include <atomic>
#include <mutex>
#include <thread>

IMPLEMENT_DYNAMIC(CPluginManagerDlg, CDialogEx)

CPluginManagerDlg::CPluginManagerDlg(CWnd* pParent )
	: CDialogEx(IDD, pParent)
	, m_bChanged(false)
	, m_bHoverCloseBtn(false)
	, m_bClickCloseBtn(false)
	, m_nHotRow(-1)
	, m_nFootH(0)
	, m_bFootWrap(false)
{
}

CPluginManagerDlg::~CPluginManagerDlg()
{
}

void CPluginManagerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	
	
	
	
	
	
}

BEGIN_MESSAGE_MAP(CPluginManagerDlg, CDialogEx)
	ON_BN_CLICKED(IDC_PLUGIN_ENABLE, &CPluginManagerDlg::OnEnablePlugin)
	ON_BN_CLICKED(IDC_PLUGIN_DISABLE, &CPluginManagerDlg::OnDisablePlugin)
	ON_BN_CLICKED(IDC_PLUGIN_UNINSTALL, &CPluginManagerDlg::OnUninstallPlugin)
	ON_BN_CLICKED(IDC_PLUGIN_RUN, &CPluginManagerDlg::RunSelectedTaskPlugin)
	ON_BN_CLICKED(IDC_PLUGIN_CATALOG, &CPluginManagerDlg::OnOpenCatalog)
	ON_BN_CLICKED(IDC_PLUGIN_MORE, &CPluginManagerDlg::OnMore)
	ON_BN_CLICKED(IDC_PLUGIN_EMPTY_CATALOG, &CPluginManagerDlg::OnOpenCatalog)
	ON_WM_CONTEXTMENU()
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_WM_DRAWITEM()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_PLUGIN_LIST, &CPluginManagerDlg::OnNMItemChanged)
END_MESSAGE_MAP()

namespace
{

CString Lang(UINT id)
{
	return CAmdEdt_LanguageMgr::LoadString("AmindPDF", id);
}

bool HasName(const std::vector<CString>& names, const CString& name)
{
	for (size_t i = 0; i < names.size(); ++i)
	{
		if (names[i].CompareNoCase(name) == 0)
			return true;
	}
	return false;
}


LRESULT CALLBACK PluginListHoverProc(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp,
                                     UINT_PTR , DWORD_PTR ref)
{
	CPluginManagerDlg* pDlg = reinterpret_cast<CPluginManagerDlg*>(ref);
	if (pDlg != NULL)
	{
		if (msg == WM_MOUSEMOVE)
		{
			LVHITTESTINFO ht;
			memset(&ht, 0, sizeof(ht));
			ht.pt.x = GET_X_LPARAM(lp);
			ht.pt.y = GET_Y_LPARAM(lp);
			const int nRow = (int)::SendMessageW(hWnd, LVM_HITTEST, 0, (LPARAM)&ht);
			pDlg->UpdateHotRow(nRow);

			TRACKMOUSEEVENT tme;
			memset(&tme, 0, sizeof(tme));
			tme.cbSize = sizeof(tme);
			tme.dwFlags = TME_LEAVE;
			tme.hwndTrack = hWnd;
			::TrackMouseEvent(&tme);
		}
		else if (msg == WM_MOUSELEAVE)
		{
			pDlg->UpdateHotRow(-1);
		}
	}
	return ::DefSubclassProc(hWnd, msg, wp, lp);
}


LRESULT CALLBACK PluginButtonHoverProc(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp,
                                       UINT_PTR , DWORD_PTR ref)
{
	CPluginManagerDlg* pDlg = reinterpret_cast<CPluginManagerDlg*>(ref);
	if (pDlg != NULL)
	{
		if (msg == WM_MOUSEMOVE)
		{
			pDlg->SetButtonHover(hWnd, true);
			TRACKMOUSEEVENT tme;
			memset(&tme, 0, sizeof(tme));
			tme.cbSize = sizeof(tme);
			tme.dwFlags = TME_LEAVE;
			tme.hwndTrack = hWnd;
			::TrackMouseEvent(&tme);
		}
		else if (msg == WM_MOUSELEAVE)
		{
			pDlg->SetButtonHover(hWnd, false);
		}
	}
	return ::DefSubclassProc(hWnd, msg, wp, lp);
}

bool ButtonHasIcon(UINT id)
{
	return id == IDC_PLUGIN_RUN || id == IDC_PLUGIN_CATALOG ||
	       id == IDC_PLUGIN_MORE || id == IDC_PLUGIN_ENABLE ||
	       id == IDC_PLUGIN_DISABLE || id == IDC_PLUGIN_UNINSTALL ||
	       id == IDC_PLUGIN_EMPTY_CATALOG;
}


void DrawButtonIcon(Gdiplus::Graphics& g, UINT id,
                    const Gdiplus::RectF& rc, Gdiplus::Color clr)
{
	const float w = rc.Width;
	const float h = rc.Height;
	Gdiplus::Pen pen(clr, 1.6f);
	pen.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound, Gdiplus::DashCapRound);
	Gdiplus::SolidBrush br(clr);

	switch (id)
	{
	case IDC_PLUGIN_RUN:
		{
			Gdiplus::PointF pts[3] = {
				Gdiplus::PointF(rc.X + w * 0.28f, rc.Y + h * 0.16f),
				Gdiplus::PointF(rc.X + w * 0.28f, rc.Y + h * 0.84f),
				Gdiplus::PointF(rc.X + w * 0.84f, rc.Y + h * 0.50f) };
			g.FillPolygon(&br, pts, 3);
		}
		break;
	case IDC_PLUGIN_CATALOG:
	case IDC_PLUGIN_EMPTY_CATALOG:
		{
			Gdiplus::RectF body(rc.X + w * 0.16f, rc.Y + h * 0.34f, w * 0.68f, h * 0.52f);
			g.DrawRectangle(&pen, body);
			g.DrawArc(&pen, rc.X + w * 0.30f, rc.Y + h * 0.08f, w * 0.40f, h * 0.52f, 180.0f, 180.0f);
		}
		break;
	case IDC_PLUGIN_MORE:
		{
			g.DrawLine(&pen, rc.X + w * 0.26f, rc.Y + h * 0.40f,
			           rc.X + w * 0.50f, rc.Y + h * 0.64f);
			g.DrawLine(&pen, rc.X + w * 0.50f, rc.Y + h * 0.64f,
			           rc.X + w * 0.74f, rc.Y + h * 0.40f);
		}
		break;
	case IDC_PLUGIN_ENABLE:
		{
			g.DrawLine(&pen, rc.X + w * 0.20f, rc.Y + h * 0.54f,
			           rc.X + w * 0.42f, rc.Y + h * 0.76f);
			g.DrawLine(&pen, rc.X + w * 0.42f, rc.Y + h * 0.76f,
			           rc.X + w * 0.82f, rc.Y + h * 0.28f);
		}
		break;
	case IDC_PLUGIN_DISABLE:
		{
			g.FillRectangle(&br, rc.X + w * 0.30f, rc.Y + h * 0.20f, w * 0.12f, h * 0.60f);
			g.FillRectangle(&br, rc.X + w * 0.58f, rc.Y + h * 0.20f, w * 0.12f, h * 0.60f);
		}
		break;
	case IDC_PLUGIN_UNINSTALL:
		{
			g.DrawLine(&pen, rc.X + w * 0.20f, rc.Y + h * 0.30f,
			           rc.X + w * 0.80f, rc.Y + h * 0.30f);
			g.DrawLine(&pen, rc.X + w * 0.40f, rc.Y + h * 0.18f,
			           rc.X + w * 0.60f, rc.Y + h * 0.18f);
			g.DrawRectangle(&pen, rc.X + w * 0.27f, rc.Y + h * 0.30f, w * 0.46f, h * 0.56f);
			g.DrawLine(&pen, rc.X + w * 0.42f, rc.Y + h * 0.44f,
			           rc.X + w * 0.42f, rc.Y + h * 0.72f);
			g.DrawLine(&pen, rc.X + w * 0.58f, rc.Y + h * 0.44f,
			           rc.X + w * 0.58f, rc.Y + h * 0.72f);
		}
		break;
	default:
		break;
	}
}



Gdiplus::Color MutedText(CSkinMgr* p)
{
	return p->IsDarkMode() ? p->m_clrText61_2 : p->m_clrText129;
}

Gdiplus::Color PillTextClr(CSkinMgr* p, bool bOff)
{
	if (bOff)
		return MutedText(p);
	return p->IsDarkMode() ? p->m_clrText61 : p->m_clrDlgBtnOk;
}



const int kDlgW        = 740;
const int kDlgH        = 510;
const int kHeadH       = 54;
const int kHintH       = 34;
const int kFootH       = 60;
const int kPadX        = 18;
const int kListHeaderH = 30;
const int kStateColW   = 140;
const int kVerColW     = 72;
const int kRowH        = 56;


inline int S(int n)
{
	return (int)(n * CSkinMgr::GetScreenDPIScale() + 0.5f);
}



LRESULT CALLBACK PluginListSubclassProc(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp,
                                        UINT_PTR , DWORD_PTR )
{
	if (msg == WM_NOTIFY)
	{
		LPNMHDR hdr = (LPNMHDR)lp;
		HWND hHeader = (HWND)::SendMessage(hWnd, LVM_GETHEADER, 0, 0);
		if (hdr != NULL && hdr->hwndFrom == hHeader && hdr->code == NM_CUSTOMDRAW)
		{
			LPNMCUSTOMDRAW cd = (LPNMCUSTOMDRAW)hdr;
			CSkinMgr* p = CSkinMgr::Get();
			if (cd->dwDrawStage == CDDS_PREPAINT)
			{
				return CDRF_NOTIFYITEMDRAW;
			}
			if (cd->dwDrawStage == CDDS_ITEMPREPAINT)
			{
				HBRUSH br = ::CreateSolidBrush(p->m_clrDlgTabBtnBgN.ToCOLORREF());
				::FillRect(cd->hdc, &cd->rc, br);
				::DeleteObject(br);
				::SetBkMode(cd->hdc, TRANSPARENT);
				::SetTextColor(cd->hdc, p->m_clrText36.ToCOLORREF());
				return CDRF_NEWFONT;
			}
		}
	}
	return ::DefSubclassProc(hWnd, msg, wp, lp);
}


bool CopyDirTree(const CString& src, const CString& dst)
{
	const int rc = ::SHCreateDirectoryExW(NULL, dst, NULL);
	if (rc != ERROR_SUCCESS && rc != ERROR_ALREADY_EXISTS && rc != ERROR_FILE_EXISTS)
		return false;

	CString strSrc = src;
	if (!strSrc.IsEmpty() && strSrc.Right(1) != _T("\\"))
		strSrc += _T("\\");
	CString strDst = dst;
	if (!strDst.IsEmpty() && strDst.Right(1) != _T("\\"))
		strDst += _T("\\");

	WIN32_FIND_DATAW fd;
	HANDLE hFind = ::FindFirstFileW(strSrc + _T("*"), &fd);
	if (hFind == INVALID_HANDLE_VALUE)
		return false;

	bool bOk = true;
	do
	{
		if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0)
			continue;

		const CString strFrom = strSrc + fd.cFileName;
		const CString strTo   = strDst + fd.cFileName;
		if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
		{
			if ((fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0)
				continue;
			if (!CopyDirTree(strFrom, strTo))
			{
				bOk = false;
				break;
			}
		}
		else if (!::CopyFileW(strFrom, strTo, FALSE))
		{
			bOk = false;
			break;
		}
	} while (::FindNextFileW(hFind, &fd));

	::FindClose(hFind);
	return bOk;
}

} 






namespace
{

using amdplugin::CatalogEntry;
using amdplugin::CatalogResult;
using amdplugin::FetchPluginCatalog;
using amdplugin::FetchPrivateCatalog;
using amdplugin::FetchTenantCatalog;
using amdplugin::InstalledPluginInfo;
using amdplugin::ParsedManifest;
using amdplugin::PluginCandidate;
using amdplugin::TaskPluginRequest;
using amdplugin::TaskPluginResult;

std::wstring WideUtf8(const std::string& s)
{
	if (s.empty())
		return std::wstring();
	const int n = ::MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), NULL, 0);
	std::wstring out((size_t)n, L'\0');
	::MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &out[0], n);
	return out;
}

std::string Utf8(const CString& s)
{
	if (s.IsEmpty())
		return std::string();
	const int n = ::WideCharToMultiByte(CP_UTF8, 0, s, s.GetLength(), NULL, 0, NULL, NULL);
	std::string out((size_t)n, '\0');
	::WideCharToMultiByte(CP_UTF8, 0, s, s.GetLength(), &out[0], n, NULL, NULL);
	return out;
}

CString GetCtlText(HWND h)
{
	CString s;
	::GetWindowTextW(h, s.GetBuffer(4096), 4096);
	s.ReleaseBuffer();
	return s;
}

bool ParseIntText(const CString& text, int& out)
{
	CString t = text;
	t.Trim();
	if (t.IsEmpty() || t.GetLength() > 12)
		return false;
	int i = (t[0] == L'-') ? 1 : 0;
	if (i >= t.GetLength())
		return false;
	for (int k = i; k < t.GetLength(); ++k)
	{
		if (t[k] < L'0' || t[k] > L'9')
			return false;
	}
	out = _wtoi((LPCTSTR)t);
	return true;
}

class CModalPopupWnd : public CWnd
{
public:
	BOOL CreatePopup(CWnd* pParent, const CString& title, int cx, int cy)
	{
		m_hFont = pParent ? (HFONT)::SendMessage(pParent->GetSafeHwnd(), WM_GETFONT, 0, 0) : NULL;
		if (m_hFont == NULL)
			m_hFont = (HFONT)::GetStockObject(DEFAULT_GUI_FONT);

		const CString cls = AfxRegisterWndClass(CS_DBLCLKS, ::LoadCursor(NULL, IDC_ARROW),
		                                        (HBRUSH)(COLOR_BTNFACE + 1), NULL);
		CRect rc(0, 0, cx, cy);
		if (pParent != NULL)
		{
			CRect pr;
			pParent->GetWindowRect(&pr);
			rc.OffsetRect(pr.CenterPoint().x - cx / 2, pr.CenterPoint().y - cy / 2);
		}
		return CreateEx(WS_EX_DLGMODALFRAME | WS_EX_CONTROLPARENT, (LPCTSTR)cls, title,
		                WS_POPUP | WS_CAPTION | WS_SYSMENU, rc, pParent, 0);
	}

	int RunModal()
	{
		CWnd* pParent = GetParent();
		CWnd* pDisable = pParent ? pParent->GetTopLevelParent() : NULL;
		if (pDisable != NULL)
			pDisable->EnableWindow(FALSE);
		ShowWindow(SW_SHOW);
		SetForegroundWindow();

		while (!m_done)
		{
			::MsgWaitForMultipleObjects(0, NULL, FALSE, 50, QS_ALLINPUT);
			MSG msg;
			while (::PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
			{
				if (msg.message == WM_QUIT)
				{
					OnCancel();		
					m_done = true;
					::PostQuitMessage((int)msg.wParam);
					break;
				}
				if (::IsDialogMessage(m_hWnd, &msg))
					continue;
				::TranslateMessage(&msg);
				::DispatchMessage(&msg);
			}
			if (!m_done && OnIdle())
				;	
		}

		if (pDisable != NULL)
			pDisable->EnableWindow(TRUE);
		return m_modalResult;
	}

	void EndModal(int code)
	{
		m_modalResult = code;
		m_done = true;
	}

protected:
	virtual void OnCancel() { EndModal(IDCANCEL); }
	virtual void OnOK() { EndModal(IDOK); }
	virtual bool OnIdle() { return false; }

	void ApplyFont(HWND h)
	{
		if (m_hFont != NULL)
			::SendMessage(h, WM_SETFONT, (WPARAM)m_hFont, TRUE);
	}

	bool m_done = false;
	int m_modalResult = IDCANCEL;
	HFONT m_hFont = NULL;

	afx_msg void OnClose() { OnCancel(); }
	afx_msg void OnCommandOk() { OnOK(); }
	afx_msg void OnCommandCancel() { OnCancel(); }

	DECLARE_MESSAGE_MAP()
};

BEGIN_MESSAGE_MAP(CModalPopupWnd, CWnd)
	ON_WM_CLOSE()
	ON_COMMAND(IDOK, &CModalPopupWnd::OnCommandOk)
	ON_COMMAND(IDCANCEL, &CModalPopupWnd::OnCommandCancel)
END_MESSAGE_MAP()



struct SettingRow
{
	std::string key;
	std::string type;			
	bool required = false;
	bool hasMin = false;
	bool hasMax = false;
	int minValue = 0;
	int maxValue = 0;
	std::vector<std::string> enumValues;
	HWND hLabel = NULL;
	HWND hCtrl = NULL;
	HWND hBrowse = NULL;
};

const UINT kBrowseIdBase = 2000;

class CPluginSettingsWnd : public CModalPopupWnd
{
public:
	bool CreateFor(CWnd* pParent, const ParsedManifest& man, const CString& pluginTitle);
	const std::string& Json() const { return m_json; }

protected:
	virtual void OnOK() override;
	virtual void OnCancel() override { EndModal(IDCANCEL); }

	afx_msg void OnBrowse(UINT nID);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pBar);

	DECLARE_MESSAGE_MAP()

private:
	bool Collect(std::string& out, CString& error);
	void Layout();

	std::vector<SettingRow> m_rows;
	int m_contentH = 0;
	int m_viewH = 0;
	int m_scroll = 0;
	std::string m_json;
};

BEGIN_MESSAGE_MAP(CPluginSettingsWnd, CModalPopupWnd)
	ON_COMMAND_RANGE(kBrowseIdBase, kBrowseIdBase + 999, &CPluginSettingsWnd::OnBrowse)
	ON_WM_VSCROLL()
END_MESSAGE_MAP()

bool CPluginSettingsWnd::CreateFor(CWnd* pParent, const ParsedManifest& man,
                                   const CString& pluginTitle)
{
	if (man.settingsSchemaJson.empty())
		return false;

	Json::Reader reader;
	Json::Value schema;
	if (!reader.parse(man.settingsSchemaJson, schema, false) || !schema.isObject())
		return false;
	const Json::Value& props = schema["properties"];
	if (!props.isObject())
		return false;
	const Json::Value::Members keys = props.getMemberNames();
	if (keys.empty() || keys.size() > 64)		
		return false;

	CString title = Lang(IDS_PLUGIN_MGR_SETTINGS_TITLE);
	if (!pluginTitle.IsEmpty())
		title += CString(L" - ") + pluginTitle;

	int contentH = 12;
	for (size_t i = 0; i < keys.size(); ++i)
	{
		const Json::Value& prop = props[keys[i]];
		if (!prop.isObject())
			continue;
		SettingRow row;
		row.key = keys[i];
		row.type = prop["type"].isString() ? prop["type"].asString() : "string";
		if (prop.isMember("enum") && prop["enum"].isArray())
			row.type = "enum";
		row.required = prop["required"].isBool() && prop["required"].asBool();
		row.hasMin = prop["minimum"].isInt();
		row.hasMax = prop["maximum"].isInt();
		if (row.hasMin) row.minValue = prop["minimum"].asInt();
		if (row.hasMax) row.maxValue = prop["maximum"].asInt();
		if (row.type == "enum")
		{
			const Json::Value& en = prop["enum"];
			for (Json::ArrayIndex k = 0; k < en.size() && k < 200; ++k)
			{
				if (en[k].isString())
					row.enumValues.push_back(en[k].asString());
				else if (en[k].isObject() && en[k]["value"].isString())
					row.enumValues.push_back(en[k]["value"].asString());
			}
		}
		m_rows.push_back(row);
		contentH += (row.type == "boolean" || row.type == "bool") ? 30 : 52;
	}
	if (m_rows.empty())
		return false;
	m_contentH = contentH + 12;

	const int cx = 560;
	m_viewH = (m_contentH > 600) ? 600 : m_contentH;
	const int cy = m_viewH + 56;
	if (!CreatePopup(pParent, title, cx, cy))
		return false;

	CRect rc;
	GetClientRect(&rc);

	int y = 12;
	for (size_t i = 0; i < m_rows.size(); ++i)
	{
		SettingRow& row = m_rows[i];
		const Json::Value& prop = props[row.key.c_str()];
		CString label = (LPCWSTR)WideUtf8(row.key).c_str();
		if (prop["title"].isString())
			label = (LPCWSTR)WideUtf8(prop["title"].asString()).c_str();
		if (row.required)
			label += L" *";

		const bool isBool = (row.type == "boolean" || row.type == "bool");
		if (isBool)
		{
			row.hCtrl = ::CreateWindowExW(0, L"BUTTON", (LPCWSTR)label,
				WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX,
				16, y, cx - 32, 24, m_hWnd, NULL, AfxGetInstanceHandle(), NULL);
			if (prop["default"].isBool() && prop["default"].asBool())
				::SendMessage(row.hCtrl, BM_SETCHECK, BST_CHECKED, 0);
			ApplyFont(row.hCtrl);
			y += 30;
			continue;
		}

		row.hLabel = ::CreateWindowExW(0, L"STATIC", (LPCWSTR)label,
			WS_CHILD | WS_VISIBLE | SS_LEFT,
			16, y, cx - 32, 18, m_hWnd, NULL, AfxGetInstanceHandle(), NULL);
		ApplyFont(row.hLabel);

		const bool hasBrowse = (row.type == "file" || row.type == "dir");
		const int editW = cx - 32 - (hasBrowse ? 94 : 0);
		const int ctrlY = y + 20;

		if (row.type == "enum")
		{
			row.hCtrl = ::CreateWindowExW(0, L"COMBOBOX", NULL,
				WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL,
				16, ctrlY, editW, 200, m_hWnd, NULL, AfxGetInstanceHandle(), NULL);
			for (size_t k = 0; k < row.enumValues.size(); ++k)
			{
				CString label2 = (LPCWSTR)WideUtf8(row.enumValues[k]).c_str();
				if (prop["enum"].isArray() && prop["enum"].size() > (Json::ArrayIndex)k)
				{
					const Json::Value& e = prop["enum"][(Json::ArrayIndex)k];
					if (e.isObject() && e["title"].isString())
						label2 = (LPCWSTR)WideUtf8(e["title"].asString()).c_str();
				}
				::SendMessageW(row.hCtrl, CB_ADDSTRING, 0, (LPARAM)(LPCWSTR)label2);
			}
			int sel = 0;
			if (prop["default"].isString())
			{
				const std::string def = prop["default"].asString();
				for (size_t k = 0; k < row.enumValues.size(); ++k)
					if (row.enumValues[k] == def) sel = (int)k;
			}
			::SendMessage(row.hCtrl, CB_SETCURSEL, sel, 0);
		}
		else
		{
			CString initial;
			if (prop["default"].isString())
				initial = (LPCWSTR)WideUtf8(prop["default"].asString()).c_str();
			else if (prop["default"].isInt())
				initial.Format(L"%d", prop["default"].asInt());
			row.hCtrl = ::CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", (LPCWSTR)initial,
				WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
				16, ctrlY, editW, 24, m_hWnd, NULL, AfxGetInstanceHandle(), NULL);
		}
		ApplyFont(row.hCtrl);

		if (hasBrowse)
		{
			row.hBrowse = ::CreateWindowExW(0, L"BUTTON",
				(LPCWSTR)Lang(IDS_PLUGIN_MGR_SETTINGS_BROWSE),
				WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
				16 + editW + 8, ctrlY, 86, 24, m_hWnd,
				(HMENU)(UINT_PTR)(kBrowseIdBase + i), AfxGetInstanceHandle(), NULL);
			ApplyFont(row.hBrowse);
		}
		y += 52;
	}

	if (m_contentH > m_viewH)
	{
		SCROLLINFO si = { sizeof(si) };
		si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
		si.nMin = 0;
		si.nMax = m_contentH - 1;
		si.nPage = m_viewH;
		si.nPos = 0;
		SetScrollInfo(SB_VERT, &si, TRUE);
	}
	else
	{
		ShowScrollBar(SB_VERT, FALSE);
	}

	::CreateWindowExW(0, L"BUTTON", L"OK",
		WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON,
		cx - 16 - 80 - 8 - 80, cy - 40, 80, 28, m_hWnd, (HMENU)IDOK,
		AfxGetInstanceHandle(), NULL);
	::CreateWindowExW(0, L"BUTTON", (LPCWSTR)Lang(IDS_PLUGIN_MGR_RUN_CANCEL),
		WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
		cx - 16 - 80, cy - 40, 80, 28, m_hWnd, (HMENU)IDCANCEL,
		AfxGetInstanceHandle(), NULL);

	if (HWND hOk = ::GetDlgItem(m_hWnd, IDOK))
	{
		::SetWindowTextW(hOk, (LPCWSTR)Lang(IDS_PLUGIN_MGR_OK));
		ApplyFont(hOk);
	}
	if (HWND hCancel = ::GetDlgItem(m_hWnd, IDCANCEL))
		ApplyFont(hCancel);

	
	for (size_t i = 0; i < m_rows.size(); ++i)
	{
		if (m_rows[i].hCtrl != NULL && m_rows[i].type != "boolean" &&
		    m_rows[i].type != "bool")
		{
			::SetFocus(m_rows[i].hCtrl);
			break;
		}
	}

	Layout();
	return true;
}

void CPluginSettingsWnd::Layout()
{
	if (!::IsWindow(m_hWnd))
		return;
	CRect rc;
	GetClientRect(&rc);
	const int cx = rc.Width();
	int y = 12 - m_scroll;
	for (size_t i = 0; i < m_rows.size(); ++i)
	{
		SettingRow& row = m_rows[i];
		const bool isBool = (row.type == "boolean" || row.type == "bool");
		if (isBool)
		{
			if (row.hCtrl) ::MoveWindow(row.hCtrl, 16, y, cx - 32, 24, TRUE);
			y += 30;
			continue;
		}
		if (row.hLabel) ::MoveWindow(row.hLabel, 16, y, cx - 32, 18, TRUE);
		const int editW = cx - 32 - (row.hBrowse ? 94 : 0);
		if (row.hCtrl) ::MoveWindow(row.hCtrl, 16, y + 20, editW, 24, TRUE);
		if (row.hBrowse) ::MoveWindow(row.hBrowse, 16 + editW + 8, y + 20, 86, 24, TRUE);
		y += 52;
	}
	if (HWND h = ::GetDlgItem(m_hWnd, IDOK))
		::MoveWindow(h, cx - 16 - 80 - 8 - 80, rc.Height() - 40, 80, 28, TRUE);
	if (HWND h = ::GetDlgItem(m_hWnd, IDCANCEL))
		::MoveWindow(h, cx - 16 - 80, rc.Height() - 40, 80, 28, TRUE);
}

void CPluginSettingsWnd::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pBar)
{
	const int maxScroll = (m_contentH > m_viewH) ? (m_contentH - m_viewH) : 0;
	switch (nSBCode)
	{
	case SB_LINEUP:   m_scroll -= 24; break;
	case SB_LINEDOWN: m_scroll += 24; break;
	case SB_PAGEUP:   m_scroll -= m_viewH; break;
	case SB_PAGEDOWN: m_scroll += m_viewH; break;
	case SB_THUMBTRACK:
	case SB_THUMBPOSITION:
	{
		SCROLLINFO si = { sizeof(si) };
		si.fMask = SIF_TRACKPOS;
		GetScrollInfo(SB_VERT, &si);
		m_scroll = si.nTrackPos;
		break;
	}
	default: break;
	}
	if (m_scroll < 0) m_scroll = 0;
	if (m_scroll > maxScroll) m_scroll = maxScroll;
	SetScrollPos(SB_VERT, m_scroll, TRUE);
	Layout();
}

void CPluginSettingsWnd::OnBrowse(UINT nID)
{
	const size_t idx = (size_t)(nID - kBrowseIdBase);
	if (idx >= m_rows.size())
		return;
	SettingRow& row = m_rows[idx];
	if (row.hCtrl == NULL)
		return;

	if (row.type == "dir")
	{
		CFolderPickerDialog dlg(NULL, 0, this);
		if (dlg.DoModal() == IDOK)
			::SetWindowTextW(row.hCtrl, (LPCWSTR)dlg.GetPathName());
	}
	else
	{
		CFileDialog dlg(TRUE, NULL, NULL, OFN_FILEMUSTEXIST | OFN_HIDEREADONLY,
		                Lang(IDS_PLUGIN_MGR_FILE_FILTER_ANY), this);
		if (dlg.DoModal() == IDOK)
			::SetWindowTextW(row.hCtrl, (LPCWSTR)dlg.GetPathName());
	}
}

bool CPluginSettingsWnd::Collect(std::string& out, CString& error)
{
	error.Empty();
	Json::Value settings(Json::objectValue);

	for (size_t i = 0; i < m_rows.size(); ++i)
	{
		SettingRow& row = m_rows[i];
		const bool isBool = (row.type == "boolean" || row.type == "bool");
		if (isBool)
		{
			settings[row.key] = (::SendMessage(row.hCtrl, BM_GETCHECK, 0, 0) == BST_CHECKED);
			continue;
		}

		if (row.type == "enum")
		{
			const int sel = (int)::SendMessage(row.hCtrl, CB_GETCURSEL, 0, 0);
			if (sel < 0 || sel >= (int)row.enumValues.size())
			{
				if (row.required)
				{
					error.Format((LPCTSTR)Lang(IDS_PLUGIN_MGR_SETTINGS_INVALID),
					             (LPCWSTR)WideUtf8(row.key).c_str(),
					             (LPCWSTR)Lang(IDS_PLUGIN_MGR_SETTINGS_REQUIRED));
					return false;
				}
				continue;
			}
			settings[row.key] = row.enumValues[(size_t)sel];
			continue;
		}

		const CString text = GetCtlText(row.hCtrl);
		CString trimmed = text;
		trimmed.Trim();
		if (trimmed.IsEmpty())
		{
			if (row.required)
			{
				error.Format((LPCTSTR)Lang(IDS_PLUGIN_MGR_SETTINGS_INVALID),
				             (LPCWSTR)WideUtf8(row.key).c_str(),
				             (LPCWSTR)Lang(IDS_PLUGIN_MGR_SETTINGS_REQUIRED));
				return false;
			}
			continue;
		}

		const bool isNumber = (row.type == "integer" || row.type == "number" || row.type == "int");
		if (isNumber)
		{
			int v = 0;
			if (!ParseIntText(trimmed, v))
			{
				error.Format((LPCTSTR)Lang(IDS_PLUGIN_MGR_SETTINGS_INVALID),
				             (LPCWSTR)WideUtf8(row.key).c_str(),
				             (LPCWSTR)Lang(IDS_PLUGIN_MGR_SETTINGS_NUMBER));
				return false;
			}
			if ((row.hasMin && v < row.minValue) || (row.hasMax && v > row.maxValue))
			{
				error.Format((LPCTSTR)Lang(IDS_PLUGIN_MGR_SETTINGS_INVALID),
				             (LPCWSTR)WideUtf8(row.key).c_str(),
				             (LPCWSTR)Lang(IDS_PLUGIN_MGR_SETTINGS_RANGE));
				return false;
			}
			settings[row.key] = v;
			continue;
		}

		if (row.type == "file")
		{
			const CString p = trimmed;
			if (::GetFileAttributesW(p) == INVALID_FILE_ATTRIBUTES)
			{
				error.Format((LPCTSTR)Lang(IDS_PLUGIN_MGR_SETTINGS_INVALID),
				             (LPCWSTR)WideUtf8(row.key).c_str(),
				             (LPCWSTR)Lang(IDS_PLUGIN_MGR_SETTINGS_FILE));
				return false;
			}
		}
		else if (row.type == "dir")
		{
			const CString p = trimmed;
			const DWORD attr = ::GetFileAttributesW(p);
			if (attr == INVALID_FILE_ATTRIBUTES || (attr & FILE_ATTRIBUTE_DIRECTORY) == 0)
			{
				error.Format((LPCTSTR)Lang(IDS_PLUGIN_MGR_SETTINGS_INVALID),
				             (LPCWSTR)WideUtf8(row.key).c_str(),
				             (LPCWSTR)Lang(IDS_PLUGIN_MGR_SETTINGS_DIR));
				return false;
			}
		}
		settings[row.key] = Utf8(trimmed);
	}

	Json::StreamWriterBuilder wb;
	wb["indentation"] = "";
	out = Json::writeString(wb, settings);
	return true;
}

void CPluginSettingsWnd::OnOK()
{
	CString error;
	if (!Collect(m_json, error))
	{
		AfxMessageBox(error, MB_ICONWARNING | MB_OK);
		return;
	}
	EndModal(IDOK);
}



const UINT kIdCancelBtn = 40000;

class CPluginProgressWnd : public CModalPopupWnd
{
public:
	bool CreateFor(CWnd* pParent, const CString& title)
	{
		if (!CreatePopup(pParent, title, 460, 160))
			return false;

		m_label.Create((LPCWSTR)Lang(IDS_PLUGIN_MGR_RUNNING),
			WS_CHILD | WS_VISIBLE | SS_LEFT, CRect(20, 18, 440, 44), this);
		m_bar.Create(WS_CHILD | WS_VISIBLE | PBS_SMOOTH, CRect(20, 52, 440, 74), this, 0);
		m_bar.SetRange(0, 100);
		m_bar.SetPos(0);
		m_bar.SendMessage(PBM_SETMARQUEE, TRUE, 30);

		m_btn.Create((LPCWSTR)Lang(IDS_PLUGIN_MGR_RUN_CANCEL),
			WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, CRect(360, 100, 440, 128), this, kIdCancelBtn);

		ApplyFont(m_label.GetSafeHwnd());
		ApplyFont(m_bar.GetSafeHwnd());
		ApplyFont(m_btn.GetSafeHwnd());
		return true;
	}

	TaskPluginResult RunTask(TaskPluginRequest req)
	{
		m_req = req;
		m_req.cancel = &m_cancel;
		m_req.progress = [this](int percent, const std::wstring& message)
		{
			m_percent = percent;
			std::lock_guard<std::mutex> lock(m_mutex);
			m_status = message;
		};

		m_thread = std::thread([this]()
		{
			m_result = amdplugin::RunTaskPlugin(m_req);
			m_finished = true;
		});

		RunModal();
		if (m_thread.joinable())
			m_thread.join();
		DestroyWindow();
		return m_result;
	}

protected:
	virtual void OnCancel() override
	{
		
		if (!m_finished.load())
		{
			m_cancel = true;
			m_btn.EnableWindow(FALSE);
			m_label.SetWindowText((LPCWSTR)Lang(IDS_PLUGIN_MGR_RUNNING));
		}
	}

	virtual bool OnIdle() override
	{
		if (m_finished.load())
		{
			EndModal(m_result.ok ? IDOK : IDCANCEL);
			return true;
		}

		const int percent = m_percent.load();
		if (percent >= 0)
		{
			m_bar.SendMessage(PBM_SETMARQUEE, FALSE, 0);
			m_bar.SetPos(percent);
			CString text;
			text.Format((LPCTSTR)Lang(IDS_PLUGIN_MGR_RUN_PROGRESS), percent);
			std::wstring status;
			{
				std::lock_guard<std::mutex> lock(m_mutex);
				status = m_status;
			}
			if (!status.empty())
				text += CString(L" - ") + CString(status.c_str());
			m_label.SetWindowText(text);
		}
		return false;
	}

	afx_msg void OnCancelBtn() { OnCancel(); }

	DECLARE_MESSAGE_MAP()

private:
	CStatic m_label;
	CProgressCtrl m_bar;
	CButton m_btn;
	std::thread m_thread;
	std::atomic<bool> m_cancel{ false };
	std::atomic<bool> m_finished{ false };
	std::atomic<int> m_percent{ -1 };
	std::mutex m_mutex;
	std::wstring m_status;
	TaskPluginRequest m_req;
	TaskPluginResult m_result;
};

BEGIN_MESSAGE_MAP(CPluginProgressWnd, CModalPopupWnd)
	ON_BN_CLICKED(kIdCancelBtn, &CPluginProgressWnd::OnCancelBtn)
END_MESSAGE_MAP()



const UINT kIdOpenFile = 40001;
const UINT kIdOpenDir = 40002;

class CPluginResultWnd : public CModalPopupWnd
{
public:
	void ShowResult(CWnd* pParent, const TaskPluginResult& result, const CString& outputDir)
	{
		m_result = result;
		m_outputDir = outputDir;

		if (!CreatePopup(pParent, Lang(IDS_PLUGIN_MGR_RESULT_TITLE), 540, 380))
			return;

		m_title.Create((LPCWSTR)Lang(IDS_PLUGIN_MGR_RESULT_FILES),
			WS_CHILD | WS_VISIBLE | SS_LEFT, CRect(20, 16, 500, 40), this);
		ApplyFont(m_title.GetSafeHwnd());

		m_list.Create(WS_CHILD | WS_VISIBLE | WS_BORDER | WS_VSCROLL | LBS_NOINTEGRALHEIGHT,
		              CRect(20, 44, 500, 280), this, 0);
		ApplyFont(m_list.GetSafeHwnd());
		for (size_t i = 0; i < result.outputs.size(); ++i)
			m_list.AddString((LPCWSTR)CString(CA2W(result.outputs[i].c_str(), CP_UTF8)));

		HWND hOpen = ::CreateWindowExW(0, L"BUTTON", (LPCWSTR)Lang(IDS_PLUGIN_MGR_OPEN_FILE),
			WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 20, 320, 100, 28, m_hWnd,
			(HMENU)kIdOpenFile, AfxGetInstanceHandle(), NULL);
		HWND hDir = ::CreateWindowExW(0, L"BUTTON", (LPCWSTR)Lang(IDS_PLUGIN_MGR_OPEN_DIR),
			WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 128, 320, 100, 28, m_hWnd,
			(HMENU)kIdOpenDir, AfxGetInstanceHandle(), NULL);
		HWND hDone = ::CreateWindowExW(0, L"BUTTON", (LPCWSTR)Lang(IDS_PLUGIN_MGR_DONE),
			WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON, 420, 320, 80, 28, m_hWnd,
			(HMENU)IDOK, AfxGetInstanceHandle(), NULL);
		ApplyFont(hOpen);
		ApplyFont(hDir);
		ApplyFont(hDone);

		RunModal();
		DestroyWindow();
	}

protected:
	afx_msg void OnOpenFile()
	{
		CString path;
		if (!m_result.copiedFiles.empty())
			path = m_result.copiedFiles[0].c_str();
		else if (!m_result.outputs.empty() && !m_result.outDir.empty())
			path = m_result.outDir.c_str() + CString(CA2W(m_result.outputs[0].c_str(), CP_UTF8));
		if (path.IsEmpty() || ::GetFileAttributesW(path) == INVALID_FILE_ATTRIBUTES)
		{
			AfxMessageBox(Lang(IDS_PLUGIN_MGR_SETTINGS_FILE), MB_ICONINFORMATION | MB_OK);
			return;
		}
		::ShellExecuteW(NULL, L"open", path, NULL, NULL, SW_SHOWNORMAL);
	}

	afx_msg void OnOpenDir()
	{
		CString dir;
		if (!m_result.copiedFiles.empty())
		{
			dir = m_result.copiedFiles[0].c_str();
			const int slash = dir.ReverseFind(_T('\\'));
			if (slash > 0) dir = dir.Left(slash);
		}
		else if (!m_outputDir.IsEmpty())
			dir = m_outputDir;
		else if (!m_result.outDir.empty())
			dir = m_result.outDir.c_str();
		if (dir.IsEmpty())
			return;
		::ShellExecuteW(NULL, L"open", dir, NULL, NULL, SW_SHOWNORMAL);
	}

	DECLARE_MESSAGE_MAP()

private:
	TaskPluginResult m_result;
	CString m_outputDir;
	CStatic m_title;
	CListBox m_list;
};

BEGIN_MESSAGE_MAP(CPluginResultWnd, CModalPopupWnd)
	ON_COMMAND(kIdOpenFile, &CPluginResultWnd::OnOpenFile)
	ON_COMMAND(kIdOpenDir, &CPluginResultWnd::OnOpenDir)
END_MESSAGE_MAP()



const UINT kIdCatalogSearch  = 5000;
const UINT kIdCatalogList    = 5001;
const UINT kIdCatalogInstall = 5002;
const UINT kIdCatalogRefresh = 5003;
const UINT kIdCatalogPublic  = 5004;
const UINT kIdCatalogPrivate = 5005;
const UINT kIdCatalogTenant  = 5006;

class CPluginCatalogWnd : public CModalPopupWnd
{
public:
	~CPluginCatalogWnd()
	{
		if (m_thread.joinable())
			m_thread.join();
	}

	bool CreateFor(CWnd* pParent)
	{
		if (!CreatePopup(pParent, Lang(IDS_PLUGIN_MGR_CATALOG), 780, 580))
			return false;

		m_status.Create((LPCWSTR)Lang(IDS_PLUGIN_CATALOG_LOADING),
			WS_CHILD | WS_VISIBLE | SS_LEFT, CRect(16, 14, 748, 36), this);

		m_search.Create(WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
			CRect(16, 42, 520, 68), this, kIdCatalogSearch);
		::SendMessage(m_search.GetSafeHwnd(), EM_SETCUEBANNER, TRUE,
			(LPARAM)(LPCWSTR)Lang(IDS_PLUGIN_CATALOG_SEARCH));

		
		HWND hPub = ::CreateWindowExW(0, L"BUTTON", (LPCWSTR)Lang(IDS_PLUGIN_CATALOG_PUBLIC),
			WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 540, 42, 76, 26, m_hWnd,
			(HMENU)kIdCatalogPublic, AfxGetInstanceHandle(), NULL);
		HWND hPriv = ::CreateWindowExW(0, L"BUTTON", (LPCWSTR)Lang(IDS_PLUGIN_CATALOG_PRIVATE),
			WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 622, 42, 76, 26, m_hWnd,
			(HMENU)kIdCatalogPrivate, AfxGetInstanceHandle(), NULL);
		HWND hTeam = ::CreateWindowExW(0, L"BUTTON", (LPCWSTR)Lang(IDS_PLUGIN_CATALOG_TENANT),
			WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 704, 42, 76, 26, m_hWnd,
			(HMENU)kIdCatalogTenant, AfxGetInstanceHandle(), NULL);
		ApplyFont(hPub);
		ApplyFont(hPriv);
		ApplyFont(hTeam);

		m_list.Create(WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
			CRect(16, 78, 748, 492), this, kIdCatalogList);
		m_list.SetExtendedStyle(m_list.GetExtendedStyle() | LVS_EX_FULLROWSELECT);
		m_list.InsertColumn(0, Lang(IDS_PLUGIN_CATALOG_COL_NAME), LVCFMT_LEFT, 300);
		m_list.InsertColumn(1, Lang(IDS_PLUGIN_CATALOG_COL_VERSION), LVCFMT_LEFT, 80);
		m_list.InsertColumn(2, Lang(IDS_PLUGIN_CATALOG_COL_CLASS), LVCFMT_LEFT, 60);
		m_list.InsertColumn(3, Lang(IDS_PLUGIN_CATALOG_COL_PERMS), LVCFMT_LEFT, 240);

		m_install.Create((LPCWSTR)Lang(IDS_PLUGIN_CATALOG_INSTALL),
			WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, CRect(620, 508, 748, 538), this,
			kIdCatalogInstall);
		m_refresh.Create((LPCWSTR)Lang(IDS_PLUGIN_CATALOG_REFRESH),
			WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, CRect(500, 508, 610, 538), this,
			kIdCatalogRefresh);
		::CreateWindowExW(0, L"BUTTON", (LPCWSTR)Lang(IDS_PLUGIN_MGR_DONE),
			WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 16, 508, 120, 30, m_hWnd,
			(HMENU)IDCANCEL, AfxGetInstanceHandle(), NULL);

		ApplyFont(m_status.GetSafeHwnd());
		ApplyFont(m_search.GetSafeHwnd());
		ApplyFont(m_list.GetSafeHwnd());
		ApplyFont(m_install.GetSafeHwnd());
		ApplyFont(m_refresh.GetSafeHwnd());
		if (HWND hClose = ::GetDlgItem(m_hWnd, IDCANCEL))
			ApplyFont(hClose);

		m_install.EnableWindow(FALSE);
		StartFetch();
		return true;
	}

protected:
	virtual void OnCancel() override
	{
		if (!m_loaded)
		{
			
			m_closePending = true;
			m_status.SetWindowText((LPCWSTR)Lang(IDS_PLUGIN_CATALOG_LOADING));
			return;
		}
		EndModal(IDCANCEL);
	}

	virtual bool OnIdle() override
	{
		if (m_finished.load() && !m_loaded)
		{
			if (m_thread.joinable())
				m_thread.join();
			m_loaded = true;

			if (!m_result.ok)
			{
				CString msg;
				msg.Format((LPCTSTR)Lang(IDS_PLUGIN_CATALOG_FAIL),
				           (LPCWSTR)m_result.error);
				m_status.SetWindowText(msg);
			}
			else
			{
				CString msg;
				msg.Format(L"%s: %d", (LPCWSTR)Lang(IDS_PLUGIN_MGR_CATALOG),
				           (int)m_result.entries.size());
				m_status.SetWindowText(msg);
				FillList();
			}
		}

		if (m_closePending && m_loaded)
		{
			EndModal(IDCANCEL);
			return true;
		}
		return false;
	}

	afx_msg void OnSearchChange() { FillList(); }

	afx_msg void OnRefresh()
	{
		if (!m_loaded)
			return;
		StartFetch();
	}

	afx_msg void OnPublic()
	{
		if (!m_loaded || m_source == 0)
			return;
		m_source = 0;
		StartFetch();
	}

	afx_msg void OnPrivate()
	{
		if (!m_loaded || m_source == 1)
			return;
		m_source = 1;
		StartFetch();
	}

	afx_msg void OnTenant()
	{
		if (!m_loaded || m_source == 2)
			return;
		m_source = 2;
		StartFetch();
	}

	afx_msg void OnSelChanged(NMHDR*, LRESULT* pResult)
	{
		const CatalogEntry* e = SelectedEntry();
		m_install.EnableWindow(e != NULL && e->Installable());
		*pResult = 0;
	}

	afx_msg void OnInstall()
	{
		const CatalogEntry* e = SelectedEntry();
		if (e == NULL)
			return;
		if (!e->Installable())
		{
			AfxMessageBox(Lang(IDS_PLUGIN_CATALOG_NOT_READY), MB_ICONINFORMATION | MB_OK);
			return;
		}

		
		if (e->strInstallKind.CompareNoCase(_T("portable")) == 0)
		{
			CString q;
			q.Format((LPCTSTR)Lang(IDS_PLUGIN_PORTABLE_CONFIRM),
			         (LPCWSTR)(e->strTitle.IsEmpty() ? e->strName : e->strTitle));
			if (AfxMessageBox(q, MB_ICONQUESTION | MB_YESNO) != IDYES)
				return;
			CWaitCursor wait;
			CString err;
			if (!amdplugin::InstallPortableTaskPackage(*e, err))
			{
				AfxMessageBox(err, MB_ICONERROR | MB_OK);
				return;
			}
			AfxMessageBox(Lang(IDS_PLUGIN_PORTABLE_OK), MB_ICONINFORMATION | MB_OK);
			EndModal(IDOK);
			return;
		}

		PluginCandidate c;
		c.strName = e->strName;
		c.strTitle = e->strTitle.IsEmpty() ? e->strName : e->strTitle;
		c.strExplain = e->strExplain;
		c.strVersion = e->strVersion;
		c.strDllSha = e->strDllSha;
		c.strPackFile = e->strPackFile;
		c.strPackSha = e->strPackSha;
		c.strPackSigAlg = e->strPackSigAlg;
		c.strPackSig = e->strPackSig;
		c.strPackDescriptor = e->strPackDescriptor;
		c.llPackSize = e->llPackSize;

		std::vector<PluginCandidate> items(1, c);
		CPluginInstallPromptDlg dlg(CPluginInstallPromptDlg::ModeInstall, items, this);
		if (dlg.DoModal() != IDOK)
			return;

		CString err;
		if (!StageInstall(items[0], err))
		{
			AfxMessageBox(err, MB_ICONERROR | MB_OK);
			return;
		}

		CPluginInstallPromptDlg dlgRestart(CPluginInstallPromptDlg::ModeRestart, items, this);
		if (dlgRestart.DoModal() != IDOK)
		{
			AbortPendingInstall(items);
			return;
		}

		CWnd* pTop = GetTopLevelParent();
		if (pTop != NULL)
			pTop->PostMessage(WM_CLOSE);
		EndModal(IDOK);
	}

	DECLARE_MESSAGE_MAP()

private:
	void StartFetch()
	{
		if (m_thread.joinable())
			m_thread.join();
		m_finished = false;
		m_loaded = false;
		m_result = CatalogResult();
		m_list.DeleteAllItems();
		m_view.clear();
		m_status.SetWindowText((LPCWSTR)Lang(IDS_PLUGIN_CATALOG_LOADING));
		const int source = m_source;
		m_thread = std::thread([this, source]()
		{
			if (source == 2)
				m_result = FetchTenantCatalog();
			else if (source == 1)
				m_result = FetchPrivateCatalog();
			else
				m_result = FetchPluginCatalog();
			m_finished = true;
		});
	}

	void FillList()
	{
		if (!::IsWindow(m_list.GetSafeHwnd()))
			return;
		CString filter;
		m_search.GetWindowText(filter);
		filter.MakeLower();
		filter.Trim();

		m_list.DeleteAllItems();
		m_view.clear();
		int row = 0;
		for (size_t i = 0; i < m_result.entries.size(); ++i)
		{
			const CatalogEntry& e = m_result.entries[i];
			CString hay = e.strName + L" " + e.strTitle + L" " + e.strExplain;
			hay.MakeLower();
			if (!filter.IsEmpty() && hay.Find(filter) < 0)
				continue;

			const int r = m_list.InsertItem(row, e.strTitle.IsEmpty() ? e.strName : e.strTitle);
			m_list.SetItemText(r, 1, e.strVersion);
			m_list.SetItemText(r, 2, e.strClassName);
			CString perms;
			for (size_t k = 0; k < e.permissions.size(); ++k)
			{
				if (k) perms += L", ";
				perms += (LPCWSTR)CString(CA2W(e.permissions[k].c_str(), CP_UTF8));
			}
			m_list.SetItemText(r, 3, perms);
			m_list.SetItemData(r, (DWORD_PTR)i);
			m_view.push_back(i);
			++row;
		}

		if (row == 0)
			m_status.SetWindowText((LPCWSTR)Lang(IDS_PLUGIN_CATALOG_EMPTY));
		m_install.EnableWindow(FALSE);
	}

	const CatalogEntry* SelectedEntry() const
	{
		const int row = m_list.GetNextItem(-1, LVNI_SELECTED);
		if (row < 0)
			return NULL;
		const DWORD_PTR idx = m_list.GetItemData(row);
		if (idx >= m_result.entries.size())
			return NULL;
		return &m_result.entries[(size_t)idx];
	}

	CStatic m_status;
	CEdit m_search;
	CListCtrl m_list;
	CButton m_install;
	CButton m_refresh;
	std::thread m_thread;
	std::atomic<bool> m_finished{ false };
	bool m_loaded = false;
	bool m_closePending = false;
	int m_source = 0;		
	mutable CatalogResult m_result;
	std::vector<size_t> m_view;
};

BEGIN_MESSAGE_MAP(CPluginCatalogWnd, CModalPopupWnd)
	ON_EN_CHANGE(kIdCatalogSearch, &CPluginCatalogWnd::OnSearchChange)
	ON_BN_CLICKED(kIdCatalogInstall, &CPluginCatalogWnd::OnInstall)
	ON_BN_CLICKED(kIdCatalogRefresh, &CPluginCatalogWnd::OnRefresh)
	ON_BN_CLICKED(kIdCatalogPublic, &CPluginCatalogWnd::OnPublic)
	ON_BN_CLICKED(kIdCatalogPrivate, &CPluginCatalogWnd::OnPrivate)
	ON_BN_CLICKED(kIdCatalogTenant, &CPluginCatalogWnd::OnTenant)
	ON_NOTIFY(LVN_ITEMCHANGED, kIdCatalogList, &CPluginCatalogWnd::OnSelChanged)
END_MESSAGE_MAP()

bool PickInputFiles(CWnd* pParent, std::vector<CString>& out)
{
	out.clear();
	const DWORD nMax = 64 * 1024;
	std::vector<wchar_t> buf(nMax, 0);
	CFileDialog dlg(TRUE, NULL, NULL,
	                OFN_FILEMUSTEXIST | OFN_HIDEREADONLY | OFN_ALLOWMULTISELECT | OFN_EXPLORER,
	                Lang(IDS_PLUGIN_MGR_FILE_FILTER_ANY), pParent);
	dlg.m_ofn.lpstrFile = buf.data();
	dlg.m_ofn.nMaxFile = nMax;
	if (dlg.DoModal() != IDOK)
		return false;
	POSITION pos = dlg.GetStartPosition();
	while (pos != NULL)
	{
		const CString path = dlg.GetNextPathName(pos);
		if (!path.IsEmpty())
			out.push_back(path);
	}
	return !out.empty();
}

bool PickOutputDir(CWnd* pParent, const std::vector<CString>& inputs, CString& out)
{
	CString start;
	if (!inputs.empty())
	{
		start = inputs[0];
		const int slash = start.ReverseFind(_T('\\'));
		if (slash > 0) start = start.Left(slash);
	}
	CFolderPickerDialog dlg(start.IsEmpty() ? NULL : (LPCTSTR)start, 0, pParent);
	if (dlg.DoModal() != IDOK)
		return false;
	out = dlg.GetPathName();
	return !out.IsEmpty();
}

} 

bool amdplugin::RunTaskPluginInteractive(CWnd* pParent, const CString& pluginId,
                                         const std::vector<CString>& initialInputs,
                                         const CString& initialOutputDir)
{
	const std::vector<InstalledPluginInfo> all = ListInstalledPlugins();
	const InstalledPluginInfo* info = NULL;
	for (size_t i = 0; i < all.size(); ++i)
	{
		if (all[i].name.CompareNoCase(pluginId) == 0)
		{
			info = &all[i];
			break;
		}
	}
	if (info == NULL)
	{
		AfxMessageBox(Lang(IDS_PLUGIN_RUN_NONE), MB_ICONINFORMATION | MB_OK);
		return false;
	}

	ParsedManifest man;
	std::string reason;
	ParseManifestUnverified(std::wstring((LPCWSTR)info->dir), man, reason);

	std::string settingsJson = "{}";
	CPluginSettingsWnd settingsDlg;
	if (settingsDlg.CreateFor(pParent, man, info->title))
	{
		const int nRc = settingsDlg.RunModal();
		settingsDlg.DestroyWindow();
		if (nRc != IDOK)
			return false;
		settingsJson = settingsDlg.Json();
	}

	std::vector<CString> inputs = initialInputs;
	if (inputs.empty() && !PickInputFiles(pParent, inputs))
		return false;

	CString outputDir = initialOutputDir;
	if (outputDir.IsEmpty() && !PickOutputDir(pParent, inputs, outputDir))
		return false;

	TaskPluginRequest req;
	req.pluginId = std::wstring((LPCWSTR)pluginId);
	for (size_t i = 0; i < inputs.size(); ++i)
		req.inputs.push_back(std::wstring((LPCWSTR)inputs[i]));
	req.outputDir = std::wstring((LPCWSTR)outputDir);
	req.settingsJson = settingsJson;
	req.timeoutMs = 60 * 1000;

	TaskPluginResult result;
	{
		CPluginProgressWnd progress;
		if (!progress.CreateFor(pParent, Lang(IDS_PLUGIN_MGR_RUNNING)))
			return false;
		result = progress.RunTask(req);
	}

	if (!result.ok && result.outputConflict)
	{
		if (AfxMessageBox(Lang(IDS_PLUGIN_MGR_OVERWRITE_ASK),
		                  MB_ICONQUESTION | MB_YESNO) == IDYES)
		{
			req.overwriteOutputs = true;
			CPluginProgressWnd progress;
			if (progress.CreateFor(pParent, Lang(IDS_PLUGIN_MGR_RUNNING)))
				result = progress.RunTask(req);
		}
	}

	if (result.cancelled)
	{
		AfxMessageBox(Lang(IDS_PLUGIN_MGR_RUN_CANCELLED), MB_ICONINFORMATION | MB_OK);
		return false;
	}
	if (!result.ok)
	{
		AfxMessageBox((LPCWSTR)WideUtf8(result.message).c_str(), MB_ICONERROR | MB_OK);
		return false;
	}

	CPluginResultWnd resultWnd;
	resultWnd.ShowResult(pParent, result, outputDir);
	return true;
}

void amdplugin::RunTaskPluginForFile(CWnd* pParent, const CString& inputPath)
{
	if (inputPath.IsEmpty() || ::GetFileAttributesW(inputPath) == INVALID_FILE_ATTRIBUTES)
	{
		AfxMessageBox(Lang(IDS_PLUGIN_RUN_NEED_SAVE), MB_ICONINFORMATION | MB_OK);
		return;
	}

	std::vector<InstalledPluginInfo> plugins;
	const std::vector<InstalledPluginInfo> all = ListInstalledPlugins();
	for (size_t i = 0; i < all.size(); ++i)
	{
		if (all[i].enabled && all[i].className.CompareNoCase(_T("B")) == 0)
			plugins.push_back(all[i]);
	}
	if (plugins.empty())
	{
		AfxMessageBox(Lang(IDS_PLUGIN_RUN_NONE), MB_ICONINFORMATION | MB_OK);
		return;
	}

	CString pluginId = plugins[0].name;
	if (plugins.size() > 1)
	{
		CMenu menu;
		menu.CreatePopupMenu();
		for (size_t i = 0; i < plugins.size(); ++i)
			menu.AppendMenu(MF_STRING, (UINT_PTR)(i + 1), (LPCTSTR)plugins[i].title);
		CPoint pt;
		::GetCursorPos(&pt);
		const int cmd = (int)menu.TrackPopupMenu(TPM_RETURNCMD | TPM_RIGHTBUTTON,
		                                          pt.x, pt.y, pParent);
		if (cmd <= 0)
			return;
		pluginId = plugins[(size_t)(cmd - 1)].name;
	}

	std::vector<CString> inputs;
	inputs.push_back(inputPath);
	RunTaskPluginInteractive(pParent, pluginId, inputs, CString());
}

BOOL CPluginManagerDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	CDialogEx::OnInitDialog();

	
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	
	SetWindowText(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PLUGIN_MGR_TITLE));

	
	
	
	CRect rcWnd, rcClient;
	GetWindowRect(&rcWnd);
	GetClientRect(&rcClient);
	SetWindowPos(NULL, 0, 0,
		S(kDlgW) + (rcWnd.Width() - rcClient.Width()),
		S(kDlgH) + (rcWnd.Height() - rcClient.Height()),
		SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);

	CreateDynamicControls();
	LayoutControls();
	ReloadList();
	ApplySkinToControls();
	CenterWindow();
	return TRUE;
}

void CPluginManagerDlg::CreateDynamicControls()
{
	if (!::IsWindow(m_list.GetSafeHwnd()))
	{
		
		
		
		
		const DWORD dwStyle = WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SINGLESEL
			| LVS_SHOWSELALWAYS | LVS_NOCOLUMNHEADER | LVS_OWNERDRAWFIXED;
		if (!m_list.Create(dwStyle, CRect(0, 0, 0, 0), this, IDC_PLUGIN_LIST))
			return;						
		m_list.SetExtendedStyle(m_list.GetExtendedStyle()
			| LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
		m_list.SetFont(GetFont());

		
		m_rowImages.Create(1, S(kRowH), ILC_COLOR32, 1, 1);
		m_list.SetImageList(&m_rowImages, LVSIL_SMALL);
	}

	auto ensure = [this](UINT id, const CString& text)
	{
		HWND h = ::GetDlgItem(m_hWnd, id);
		if (h == NULL)
		{
			h = ::CreateWindowExW(0, L"BUTTON", (LPCWSTR)text,
				WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
				0, 0, 0, 0, m_hWnd, (HMENU)(UINT_PTR)id,
				::AfxGetInstanceHandle(), NULL);
		}
		if (h != NULL)
			::SendMessage(h, WM_SETFONT,
				(WPARAM)::SendMessage(m_hWnd, WM_GETFONT, 0, 0), TRUE);
	};
	ensure(IDC_PLUGIN_RUN, Lang(IDS_PLUGIN_MGR_RUN_SHORT));
	ensure(IDC_PLUGIN_CATALOG, Lang(IDS_PLUGIN_MGR_CATALOG));

	if (!::IsWindow(m_btnMore.GetSafeHwnd()))
	{
		CString csMore = Lang(IDS_PLUGIN_MGR_MORE);
		m_btnMore.Create(csMore, WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
		                 CRect(0, 0, 0, 0), this, IDC_PLUGIN_MORE);
	}
	m_btnMore.SetFont(GetFont());

	if (!::IsWindow(m_btnEmptyCatalog.GetSafeHwnd()))
		m_btnEmptyCatalog.Create(Lang(IDS_PLUGIN_MGR_OPEN_CATALOG),
			WS_CHILD | BS_PUSHBUTTON, CRect(0, 0, 0, 0), this, IDC_PLUGIN_EMPTY_CATALOG);
	m_btnEmptyCatalog.SetFont(GetFont());
}

void CPluginManagerDlg::LayoutControls()
{
	CRect rc;
	GetClientRect(&rc);

	const int pad        = S(kPadX);
	const int headerTop  = S(kHeadH + kHintH);
	const int headerH    = S(kListHeaderH);
	const int gap        = S(6);

	auto widthOf = [this](UINT id, int minW) -> int
	{
		HWND h = ::GetDlgItem(m_hWnd, id);
		if (h == NULL)
			return S(minW);
		CString s;
		CWnd::FromHandle(h)->GetWindowText(s);

		
		
		CSkinMgr* p = CSkinMgr::Get();
		CClientDC dc(this);
		Gdiplus::Graphics g(dc.GetSafeHdc());
		int tw = 0, th = 0;
		CSkinMgr::MeasureText2(g, s, p->m_csFontMain, p->m_fDlgBtnOKFontSize,
		                       Gdiplus::FontStyleRegular, 10000, tw, th);
		const int nIcon = ButtonHasIcon(id) ? S(20) : 0;   
		return max(S(minW), tw + S(20) + nIcon);           
	};

	
	
	const int wRun     = widthOf(IDC_PLUGIN_RUN, 64);
	const int wCat     = widthOf(IDC_PLUGIN_CATALOG, 96);
	const int wMore    = widthOf(IDC_PLUGIN_MORE, 64);
	const int wEnable  = widthOf(IDC_PLUGIN_ENABLE, 60);
	const int wDisable = widthOf(IDC_PLUGIN_DISABLE, 60);
	const int wUninst  = widthOf(IDC_PLUGIN_UNINSTALL, 60);
	const int wClose   = widthOf(IDCANCEL, 64);
	const int leftW    = wRun + gap + wCat + gap + wMore;
	const int rightW   = wEnable + gap + wDisable + gap + wUninst + gap + wClose;
	const int availW   = rc.Width() - 2 * pad;

	m_bFootWrap = (leftW + rightW + S(16) > availW);
	m_nFootH    = m_bFootWrap ? S(100) : S(kFootH);

	const int footTop    = rc.Height() - m_nFootH;
	const int listTop    = headerTop + headerH;
	const int listBottom = footTop - S(14);
	const int listH      = max(0, listBottom - listTop);
	const int listW      = max(0, rc.Width() - 2 * pad);

	if (::IsWindow(m_list.GetSafeHwnd()))
	{
		m_list.MoveWindow(pad, listTop, listW, listH);
		while (m_list.DeleteColumn(0)) {}
		const int nameW = max(S(160), listW - S(kStateColW) - S(kVerColW));
		m_list.InsertColumn(0, Lang(IDS_PLUGIN_MGR_COL_NAME), LVCFMT_LEFT, nameW);
		m_list.InsertColumn(1, Lang(IDS_PLUGIN_MGR_COL_STATE), LVCFMT_LEFT, S(kStateColW));
		m_list.InsertColumn(2, Lang(IDS_PLUGIN_MGR_COL_VERSION), LVCFMT_LEFT, S(kVerColW));
	}

	m_rcTitleBar.SetRect(0, 0, rc.Width(), S(kHeadH));
	m_rcCloseBtn.SetRect(rc.Width() - S(42), S(12), rc.Width() - S(12), S(42));

	const int row1 = footTop + (m_bFootWrap ? S(8) : (S(kFootH) - S(30)) / 2);
	const int row2 = footTop + (m_bFootWrap ? S(54) : (S(kFootH) - S(30)) / 2);

	auto placeL = [&](UINT id, int x, int top, int minW) -> int
	{
		const int w = widthOf(id, minW);
		if (HWND h = ::GetDlgItem(m_hWnd, id))
			::MoveWindow(h, x, top, w, S(30), TRUE);
		return x + w;
	};
	auto placeR = [&](UINT id, int right, int top, int minW) -> int
	{
		const int w = widthOf(id, minW);
		if (HWND h = ::GetDlgItem(m_hWnd, id))
			::MoveWindow(h, right - w, top, w, S(30), TRUE);
		return right - w;
	};

	
	int x = pad;
	x = placeL(IDC_PLUGIN_RUN, x, row1, 64) + gap;
	x = placeL(IDC_PLUGIN_CATALOG, x, row1, 96) + gap;
	placeL(IDC_PLUGIN_MORE, x, row1, 64);

	
	int r = rc.Width() - pad;
	r = placeR(IDCANCEL, r, row2, 64);
	r = placeR(IDC_PLUGIN_UNINSTALL, r - gap, row2, 60);
	r = placeR(IDC_PLUGIN_DISABLE, r - gap, row2, 60);
	placeR(IDC_PLUGIN_ENABLE, r - gap, row2, 60);

	if (::IsWindow(m_btnEmptyCatalog.GetSafeHwnd()))
	{
		const int w = widthOf(IDC_PLUGIN_EMPTY_CATALOG, 110);
		const int cy = (headerTop + listBottom) / 2;
		m_btnEmptyCatalog.MoveWindow((rc.Width() - w) / 2, cy + S(46), w, S(30), TRUE);
	}
}

void CPluginManagerDlg::UpdateActionButtons()
{
	amdplugin::InstalledPluginInfo info;
	const bool has = SelectedInfo(info);
	const bool removed = has && HasName(m_removed, info.name);
	const bool bB = has && info.className.CompareNoCase(_T("B")) == 0;

	auto set = [this](UINT id, bool on)
	{
		if (HWND h = ::GetDlgItem(m_hWnd, id))
			::EnableWindow(h, on ? TRUE : FALSE);
	};
	set(IDC_PLUGIN_RUN,     has && !removed && info.enabled && bB);
	set(IDC_PLUGIN_ENABLE,  has && !removed && !info.enabled);
	set(IDC_PLUGIN_DISABLE, has && !removed && info.enabled);
	set(IDC_PLUGIN_UNINSTALL, has && !removed);
}

void CPluginManagerDlg::UpdateHotRow(int nRow)
{
	if (nRow == m_nHotRow)
		return;
	auto invalidateRow = [this](int r)
	{
		if (r < 0 || r >= m_list.GetItemCount())
			return;
		CRect rc;
		if (m_list.GetItemRect(r, &rc, LVIR_BOUNDS))
			m_list.InvalidateRect(&rc);
	};
	invalidateRow(m_nHotRow);
	m_nHotRow = nRow;
	invalidateRow(m_nHotRow);
}

void CPluginManagerDlg::ApplySkinToControls()
{
	
	
	for (CWnd* p = GetWindow(GW_CHILD); p != NULL; p = p->GetNextWindow())
	{
		wchar_t szClass[32] = { 0 };
		::GetClassNameW(p->GetSafeHwnd(), szClass, 32);
		if (_wcsicmp(szClass, L"Button") == 0)
		{
			LONG style = (LONG)::GetWindowLongPtr(p->GetSafeHwnd(), GWL_STYLE);
			if ((style & BS_TYPEMASK) != BS_OWNERDRAW)
			{
				::SetWindowLongPtr(p->GetSafeHwnd(), GWL_STYLE,
				                   (style & ~(LONG)BS_TYPEMASK) | BS_OWNERDRAW);
			}
			::SetWindowSubclass(p->GetSafeHwnd(), &PluginButtonHoverProc, 3, (DWORD_PTR)this);
			p->Invalidate();
		}
	}

	if (::IsWindow(m_list.GetSafeHwnd()))
	{
		CSkinMgr* p = CSkinMgr::Get();
		const Gdiplus::Color listBg = p->IsDarkMode() ? p->m_clrDlgEditBgCold : p->m_clrDlgEditBg;
		m_list.SetBkColor(listBg.ToCOLORREF());
		m_list.SetTextBkColor(listBg.ToCOLORREF());
		m_list.SetTextColor(p->m_clrText36.ToCOLORREF());
		::SetWindowSubclass(m_list.GetSafeHwnd(), &PluginListSubclassProc, 1, 0);
		::SetWindowSubclass(m_list.GetSafeHwnd(), &PluginListHoverProc, 2, (DWORD_PTR)this);
		m_list.Invalidate();
		HWND hHeader = (HWND)::SendMessage(m_list.GetSafeHwnd(), LVM_GETHEADER, 0, 0);
		if (hHeader != NULL)
		{
			
			
			BOOL bDark = p->IsDarkMode();
			::SetWindowTheme(hHeader, bDark ? L"DarkMode_Explorer" : L"", bDark ? NULL : L"");
			::InvalidateRect(hHeader, NULL, TRUE);
		}
	}
}

HBRUSH CPluginManagerDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	CSkinMgr* p = CSkinMgr::Get();
	if (pDC != NULL)
	{
		pDC->SetTextColor(p->m_clrText36.ToCOLORREF());
		pDC->SetBkColor(p->m_clrDlgBg.ToCOLORREF());
	}
	return p->GetDlgBgBrush();
}

BOOL CPluginManagerDlg::OnEraseBkgnd(CDC* )
{
	return TRUE;		
}

void CPluginManagerDlg::OnPaint()
{
	CPaintDC dc(this);
	CRect rc;
	GetClientRect(&rc);
	if (rc.Width() <= 0 || rc.Height() <= 0)
		return;

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rc.Width(), rc.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);

	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);
	CSkinMgr* p = CSkinMgr::Get();

	CSkinMgr::FilleRect(g, rc, p->m_clrDlgBg, TRUE);
	DrawTitleBar(g, rc);

	
	const int hintTop = S(kHeadH);
	DrawInfoIcon(g, S(kPadX), hintTop + (S(kHintH) - S(14)) / 2, p->m_clrText129);
	CSkinMgr::DrawText(g, Lang(IDS_PLUGIN_MGR_HINT),
		Gdiplus::RectF((Gdiplus::REAL)(S(kPadX) + S(20)), (Gdiplus::REAL)hintTop,
		               (Gdiplus::REAL)(rc.Width() - 2 * S(kPadX) - S(20)), (Gdiplus::REAL)S(kHintH)),
		FALSE, TRUE, TRUE, MutedText(p),
		p->m_csFontMain, 9.f, Gdiplus::FontStyleRegular);

	if (m_items.empty())
		DrawEmptyState(g);
	else
		DrawListHeader(g);

	
	if (!m_bFootWrap)
	if (HWND hEnable = ::GetDlgItem(m_hWnd, IDC_PLUGIN_ENABLE))
	{
		CRect rcEnable;
		::GetWindowRect(hEnable, &rcEnable);
		ScreenToClient(&rcEnable);
		const int xSep = rcEnable.left - S(12);
		CSkinMgr::DrawLine(g, p->m_clrDlgBlockBorder, 1,
			xSep, rcEnable.top + S(4), xSep, rcEnable.bottom - S(4));
	}

	dc.BitBlt(0, 0, rc.Width(), rc.Height(), &memDC, 0, 0, SRCCOPY);
	memDC.SelectObject(pOldBmp);
}

void CPluginManagerDlg::DrawTitleBar(Gdiplus::Graphics& g, const CRect& rcClient)
{
	CSkinMgr* p = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, m_rcTitleBar, p->m_clrDlgTitleBarBg, TRUE);

	const int pad = S(kPadX);
	CRect rcIco(pad, S(14), pad + S(26), S(14) + S(26));
	CSkinMgr::DrawRoundRect(g, rcIco, (float)S(7), 1.f,
		p->m_clrDlgTabBtnBgN, TRUE, p->m_clrDlgTabBtnBgN);
	DrawPlugIcon(g, CRect(rcIco.left + S(5), rcIco.top + S(5),
	                      rcIco.right - S(5), rcIco.bottom - S(5)), p->m_clrDlgBtnOk);

	CSkinMgr::DrawText(g, Lang(IDS_PLUGIN_MGR_TITLE),
		Gdiplus::RectF((Gdiplus::REAL)(rcIco.right + S(8)), 0.f,
		               (Gdiplus::REAL)max(0, m_rcCloseBtn.left - rcIco.right - S(16)),
		               (Gdiplus::REAL)S(kHeadH)),
		FALSE, TRUE, TRUE, p->m_clrText36,
		p->m_csFontMain, 10.5f, Gdiplus::FontStyleBold);

	if (m_bHoverCloseBtn || m_bClickCloseBtn)
	{
		CSkinMgr::DrawRoundRect(g, m_rcCloseBtn, (float)S(6), 1.f,
			p->m_clrDlgBtnHov, TRUE,
			m_bClickCloseBtn ? p->m_clrDlgBtnSel : p->m_clrDlgBtnHov);
	}
	const int inset = S(10);
	Gdiplus::Pen pen(m_bHoverCloseBtn ? p->m_clrText61 : p->m_clrText129, 1.6f);
	pen.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound, Gdiplus::DashCapRound);
	g.DrawLine(&pen, (float)(m_rcCloseBtn.left + inset), (float)(m_rcCloseBtn.top + inset),
	           (float)(m_rcCloseBtn.right - inset), (float)(m_rcCloseBtn.bottom - inset));
	g.DrawLine(&pen, (float)(m_rcCloseBtn.right - inset), (float)(m_rcCloseBtn.top + inset),
	           (float)(m_rcCloseBtn.left + inset), (float)(m_rcCloseBtn.bottom - inset));

	CSkinMgr::DrawLine(g, p->m_clrDlgSep, 1, 0, m_rcTitleBar.bottom - 1,
	                   rcClient.Width(), m_rcTitleBar.bottom - 1);
}

void CPluginManagerDlg::DrawListHeader(Gdiplus::Graphics& g)
{
	CRect rc;
	GetClientRect(&rc);
	CRect rcHeader(S(kPadX), S(kHeadH + kHintH),
	               rc.Width() - S(kPadX), S(kHeadH + kHintH) + S(kListHeaderH));
	if (rcHeader.Width() <= 0)
		return;

	CSkinMgr* p = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcHeader, p->m_clrDlgTabBtnBgN, TRUE);
	CSkinMgr::DrawLine(g, p->m_clrDlgBlockBorder, 1, rcHeader.left, rcHeader.bottom - 1,
	                   rcHeader.right, rcHeader.bottom - 1);

	const int nameW = max(S(160), rcHeader.Width() - S(kStateColW) - S(kVerColW));
	const int x[3] = { rcHeader.left + S(14), rcHeader.left + nameW,
	                   rcHeader.left + nameW + S(kStateColW) };
	const int w[3] = { max(0, nameW - S(14)), S(kStateColW), S(kVerColW) };
	const UINT ids[3] = { IDS_PLUGIN_MGR_COL_NAME, IDS_PLUGIN_MGR_COL_STATE,
	                      IDS_PLUGIN_MGR_COL_VERSION };
	for (int i = 0; i < 3; ++i)
	{
		CSkinMgr::DrawText(g, Lang(ids[i]),
			Gdiplus::RectF((Gdiplus::REAL)x[i], (Gdiplus::REAL)(rcHeader.top + S(4)),
			               (Gdiplus::REAL)w[i], (Gdiplus::REAL)(rcHeader.Height() - S(4))),
			FALSE, TRUE, TRUE, MutedText(p),
			p->m_csFontMain, 8.25f, Gdiplus::FontStyleRegular);
	}
}

void CPluginManagerDlg::DrawEmptyState(Gdiplus::Graphics& g)
{
	CRect rc;
	GetClientRect(&rc);
	const int footH = (m_nFootH > 0) ? m_nFootH : S(kFootH);
	CRect card(S(kPadX), S(kHeadH + kHintH),
	           rc.Width() - S(kPadX), rc.Height() - footH - S(14));
	if (card.Width() <= 0 || card.Height() <= 0)
		return;

	CSkinMgr* p = CSkinMgr::Get();
	CSkinMgr::DrawRoundRect(g, card, (float)S(8), 1.f,
		p->m_clrDlgEditBorderN, TRUE, p->m_clrDlgEditBg);

	const int cx = (card.left + card.right) / 2;
	const int cy = (card.top + card.bottom) / 2;
	CRect rcIco(cx - S(32), cy - S(92), cx + S(32), cy - S(28));
	CSkinMgr::DrawRoundRect(g, rcIco, (float)S(16), 1.f,
		p->m_clrDlgTabBtnBgN, TRUE, p->m_clrDlgTabBtnBgN);
	DrawPlugIcon(g, CRect(rcIco.left + S(17), rcIco.top + S(17),
	                      rcIco.right - S(17), rcIco.bottom - S(17)), p->m_clrDlgBtnOk);

	CSkinMgr::DrawText(g, Lang(IDS_PLUGIN_MGR_EMPTY),
		Gdiplus::RectF((Gdiplus::REAL)(card.left + S(20)), (Gdiplus::REAL)(cy - S(18)),
		               (Gdiplus::REAL)(card.Width() - S(40)), (Gdiplus::REAL)S(24)),
		TRUE, TRUE, TRUE, p->m_clrText61,
		p->m_csFontMain, 10.5f, Gdiplus::FontStyleBold);

	CSkinMgr::DrawText(g, Lang(IDS_PLUGIN_MGR_EMPTY_SUB),
		Gdiplus::RectF((Gdiplus::REAL)(card.left + S(20)), (Gdiplus::REAL)(cy + S(8)),
		               (Gdiplus::REAL)(card.Width() - S(40)), (Gdiplus::REAL)S(40)),
		TRUE, FALSE, FALSE, MutedText(p),
		p->m_csFontMain, 9.f, Gdiplus::FontStyleRegular);
}

void CPluginManagerDlg::DrawInfoIcon(Gdiplus::Graphics& g, int x, int y, Gdiplus::Color clr)
{
	Gdiplus::Pen pen(clr, 1.3f);
	g.DrawEllipse(&pen, (float)x + 0.7f, (float)y + 0.7f, (float)S(12) + 0.6f,
	              (float)S(12) + 0.6f);
	Gdiplus::SolidBrush br(clr);
	g.FillEllipse(&br, (float)x + S(6), (float)y + S(3), (float)S(2), (float)S(2));
	g.DrawLine(&pen, (float)x + S(7), (float)y + S(6), (float)x + S(7), (float)y + S(10));
}

void CPluginManagerDlg::DrawPlugIcon(Gdiplus::Graphics& g, const CRect& rc, Gdiplus::Color clr)
{
	if (rc.Width() <= 0 || rc.Height() <= 0)
		return;
	Gdiplus::Pen pen(clr, 1.7f);
	pen.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound, Gdiplus::DashCapRound);
	const float cx = (rc.left + rc.right) * 0.5f;
	const float y0 = (float)rc.top;
	const float y1 = (float)rc.bottom;
	const float h  = y1 - y0;
	g.DrawLine(&pen, cx - h * 0.22f, y0, cx - h * 0.22f, y0 + h * 0.26f);
	g.DrawLine(&pen, cx + h * 0.22f, y0, cx + h * 0.22f, y0 + h * 0.26f);
	g.DrawRectangle(&pen, cx - h * 0.34f, y0 + h * 0.24f, h * 0.68f, h * 0.50f);
	g.DrawLine(&pen, cx, y0 + h * 0.74f, cx, y1);
}

void CPluginManagerDlg::DrawListRow(LPDRAWITEMSTRUCT lp)
{
	const int idx = (int)lp->itemID;
	if (idx < 0 || idx >= (int)m_items.size())
		return;

	const amdplugin::InstalledPluginInfo& info = m_items[idx];
	CDC* pDC = CDC::FromHandle(lp->hDC);
	CRect rc = lp->rcItem;
	CSkinMgr* p = CSkinMgr::Get();

	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);

	const bool bSel = (SelectedRow() == idx);
	const bool bHot = (!bSel && idx == m_nHotRow);
	const Gdiplus::Color rowBg = p->IsDarkMode() ? p->m_clrDlgEditBgCold : p->m_clrDlgEditBg;
	CSkinMgr::FilleRect(g, rc,
		bSel ? p->m_clrNavAnnotItemBgHov
		     : (bHot ? p->m_clrDlgTabBtnBgHov : rowBg), TRUE);
	if (bSel)
	{
		CRect bar(rc.left, rc.top, rc.left + S(2), rc.bottom);
		CSkinMgr::FilleRect(g, bar, p->m_clrDlgBtnOk, TRUE);
	}
	CSkinMgr::DrawLine(g, p->m_clrDlgSep, 1, rc.left, rc.bottom - 1, rc.right, rc.bottom - 1);

	
	const int iconSize = S(30);
	CRect rcIco(rc.left + S(14), rc.top + (rc.Height() - iconSize) / 2,
	            rc.left + S(14) + iconSize, rc.top + (rc.Height() - iconSize) / 2 + iconSize);
	CSkinMgr::DrawRoundRect(g, rcIco, (float)S(8), 1.f,
		p->m_clrDlgTabBtnBgN, TRUE, p->m_clrDlgTabBtnBgN);
	DrawPlugIcon(g, CRect(rcIco.left + S(6), rcIco.top + S(6),
	                      rcIco.right - S(6), rcIco.bottom - S(6)), p->m_clrDlgBtnOk);

	const int nameW = max(S(160), rc.Width() - S(kStateColW) - S(kVerColW));
	const int textX = rcIco.right + S(10);
	const int textR = rc.left + nameW - S(8);

	
	CString arrBadge[2];
	int nBadge = 0;
	if (info.className.CompareNoCase(_T("B")) == 0)
		arrBadge[nBadge++] = Lang(IDS_PLUGIN_KIND_SANDBOX);
	if (info.userLocal)
		arrBadge[nBadge++] = Lang(IDS_PLUGIN_KIND_LOCAL_SHORT);

	const CString csTitle = info.title.IsEmpty() ? info.name : info.title;
	int titleNat = 0, titleH = 0;
	CSkinMgr::MeasureText2(g, csTitle, p->m_csFontMain, 9.75f,
	                       Gdiplus::FontStyleRegular, 10000, titleNat, titleH);
	const int avail = max(0, textR - textX);

	const int badgeH = S(16);
	int badgeTotal = 0;
	int bw[2] = { 0, 0 };
	for (int i = 0; i < nBadge; ++i)
	{
		int tw = 0, th = 0;
		CSkinMgr::MeasureText2(g, arrBadge[i], p->m_csFontMain, 7.5f,
		                       Gdiplus::FontStyleRegular, 10000, tw, th);
		bw[i] = tw + S(10);
		badgeTotal += bw[i] + (i ? S(4) : 0);
	}
	
	const int roomW = max(0, avail - (nBadge > 0 ? badgeTotal + S(6) : 0));
	const int titleW = min(titleNat, roomW);
	int bx = (nBadge > 0 && titleNat <= roomW)
		? textX + titleNat + S(6)
		: textR - badgeTotal;
	for (int i = 0; i < nBadge; ++i)
	{
		if (bx < textX)
			break;
		CRect rb(bx, rc.top + S(10), bx + bw[i], rc.top + S(10) + badgeH);
		CSkinMgr::DrawRoundRect(g, rb, (float)S(3), 1.f,
			p->m_clrDlgEditBorderN, FALSE, p->m_clrDlgEditBorderN);
		CSkinMgr::DrawText(g, arrBadge[i],
			Gdiplus::RectF((Gdiplus::REAL)rb.left, (Gdiplus::REAL)rb.top,
			               (Gdiplus::REAL)rb.Width(), (Gdiplus::REAL)rb.Height()),
			TRUE, TRUE, TRUE, MutedText(p),
			p->m_csFontMain, 7.5f, Gdiplus::FontStyleRegular);
		bx += bw[i] + S(4);
	}

	CSkinMgr::DrawText(g, csTitle,
		Gdiplus::RectF((Gdiplus::REAL)textX, (Gdiplus::REAL)(rc.top + S(8)),
		               (Gdiplus::REAL)titleW, (Gdiplus::REAL)S(22)),
		FALSE, TRUE, TRUE, p->m_clrText61,
		p->m_csFontMain, 9.75f, Gdiplus::FontStyleRegular);

	
	CSkinMgr::DrawText(g, info.name,
		Gdiplus::RectF((Gdiplus::REAL)textX, (Gdiplus::REAL)(rc.top + S(29)),
		               (Gdiplus::REAL)max(0, textR - textX), (Gdiplus::REAL)S(16)),
		FALSE, TRUE, TRUE, MutedText(p),
		p->m_csFontMain, 8.f, Gdiplus::FontStyleRegular);

	
	CString csState = info.enabled
		? Lang(IDS_PLUGIN_STATE_ON) : Lang(IDS_PLUGIN_STATE_OFF);
	bool bOff = !info.enabled;
	if (HasName(m_removed, info.name))
	{
		csState = Lang(IDS_PLUGIN_MGR_UNINSTALL_PENDING);
		bOff = true;
	}
	else if (HasName(m_changedNames, info.name))
	{
		csState += L" · ";
		csState += Lang(IDS_PLUGIN_MGR_PENDING);
	}

	int tw = 0, th = 0;
	CSkinMgr::MeasureText2(g, csState, p->m_csFontMain, 8.f,
	                       Gdiplus::FontStyleRegular, 10000, tw, th);
	const int pillW = tw + S(12) + S(6) + S(4);
	const int pillH = S(22);
	const int stateX = rc.left + nameW + S(2);
	const int pillY = rc.top + (rc.Height() - pillH) / 2;
	CRect rcPill(stateX, pillY, stateX + pillW, pillY + pillH);
	CSkinMgr::DrawRoundRect(g, rcPill, (float)(pillH / 2), 1.f,
		bOff ? p->m_clrDlgBtnCold : p->m_clrDlgTabBtnBgN, TRUE,
		bOff ? p->m_clrDlgBtnCold : p->m_clrDlgTabBtnBgN);
	const Gdiplus::Color pillText = PillTextClr(p, bOff);
	Gdiplus::SolidBrush dotBr(pillText);
	g.FillEllipse(&dotBr, (float)(rcPill.left + S(6)),
	              (float)(pillY + pillH / 2 - S(3)), (float)S(6), (float)S(6));
	CSkinMgr::DrawText(g, csState,
		Gdiplus::RectF((Gdiplus::REAL)(rcPill.left + S(16)), (Gdiplus::REAL)rcPill.top,
		               (Gdiplus::REAL)max(0, rcPill.Width() - S(18)), (Gdiplus::REAL)rcPill.Height()),
		FALSE, TRUE, TRUE, pillText,
		p->m_csFontMain, 8.f, Gdiplus::FontStyleRegular);

	
	if (!info.version.IsEmpty())
	{
		CSkinMgr::DrawText(g, info.version,
			Gdiplus::RectF((Gdiplus::REAL)(rc.left + nameW + S(kStateColW)),
			               (Gdiplus::REAL)rc.top, (Gdiplus::REAL)S(kVerColW), (Gdiplus::REAL)rc.Height()),
			FALSE, TRUE, TRUE, MutedText(p),
			p->m_csFontMain, 9.f, Gdiplus::FontStyleRegular);
	}
}

void CPluginManagerDlg::OnNMItemChanged(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMLISTVIEW p = (LPNMLISTVIEW)pNMHDR;
	if (p != NULL && (p->uChanged & LVIF_STATE) &&
	    ((p->uNewState ^ p->uOldState) & LVIS_SELECTED))
	{
		UpdateActionButtons();
		if (::IsWindow(m_list.GetSafeHwnd()))
			m_list.Invalidate(FALSE);
	}
	if (pResult != NULL)
		*pResult = 0;
}

void CPluginManagerDlg::OnDrawItem(int , LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	if (lpDrawItemStruct == NULL)
		return;
	if (lpDrawItemStruct->CtlType == ODT_LISTVIEW)
	{
		DrawListRow(lpDrawItemStruct);
		return;
	}
	if (lpDrawItemStruct->CtlType != ODT_BUTTON)
		return;

	CDC* pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	CRect rc = lpDrawItemStruct->rcItem;
	CSkinMgr* p = CSkinMgr::Get();
	const BOOL bDisabled = (lpDrawItemStruct->itemState & ODS_DISABLED) ? TRUE : FALSE;
	const BOOL bPressed = (lpDrawItemStruct->itemState & ODS_SELECTED) ? TRUE : FALSE;
	const bool bHover = (m_hoverButtons.find(lpDrawItemStruct->hwndItem) != m_hoverButtons.end());
	const UINT id = lpDrawItemStruct->CtlID;

	
	const bool bPrimary = (id == IDCANCEL || id == IDC_PLUGIN_EMPTY_CATALOG);
	const bool bDanger  = (id == IDC_PLUGIN_UNINSTALL);

	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);

	Gdiplus::Color clrFill = bDisabled ? p->m_clrDlgBtnCold
		: (bPressed ? p->m_clrDlgBtnSel
		            : (bHover ? p->m_clrDlgBtnHov : p->m_clrDlgBtnN));
	Gdiplus::Color clrBorder = bDisabled ? p->m_clrDlgBlockBorder : p->m_clrDlgEditBorderN;
	Gdiplus::Color clrText = bDisabled ? p->m_clrDlgBtnCancelTextDisable : p->m_clrDlgBtnCancelText;

	if (bPrimary && !bDisabled)
	{
		clrFill = bHover ? p->m_clrDlgBtnOkHov : p->m_clrDlgBtnOk;
		clrBorder = bHover ? p->m_clrDlgBtnOkHov : p->m_clrDlgBtnOk;
		clrText = bHover ? p->m_clrDlgBtnOkTextHov : p->m_clrDlgBtnOkText;
	}
	else if (bPrimary && bDisabled)
	{
		clrText = p->m_clrDlgBtnOkTextDisable;
	}
	else if (bDanger)
	{
		clrText = bDisabled ? p->m_clrDlgBtnCancelTextDisable : p->m_clrDlgBtnOk_Red;
		clrBorder = Gdiplus::Color(120, p->m_clrDlgBtnOk_Red.GetR(),
		                           p->m_clrDlgBtnOk_Red.GetG(),
		                           p->m_clrDlgBtnOk_Red.GetB());
	}
	g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
	CSkinMgr::DrawRoundRect(g, rc, (float)S(6), 1.f, clrBorder, TRUE, clrFill);

	CString csText;
	GetDlgItemText(lpDrawItemStruct->CtlID, csText);
	int tw = 0, th = 0;
	CSkinMgr::MeasureText2(g, csText, p->m_csFontMain, p->m_fDlgBtnOKFontSize,
	                       Gdiplus::FontStyleRegular, 10000, tw, th);
	const bool bIcon = ButtonHasIcon(id);
	const int iconSz = bIcon ? S(14) : 0;
	const int gap = bIcon ? S(6) : 0;
	const int total = iconSz + gap + tw;
	int x0 = rc.left + (rc.Width() - total) / 2;
	if (x0 < rc.left + S(6)) x0 = rc.left + S(6);
	if (bIcon)
		DrawButtonIcon(g, id,
			Gdiplus::RectF((Gdiplus::REAL)x0,
			               (Gdiplus::REAL)(rc.top + (rc.Height() - iconSz) / 2),
			               (Gdiplus::REAL)iconSz, (Gdiplus::REAL)iconSz),
			clrText);
	Gdiplus::RectF rf((Gdiplus::REAL)(x0 + iconSz + gap), (Gdiplus::REAL)rc.top,
	                  (Gdiplus::REAL)(tw + 2), (Gdiplus::REAL)rc.Height());
	CSkinMgr::DrawText(g, csText, rf, FALSE, TRUE, TRUE, clrText,
	                   p->m_csFontMain, p->m_fDlgBtnOKFontSize, Gdiplus::FontStyleRegular);
}

void CPluginManagerDlg::SetButtonHover(HWND hWnd, bool bHover)
{
	if (hWnd == NULL)
		return;
	bool bChanged = false;
	if (bHover)
		bChanged = m_hoverButtons.insert(hWnd).second;
	else
		bChanged = (m_hoverButtons.erase(hWnd) != 0);
	if (bChanged)
		::InvalidateRect(hWnd, NULL, TRUE);
}

void CPluginManagerDlg::ReloadList()
{
	if (!::IsWindow(m_list.GetSafeHwnd()))
		return;

	
	const CString csPrev = SelectedName();

	m_list.DeleteAllItems();
	m_nHotRow = -1;
	m_items = amdplugin::ListInstalledPlugins();

	for (size_t i = 0; i < m_items.size(); ++i)
	{
		const int nRow = m_list.InsertItem((int)i, m_items[i].title.IsEmpty()
			? m_items[i].name : m_items[i].title);
		
		m_list.SetItemData(nRow, (DWORD_PTR)i);
	}

	
	const bool bEmpty = m_items.empty();
	m_list.ShowWindow(bEmpty ? SW_HIDE : SW_SHOW);
	if (::IsWindow(m_btnEmptyCatalog.GetSafeHwnd()))
		m_btnEmptyCatalog.ShowWindow(bEmpty ? SW_SHOW : SW_HIDE);

	if (!bEmpty)
	{
		int nSel = 0;
		for (size_t i = 0; i < m_items.size(); ++i)
		{
			if (!csPrev.IsEmpty() && m_items[i].name.CompareNoCase(csPrev) == 0)
			{
				nSel = (int)i;
				break;
			}
		}
		m_list.SetItemState(nSel, LVIS_SELECTED | LVIS_FOCUSED,
			LVIS_SELECTED | LVIS_FOCUSED);
		m_list.Invalidate(FALSE);
	}

	UpdateActionButtons();
	Invalidate(FALSE);
}

int CPluginManagerDlg::SelectedRow() const
{
	if (!::IsWindow(m_list.GetSafeHwnd()))
		return -1;
	POSITION pos = m_list.GetFirstSelectedItemPosition();
	if (pos == NULL)
		return -1;
	return m_list.GetNextSelectedItem(pos);
}

CString CPluginManagerDlg::SelectedName() const
{
	const int nRow = SelectedRow();
	if (nRow < 0 || nRow >= (int)m_items.size())
		return CString();
	return m_items[nRow].name;
}

bool CPluginManagerDlg::SelectedInfo(amdplugin::InstalledPluginInfo& out) const
{
	const int nRow = SelectedRow();
	if (nRow < 0 || nRow >= (int)m_items.size())
		return false;
	out = m_items[nRow];
	return true;
}

void CPluginManagerDlg::ShowActionsMenu(CPoint ptScreen, bool bIncludeRun)
{
	amdplugin::InstalledPluginInfo info;
	const bool has     = SelectedInfo(info);
	const bool removed = has && HasName(m_removed, info.name);
	const bool bB      = has && info.className.CompareNoCase(_T("B")) == 0;
	const bool bRun    = has && !removed && info.enabled && bB;

	CMenu menu;
	menu.CreatePopupMenu();
	UINT id = 1;
	if (bIncludeRun)
		menu.AppendMenu(MF_STRING | (bRun ? 0 : MF_GRAYED), id++,
		                (LPCTSTR)Lang(IDS_PLUGIN_MGR_RUN));
	menu.AppendMenu(MF_STRING, id++, (LPCTSTR)Lang(IDS_PLUGIN_MGR_IMPORT));
	menu.AppendMenu(MF_STRING | (has && !removed ? 0 : MF_GRAYED), id++,
	                (LPCTSTR)Lang(IDS_PLUGIN_MGR_OPEN_DIR));
	menu.AppendMenu(MF_SEPARATOR);
	menu.AppendMenu(MF_STRING, id++, (LPCTSTR)Lang(IDS_PLUGIN_MGR_REFRESH));
	menu.AppendMenu(MF_STRING, id++, (LPCTSTR)Lang(IDS_PLUGIN_MGR_CHECK));

	const UINT nCmd = menu.TrackPopupMenu(TPM_RETURNCMD | TPM_RIGHTBUTTON,
		ptScreen.x, ptScreen.y, this);
	if (nCmd == 0)
		return;

	
	const UINT nImport = bIncludeRun ? 2 : 1;
	const UINT nFolder = bIncludeRun ? 3 : 2;
	const UINT nRefresh = bIncludeRun ? 4 : 3;
	const UINT nCheck   = bIncludeRun ? 5 : 4;
	if (bIncludeRun && nCmd == 1)
		RunSelectedTaskPlugin();
	else if (nCmd == nImport)
		ImportLocalPlugin();
	else if (nCmd == nFolder)
		OpenSelectedPluginDir();
	else if (nCmd == nRefresh)
		ReloadList();
	else if (nCmd == nCheck)
	{
		
		CWnd* pMain = AfxGetMainWnd();
		if (pMain != NULL && ::IsWindow(pMain->GetSafeHwnd()))
			amdplugin::CheckMyPluginsAsync(pMain->GetSafeHwnd(), true);
	}
}

void CPluginManagerDlg::OnContextMenu(CWnd* pWnd, CPoint point)
{
	if (pWnd != &m_list)
	{
		CDialogEx::OnContextMenu(pWnd, point);
		return;
	}

	CPoint pt = point;
	m_list.ScreenToClient(&pt);
	LVHITTESTINFO ht = {};
	ht.pt = pt;
	const int nRow = m_list.HitTest(&ht);
	if (nRow >= 0)
		m_list.SetItemState(nRow, LVIS_SELECTED | LVIS_FOCUSED,
		                    LVIS_SELECTED | LVIS_FOCUSED);
	ShowActionsMenu(point, true);
}

void CPluginManagerDlg::OnMore()
{
	CRect rcBtn;
	m_btnMore.GetWindowRect(&rcBtn);
	ShowActionsMenu(CPoint(rcBtn.left, rcBtn.bottom + S(2)), false);
}

BOOL CPluginManagerDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg != NULL && pMsg->message == WM_LBUTTONDOWN)
	{
		CPoint pt;
		::GetCursorPos(&pt);
		CPoint ptClient = pt;
		ScreenToClient(&ptClient);
		
		if (m_rcTitleBar.PtInRect(ptClient) && !m_rcCloseBtn.PtInRect(ptClient))
			PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(pt.x, pt.y));
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}

void CPluginManagerDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bClickCloseBtn = m_rcCloseBtn.PtInRect(point) ? true : false;
	if (m_bHoverCloseBtn != m_bClickCloseBtn)
	{
		m_bHoverCloseBtn = m_bClickCloseBtn;
		InvalidateRect(&m_rcCloseBtn);
	}
	CDialogEx::OnLButtonDown(nFlags, point);
}

void CPluginManagerDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	const bool bHit = m_bClickCloseBtn && m_rcCloseBtn.PtInRect(point);
	m_bClickCloseBtn = false;
	m_bHoverCloseBtn = m_rcCloseBtn.PtInRect(point) ? true : false;
	InvalidateRect(&m_rcCloseBtn);
	if (bHit)
	{
		OnCancel();
		return;
	}
	CDialogEx::OnLButtonUp(nFlags, point);
}

void CPluginManagerDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	const bool bHover = m_rcCloseBtn.PtInRect(point) ? true : false;
	if (bHover != m_bHoverCloseBtn)
	{
		m_bHoverCloseBtn = bHover;
		InvalidateRect(&m_rcCloseBtn);
	}
	CDialogEx::OnMouseMove(nFlags, point);
}

void CPluginManagerDlg::ImportLocalPlugin()
{
	CFolderPickerDialog dlg(NULL, 0, this);
	if (dlg.DoModal() != IDOK)
		return;

	const CString strSrc = dlg.GetPathName();
	amdplugin::ParsedManifest man;
	std::string reason;
	if (!amdplugin::InspectLocalPluginPackage(std::wstring((LPCWSTR)strSrc), man, reason))
	{
		CString strFmt = Lang(IDS_PLUGIN_MGR_IMPORT_INVALID);
		CString strMsg;
		strMsg.Format((LPCTSTR)strFmt, (LPCWSTR)CString(CA2W(reason.c_str(), CP_UTF8)));
		AfxMessageBox(strMsg, MB_ICONERROR | MB_OK);
		return;
	}
	if (man.className != "B")
	{
		AfxMessageBox(Lang(IDS_PLUGIN_MGR_IMPORT_B_ONLY), MB_ICONWARNING | MB_OK);
		return;
	}

	CString strPerms;
	for (size_t i = 0; i < man.permissions.size(); ++i)
	{
		if (i) strPerms += L", ";
		strPerms += CString(CA2W(man.permissions[i].c_str(), CP_UTF8));
	}
	if (strPerms.IsEmpty())
		strPerms = Lang(IDS_PLUGIN_MGR_PERMS_NONE);

	const CString strRoot = amdplugin::UserPluginsRoot();
	if (strRoot.IsEmpty())
	{
		AfxMessageBox(Lang(IDS_PLUGIN_MGR_NO_USER_DIR), MB_ICONERROR | MB_OK);
		return;
	}
	const CString strDest = strRoot + CString(CA2W(man.id.c_str(), CP_UTF8));

	
	std::vector<std::string> addedPerms;
	std::string oldKeyId;
	bool haveOldMan = false;
	if (::GetFileAttributesW(strDest) != INVALID_FILE_ATTRIBUTES)
	{
		amdplugin::ParsedManifest oldMan;
		std::string oldReason;
		if (amdplugin::ParseManifestUnverified(std::wstring((LPCWSTR)strDest), oldMan, oldReason))
		{
			haveOldMan = true;
			oldKeyId = oldMan.publisherKeyId;
			for (size_t i = 0; i < man.permissions.size(); ++i)
			{
				bool seen = false;
				for (size_t k = 0; k < oldMan.permissions.size(); ++k)
				{
					if (oldMan.permissions[k] == man.permissions[i])
					{
						seen = true;
						break;
					}
				}
				if (!seen)
					addedPerms.push_back(man.permissions[i]);
			}
		}
	}

	CString strFmt = Lang(IDS_PLUGIN_MGR_IMPORT_PROMPT);
	CString strMsg;
	strMsg.Format((LPCTSTR)strFmt,
		(LPCWSTR)CString(CA2W(man.id.c_str(), CP_UTF8)),
		(LPCWSTR)CString(CA2W(man.version.c_str(), CP_UTF8)),
		(LPCWSTR)CString(CA2W(man.publisherId.c_str(), CP_UTF8)),
		(LPCWSTR)CString(CA2W(man.publisherKeyId.c_str(), CP_UTF8)),
		(LPCWSTR)strPerms);
	if (!addedPerms.empty())
	{
		CString addList;
		for (size_t i = 0; i < addedPerms.size(); ++i)
		{
			if (i) addList += L", ";
			addList += CString(CA2W(addedPerms[i].c_str(), CP_UTF8));
		}
		strMsg += CString(L"\n\n") + Lang(IDS_PLUGIN_MGR_PERM_ADDED) + CString(L"\n") + addList;
	}
	if (haveOldMan && !oldKeyId.empty() && oldKeyId != man.publisherKeyId)
	{
		CString line;
		line.Format((LPCTSTR)Lang(IDS_PLUGIN_MGR_KEY_CHANGED),
		            (LPCWSTR)CString(CA2W(oldKeyId.c_str(), CP_UTF8)),
		            (LPCWSTR)CString(CA2W(man.publisherKeyId.c_str(), CP_UTF8)));
		strMsg += CString(L"\n\n") + line;
	}
#ifdef _DEBUG
	strMsg += Lang(IDS_PLUGIN_MGR_DEBUG_NO_SIG);
#endif
	if (AfxMessageBox(strMsg, MB_ICONWARNING | MB_YESNO) != IDYES)
		return;

	std::string err;
	bool bTrusted = false;
	if (!man.publisherKeyId.empty() && !man.publisherPublicKey.empty())
	{
		bTrusted = amdplugin::AddTrustedPublisher(man.publisherKeyId, man.publisherPublicKey,
		                                          man.publisherId, err);
	}
	if (!bTrusted)
	{
#ifdef _DEBUG
		
		amdplugin::LogText(CString(L"[plugin] 本地导入：Debug 未写信任库，继续（") +
		                   CString(CA2W(err.c_str(), CP_UTF8)) + L"）");
#else
		CString strFmt = Lang(IDS_PLUGIN_MGR_TRUST_FAIL);
		CString strMsg;
		strMsg.Format((LPCTSTR)strFmt, (LPCWSTR)CString(CA2W(err.c_str(), CP_UTF8)));
		AfxMessageBox(strMsg, MB_ICONERROR | MB_OK);
		return;
#endif
	}

	if (::GetFileAttributesW(strDest) != INVALID_FILE_ATTRIBUTES)
	{
		CString strFmt = Lang(IDS_PLUGIN_MGR_OVERWRITE);
		CString strQ;
		strQ.Format((LPCTSTR)strFmt, (LPCWSTR)strDest);
		if (AfxMessageBox(strQ, MB_ICONQUESTION | MB_YESNO) != IDYES)
			return;
		amdplugin::RemoveDirTree(strDest);
	}

	if (!CopyDirTree(strSrc, strDest))
	{
		AfxMessageBox(Lang(IDS_PLUGIN_MGR_COPY_FAIL), MB_ICONERROR | MB_OK);
		return;
	}

	ReloadList();
	AfxMessageBox(Lang(IDS_PLUGIN_MGR_IMPORT_OK), MB_ICONINFORMATION | MB_OK);
}

void CPluginManagerDlg::RunSelectedTaskPlugin()
{
	amdplugin::InstalledPluginInfo info;
	if (!SelectedInfo(info))
		return;
	if (info.className.CompareNoCase(_T("B")) != 0)
	{
		AfxMessageBox(Lang(IDS_PLUGIN_MGR_RUN_ONLY_B), MB_ICONINFORMATION | MB_OK);
		return;
	}

	amdplugin::RunTaskPluginInteractive(this, info.name, std::vector<CString>(), CString());
}

void CPluginManagerDlg::OnOpenCatalog()
{
	CPluginCatalogWnd dlg;
	if (!dlg.CreateFor(this))
		return;
	dlg.RunModal();
	dlg.DestroyWindow();
}

void CPluginManagerDlg::OpenSelectedPluginDir()
{
	amdplugin::InstalledPluginInfo info;
	if (!SelectedInfo(info))
		return;
	::ShellExecuteW(NULL, L"open", info.dir, NULL, NULL, SW_SHOWNORMAL);
}

void CPluginManagerDlg::OnEnablePlugin()
{
	const CString strName = SelectedName();
	if (strName.IsEmpty())
		return;
	amdplugin::SetPluginDisabled(strName, false);
	amdplugin::ResetTaskFailures(std::wstring((LPCWSTR)strName));
	m_bChanged = true;
	m_changedNames.push_back(strName);
	ReloadList();
}

void CPluginManagerDlg::OnDisablePlugin()
{
	const CString strName = SelectedName();
	if (strName.IsEmpty())
		return;
	amdplugin::SetPluginDisabled(strName, true);
	m_bChanged = true;
	m_changedNames.push_back(strName);
	ReloadList();
}

void CPluginManagerDlg::OnUninstallPlugin()
{
	const CString strName = SelectedName();
	if (strName.IsEmpty())
		return;

	
	amdplugin::InstalledPluginInfo info;
	if (SelectedInfo(info) && info.userLocal &&
		info.className.CompareNoCase(_T("B")) == 0)
	{
		CString strFmt = Lang(IDS_PLUGIN_MGR_UNINSTALL_LOCAL);
		CString strQ;
		strQ.Format((LPCTSTR)strFmt, (LPCWSTR)info.title, (LPCWSTR)info.dir);
		if (AfxMessageBox(strQ, MB_ICONQUESTION | MB_YESNO) != IDYES)
			return;
		amdplugin::RemoveDirTree(info.dir);
		
		amdplugin::CleanupTaskPluginData(std::wstring((LPCWSTR)info.name));
		amdplugin::SetPluginDisabled(info.name, false);
		ReloadList();
		return;
	}

	
	
	amdplugin::InstalledPluginInfo infoUn;
	CString csTitleUn = strName;
	CString csVerUn;
	if (SelectedInfo(infoUn))
	{
		if (!infoUn.title.IsEmpty())
			csTitleUn = infoUn.title;
		csVerUn = infoUn.version;
	}
	std::vector<amdplugin::PluginCandidate> itemsUn;
	amdplugin::PluginCandidate candUn;
	candUn.strName    = strName;
	candUn.strTitle   = csTitleUn;
	candUn.strVersion = csVerUn;
	itemsUn.push_back(candUn);

	CPluginInstallPromptDlg dlgUninstall(CPluginInstallPromptDlg::ModeUninstall,
	                                     itemsUn, this);
	const INT_PTR nChoice = dlgUninstall.DoModal();
	if (nChoice == IDCANCEL)
		return;

	





	amdplugin::MarkPluginRemoved(strName);
	amdplugin::AddPendingRemoval(strName);

	m_bChanged = true;
	if (!HasName(m_changedNames, strName))
		m_changedNames.push_back(strName);
	if (!HasName(m_removed, strName))
		m_removed.push_back(strName);

	
	m_bChanged = false;
	CDialogEx::OnCancel();

	
	if (nChoice == IDOK)
	{
		CWnd* pMain = AfxGetMainWnd();
		if (pMain != NULL && ::IsWindow(pMain->GetSafeHwnd()))
			pMain->PostMessage(WM_RESTARTPRROCESS, TRUE, 0);
	}
	return;
}

void CPluginManagerDlg::OnOK()
{
	
	
}

void CPluginManagerDlg::OnCancel()
{
	
	
	if (m_bChanged)
	{
		
		
		std::vector<amdplugin::PluginCandidate> items;
		for (size_t i = 0; i < m_changedNames.size(); ++i)
		{
			amdplugin::PluginCandidate c;
			c.strName    = m_changedNames[i];
			c.strTitle   = m_changedNames[i];
			c.llPackSize = 0;
			items.push_back(c);
		}
		CDialogEx::OnCancel();

		
		



		CPluginInstallPromptDlg dlgRestart(CPluginInstallPromptDlg::ModeRestartChanged, items, AfxGetMainWnd());
		if (dlgRestart.DoModal() == IDOK)
		{
			
			CWnd* pMain = AfxGetMainWnd();
			if (pMain != NULL && ::IsWindow(pMain->GetSafeHwnd()))
				pMain->PostMessage(WM_RESTARTPRROCESS, TRUE, 0);
		}
		return;
	}
	CDialogEx::OnCancel();
}
