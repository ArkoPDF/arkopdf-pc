#include "pch.h"
#include "scan_dlg.h"

#include "scan_theme.h"
#include "scan_draw.h"
#include "scan_icons.h"

#include "../SkinMgr/SkinMgr.h"
#include "../AmindPDF.h"
#include "../Amd_Language.h"
#include "../Amd_Register.h"
#include "../AmindPDFDoc.h"
#include "../AmindPDFView.h"
#include "../MainFrm.h"
#include "../Utilities.h"
#include "../dlg_widgets.h"

#include <gdiplus.h>
#include <algorithm>
#include <cmath>

using namespace Gdiplus;
using namespace scanui;

namespace {

const int kW = 572;
const int kHeaderH = 52;
const int kFooterH = 58;
const int kSidePad = 16;
const int kSectionGap = 10;

int DpiScaleFor(HWND hWnd)
{
	typedef UINT(WINAPI* PFN_GetDpiForWindow)(HWND);
	static PFN_GetDpiForWindow s_pfn = NULL;
	static BOOL s_tried = FALSE;
	if (!s_tried)
	{
		s_tried = TRUE;
		HMODULE hUser = ::GetModuleHandle(L"user32.dll");
		if (hUser)
			s_pfn = (PFN_GetDpiForWindow)::GetProcAddress(hUser, "GetDpiForWindow");
	}
	if (s_pfn)
	{
		UINT nDpi = s_pfn(hWnd);
		if (nDpi > 0) return (int)(nDpi / 96.0f * 100 + 0.5f);
	}
	HDC hdc = ::GetDC(hWnd);
	int nDpi = hdc ? ::GetDeviceCaps(hdc, LOGPIXELSX) : 96;
	if (hdc) ::ReleaseDC(hWnd, hdc);
	if (nDpi <= 0) nDpi = 96;
	return (int)(nDpi / 96.0f * 100 + 0.5f);
}

bool ContainsValue(const std::vector<int>& v, int value)
{
	return std::find(v.begin(), v.end(), value) != v.end();
}

int NearestValue(const std::vector<int>& v, int value)
{
	if (v.empty()) return value;
	int best = v[0];
	int diff = abs(v[0] - value);
	for (size_t i = 1; i < v.size(); ++i)
	{
		int d = abs(v[i] - value);
		if (d < diff) { diff = d; best = v[i]; }
	}
	return best;
}

} 

IMPLEMENT_DYNAMIC(CScannerDlg, CDialogEx)

BEGIN_MESSAGE_MAP(CScannerDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEWHEEL()
	ON_WM_TIMER()
	ON_MESSAGE(WM_SCAN_EVENT, &CScannerDlg::OnScanEvent)
	ON_EN_CHANGE(IDC_SCAN_CUSTOM_W, &CScannerDlg::OnCustomSizeChanged)
	ON_EN_CHANGE(IDC_SCAN_CUSTOM_H, &CScannerDlg::OnCustomSizeChanged)
END_MESSAGE_MAP()

CScannerDlg::CScannerDlg(CWnd* pParent)
	: CDialogEx(CScannerDlg::IDD, pParent)
{
	m_state = UI_SETTINGS;
	m_bDetecting = false;
	m_bProbing = false;
	m_bProbeTimedOut = false;
	m_bDetectSlow = false;
	m_detectStart = 0;
	m_bHasDetected = false;
	m_bScanningDone = false;
	m_currentPage = 0;
	m_scanStart = 0;
	m_scanElapsed = 0;
	m_outputMode = 0;
	m_bAppendAllowed = false;
	m_appendOldCount = 0;
	m_pAppendDoc = NULL;
	m_pNewDoc = NULL;
	m_buildPercent = 0;
	m_buildStage = 0;
	m_buildHasBw = false;
	m_bBuildCancelByUser = false;
	m_buildStart = 0;
	m_donePages = 0;
	m_doneBytes = 0;
	m_doneElapsed = 0;
	m_errorCode = scan::SCAN_ERR_GENERIC;
	m_errorDuringBuild = false;
	m_bCancelToMore = false;
	m_bMoreKeep = true;
	m_toastUntil = 0;
	m_comboOpen = CMB_NONE;
	m_comboSel = -1;
	m_nContentH = 0;
	m_nScroll = 0;
	m_nScrollMax = 0;
	m_bScrollDrag = false;
	m_nScrollDragY = 0;
	m_nHoverHit = -1;
	m_nPressedHit = -1;
	m_bDraggingTitle = false;
	m_fScale = 1.0f;
	m_hBgBrush = NULL;
}

CScannerDlg::~CScannerDlg()
{
	if (m_hBgBrush)
	{
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
}

void CScannerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SCAN_CUSTOM_W, m_edtCustomW);
	DDX_Control(pDX, IDC_SCAN_CUSTOM_H, m_edtCustomH);
}

int CScannerDlg::S(int nPx) const
{
	int n = (int)(nPx * m_fScale + 0.5f);
	return n > 0 ? n : nPx;
}

CRect CScannerDlg::R(int l, int t, int r, int b) const
{
	return CRect(S(l), S(t), S(r), S(b));
}

RectF CScannerDlg::ToRcF(const CRect& rc) const
{
	return RectF((REAL)rc.left, (REAL)rc.top, (REAL)rc.Width(), (REAL)rc.Height());
}

CString CScannerDlg::Str(UINT nId) const
{
	return CAmdEdt_LanguageMgr::LoadString("AmindPDF", nId);
}

BOOL CScannerDlg::OnInitDialog()
{
	if (!CDialogEx::OnInitDialog())
		return FALSE;

	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	ModifyStyle(0, WS_CLIPCHILDREN);

	m_fScale = DpiScaleFor(GetSafeHwnd()) / 100.0f;
	_SetDialogFont(this);

	m_notify = std::make_shared<scan::UiNotifier>(GetSafeHwnd());

	CSkinMgr* pSkin = CSkinMgr::Get();
	if (pSkin)
	{
		CAmdEdt_Edit* edits[2] = { &m_edtCustomW, &m_edtCustomH };
		for (int i = 0; i < 2; ++i)
		{
			edits[i]->SetVCenterText(TRUE);
			edits[i]->SetHCenterText(FALSE);
			edits[i]->SetClrNC(pSkin->m_clrDlgEditBg.ToCOLORREF(),
				pSkin->m_clrDlgEditBgCold.ToCOLORREF());
		}
	}
	m_edtCustomW.SetLimitText(4);
	m_edtCustomH.SetLimitText(4);

	LoadSettings();
	InitAppendTarget();
	CleanupOldTemp();

	ResizeForState();
	CenterWindow();
	UpdateEditControls();

	SetTimer(2, 200, NULL);
	StartDetect();
	return TRUE;
}

BOOL CScannerDlg::DestroyWindow()
{
	KillTimer(1);
	KillTimer(2);
	KillTimer(3);

	if (m_build) m_build->Cancel();
	if (m_scan) m_scan->Cancel();
	if (m_detect) m_detect->Cancel();
	if (m_notify) m_notify->Close();

	CleanupTemp();

	if (m_hBgBrush)
	{
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
	return CDialogEx::DestroyWindow();
}

void CScannerDlg::OnCancel()
{
	if (m_state == UI_SETTINGS)
	{
		CloseDialog();
		return;
	}
	if (m_state == UI_SCANNING)
	{
		if (m_pages.empty())
		{
			ShowToast(Str(IDS_SCAN_TOAST_NOPAGE));
			return;
		}
		m_bCancelToMore = true;
		if (m_scan) m_scan->Cancel();
		Invalidate(FALSE);
		return;
	}
	if (m_state == UI_BUILDING)
	{
		CancelBuild();
		return;
	}
	if (m_state == UI_DONE || m_state == UI_ERROR)
	{
		CloseDialog();
		return;
	}
	
}

void CScannerDlg::OnOK()
{
	
}

BOOL CScannerDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

HBRUSH CScannerDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkin = CSkinMgr::Get();
	if (pSkin && nCtlColor == CTLCOLOR_EDIT)
	{
		pDC->SetTextColor(pSkin->m_clrDlgEditText.ToCOLORREF());
		pDC->SetBkColor(pSkin->m_clrDlgEditBg.ToCOLORREF());
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}
	if (NULL == m_hBgBrush)
	{
		COLORREF clr = pSkin ? pSkin->m_clrDlgBg.ToCOLORREF() : RGB(235, 235, 235);
		m_hBgBrush = ::CreateSolidBrush(clr);
	}
	return m_hBgBrush;
}

BOOL CScannerDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN && m_comboOpen == CMB_NONE
		&& (m_state == UI_SETTINGS || m_state == UI_SCANNING || m_state == UI_MORE
			|| m_state == UI_BUILDING || m_state == UI_ERROR))
	{
		CPoint pt(pMsg->pt);
		ScreenToClient(&pt);
		if (m_rcTitle.PtInRect(pt) && !m_rcClose.PtInRect(pt))
		{
			PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(pMsg->pt.x, pMsg->pt.y));
			return TRUE;
		}
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}





void CScannerDlg::SetState(UiState state)
{
	m_state = state;
	m_comboOpen = CMB_NONE;
	m_nHoverHit = -1;
	m_nPressedHit = -1;
	m_nScroll = 0;
	ResizeForState();
	CenterWindow();
	Invalidate(FALSE);
}

void CScannerDlg::ResizeForState()
{
	int w = S(kW);
	int h = S(700);
	if (m_state == UI_SETTINGS)
	{
		int content = MeasureSettingsContent();
		int desired = S(kHeaderH + kFooterH) + content;
		int minH = S(600);
		if (desired < minH) desired = minH;
		RECT wa;
		SystemParametersInfo(SPI_GETWORKAREA, 0, &wa, 0);
		int maxH = (wa.bottom - wa.top) - S(48);
		if (maxH > S(520) && desired > maxH) desired = maxH;
		h = desired;
	}
	else if (m_state == UI_SCANNING)
	{
		w = S(540);
		h = S(480);
	}
	else if (m_state == UI_MORE)
	{
		w = S(460);
		h = S(310);
	}
	else if (m_state == UI_BUILDING)
	{
		w = S(460);
		h = S(280);
	}
	else if (m_state == UI_DONE)
	{
		w = S(460);
		h = S(420);
	}
	else if (m_state == UI_ERROR)
	{
		w = S(460);
		h = S(340);
	}

	SetWindowPos(NULL, 0, 0, w, h, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}





void CScannerDlg::LoadSettings()
{
	CAmdEdt_RegisterMgr reg;
	m_settings.device = reg.GetProfileString(L"Scanner", L"Device", L"");
	m_settings.source = (int)reg.GetProfileInt(L"Scanner", L"Source", scan::SOURCE_AUTO);
	m_settings.duplex = reg.GetProfileInt(L"Scanner", L"Duplex", 0) != 0;
	m_settings.color = (int)reg.GetProfileInt(L"Scanner", L"Color", scan::COLOR_RGB);
	m_settings.dpi = (int)reg.GetProfileInt(L"Scanner", L"Dpi", 300);
	m_settings.paper = (int)reg.GetProfileInt(L"Scanner", L"Paper", scan::PAPER_A4);
	m_settings.customWmm = (int)reg.GetProfileInt(L"Scanner", L"CustomW", 210);
	m_settings.customHmm = (int)reg.GetProfileInt(L"Scanner", L"CustomH", 297);
	m_settings.quality = (int)reg.GetProfileInt(L"Scanner", L"Quality", scan::QUALITY_STD);
	m_settings.promptMore = reg.GetProfileInt(L"Scanner", L"PromptMore", 1) != 0;
	m_settings.useDriverUI = reg.GetProfileInt(L"Scanner", L"UseDriverUI", 0) != 0;

	if (m_settings.source < 0 || m_settings.source > 2) m_settings.source = scan::SOURCE_AUTO;
	if (m_settings.color < 0 || m_settings.color > 2) m_settings.color = scan::COLOR_RGB;
	if (m_settings.dpi < 50 || m_settings.dpi > 2400) m_settings.dpi = 300;
	if (m_settings.paper != scan::PAPER_AUTO && m_settings.paper != scan::PAPER_CUSTOM
		&& m_settings.paper != scan::PAPER_A4 && m_settings.paper != scan::PAPER_LETTER
		&& m_settings.paper != scan::PAPER_LEGAL && m_settings.paper != scan::PAPER_A5)
		m_settings.paper = scan::PAPER_A4;
	if (m_settings.customWmm < 10 || m_settings.customWmm > 2000) m_settings.customWmm = 210;
	if (m_settings.customHmm < 10 || m_settings.customHmm > 2000) m_settings.customHmm = 297;
	if (m_settings.quality != 90 && m_settings.quality != 75 && m_settings.quality != 55)
		m_settings.quality = scan::QUALITY_STD;

	CString csW, csH;
	csW.Format(L"%d", m_settings.customWmm);
	csH.Format(L"%d", m_settings.customHmm);
	m_edtCustomW.SetWindowText(csW);
	m_edtCustomH.SetWindowText(csH);
}

void CScannerDlg::SaveSettings()
{
	CAmdEdt_RegisterMgr reg;
	reg.WriteProfileString(L"Scanner", L"Device", m_settings.device);
	reg.WriteProfileInt(L"Scanner", L"Source", m_settings.source);
	reg.WriteProfileInt(L"Scanner", L"Duplex", m_settings.duplex ? 1 : 0);
	reg.WriteProfileInt(L"Scanner", L"Color", m_settings.color);
	reg.WriteProfileInt(L"Scanner", L"Dpi", m_settings.dpi);
	reg.WriteProfileInt(L"Scanner", L"Paper", m_settings.paper);
	reg.WriteProfileInt(L"Scanner", L"CustomW", m_settings.customWmm);
	reg.WriteProfileInt(L"Scanner", L"CustomH", m_settings.customHmm);
	reg.WriteProfileInt(L"Scanner", L"Quality", m_settings.quality);
	reg.WriteProfileInt(L"Scanner", L"PromptMore", m_settings.promptMore ? 1 : 0);
	reg.WriteProfileInt(L"Scanner", L"UseDriverUI", m_settings.useDriverUI ? 1 : 0);
}

void CScannerDlg::ResetSettingsForNextBatch()
{
	m_settings.color = scan::COLOR_RGB;
	m_settings.dpi = 300;
	m_settings.paper = scan::PAPER_A4;
	m_settings.customWmm = 210;
	m_settings.customHmm = 297;
	m_settings.quality = scan::QUALITY_STD;
	m_settings.duplex = false;
	CString csW, csH;
	csW.Format(L"%d", m_settings.customWmm);
	csH.Format(L"%d", m_settings.customHmm);
	m_edtCustomW.SetWindowText(csW);
	m_edtCustomH.SetWindowText(csH);
}

void CScannerDlg::InitAppendTarget()
{
	m_bAppendAllowed = false;
	m_pAppendDoc = NULL;
	m_appendDocName.Empty();
	m_appendOldCount = 0;

	CMainFrame* pMain = (CMainFrame*)AfxGetMainWnd();
	if (NULL == pMain) return;
	CAmindPDFView* pView = pMain->GetCurActiveAmdView();
	if (NULL == pView) return;
	CAmindPDFDoc* pDoc = DYNAMIC_DOWNCAST(CAmindPDFDoc, pView->GetDocument());
	if (NULL == pDoc) return;
	IPDF_Document* pPD = pDoc->GetPDDoc();
	if (NULL == pPD) return;
	if (0 == pPD->IsOwner()) return;

	m_pAppendDoc = (iAmdEdt_Document*)pDoc;
	m_appendDocName = pDoc->GetTitle();
	if (m_appendDocName.IsEmpty())
	{
		CString csPath = pDoc->GetPath();
		int nPos = csPath.ReverseFind(L'\\');
		if (nPos >= 0) m_appendDocName = csPath.Mid(nPos + 1);
	}
	if (m_appendDocName.IsEmpty())
		m_appendDocName = Str(IDS_SCAN_DOC_TITLE);
	m_appendOldCount = pDoc->GetPageCount();
	m_bAppendAllowed = true;
}





void CScannerDlg::StartDetect()
{
	if (m_bDetecting || m_scan || m_build || m_detect) return;

	m_bDetecting = true;
	m_bProbing = false;
	m_bProbeTimedOut = false;
	m_bHasDetected = false;
	m_bDetectSlow = false;
	m_detectStart = ::GetTickCount();
	KillTimer(4);
	m_caps = scan::DeviceCaps();
	m_detect = scan::DetectTask::Start(m_notify, m_settings.device);
	SetTimer(1, 5000, NULL);
	ResizeForState();
	Invalidate(FALSE);
}

void CScannerDlg::NormalizeSettingsToCaps()
{
	if (m_caps.status != scan::DETECT_OK) return;

	if (!m_caps.devices.empty())
	{
		bool ok = false;
		for (size_t i = 0; i < m_caps.devices.size(); ++i)
		{
			if (m_caps.devices[i].CompareNoCase(m_settings.device) == 0) { ok = true; break; }
		}
		if (!ok)
		{
			m_settings.device = m_caps.selected.IsEmpty() ? m_caps.devices[0] : m_caps.selected;
		}
	}

	if (!ContainsValue(m_caps.colors, m_settings.color) && !m_caps.colors.empty())
		m_settings.color = m_caps.colors[0];

	if (!ContainsValue(m_caps.dpis, m_settings.dpi) && !m_caps.dpis.empty())
		m_settings.dpi = ContainsValue(m_caps.dpis, 300) ? 300 : NearestValue(m_caps.dpis, 300);

	if (m_settings.paper != scan::PAPER_AUTO && m_settings.paper != scan::PAPER_CUSTOM)
	{
		if (!m_caps.papers.empty() && !ContainsValue(m_caps.papers, m_settings.paper))
			m_settings.paper = ContainsValue(m_caps.papers, scan::PAPER_A4) ? scan::PAPER_A4 : m_caps.papers[0];
	}

	if (!m_caps.feeder && m_settings.source == scan::SOURCE_FEEDER)
		m_settings.source = scan::SOURCE_FLATBED;
	if (!m_caps.duplex)
		m_settings.duplex = false;
	if (!m_caps.uiControllable || scan::IsWiaSource(m_settings.device))
		m_settings.useDriverUI = true;
}





bool CScannerDlg::DeviceControlsEnabled() const
{
	return !m_bDetecting && !m_bProbing
		&& m_caps.status == scan::DETECT_OK
		&& !m_caps.devices.empty()
		&& !m_settings.useDriverUI;
}

bool CScannerDlg::ScanEnabled() const
{
	if (m_state != UI_SETTINGS) return false;
	if (m_bDetecting || m_bProbing) return false;
	if (m_detect) return false;
	if (m_caps.status != scan::DETECT_OK) return false;
	if (m_caps.devices.empty()) return false;
	if (m_settings.device.IsEmpty()) return false;
	if (m_outputMode == 1 && !m_bAppendAllowed) return false;
	return true;
}

int CScannerDlg::ScannerSectionHeight() const
{
	int h = 11 + 28 + 34 + 18 + 44 + 10;
	if (m_bDetecting || m_bProbing || m_bProbeTimedOut)
		h += 50;
	else if (m_caps.status != scan::DETECT_OK || m_caps.devices.empty())
		h += 162;
	if (m_settings.useDriverUI && m_caps.status == scan::DETECT_OK && !m_caps.devices.empty())
		h += 50;
	return S(h);
}

int CScannerDlg::InputSectionHeight() const
{
	int rows = 7;
	if (m_settings.paper == scan::PAPER_CUSTOM) ++rows;
	return S(11 + 28 + rows * 34 + 10);
}

int CScannerDlg::OutputSectionHeight() const
{
	int h = 11 + 28 + 56 + 10;
	if (m_outputMode == 1) h += 38;
	return S(h);
}

int CScannerDlg::MeasureSettingsContent() const
{
	return ScannerSectionHeight() + S(kSectionGap)
		+ InputSectionHeight() + S(kSectionGap)
		+ OutputSectionHeight() + S(16);
}

void CScannerDlg::AddHit(const CRect& rc, int kind, int a1, int a2)
{
	HitItem item;
	item.rc = rc;
	item.kind = kind;
	item.a1 = a1;
	item.a2 = a2;
	m_hits.push_back(item);
}

int CScannerDlg::HitTest(const CPoint& pt) const
{
	for (int i = (int)m_hits.size() - 1; i >= 0; --i)
	{
		if (m_hits[i].rc.PtInRect(pt))
			return i;
	}
	return -1;
}

bool CScannerDlg::IsHovered(const CRect& rc) const
{
	return m_nHoverHit >= 0 && m_nHoverHit < (int)m_hits.size()
		&& m_hits[m_nHoverHit].rc == rc;
}

void CScannerDlg::Relayout()
{
	GetClientRect(&m_rcClient);
	m_hits.clear();

	m_rcHeader = CRect(0, 0, m_rcClient.Width(), S(kHeaderH));
	m_rcFooter = CRect(0, m_rcClient.bottom - S(kFooterH), m_rcClient.right, m_rcClient.bottom);
	m_rcBody = CRect(0, m_rcHeader.bottom, m_rcClient.right, m_rcFooter.top);
	m_rcClose = CRect(m_rcClient.right - S(36), S(12), m_rcClient.right - S(12), S(36));
	m_rcTitle = CRect(0, 0, m_rcClient.right - S(48), S(kHeaderH));

	if (m_state != UI_SETTINGS)
	{
		m_rcTitle = CRect(0, 0, m_rcClient.right, S(kHeaderH));
		m_nContentH = 0;
		m_nScroll = 0;
		m_nScrollMax = 0;

		int by = m_rcFooter.top + (S(kFooterH) - S(33)) / 2;
		int bh = S(33);
		if (m_state == UI_SCANNING)
		{
			m_rcBtnMain2 = CRect(m_rcClient.right - S(18) - S(96), by,
				m_rcClient.right - S(18), by + bh);
			AddHit(m_rcBtnMain2, HIT_CANCEL_SCAN);
		}
		else if (m_state == UI_MORE)
		{
			int w1 = S(118);
			int w2 = S(112);
			m_rcBtnMain2 = CRect(m_rcClient.right - S(18) - w2, by, m_rcClient.right - S(18), by + bh);
			m_rcBtnMain1 = CRect(m_rcBtnMain2.left - S(8) - w1, by, m_rcBtnMain2.left - S(8), by + bh);
			AddHit(m_rcBtnMain1, HIT_MORE_FINISH);
			AddHit(m_rcBtnMain2, HIT_MORE_CONTINUE);
		}
		else if (m_state == UI_BUILDING)
		{
			m_rcBtnMain2 = CRect(m_rcClient.right - S(18) - S(78), by,
				m_rcClient.right - S(18), by + bh);
			AddHit(m_rcBtnMain2, HIT_BUILD_CANCEL);
		}
		else if (m_state == UI_DONE)
		{
			if (m_outputMode == 0)
			{
				int w1 = S(90);
				int w2 = S(92);
				m_rcBtnMain2 = CRect(m_rcClient.right - S(18) - w2, by, m_rcClient.right - S(18), by + bh);
				m_rcBtnMain1 = CRect(m_rcBtnMain2.left - S(8) - w1, by, m_rcBtnMain2.left - S(8), by + bh);
				AddHit(m_rcBtnMain1, HIT_DONE_LATER);
				AddHit(m_rcBtnMain2, HIT_DONE_SAVE);
			}
			else
			{
				m_rcBtnMain2 = CRect(m_rcClient.right - S(18) - S(80), by,
					m_rcClient.right - S(18), by + bh);
				AddHit(m_rcBtnMain2, HIT_DONE_LATER);
			}
		}
		else if (m_state == UI_ERROR)
		{
			int w1 = S(78);
			int w2 = S(78);
			m_rcBtnMain2 = CRect(m_rcClient.right - S(18) - w2, by, m_rcClient.right - S(18), by + bh);
			m_rcBtnMain1 = CRect(m_rcBtnMain2.left - S(8) - w1, by, m_rcBtnMain2.left - S(8), by + bh);
			AddHit(m_rcBtnMain1, HIT_ERR_CLOSE);
			AddHit(m_rcBtnMain2, HIT_ERR_RETRY);
		}
		return;
	}

	
	m_nContentH = MeasureSettingsContent();
	int bodyH = m_rcBody.Height();
	m_nScrollMax = m_nContentH > bodyH ? m_nContentH - bodyH : 0;
	if (m_nScroll > m_nScrollMax) m_nScroll = m_nScrollMax;
	if (m_nScroll < 0) m_nScroll = 0;

	int contentTop = m_rcBody.top + S(14);
	int y = contentTop - m_nScroll;
	int x1 = S(kSidePad);
	int x2 = m_rcClient.right - S(kSidePad);

	int hScan = ScannerSectionHeight();
	m_rcScannerSec = CRect(x1, y, x2, y + hScan);
	y += hScan + S(kSectionGap);
	int hInput = InputSectionHeight();
	m_rcInputSec = CRect(x1, y, x2, y + hInput);
	y += hInput + S(kSectionGap);
	int hOutput = OutputSectionHeight();
	m_rcOutputSec = CRect(x1, y, x2, y + hOutput);

	
	{
		CRect rc = m_rcScannerSec;
		int cl = rc.left + S(13);
		int cr = rc.right - S(13);
		int yt = rc.top + S(11);
		yt += S(28);	

		m_rcDeviceRow = CRect(cl, yt, cr, yt + S(34));
		int ctlX = cl + S(88);
		int refreshW = S(92);
		m_rcRefresh = CRect(cr - refreshW, m_rcDeviceRow.top + S(3),
			cr, m_rcDeviceRow.top + S(31));
		m_rcDeviceCombo = CRect(ctlX, m_rcDeviceRow.top + S(3),
			m_rcRefresh.left - S(7), m_rcDeviceRow.top + S(31));
		yt += S(34);

		m_rcStatusLine = CRect(ctlX, yt, cr, yt + S(18));
		yt += S(18);

		m_rcCheckDriver = CRect(cl, yt + S(6), cr, yt + S(28));
		yt += S(44);

		if (m_bDetecting || m_bProbing || m_bProbeTimedOut)
		{
			m_rcDetectingNote = CRect(cl, yt + S(8), cr, yt + S(50));
			yt += S(50);
			m_rcEmpty.SetRectEmpty();
			m_rcWarnNote.SetRectEmpty();
		}
		else if (m_caps.status != scan::DETECT_OK || m_caps.devices.empty())
		{
			m_rcEmpty = CRect(cl, yt + S(4), cr, yt + S(104));
			m_rcWarnNote = CRect(cl, yt + S(112), cr, yt + S(158));
			yt += S(162);
			m_rcDetectingNote.SetRectEmpty();
		}
		else
		{
			m_rcEmpty.SetRectEmpty();
			m_rcWarnNote.SetRectEmpty();
			m_rcDetectingNote.SetRectEmpty();
		}

		if (m_settings.useDriverUI && m_caps.status == scan::DETECT_OK && !m_caps.devices.empty())
		{
			m_rcDriverNote = CRect(cl, yt + S(8), cr, yt + S(50));
			yt += S(50);
		}
		else
		{
			m_rcDriverNote.SetRectEmpty();
		}

		AddHit(m_rcRefresh, HIT_REFRESH);
		if (!m_bDetecting && !m_caps.devices.empty())
			AddHit(m_rcDeviceCombo, HIT_COMBO, CMB_DEVICE);
		AddHit(m_rcCheckDriver, HIT_CHECK_DRIVERUI);
	}

	
	{
		CRect rc = m_rcInputSec;
		int cl = rc.left + S(13);
		int cr = rc.right - S(13);
		int yt = rc.top + S(11);
		yt += S(28);
		int ctlX = cl + S(88);
		bool devOn = DeviceControlsEnabled();
		bool canEdit = !m_bDetecting && !m_bProbing;

		auto nextRow = [&](CRect& row) {
			row = CRect(cl, yt, cr, yt + S(34));
			yt += S(34);
		};

		nextRow(m_rcSourceRow);
		m_rcSourceCombo = CRect(ctlX, m_rcSourceRow.top + S(3), ctlX + S(240), m_rcSourceRow.top + S(31));
		if (devOn) AddHit(m_rcSourceCombo, HIT_COMBO, CMB_SOURCE);

		nextRow(m_rcDuplexRow);
		m_rcCheckDuplex = CRect(ctlX, m_rcDuplexRow.top + S(4), cr, m_rcDuplexRow.top + S(30));
		if (devOn && m_caps.duplex && m_settings.source != scan::SOURCE_FLATBED)
			AddHit(m_rcCheckDuplex, HIT_CHECK_DUPLEX);

		nextRow(m_rcColorRow);
		m_rcColorCombo = CRect(ctlX, m_rcColorRow.top + S(3), ctlX + S(240), m_rcColorRow.top + S(31));
		if (devOn) AddHit(m_rcColorCombo, HIT_COMBO, CMB_COLOR);

		nextRow(m_rcDpiRow);
		m_rcDpiCombo = CRect(ctlX, m_rcDpiRow.top + S(3), ctlX + S(240), m_rcDpiRow.top + S(31));
		if (devOn) AddHit(m_rcDpiCombo, HIT_COMBO, CMB_DPI);

		nextRow(m_rcPaperRow);
		m_rcPaperCombo = CRect(ctlX, m_rcPaperRow.top + S(3), ctlX + S(240), m_rcPaperRow.top + S(31));
		if (devOn) AddHit(m_rcPaperCombo, HIT_COMBO, CMB_PAPER);

		m_rcCustomRow.SetRectEmpty();
		if (m_settings.paper == scan::PAPER_CUSTOM)
		{
			nextRow(m_rcCustomRow);
			m_rcCustomW = CRect(ctlX, m_rcCustomRow.top + S(3), ctlX + S(58), m_rcCustomRow.top + S(31));
			m_rcCustomH = CRect(ctlX + S(80), m_rcCustomRow.top + S(3),
				ctlX + S(138), m_rcCustomRow.top + S(31));
		}

		nextRow(m_rcQualityRow);
		m_rcQualityCombo = CRect(ctlX, m_rcQualityRow.top + S(3), ctlX + S(210), m_rcQualityRow.top + S(31));
		if (canEdit) AddHit(m_rcQualityCombo, HIT_COMBO, CMB_QUALITY);

		nextRow(m_rcContinuousRow);
		m_rcCheckContinuous = CRect(ctlX, m_rcContinuousRow.top + S(4), cr, m_rcContinuousRow.top + S(30));
		if (canEdit) AddHit(m_rcCheckContinuous, HIT_CHECK_MORE);
	}

	
	{
		CRect rc = m_rcOutputSec;
		int cl = rc.left + S(13);
		int cr = rc.right - S(13);
		int yt = rc.top + S(11);
		yt += S(28);
		int gap = S(8);
		int cardW = (cr - cl - gap) / 2;
		m_rcCardNew = CRect(cl, yt, cl + cardW, yt + S(56));
		m_rcCardAppend = CRect(cl + cardW + gap, yt, cr, yt + S(56));
		yt += S(56);
		if (m_outputMode == 1)
		{
			m_rcAppendChip = CRect(cl, yt + S(8), cr, yt + S(38));
			yt += S(38);
		}
		else
		{
			m_rcAppendChip.SetRectEmpty();
		}
		AddHit(m_rcCardNew, HIT_OUT_NEW);
		if (m_bAppendAllowed) AddHit(m_rcCardAppend, HIT_OUT_APPEND);
	}

	
	{
		int right = m_rcClient.right - S(18);
		int by = m_rcFooter.top + (S(kFooterH) - S(33)) / 2;
		int scanW = S(96);
		int cancelW = S(78);
		m_rcBtnScan = CRect(right - scanW, by, right, by + S(33));
		m_rcBtnCancel = CRect(m_rcBtnScan.left - S(8) - cancelW, by,
			m_rcBtnScan.left - S(8), by + S(33));
		AddHit(m_rcBtnCancel, HIT_CANCEL);
		if (ScanEnabled()) AddHit(m_rcBtnScan, HIT_SCAN);
	}

	AddHit(m_rcClose, HIT_CLOSE);
	UpdateEditControls();
}

void CScannerDlg::UpdateEditControls()
{
	bool show = (m_state == UI_SETTINGS)
		&& (m_settings.paper == scan::PAPER_CUSTOM)
		&& DeviceControlsEnabled()
		&& !m_bDetecting;

	if (!::IsWindow(m_edtCustomW.GetSafeHwnd()) || !::IsWindow(m_edtCustomH.GetSafeHwnd()))
		return;

	m_edtCustomW.ShowWindow(show ? SW_SHOW : SW_HIDE);
	m_edtCustomH.ShowWindow(show ? SW_SHOW : SW_HIDE);
	if (!show) return;

	CRect rcW = m_rcCustomW;
	CRect rcH = m_rcCustomH;
	CRect clipW;
	if (!clipW.IntersectRect(m_rcBody, rcW) || rcW.bottom > m_rcBody.bottom || rcW.top < m_rcBody.top)
	{
		m_edtCustomW.ShowWindow(SW_HIDE);
	}
	CRect clipH;
	if (!clipH.IntersectRect(m_rcBody, rcH) || rcH.bottom > m_rcBody.bottom || rcH.top < m_rcBody.top)
	{
		m_edtCustomH.ShowWindow(SW_HIDE);
	}

	m_edtCustomW.SetWindowPos(NULL, rcW.left, rcW.top, rcW.Width(), rcW.Height(),
		SWP_NOZORDER | SWP_NOACTIVATE);
	m_edtCustomH.SetWindowPos(NULL, rcH.left, rcH.top, rcH.Width(), rcH.Height(),
		SWP_NOZORDER | SWP_NOACTIVATE);

	CWnd* pFocus = GetFocus();
	if (pFocus != (CWnd*)&m_edtCustomW)
	{
		CString cs; cs.Format(L"%d", m_settings.customWmm);
		CString cur; m_edtCustomW.GetWindowText(cur);
		if (cur != cs) m_edtCustomW.SetWindowText(cs);
	}
	if (pFocus != (CWnd*)&m_edtCustomH)
	{
		CString cs; cs.Format(L"%d", m_settings.customHmm);
		CString cur; m_edtCustomH.GetWindowText(cur);
		if (cur != cs) m_edtCustomH.SetWindowText(cs);
	}
}

void CScannerDlg::OnCustomSizeChanged()
{
	if (!::IsWindow(m_edtCustomW.GetSafeHwnd())) return;
	CString csW, csH;
	m_edtCustomW.GetWindowText(csW);
	m_edtCustomH.GetWindowText(csH);
	int w = _wtoi(csW);
	int h = _wtoi(csH);
	if (w >= 10 && w <= 2000) m_settings.customWmm = w;
	if (h >= 10 && h <= 2000) m_settings.customHmm = h;
}





bool CScannerDlg::ComboData(int id, std::vector<CString>& items,
	std::vector<int>& values, int& sel) const
{
	items.clear();
	values.clear();
	sel = -1;

	if (id == CMB_DEVICE)
	{
		if (m_caps.devices.empty())
		{
			items.push_back(Str(IDS_SCAN_NO_SCANNER_DEVICE));
			values.push_back(-1);
			sel = 0;
			return true;
		}
		for (size_t i = 0; i < m_caps.devices.size(); ++i)
		{
			items.push_back(m_caps.devices[i]);
			values.push_back((int)i);
			if (m_caps.devices[i].CompareNoCase(m_settings.device) == 0)
				sel = (int)i;
		}
		if (sel < 0) sel = 0;
		return true;
	}

	if (id == CMB_SOURCE)
	{
		items.push_back(Str(IDS_SCAN_SOURCE_AUTO)); values.push_back(scan::SOURCE_AUTO);
		items.push_back(Str(IDS_SCAN_SOURCE_FLATBED)); values.push_back(scan::SOURCE_FLATBED);
		if (m_caps.feeder || m_bProbeTimedOut || !m_bHasDetected)
		{
			items.push_back(Str(IDS_SCAN_SOURCE_FEEDER)); values.push_back(scan::SOURCE_FEEDER);
		}
		for (size_t i = 0; i < values.size(); ++i)
			if (values[i] == m_settings.source) sel = (int)i;
		if (sel < 0) sel = 0;
		return true;
	}

	if (id == CMB_COLOR)
	{
		std::vector<int> colors = m_caps.colors;
		if (colors.empty())
		{
			colors.push_back(scan::COLOR_RGB);
			colors.push_back(scan::COLOR_GRAY);
			colors.push_back(scan::COLOR_BW);
		}
		for (size_t i = 0; i < colors.size(); ++i)
		{
			items.push_back(ColorName(colors[i]));
			values.push_back(colors[i]);
			if (colors[i] == m_settings.color) sel = (int)i;
		}
		if (sel < 0) sel = 0;
		return true;
	}

	if (id == CMB_DPI)
	{
		std::vector<int> dpis = m_caps.dpis;
		if (dpis.empty())
		{
			int defs[] = { 75, 100, 150, 200, 300, 400, 600 };
			for (int i = 0; i < 7; ++i) dpis.push_back(defs[i]);
		}
		for (size_t i = 0; i < dpis.size(); ++i)
		{
			CString cs; cs.Format(Str(IDS_SCAN_DPI_FMT), dpis[i]);
			items.push_back(cs);
			values.push_back(dpis[i]);
			if (dpis[i] == m_settings.dpi) sel = (int)i;
		}
		if (sel < 0)
		{
			int nearest = NearestValue(dpis, m_settings.dpi);
			for (size_t i = 0; i < values.size(); ++i)
				if (values[i] == nearest) { sel = (int)i; break; }
		}
		return true;
	}

	if (id == CMB_PAPER)
	{
		items.push_back(Str(IDS_SCAN_PAPER_AUTO)); values.push_back(scan::PAPER_AUTO);
		std::vector<int> papers = m_caps.papers;
		if (papers.empty())
		{
			papers.push_back(scan::PAPER_A4);
			papers.push_back(scan::PAPER_LETTER);
			papers.push_back(scan::PAPER_LEGAL);
			papers.push_back(scan::PAPER_A5);
		}
		for (size_t i = 0; i < papers.size(); ++i)
		{
			items.push_back(PaperName(papers[i]));
			values.push_back(papers[i]);
		}
		items.push_back(Str(IDS_SCAN_PAPER_CUSTOM)); values.push_back(scan::PAPER_CUSTOM);
		for (size_t i = 0; i < values.size(); ++i)
			if (values[i] == m_settings.paper) sel = (int)i;
		if (sel < 0) sel = values.size() > 1 ? 1 : 0;
		return true;
	}

	if (id == CMB_QUALITY)
	{
		values.push_back(scan::QUALITY_HIGH);
		values.push_back(scan::QUALITY_STD);
		values.push_back(scan::QUALITY_LOW);
		for (size_t i = 0; i < values.size(); ++i)
		{
			items.push_back(QualityName(values[i]));
			if (values[i] == m_settings.quality) sel = (int)i;
		}
		if (sel < 0) sel = 1;
		return true;
	}

	return false;
}

void CScannerDlg::OpenCombo(int id, const CRect& anchor)
{
	std::vector<int> values;
	int sel = -1;
	if (!ComboData(id, m_comboItems, values, sel)) return;
	m_comboValues = values;
	m_comboSel = sel;
	m_comboOpen = id;
	m_rcComboAnchor = anchor;
	Invalidate(FALSE);
}

void CScannerDlg::CloseCombo()
{
	if (m_comboOpen == CMB_NONE) return;
	m_comboOpen = CMB_NONE;
	m_comboItems.clear();
	m_comboValues.clear();
	m_comboSel = -1;
	Invalidate(FALSE);
}

void CScannerDlg::SelectComboItem(int index)
{
	if (m_comboOpen == CMB_NONE || index < 0 || index >= (int)m_comboValues.size())
	{
		CloseCombo();
		return;
	}

	int value = m_comboValues[index];
	int id = m_comboOpen;
	m_comboOpen = CMB_NONE;

	if (id == CMB_DEVICE)
	{
		if (index < (int)m_caps.devices.size())
		{
			m_settings.device = m_caps.devices[index];
			m_settings.useDriverUI = scan::IsWiaSource(m_settings.device) ? true : m_settings.useDriverUI;
			StartDetect();
			return;
		}
	}
	else if (id == CMB_SOURCE) m_settings.source = value;
	else if (id == CMB_COLOR) m_settings.color = value;
	else if (id == CMB_DPI) m_settings.dpi = value;
	else if (id == CMB_PAPER) m_settings.paper = value;
	else if (id == CMB_QUALITY) m_settings.quality = value;

	ResizeForState();
	Invalidate(FALSE);
}





void CScannerDlg::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(&rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);

	{
		Graphics g(memDC.GetSafeHdc());
		g.SetSmoothingMode(SmoothingModeHighQuality);
		g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
		PaintAll(g, rcClient);
	}

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memDC.SelectObject(pOldBmp);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CScannerDlg::PaintAll(Graphics& g, const CRect& rcClient)
{
	ScanTheme& th = ScanTheme::Get();
	th.Refresh();

	Relayout();

	SolidBrush bg(th.DlgBg());
	g.FillRectangle(&bg, ToRcF(rcClient));

	switch (m_state)
	{
	case UI_SETTINGS: DrawSettings(g); break;
	case UI_SCANNING: DrawScanning(g); break;
	case UI_MORE: DrawMore(g); break;
	case UI_BUILDING: DrawBuilding(g); break;
	case UI_DONE: DrawDone(g); break;
	case UI_ERROR: DrawError(g); break;
	}

	if (m_comboOpen != CMB_NONE)
		DrawPopup(g);

	DrawToast(g);
}

void CScannerDlg::DrawHeader(Graphics& g, const CString& title, bool danger)
{
	ScanTheme& th = ScanTheme::Get();
	const CString& fam = th.FontFamily();

	SolidBrush bg(th.DlgBg());
	g.FillRectangle(&bg, ToRcF(m_rcHeader));

	RectF rcIcon((REAL)S(18), (REAL)S(13), (REAL)S(26), (REAL)S(26));
	FillRoundRect(g, rcIcon, (float)S(7), danger ? th.DangerWeak() : th.AccentWeak());
	DrawIcon(g, danger ? SCAN_ICON_WARN : SCAN_ICON_SCANNER,
		RectF(rcIcon.X + S(5.5f), rcIcon.Y + S(5.5f), (REAL)S(15), (REAL)S(15)),
		danger ? th.Danger() : th.Accent(), 1.4f);

	DrawLabel(g, title, RectF((REAL)S(54), 0,
		(REAL)(m_rcClient.right - S(54) - S(150)), (REAL)S(kHeaderH)),
		th.TextStrong(), 14, fam, SCAN_LEFT, true);

	if (m_state == UI_SETTINGS || m_state == UI_SCANNING)
	{
		CString csState;
		Color clr = th.TextMuted();
		if (m_state == UI_SCANNING)
		{
			csState = Str(IDS_SCAN_STATE_SCANNING);
			clr = th.Accent();
		}
		else if (m_bDetecting || m_bProbing)
		{
			csState = Str(IDS_SCAN_STATE_DETECTING);
			clr = th.Accent();
		}
		else if (m_bProbeTimedOut)
		{
			csState = Str(IDS_SCAN_STATE_PROBE_TIMEOUT);
			clr = th.Danger();
		}
		else if (m_caps.status != scan::DETECT_OK || m_caps.devices.empty())
		{
			csState = Str(IDS_SCAN_STATE_NO_SCANNER);
			clr = th.Danger();
		}
		else
		{
			csState = Str(IDS_SCAN_STATE_READY);
			clr = th.Success();
		}

		SizeF sz = MeasureLabel(g, csState, 10.5f, fam, false);
		REAL textRight = (REAL)(m_rcClient.right - (m_state == UI_SETTINGS ? S(46) : S(18)));
		REAL dotX = textRight - sz.Width - S(11);
		RectF dot(dotX, (REAL)S(kHeaderH) / 2 - S(3), (REAL)S(6), (REAL)S(6));
		SolidBrush dotBrush(clr);
		g.FillEllipse(&dotBrush, dot);
		DrawLabel(g, csState, RectF(dotX + S(10), 0, textRight, (REAL)S(kHeaderH)),
			th.TextMuted(), 10.5f, fam, SCAN_LEFT);
	}

	if (m_state == UI_SETTINGS)
	{
		if (IsHovered(m_rcClose))
			FillRoundRect(g, ToRcF(m_rcClose), (float)S(6), th.RowHover());
		DrawIcon(g, SCAN_ICON_CLOSE,
			RectF((REAL)(m_rcClose.left + S(6)), (REAL)(m_rcClose.top + S(6)),
				(REAL)S(12), (REAL)S(12)), th.TextMuted(), 1.5f);
	}

	CSkinMgr::DrawLine(g, th.Sep(), 1, m_rcHeader.left, m_rcHeader.bottom - 1,
		m_rcHeader.right, m_rcHeader.bottom - 1);
}

void CScannerDlg::DrawSectionCard(Graphics& g, const CRect& rc)
{
	ScanTheme& th = ScanTheme::Get();
	FillRoundRect(g, ToRcF(rc), (float)S(10), th.Card());
	StrokeRoundRect(g, ToRcF(rc), (float)S(10), th.CardBorder(), 1.0f);
}

void CScannerDlg::DrawSectionHead(Graphics& g, const CRect& rc, int icon,
	const CString& title, const CString& right)
{
	ScanTheme& th = ScanTheme::Get();
	const CString& fam = th.FontFamily();
	DrawIcon(g, icon, RectF((REAL)rc.left, (REAL)(rc.top + S(3)), (REAL)S(14), (REAL)S(14)),
		th.IconMuted(), 1.3f);
	DrawLabel(g, title, RectF((REAL)(rc.left + S(21)), (REAL)rc.top,
		(REAL)(rc.right - rc.left - S(21) - S(110)), (REAL)rc.Height()),
		th.TextStrong(), 11.5f, fam, SCAN_LEFT, true);
	if (!right.IsEmpty())
		DrawLabel(g, right, RectF((REAL)(rc.right - S(120)), (REAL)rc.top,
			(REAL)S(120), (REAL)rc.Height()), th.TextFaint(), 10.0f, fam, SCAN_RIGHT);
}

void CScannerDlg::DrawRowSeparator(Graphics& g, const CRect& rcRow)
{
	ScanTheme& th = ScanTheme::Get();
	CSkinMgr::DrawLine(g, th.SoftBorder(), 1, rcRow.left, rcRow.bottom - 1,
		rcRow.right, rcRow.bottom - 1);
}

void CScannerDlg::DrawRowLabel(Graphics& g, const CRect& rcRow, const CString& label)
{
	ScanTheme& th = ScanTheme::Get();
	DrawLabel(g, label, RectF((REAL)rcRow.left, (REAL)rcRow.top, (REAL)S(78), (REAL)rcRow.Height()),
		th.TextLabel(), 11.5f, th.FontFamily(), SCAN_LEFT);
}

void CScannerDlg::DrawCombo(Graphics& g, const CRect& rc, const CString& text,
	bool enabled, bool hover)
{
	ScanTheme& th = ScanTheme::Get();
	FillRoundRect(g, ToRcF(rc), (float)S(7), enabled ? th.Card() : th.DisabledFill());
	StrokeRoundRect(g, ToRcF(rc), (float)S(7),
		hover && enabled ? th.Accent() : th.FieldBorder(), 1.0f);
	DrawLabel(g, text, RectF((REAL)(rc.left + S(9)), (REAL)rc.top,
		(REAL)(rc.right - rc.left - S(28)), (REAL)rc.Height()),
		enabled ? th.Text() : th.DisabledText(), 11.5f, th.FontFamily(), SCAN_LEFT, false, true);
	DrawIcon(g, SCAN_ICON_CHEVRON,
		RectF((REAL)(rc.right - S(21)), (REAL)(rc.top + (rc.Height() - S(12)) / 2),
			(REAL)S(12), (REAL)S(12)),
		enabled ? th.IconMuted() : th.DisabledText(), 1.3f);
}

void CScannerDlg::DrawButton(Graphics& g, const CRect& rc, const CString& text,
	bool primary, bool compact, bool enabled, int iconId, bool hover)
{
	ScanTheme& th = ScanTheme::Get();
	Color bg = primary ? th.Accent() : th.Card();
	Color border = primary ? th.Accent() : Blend(th.TextMuted(), th.Card(), 0.35f);
	Color txt = primary ? Color(255, 255, 255, 255) : th.Text();
	if (primary && hover && enabled) { bg = th.AccentHover(); border = th.AccentHover(); }
	if (!primary && hover && enabled) { bg = th.RowHover(); }
	if (!enabled)
	{
		bg = primary ? Blend(th.Accent(), th.Card(), 0.55f) : th.DisabledFill();
		border = Blend(border, th.Card(), 0.55f);
		txt = primary ? Color(210, 255, 255, 255) : th.DisabledText();
	}

	FillRoundRect(g, ToRcF(rc), (float)S(compact ? 7 : 8), bg);
	StrokeRoundRect(g, ToRcF(rc), (float)S(compact ? 7 : 8), border, 1.0f);

	float em = compact ? 11.0f : 12.5f;
	SizeF sz = MeasureLabel(g, text, em, th.FontFamily(), false);
	REAL iconW = (iconId >= 0) ? S(16) : 0;
	REAL gap = (iconId >= 0) ? S(7) : 0;
	REAL total = iconW + gap + sz.Width;
	REAL left = rc.left + (rc.Width() - total) / 2;
	if (iconId >= 0)
	{
		DrawIcon(g, iconId, RectF(left, (REAL)(rc.top + (rc.Height() - S(16)) / 2),
			(REAL)S(16), (REAL)S(16)), txt, 1.4f);
		left += iconW + gap;
	}
	DrawLabel(g, text, RectF(left, (REAL)rc.top, (REAL)(rc.right - left), (REAL)rc.Height()),
		txt, em, th.FontFamily(), SCAN_LEFT);
}

void CScannerDlg::DrawCheckLine(Graphics& g, const CRect& rc, const CString& text,
	bool on, bool enabled)
{
	ScanTheme& th = ScanTheme::Get();
	RectF box((REAL)rc.left, (REAL)(rc.top + (rc.Height() - S(16)) / 2), (REAL)S(16), (REAL)S(16));
	DrawCheckBox(g, box, on, enabled, th.Accent(), Blend(th.TextMuted(), th.Card(), 0.55f),
		th.DisabledFill());
	DrawLabel(g, text, RectF((REAL)(rc.left + S(22)), (REAL)rc.top, (REAL)(rc.right - rc.left - S(22)),
		(REAL)rc.Height()), enabled ? th.TextLabel() : th.DisabledText(),
		11.5f, th.FontFamily(), SCAN_LEFT);
}

void CScannerDlg::DrawNote(Graphics& g, const CRect& rc, const CString& text,
	bool warn, int iconId)
{
	ScanTheme& th = ScanTheme::Get();
	Color bg = warn ? th.DangerWeak() : th.AccentWeak();
	Color border = warn ? WithAlpha(th.Danger(), 82) : WithAlpha(th.Accent(), 66);
	Color fg = warn ? Blend(th.Danger(), th.Text(), 0.55f) : Blend(th.Accent(), th.Text(), 0.65f);
	Color icon = warn ? th.Danger() : th.Accent();

	FillRoundRect(g, ToRcF(rc), (float)S(8), bg);
	StrokeRoundRect(g, ToRcF(rc), (float)S(8), border, 1.0f);
	DrawIcon(g, iconId, RectF((REAL)(rc.left + S(10)), (REAL)(rc.top + S(9)),
		(REAL)S(14), (REAL)S(14)), icon, 1.3f);
	DrawLabelWrap(g, text, RectF((REAL)(rc.left + S(30)), (REAL)(rc.top + S(6)),
		(REAL)(rc.Width() - S(40)), (REAL)(rc.Height() - S(8))),
		fg, 10.5f, th.FontFamily());
}

void CScannerDlg::DrawToast(Graphics& g)
{
	if (m_toast.IsEmpty() || ::GetTickCount() > m_toastUntil)
		return;
	ScanTheme& th = ScanTheme::Get();
	SizeF sz = MeasureLabel(g, m_toast, 12, th.FontFamily(), false);
	REAL w = sz.Width + S(30);
	REAL h = S(32);
	if (w > m_rcClient.Width() - S(40)) w = m_rcClient.Width() - S(40);
	RectF rc((m_rcClient.Width() - w) / 2, (REAL)(m_rcClient.bottom - S(28) - h),
		w, h);
	FillRoundRect(g, rc, (float)S(8), th.TextStrong());
	DrawLabel(g, m_toast, RectF(rc.X + S(15), rc.Y, rc.Width - S(30), rc.Height),
		Color(255, 242, 242, 244), 12, th.FontFamily(), SCAN_CENTER, false, true);
}

void CScannerDlg::DrawPopup(Graphics& g)
{
	if (m_comboOpen == CMB_NONE || m_comboItems.empty()) return;
	ScanTheme& th = ScanTheme::Get();
	const CString& fam = th.FontFamily();

	int itemH = S(28);
	int pad = S(5);
	int w = m_rcComboAnchor.Width() > S(190) ? m_rcComboAnchor.Width() : S(190);
	int h = (int)m_comboItems.size() * itemH + pad * 2;
	int x = m_rcComboAnchor.left;
	if (x + w > m_rcClient.right - S(8)) x = m_rcClient.right - S(8) - w;
	if (x < S(8)) x = S(8);
	int y = m_rcComboAnchor.bottom + S(4);
	if (y + h > m_rcClient.bottom - S(8))
		y = m_rcComboAnchor.top - h - S(4);
	if (y < S(8)) y = S(8);
	CRect rc(x, y, x + w, y + h);

	CPoint pt;
	::GetCursorPos(&pt);
	ScreenToClient(&pt);

	AddHit(CRect(0, 0, m_rcClient.right, m_rcClient.bottom), HIT_POPUP_BG);
	FillRoundRect(g, ToRcF(rc), (float)S(9), th.PopupBg());
	StrokeRoundRect(g, ToRcF(rc), (float)S(9), th.PopupBorder(), 1.0f);

	for (int i = 0; i < (int)m_comboItems.size(); ++i)
	{
		CRect ri(rc.left + pad, rc.top + pad + i * itemH, rc.right - pad, rc.top + pad + (i + 1) * itemH);
		bool selected = (i == m_comboSel);
		bool hover = ri.PtInRect(pt);
		if (selected || hover)
			FillRoundRect(g, ToRcF(ri), (float)S(6), selected ? th.AccentWeak() : th.RowHover());
		DrawLabel(g, m_comboItems[i], RectF((REAL)(ri.left + S(9)), (REAL)ri.top,
			(REAL)(ri.Width() - S(18)), (REAL)ri.Height()),
			selected ? th.Accent() : th.Text(), 11.5f, fam, SCAN_LEFT, selected, true);
		AddHit(ri, HIT_POPUP_ITEM, i);
	}
}





void CScannerDlg::DrawSettings(Graphics& g)
{
	ScanTheme& th = ScanTheme::Get();
	const CString& fam = th.FontFamily();

	DrawHeader(g, Str(IDS_SCAN_TITLE), false);

	
	g.SetClip(ToRcF(m_rcBody));

	
	DrawSectionCard(g, m_rcScannerSec);
	{
		CRect rc = m_rcScannerSec;
		int cl = rc.left + S(13);
		int cr = rc.right - S(13);
		CRect rcHead(cl, rc.top + S(11), cr, rc.top + S(39));
		DrawSectionHead(g, rcHead, SCAN_ICON_SCANNER, Str(IDS_SCAN_SECTION_SCANNER), L"TWAIN");

		DrawRowLabel(g, m_rcDeviceRow, Str(IDS_SCAN_DEVICE));
		CString csDev;
		bool devEnabled = !m_bDetecting && !m_bProbing && !m_caps.devices.empty();
		if (m_bDetecting) csDev = Str(IDS_SCAN_DETECTING_DEVICE);
		else if (m_caps.devices.empty()) csDev = Str(IDS_SCAN_NO_SCANNER_DEVICE);
		else csDev = m_settings.device;
		DrawCombo(g, m_rcDeviceCombo, csDev, devEnabled, IsHovered(m_rcDeviceCombo));

		DrawButton(g, m_rcRefresh, Str(IDS_SCAN_REDETECT), false, true,
			!m_bDetecting && !m_bProbing && !m_detect, SCAN_ICON_REFRESH, IsHovered(m_rcRefresh));
		DrawRowSeparator(g, m_rcDeviceRow);

		
		bool errLine = !m_bDetecting && (m_caps.status != scan::DETECT_OK || m_caps.devices.empty());
		DrawIcon(g, SCAN_ICON_INFO,
			RectF((REAL)m_rcStatusLine.left, (REAL)(m_rcStatusLine.top + S(3)),
				(REAL)S(12), (REAL)S(12)), errLine ? th.Danger() : th.TextFaint(), 1.2f);
		DrawLabel(g, StatusLine(), RectF((REAL)(m_rcStatusLine.left + S(18)), (REAL)m_rcStatusLine.top,
			(REAL)(m_rcStatusLine.Width() - S(18)), (REAL)m_rcStatusLine.Height()),
			errLine ? Blend(th.Danger(), th.Text(), 0.55f) : th.TextMuted(),
			10.5f, fam, SCAN_LEFT, false, true);

		
		bool wia = scan::IsWiaSource(m_settings.device);
		bool canDriverUI = !m_bDetecting && !m_bProbing && m_caps.uiControllable && !wia;
		bool driverOn = m_settings.useDriverUI || wia;
		DrawCheckLine(g, m_rcCheckDriver, Str(IDS_SCAN_USE_DRIVER_UI), driverOn, canDriverUI);
		DrawLabel(g, Str(IDS_SCAN_USE_DRIVER_UI_NOTE),
			RectF((REAL)(m_rcCheckDriver.left + S(22)), (REAL)m_rcCheckDriver.bottom,
				(REAL)(m_rcCheckDriver.Width() - S(22)), (REAL)S(15)),
			th.TextFaint(), 10.0f, fam, SCAN_LEFT);

		if (!m_rcDetectingNote.IsRectEmpty())
		{
			bool warn = m_bProbeTimedOut && !m_bDetecting && !m_bProbing;
			CString csNote = warn ? Str(IDS_SCAN_PROBE_TIMEOUT_NOTE)
				: (m_bDetectSlow ? Str(IDS_SCAN_SLOW_NOTE) : Str(IDS_SCAN_DETECTING_NOTE));
			DrawNote(g, m_rcDetectingNote, csNote, warn, warn ? SCAN_ICON_WARN : SCAN_ICON_INFO);
		}

		if (!m_rcEmpty.IsRectEmpty())
		{
			RectF ico((REAL)((m_rcEmpty.left + m_rcEmpty.right) / 2 - S(19)),
				(REAL)(m_rcEmpty.top + S(4)), (REAL)S(38), (REAL)S(38));
			FillRoundRect(g, ico, (float)S(10), th.SlotBg());
			DrawIcon(g, SCAN_ICON_SCANNER, RectF(ico.X + S(9), ico.Y + S(9), (REAL)S(20), (REAL)S(20)),
				th.IconMuted(), 1.3f);

			CString csTitle, csBody;
			if (m_caps.status == scan::DETECT_TWAIN_MISSING)
			{
				csTitle = Str(IDS_SCAN_TWAIN_MISSING_TITLE);
				csBody = Str(IDS_SCAN_TWAIN_MISSING_BODY);
			}
			else if (m_caps.status == scan::DETECT_OPEN_FAILED)
			{
				csTitle = Str(IDS_SCAN_OPEN_FAILED_TITLE);
				csBody = Str(IDS_SCAN_OPEN_FAILED_BODY);
			}
			else
			{
				csTitle = Str(IDS_SCAN_NO_SCANNER_TITLE);
				csBody = Str(IDS_SCAN_NO_SCANNER_BODY);
			}
			DrawLabel(g, csTitle, RectF((REAL)m_rcEmpty.left, (REAL)(m_rcEmpty.top + S(46)),
				(REAL)m_rcEmpty.Width(), (REAL)S(18)), th.TextLabel(), 12.0f, fam, SCAN_CENTER, false, true);
			DrawLabelWrap(g, csBody, RectF((REAL)(m_rcEmpty.left + S(20)), (REAL)(m_rcEmpty.top + S(66)),
				(REAL)(m_rcEmpty.Width() - S(40)), (REAL)(m_rcEmpty.Height() - S(68))),
				th.TextFaint(), 10.5f, fam, false, SCAN_CENTER);
		}
		if (!m_rcWarnNote.IsRectEmpty())
			DrawNote(g, m_rcWarnNote, Str(IDS_SCAN_NO_SCANNER_WARN), true, SCAN_ICON_WARN);
		if (!m_rcDriverNote.IsRectEmpty())
			DrawNote(g, m_rcDriverNote, Str(IDS_SCAN_DRIVER_NOTE), false, SCAN_ICON_INFO);
	}

	
	DrawSectionCard(g, m_rcInputSec);
	{
		CRect rc = m_rcInputSec;
		int cl = rc.left + S(13);
		int cr = rc.right - S(13);
		CRect rcHead(cl, rc.top + S(11), cr, rc.top + S(39));
		CString csMode = m_settings.useDriverUI ? Str(IDS_SCAN_DRIVER_SETTINGS) : Str(IDS_SCAN_CUSTOM_SETTINGS);
		DrawSectionHead(g, rcHead, SCAN_ICON_TRAY, Str(IDS_SCAN_SECTION_INPUT), csMode);

		bool devOn = DeviceControlsEnabled();
		bool canEdit = !m_bDetecting && !m_bProbing;

		DrawRowLabel(g, m_rcSourceRow, Str(IDS_SCAN_SOURCE));
		DrawCombo(g, m_rcSourceCombo, SourceName(m_settings.source), devOn, IsHovered(m_rcSourceCombo));
		DrawRowSeparator(g, m_rcSourceRow);

		DrawRowLabel(g, m_rcDuplexRow, Str(IDS_SCAN_DUPLEX));
		bool dupOn = devOn && m_caps.duplex && m_settings.source != scan::SOURCE_FLATBED;
		DrawCheckLine(g, m_rcCheckDuplex, Str(IDS_SCAN_SCAN_BOTH_SIDES), m_settings.duplex, dupOn);
		DrawLabel(g, Str(IDS_SCAN_FEEDER_ONLY),
			RectF((REAL)(m_rcCheckDuplex.left + S(22) + S(120)), (REAL)m_rcCheckDuplex.top,
				(REAL)S(120), (REAL)m_rcCheckDuplex.Height()),
			th.TextFaint(), 10.0f, fam, SCAN_LEFT);
		DrawRowSeparator(g, m_rcDuplexRow);

		DrawRowLabel(g, m_rcColorRow, Str(IDS_SCAN_COLOR_MODE));
		DrawCombo(g, m_rcColorCombo, ColorName(m_settings.color), devOn, IsHovered(m_rcColorCombo));
		DrawRowSeparator(g, m_rcColorRow);

		DrawRowLabel(g, m_rcDpiRow, Str(IDS_SCAN_RESOLUTION));
		CString csDpi; csDpi.Format(Str(IDS_SCAN_DPI_FMT), m_settings.dpi);
		DrawCombo(g, m_rcDpiCombo, csDpi, devOn, IsHovered(m_rcDpiCombo));
		DrawRowSeparator(g, m_rcDpiRow);

		DrawRowLabel(g, m_rcPaperRow, Str(IDS_SCAN_PAPER));
		DrawCombo(g, m_rcPaperCombo, PaperName(m_settings.paper), devOn, IsHovered(m_rcPaperCombo));
		DrawRowSeparator(g, m_rcPaperRow);

		if (!m_rcCustomRow.IsRectEmpty())
		{
			DrawRowLabel(g, m_rcCustomRow, Str(IDS_SCAN_CUSTOM_SIZE));
			DrawLabel(g, L"×", RectF((REAL)(m_rcCustomW.right + S(4)), (REAL)m_rcCustomRow.top,
				(REAL)S(18), (REAL)S(34)), th.TextMuted(), 10.5f, fam, SCAN_CENTER);
			DrawLabel(g, Str(IDS_SCAN_MM), RectF((REAL)(m_rcCustomH.right + S(7)), (REAL)m_rcCustomRow.top,
				(REAL)S(30), (REAL)S(34)), th.TextMuted(), 10.5f, fam, SCAN_LEFT);
			DrawRowSeparator(g, m_rcCustomRow);
		}

		DrawRowLabel(g, m_rcQualityRow, Str(IDS_SCAN_QUALITY));
		DrawCombo(g, m_rcQualityCombo, QualityName(m_settings.quality), canEdit, IsHovered(m_rcQualityCombo));
		DrawLabel(g, Str(IDS_SCAN_QUALITY_HINT),
			RectF((REAL)(m_rcQualityCombo.right + S(10)), (REAL)m_rcQualityRow.top,
				(REAL)(cr - m_rcQualityCombo.right - S(10)), (REAL)S(34)),
			th.TextFaint(), 10.0f, fam, SCAN_LEFT);
		DrawRowSeparator(g, m_rcQualityRow);

		DrawRowLabel(g, m_rcContinuousRow, Str(IDS_SCAN_CONTINUOUS));
		DrawCheckLine(g, m_rcCheckContinuous, Str(IDS_SCAN_PROMPT_MORE), m_settings.promptMore, canEdit);
	}

	
	DrawSectionCard(g, m_rcOutputSec);
	{
		CRect rc = m_rcOutputSec;
		int cl = rc.left + S(13);
		int cr = rc.right - S(13);
		CRect rcHead(cl, rc.top + S(11), cr, rc.top + S(39));
		DrawSectionHead(g, rcHead, SCAN_ICON_PLUS_DOC, Str(IDS_SCAN_SECTION_OUTPUT), Str(IDS_SCAN_SAVE_AS_PDF));

		auto drawCard = [&](const CRect& card, bool on, bool enabled, const CString& title,
			const CString& sub) {
			Color bg = on ? th.AccentWeak() : th.Card();
			Color border = on ? th.Accent() : Blend(th.TextMuted(), th.Card(), 0.35f);
			if (!enabled)
			{
				bg = th.DisabledFill();
				border = Blend(th.TextMuted(), th.Card(), 0.55f);
			}
			FillRoundRect(g, ToRcF(card), (float)S(9), bg);
			StrokeRoundRect(g, ToRcF(card), (float)S(9), border, 1.0f);
			DrawRadioDot(g, RectF((REAL)(card.left + S(10)), (REAL)(card.top + S(9)),
				(REAL)S(15), (REAL)S(15)), on, enabled, th.Accent(),
				Blend(th.TextMuted(), th.Card(), 0.55f), th.DisabledFill());
			DrawLabel(g, title, RectF((REAL)(card.left + S(33)), (REAL)(card.top + S(7)),
				(REAL)(card.Width() - S(42)), (REAL)S(18)),
				enabled ? th.TextStrong() : th.DisabledText(), 12.0f, fam, SCAN_LEFT, false, true);
			DrawLabelWrap(g, sub, RectF((REAL)(card.left + S(33)), (REAL)(card.top + S(25)),
				(REAL)(card.Width() - S(42)), (REAL)(card.Height() - S(27))),
				enabled ? th.TextFaint() : th.DisabledText(), 9.5f, fam);
		};

		CString csAppendSub = Str(IDS_SCAN_OUT_APPEND_SUB);
		if (!m_bAppendAllowed)
			csAppendSub = Str(IDS_SCAN_APPEND_DISABLED);
		drawCard(m_rcCardNew, m_outputMode == 0, true,
			Str(IDS_SCAN_OUT_NEW), Str(IDS_SCAN_OUT_NEW_SUB));
		drawCard(m_rcCardAppend, m_outputMode == 1, m_bAppendAllowed,
			Str(IDS_SCAN_OUT_APPEND), csAppendSub);

		if (!m_rcAppendChip.IsRectEmpty())
		{
			FillRoundRect(g, ToRcF(m_rcAppendChip), (float)S(8), th.ChipBg());
			StrokeRoundRect(g, ToRcF(m_rcAppendChip), (float)S(8), th.SoftBorder(), 1.0f);
			DrawIcon(g, SCAN_ICON_DOC,
				RectF((REAL)(m_rcAppendChip.left + S(9)), (REAL)(m_rcAppendChip.top + S(7)),
					(REAL)S(14), (REAL)S(14)), th.IconMuted(), 1.3f);
			CString csPre = Str(IDS_SCAN_APPEND_CHIP_PREFIX);
			CString csSuf = Str(IDS_SCAN_APPEND_CHIP_SUFFIX);
			REAL x = (REAL)(m_rcAppendChip.left + S(30));
			REAL y = (REAL)m_rcAppendChip.top;
			REAL hgt = (REAL)m_rcAppendChip.Height();
			DrawLabel(g, csPre, RectF(x, y, (REAL)S(90), hgt), th.TextLabel(), 10.5f, fam, SCAN_LEFT);
			SizeF szPre = MeasureLabel(g, csPre, 10.5f, fam, false);
			x += szPre.Width;
			DrawLabel(g, m_appendDocName, RectF(x, y, (REAL)S(220), hgt), th.TextStrong(), 10.5f, fam,
				SCAN_LEFT, true, true);
			SizeF szName = MeasureLabel(g, m_appendDocName, 10.5f, fam, true);
			x += szName.Width;
			DrawLabel(g, csSuf, RectF(x, y, (REAL)(m_rcAppendChip.right - S(100) - x), hgt),
				th.TextLabel(), 10.5f, fam, SCAN_LEFT);
			CString csSize; csSize.Format(Str(IDS_SCAN_APPEND_PAGES_FMT), m_appendOldCount);
			DrawLabel(g, csSize, RectF((REAL)(m_rcAppendChip.right - S(90)), y,
				(REAL)S(80), hgt), th.TextFaint(), 10.5f, fam, SCAN_RIGHT);
		}
	}

	g.ResetClip();
	DrawFooter(g);
}





void CScannerDlg::DrawFooter(Graphics& g)
{
	ScanTheme& th = ScanTheme::Get();
	CSkinMgr::DrawLine(g, th.Sep(), 1, m_rcFooter.left, m_rcFooter.top,
		m_rcFooter.right, m_rcFooter.top);

	if (m_state == UI_SETTINGS)
	{
		CString hint;
		if (m_bDetecting || m_bProbing) hint = Str(IDS_SCAN_FOOT_DETECTING);
		else if (m_caps.status != scan::DETECT_OK || m_caps.devices.empty())
			hint = Str(IDS_SCAN_NO_SCANNER_FOOT_HINT);
		else if (m_settings.useDriverUI) hint = Str(IDS_SCAN_DRIVER_FOOT_HINT);
		else hint = Str(IDS_SCAN_FOOT_HINT);
		DrawLabel(g, hint, RectF((REAL)S(18), (REAL)m_rcFooter.top,
			(REAL)(m_rcBtnCancel.left - S(30) - S(18)), (REAL)m_rcFooter.Height()),
			th.TextFaint(), 10.5f, th.FontFamily(), SCAN_LEFT, false, true);

		DrawButton(g, m_rcBtnCancel, Str(IDS_SCAN_CANCEL), false, false, true, -1,
			IsHovered(m_rcBtnCancel));
		DrawButton(g, m_rcBtnScan, Str(IDS_SCAN_START), true, false, ScanEnabled(),
			SCAN_ICON_SCANNER, IsHovered(m_rcBtnScan));
	}
	else if (m_state == UI_SCANNING)
	{
		DrawLabel(g, m_settings.device, RectF((REAL)S(18), (REAL)m_rcFooter.top,
			(REAL)(m_rcBtnMain2.left - S(30) - S(18)), (REAL)m_rcFooter.Height()),
			th.TextMuted(), 10.5f, th.FontFamily(), SCAN_LEFT, false, true);
		DrawButton(g, m_rcBtnMain2, Str(IDS_SCAN_CANCEL_SCAN), false, false, true, -1,
			IsHovered(m_rcBtnMain2));
	}
	else if (m_state == UI_MORE)
	{
		DrawButton(g, m_rcBtnMain1, Str(IDS_SCAN_FINISH), false, false, true, -1,
			IsHovered(m_rcBtnMain1));
		DrawButton(g, m_rcBtnMain2, Str(IDS_SCAN_SCAN_MORE), true, false, true, -1,
			IsHovered(m_rcBtnMain2));
	}
	else if (m_state == UI_BUILDING)
	{
		DrawLabel(g, Str(IDS_SCAN_BUILD_HINT), RectF((REAL)S(18), (REAL)m_rcFooter.top,
			(REAL)(m_rcBtnMain2.left - S(30) - S(18)), (REAL)m_rcFooter.Height()),
			th.TextFaint(), 10.5f, th.FontFamily(), SCAN_LEFT, false, true);
		DrawButton(g, m_rcBtnMain2, Str(IDS_SCAN_CANCEL), false, false, !m_bBuildCancelByUser, -1,
			IsHovered(m_rcBtnMain2));
	}
	else if (m_state == UI_DONE)
	{
		if (m_outputMode == 0)
		{
			DrawButton(g, m_rcBtnMain1, Str(IDS_SCAN_SAVE_LATER), false, false, true, -1,
				IsHovered(m_rcBtnMain1));
			DrawButton(g, m_rcBtnMain2, Str(IDS_SCAN_SAVE), true, false, true, SCAN_ICON_SAVE,
				IsHovered(m_rcBtnMain2));
		}
		else
		{
			DrawButton(g, m_rcBtnMain2, Str(IDS_SCAN_DONE), true, false, true, -1,
				IsHovered(m_rcBtnMain2));
		}
	}
	else if (m_state == UI_ERROR)
	{
		DrawButton(g, m_rcBtnMain1, Str(IDS_SCAN_ERR_CLOSE), false, false, true, -1,
			IsHovered(m_rcBtnMain1));
		DrawButton(g, m_rcBtnMain2, Str(IDS_SCAN_ERR_RETRY), true, false, true, -1,
			IsHovered(m_rcBtnMain2));
	}
}

void CScannerDlg::DrawScanning(Graphics& g)
{
	ScanTheme& th = ScanTheme::Get();
	const CString& fam = th.FontFamily();
	DrawHeader(g, Str(IDS_SCAN_SCANNING_TITLE), false);

	int left = S(18);
	int right = m_rcClient.right - S(18);
	int y = m_rcBody.top + S(16);
	int cur = m_currentPage;

	CString csHead;
	if (cur > 0) csHead.Format(Str(IDS_SCAN_RECEIVING_FMT), cur);
	else csHead = Str(IDS_SCAN_WAITING_HEAD);
	DrawLabel(g, csHead, RectF((REAL)left, (REAL)y, (REAL)(right - left - S(100)), (REAL)S(22)),
		th.TextStrong(), 14, fam, SCAN_LEFT, true, true);
	CString csCount; csCount.Format(Str(IDS_SCAN_SCANNED_FMT), (int)m_pages.size());
	DrawLabel(g, csCount, RectF((REAL)(right - S(120)), (REAL)y, (REAL)S(120), (REAL)S(22)),
		th.TextMuted(), 11, fam, SCAN_RIGHT);
	y += S(24);

	DrawLabel(g, Str(IDS_SCAN_SCAN_SUB), RectF((REAL)left, (REAL)y, (REAL)(right - left), (REAL)S(18)),
		th.TextMuted(), 10.5f, fam, SCAN_LEFT, false, true);
	y += S(26);

	CRect rcSummary(left, y, right, y + S(40));
	FillRoundRect(g, ToRcF(rcSummary), (float)S(9), th.Card());
	StrokeRoundRect(g, ToRcF(rcSummary), (float)S(9), th.CardBorder(), 1.0f);
	DrawIcon(g, SCAN_ICON_DOC, RectF((REAL)(left + S(11)), (REAL)(y + S(13)), (REAL)S(14), (REAL)S(14)),
		th.IconMuted(), 1.3f);
	DrawLabel(g, Str(IDS_SCAN_THIS_SCAN), RectF((REAL)(left + S(32)), (REAL)y, (REAL)S(80), (REAL)S(40)),
		th.TextLabel(), 11, fam, SCAN_LEFT);
	CString csDone; csDone.Format(Str(IDS_SCAN_PAGES_DONE_FMT), (int)m_pages.size());
	DrawLabel(g, csDone, RectF((REAL)(left + S(106)), (REAL)y, (REAL)S(150), (REAL)S(40)),
		th.TextStrong(), 11, fam, SCAN_LEFT, true);
	CString csSize;
	csSize.Format(Str(IDS_SCAN_ABOUT_FMT), (LPCWSTR)scan::FormatBytes(PagesBytes()));
	DrawLabel(g, csSize, RectF((REAL)(right - S(140)), (REAL)y, (REAL)S(130), (REAL)S(40)),
		th.TextMuted(), 10.5f, fam, SCAN_RIGHT);
	y += S(50);

	m_rcPageList = CRect(left, y, right, y + S(196));
	FillRoundRect(g, ToRcF(m_rcPageList), (float)S(9), th.Card());
	StrokeRoundRect(g, ToRcF(m_rcPageList), (float)S(9), th.CardBorder(), 1.0f);

	int rowH = S(34);
	int maxRows = (m_rcPageList.Height() - S(2)) / rowH;
	if (maxRows < 1) maxRows = 1;
	int totalRows = (int)m_pages.size() + (cur > 0 ? 1 : 0) + 1;
	int start = totalRows > maxRows ? totalRows - maxRows : 0;
	
	int drawY = m_rcPageList.top + S(1);
	int idx = 0;
	for (int i = 0; i < (int)m_pages.size(); ++i)
	{
		int rowNo = idx++;
		if (rowNo < start)
			continue;
		CRect row(m_rcPageList.left + S(1), drawY, m_rcPageList.right - S(1), drawY + rowH);
		if (row.bottom > m_rcPageList.bottom - S(1)) break;
		CString csIdx; csIdx.Format(Str(IDS_SCAN_PAGE_IDX_FMT), i + 1);
		DrawLabel(g, csIdx, RectF((REAL)(row.left + S(10)), (REAL)row.top, (REAL)S(54), (REAL)row.Height()),
			th.TextLabel(), 11, fam, SCAN_LEFT, true);
		DrawLabel(g, PageInfo(m_pages[i]), RectF((REAL)(row.left + S(66)), (REAL)row.top,
			(REAL)(row.Width() - S(150)), (REAL)row.Height()), th.TextMuted(), 10.5f, fam, SCAN_LEFT, false, true);
		DrawLabel(g, scan::FormatBytes(m_pages[i].bytes),
			RectF((REAL)(row.right - S(84)), (REAL)row.top, (REAL)S(60), (REAL)row.Height()),
			th.TextFaint(), 10.5f, fam, SCAN_RIGHT);
		DrawIcon(g, SCAN_ICON_CHECK, RectF((REAL)(row.right - S(20)), (REAL)(row.top + S(10)),
			(REAL)S(13), (REAL)S(13)), th.Success(), 1.8f);
		if (row.bottom < m_rcPageList.bottom - S(1))
			CSkinMgr::DrawLine(g, th.SoftBorder(), 1, row.left, row.bottom - 1, row.right, row.bottom - 1);
		drawY += rowH;
	}

	if (cur > 0)
	{
		int rowNo = idx++;
		if (rowNo >= start)
		{
			CRect row(m_rcPageList.left + S(1), drawY, m_rcPageList.right - S(1), drawY + rowH);
			SolidBrush rowBg(th.AccentWeak());
			g.FillRectangle(&rowBg, ToRcF(row));
			CString csIdx; csIdx.Format(Str(IDS_SCAN_PAGE_IDX_FMT), cur);
			DrawLabel(g, csIdx, RectF((REAL)(row.left + S(10)), (REAL)row.top, (REAL)S(54), (REAL)row.Height()),
				th.Accent(), 11, fam, SCAN_LEFT, true);
			DrawLabel(g, Str(IDS_SCAN_RECEIVING_DATA), RectF((REAL)(row.left + S(66)), (REAL)row.top,
				(REAL)(row.Width() - S(150)), (REAL)row.Height()), th.TextMuted(), 10.5f, fam, SCAN_LEFT, false, true);
			DrawLabel(g, L"—", RectF((REAL)(row.right - S(84)), (REAL)row.top, (REAL)S(60), (REAL)row.Height()),
				th.TextFaint(), 10.5f, fam, SCAN_RIGHT);
			DrawIcon(g, SCAN_ICON_REFRESH, RectF((REAL)(row.right - S(20)), (REAL)(row.top + S(10)),
				(REAL)S(13), (REAL)S(13)), th.Accent(), 1.5f);
			drawY += rowH;
		}
	}

	int waitRow = idx++;
	if (waitRow >= start && drawY + rowH <= m_rcPageList.bottom - S(1))
	{
		CRect row(m_rcPageList.left + S(1), drawY, m_rcPageList.right - S(1), drawY + rowH);
		DrawLabel(g, Str(IDS_SCAN_WAITING), RectF((REAL)(row.left + S(66)), (REAL)row.top,
			(REAL)(row.Width() - S(80)), (REAL)row.Height()), th.TextFaint(), 10.5f, fam, SCAN_LEFT);
	}

	y = m_rcPageList.bottom + S(10);
	DrawLabelWrap(g, Str(IDS_SCAN_SCAN_HINT), RectF((REAL)left, (REAL)y,
		(REAL)(right - left), (REAL)S(34)), th.TextFaint(), 10.0f, fam);

	DrawFooter(g);
}

void CScannerDlg::DrawMore(Graphics& g)
{
	ScanTheme& th = ScanTheme::Get();
	const CString& fam = th.FontFamily();
	DrawHeader(g, Str(IDS_SCAN_MORE_TITLE), false);

	int left = S(18);
	int right = m_rcClient.right - S(18);
	int y = m_rcBody.top + S(20);

	CString csBig; csBig.Format(L"%d", (int)m_pages.size());
	DrawLabel(g, csBig, RectF((REAL)left, (REAL)y, (REAL)S(48), (REAL)S(36)),
		th.TextStrong(), 26, fam, SCAN_LEFT, true);
	CString csStat;
	csStat.Format(Str(IDS_SCAN_MORE_STAT_FMT),
		(LPCWSTR)scan::FormatBytes(PagesBytes()));
	DrawLabel(g, csStat, RectF((REAL)(left + S(50)), (REAL)y, (REAL)(right - left - S(50)), (REAL)S(36)),
		th.TextMuted(), 11.5f, fam, SCAN_LEFT, false, true, false);
	y += S(44);

	DrawLabelWrap(g, Str(IDS_SCAN_MORE_LEAD), RectF((REAL)left, (REAL)y,
		(REAL)(right - left), (REAL)S(42)), th.TextLabel(), 11.5f, fam);
	y += S(50);

	CRect box(left, y, right, y + S(66));
	FillRoundRect(g, ToRcF(box), (float)S(9), th.Card());
	StrokeRoundRect(g, ToRcF(box), (float)S(9), th.CardBorder(), 1.0f);
	DrawIcon(g, SCAN_ICON_INFO, RectF((REAL)(left + S(10)), (REAL)(y + S(10)), (REAL)S(13), (REAL)S(13)),
		th.Accent(), 1.3f);
	DrawLabelWrap(g, Str(IDS_SCAN_MORE_INFO1), RectF((REAL)(left + S(30)), (REAL)(y + S(8)),
		(REAL)(right - left - S(40)), (REAL)S(26)), th.TextLabel(), 10.5f, fam);
	DrawIcon(g, SCAN_ICON_INFO, RectF((REAL)(left + S(10)), (REAL)(y + S(38)), (REAL)S(13), (REAL)S(13)),
		th.Accent(), 1.3f);
	DrawLabelWrap(g, Str(IDS_SCAN_MORE_INFO2), RectF((REAL)(left + S(30)), (REAL)(y + S(36)),
		(REAL)(right - left - S(40)), (REAL)S(26)), th.TextLabel(), 10.5f, fam);
	y += S(78);

	CRect rcCheck(left + S(4), y, right, y + S(24));
	DrawCheckLine(g, rcCheck, Str(IDS_SCAN_KEEP_SETTINGS), m_bMoreKeep, true);
	AddHit(rcCheck, HIT_CHECK_KEEP);

	DrawFooter(g);
}

void CScannerDlg::DrawBuilding(Graphics& g)
{
	ScanTheme& th = ScanTheme::Get();
	const CString& fam = th.FontFamily();
	DrawHeader(g, Str(IDS_SCAN_BUILD_TITLE), false);

	int left = S(18);
	int right = m_rcClient.right - S(18);
	int y = m_rcBody.top + S(16);

	RectF track((REAL)left, (REAL)y, (REAL)(right - left), (REAL)S(8));
	DrawProgressTrack(g, track, (float)m_buildPercent, th.TrackBg(), th.Accent());
	y += S(18);

	DrawLabel(g, BuildStageText(), RectF((REAL)left, (REAL)y, (REAL)(right - left - S(60)), (REAL)S(18)),
		th.TextLabel(), 11, fam, SCAN_LEFT, false, true);
	CString csPct; csPct.Format(L"%d%%", m_buildPercent);
	DrawLabel(g, csPct, RectF((REAL)(right - S(60)), (REAL)y, (REAL)S(60), (REAL)S(18)),
		th.Accent(), 11, fam, SCAN_RIGHT, true);
	y += S(24);

	auto drawStep = [&](const CString& text, bool done, bool active) {
		CRect row(left, y, right, y + S(30));
		CSkinMgr::DrawLine(g, th.Sep(), 1, row.left, row.bottom - 1, row.right, row.bottom - 1);
		RectF dot((REAL)left, (REAL)(y + S(8)), (REAL)S(15), (REAL)S(15));
		if (done)
		{
			SolidBrush br(th.Accent());
			g.FillEllipse(&br, dot);
			DrawIcon(g, SCAN_ICON_CHECK, RectF(dot.X + S(3), dot.Y + S(3), (REAL)S(9), (REAL)S(9)),
				Color(255, 255, 255, 255), 1.6f);
		}
		else
		{
			Pen pen(active ? th.Accent() : Blend(th.TextMuted(), th.Card(), 0.45f), 1.0f);
			g.DrawEllipse(&pen, dot);
		}
		DrawLabel(g, text, RectF((REAL)(left + S(23)), (REAL)y, (REAL)(right - left - S(80)), (REAL)S(30)),
			active ? th.Accent() : (done ? th.TextLabel() : th.TextFaint()), 11,
			fam, SCAN_LEFT, active, true);
		CString csSide = done ? Str(IDS_SCAN_STEP_DONE) : (active ? Str(IDS_SCAN_STEP_ACTIVE) : L"");
		DrawLabel(g, csSide, RectF((REAL)(right - S(70)), (REAL)y, (REAL)S(70), (REAL)S(30)),
			th.TextFaint(), 10, fam, SCAN_RIGHT);
		y += S(30);
	};

	bool mergeDone = (m_buildStage > 0) || m_buildPercent >= (m_buildHasBw ? 70 : 95);
	bool mergeActive = !mergeDone;
	drawStep(BuildStageTextForMerge(), mergeDone, mergeActive);

	if (m_buildHasBw)
	{
		bool monoDone = (m_buildStage > 1) || m_buildPercent >= 95;
		bool monoActive = (m_buildStage == 1) && !monoDone;
		drawStep(Str(IDS_SCAN_COMPRESS_MONO), monoDone, monoActive);
	}

	bool prepActive = (m_buildStage >= 2) || (m_buildPercent >= 95);
	drawStep(Str(IDS_SCAN_PREPARE_DOC), m_buildPercent >= 100, prepActive);

	DrawFooter(g);
}

void CScannerDlg::DrawDone(Graphics& g)
{
	ScanTheme& th = ScanTheme::Get();
	const CString& fam = th.FontFamily();
	int cx = m_rcClient.Width() / 2;
	int y = S(26);

	RectF badge((REAL)(cx - S(27)), (REAL)y, (REAL)S(54), (REAL)S(54));
	SolidBrush badgeBg(th.AccentWeak());
	g.FillEllipse(&badgeBg, badge);
	DrawIcon(g, SCAN_ICON_CHECK_CIRCLE,
		RectF(badge.X + S(14), badge.Y + S(14), (REAL)S(26), (REAL)S(26)), th.Accent(), 2.0f);
	y += S(66);

	DrawLabel(g, DoneTitle(), RectF((REAL)S(22), (REAL)y, (REAL)(m_rcClient.Width() - S(44)), (REAL)S(24)),
		th.TextStrong(), 16, fam, SCAN_CENTER, true);
	y += S(30);

	DrawLabelWrap(g, DoneLead(), RectF((REAL)S(30), (REAL)y, (REAL)(m_rcClient.Width() - S(60)), (REAL)S(40)),
		th.TextMuted(), 11.5f, fam, false, SCAN_CENTER);
	y += S(48);

	CRect stats(S(22), y, m_rcClient.Width() - S(22), y + S(62));
	CSkinMgr::DrawLine(g, th.SoftBorder(), 1, stats.left, stats.top, stats.right, stats.top);
	CSkinMgr::DrawLine(g, th.SoftBorder(), 1, stats.left, stats.bottom, stats.right, stats.bottom);
	int third = stats.Width() / 3;
	for (int i = 0; i < 3; ++i)
	{
		CString csVal, csLabel;
		if (i == 0) { csVal.Format(L"%d", m_donePages); csLabel = Str(IDS_SCAN_STAT_PAGES); }
		else if (i == 1) { csVal = scan::FormatBytes(m_doneBytes); csLabel = Str(IDS_SCAN_STAT_SIZE); }
		else { csVal = scan::FormatDuration(m_doneElapsed); csLabel = Str(IDS_SCAN_STAT_TIME); }
		CRect col(stats.left + i * third, stats.top, stats.left + (i + 1) * third, stats.bottom);
		DrawLabel(g, csVal, RectF((REAL)col.left, (REAL)(col.top + S(10)), (REAL)col.Width(), (REAL)S(26)),
			th.TextStrong(), 19, fam, SCAN_CENTER, true);
		DrawLabel(g, csLabel, RectF((REAL)col.left, (REAL)(col.top + S(38)), (REAL)col.Width(), (REAL)S(16)),
			th.TextFaint(), 10, fam, SCAN_CENTER);
	}
	y += S(72);

	CRect doc(S(22), y, m_rcClient.Width() - S(22), y + S(34));
	FillRoundRect(g, ToRcF(doc), (float)S(8), th.Card());
	StrokeRoundRect(g, ToRcF(doc), (float)S(8), th.CardBorder(), 1.0f);
	DrawIcon(g, SCAN_ICON_DOC, RectF((REAL)(doc.left + S(9)), (REAL)(doc.top + S(10)), (REAL)S(14), (REAL)S(14)),
		th.IconMuted(), 1.3f);
	DrawLabel(g, DoneDocLine(), RectF((REAL)(doc.left + S(30)), (REAL)doc.top,
		(REAL)(doc.Width() - S(120)), (REAL)doc.Height()), th.TextLabel(), 10.5f, fam, SCAN_LEFT, false, true);
	DrawLabel(g, DoneDocSizeLine(), RectF((REAL)(doc.right - S(96)), (REAL)doc.top,
		(REAL)S(88), (REAL)doc.Height()), th.TextFaint(), 10.5f, fam, SCAN_RIGHT);
	y += S(44);

	DrawLabelWrap(g, DoneNote(), RectF((REAL)S(26), (REAL)y, (REAL)(m_rcClient.Width() - S(52)), (REAL)S(34)),
		th.TextFaint(), 10.0f, fam, false, SCAN_CENTER);

	DrawFooter(g);
}

void CScannerDlg::DrawError(Graphics& g)
{
	ScanTheme& th = ScanTheme::Get();
	const CString& fam = th.FontFamily();
	DrawHeader(g, m_errorDuringBuild ? Str(IDS_SCAN_ERR_CREATE) : Str(IDS_SCAN_ERR_TITLE), true);

	int left = S(18);
	int right = m_rcClient.right - S(18);
	int y = m_rcBody.top + S(18);

	RectF badge((REAL)left, (REAL)y, (REAL)S(36), (REAL)S(36));
	FillRoundRect(g, badge, (float)S(9), th.DangerWeak());
	DrawIcon(g, SCAN_ICON_WARN, RectF(badge.X + S(8.5f), badge.Y + S(8.5f), (REAL)S(19), (REAL)S(19)),
		th.Danger(), 1.4f);

	DrawLabel(g, ErrorTitle(), RectF((REAL)(left + S(46)), (REAL)(y + S(1)), (REAL)(right - left - S(46)), (REAL)S(20)),
		th.TextStrong(), 13, fam, SCAN_LEFT, true, true);
	DrawLabelWrap(g, ErrorLead(), RectF((REAL)(left + S(46)), (REAL)(y + S(22)),
		(REAL)(right - left - S(46)), (REAL)S(44)), th.TextLabel(), 11.5f, fam);
	y += S(76);

	CRect list(left, y, right, y + S(106));
	FillRoundRect(g, ToRcF(list), (float)S(8), th.Card());
	StrokeRoundRect(g, ToRcF(list), (float)S(8), th.CardBorder(), 1.0f);
	DrawLabel(g, Str(IDS_SCAN_ERR_CHECK), RectF((REAL)(left + S(12)), (REAL)(y + S(8)),
		(REAL)(list.Width() - S(24)), (REAL)S(16)), th.TextStrong(), 10.5f, fam, SCAN_LEFT, true);
	DrawLabelWrap(g, Str(IDS_SCAN_ERR_CHECK_1), RectF((REAL)(left + S(12)), (REAL)(y + S(28)),
		(REAL)(list.Width() - S(24)), (REAL)S(22)), th.TextLabel(), 10.5f, fam);
	DrawLabelWrap(g, Str(IDS_SCAN_ERR_CHECK_2), RectF((REAL)(left + S(12)), (REAL)(y + S(50)),
		(REAL)(list.Width() - S(24)), (REAL)S(22)), th.TextLabel(), 10.5f, fam);
	DrawLabelWrap(g, Str(IDS_SCAN_ERR_CHECK_3), RectF((REAL)(left + S(12)), (REAL)(y + S(72)),
		(REAL)(list.Width() - S(24)), (REAL)S(22)), th.TextLabel(), 10.5f, fam);

	DrawFooter(g);
}





CString CScannerDlg::ColorName(int mode) const
{
	if (mode == scan::COLOR_GRAY) return Str(IDS_SCAN_GRAY);
	if (mode == scan::COLOR_BW) return Str(IDS_SCAN_BW);
	return Str(IDS_SCAN_COLOR);
}

CString CScannerDlg::SourceName(int source) const
{
	if (source == scan::SOURCE_FLATBED) return Str(IDS_SCAN_SOURCE_FLATBED);
	if (source == scan::SOURCE_FEEDER) return Str(IDS_SCAN_SOURCE_FEEDER);
	return Str(IDS_SCAN_SOURCE_AUTO);
}

CString CScannerDlg::PaperName(int paper) const
{
	switch (paper)
	{
	case scan::PAPER_A4: return Str(IDS_SCAN_PAPER_A4);
	case scan::PAPER_LETTER: return Str(IDS_SCAN_PAPER_LETTER);
	case scan::PAPER_LEGAL: return Str(IDS_SCAN_PAPER_LEGAL);
	case scan::PAPER_A5: return Str(IDS_SCAN_PAPER_A5);
	case scan::PAPER_CUSTOM: return Str(IDS_SCAN_PAPER_CUSTOM);
	default: return Str(IDS_SCAN_PAPER_AUTO);
	}
}

CString CScannerDlg::QualityName(int quality) const
{
	if (quality == scan::QUALITY_HIGH) return Str(IDS_SCAN_QUALITY_HIGH);
	if (quality == scan::QUALITY_LOW) return Str(IDS_SCAN_QUALITY_LOW);
	return Str(IDS_SCAN_QUALITY_STD);
}

CString CScannerDlg::StatusLine() const
{
	if (m_bDetecting) return Str(IDS_SCAN_DETECTING_LINE);
	if (m_bProbing) return Str(IDS_SCAN_PROBING_LINE);
	if (m_bProbeTimedOut) return Str(IDS_SCAN_PROBE_TIMEOUT_LINE);
	if (m_caps.status == scan::DETECT_TWAIN_MISSING) return Str(IDS_SCAN_TWAIN_MISSING_LINE);
	if (m_caps.status == scan::DETECT_NO_SOURCE) return Str(IDS_SCAN_NO_SCANNER_SHORT);
	if (m_caps.status == scan::DETECT_OPEN_FAILED) return Str(IDS_SCAN_OPEN_FAILED_LINE);

	CString cs;
	if (m_caps.feeder)
		cs = Str(IDS_SCAN_STATUS_BOTH);
	else
		cs = Str(IDS_SCAN_STATUS_FLATBED);
	if (m_caps.duplex)
	{
		cs += L" · ";
		cs += Str(IDS_SCAN_STATUS_DUPLEX);
	}
	if (scan::IsWiaSource(m_settings.device))
	{
		cs += L" · ";
		cs += Str(IDS_SCAN_WIA_FORCED);
	}
	return cs;
}

CString CScannerDlg::PageInfo(const scan::Page& page) const
{
	CString cs;
	cs.Format(Str(IDS_SCAN_PAGE_INFO_FMT), page.width, page.height, page.dpi,
		(LPCWSTR)ColorName(page.color));
	return cs;
}

CString CScannerDlg::AppendReason() const
{
	return Str(IDS_SCAN_APPEND_DISABLED);
}

long long CScannerDlg::PagesBytes() const
{
	long long n = 0;
	for (size_t i = 0; i < m_pages.size(); ++i) n += m_pages[i].bytes;
	return n;
}

CString CScannerDlg::BuildStageText() const
{
	if (m_buildStage == 0)
	{
		CString cs;
		cs.Format(Str(IDS_SCAN_MERGE_FMT), (int)m_pages.size());
		return cs;
	}
	if (m_buildStage == 1) return Str(IDS_SCAN_COMPRESS_MONO);
	return Str(IDS_SCAN_PREPARE_DOC);
}

CString CScannerDlg::BuildStageTextForMerge() const
{
	CString cs;
	cs.Format(Str(IDS_SCAN_MERGE_FMT), (int)m_pages.size());
	return cs;
}

CString CScannerDlg::BuildPercentText() const
{
	CString cs; cs.Format(L"%d%%", m_buildPercent);
	return cs;
}

CString CScannerDlg::ErrorTitle() const
{
	switch (m_errorCode)
	{
	case scan::SCAN_ERR_TWAIN_MISSING: return Str(IDS_SCAN_ERR_TWAIN_MISSING);
	case scan::SCAN_ERR_NO_SOURCE: return Str(IDS_SCAN_ERR_NO_SOURCE);
	case scan::SCAN_ERR_OPEN: return Str(IDS_SCAN_ERR_OPEN);
	case scan::SCAN_ERR_PAPERJAM: return Str(IDS_SCAN_ERR_PAPERJAM);
	case scan::SCAN_ERR_NOPAPER: return Str(IDS_SCAN_ERR_NOPAPER);
	case scan::SCAN_ERR_OFFLINE: return Str(IDS_SCAN_ERR_OFFLINE);
	case scan::SCAN_ERR_BUSY: return Str(IDS_SCAN_ERR_BUSY);
	case scan::SCAN_ERR_INTERLOCK: return Str(IDS_SCAN_ERR_INTERLOCK);
	case scan::SCAN_ERR_CREATE_PDF: return Str(IDS_SCAN_ERR_CREATE);
	default: return Str(IDS_SCAN_ERR_SCAN);
	}
}

CString CScannerDlg::ErrorLead() const
{
	if (m_errorDuringBuild)
	{
		if (m_pages.empty()) return Str(IDS_SCAN_ERR_LEAD_NOPAGE);
		CString cs;
		cs.Format(Str(IDS_SCAN_ERR_LEAD_BUILD_FMT), (int)m_pages.size());
		return cs;
	}
	if (m_pages.empty()) return Str(IDS_SCAN_ERR_LEAD_NOPAGE);
	CString cs;
	cs.Format(Str(IDS_SCAN_ERR_LEAD_FMT), (int)m_pages.size());
	return cs;
}

CString CScannerDlg::DoneTitle() const
{
	return m_outputMode == 0 ? Str(IDS_SCAN_DONE_TITLE_NEW) : Str(IDS_SCAN_DONE_TITLE_APPEND);
}

CString CScannerDlg::DoneLead() const
{
	if (m_outputMode == 0) return Str(IDS_SCAN_DONE_LEAD_NEW);
	CString cs;
	cs.Format(Str(IDS_SCAN_DONE_LEAD_APPEND_FMT), m_donePages);
	return cs;
}

CString CScannerDlg::DoneDocLine() const
{
	if (m_outputMode == 0) return Str(IDS_SCAN_DONE_DOC_NEW);
	CString cs;
	cs.Format(Str(IDS_SCAN_DONE_DOC_APPEND_FMT), (LPCWSTR)m_appendDocName,
		m_appendOldCount, m_appendOldCount + m_donePages);
	return cs;
}

CString CScannerDlg::DoneDocSizeLine() const
{
	CString cs;
	if (m_outputMode == 0)
		cs.Format(Str(IDS_SCAN_DONE_DOC_NEW_SIZE_FMT), m_donePages);
	else
		cs.Format(Str(IDS_SCAN_DONE_DOC_APPEND_SIZE_FMT), m_donePages);
	return cs;
}

CString CScannerDlg::DoneNote() const
{
	return m_outputMode == 0 ? Str(IDS_SCAN_DONE_NOTE_NEW) : Str(IDS_SCAN_DONE_NOTE_APPEND);
}





LRESULT CScannerDlg::OnScanEvent(WPARAM, LPARAM)
{
	if (!m_notify) return 0;
	std::vector<scan::ScanEvent> events = m_notify->Drain();
	for (size_t i = 0; i < events.size(); ++i)
	{
		const scan::ScanEvent& e = events[i];
		if (e.type == scan::ScanEvent::EV_DETECT_FOUND)
		{
			KillTimer(1);
			m_bDetecting = false;
			m_bProbing = true;
			m_bProbeTimedOut = false;
			m_bDetectSlow = false;
			m_bHasDetected = true;
			m_caps = e.caps;
			if (!m_caps.selected.IsEmpty())
				m_settings.device = m_caps.selected;
			NormalizeSettingsToCaps();
			SetTimer(4, 4000, NULL);
			ResizeForState();
			Invalidate(FALSE);
		}
		else if (e.type == scan::ScanEvent::EV_DETECT_DONE)
		{
			KillTimer(1);
			KillTimer(4);
			m_bDetecting = false;
			m_bProbing = false;
			m_bProbeTimedOut = false;
			m_bDetectSlow = false;
			m_bHasDetected = true;
			m_caps = e.caps;
			m_detect.reset();
			if (m_caps.status == scan::DETECT_OK)
			{
				m_settings.device = m_caps.selected;
				NormalizeSettingsToCaps();
			}
			else if (!m_caps.selected.IsEmpty())
			{
				m_settings.device = m_caps.selected;
			}
			ResizeForState();
			Invalidate(FALSE);
		}
		else if (e.type == scan::ScanEvent::EV_PAGE_BEGIN)
		{
			m_currentPage = e.pageIndex;
			Invalidate(FALSE);
		}
		else if (e.type == scan::ScanEvent::EV_PAGE_DONE)
		{
			if ((int)m_pages.size() < e.pageIndex)
				m_pages.push_back(e.page);
			else if (e.pageIndex > 0 && e.pageIndex <= (int)m_pages.size())
				m_pages[e.pageIndex - 1] = e.page;
			m_currentPage = 0;
			Invalidate(FALSE);
		}
		else if (e.type == scan::ScanEvent::EV_BATCH_DONE)
		{
			m_pages = e.pages;
			m_currentPage = 0;
			m_bMoreKeep = true;
			SetState(UI_MORE);
		}
		else if (e.type == scan::ScanEvent::EV_SCAN_DONE)
		{
			m_scan.reset();
			m_pages = e.pages;
			m_currentPage = 0;
			if (e.status == scan::SCAN_OK)
			{
				StartBuild();
			}
			else if (e.status == scan::SCAN_CANCELLED)
			{
				if (m_pages.empty())
				{
					ShowToast(Str(IDS_SCAN_TOAST_NOPAGE));
					CleanupTemp();
					EndDialog(IDCANCEL);
				}
				else
				{
					m_bMoreKeep = true;
					SetState(UI_MORE);
				}
			}
			else if (e.status == scan::SCAN_NO_PAGES)
			{
				ShowToast(Str(IDS_SCAN_TOAST_NOPAGE));
				CleanupTemp();
				EndDialog(IDCANCEL);
			}
			else
			{
				m_errorCode = e.error == scan::SCAN_ERR_NONE ? scan::SCAN_ERR_GENERIC : e.error;
				m_errorDuringBuild = false;
				SetState(UI_ERROR);
			}
			m_bCancelToMore = false;
		}
		else if (e.type == scan::ScanEvent::EV_BUILD_PROGRESS)
		{
			m_buildPercent = e.percent;
			m_buildStage = e.stage;
			Invalidate(FALSE);
		}
		else if (e.type == scan::ScanEvent::EV_BUILD_DONE)
		{
			int status = e.status;
			std::shared_ptr<scan::BuildTask> build = m_build;
			m_build.reset();

			if (status == scan::BUILD_OK && build)
			{
				IPDF_Document* pDoc = build->TakeDocument();
				if (NULL == pDoc)
				{
					m_errorCode = scan::SCAN_ERR_CREATE_PDF;
					m_errorDuringBuild = true;
					SetState(UI_ERROR);
				}
				else
				{
					m_donePages = (int)m_pages.size();
					m_doneBytes = PagesBytes();
					m_doneElapsed = m_scanStart ? (::GetTickCount() - m_scanStart) : 0;

					bool ok = true;
					if (m_outputMode == 0)
					{
						CString csTitle = Str(IDS_SCAN_DOC_TITLE);
						iAmdEdt_Document* pAmd = theApp.OpenMemDoc(pDoc, csTitle);
						if (NULL == pAmd)
						{
							PDSDK_ReleaseDocument(pDoc);
							ok = false;
						}
						else
						{
							pAmd->SetChanged(TRUE);
							m_pNewDoc = pAmd;
						}
					}
					else
					{
						if (NULL == m_pAppendDoc)
						{
							PDSDK_ReleaseDocument(pDoc);
							ok = false;
						}
						else
						{
							int old = m_pAppendDoc->GetPageCount();
							CUIntArray arr;
							for (int i = 0; i < m_donePages; ++i) arr.Add(i);
							BOOL bOk = m_pAppendDoc->InsertPages(old, pDoc, arr);
							PDSDK_ReleaseDocument(pDoc);
							if (!bOk) ok = false;
							else
							{
								m_appendOldCount = old;
								m_pAppendDoc->SetChanged(TRUE);
							}
						}
					}

					if (!ok)
					{
						m_errorCode = scan::SCAN_ERR_CREATE_PDF;
						m_errorDuringBuild = true;
						SetState(UI_ERROR);
					}
					else
					{
						CleanupTemp();
						SetState(UI_DONE);
					}
				}
			}
			else if (status == scan::BUILD_CANCELLED)
			{
				CleanupTemp();
				EndDialog(IDCANCEL);
			}
			else
			{
				m_errorCode = scan::SCAN_ERR_CREATE_PDF;
				m_errorDuringBuild = true;
				SetState(UI_ERROR);
			}
		}
	}
	return 0;
}

void CScannerDlg::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == 1)
	{
		KillTimer(1);
		if (m_bDetecting && !m_bDetectSlow)
		{
			m_bDetectSlow = true;
			ResizeForState();
			Invalidate(FALSE);
		}
	}
	else if (nIDEvent == 2)
	{
		OnScanEvent(0, 0);
	}
	else if (nIDEvent == 3)
	{
		if (::GetTickCount() >= m_toastUntil)
		{
			KillTimer(3);
			m_toast.Empty();
			Invalidate(FALSE);
		}
	}
	else if (nIDEvent == 4)
	{
		KillTimer(4);
		if (m_bProbing)
		{
			m_bProbing = false;
			m_bProbeTimedOut = true;
			ResizeForState();
			Invalidate(FALSE);
		}
	}
	CDialogEx::OnTimer(nIDEvent);
}

void CScannerDlg::ShowToast(const CString& text)
{
	m_toast = text;
	m_toastUntil = ::GetTickCount() + 2200;
	SetTimer(3, 100, NULL);
	Invalidate(FALSE);
}





void CScannerDlg::StartScan(bool keepPages)
{
	if (m_bDetecting || m_scan || m_build || m_detect) return;
	if (!ScanEnabled()) return;

	if (m_settings.device.IsEmpty() && !m_caps.devices.empty())
		m_settings.device = m_caps.devices[0];

	if (!keepPages)
	{
		m_pages.clear();
		CleanupTemp();
		PrepareTempDir();
		m_scanStart = ::GetTickCount();
	}
	else if (m_tempDir.IsEmpty())
	{
		PrepareTempDir();
		if (m_scanStart == 0) m_scanStart = ::GetTickCount();
	}

	if (m_outputMode == 1 && !m_bAppendAllowed)
		m_outputMode = 0;

	SaveSettings();
	m_bCancelToMore = false;
	m_bScanningDone = false;
	m_currentPage = 0;
	SetState(UI_SCANNING);
	m_scan = scan::ScanSession::Start(m_notify, m_settings, m_tempDir, m_pages);
}

void CScannerDlg::StartBuild()
{
	if (m_pages.empty())
	{
		m_errorCode = scan::SCAN_ERR_CREATE_PDF;
		m_errorDuringBuild = true;
		SetState(UI_ERROR);
		return;
	}

	m_buildHasBw = false;
	for (size_t i = 0; i < m_pages.size(); ++i)
	{
		if (m_pages[i].bw) { m_buildHasBw = true; break; }
	}
	m_buildPercent = 0;
	m_buildStage = 0;
	m_bBuildCancelByUser = false;
	if (m_scanStart == 0) m_scanStart = ::GetTickCount();

	SetState(UI_BUILDING);
	m_build = scan::BuildTask::Start(m_notify, m_pages);
}

void CScannerDlg::CancelBuild()
{
	m_bBuildCancelByUser = true;
	if (m_build) m_build->Cancel();
	Invalidate(FALSE);
}

void CScannerDlg::CloseDialog()
{
	CleanupTemp();
	EndDialog(IDCANCEL);
}





void CScannerDlg::PrepareTempDir()
{
	WCHAR szTemp[MAX_PATH] = { 0 };
	::GetTempPath(MAX_PATH, szTemp);
	CString csBase(szTemp);
	if (csBase.Right(1) != L"\\") csBase += L"\\";
	CString csParent = csBase + L"ArkoPDF";
	::CreateDirectory(csParent, NULL);		
	csBase = csParent + L"\\Scan";
	::CreateDirectory(csBase, NULL);
	CleanupOldTemp();

	SYSTEMTIME st;
	::GetLocalTime(&st);
	CString csSession;
	csSession.Format(L"%s\\%04d%02d%02d-%02d%02d%02d-%u", (LPCWSTR)csBase,
		st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond,
		(unsigned)::GetCurrentProcessId());
	::CreateDirectory(csSession, NULL);
	m_tempDir = csSession;
}

void CScannerDlg::CleanupTemp()
{
	if (m_tempDir.IsEmpty()) return;

	CString csPattern = m_tempDir + L"\\*";
	WIN32_FIND_DATA fd;
	HANDLE hFind = ::FindFirstFile(csPattern, &fd);
	if (hFind != INVALID_HANDLE_VALUE)
	{
		do
		{
			if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
			CString csFile = m_tempDir + L"\\" + fd.cFileName;
			::DeleteFile(csFile);
		} while (::FindNextFile(hFind, &fd));
		::FindClose(hFind);
	}
	::RemoveDirectory(m_tempDir);
	m_tempDir.Empty();
}

void CScannerDlg::CleanupOldTemp()
{
	WCHAR szTemp[MAX_PATH] = { 0 };
	::GetTempPath(MAX_PATH, szTemp);
	CString csBase(szTemp);
	if (csBase.Right(1) != L"\\") csBase += L"\\";
	csBase += L"ArkoPDF\\Scan";

	CString csPattern = csBase + L"\\*";
	WIN32_FIND_DATA fd;
	HANDLE hFind = ::FindFirstFile(csPattern, &fd);
	if (hFind == INVALID_HANDLE_VALUE) return;

	FILETIME now;
	::GetSystemTimeAsFileTime(&now);
	ULONGLONG nowTicks = ((ULONGLONG)now.dwHighDateTime << 32) | now.dwLowDateTime;

	do
	{
		if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) continue;
		if (fd.cFileName[0] == L'.' && fd.cFileName[1] == 0) continue;
		if (fd.cFileName[0] == L'.' && fd.cFileName[1] == L'.' && fd.cFileName[2] == 0) continue;

		ULONGLONG ticks = ((ULONGLONG)fd.ftLastWriteTime.dwHighDateTime << 32) | fd.ftLastWriteTime.dwLowDateTime;
		if (nowTicks <= ticks) continue;
		ULONGLONG age = (nowTicks - ticks) / 10000000ULL;
		if (age < 24ULL * 3600ULL) continue;

		CString csDir = csBase + L"\\" + fd.cFileName;
		CString csFiles = csDir + L"\\*";
		WIN32_FIND_DATA fd2;
		HANDLE h2 = ::FindFirstFile(csFiles, &fd2);
		if (h2 != INVALID_HANDLE_VALUE)
		{
			do
			{
				if (fd2.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
				::DeleteFile(csDir + L"\\" + fd2.cFileName);
			} while (::FindNextFile(h2, &fd2));
			::FindClose(h2);
		}
		::RemoveDirectory(csDir);
	} while (::FindNextFile(hFind, &fd));
	::FindClose(hFind);
}





void CScannerDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLastMouse = point;
	SetFocus();

	if (m_comboOpen != CMB_NONE)
	{
		int hit = HitTest(point);
		if (hit >= 0 && m_hits[hit].kind == HIT_POPUP_ITEM)
		{
			SelectComboItem(m_hits[hit].a1);
			return;
		}
		if (hit >= 0 && m_hits[hit].kind == HIT_POPUP_BG)
		{
			CloseCombo();
			return;
		}
		CloseCombo();
		return;
	}

	int hit = HitTest(point);
	m_nPressedHit = hit;
	if (hit >= 0)
	{
		int kind = m_hits[hit].kind;
		if (kind == HIT_TITLE)
		{
			m_bDraggingTitle = true;
			PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(point.x, point.y));
			return;
		}
		if (kind == HIT_SCROLLBAR)
		{
			m_bScrollDrag = true;
			m_nScrollDragY = point.y;
			SetCapture();
			return;
		}
	}
	CDialogEx::OnLButtonDown(nFlags, point);
}

void CScannerDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_bScrollDrag)
	{
		m_bScrollDrag = false;
		ReleaseCapture();
		return;
	}

	int hit = HitTest(point);
	if (hit >= 0 && hit == m_nPressedHit)
		ActivateHit(hit);
	m_nPressedHit = -1;
	CDialogEx::OnLButtonUp(nFlags, point);
}

void CScannerDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	if (m_bScrollDrag)
	{
		int dy = point.y - m_nScrollDragY;
		m_nScrollDragY = point.y;
		if (m_nScrollMax > 0)
		{
			m_nScroll += dy;
			if (m_nScroll < 0) m_nScroll = 0;
			if (m_nScroll > m_nScrollMax) m_nScroll = m_nScrollMax;
			Invalidate(FALSE);
		}
		return;
	}

	int hit = HitTest(point);
	if (hit != m_nHoverHit)
	{
		m_nHoverHit = hit;
		Invalidate(FALSE);
	}
	m_ptLastMouse = point;
	CDialogEx::OnMouseMove(nFlags, point);
}

BOOL CScannerDlg::OnMouseWheel(UINT, short zDelta, CPoint)
{
	if (m_state == UI_SETTINGS && m_nScrollMax > 0)
	{
		m_nScroll -= (zDelta / 120) * S(40);
		if (m_nScroll < 0) m_nScroll = 0;
		if (m_nScroll > m_nScrollMax) m_nScroll = m_nScrollMax;
		Invalidate(FALSE);
		return TRUE;
	}
	return FALSE;
}

void CScannerDlg::ActivateHit(int nIndex)
{
	if (nIndex < 0 || nIndex >= (int)m_hits.size()) return;
	const HitItem item = m_hits[nIndex];

	switch (item.kind)
	{
	case HIT_CLOSE:
		CloseDialog();
		break;
	case HIT_REFRESH:
		StartDetect();
		break;
	case HIT_COMBO:
		OpenCombo(item.a1, item.rc);
		break;
	case HIT_CHECK_DRIVERUI:
	{
		bool wia = scan::IsWiaSource(m_settings.device);
		if (wia || !m_caps.uiControllable || m_bDetecting) return;
		m_settings.useDriverUI = !m_settings.useDriverUI;
		ResizeForState();
		Invalidate(FALSE);
	} break;
	case HIT_CHECK_DUPLEX:
		if (DeviceControlsEnabled() && m_caps.duplex && m_settings.source != scan::SOURCE_FLATBED)
		{
			m_settings.duplex = !m_settings.duplex;
			Invalidate(FALSE);
		}
		break;
	case HIT_CHECK_MORE:
		if (!m_bDetecting)
		{
			m_settings.promptMore = !m_settings.promptMore;
			Invalidate(FALSE);
		}
		break;
	case HIT_CHECK_KEEP:
		m_bMoreKeep = !m_bMoreKeep;
		Invalidate(FALSE);
		break;
	case HIT_OUT_NEW:
		m_outputMode = 0;
		ResizeForState();
		Invalidate(FALSE);
		break;
	case HIT_OUT_APPEND:
		if (m_bAppendAllowed)
		{
			m_outputMode = 1;
			ResizeForState();
			Invalidate(FALSE);
		}
		break;
	case HIT_CANCEL:
		CloseDialog();
		break;
	case HIT_SCAN:
		StartScan(false);
		break;
	case HIT_CANCEL_SCAN:
		if (m_scan)
		{
			if (m_pages.empty())
			{
				ShowToast(Str(IDS_SCAN_TOAST_NOPAGE));
			}
			else
			{
				m_bCancelToMore = true;
				m_scan->Cancel();
				Invalidate(FALSE);
			}
		}
		break;
	case HIT_MORE_FINISH:
	{
		m_buildHasBw = false;
		for (size_t i = 0; i < m_pages.size(); ++i)
			if (m_pages[i].bw) { m_buildHasBw = true; break; }
		m_buildPercent = 0;
		m_buildStage = 0;
		SetState(UI_BUILDING);
		if (m_scan) m_scan->FinishMore();
		else StartBuild();
	} break;
	case HIT_MORE_CONTINUE:
	{
		bool keep = m_bMoreKeep;
		if (!keep) ResetSettingsForNextBatch();
		if (m_scan)
		{
			m_scan->ContinueMore(keep);
			SetState(UI_SCANNING);
			m_currentPage = 0;
		}
	} break;
	case HIT_BUILD_CANCEL:
		CancelBuild();
		break;
	case HIT_DONE_LATER:
		CloseDialog();
		break;
	case HIT_DONE_SAVE:
		if (m_pNewDoc)
		{
			if (m_pNewDoc->SaveAs() == 1)
				CloseDialog();
		}
		else
		{
			CloseDialog();
		}
		break;
	case HIT_ERR_CLOSE:
		CloseDialog();
		break;
	case HIT_ERR_RETRY:
		if (m_errorDuringBuild)
		{
			StartBuild();
		}
		else if (m_caps.status == scan::DETECT_OK && !m_caps.devices.empty())
		{
			m_errorCode = scan::SCAN_ERR_NONE;
			StartScan(true);
		}
		else
		{
			m_errorCode = scan::SCAN_ERR_NONE;
			SetState(UI_SETTINGS);
			StartDetect();
		}
		break;
	case HIT_POPUP_ITEM:
		SelectComboItem(item.a1);
		break;
	case HIT_POPUP_BG:
		CloseCombo();
		break;
	default:
		break;
	}
}
