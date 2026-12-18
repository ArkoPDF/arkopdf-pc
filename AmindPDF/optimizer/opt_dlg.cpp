#include "pch.h"
#include "opt_dlg.h"

#include "opt_draw.h"
#include "opt_icons.h"
#include "opt_theme.h"

#include "../SkinMgr/SkinMgr.h"
#include "../AmindPDF.h"
#include "../Amd_Language.h"
#include "../Utilities.h"
#include "../dlg_widgets.h"

#include <gdiplus.h>

using namespace Gdiplus;
using namespace optui;


enum CheckId
{
	CHK_MUST_REDUCE = 1,
	CHK_FONT,
	CHK_FLATTEN_FIELDS,
	CHK_FLATTEN_ANNOTS,
	CHK_DISCARD_THUMBS,
	CHK_DISCARD_BOOKMARKS,
	CHK_DISCARD_JS,
	CHK_DISCARD_PRINT,
	CHK_DISCARD_META,
	CHK_DISCARD_FORM,
	CHK_DISCARD_ATTACH,
	CHK_DISCARD_PRIVATE,
	CHK_DISCARD_XREF,
	CHK_FLATE,
	CHK_LZW,
	CHK_INVALID_OBJS,
	CHK_INVALID_BOOKMARKS,
	CHK_INVALID_LINKS,
	CHK_INVALID_DESTS
};


enum CmdId
{
	CMD_NONE = 0,
	CMD_CLOSE,
	CMD_ANALYZE,
	CMD_AUDIT_DETAIL,
	CMD_RESTORE,
	CMD_CANCEL,
	CMD_RUN,
	CMD_AUDIT_CLOSE,
	CMD_CONFIRM_BACK,
	CMD_CONFIRM_RUN,
	CMD_RESULT_DONE,
	CMD_RESULT_OPEN,
	CMD_RESULT_FOLDER,
	CMD_PROGRESS_CANCEL
};

static const int kStageBounds[8] = { 6, 38, 52, 64, 74, 84, 92, 99 };

static RectF ToRcF(const CRect& rc)
{
	return RectF((REAL)rc.left, (REAL)rc.top, (REAL)rc.Width(), (REAL)rc.Height());
}

static float DpiScaleFor(HWND hWnd)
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
		if (nDpi > 0) return nDpi / 96.0f;
	}
	HDC hdc = ::GetDC(hWnd);
	int nDpi = hdc ? ::GetDeviceCaps(hdc, LOGPIXELSX) : 96;
	if (hdc) ::ReleaseDC(hWnd, hdc);
	if (nDpi <= 0) nDpi = 96;
	return nDpi / 96.0f;
}

IMPLEMENT_DYNAMIC(CPDFOptimizeDlg, CDialogEx)

BEGIN_MESSAGE_MAP(CPDFOptimizeDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEWHEEL()
	ON_WM_SIZE()
	ON_EN_CHANGE(IDC_OPT_ABOVE, &CPDFOptimizeDlg::OnEditAboveChanged)
	ON_MESSAGE(CPDFOptimizeDlg::DlgMessage::MSG_PROGRESS, &CPDFOptimizeDlg::OnMsgProgress)
	ON_MESSAGE(CPDFOptimizeDlg::DlgMessage::MSG_AUDIT_DONE, &CPDFOptimizeDlg::OnMsgAuditDone)
	ON_MESSAGE(CPDFOptimizeDlg::DlgMessage::MSG_RUN_DONE, &CPDFOptimizeDlg::OnMsgRunDone)
END_MESSAGE_MAP()

CPDFOptimizeDlg::CPDFOptimizeDlg(const CString& csSrcPath, const CStringA& aPwd, CWnd* pParent)
	: CDialogEx(IDD_PDFOPTIMIZER, pParent)
{
	m_csSrc = csSrcPath;
	m_aPwd = aPwd;
	int nPos = m_csSrc.ReverseFind(L'\\');
	m_csSrcName = (nPos >= 0) ? m_csSrc.Mid(nPos + 1) : m_csSrc;

	m_defaults = OptSettings();
	m_settings = m_defaults;

	m_nCat = OPT_CAT_IMAGE;
	m_uiState = UI_SETTINGS;
	m_overlay = OV_NONE;
	m_bSuccess = FALSE;

	m_bAuditing = FALSE;
	m_bAudited = FALSE;
	memset(&m_audit, 0, sizeof(m_audit));

	m_bCancelRequested = 0;
	m_nProgressPosted = -1;
	m_nPercent = 0;
	m_nStage = 0;
	m_pWorker = NULL;
	m_bWorkerAudit = TRUE;
	m_nRunStatus = 0;
	m_nSizeBefore = 0;
	m_nSizeAfter = 0;

	m_bConfirmAck = FALSE;

	m_bPopupOpen = FALSE;
	m_nPopupTarget = 0;

	m_nScroll = 0;
	m_nScrollMax = 0;
	m_nHoverHit = -1;
	m_nPressedHit = -1;
	m_bDraggingSlider = FALSE;
	m_bDraggingTitle = FALSE;
	m_bHoverClose = FALSE;

	m_fScale = 1.0f;
	m_hBgBrush = NULL;
	m_bSyncingEdit = FALSE;

	m_docInfo.fileSize = 0;
	m_docInfo.pageCount = 0;
	m_docInfo.encrypted = FALSE;
}

CPDFOptimizeDlg::~CPDFOptimizeDlg()
{
}

void CPDFOptimizeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_OPT_ABOVE, m_edtAbove);
}

CString CPDFOptimizeDlg::Str(UINT nId) const
{
	return CAmdEdt_LanguageMgr::LoadString("AmindPDF", nId);
}

BOOL CPDFOptimizeDlg::OnInitDialog()
{
	if (!CDialogEx::OnInitDialog())
		return FALSE;

	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	ModifyStyle(0, WS_BORDER);
	ModifyStyleEx(WS_EX_DLGMODALFRAME, 0);

	m_fScale = DpiScaleFor(GetSafeHwnd());
	SetWindowPos(NULL, 0, 0, S(880), S(690), SWP_NOMOVE | SWP_NOZORDER);
	CenterWindow();

	_SetDialogFont(this);
	CSkinMgr* pSkin = CSkinMgr::Get();
	if (pSkin)
	{
		m_edtAbove.SetVCenterText(TRUE);
		m_edtAbove.SetHCenterText(FALSE);
		m_edtAbove.SetClrNC(pSkin->m_clrDlgEditBg.ToCOLORREF(),
			pSkin->m_clrDlgEditBgCold.ToCOLORREF());
	}

	
	QueryDocument(m_csSrc, m_aPwd, &m_docInfo);
	m_nSizeBefore = m_docInfo.fileSize;

	SyncEditAbove();

	
	SetFocus();

	return TRUE;
}

BOOL CPDFOptimizeDlg::DestroyWindow()
{
	InterlockedExchange(&m_bCancelRequested, 1);
	if (m_pWorker)
	{
		::WaitForSingleObject(m_pWorker->m_hThread, 3000);
		m_pWorker = NULL;
	}
	if (m_hBgBrush)
	{
		::DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
	return CDialogEx::DestroyWindow();
}

void CPDFOptimizeDlg::OnCancel()
{
	
	if (m_uiState == UI_PROGRESS)
	{
		InterlockedExchange(&m_bCancelRequested, 1);
		return;
	}
	if (m_overlay != OV_NONE)
	{
		m_overlay = OV_NONE;
		Invalidate(FALSE);
		return;
	}
	CDialogEx::OnCancel();
}

void CPDFOptimizeDlg::OnOK()
{
	
}

BOOL CPDFOptimizeDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

HBRUSH CPDFOptimizeDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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

BOOL CPDFOptimizeDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN && !m_bPopupOpen && m_uiState == UI_SETTINGS
		&& m_overlay == OV_NONE)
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





int CPDFOptimizeDlg::S(int nPx) const
{
	int n = (int)(nPx * m_fScale + 0.5f);
	return n > 0 ? n : nPx;
}

CRect CPDFOptimizeDlg::R(int l, int t, int r, int b) const
{
	return CRect(S(l), S(t), S(r), S(b));
}

void CPDFOptimizeDlg::AddHit(const CRect& rc, int nKind, int a1, int a2)
{
	HitItem item;
	item.rc = rc;
	item.nKind = nKind;
	item.nArg1 = a1;
	item.nArg2 = a2;
	m_hits.push_back(item);
}

int CPDFOptimizeDlg::HitTest(CPoint pt) const
{
	for (int i = (int)m_hits.size() - 1; i >= 0; --i)
	{
		if (m_hits[i].rc.PtInRect(pt))
			return i;
	}
	return -1;
}

void CPDFOptimizeDlg::Layout()
{
	m_rcHeader = R(0, 0, 880, 52);
	m_rcPresets = R(0, 52, 880, 122);
	m_rcFooter = R(0, 690 - 58, 880, 690);
	m_rcAudit = R(0, 690 - 58 - 44, 880, 690 - 58);
	m_rcMain = R(0, 122, 880, 690 - 58 - 44);
	m_rcNav = R(0, 122, 210, 690 - 58 - 44);
	m_rcDetail = R(210, 122, 880, 690 - 58 - 44);
	m_rcDetailClip = m_rcDetail;
	m_rcClose = R(880 - 36, 10, 880 - 10, 36);
	m_rcTitle = R(0, 0, 880 - 48, 52);

	if (m_overlay == OV_AUDIT)
	{
		m_rcPanel = R((880 - 620) / 2, (690 - 520) / 2, (880 + 620) / 2, (690 + 520) / 2);
	}
	else if (m_overlay == OV_CONFIRM)
	{
		UINT ids[8];
		int n = CollectDestructiveTextIds(m_settings.DestructiveMask(), ids);
		int nH = 52 + 12 + 24 + 8 + n * 34 + 12 + 40 + 58;
		int nTop = (690 - nH) / 2;
		m_rcPanel = R((880 - 480) / 2, nTop, (880 + 480) / 2, nTop + nH);
	}
	else if (m_uiState == UI_PROGRESS)
	{
		m_rcPanel = R((880 - 480) / 2, (690 - 430) / 2, (880 + 480) / 2, (690 + 430) / 2);
	}
	else if (m_uiState == UI_RESULT)
	{
		m_rcPanel = R((880 - 520) / 2, (690 - 330) / 2, (880 + 520) / 2, (690 + 330) / 2);
	}
	else
	{
		m_rcPanel.SetRectEmpty();
	}

	UpdateEditPosition();
}

void CPDFOptimizeDlg::UpdateEditPosition()
{
	BOOL bShow = (m_uiState == UI_SETTINGS && m_overlay == OV_NONE && !m_bPopupOpen
		&& m_nCat == OPT_CAT_IMAGE && m_settings.CategoryCount(OPT_CAT_IMAGE) > 0);
	if (!::IsWindow(m_edtAbove.GetSafeHwnd()))
		return;
	
	m_edtAbove.ShowWindow(bShow ? SW_SHOW : SW_HIDE);
}





void CPDFOptimizeDlg::OnPaint()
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

	{
		CDC* pWinDC = GetWindowDC();
		if (pWinDC) {
			g_DrawDlgBorder(this, pWinDC);
			ReleaseDC(pWinDC);
		}
	}
	memDC.SelectObject(pOldBmp);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

void CPDFOptimizeDlg::PaintAll(Graphics& g, const CRect& rcClient)
{
	OptTheme& th = OptTheme::Get();
	th.Refresh();

	m_hits.clear();
	Layout();

	SolidBrush bgBrush(th.DlgBg());
	g.FillRectangle(&bgBrush, ToRcF(rcClient));

	DrawHeader(g);
	DrawPresets(g);

	if (m_uiState == UI_SETTINGS && m_overlay == OV_NONE)
	{
		DrawNav(g);
		DrawDetail(g);
		DrawAuditStrip(g);
		DrawFooter(g);
	}

	DrawOverlay(g);

	if (m_bPopupOpen)
		DrawPopup(g);
}

void CPDFOptimizeDlg::DrawHeader(Graphics& g)
{
	OptTheme& th = OptTheme::Get();
	const CString& fam = th.FontFamily();

	SolidBrush bgBrush(th.DlgBg());
	g.FillRectangle(&bgBrush, ToRcF(m_rcHeader));

	RectF rcIcon((REAL)S(18), (REAL)S(15), (REAL)S(22), (REAL)S(22));
	FillRoundRect(g, rcIcon, (float)S(6), th.AccentWeak());
	DrawIcon(g, OPT_ICON_COMPRESS,
		RectF(rcIcon.X + S(5), rcIcon.Y + S(5), (REAL)S(12), (REAL)S(12)), th.Accent(), 1.3f);

	DrawLabel(g, Str(IDS_OPT_TITLE), RectF((REAL)S(48), 0, (REAL)S(320), (REAL)S(52)),
		th.TextStrong(), 14, fam, OPT_LEFT, true);

	CString csDoc;
	csDoc.Format(L"%s · %s", (LPCWSTR)m_csSrcName, (LPCWSTR)FormatBytes(m_docInfo.fileSize));
	DrawLabel(g, csDoc, RectF((REAL)S(180), 0, (REAL)S(880 - 180 - 56), (REAL)S(52)),
		th.TextMuted(), 11, fam, OPT_RIGHT, false, true);

	
	{
		g_DrawDlgCloseButton(g, m_rcClose, m_bHoverClose);
		AddHit(m_rcClose, HIT_CLOSE);
	}

	CSkinMgr::DrawLine(g, th.Sep(), 1, m_rcHeader.left, m_rcHeader.bottom - 1,
		m_rcHeader.right, m_rcHeader.bottom - 1);
}

void CPDFOptimizeDlg::DrawPresets(Graphics& g)
{
	OptTheme& th = OptTheme::Get();
	const CString& fam = th.FontFamily();

	SolidBrush bgBrush(th.DlgBg());
	g.FillRectangle(&bgBrush, ToRcF(m_rcPresets));

	int x = S(18);
	int y = m_rcPresets.top + S(12);
	int w = (S(844) - S(7) * 3) / 4;
	int h = S(46);
	for (int p = 0; p < OPT_PRESET_COUNT; p++)
	{
		CRect rc(x + p * (w + S(7)), y, x + p * (w + S(7)) + w, y + h);
		bool bOn = (m_settings.preset == p);
		bool bHover = (m_nHoverHit == (int)m_hits.size());
		RectF rf = ToRcF(rc);

		FillRoundRect(g, rf, (float)S(9), bOn ? th.AccentWeak() : th.Card());
		StrokeRoundRect(g, rf, (float)S(9),
			bOn ? th.Accent() : (bHover ? th.FieldBorder() : th.CardBorder()), 1.0f);

		DrawLabel(g, Str(PresetNameId(p)),
			RectF(rf.X + S(11), rf.Y + S(6), rf.Width - S(22), (REAL)S(18)),
			bOn ? th.Accent() : th.Text(), 12, fam, OPT_LEFT, true, true);
		DrawLabel(g, Str(PresetSubId(p)),
			RectF(rf.X + S(11), rf.Y + S(24), rf.Width - S(22), (REAL)S(16)),
			bOn ? th.Accent() : th.TextFaint(), 9.5f, fam, OPT_LEFT, false, true);

		AddHit(rc, HIT_PRESET, p);
	}

	CSkinMgr::DrawLine(g, th.Sep(), 1, m_rcPresets.left, m_rcPresets.bottom - 1,
		m_rcPresets.right, m_rcPresets.bottom - 1);
}

void CPDFOptimizeDlg::DrawNav(Graphics& g)
{
	OptTheme& th = OptTheme::Get();
	const CString& fam = th.FontFamily();

	SolidBrush panel(th.PanelBg());
	g.FillRectangle(&panel, ToRcF(m_rcNav));
	CSkinMgr::DrawLine(g, th.Sep(), 1, m_rcNav.right - 1, m_rcNav.top, m_rcNav.right - 1, m_rcNav.bottom);

	DrawLabel(g, Str(IDS_OPT_NAV_HEAD),
		RectF((REAL)(m_rcNav.left + S(14)), (REAL)(m_rcNav.top + S(12)), (REAL)S(180), (REAL)S(16)),
		th.TextMuted(), 10, fam);

	int y = m_rcNav.top + S(30);
	int x = m_rcNav.left + S(8);
	int w = m_rcNav.Width() - S(16);
	int h = S(46);

	for (int cat = 0; cat < OPT_CAT_COUNT; cat++)
	{
		CRect rc(x, y, x + w, y + h);
		bool bSelected = (cat == m_nCat);
		int nCount = m_settings.CategoryCount(cat);
		bool bOff = (nCount == 0);
		bool bHover = (m_nHoverHit == (int)m_hits.size());

		RectF rf = ToRcF(rc);
		if (bSelected)
		{
			FillRoundRect(g, rf, (float)S(8), th.Card());
			StrokeRoundRect(g, rf, (float)S(8), th.CardBorder(), 1.0f);
		}
		else if (bHover)
		{
			FillRoundRect(g, rf, (float)S(8), th.RowHover());
		}

		CRect rcCheck(rc.left + S(8), rc.top + (h - S(15)) / 2,
			rc.left + S(8) + S(15), rc.top + (h - S(15)) / 2 + S(15));
		DrawCheckBox(g, ToRcF(rcCheck), !bOff, TRUE, th.Accent(), th.FieldBorder(), th.ChipBg());

		RectF rcIco((REAL)(rcCheck.right + S(7)), (REAL)(rc.top + (h - S(26)) / 2), (REAL)S(26), (REAL)S(26));
		FillRoundRect(g, rcIco, (float)S(7), bSelected ? th.AccentWeak() : th.SlotBg());
		DrawIcon(g, CategoryIconId(cat),
			RectF(rcIco.X + S(6), rcIco.Y + S(6), (REAL)S(14), (REAL)S(14)),
			bSelected ? th.Accent() : th.IconMuted(), 1.3f);

		int nTxtLeft = (int)rcIco.GetRight() + S(7);
		int nTxtRight = rc.right - S(8) - S(26);
		DrawLabel(g, Str(CategoryNameId(cat)),
			RectF((REAL)nTxtLeft, (REAL)(rc.top + S(6)), (REAL)(nTxtRight - nTxtLeft), (REAL)S(16)),
			bOff ? th.TextMuted() : th.Text(), 11.5f, fam, OPT_LEFT, true, true);
		DrawLabel(g, Str(CategorySubId(cat)),
			RectF((REAL)nTxtLeft, (REAL)(rc.top + S(22)), (REAL)(nTxtRight - nTxtLeft), (REAL)S(14)),
			th.TextFaint(), 9.5f, fam, OPT_LEFT, false, true);

		RectF rcCount((REAL)(rc.right - S(10) - S(22)), (REAL)(rc.top + (h - S(18)) / 2), (REAL)S(22), (REAL)S(18));
		FillRoundRect(g, rcCount, (float)S(9), bSelected ? th.AccentWeak() : th.ChipBg());
		CString csCount;
		csCount.Format(L"%d", nCount);
		DrawLabel(g, csCount, rcCount, bSelected ? th.Accent() : th.TextMuted(),
			9.5f, fam, OPT_CENTER);

		AddHit(rcCheck, HIT_NAV_CHECK, cat);
		CRect rcSelect = rc;
		rcSelect.left = rcCheck.right;
		AddHit(rcSelect, HIT_NAV_SELECT, cat);

		y += h + S(2);
	}

	int nNoteTop = m_rcNav.bottom - S(74);
	CSkinMgr::DrawLine(g, th.Sep(), 1, m_rcNav.left, nNoteTop, m_rcNav.right, nNoteTop);
	DrawLabelWrap(g, Str(IDS_OPT_NAV_NOTE),
		RectF((REAL)(m_rcNav.left + S(14)), (REAL)(nNoteTop + S(10)),
			(REAL)(m_rcNav.Width() - S(28)), (REAL)(S(56))), th.TextFaint(), 9.5f, fam);
}

void CPDFOptimizeDlg::DrawCheckRow(Graphics& g, const CRect& rcRow, int nCheckId,
	const CString& csTitle, const CString& csSub, bool bChecked, bool bEnabled, bool bAddHit)
{
	OptTheme& th = OptTheme::Get();
	const CString& fam = th.FontFamily();

	int nBoxTop = rcRow.top + (rcRow.Height() - S(15)) / 2;
	if (!csSub.IsEmpty())
		nBoxTop = rcRow.top + S(9);
	CRect rcBox(rcRow.left, nBoxTop, rcRow.left + S(15), nBoxTop + S(15));
	DrawCheckBox(g, ToRcF(rcBox), bChecked, bEnabled, th.Accent(), th.FieldBorder(), th.ChipBg());

	int nTextLeft = rcBox.right + S(8);
	RectF rcTitle((REAL)nTextLeft, (REAL)(rcRow.top + (csSub.IsEmpty() ? 0 : 4)),
		(REAL)(rcRow.right - nTextLeft), (REAL)(csSub.IsEmpty() ? rcRow.Height() : S(16)));
	DrawLabel(g, csTitle, rcTitle,
		bEnabled ? th.Text() : th.TextFaint(), 11, fam, OPT_LEFT, true, true);
	if (!csSub.IsEmpty())
	{
		DrawLabel(g, csSub,
			RectF((REAL)nTextLeft, (REAL)(rcRow.top + S(21)), (REAL)(rcRow.right - nTextLeft), (REAL)S(16)),
			th.TextFaint(), 9.5f, fam, OPT_LEFT, false, true);
	}

	if (bAddHit && bEnabled)
		AddHit(rcRow, HIT_CHECK, nCheckId);
}

void CPDFOptimizeDlg::DrawButton(Graphics& g, const CRect& rc, const CString& csText,
	bool bPrimary, bool bDanger, bool bGhost, bool bEnabled, bool bHover)
{
	OptTheme& th = OptTheme::Get();
	const CString& fam = th.FontFamily();
	RectF rf = ToRcF(rc);

	Color clrBg, clrBorder, clrText;
	if (bPrimary)
	{
		clrBg = (bHover && bEnabled) ? th.AccentHover() : th.Accent();
		clrBorder = clrBg;
		clrText = Color(255, 255, 255, 255);
	}
	else if (bDanger)
	{
		clrBg = th.Danger();
		clrBorder = clrBg;
		clrText = Color(255, 255, 255, 255);
	}
	else
	{
		clrBg = (bHover && bEnabled) ? th.RowHover() : th.Card();
		clrBorder = th.FieldBorder();
		clrText = th.Text();
	}
	if (!bEnabled)
	{
		clrBg = th.ChipBg();
		clrBorder = th.CardBorder();
		clrText = th.TextFaint();
	}
	if (bGhost)
	{
		
		clrBg = Color(0, 0, 0, 0);
		clrBorder = Color(0, 0, 0, 0);
		clrText = bEnabled ? (bHover ? th.Accent() : th.Text()) : th.TextFaint();
	}

	FillRoundRect(g, rf, (float)S(8), clrBg);
	StrokeRoundRect(g, rf, (float)S(8), clrBorder, 1.0f);
	DrawLabel(g, csText, rf, clrText, 12.5f, fam, OPT_CENTER, false, true);
}


static CRect DrawCardFrame(Graphics& g, CRect& rcCard, OptTheme& th, const CString& fam,
	int nIcon, const CString& csTitle, const CString& csTag, float fScale)
{
	float S1 = fScale;
	RectF rf = ToRcF(rcCard);
	FillRoundRect(g, rf, 10.0f * S1, th.Card());
	StrokeRoundRect(g, rf, 10.0f * S1, th.CardBorder(), 1.0f);

	if (nIcon >= 0)
	{
		RectF rcIco(rf.X + 14.0f * S1, rf.Y + 12.0f * S1, 14.0f * S1, 14.0f * S1);
		DrawIcon(g, nIcon, rcIco, th.IconMuted(), 1.3f);
	}
	DrawLabel(g, csTitle,
		RectF(rf.X + 34.0f * S1, rf.Y + 11.0f * S1, rf.Width - 48.0f * S1, 16.0f * S1),
		th.Text(), 11.5f, fam, OPT_LEFT, true, true);
	if (!csTag.IsEmpty())
		DrawLabel(g, csTag,
			RectF(rf.X + 34.0f * S1, rf.Y + 11.0f * S1, rf.Width - 48.0f * S1, 16.0f * S1),
			th.TextFaint(), 9.5f, fam, OPT_RIGHT, false, true);

	return CRect((int)(rf.X + 14.0f * S1), (int)(rf.Y + 34.0f * S1),
		(int)(rf.GetRight() - 14.0f * S1), (int)(rf.GetBottom() - 12.0f * S1));
}

void CPDFOptimizeDlg::DrawDetail(Graphics& g)
{
	OptTheme& th = OptTheme::Get();
	const CString& fam = th.FontFamily();
	float fs = m_fScale;

	SolidBrush bgBrush(th.DlgBg());
	g.FillRectangle(&bgBrush, ToRcF(m_rcDetail));

	GraphicsState st = g.Save();
	g.SetClip(ToRcF(m_rcDetailClip));

	int x = m_rcDetail.left + S(16);
	int w = m_rcDetail.Width() - S(32);
	int y = m_rcDetail.top + S(14) - m_nScroll;

	
	DrawLabel(g, Str(CategoryNameId(m_nCat)),
		RectF((REAL)x, (REAL)y, (REAL)S(120), (REAL)S(20)), th.TextStrong(), 14, fam, OPT_LEFT, true);
	DrawLabel(g, Str(CategorySubId(m_nCat)),
		RectF((REAL)(x + S(126)), (REAL)(y + S(3)), (REAL)(w - S(126)), (REAL)S(16)),
		th.TextMuted(), 10.5f, fam, OPT_LEFT, false, true);
	y += S(34);

	const int PAD = 12;
	const int HEAD = 22;
	const int ROW = 34;
	const int SUBROW = 44;

	m_rcComboColor.SetRectEmpty();
	m_rcComboMono.SetRectEmpty();
	m_rcComboDpi.SetRectEmpty();

	switch (m_nCat)
	{
	case OPT_CAT_IMAGE:
	{
		bool bImg = (m_settings.CategoryCount(OPT_CAT_IMAGE) > 0);

		
		{
			CRect rcCard(x, y, x + w, y + S(PAD + HEAD + ROW * 3 + PAD));
			CRect rcIn = DrawCardFrame(g, rcCard, th, fam, OPT_ICON_IMAGE,
				Str(IDS_OPT_CARD_COLOR), Str(IDS_OPT_CARD_COLOR_TAG), fs);

			int ry = rcIn.top;

			
			DrawLabel(g, Str(IDS_OPT_LABEL_COMPRESS),
				RectF((REAL)rcIn.left, (REAL)ry, (REAL)S(86), (REAL)S(ROW)), th.TextLabel(), 11.5f, fam);
			{
				CRect rcCombo(rcIn.left + S(96), ry + S(3), rcIn.left + S(96) + S(190), ry + S(3) + S(28));
				m_rcComboColor = rcCombo;
				bool bHover = (m_nHoverHit == (int)m_hits.size());
				RectF rf = ToRcF(rcCombo);
				FillRoundRect(g, rf, (float)S(6), bImg ? th.Card() : th.ChipBg());
				StrokeRoundRect(g, rf, (float)S(6), (bHover && bImg) ? th.Accent() : th.FieldBorder(), 1.0f);
				DrawLabel(g, m_settings.colorJpeg ? Str(IDS_OPT_COMP_JPEG) : Str(IDS_OPT_COMP_RETAIN),
					RectF(rf.X + S(9), rf.Y, rf.Width - S(30), rf.Height),
					bImg ? th.Text() : th.TextFaint(), 11.5f, fam, OPT_LEFT, false, true);
				Pen pen(bImg ? th.TextMuted() : th.TextFaint(), 1.3f);
				g.DrawLine(&pen, PointF(rf.GetRight() - S(18), rf.Y + S(11)),
					PointF(rf.GetRight() - S(13), rf.Y + S(17)));
				g.DrawLine(&pen, PointF(rf.GetRight() - S(13), rf.Y + S(17)),
					PointF(rf.GetRight() - S(8), rf.Y + S(11)));
				if (bImg) AddHit(rcCombo, HIT_COMBO, 1);
			}
			ry += S(ROW);

			
			DrawLabel(g, Str(IDS_OPT_LABEL_QUALITY),
				RectF((REAL)rcIn.left, (REAL)ry, (REAL)S(86), (REAL)S(ROW)), th.TextLabel(), 11.5f, fam);
			{
				int nTrackLeft = rcIn.left + S(96);
				int nTrackRight = rcIn.right - S(46);
				m_rcQualityTrack = CRect(nTrackLeft, ry + S(15), nTrackRight, ry + S(21));
				float pct = (m_settings.quality - 1) / 99.0f;
				DrawProgressTrack(g, ToRcF(m_rcQualityTrack), pct * 100.0f, th.TrackBg(), th.Accent());

				int cx = nTrackLeft + (int)((nTrackRight - nTrackLeft) * pct);
				SolidBrush br(Color(255, 255, 255, 255));
				Pen pen(th.Accent(), 1.5f);
				g.FillEllipse(&br, (REAL)(cx - S(7)), (REAL)(ry + S(11)), (REAL)S(14), (REAL)S(14));
				g.DrawEllipse(&pen, (REAL)(cx - S(7)), (REAL)(ry + S(11)), (REAL)S(14), (REAL)S(14));

				CString csVal;
				csVal.Format(L"%d", m_settings.quality);
				DrawLabel(g, csVal, RectF((REAL)(rcIn.right - S(40)), (REAL)ry, (REAL)S(40), (REAL)S(ROW)),
					th.Text(), 11.5f, fam, OPT_RIGHT);

				if (bImg)
				{
					CRect rcSlider(nTrackLeft - S(8), ry, nTrackRight + S(8), ry + S(ROW));
					AddHit(rcSlider, HIT_SLIDER);
				}
			}
			ry += S(ROW);

			
			DrawLabel(g, Str(IDS_OPT_LABEL_DOWNSAMPLE),
				RectF((REAL)rcIn.left, (REAL)ry, (REAL)S(86), (REAL)S(ROW)), th.TextLabel(), 11.5f, fam);
			{
				CRect rcCombo(rcIn.left + S(96), ry + S(3), rcIn.left + S(96) + S(140), ry + S(3) + S(28));
				m_rcComboDpi = rcCombo;
				bool bHover = (m_nHoverHit == (int)m_hits.size());
				RectF rf = ToRcF(rcCombo);
				FillRoundRect(g, rf, (float)S(6), bImg ? th.Card() : th.ChipBg());
				StrokeRoundRect(g, rf, (float)S(6), (bHover && bImg) ? th.Accent() : th.FieldBorder(), 1.0f);

				CString csDpi;
				if (m_settings.dpi > 0) csDpi.Format(L"%d DPI", m_settings.dpi);
				else csDpi = Str(IDS_OPT_DPI_NONE);
				DrawLabel(g, csDpi, RectF(rf.X + S(9), rf.Y, rf.Width - S(30), rf.Height),
					bImg ? th.Text() : th.TextFaint(), 11.5f, fam, OPT_LEFT, false, true);
				Pen pen(bImg ? th.TextMuted() : th.TextFaint(), 1.3f);
				g.DrawLine(&pen, PointF(rf.GetRight() - S(18), rf.Y + S(11)),
					PointF(rf.GetRight() - S(13), rf.Y + S(17)));
				g.DrawLine(&pen, PointF(rf.GetRight() - S(13), rf.Y + S(17)),
					PointF(rf.GetRight() - S(8), rf.Y + S(11)));
				if (bImg) AddHit(rcCombo, HIT_COMBO, 2);

				int nx = rcCombo.right + S(8);
				DrawLabel(g, Str(IDS_OPT_LABEL_ONLY_ABOVE),
					RectF((REAL)nx, (REAL)ry, (REAL)S(44), (REAL)S(ROW)), th.TextMuted(), 10.5f, fam);
				nx += S(48);

				CRect rcEdit(nx, ry + S(3), nx + S(60), ry + S(3) + S(28));
				if (::IsWindow(m_edtAbove.GetSafeHwnd()))
				{
					m_edtAbove.MoveWindow(rcEdit);
					m_edtAbove.ShowWindow(bImg ? SW_SHOW : SW_HIDE);
				}
				nx = rcEdit.right + S(6);
				DrawLabel(g, Str(IDS_OPT_UNIT_DPI),
					RectF((REAL)nx, (REAL)ry, (REAL)S(30), (REAL)S(ROW)), th.TextMuted(), 10.5f, fam);
			}

			y = rcCard.bottom + S(10);
			if (!bImg)
			{
				SolidBrush ov(Color(150, 255, 255, 255));
				g.FillRectangle(&ov, ToRcF(rcCard));
			}
		}

		
		{
			CRect rcCard(x, y, x + w, y + S(PAD + HEAD + ROW + 30 + PAD));
			CRect rcIn = DrawCardFrame(g, rcCard, th, fam, OPT_ICON_IMAGE,
				Str(IDS_OPT_CARD_MONO), Str(IDS_OPT_CARD_MONO_TAG), fs);

			int ry = rcIn.top;
			DrawLabel(g, Str(IDS_OPT_LABEL_COMPRESS),
				RectF((REAL)rcIn.left, (REAL)ry, (REAL)S(86), (REAL)S(ROW)), th.TextLabel(), 11.5f, fam);
			{
				CRect rcCombo(rcIn.left + S(96), ry + S(3), rcIn.left + S(96) + S(190), ry + S(3) + S(28));
				m_rcComboMono = rcCombo;
				bool bHover = (m_nHoverHit == (int)m_hits.size());
				RectF rf = ToRcF(rcCombo);
				FillRoundRect(g, rf, (float)S(6), bImg ? th.Card() : th.ChipBg());
				StrokeRoundRect(g, rf, (float)S(6), (bHover && bImg) ? th.Accent() : th.FieldBorder(), 1.0f);
				DrawLabel(g, m_settings.monoCCITT ? Str(IDS_OPT_COMP_CCITT4) : Str(IDS_OPT_COMP_RETAIN),
					RectF(rf.X + S(9), rf.Y, rf.Width - S(30), rf.Height),
					bImg ? th.Text() : th.TextFaint(), 11.5f, fam, OPT_LEFT, false, true);
				Pen pen(bImg ? th.TextMuted() : th.TextFaint(), 1.3f);
				g.DrawLine(&pen, PointF(rf.GetRight() - S(18), rf.Y + S(11)),
					PointF(rf.GetRight() - S(13), rf.Y + S(17)));
				g.DrawLine(&pen, PointF(rf.GetRight() - S(13), rf.Y + S(17)),
					PointF(rf.GetRight() - S(8), rf.Y + S(11)));
				if (bImg) AddHit(rcCombo, HIT_COMBO, 3);
			}

			DrawLabelWrap(g, Str(IDS_OPT_NOTE_MONO),
				RectF((REAL)rcIn.left, (REAL)(ry + S(ROW) + 4), (REAL)rcIn.Width(), (REAL)S(30)),
				th.TextFaint(), 10, fam);

			y = rcCard.bottom + S(10);
			if (!bImg)
			{
				SolidBrush ov(Color(150, 255, 255, 255));
				g.FillRectangle(&ov, ToRcF(rcCard));
			}
		}

		
		{
			CRect rcCard(x, y, x + w, y + S(PAD + 40 + PAD));
			RectF rf = ToRcF(rcCard);
			FillRoundRect(g, rf, (float)S(10), th.Card());
			StrokeRoundRect(g, rf, (float)S(10), th.CardBorder(), 1.0f);

			CRect rcRow(rcCard.left + S(14), rcCard.top + S(10), rcCard.right - S(14), rcCard.top + S(10) + S(44));
			DrawCheckRow(g, rcRow, CHK_MUST_REDUCE, Str(IDS_OPT_MUSTREDUCE),
				Str(IDS_OPT_MUSTREDUCE_SUB), m_settings.mustReduceSize != FALSE, bImg);

			y = rcCard.bottom + S(10);
			if (!bImg)
			{
				SolidBrush ov(Color(150, 255, 255, 255));
				g.FillRectangle(&ov, ToRcF(rcCard));
			}
		}
		break;
	}

	case OPT_CAT_FONTS:
	{
		{
			CRect rcCard(x, y, x + w, y + S(PAD + SUBROW + 8 + PAD));
			RectF rf = ToRcF(rcCard);
			FillRoundRect(g, rf, (float)S(10), th.Card());
			StrokeRoundRect(g, rf, (float)S(10), th.CardBorder(), 1.0f);
			CRect rcRow(rcCard.left + S(14), rcCard.top + S(12),
				rcCard.right - S(14), rcCard.top + S(12) + S(SUBROW));
			DrawCheckRow(g, rcRow, CHK_FONT, Str(IDS_OPT_FONT_UNEMBED),
				Str(IDS_OPT_FONT_UNEMBED_SUB), m_settings.unembedFonts != FALSE, true);
			y = rcCard.bottom + S(10);
		}

		{
			int nRows = (int)m_docInfo.fonts.size();
			if (nRows > 6) nRows = 6;
			if (nRows <= 0) nRows = 1;
			int nTableH = nRows * S(30);
			CRect rcCard(x, y, x + w, y + S(PAD + HEAD) + nTableH + S(34) + S(PAD));
			CRect rcIn = DrawCardFrame(g, rcCard, th, fam, OPT_ICON_FONT,
				Str(IDS_OPT_CARD_FONTLIST), Str(IDS_OPT_CARD_FONTLIST_TAG), fs);

			CRect rcTable(rcIn.left, rcIn.top, rcIn.right, rcIn.top + nTableH);
			RectF rf = ToRcF(rcTable);
			FillRoundRect(g, rf, (float)S(8), th.Card());
			StrokeRoundRect(g, rf, (float)S(8), th.CardBorder(), 1.0f);

			if (m_docInfo.fonts.empty())
			{
				DrawLabel(g, Str(IDS_OPT_FONT_NONE),
					RectF(rf.X + S(10), rf.Y, rf.Width - S(20), rf.Height), th.TextFaint(), 10.5f, fam);
			}
			else
			{
				for (int i = 0; i < nRows && i < (int)m_docInfo.fonts.size(); i++)
				{
					float ry = rf.Y + i * S(30);
					if (i > 0)
						CSkinMgr::DrawLine(g, th.Sep(), 1, (int)rf.X, (int)ry,
							(int)rf.GetRight(), (int)ry);
					DrawLabel(g, m_docInfo.fonts[i].name,
						RectF(rf.X + S(10), ry, rf.Width - S(84), (REAL)S(30)),
						th.Text(), 11, fam, OPT_LEFT, false, true);

					CString csTag = Str(m_docInfo.fonts[i].embedded
						? IDS_OPT_FONT_EMBEDDED : IDS_OPT_FONT_NOT_EMBEDDED);
					RectF rcTag(rf.GetRight() - S(72), ry + S(6), (REAL)S(62), (REAL)S(18));
					FillRoundRect(g, rcTag, (float)S(4),
						m_docInfo.fonts[i].embedded ? th.AccentWeak() : th.ChipBg());
					DrawLabel(g, csTag, rcTag,
						m_docInfo.fonts[i].embedded ? th.Accent() : th.TextMuted(), 9.5f, fam, OPT_CENTER);
				}
				if ((int)m_docInfo.fonts.size() > 6)
				{
					CString csMore;
					csMore.Format(L"+%d", (int)m_docInfo.fonts.size() - 6);
					DrawLabel(g, csMore, RectF(rf.X + S(10), rf.GetBottom() - S(20),
						rf.Width - S(20), (REAL)S(16)), th.TextFaint(), 9.5f, fam, OPT_RIGHT);
				}
			}

			DrawLabelWrap(g, Str(IDS_OPT_FONT_NOTE),
				RectF((REAL)rcIn.left, (REAL)(rcTable.bottom + S(8)), (REAL)rcIn.Width(), (REAL)S(30)),
				th.TextFaint(), 10, fam);
			y = rcCard.bottom + S(10);
		}
		break;
	}

	case OPT_CAT_DISCARD:
	{
		{
			CRect rcCard(x, y, x + w, y + S(PAD + HEAD + SUBROW * 2 + 34 + PAD));
			CRect rcIn = DrawCardFrame(g, rcCard, th, fam, OPT_ICON_LAYERS,
				Str(IDS_OPT_CARD_FLATTEN), Str(IDS_OPT_CARD_FLATTEN_TAG), fs);

			int ry = rcIn.top;
			CRect rc1(rcIn.left, ry, rcIn.right, ry + S(SUBROW));
			DrawCheckRow(g, rc1, CHK_FLATTEN_FIELDS, Str(IDS_OPT_FLATTEN_FIELDS),
				Str(IDS_OPT_FLATTEN_FIELDS_SUB), m_settings.flattenFields != FALSE, true);
			ry += S(SUBROW);
			CRect rc2(rcIn.left, ry, rcIn.right, ry + S(SUBROW));
			DrawCheckRow(g, rc2, CHK_FLATTEN_ANNOTS, Str(IDS_OPT_FLATTEN_ANNOTS),
				Str(IDS_OPT_FLATTEN_ANNOTS_SUB), m_settings.flattenAnnots != FALSE, true);
			ry += S(SUBROW) + S(6);

			CRect rcWarn(rcIn.left, ry, rcIn.right, ry + S(28));
			RectF rf = ToRcF(rcWarn);
			FillRoundRect(g, rf, (float)S(7), th.DangerWeak());
			DrawIcon(g, OPT_ICON_WARN, RectF(rf.X + S(8), rf.Y + S(7), (REAL)S(14), (REAL)S(14)),
				th.Danger(), 1.2f);
			DrawLabel(g, Str(IDS_OPT_FLATTEN_WARN),
				RectF(rf.X + S(28), rf.Y, rf.Width - S(36), rf.Height),
				th.Danger(), 10.5f, fam, OPT_LEFT, false, true);

			y = rcCard.bottom + S(10);
		}

		{
			CRect rcCard(x, y, x + w, y + S(PAD + HEAD + SUBROW + ROW * 3 + PAD));
			CRect rcIn = DrawCardFrame(g, rcCard, th, fam, OPT_ICON_TRASH,
				Str(IDS_OPT_CARD_DISCARD), CString(), fs);

			int ry = rcIn.top;
			struct { int id; UINT title; UINT sub; } rows[4] =
			{
				{ CHK_DISCARD_THUMBS,    IDS_OPT_DISCARD_THUMBS,     0 },
				{ CHK_DISCARD_BOOKMARKS, IDS_OPT_DISCARD_BOOKMARKS,  IDS_OPT_DISCARD_BOOKMARKS_SUB },
				{ CHK_DISCARD_JS,        IDS_OPT_DISCARD_JS,         IDS_OPT_DISCARD_JS_SUB },
				{ CHK_DISCARD_PRINT,     IDS_OPT_DISCARD_PRINT,      0 },
			};
			for (int i = 0; i < 4; i++)
			{
				int nH = rows[i].sub ? SUBROW : ROW;
				CRect rc(rcIn.left, ry, rcIn.right, ry + S(nH));
				DrawCheckRow(g, rc, rows[i].id, Str(rows[i].title),
					rows[i].sub ? Str(rows[i].sub) : CString(), GetCheck(rows[i].id), true);
				ry += S(nH);
			}
			y = rcCard.bottom + S(10);
		}
		break;
	}

	case OPT_CAT_USERDATA:
	{
		CRect rcCard(x, y, x + w, y + S(PAD + HEAD + SUBROW * 3 + ROW * 2 + PAD));
		CRect rcIn = DrawCardFrame(g, rcCard, th, fam, OPT_ICON_USERDATA,
			Str(IDS_OPT_CARD_USERDATA), CString(), fs);

		int ry = rcIn.top;
		struct { int id; UINT title; UINT sub; } rows[5] =
		{
			{ CHK_DISCARD_META,    IDS_OPT_USERDATA_META,     IDS_OPT_USERDATA_META_SUB },
			{ CHK_DISCARD_FORM,    IDS_OPT_USERDATA_FORM,     IDS_OPT_USERDATA_FORM_SUB },
			{ CHK_DISCARD_ATTACH,  IDS_OPT_USERDATA_ATTACH,   IDS_OPT_USERDATA_ATTACH_SUB },
			{ CHK_DISCARD_PRIVATE, IDS_OPT_USERDATA_PRIVATE,  IDS_OPT_USERDATA_PRIVATE_SUB },
			{ CHK_DISCARD_XREF,    IDS_OPT_USERDATA_XREF,     0 },
		};
		for (int i = 0; i < 5; i++)
		{
			int nH = rows[i].sub ? SUBROW : ROW;
			CRect rc(rcIn.left, ry, rcIn.right, ry + S(nH));
			DrawCheckRow(g, rc, rows[i].id, Str(rows[i].title),
				rows[i].sub ? Str(rows[i].sub) : CString(), GetCheck(rows[i].id), true);
			ry += S(nH);
		}
		y = rcCard.bottom + S(10);
		break;
	}

	case OPT_CAT_CLEANUP:
	{
		{
			CRect rcCard(x, y, x + w, y + S(PAD + HEAD + SUBROW * 2 + ROW + PAD));
			CRect rcIn = DrawCardFrame(g, rcCard, th, fam, OPT_ICON_BROOM,
				Str(IDS_OPT_CARD_STREAMS), CString(), fs);

			int ry = rcIn.top;
			struct { int id; UINT title; UINT sub; } rows[3] =
			{
				{ CHK_FLATE,        IDS_OPT_CLEAN_FLATE,   IDS_OPT_CLEAN_FLATE_SUB },
				{ CHK_LZW,          IDS_OPT_CLEAN_LZW,     IDS_OPT_CLEAN_LZW_SUB },
				{ CHK_INVALID_OBJS, IDS_OPT_CLEAN_INVALID, IDS_OPT_CLEAN_INVALID_SUB },
			};
			for (int i = 0; i < 3; i++)
			{
				int nH = rows[i].sub ? SUBROW : ROW;
				CRect rc(rcIn.left, ry, rcIn.right, ry + S(nH));
				DrawCheckRow(g, rc, rows[i].id, Str(rows[i].title),
					rows[i].sub ? Str(rows[i].sub) : CString(), GetCheck(rows[i].id), true);
				ry += S(nH);
			}
			y = rcCard.bottom + S(10);
		}

		{
			CRect rcCard(x, y, x + w, y + S(PAD + HEAD + ROW * 3 + PAD));
			CRect rcIn = DrawCardFrame(g, rcCard, th, fam, OPT_ICON_AUDIT,
				Str(IDS_OPT_CARD_TARGETS), CString(), fs);

			int ry = rcIn.top;
			struct { int id; UINT title; } rows[3] =
			{
				{ CHK_INVALID_BOOKMARKS, IDS_OPT_CLEAN_BOOKMARKS },
				{ CHK_INVALID_LINKS,     IDS_OPT_CLEAN_LINKS },
				{ CHK_INVALID_DESTS,     IDS_OPT_CLEAN_DESTS },
			};
			for (int i = 0; i < 3; i++)
			{
				CRect rc(rcIn.left, ry, rcIn.right, ry + S(ROW));
				DrawCheckRow(g, rc, rows[i].id, Str(rows[i].title), CString(),
					GetCheck(rows[i].id), true);
				ry += S(ROW);
			}
			y = rcCard.bottom + S(10);
		}
		break;
	}

	default:
		break;
	}

	
	int nContentBottom = y + m_nScroll;
	int nAvail = m_rcDetail.bottom - S(18);
	m_nScrollMax = nContentBottom - nAvail;
	if (m_nScrollMax < 0) m_nScrollMax = 0;
	if (m_nScroll > m_nScrollMax) m_nScroll = m_nScrollMax;

	g.Restore(st);
}

void CPDFOptimizeDlg::DrawAuditStrip(Graphics& g)
{
	OptTheme& th = OptTheme::Get();
	const CString& fam = th.FontFamily();

	RectF rf = ToRcF(m_rcAudit);
	SolidBrush bg(m_bAudited ? th.AccentWeak() : th.ChipBg());
	g.FillRectangle(&bg, rf);
	CSkinMgr::DrawLine(g, th.Sep(), 1, m_rcAudit.left, m_rcAudit.top, m_rcAudit.right, m_rcAudit.top);

	int x = m_rcAudit.left + S(18);
	int cy = m_rcAudit.top + m_rcAudit.Height() / 2;

	DrawIcon(g, OPT_ICON_AUDIT, RectF((REAL)x, (REAL)(cy - S(7)), (REAL)S(15), (REAL)S(15)),
		m_bAudited ? th.Accent() : th.TextMuted(), 1.4f);
	x += S(24);

	int nBtnH = S(26);
	int nRight = m_rcAudit.right - S(18);

	
	CString csAudit = Str(IDS_OPT_AUDIT_BTN);
	SizeF szAudit = MeasureLabel(g, csAudit, 11.5f, fam);
	int nAuditW = (int)szAudit.Width + S(24);
	CRect rcAuditBtn(nRight - nAuditW, cy - nBtnH / 2, nRight, cy + nBtnH / 2);
	{
		bool hover = (m_nHoverHit == (int)m_hits.size());
		bool bEnable = !m_bAuditing;
		DrawButton(g, rcAuditBtn, csAudit, false, false, true, bEnable, hover);
		if (bEnable) AddHit(rcAuditBtn, HIT_BUTTON, CMD_ANALYZE);
	}
	nRight = rcAuditBtn.left - S(8);

	
	if (m_bAudited)
	{
		CString csDetail = Str(IDS_OPT_AUDIT_DETAIL);
		SizeF szDetail = MeasureLabel(g, csDetail, 11.5f, fam);
		int nW = (int)szDetail.Width + S(24);
		CRect rcDetailBtn(nRight - nW, cy - nBtnH / 2, nRight, cy + nBtnH / 2);
		bool hover = (m_nHoverHit == (int)m_hits.size());
		DrawButton(g, rcDetailBtn, csDetail, false, false, true, true, hover);
		AddHit(rcDetailBtn, HIT_BUTTON, CMD_AUDIT_DETAIL);
		nRight = rcDetailBtn.left - S(12);
	}

	int nTextRight = nRight;
	if (m_bAuditing)
	{
		CString csBusy = Str(IDS_OPT_AUDIT_BUSY);
		CString csPct;
		csPct.Format(L" %d%%", m_nPercent);
		csBusy += csPct;
		DrawLabel(g, csBusy,
			RectF((REAL)x, (REAL)m_rcAudit.top, (REAL)(nTextRight - x), (REAL)m_rcAudit.Height()),
			th.TextMuted(), 11.5f, fam, OPT_LEFT, false, true);
		return;
	}
	if (!m_bAudited)
	{
		DrawLabel(g, Str(IDS_OPT_AUDIT_NONE),
			RectF((REAL)x, (REAL)m_rcAudit.top, (REAL)(nTextRight - x), (REAL)m_rcAudit.Height()),
			th.TextMuted(), 11.5f, fam, OPT_LEFT, false, true);
		return;
	}

	long long nSaving = m_audit.totalSaving;
	CString csSave = FormatBytes(nSaving);
	SizeF szSave = MeasureLabel(g, csSave, 13, fam, true);
	DrawLabel(g, csSave,
		RectF((REAL)x, (REAL)m_rcAudit.top, szSave.Width + S(4), (REAL)m_rcAudit.Height()),
		th.Accent(), 13, fam, OPT_LEFT, true);
	x += (int)szSave.Width + S(10);

	CString csFromTo;
	csFromTo.Format(L"%s → %s",
		(LPCWSTR)FormatBytes(m_nSizeBefore),
		(LPCWSTR)FormatBytes(m_nSizeBefore - nSaving));
	DrawLabel(g, csFromTo,
		RectF((REAL)x, (REAL)m_rcAudit.top, (REAL)(nTextRight - x), (REAL)m_rcAudit.Height()),
		th.TextMuted(), 10.5f, fam, OPT_LEFT, false, true);
}

void CPDFOptimizeDlg::DrawFooter(Graphics& g)
{
	OptTheme& th = OptTheme::Get();
	const CString& fam = th.FontFamily();

	SolidBrush bg(th.DlgBg());
	g.FillRectangle(&bg, ToRcF(m_rcFooter));
	CSkinMgr::DrawLine(g, th.Sep(), 1, m_rcFooter.left, m_rcFooter.top, m_rcFooter.right, m_rcFooter.top);

	int nH = S(33);
	int nY = m_rcFooter.top + (m_rcFooter.Height() - nH) / 2;

	CString csRestore = Str(IDS_OPT_RESTORE);
	SizeF szR = MeasureLabel(g, csRestore, 12.5f, fam);
	CRect rcRestore(m_rcFooter.left + S(18), nY,
		m_rcFooter.left + S(18) + (int)szR.Width + S(26), nY + nH);
	{
		bool hover = (m_nHoverHit == (int)m_hits.size());
		DrawButton(g, rcRestore, csRestore, false, false, true, true, hover);
		AddHit(rcRestore, HIT_BUTTON, CMD_RESTORE);
	}

	CString csRun = Str(IDS_OPT_RUN);
	SizeF szRun = MeasureLabel(g, csRun, 12.5f, fam);
	int nRunW = (int)szRun.Width + S(34);
	if (nRunW < S(92)) nRunW = S(92);
	CRect rcRun(m_rcFooter.right - S(18) - nRunW, nY, m_rcFooter.right - S(18), nY + nH);
	{
		bool hover = (m_nHoverHit == (int)m_hits.size());
		bool bEnable = !m_bAuditing;
		DrawButton(g, rcRun, csRun, true, false, false, bEnable, hover);
		if (bEnable) AddHit(rcRun, HIT_BUTTON, CMD_RUN);
	}

	CString csCancel = Str(IDS_OPT_CANCEL);
	SizeF szC = MeasureLabel(g, csCancel, 12.5f, fam);
	int nCW = (int)szC.Width + S(30);
	CRect rcCancel(rcRun.left - S(8) - nCW, nY, rcRun.left - S(8), nY + nH);
	{
		bool hover = (m_nHoverHit == (int)m_hits.size());
		DrawButton(g, rcCancel, csCancel, false, false, true, true, hover);
		AddHit(rcCancel, HIT_BUTTON, CMD_CANCEL);
	}
}

void CPDFOptimizeDlg::DrawOverlay(Graphics& g)
{
	if (m_overlay == OV_NONE && m_uiState == UI_SETTINGS)
		return;

	OptTheme& th = OptTheme::Get();

	if (m_overlay != OV_NONE || m_uiState != UI_SETTINGS)
	{
		SolidBrush ov(th.Overlay());
		CRect rcAll;
		GetClientRect(&rcAll);
		g.FillRectangle(&ov, ToRcF(rcAll));
	}

	if (m_overlay == OV_AUDIT)
	{
		DrawAuditOverlay(g, m_rcPanel);
		return;
	}
	if (m_overlay == OV_CONFIRM)
	{
		DrawConfirmOverlay(g, m_rcPanel);
		return;
	}
	if (m_uiState == UI_PROGRESS)
	{
		DrawProgress(g);
		return;
	}
	if (m_uiState == UI_RESULT)
	{
		DrawResult(g);
		return;
	}
}

void CPDFOptimizeDlg::DrawAuditOverlay(Graphics& g, const CRect& rcPanel)
{
	OptTheme& th = OptTheme::Get();
	const CString& fam = th.FontFamily();

	RectF rf = ToRcF(rcPanel);
	FillRoundRect(g, rf, (float)S(12), th.DlgBg());
	StrokeRoundRect(g, rf, (float)S(12), th.FieldBorder(), 1.0f);

	DrawIcon(g, OPT_ICON_AUDIT, RectF(rf.X + S(18), rf.Y + S(17), (REAL)S(18), (REAL)S(18)),
		th.Accent(), 1.4f);
	DrawLabel(g, Str(IDS_OPT_AUDIT_TITLE),
		RectF(rf.X + S(44), rf.Y, rf.Width - S(80), (REAL)S(52)), th.TextStrong(), 14, fam, OPT_LEFT, true);
	{
		CRect rcClose((int)rf.GetRight() - S(12) - S(24), (int)rf.Y + S(12),
			(int)rf.GetRight() - S(12), (int)rf.Y + S(36));
		bool hover = (m_nHoverHit == (int)m_hits.size());
		if (hover) FillRoundRect(g, ToRcF(rcClose), (float)S(6), th.RowHover());
		DrawIcon(g, OPT_ICON_CLOSE,
			RectF(rcClose.left + S(5), rcClose.top + S(5), (REAL)S(14), (REAL)S(14)), th.TextMuted(), 1.5f);
		AddHit(rcClose, HIT_BUTTON, CMD_AUDIT_CLOSE);
	}
	CSkinMgr::DrawLine(g, th.Sep(), 1, (int)rf.X, (int)rf.Y + S(52), (int)rf.GetRight(), (int)rf.Y + S(52));

	int x = (int)rf.X + S(16);
	int w = (int)rf.Width - S(32);
	int y = (int)rf.Y + S(52) + S(14);

	
	{
		CRect rcSum(x, y, x + w, y + S(56));
		RectF rs = ToRcF(rcSum);
		FillRoundRect(g, rs, (float)S(9), th.Card());
		StrokeRoundRect(g, rs, (float)S(9), th.CardBorder(), 1.0f);

		long long nSaving = m_audit.totalSaving;
		DrawLabel(g, FormatBytes(nSaving),
			RectF(rs.X + S(13), rs.Y, (REAL)S(112), rs.Height), th.Accent(), 22, fam, OPT_LEFT, true);

		CString csFromTo;
		csFromTo.Format(L"%s → %s",
			(LPCWSTR)FormatBytes(m_nSizeBefore),
			(LPCWSTR)FormatBytes(m_nSizeBefore - nSaving));
		DrawLabel(g, csFromTo, RectF(rs.X + S(120), rs.Y, rs.Width - S(270), rs.Height),
			th.TextMuted(), 11.5f, fam, OPT_LEFT, false, true);

		CString csPct = FormatPercent(nSaving, m_nSizeBefore);
		SizeF szPct = MeasureLabel(g, csPct, 11, fam);
		RectF rcPct(rs.GetRight() - szPct.Width - S(24), rs.Y + S(18), szPct.Width + S(14), (REAL)S(20));
		FillRoundRect(g, rcPct, (float)S(10), th.AccentWeak());
		DrawLabel(g, csPct, rcPct, th.Accent(), 11, fam, OPT_CENTER);

		y = rcSum.bottom + S(12);
	}

	
	{
		struct { UINT id; long long v; } rows[8] =
		{
			{ IDS_OPT_AUDIT_ITEM_IMAGE,   m_audit.imageSaving },
			{ IDS_OPT_AUDIT_ITEM_STREAM,  m_audit.streamSaving },
			{ IDS_OPT_AUDIT_ITEM_INVALID, m_audit.invalidObjSaving },
			{ IDS_OPT_AUDIT_ITEM_FONT,    m_audit.fontSaving },
			{ IDS_OPT_AUDIT_ITEM_DISCARD, m_audit.discardSaving },
			{ IDS_OPT_AUDIT_ITEM_FLATTEN, m_audit.flattenSaving },
			{ IDS_OPT_AUDIT_ITEM_CLEANUP, 0 },
			{ IDS_OPT_AUDIT_ITEM_TOTAL,   m_audit.totalSaving },
		};
		long long nKnown = m_audit.imageSaving + m_audit.streamSaving + m_audit.invalidObjSaving
			+ m_audit.fontSaving + m_audit.discardSaving + m_audit.flattenSaving;
		long long nCleanup = m_audit.totalSaving - nKnown;
		if (nCleanup < 0) nCleanup = 0;
		rows[6].v = nCleanup;

		int nRowH = S(32);
		int nHeadRowH = S(30);
		CRect rcTable(x, y, x + w, y + nHeadRowH + nRowH * 8);
		RectF rt = ToRcF(rcTable);
		FillRoundRect(g, rt, (float)S(9), th.Card());
		StrokeRoundRect(g, rt, (float)S(9), th.CardBorder(), 1.0f);

		{
			RectF rh(rt.X, rt.Y, rt.Width, (REAL)nHeadRowH);
			SolidBrush b(Color(255, 247, 248, 250));
			g.FillRectangle(&b, rh);
			DrawLabel(g, Str(IDS_OPT_AUDIT_COL_ITEM),
				RectF(rh.X + S(12), rh.Y, rh.Width - S(220), rh.Height), th.TextMuted(), 10, fam);
			DrawLabel(g, Str(IDS_OPT_AUDIT_COL_SAVE),
				RectF(rh.GetRight() - S(200), rh.Y, (REAL)S(100), rh.Height), th.TextMuted(), 10, fam, OPT_RIGHT);
			DrawLabel(g, Str(IDS_OPT_AUDIT_COL_PCT),
				RectF(rh.GetRight() - S(90), rh.Y, (REAL)S(78), rh.Height), th.TextMuted(), 10, fam, OPT_RIGHT);
		}

		for (int i = 0; i < 8; i++)
		{
			float ry = rt.Y + nHeadRowH + i * (float)nRowH;
			bool bTotal = (i == 7);
			if (bTotal)
			{
				RectF rb(rt.X, ry, rt.Width, (REAL)nRowH);
				SolidBrush b(th.AccentWeak());
				g.FillRectangle(&b, rb);
			}
			else if (i > 0)
			{
				CSkinMgr::DrawLine(g, th.Sep(), 1, (int)rt.X, (int)ry, (int)rt.GetRight(), (int)ry);
			}

			DrawLabel(g, Str(rows[i].id),
				RectF(rt.X + S(12), ry, rt.Width - S(220), (REAL)nRowH),
				th.Text(), 11.5f, fam, OPT_LEFT, bTotal);
			DrawLabel(g, FormatBytes(rows[i].v),
				RectF(rt.GetRight() - S(200), ry, (REAL)S(100), (REAL)nRowH),
				bTotal ? th.Accent() : th.Text(), 11.5f, fam, OPT_RIGHT);

			CString csPct = (m_nSizeBefore > 0)
				? FormatPercent(rows[i].v, m_nSizeBefore) : CString(L"—");
			DrawLabel(g, csPct,
				RectF(rt.GetRight() - S(90), ry, (REAL)S(78), (REAL)nRowH),
				bTotal ? th.Accent() : th.TextFaint(), 11.5f, fam, OPT_RIGHT);
		}

		y = rcTable.bottom + S(10);
	}

	DrawLabelWrap(g, Str(IDS_OPT_AUDIT_NOTE),
		RectF((REAL)x, (REAL)y, (REAL)w, (REAL)S(30)), th.TextFaint(), 10, fam);

	
	{
		CRect rcFoot((int)rf.X, (int)rf.GetBottom() - S(58), (int)rf.GetRight(), (int)rf.GetBottom());
		CSkinMgr::DrawLine(g, th.Sep(), 1, rcFoot.left, rcFoot.top, rcFoot.right, rcFoot.top);
		CString csClose = Str(IDS_OPT_CLOSE);
		SizeF sz = MeasureLabel(g, csClose, 12.5f, fam);
		int nW = (int)sz.Width + S(30);
		CRect rcBtn(rcFoot.right - S(18) - nW, rcFoot.top + S(12),
			rcFoot.right - S(18), rcFoot.top + S(12) + S(33));
		bool hover = (m_nHoverHit == (int)m_hits.size());
		DrawButton(g, rcBtn, csClose, false, false, true, true, hover);
		AddHit(rcBtn, HIT_BUTTON, CMD_AUDIT_CLOSE);
	}
}

void CPDFOptimizeDlg::DrawConfirmOverlay(Graphics& g, const CRect& rcPanel)
{
	OptTheme& th = OptTheme::Get();
	const CString& fam = th.FontFamily();

	RectF rf = ToRcF(rcPanel);
	FillRoundRect(g, rf, (float)S(12), th.DlgBg());
	StrokeRoundRect(g, rf, (float)S(12), th.FieldBorder(), 1.0f);

	FillRoundRect(g, RectF(rf.X + S(15), rf.Y + S(15), (REAL)S(22), (REAL)S(22)),
		(float)S(6), th.DangerWeak());
	DrawIcon(g, OPT_ICON_WARN, RectF(rf.X + S(19), rf.Y + S(19), (REAL)S(14), (REAL)S(14)),
		th.Danger(), 1.3f);
	DrawLabel(g, Str(IDS_OPT_CONFIRM_TITLE),
		RectF(rf.X + S(44), rf.Y, rf.Width - S(80), (REAL)S(52)), th.TextStrong(), 14, fam, OPT_LEFT, true);
	{
		CRect rcClose((int)rf.GetRight() - S(12) - S(24), (int)rf.Y + S(12),
			(int)rf.GetRight() - S(12), (int)rf.Y + S(36));
		bool hover = (m_nHoverHit == (int)m_hits.size());
		if (hover) FillRoundRect(g, ToRcF(rcClose), (float)S(6), th.RowHover());
		DrawIcon(g, OPT_ICON_CLOSE,
			RectF(rcClose.left + S(5), rcClose.top + S(5), (REAL)S(14), (REAL)S(14)), th.TextMuted(), 1.5f);
		AddHit(rcClose, HIT_BUTTON, CMD_CONFIRM_BACK);
	}
	CSkinMgr::DrawLine(g, th.Sep(), 1, (int)rf.X, (int)rf.Y + S(52), (int)rf.GetRight(), (int)rf.Y + S(52));

	int x = (int)rf.X + S(18);
	int w = (int)rf.Width - S(36);
	int y = (int)rf.Y + S(52) + S(12);

	DrawLabel(g, Str(IDS_OPT_CONFIRM_LEAD),
		RectF((REAL)x, (REAL)y, (REAL)w, (REAL)S(24)), th.TextMuted(), 11.5f, fam);
	y += S(24) + S(8);

	UINT ids[8];
	int nItems = CollectDestructiveTextIds(m_settings.DestructiveMask(), ids);
	CSkinMgr::DrawLine(g, th.Sep(), 1, x, y, x + w, y);
	for (int i = 0; i < nItems; i++)
	{
		RectF rcRow((REAL)x, (REAL)(y + i * S(34)), (REAL)w, (REAL)S(34));
		DrawIcon(g, OPT_ICON_WARN,
			RectF(rcRow.X, rcRow.Y + S(10), (REAL)S(13), (REAL)S(13)), th.Danger(), 1.2f);
		DrawLabel(g, Str(ids[i]),
			RectF(rcRow.X + S(21), rcRow.Y, rcRow.Width - S(21), rcRow.Height),
			th.TextLabel(), 11.5f, fam, OPT_LEFT, false, true);
		CSkinMgr::DrawLine(g, th.Sep(), 1, x, (int)(rcRow.Y + S(34)), x + w, (int)(rcRow.Y + S(34)));
	}
	y += nItems * S(34) + S(12);

	{
		CRect rcRow(x, y, x + w, y + S(34));
		CRect rcBox(x, y + S(9), x + S(16), y + S(25));
		DrawCheckBox(g, ToRcF(rcBox), m_bConfirmAck != FALSE, TRUE, th.Danger(), th.FieldBorder(), th.ChipBg());
		DrawLabel(g, Str(IDS_OPT_CONFIRM_ACK),
			RectF((REAL)(rcBox.right + S(8)), (REAL)y, (REAL)(rcRow.right - rcBox.right - S(8)), (REAL)S(34)),
			th.Text(), 11.5f, fam, OPT_LEFT, true, true);
		AddHit(rcRow, HIT_ACK);
	}

	{
		CRect rcFoot((int)rf.X, (int)rf.GetBottom() - S(58), (int)rf.GetRight(), (int)rf.GetBottom());
		CSkinMgr::DrawLine(g, th.Sep(), 1, rcFoot.left, rcFoot.top, rcFoot.right, rcFoot.top);

		CString csRun = Str(IDS_OPT_CONFIRM_RUN);
		SizeF sz = MeasureLabel(g, csRun, 12.5f, fam);
		int nW = (int)sz.Width + S(30);
		if (nW < S(92)) nW = S(92);
		CRect rcRun(rcFoot.right - S(18) - nW, rcFoot.top + S(12),
			rcFoot.right - S(18), rcFoot.top + S(12) + S(33));
		bool hover = (m_nHoverHit == (int)m_hits.size());
		bool bEnable = (m_bConfirmAck != FALSE);
		DrawButton(g, rcRun, csRun, false, true, false, bEnable, hover);
		if (bEnable) AddHit(rcRun, HIT_BUTTON, CMD_CONFIRM_RUN);

		CString csBack = Str(IDS_OPT_CONFIRM_BACK);
		SizeF sz2 = MeasureLabel(g, csBack, 12.5f, fam);
		int nW2 = (int)sz2.Width + S(30);
		CRect rcBack(rcRun.left - S(8) - nW2, rcFoot.top + S(12), rcRun.left - S(8), rcFoot.top + S(12) + S(33));
		hover = (m_nHoverHit == (int)m_hits.size());
		DrawButton(g, rcBack, csBack, false, false, true, true, hover);
		AddHit(rcBack, HIT_BUTTON, CMD_CONFIRM_BACK);
	}
}

void CPDFOptimizeDlg::DrawProgress(Graphics& g)
{
	OptTheme& th = OptTheme::Get();
	const CString& fam = th.FontFamily();

	RectF rf = ToRcF(m_rcPanel);
	FillRoundRect(g, rf, (float)S(12), th.DlgBg());
	StrokeRoundRect(g, rf, (float)S(12), th.FieldBorder(), 1.0f);

	FillRoundRect(g, RectF(rf.X + S(15), rf.Y + S(15), (REAL)S(22), (REAL)S(22)),
		(float)S(6), th.AccentWeak());
	DrawIcon(g, OPT_ICON_COMPRESS, RectF(rf.X + S(19), rf.Y + S(19), (REAL)S(14), (REAL)S(14)),
		th.Accent(), 1.3f);
	DrawLabel(g, Str(IDS_OPT_PROGRESS_TITLE),
		RectF(rf.X + S(44), rf.Y, rf.Width - S(60), (REAL)S(52)), th.TextStrong(), 14, fam, OPT_LEFT, true);
	CSkinMgr::DrawLine(g, th.Sep(), 1, (int)rf.X, (int)rf.Y + S(52), (int)rf.GetRight(), (int)rf.Y + S(52));

	int x = (int)rf.X + S(18);
	int w = (int)rf.Width - S(36);
	int y = (int)rf.Y + S(64);

	DrawIcon(g, OPT_ICON_DOC, RectF((REAL)x, (REAL)y + S(3), (REAL)S(15), (REAL)S(15)),
		th.IconMuted(), 1.3f);
	DrawLabel(g, m_csSrcName,
		RectF((REAL)(x + S(22)), (REAL)y, (REAL)(w - S(110)), (REAL)S(20)),
		th.Text(), 12, fam, OPT_LEFT, false, true);
	DrawLabel(g, FormatBytes(m_docInfo.fileSize),
		RectF((REAL)(x + w - S(100)), (REAL)y, (REAL)S(100), (REAL)S(20)),
		th.TextMuted(), 10.5f, fam, OPT_RIGHT);
	y += S(33);

	{
		CRect rcTrack(x, y, x + w, y + S(8));
		DrawProgressTrack(g, ToRcF(rcTrack), (float)m_nPercent, th.TrackBg(), th.Accent());
		y += S(8) + S(9);
	}

	const UINT kStageIds[8] = {
		IDS_OPT_STAGE_0, IDS_OPT_STAGE_1, IDS_OPT_STAGE_2, IDS_OPT_STAGE_3,
		IDS_OPT_STAGE_4, IDS_OPT_STAGE_5, IDS_OPT_STAGE_6, IDS_OPT_STAGE_7
	};

	{
		int nStage = m_nStage;
		if (nStage < 0) nStage = 0;
		if (nStage > 7) nStage = 7;
		DrawLabel(g, Str(kStageIds[nStage]),
			RectF((REAL)x, (REAL)y, (REAL)w, (REAL)S(18)), th.TextLabel(), 11.5f, fam);
		CString csPct;
		csPct.Format(L"%d%%", m_nPercent);
		DrawLabel(g, csPct, RectF((REAL)x, (REAL)y, (REAL)w, (REAL)S(18)),
			th.Accent(), 11.5f, fam, OPT_RIGHT, true);
		y += S(18) + S(10);
	}

	CSkinMgr::DrawLine(g, th.Sep(), 1, x, y, x + w, y);
	for (int i = 0; i < 8; i++)
	{
		bool bDone = (i < m_nStage);
		bool bActive = (i == m_nStage) && (m_nPercent < 100);
		RectF rcRow((REAL)x, (REAL)y, (REAL)w, (REAL)S(28));
		CSkinMgr::DrawLine(g, th.Sep(), 1, x, (int)(rcRow.Y + S(28)), x + w, (int)(rcRow.Y + S(28)));

		RectF rcDot(rcRow.X, rcRow.Y + S(7), (REAL)S(14), (REAL)S(14));
		if (bDone)
		{
			SolidBrush b(th.Accent());
			g.FillEllipse(&b, rcDot);
			DrawIcon(g, OPT_ICON_CHECK,
				RectF(rcDot.X + S(3), rcDot.Y + S(3), (REAL)S(8), (REAL)S(8)),
				Color(255, 255, 255, 255), 1.2f);
		}
		else
		{
			Pen pen(bActive ? th.Accent() : th.TrackBg(), 1.0f);
			g.DrawEllipse(&pen, rcDot);
		}

		DrawLabel(g, Str(kStageIds[i]),
			RectF(rcRow.X + S(22), rcRow.Y, rcRow.Width - S(80), rcRow.Height),
			bActive ? th.Accent() : (bDone ? th.Text() : th.TextFaint()), 11, fam, OPT_LEFT, bActive);

		CString csSt = Str(bDone ? IDS_OPT_STAGE_DONE : (bActive ? IDS_OPT_STAGE_ACTIVE : IDS_OPT_STAGE_WAIT));
		DrawLabel(g, csSt, RectF(rcRow.GetRight() - S(70), rcRow.Y, (REAL)S(70), rcRow.Height),
			th.TextFaint(), 9.5f, fam, OPT_RIGHT);
		y += S(28);
	}

	{
		CRect rcFoot((int)rf.X, (int)rf.GetBottom() - S(58), (int)rf.GetRight(), (int)rf.GetBottom());
		CSkinMgr::DrawLine(g, th.Sep(), 1, rcFoot.left, rcFoot.top, rcFoot.right, rcFoot.top);
		DrawLabel(g, Str(IDS_OPT_PROGRESS_HINT),
			RectF((REAL)(rcFoot.left + S(18)), (REAL)rcFoot.top,
				(REAL)(rcFoot.Width() - S(150)), (REAL)S(58)),
			th.TextFaint(), 10.5f, fam, OPT_LEFT, false, true);

		CString csCancel = Str(IDS_OPT_CANCEL);
		SizeF sz = MeasureLabel(g, csCancel, 12.5f, fam);
		int nW = (int)sz.Width + S(30);
		CRect rcBtn(rcFoot.right - S(18) - nW, rcFoot.top + S(12),
			rcFoot.right - S(18), rcFoot.top + S(12) + S(33));
		bool hover = (m_nHoverHit == (int)m_hits.size());
		DrawButton(g, rcBtn, csCancel, false, false, true, true, hover);
		AddHit(rcBtn, HIT_BUTTON, CMD_PROGRESS_CANCEL);
	}
}

void CPDFOptimizeDlg::DrawResult(Graphics& g)
{
	OptTheme& th = OptTheme::Get();
	const CString& fam = th.FontFamily();

	RectF rf = ToRcF(m_rcPanel);
	FillRoundRect(g, rf, (float)S(12), th.DlgBg());
	StrokeRoundRect(g, rf, (float)S(12), th.FieldBorder(), 1.0f);

	bool bOk = (m_nRunStatus == OPT_RUN_OK);
	int x = (int)rf.X + S(20);
	int w = (int)rf.Width - S(40);

	if (!bOk)
	{
		FillRoundRect(g, RectF(rf.X + S(20), rf.Y + S(20), (REAL)S(44), (REAL)S(44)),
			(float)S(12), th.DangerWeak());
		DrawIcon(g, OPT_ICON_WARN, RectF(rf.X + S(29), rf.Y + S(29), (REAL)S(26), (REAL)S(26)),
			th.Danger(), 1.5f);
		DrawLabel(g, Str(IDS_OPT_FAIL_TITLE),
			RectF(rf.X + S(20), rf.Y + S(74), rf.Width - S(40), (REAL)S(26)),
			th.TextStrong(), 16, fam, OPT_LEFT, true);
		DrawLabelWrap(g, m_csError, RectF((REAL)x, rf.Y + S(106), (REAL)w, (REAL)S(90)),
			th.TextMuted(), 11.5f, fam);
	}
	else
	{
		FillRoundRect(g, RectF(rf.X + S(20), rf.Y + S(20), (REAL)S(44), (REAL)S(44)),
			(float)S(12), th.AccentWeak());
		DrawIcon(g, OPT_ICON_CHECK, RectF(rf.X + S(29), rf.Y + S(29), (REAL)S(26), (REAL)S(26)),
			th.Accent(), 1.8f);

		DrawLabel(g, Str(IDS_OPT_RESULT_TITLE),
			RectF(rf.X + S(20), rf.Y + S(70), rf.Width - S(40), (REAL)S(24)),
			th.TextStrong(), 16, fam, OPT_LEFT, true);
		DrawLabel(g, Str(IDS_OPT_RESULT_LEAD),
			RectF(rf.X + S(20), rf.Y + S(96), rf.Width - S(40), (REAL)S(18)),
			th.TextMuted(), 11.5f, fam);

		int nStatY = (int)rf.Y + S(126);
		int nStatW = w / 4;
		CString csV[4];
		UINT nLbl[4] = { IDS_OPT_RESULT_BEFORE, IDS_OPT_RESULT_AFTER, IDS_OPT_RESULT_SAVED, IDS_OPT_RESULT_RATIO };
		csV[0] = FormatBytes(m_nSizeBefore);
		csV[1] = FormatBytes(m_nSizeAfter);
		csV[2] = FormatBytes(m_nSizeBefore - m_nSizeAfter);
		csV[3] = FormatPercent(m_nSizeBefore - m_nSizeAfter, m_nSizeBefore);

		CRect rcGrid(x, nStatY, x + w, nStatY + S(58));
		RectF rg = ToRcF(rcGrid);
		FillRoundRect(g, rg, (float)S(9), th.Card());
		StrokeRoundRect(g, rg, (float)S(9), th.CardBorder(), 1.0f);
		for (int i = 0; i < 4; i++)
		{
			RectF rcCell(rg.X + i * nStatW, rg.Y, (REAL)nStatW, rg.Height);
			if (i > 0)
				CSkinMgr::DrawLine(g, th.Sep(), 1, (int)rcCell.X, (int)rg.Y + S(10),
					(int)rcCell.X, (int)rg.GetBottom() - S(10));
			DrawLabel(g, csV[i], RectF(rcCell.X, rcCell.Y + S(8), rcCell.Width, (REAL)S(22)),
				th.TextStrong(), 13, fam, OPT_CENTER, true);
			DrawLabel(g, Str(nLbl[i]), RectF(rcCell.X, rcCell.Y + S(32), rcCell.Width, (REAL)S(16)),
				th.TextMuted(), 10, fam, OPT_CENTER);
		}

		int nPathY = nStatY + S(58) + S(12);
		CRect rcPath(x, nPathY, x + w, nPathY + S(44));
		RectF rp = ToRcF(rcPath);
		FillRoundRect(g, rp, (float)S(8), th.Card());
		StrokeRoundRect(g, rp, (float)S(8), th.CardBorder(), 1.0f);
		DrawIcon(g, OPT_ICON_FOLDER, RectF(rp.X + S(10), rp.Y + S(14), (REAL)S(16), (REAL)S(16)),
			th.IconMuted(), 1.3f);
		DrawLabel(g, m_csDest, RectF(rp.X + S(32), rp.Y, rp.Width - S(136), rp.Height),
			th.Text(), 10.5f, fam, OPT_LEFT, false, true);

		CString csFolder = Str(IDS_OPT_RESULT_FOLDER);
		SizeF szF = MeasureLabel(g, csFolder, 11, fam);
		int nFW = (int)szF.Width + S(24);
		CRect rcFolder((int)rp.GetRight() - S(10) - nFW, (int)rp.Y + S(9),
			(int)rp.GetRight() - S(10), (int)rp.Y + S(35));
		bool hover = (m_nHoverHit == (int)m_hits.size());
		DrawButton(g, rcFolder, csFolder, false, false, true, true, hover);
		AddHit(rcFolder, HIT_BUTTON, CMD_RESULT_FOLDER);

		DrawLabel(g, Str(IDS_OPT_RESULT_NOTE),
			RectF((REAL)x, (REAL)(nPathY + S(50)), (REAL)w, (REAL)S(18)),
			th.TextFaint(), 10, fam, OPT_LEFT, false, true);
	}

	{
		CRect rcFoot((int)rf.X, (int)rf.GetBottom() - S(58), (int)rf.GetRight(), (int)rf.GetBottom());
		CSkinMgr::DrawLine(g, th.Sep(), 1, rcFoot.left, rcFoot.top, rcFoot.right, rcFoot.top);

		CString csDone = Str(IDS_OPT_CLOSE);
		SizeF sz = MeasureLabel(g, csDone, 12.5f, fam);
		int nW = (int)sz.Width + S(30);
		CRect rcDone(rcFoot.right - S(18) - nW, rcFoot.top + S(12),
			rcFoot.right - S(18), rcFoot.top + S(12) + S(33));
		bool hover = (m_nHoverHit == (int)m_hits.size());
		DrawButton(g, rcDone, csDone, false, false, true, true, hover);
		AddHit(rcDone, HIT_BUTTON, CMD_RESULT_DONE);

		if (bOk)
		{
			CString csOpen = Str(IDS_OPT_RESULT_OPEN);
			SizeF sz2 = MeasureLabel(g, csOpen, 12.5f, fam);
			int nW2 = (int)sz2.Width + S(30);
			CRect rcOpen(rcDone.left - S(8) - nW2, rcFoot.top + S(12),
				rcDone.left - S(8), rcFoot.top + S(12) + S(33));
			hover = (m_nHoverHit == (int)m_hits.size());
			DrawButton(g, rcOpen, csOpen, true, false, false, true, hover);
			AddHit(rcOpen, HIT_BUTTON, CMD_RESULT_OPEN);
		}
	}
}

void CPDFOptimizeDlg::DrawPopup(Graphics& g)
{
	OptTheme& th = OptTheme::Get();
	const CString& fam = th.FontFamily();

	CRect rcAll;
	GetClientRect(&rcAll);
	AddHit(rcAll, HIT_POPUP_BG);

	int nW = m_rcPopupAnchor.Width();
	if (nW < S(160)) nW = S(160);
	int nItemH = S(28);
	int nH = (int)m_popupItems.size() * nItemH + S(8);
	int nX = m_rcPopupAnchor.left;
	int nY = m_rcPopupAnchor.bottom + S(2);
	CRect rcPopup(nX, nY, nX + nW, nY + nH);

	RectF rf = ToRcF(rcPopup);
	FillRoundRect(g, rf, (float)S(8), th.Card());
	StrokeRoundRect(g, rf, (float)S(8), th.FieldBorder(), 1.0f);

	int nSel = 0;
	if (m_nPopupTarget == 1) nSel = m_settings.colorJpeg ? 0 : 1;
	else if (m_nPopupTarget == 3) nSel = m_settings.monoCCITT ? 0 : 1;
	else if (m_nPopupTarget == 2)
	{
		static const int kDpis[6] = { 0, 72, 96, 150, 200, 300 };
		for (int i = 0; i < 6; i++) if (kDpis[i] == m_settings.dpi) nSel = i;
	}

	for (int i = 0; i < (int)m_popupItems.size(); i++)
	{
		CRect rcItem(rcPopup.left + S(4), rcPopup.top + S(4) + i * nItemH,
			rcPopup.right - S(4), rcPopup.top + S(4) + (i + 1) * nItemH);
		bool hover = (m_nHoverHit == (int)m_hits.size());
		if (i == nSel || hover)
			FillRoundRect(g, ToRcF(rcItem), (float)S(5),
				i == nSel ? th.AccentWeak() : th.RowHover());
		DrawLabel(g, m_popupItems[i], ToRcF(rcItem),
			i == nSel ? th.Accent() : th.Text(), 11.5f, fam, OPT_LEFT, false, true);
		AddHit(rcItem, HIT_POPUP_ITEM, m_nPopupTarget, i);
	}
}





void CPDFOptimizeDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonDown(nFlags, point);

	if (m_bPopupOpen)
	{
		int nHit = HitTest(point);
		if (nHit >= 0 && m_hits[nHit].nKind == HIT_POPUP_ITEM)
		{
			int nTarget = m_hits[nHit].nArg1;
			int nIndex = m_hits[nHit].nArg2;
			if (nTarget == 1)
			{
				m_settings.colorJpeg = (nIndex == 0);
			}
			else if (nTarget == 3)
			{
				m_settings.monoCCITT = (nIndex == 0);
			}
			else if (nTarget == 2)
			{
				static const int kDpis[6] = { 0, 72, 96, 150, 200, 300 };
				if (nIndex >= 0 && nIndex < 6)
				{
					m_settings.dpi = kDpis[nIndex];
					if (m_settings.dpi == 0) m_settings.dpiAbove = 0;
					else if (m_settings.dpiAbove <= 0) m_settings.dpiAbove = 225;
				}
			}
			m_settings.MarkCustom();
			InvalidateAnalysis();
			SyncEditAbove();
			ClosePopup();
			Invalidate(FALSE);
			return;
		}
		ClosePopup();
		Invalidate(FALSE);
		return;
	}

	int nHit = HitTest(point);
	m_nPressedHit = nHit;
	if (nHit < 0) return;

	if (m_hits[nHit].nKind == HIT_SLIDER)
	{
		m_bDraggingSlider = TRUE;
		SetCapture();
		UpdateSliderFromPoint(point);
	}
}

void CPDFOptimizeDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonUp(nFlags, point);

	if (m_bDraggingSlider)
	{
		m_bDraggingSlider = FALSE;
		ReleaseCapture();
		return;
	}

	int nHit = HitTest(point);
	int nPressed = m_nPressedHit;
	m_nPressedHit = -1;
	if (nHit < 0 || nHit != nPressed)
		return;

	ActivateHit(nHit);
}

void CPDFOptimizeDlg::UpdateSliderFromPoint(CPoint pt)
{
	if (m_rcQualityTrack.Width() <= 0) return;
	float t = (float)(pt.x - m_rcQualityTrack.left) / (float)m_rcQualityTrack.Width();
	if (t < 0) t = 0;
	if (t > 1) t = 1;
	int nNew = 1 + (int)(t * 99.0f + 0.5f);
	if (nNew < 1) nNew = 1;
	if (nNew > 100) nNew = 100;
	if (nNew != m_settings.quality)
	{
		m_settings.quality = nNew;
		m_settings.MarkCustom();
		InvalidateAnalysis();
		Invalidate(FALSE);
	}
}

void CPDFOptimizeDlg::OpenPopup(int nTarget)
{
	m_bPopupOpen = TRUE;
	m_nPopupTarget = nTarget;
	m_popupItems.clear();

	if (nTarget == 1)
	{
		m_popupItems.push_back(Str(IDS_OPT_COMP_JPEG));
		m_popupItems.push_back(Str(IDS_OPT_COMP_RETAIN));
		m_rcPopupAnchor = m_rcComboColor;
	}
	else if (nTarget == 3)
	{
		m_popupItems.push_back(Str(IDS_OPT_COMP_CCITT4));
		m_popupItems.push_back(Str(IDS_OPT_COMP_RETAIN));
		m_rcPopupAnchor = m_rcComboMono;
	}
	else if (nTarget == 2)
	{
		m_popupItems.push_back(Str(IDS_OPT_DPI_NONE));
		m_popupItems.push_back(L"72 DPI");
		m_popupItems.push_back(L"96 DPI");
		m_popupItems.push_back(L"150 DPI");
		m_popupItems.push_back(L"200 DPI");
		m_popupItems.push_back(L"300 DPI");
		m_rcPopupAnchor = m_rcComboDpi;
	}

	UpdateEditPosition();
	Invalidate(FALSE);
}

void CPDFOptimizeDlg::ClosePopup()
{
	m_bPopupOpen = FALSE;
	m_nPopupTarget = 0;
	m_popupItems.clear();
	UpdateEditPosition();
}

void CPDFOptimizeDlg::ActivateHit(int nHitIndex)
{
	if (nHitIndex < 0 || nHitIndex >= (int)m_hits.size()) return;
	const HitItem hit = m_hits[nHitIndex];

	switch (hit.nKind)
	{
	case HIT_CLOSE:
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
		break;
	case HIT_PRESET:
		SetSelectedPreset(hit.nArg1);
		break;
	case HIT_NAV_SELECT:
		m_nCat = hit.nArg1;
		m_nScroll = 0;
		Invalidate(FALSE);
		break;
	case HIT_NAV_CHECK:
		m_settings.SetCategory(hit.nArg1, m_settings.CategoryCount(hit.nArg1) > 0 ? FALSE : TRUE);
		SyncEditAbove();
		InvalidateAnalysis();
		Invalidate(FALSE);
		break;
	case HIT_CHECK:
		ToggleCheck(hit.nArg1);
		break;
	case HIT_COMBO:
		OpenPopup(hit.nArg1);
		break;
	case HIT_ACK:
		m_bConfirmAck = !m_bConfirmAck;
		Invalidate(FALSE);
		break;
	case HIT_BUTTON:
		switch (hit.nArg1)
		{
		case CMD_CLOSE:
			SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
			break;
		case CMD_ANALYZE:
			StartAudit();
			break;
		case CMD_AUDIT_DETAIL:
			m_overlay = OV_AUDIT;
			Invalidate(FALSE);
			break;
		case CMD_AUDIT_CLOSE:
			m_overlay = OV_NONE;
			Invalidate(FALSE);
			break;
		case CMD_RESTORE:
			m_settings = m_defaults;
			SyncEditAbove();
			InvalidateAnalysis();
			Invalidate(FALSE);
			break;
		case CMD_CANCEL:
			SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
			break;
		case CMD_RUN:
			if (m_settings.HasDestructive())
			{
				m_bConfirmAck = FALSE;
				m_overlay = OV_CONFIRM;
				Invalidate(FALSE);
			}
			else
			{
				StartRun();
			}
			break;
		case CMD_CONFIRM_BACK:
			m_overlay = OV_NONE;
			Invalidate(FALSE);
			break;
		case CMD_CONFIRM_RUN:
			if (m_bConfirmAck)
			{
				m_overlay = OV_NONE;
				StartRun();
			}
			break;
		case CMD_PROGRESS_CANCEL:
			InterlockedExchange(&m_bCancelRequested, 1);
			break;
		case CMD_RESULT_DONE:
			EndDialog(IDOK);
			break;
		case CMD_RESULT_OPEN:
			theApp.OpenDocumentFile(m_csDest);
			EndDialog(IDOK);
			break;
		case CMD_RESULT_FOLDER:
		{
			CString csParam(L"/select,");
			csParam += m_csDest;
			ShellExecute(0, L"open", L"Explorer.exe", csParam, 0, SW_SHOW);
			break;
		}
		default:
			break;
		}
		break;
	default:
		break;
	}
}

void CPDFOptimizeDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	CDialogEx::OnMouseMove(nFlags, point);

	if (m_bDraggingSlider)
	{
		UpdateSliderFromPoint(point);
		return;
	}

	int nHit = HitTest(point);
	if (nHit != m_nHoverHit)
	{
		m_nHoverHit = nHit;
		Invalidate(FALSE);
	}

	BOOL bHoverClose = (nHit >= 0 && m_hits[nHit].nKind == HIT_CLOSE);
	if (bHoverClose != m_bHoverClose)
	{
		m_bHoverClose = bHoverClose;
		Invalidate(FALSE);
	}
}

BOOL CPDFOptimizeDlg::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	if (m_uiState == UI_SETTINGS && m_overlay == OV_NONE && m_nScrollMax > 0)
	{
		m_nScroll -= zDelta / WHEEL_DELTA * S(40);
		if (m_nScroll < 0) m_nScroll = 0;
		if (m_nScroll > m_nScrollMax) m_nScroll = m_nScrollMax;
		Invalidate(FALSE);
		return TRUE;
	}
	return CDialogEx::OnMouseWheel(nFlags, zDelta, pt);
}

void CPDFOptimizeDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	if (cx > 0 && cy > 0)
		Invalidate(FALSE);
}





void CPDFOptimizeDlg::SetSelectedPreset(int nPreset)
{
	m_settings.ApplyPreset(nPreset);
	SyncEditAbove();
	InvalidateAnalysis();
	Invalidate(FALSE);
}

bool CPDFOptimizeDlg::GetCheck(int nField) const
{
	switch (nField)
	{
	case CHK_MUST_REDUCE:		return m_settings.mustReduceSize != FALSE;
	case CHK_FONT:				return m_settings.unembedFonts != FALSE;
	case CHK_FLATTEN_FIELDS:	return m_settings.flattenFields != FALSE;
	case CHK_FLATTEN_ANNOTS:	return m_settings.flattenAnnots != FALSE;
	case CHK_DISCARD_THUMBS:	return m_settings.discardThumbs != FALSE;
	case CHK_DISCARD_BOOKMARKS:	return m_settings.discardBookmarks != FALSE;
	case CHK_DISCARD_JS:		return m_settings.discardJS != FALSE;
	case CHK_DISCARD_PRINT:		return m_settings.discardPrint != FALSE;
	case CHK_DISCARD_META:		return m_settings.discardMeta != FALSE;
	case CHK_DISCARD_FORM:		return m_settings.discardFormFields != FALSE;
	case CHK_DISCARD_ATTACH:	return m_settings.discardAttach != FALSE;
	case CHK_DISCARD_PRIVATE:	return m_settings.discardPrivate != FALSE;
	case CHK_DISCARD_XREF:		return m_settings.discardXref != FALSE;
	case CHK_FLATE:				return m_settings.flateStreams != FALSE;
	case CHK_LZW:				return m_settings.lzwToFlate != FALSE;
	case CHK_INVALID_OBJS:		return m_settings.invalidObjs != FALSE;
	case CHK_INVALID_BOOKMARKS:	return m_settings.invalidBookmarks != FALSE;
	case CHK_INVALID_LINKS:		return m_settings.invalidLinks != FALSE;
	case CHK_INVALID_DESTS:		return m_settings.invalidDests != FALSE;
	}
	return false;
}

void CPDFOptimizeDlg::ToggleCheck(int nField)
{
	bool bNew = !GetCheck(nField);
	switch (nField)
	{
	case CHK_MUST_REDUCE:		m_settings.mustReduceSize = bNew; break;
	case CHK_FONT:				m_settings.unembedFonts = bNew; break;
	case CHK_FLATTEN_FIELDS:	m_settings.flattenFields = bNew; break;
	case CHK_FLATTEN_ANNOTS:	m_settings.flattenAnnots = bNew; break;
	case CHK_DISCARD_THUMBS:	m_settings.discardThumbs = bNew; break;
	case CHK_DISCARD_BOOKMARKS:	m_settings.discardBookmarks = bNew; break;
	case CHK_DISCARD_JS:		m_settings.discardJS = bNew; break;
	case CHK_DISCARD_PRINT:		m_settings.discardPrint = bNew; break;
	case CHK_DISCARD_META:		m_settings.discardMeta = bNew; break;
	case CHK_DISCARD_FORM:		m_settings.discardFormFields = bNew; break;
	case CHK_DISCARD_ATTACH:	m_settings.discardAttach = bNew; break;
	case CHK_DISCARD_PRIVATE:	m_settings.discardPrivate = bNew; break;
	case CHK_DISCARD_XREF:		m_settings.discardXref = bNew; break;
	case CHK_FLATE:				m_settings.flateStreams = bNew; break;
	case CHK_LZW:				m_settings.lzwToFlate = bNew; break;
	case CHK_INVALID_OBJS:		m_settings.invalidObjs = bNew; break;
	case CHK_INVALID_BOOKMARKS:	m_settings.invalidBookmarks = bNew; break;
	case CHK_INVALID_LINKS:		m_settings.invalidLinks = bNew; break;
	case CHK_INVALID_DESTS:		m_settings.invalidDests = bNew; break;
	default: return;
	}
	m_settings.MarkCustom();
	InvalidateAnalysis();
	Invalidate(FALSE);
}

void CPDFOptimizeDlg::SyncEditAbove()
{
	if (!::IsWindow(m_edtAbove.GetSafeHwnd())) return;
	m_bSyncingEdit = TRUE;
	CString cs;
	cs.Format(L"%d", m_settings.dpiAbove);
	m_edtAbove.SetWindowText(cs);
	m_bSyncingEdit = FALSE;
}

void CPDFOptimizeDlg::OnEditAboveChanged()
{
	if (m_bSyncingEdit) return;
	CString cs;
	m_edtAbove.GetWindowText(cs);
	int n = _wtoi(cs);
	if (n < 0) n = 0;
	if (n > 2400) n = 2400;
	if (n == m_settings.dpiAbove) return;
	m_settings.dpiAbove = n;
	m_settings.MarkCustom();
	InvalidateAnalysis();
	Invalidate(FALSE);
}

void CPDFOptimizeDlg::InvalidateAnalysis(const CString& csWhy)
{
	UNREFERENCED_PARAMETER(csWhy);
	m_bAudited = FALSE;
	memset(&m_audit, 0, sizeof(m_audit));
}

CString CPDFOptimizeDlg::BuildDestPath() const
{
	CString csDir;
	wchar_t szDir[MAX_PATH] = { 0 };
	if (SUCCEEDED(SHGetFolderPath(NULL, CSIDL_PERSONAL | CSIDL_FLAG_CREATE, NULL, 0, szDir)))
		csDir = szDir;
	if (csDir.IsEmpty())
		csDir = L".";

	csDir += L"\\ArkoPDF Compressed";
	if (!PathFileExists(csDir))
		::CreateDirectory(csDir, NULL);

	CString csBase = m_csSrcName;
	int nPos = csBase.ReverseFind(L'.');
	if (nPos > 0) csBase = csBase.Left(nPos);

	CString csDest;
	csDest.Format(L"%s\\%s_compressed.pdf", (LPCWSTR)csDir, (LPCWSTR)csBase);
	int nSeq = 2;
	while (PathFileExists(csDest))
	{
		csDest.Format(L"%s\\%s_compressed (%d).pdf", (LPCWSTR)csDir, (LPCWSTR)csBase, nSeq++);
		if (nSeq > 500) break;
	}
	return csDest;
}

void CPDFOptimizeDlg::StartAudit()
{
	if (m_bAuditing || m_pWorker) return;
	m_bAuditing = TRUE;
	m_bWorkerAudit = TRUE;
	m_nProgressPosted = -1;
	m_nPercent = 0;
	InterlockedExchange(&m_bCancelRequested, 0);
	m_pWorker = ::AfxBeginThread(WorkerProc, this);
	Invalidate(FALSE);
}

void CPDFOptimizeDlg::StartRun()
{
	if (m_bAuditing || m_pWorker) return;
	
	if (!AmdConfirmTrialSave()) return;
	m_csDest = BuildDestPath();
	m_bWorkerAudit = FALSE;
	m_nPercent = 0;
	m_nStage = 0;
	m_nProgressPosted = -1;
	m_nRunStatus = 0;
	m_csError.Empty();
	InterlockedExchange(&m_bCancelRequested, 0);
	m_uiState = UI_PROGRESS;
	m_pWorker = ::AfxBeginThread(WorkerProc, this);
	Invalidate(FALSE);
}

UINT AFX_CDECL CPDFOptimizeDlg::WorkerProc(LPVOID pParam)
{
	CPDFOptimizeDlg* pDlg = (CPDFOptimizeDlg*)pParam;
	if (NULL == pDlg) return 0;

	if (pDlg->m_bWorkerAudit)
	{
		PDSDK_OptimizeAudit audit;
		int nStatus = RunAudit(pDlg->m_csSrc, pDlg->m_aPwd, pDlg->m_settings, &audit, pDlg);
		pDlg->m_audit = audit;
		pDlg->PostMessage(DlgMessage::MSG_AUDIT_DONE, (WPARAM)nStatus, 0);
	}
	else
	{
		PDSDK_OptimizeAudit audit;
		int nStatus = RunOptimize(pDlg->m_csSrc, pDlg->m_aPwd, pDlg->m_csDest,
			pDlg->m_settings, &audit, pDlg);
		pDlg->PostMessage(DlgMessage::MSG_RUN_DONE, (WPARAM)nStatus, 0);
	}
	return 0;
}

void CPDFOptimizeDlg::OnProgress(int nPercent)
{
	
	if (nPercent == (int)m_nProgressPosted) return;
	m_nProgressPosted = nPercent;
	PostMessage(DlgMessage::MSG_PROGRESS, (WPARAM)nPercent, 0);
}

bool CPDFOptimizeDlg::IsCancelled()
{
	return InterlockedCompareExchange(&m_bCancelRequested, 0, 0) != 0;
}

LRESULT CPDFOptimizeDlg::OnMsgProgress(WPARAM wParam, LPARAM lParam)
{
	UNREFERENCED_PARAMETER(lParam);
	int nPercent = (int)wParam;
	if (nPercent < 0) nPercent = 0;
	if (nPercent > 100) nPercent = 100;
	if (nPercent == m_nPercent) return 0;
	m_nPercent = nPercent;

	int nStage = 0;
	while (nStage < 7 && nPercent >= kStageBounds[nStage])
		nStage++;
	m_nStage = nStage;

	if (m_uiState == UI_PROGRESS || m_bAuditing)
		Invalidate(FALSE);
	return 0;
}

LRESULT CPDFOptimizeDlg::OnMsgAuditDone(WPARAM wParam, LPARAM lParam)
{
	UNREFERENCED_PARAMETER(lParam);
	if (m_pWorker)
	{
		::WaitForSingleObject(m_pWorker->m_hThread, 2000);
		m_pWorker = NULL;
	}
	m_bAuditing = FALSE;
	int nStatus = (int)wParam;
	m_bAudited = (nStatus == OPT_RUN_OK);
	if (!m_bAudited)
		memset(&m_audit, 0, sizeof(m_audit));
	Invalidate(FALSE);
	return 0;
}

LRESULT CPDFOptimizeDlg::OnMsgRunDone(WPARAM wParam, LPARAM lParam)
{
	UNREFERENCED_PARAMETER(lParam);
	if (m_pWorker)
	{
		::WaitForSingleObject(m_pWorker->m_hThread, 2000);
		m_pWorker = NULL;
	}
	FinishRun((int)wParam);
	return 0;
}

void CPDFOptimizeDlg::FinishRun(int nStatus)
{
	m_nRunStatus = nStatus;

	if (nStatus == OPT_RUN_CANCELLED)
	{
		m_uiState = UI_SETTINGS;
		m_nPercent = 0;
		m_nStage = 0;
		Invalidate(FALSE);
		return;
	}

	if (nStatus == OPT_RUN_OK)
	{
		WIN32_FILE_ATTRIBUTE_DATA fad;
		memset(&fad, 0, sizeof(fad));
		if (::GetFileAttributesEx(m_csDest, GetFileExInfoStandard, &fad))
			m_nSizeAfter = ((long long)fad.nFileSizeHigh << 32) + fad.nFileSizeLow;
		else
			m_nSizeAfter = 0;
		m_bSuccess = TRUE;
	}
	else
	{
		m_csError = Str(IDS_OPT_ERR_SAVE);
		if (nStatus == OPT_RUN_FAIL_OPEN)
			m_csError = Str(IDS_OPT_ERR_OPEN);
		else if (nStatus == OPT_RUN_FAIL_OPTIMIZE)
			m_csError = Str(IDS_OPT_ERR_OPT);
	}

	m_uiState = UI_RESULT;
	Invalidate(FALSE);
}
