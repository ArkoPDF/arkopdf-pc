#include "pch.h"
#include "Translator.h"
#include "AmindPDF.h"
#include "dlg_transmode.h"
#include "SkinMgr/SkinMgr.h"
#include "ui_style.h"
#include "dlg_widgets.h"
#include "Amd_Language.h"
#include "PasswordProtectionDlg.h"
#include "online/online.h"
#include "widgets/menu.h"
#include "Amd_Register.h"

#define PAGERANGE_SUBSET_CUSTOMIZE	0
#define PAGERANGE_SUBSET_ALLPAGES	1
CAmdEdt_TransModeDlg::CAmdEdt_TransModeDlg(CWnd* pParent) : CDialogEx(IDD, pParent)
{
	m_hBg = NULL;
	
	m_bHoverCloseBtn = FALSE;
	
	m_iEngine =  ENGINE_TRANS_AI; 

	m_iLanTo = -1;
	
	

	
	
	m_bInMoreBtn = FALSE;
	m_bInCmbLanTo = FALSE;
	m_bInCmbPageSubset = FALSE;
	m_bInModeOnlyBound = FALSE;
	m_bInModeTwoBound = FALSE;
	m_iOutputMode = OPEN_MEMDOC_FLAG_TRANSDOC_ONLY;

	m_nPages = 0;
	m_nLeftSessions = 0;
	m_bHasQuota = FALSE;
	m_iRangeSubset = PAGERANGE_SUBSET_ALLPAGES;
	m_nPageFrom = 1;
	m_nPageTo = 0;
}
CAmdEdt_TransModeDlg::~CAmdEdt_TransModeDlg()
{
	
}

BEGIN_MESSAGE_MAP(CAmdEdt_TransModeDlg, CDialogEx)
	
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()


	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)


	ON_WM_TIMER()

	
	ON_BN_CLICKED(IDC_RADIO_ONLY, OnRdoOnly)
	ON_BN_CLICKED(IDC_RADIO_CROSS, OnRdoCross)
	ON_EN_CHANGE(IDC_EDIT_FROM, &CAmdEdt_TransModeDlg::OnRangeEditChanged)
	ON_EN_CHANGE(IDC_EDIT_TO, &CAmdEdt_TransModeDlg::OnRangeEditChanged)
END_MESSAGE_MAP()
LRESULT CAmdEdt_TransModeDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	LRESULT lrst = CDialogEx::DefWindowProc(message, wParam, lParam);
	if (!::IsWindow(m_hWnd))
		return lrst;

	if (message == WM_MOVE
		|| message == WM_PAINT
		|| message == WM_NCPAINT
		|| message == WM_NCACTIVATE
		|| message == WM_NOTIFY) {
		CDC* pWinDC = GetWindowDC();
		if (pWinDC)
			g_DrawDlgBorder(this, pWinDC);
		ReleaseDC(pWinDC);
	}
	return lrst;
}
BOOL CAmdEdt_TransModeDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN) {
		CPoint pt;
		GetCursorPos(&pt);
		CPoint ptClient = pt;
		ScreenToClient(&ptClient);
		if (m_rcTitleBar.PtInRect(ptClient) && !m_rcCloseBtn.PtInRect(ptClient)) {
			PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(pt.x, pt.y));
		}

	}
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}
HBRUSH CAmdEdt_TransModeDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SetTextColor(pSkinMgr->m_clrText91.ToCOLORREF());
		return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());

	}
	if (NULL == m_hBg) {
		m_hBg = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBg;
}
void CAmdEdt_TransModeDlg::OnOK()
{
	m_nPageFrom = 1;
	m_nPageTo = (m_nPages > 0) ? m_nPages : 1;
	if (m_iRangeSubset == PAGERANGE_SUBSET_CUSTOMIZE) {
		BOOL bFromOk = FALSE;
		BOOL bToOk = FALSE;
		int nFrom = (int)GetDlgItemInt(IDC_EDIT_FROM, &bFromOk, FALSE);
		int nTo = (int)GetDlgItemInt(IDC_EDIT_TO, &bToOk, FALSE);
		if (!bFromOk || nFrom < 1) {
			nFrom = 1;
		}
		if (!bToOk || nTo < 1) {
			nTo = (m_nPages > 0) ? m_nPages : nFrom;
		}
		if (m_nPages > 0) {
			if (nFrom > m_nPages) nFrom = m_nPages;
			if (nTo > m_nPages) nTo = m_nPages;
		}
		if (nFrom > nTo) {
			int nSwap = nFrom;
			nFrom = nTo;
			nTo = nSwap;
		}
		m_nPageFrom = nFrom;
		m_nPageTo = nTo;
	}
	CDialogEx::OnOK();
}
void CAmdEdt_TransModeDlg::OnRangeEditChanged()
{
	if (m_iRangeSubset == PAGERANGE_SUBSET_CUSTOMIZE) {
		CalcFileState();
		Invalidate(FALSE);
	}
}
void CAmdEdt_TransModeDlg::OnRdoOnly()
{
	if (m_iOutputMode == OPEN_MEMDOC_FLAG_TRANSDOC_ONLY) {
		return;
	}
	m_iOutputMode = OPEN_MEMDOC_FLAG_TRANSDOC_ONLY;
	CRect rcInv;
	rcInv.UnionRect(m_rcModeOnlyBound, m_rcModeTwoBound);
	InvalidateRect(rcInv);
}
void CAmdEdt_TransModeDlg::OnRdoCross()
{
	if (m_iOutputMode == OPEN_MEMDOC_FLAG_TRANSDOC_CROSS) {
		return;
	}
	m_iOutputMode = OPEN_MEMDOC_FLAG_TRANSDOC_CROSS;
	CRect rcInv;
	rcInv.UnionRect(m_rcModeOnlyBound, m_rcModeTwoBound);
	InvalidateRect(rcInv);
}
void CAmdEdt_TransModeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_RADIO_ONLY, m_rdoOnly);
	DDX_Control(pDX, IDC_RADIO_CROSS, m_rdoTwo);
	DDX_Control(pDX, IDOK, m_btnOK);
}
void CAmdEdt_TransModeDlg::SetFile(const CString& csFile, int nCount)
{ 
	m_csFile = csFile; 
	m_nPages = nCount;
	if (0 == m_nPages) {
		int nTimes = 0;
		IPDF_Document* pDoc = PDSDK_NewDocument();
		while (PDF_OPEN_ERROR_PASSWORD == pDoc->Open(csFile)) {
			if (++nTimes > 3) {
				break;
			}
			CPDFPT_DlgPassword dlg;
			if (IDCANCEL == dlg.DoModal()) {
				break;
			}
			CStringA csPwd = _UnicodeToUtf8(dlg.m_csPassword);
			pDoc->InputPassword(csPwd);
		}
		m_nPages = pDoc->GetPageCount();
		pDoc->Close();
		PDSDK_ReleaseDocument(pDoc);

	}
	
}
void CAmdEdt_TransModeDlg::CalcFileState()
{
	if (!m_csFile.IsEmpty()) {
		int nPos = m_csFile.ReverseFind(L'\\');
		if (nPos > 1) {
			int nLen = m_csFile.GetLength();
			m_csFileTitle = m_csFile.Right(nLen - nPos - 1);

			CFileStatus fs;
			if (CFile::GetStatus(m_csFile, fs)) {
				ULONGLONG size = fs.m_size;
				if ((size / (1024 * 1024)) > 0) {
					float f = ((float)size) / (1024.f * 1024.f);
					m_csSize.Format(L"%.2f MB", f);
				}
				else if ((size / 1024) > 0) {
					float f = ((float)size) / (1024.f);
					m_csSize.Format(L"%.2f KB", f);
				}
				else {
					m_csSize = L"1 KB";
				}
				m_csDate.Format(L"%.2d/%.2d", fs.m_mtime.GetMonth(), fs.m_mtime.GetDay());
			}
		}

		













		m_arrKeys.RemoveAll();
		
		
		CAmdEdt_LicenseMgr* pQuotaMgr = theApp.GetLicenseMgr();
		const CMembershipInfo* pMi = (pQuotaMgr != NULL) ? &pQuotaMgr->GetMembershipInfo() : NULL;
		
		m_bHasQuota = (pMi != NULL) && !pMi->strPlan.IsEmpty();
		



		m_rcUpgradeText.SetRectEmpty();
		if (m_bHasQuota) {
			
			int nSelPages = m_nPages;
			if (m_iRangeSubset == PAGERANGE_SUBSET_CUSTOMIZE && m_nPages > 0) {
				BOOL bFromOk = FALSE;
				BOOL bToOk = FALSE;
				int nFrom = (int)GetDlgItemInt(IDC_EDIT_FROM, &bFromOk, FALSE);
				int nTo = (int)GetDlgItemInt(IDC_EDIT_TO, &bToOk, FALSE);
				if (!bFromOk || nFrom < 1) nFrom = 1;
				if (!bToOk || nTo < 1) nTo = m_nPages;
				if (nFrom > m_nPages) nFrom = m_nPages;
				if (nTo > m_nPages) nTo = m_nPages;
				if (nFrom > nTo) {
					int nSwap = nFrom;
					nFrom = nTo;
					nTo = nSwap;
				}
				nSelPages = nTo - nFrom + 1;
			}
			const int nPagesLeft = pMi->ai.nTranslationPagesLeft;
			const int nShort = nSelPages - nPagesLeft;
			const int nNeedCredits = (nShort > 0) ? ((nShort + 1) / 2) : 0;
			const int nLeftCredits = pMi->ai.nCopilotSpendable;
			






			const BOOL bEnough = (nNeedCredits <= nLeftCredits);

			CString csSessTip;
			csSessTip.Format(bEnough ? (LPCTSTR)m_csSessTipOkTmpl : (LPCTSTR)m_csSessTipTmpl,
			                 nSelPages, nNeedCredits, nLeftCredits);
			SetDlgItemText(IDC_STATIC_SESSION_TIP, csSessTip);

			CString csPage;
			csPage.Format(L"%d", nSelPages);
			CString csNeed;
			csNeed.Format(L"%d", nNeedCredits);
			CString csLeft;
			csLeft.Format(L"%d", nLeftCredits);
			m_arrKeys.Add(csPage);
			m_arrKeys.Add(csNeed);
			m_arrKeys.Add(csLeft);
			if (!bEnough) {
				m_arrKeys.Add(CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_UPGRADE));
			}
		}
	}
}
BOOL CAmdEdt_TransModeDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUNDSMALL_A);
	m_fontEdit.CreateFont(22, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
	DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);

	CAmdEdt_RegisterMgr Reg;
	CString csSeg = L"TransSession";
	
	m_nLeftSessions = Reg.GetProfileInt(csSeg, L"nLeftSession", 100);

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	
	
	GetDlgItemText(IDC_STATIC_SESSION_TIP, m_csSessTipTmpl);
	GetDlgItemText(IDC_STATIC_SESSION_TIP_OK, m_csSessTipOkTmpl);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	
	CRect rcItemIcon, rcMore, rcModeIcon;
	UINT uIDs[] = { IDC_STATIC_FILEICON,IDC_STATIC_MORE,IDC_STATIC_MODE_ONLY_ICON };
	for (int i = 0; i < sizeof(uIDs) / sizeof(UINT); i++) {
		CRect* pRect = i == 0 ? &rcItemIcon : (i == 1 ? &rcMore : &rcModeIcon);
		GetDlgItem(uIDs[i])->GetWindowRect(pRect);
		ScreenToClient(pRect);
	}
	int ws[] = { rcItemIcon.Width(), rcMore.Width(), 24, rcModeIcon.Width(), rcModeIcon.Width() };
	int hs[] = { rcItemIcon.Width(), rcMore.Height(), 24, rcModeIcon.Height(), rcModeIcon.Height() };
	int nIcons = sizeof(ws) / sizeof(int);
	
	pSkinMgr->LoadPDFPages(m_lsIcons, IDR_PDF_TRANSDOC_DLG_ICONS, -1, -1, ws, nIcons, hs, nIcons);

	GetDlgItemText(IDC_STATIC_TITLE, m_csTitle);
	GetDlgItem(IDC_STATIC_TITLE)->ShowWindow(SW_HIDE);

	GetDlgItem(IDC_STATIC_ONLY_RESULT)->GetWindowRect(&m_rcModeOnlyBound);
	ScreenToClient(&m_rcModeOnlyBound);
	GetDlgItem(IDC_STATIC_CROSS)->GetWindowRect(&m_rcModeTwoBound);
	ScreenToClient(&m_rcModeTwoBound);

	UINT uCtls[] = { IDC_STATIC_FILEITEM,IDC_STATIC_FILEICON,IDC_STATIC_MORE,IDC_STATIC_LANCMBO_AREA,IDC_STATIC_SUBSETAREA,
	IDC_STATIC_ONLY_RESULT,IDC_STATIC_ONLY_INNER,IDC_STATIC_MODE_ONLY_ICON,IDC_STATIC_CROSS,IDC_STATIC_CROSS_INNER };
	for (int i = 0; i < sizeof(uCtls) / sizeof(UINT); i++) {
		GetDlgItem(uCtls[i])->ShowWindow(SW_HIDE);
	}
	UINT uStcs[] = { IDC_STATIC_SEL_LAN,IDC_STATIC_PAGERANGE,IDC_STATIC_OUTPUTMODE,IDC_STATIC_SESSION_TIP,
		IDC_STATIC_SESSION_TIP_OK };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}

	GetDlgItem(IDC_STATIC_LANCMBO_AREA)->GetWindowRect(&m_rcCmbLanTo);
	ScreenToClient(&m_rcCmbLanTo);

	GetDlgItem(IDC_STATIC_SUBSETAREA)->GetWindowRect(&m_rcCmbPageSubset);
	ScreenToClient(&m_rcCmbPageSubset);

	CRect rcEdit;
	GetDlgItem(IDC_EDIT_FROM)->GetWindowRect(&rcEdit);
	ScreenToClient(&rcEdit);
	rcEdit.OffsetRect(2, 0);
	GetDlgItem(IDC_EDIT_FROM)->MoveWindow(&rcEdit);

	CalcFileState();

	UINT uEdts[] = { IDC_EDIT_FROM,IDC_EDIT_TO };
	for (int i = 0; i < sizeof(uEdts) / sizeof(UINT); i++) {
		CRect rc;
		GetDlgItem(uEdts[i])->ShowWindow(SW_HIDE);
		GetDlgItem(uEdts[i])->SetFont(&m_fontEdit);
	}
	SetDlgItemInt(IDC_EDIT_FROM, 1);
	SetDlgItemInt(IDC_EDIT_TO, m_nPages);

	
	CAmdEdt_RadioBtn* rdos1[2] = { &m_rdoOnly,&m_rdoTwo };
	for (int i = 0; i < sizeof(rdos1) / sizeof(CAmdEdt_RadioBtn*); i++) {
		rdos1[i]->SetBgClr(pSkinMgr->m_clrDlgBg);
		rdos1[i]->LoadColorsFromSkinMgr();
	}
	
	for (int i = 0; i < sizeof(rdos1) / sizeof(CAmdEdt_RadioBtn*); i++) {
		for (int j = 0; j < sizeof(rdos1) / sizeof(CAmdEdt_RadioBtn*); j++) {
			if (i == j) continue;
			rdos1[i]->AddSibling(rdos1[j]);
		}
	}
	m_rdoTwo.SetCheck(BST_CHECKED);
	m_iOutputMode = OPEN_MEMDOC_FLAG_TRANSDOC_CROSS;

	
	m_btnOK.SetBgClr(pSkinMgr->m_clrDlgBg);
	m_btnOK.SetColors(pSkinMgr->m_clrDlgBtnOk, pSkinMgr->m_clrDlgBtnOkHov, pSkinMgr->m_clrDlgBtnOkDisable);
	m_btnOK.SetBorderColors(pSkinMgr->m_clrDlgBtnOk, pSkinMgr->m_clrDlgBtnOkHov, pSkinMgr->m_clrDlgBtnOkDisable);
	m_btnOK.SetTextColors(pSkinMgr->m_clrDlgBtnOkText, pSkinMgr->m_clrDlgBtnOkTextHov, pSkinMgr->m_clrDlgBtnOkTextDisable);

	

	LANGID id = CAmdEdt_LanguageMgr::GetCurrrentLanguage();
	if (id == 0) {
		id = LANGUAGE_NAME_ENGLISH;
	}
	m_iLanTo = id;

	return TRUE;
}
BOOL CAmdEdt_TransModeDlg::DestroyWindow()
{
	m_fontEdit.DeleteObject();

	int nBmps = m_lsIcons.GetSize();
	for (int i = 0; i < nBmps; i++) {
		IPDF_DIBitmap* p = m_lsIcons.GetAt(i);
		if (p) {
			p->Release();
		}
	}
	return CDialogEx::DestroyWindow();
}

static void _DrawCombo(CDC* pDC, Gdiplus::Graphics& g,
	IPDF_WindowsDevice* pWinDC, CRect rcBtn, IPDF_DIBitmap* pIcon, IPDF_DIBitmap* pDropBmp,
	Color clr_fill, Color clr_border,
	const CString& csText)
{

	CSkinMgr::DrawRoundRect(g, rcBtn, 6, 1, clr_border, TRUE, clr_fill);
	CRect rcDrop = rcBtn;
	int margin = 10;
	rcDrop.right -= margin;
	int w = pDropBmp ? pDropBmp->GetWidth() : 12;
	rcDrop.left = rcDrop.right - w;
	rcDrop.top = rcBtn.top + (rcBtn.Height() - w) / 2;
	rcDrop.bottom = rcDrop.top + w;
	if (pDropBmp) {
		pWinDC->SetDIBits(pDropBmp, rcDrop.left, rcDrop.top);
	}
	int left = rcBtn.left + margin;
	if (pIcon) {
		int top = rcBtn.top + (rcBtn.Height() - pIcon->GetHeight()) / 2;
		pWinDC->SetDIBits(pIcon, left, top);
		left += pIcon->GetWidth();
	}
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	RectF rf; rf.X = left; rf.Width = rcDrop.left - left; rf.Y = rcBtn.top; rf.Height = rcBtn.Height();
	CSkinMgr::DrawText(g, csText, rf, FALSE, TRUE, TRUE,
		pSkinMgr->m_clrText89, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
}

void CAmdEdt_TransModeDlg::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);

	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(memDC.GetSafeHdc());
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg);

	
	{
		
		int nBtnW = 24;
		int nMargin = 12;
		m_rcCloseBtn = CRect(rcClient.right - nBtnW - nMargin, rcClient.top + nMargin, rcClient.right - nMargin, rcClient.top + nMargin + nBtnW);
		{
			COLORREF clrbg = m_bHoverCloseBtn ? CSkinMgr::Get()->m_clrDlgBtnHov.ToCOLORREF() : CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF();
			CPen pen;
			pen.CreatePen(PS_SOLID, 1, clrbg);
			CPen* pOldPen = memDC.SelectObject(&pen);
			CBrush br;
			br.CreateSolidBrush(clrbg);
			CBrush* pOldBr = (CBrush*)memDC.SelectObject(&br);
			memDC.RoundRect(&m_rcCloseBtn, CPoint(6, 6));

			
			CRect rcInner = m_rcCloseBtn;
			rcInner.DeflateRect(6, 6);
			Gdiplus::Point pt1, pt2, pt3, pt4;
			pt1.X = rcInner.left; pt1.Y = rcInner.top;
			pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
			pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
			pt4.X = rcInner.right; pt4.Y = rcInner.top;

			Pen p2(m_bHoverCloseBtn ? CSkinMgr::Get()->m_clrDlgCloseBtnHov : CSkinMgr::Get()->m_clrDlgCloseBtn, 2);
			g.DrawLine(&p2, pt1, pt2);
			g.DrawLine(&p2, pt3, pt4);

			memDC.SelectObject(pOldPen);
			memDC.SelectObject(pOldBr);
			pen.DeleteObject();
			br.DeleteObject();
		}
	}
	
	{
		int yCenter = m_rcCloseBtn.top + m_rcCloseBtn.Height() / 2;
		CRect rcTitle = rcClient;
		rcTitle.bottom = rcClient.top + yCenter * 2;
		m_rcTitleBar = rcTitle;
		RectF rf; rf.X = rcTitle.left + 12; rf.Width = rcTitle.Width() - 12;
		rf.Y = rcTitle.top; rf.Height = rcTitle.Height();

		CSkinMgr::DrawText(g, m_csTitle, rf, FALSE, FALSE, TRUE,
			pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 14 * 0.75, FontStyleBold);

		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgSep, 1, rcClient.left, rcTitle.bottom, rcClient.right, rcTitle.bottom);

	}
	CRect rcItem;
	
	{
		
		GetDlgItem(IDC_STATIC_FILEITEM)->GetWindowRect(&rcItem);
		ScreenToClient(&rcItem);
		CSkinMgr::DrawRoundRect(g, rcItem, 6, 1, pSkinMgr->m_clrTransDocDlg_FileItemBorder,
			TRUE, pSkinMgr->m_clrTransDocDlg_FileItemBg);

		CRect rcIcon, rcMore, rcFile;
		GetDlgItem(IDC_STATIC_FILEICON)->GetWindowRect(&rcIcon);
		ScreenToClient(&rcIcon);
		GetDlgItem(IDC_STATIC_MORE)->GetWindowRect(&rcMore);
		ScreenToClient(&rcMore);
		rcFile = rcIcon;
		rcFile.left += 12;
		rcFile.right = rcMore.left - 4;

		IPDF_DIBitmap* pBmp = m_lsIcons[ICON_TRANSDOC_FILEICON];
		if (pBmp) {
			int left = rcIcon.left + (rcIcon.Width() - pBmp->GetWidth()) / 2;
			int top = rcIcon.top + (rcIcon.Height() - pBmp->GetHeight()) / 2;
			pWinDC->SetDIBits(pBmp, left, top);
			rcFile.left = left + pBmp->GetWidth() + 12;
		}
		
		pBmp = m_lsIcons[ICON_TRANSDOC_FILEMORE];
		if (pBmp) {
		
		
			if (m_bInMoreBtn) {
				CSkinMgr::DrawRoundRect(g, rcItem, 6, 1, pSkinMgr->m_clrTransDocDlg_FileItemMoreBg_Hov,
					TRUE, pSkinMgr->m_clrTransDocDlg_FileItemMoreBg_Hov);
			}
			pWinDC->SetDIBits(pBmp, rcMore.left, rcMore.top);
			m_rcMoreBtn = rcMore;
			m_rcMoreBtn.InflateRect(2, 2);
		}

		
		int nLineSpace = 4;
		int w1 = 0, h1 = 0, w2 = 0, h2 = 0, w3 = 0, h3 = 0;
		CSkinMgr::MeasureText(g, m_csFileTitle, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold, w1, h1);
		CString csDesc = m_csSize + L"--" + m_csDate;
		CSkinMgr::MeasureText(g, csDesc, pSkinMgr->m_csFontMain, 10 * 0.75f, FontStyleRegular, w2, h2);
		int h = h1 + nLineSpace + h2;
		int top = rcFile.top + (rcFile.Height() - h) / 2;
		int top2 = top + h1 + nLineSpace;
		CSkinMgr::DrawText(g, m_csFileTitle, rcFile.left, top, 
			pSkinMgr->m_clrText89, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold);
		CSkinMgr::DrawText(g, csDesc, rcFile.left, top2,
			pSkinMgr->m_clrText129, pSkinMgr->m_csFontMain, 10 * 0.75f, FontStyleRegular);


	}
	
	{
		CString csLan = _GetLanTitle(m_iLanTo);
		Color clrBg = m_bInCmbLanTo ? pSkinMgr->m_clrTransPaneCmbEngineBgHov : pSkinMgr->m_clrTransPaneCmbEngineBg;
		Color clrBorder = m_bInCmbLanTo ? pSkinMgr->m_clrTransPaneCmbEngineBorderHov : pSkinMgr->m_clrTransPaneCmbEngineBorder;
		_DrawCombo(&memDC, g, pWinDC, m_rcCmbLanTo, m_lsIcons[ICON_TRANSDOC_ICON], pSkinMgr->GetDropArrowBmp(),
			clrBg, clrBorder, csLan);
	}
	
	
	{
		
		{
			Color clrBg = pSkinMgr->m_clrDlgBg;
		
		
			BOOL bSel = m_iOutputMode == OPEN_MEMDOC_FLAG_TRANSDOC_ONLY;
			Color clrInnerBorder = bSel
				? pSkinMgr->m_clrTransDocDlg_ModeInnerBorderSel : pSkinMgr->m_clrTransDocDlg_ModeInnerBorder;
			Color clrInnerBg = bSel
				? pSkinMgr->m_clrTransDocDlg_ModeInnerBgSel : pSkinMgr->m_clrTransDocDlg_ModeInnerBg;
			Color clrBorder = (m_bInModeOnlyBound || bSel)
				? pSkinMgr->m_clrTransDocDlg_ModeBorderSel : pSkinMgr->m_clrTransDocDlg_ModeBorder;

			CSkinMgr::DrawRoundRect(g, m_rcModeOnlyBound, 6, 1, clrBorder, TRUE, clrBg);
			
			
			int xCenter = m_rcModeOnlyBound.left + m_rcModeOnlyBound.Width()/2;
			int yCenter = m_rcModeOnlyBound.top + m_rcModeOnlyBound.Height()/2;
			CRect rcInner;
			GetDlgItem(IDC_STATIC_ONLY_INNER)->GetWindowRect(&rcInner);
			ScreenToClient(&rcInner);
			int dx = 0; int dy = 0;
			dx = xCenter - (rcInner.left + rcInner.Width() / 2);
		
			rcInner.OffsetRect(dx, dy);
			CSkinMgr::DrawRoundRect(g, rcInner, 6, 1, clrInnerBorder, TRUE, clrInnerBg);
			
			xCenter = rcInner.left + rcInner.Width() / 2;
			yCenter = rcInner.top + rcInner.Height() / 2;
			CRect rcIcon;
			GetDlgItem(IDC_STATIC_MODE_ONLY_ICON)->GetWindowRect(&rcIcon);
			ScreenToClient(&rcIcon);
			dx = xCenter - (rcIcon.left + rcIcon.Width() / 2);
			dy = yCenter - (rcIcon.top + rcIcon.Height() / 2);
			rcIcon.OffsetRect(dx, dy);
			IPDF_DIBitmap* pModeBmp = bSel ? m_lsIcons[ICON_TRANSDOC_MODE_ITEM_HOV] : m_lsIcons[ICON_TRANSDOC_MODE_ITEM_N];
			if (pModeBmp) {
				pWinDC->SetDIBits(pModeBmp, rcIcon.left, rcIcon.top);
			}
			
		}

		
		{
			Color clrBg = pSkinMgr->m_clrDlgBg;
			
		
			BOOL bSel = m_iOutputMode == OPEN_MEMDOC_FLAG_TRANSDOC_CROSS;
			Color clrInnerBorder = bSel
				? pSkinMgr->m_clrTransDocDlg_ModeInnerBorderSel : pSkinMgr->m_clrTransDocDlg_ModeInnerBorder;
			Color clrInnerBg = bSel
				? pSkinMgr->m_clrTransDocDlg_ModeInnerBgSel : pSkinMgr->m_clrTransDocDlg_ModeInnerBg;
			Color clrBorder = (m_bInModeTwoBound || bSel)
				? pSkinMgr->m_clrTransDocDlg_ModeBorderSel : pSkinMgr->m_clrTransDocDlg_ModeBorder;

			CSkinMgr::DrawRoundRect(g, m_rcModeTwoBound, 6, 1, clrBorder, TRUE, clrBg);
			
			int xCenter = m_rcModeTwoBound.left + m_rcModeTwoBound.Width() / 2;
			int yCenter = m_rcModeTwoBound.top + m_rcModeTwoBound.Height() / 2;
			CRect rcInner;
			GetDlgItem(IDC_STATIC_CROSS_INNER)->GetWindowRect(&rcInner);
			ScreenToClient(&rcInner);
			int dx = 0; int dy = 0;
			dx = xCenter - (rcInner.left + rcInner.Width() / 2);
		
			rcInner.OffsetRect(dx, dy);
			CSkinMgr::DrawRoundRect(g, rcInner, 6, 1, clrInnerBorder, TRUE, clrInnerBg);
			
			xCenter = rcInner.left + rcInner.Width() / 2;
			yCenter = rcInner.top + rcInner.Height() / 2;
			
			IPDF_DIBitmap* pModeBmp = bSel ? m_lsIcons[ICON_TRANSDOC_MODE_ITEM_HOV] : m_lsIcons[ICON_TRANSDOC_MODE_ITEM_N];
			if (pModeBmp) {
				int nSpace = 10;
				int left = rcInner.left + (rcInner.Width() - (pModeBmp->GetWidth() * 2 + nSpace)) / 2;
				int top = rcInner.top + (rcInner.Height() - pModeBmp->GetHeight()) / 2;
				pWinDC->SetDIBits(pModeBmp, left, top);
				left += pModeBmp->GetWidth() + nSpace;
				pWinDC->SetDIBits(pModeBmp, left, top);
			}
		}
		
	}
	
	{
		CRect rcMid;
		CRect rcRightEdit;
		UINT uEdts[] = { IDC_EDIT_FROM,IDC_EDIT_TO };
		for (int i = 0; i < sizeof(uEdts) / sizeof(UINT); i++) {
			CRect rc;
			GetDlgItem(uEdts[i])->GetWindowRect(&rc);
			ScreenToClient(&rc);
			rc.InflateRect(2, 2);
			rcRightEdit = rc;
			if (uEdts[i] == IDC_EDIT_FROM) {
				m_rcPageFrom = rc;
			}else if (uEdts[i] == IDC_EDIT_TO) {
				m_rcPageTo = rc;
			}
			BOOL bVis = GetDlgItem(uEdts[i])->IsWindowVisible();
			Color clrBorder = bVis ? pSkinMgr->m_clrDlgEditBorder : pSkinMgr->m_clrDlgEditBorderCold;
			Color clrBg = bVis ? pSkinMgr->m_clrDlgEditBg : pSkinMgr->m_clrTransDocDlg_EditBgCold;
			if (bVis) {
				if (uEdts[i] == IDC_EDIT_FROM && m_bInPageFrom) {
					clrBorder = pSkinMgr->m_clrDlgEditBorderHov;
				}
				else if (uEdts[i] == IDC_EDIT_TO && m_bInPageTo) {
					clrBorder = pSkinMgr->m_clrDlgEditBorderHov;
				}
			}
			CSkinMgr::DrawRoundRect(g, rc, 6, 1, clrBorder, !bVis, clrBg);
			if (!bVis) {
				CString cs;
				GetDlgItemText(uEdts[i], cs);
				RectF rf; rf.X = rc.left+4; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
				CSkinMgr::DrawText(g, cs, rf, FALSE, FALSE, TRUE,
					pSkinMgr->m_clrDlgEditTextCold, pSkinMgr->m_csFontMain, 12*0.75f, FontStyleRegular);
			}
			if (rcMid.IsRectEmpty()) {
				rcMid = rc;
			}
			else {
				rcMid = CRect(rcMid.right, rcMid.top, rc.left, rcMid.bottom);
				CString csSep = L"-";
				RectF rf; rf.X = rcMid.left; rf.Width = rcMid.Width(); rf.Y = rcMid.top; rf.Height = rcMid.Height();
				CSkinMgr::DrawText(g, csSep, rf, TRUE, FALSE, TRUE,
					pSkinMgr->m_clrDlgEditText, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleRegular);
			}
		}
		
		{
			CRect rcPages = rcRightEdit;
			rcPages.left = rcRightEdit.right;
			rcPages.right = rcItem.right;
			CString csPages;
			csPages.Format(L"/ %d", m_nPages);
			RectF rf; rf.X = rcPages.left; rf.Width = rcPages.Width(); rf.Y = rcPages.top; rf.Height = rcPages.Height();
			CSkinMgr::DrawText(g, csPages, rf, TRUE, FALSE, TRUE,
				pSkinMgr->m_clrDlgEditText, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleRegular, TRUE);
		}
		


		
		{
			UINT uTitleID = m_iRangeSubset == PAGERANGE_SUBSET_ALLPAGES ? IDS_PRT_PAGERANGE_ALLPAGES : IDS_PRT_PAGERANGE_CUSTOMIZE;
			CString csRang = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uTitleID);
			
			Color clrBg = m_bInCmbPageSubset ? pSkinMgr->m_clrTransPaneCmbEngineBgHov : pSkinMgr->m_clrTransPaneCmbEngineBg;
			Color clrBorder = m_bInCmbPageSubset ? pSkinMgr->m_clrTransPaneCmbEngineBorderHov : pSkinMgr->m_clrTransPaneCmbEngineBorder;
			_DrawCombo(&memDC, g, pWinDC, m_rcCmbPageSubset, NULL, pSkinMgr->GetDropArrowBmp(),
				clrBg, clrBorder, csRang);
		}
	}
	
	UINT uStcs[] = { IDC_STATIC_SEL_LAN,IDC_STATIC_PAGERANGE,IDC_STATIC_OUTPUTMODE,IDC_STATIC_SESSION_TIP };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		
		
		if (IDC_STATIC_SESSION_TIP == uStcs[i] && !m_bHasQuota) {
			continue;
		}
		CString cs;
		GetDlgItemText(uStcs[i], cs);
		CRect rc;
		GetDlgItem(uStcs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		Color clr = (IDC_STATIC_SESSION_TIP == uStcs[i]) ? pSkinMgr->m_clrText129 : pSkinMgr->m_clrText89;
		float font_size = (IDC_STATIC_SESSION_TIP == uStcs[i]) ? (12 * 0.75f) : (14 * 0.75f);
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		if (IDC_STATIC_SESSION_TIP == uStcs[i]) {
			DWORD dwClrs[] = { pSkinMgr->m_clrMainBlue.GetValue(), pSkinMgr->m_clrMainBlue.GetValue(), 
				pSkinMgr->m_clrTransDocDlg_SessionTip_Upgrade.GetValue(),pSkinMgr->m_clrTransDocDlg_SessionTip_Upgrade.GetValue() };
			CRect rc1, rc2, rc3;
			CRect* pRects[] = { &rc1, &rc2, &rc3, &m_rcUpgradeText };
			CSkinMgr::DrawTextWithHilightKey(g, cs, rf, FALSE, clr, m_arrKeys, dwClrs, pRects,
				pSkinMgr->m_csFontMain, font_size, FontStyleRegular);
		}
		else {
			CSkinMgr::DrawText(g, cs, rf, FALSE, FALSE, TRUE,
				clr, pSkinMgr->m_csFontMain, font_size, FontStyleBold);
		}
		
	}

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	pWinDC->Release();
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
void CAmdEdt_TransModeDlg::OnSelFile()
{
	CString csFilter = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PDF_FILTER);
	CFileDialog dlgFile(TRUE, NULL, NULL,
		OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST, csFilter);
	if (IDOK == dlgFile.DoModal()) {
		CString strPath = dlgFile.GetPathName();
		this->SetFile(strPath);
		SetDlgItemInt(IDC_EDIT_FROM, 1);
		SetDlgItemInt(IDC_EDIT_TO, m_nPages);
		CalcFileState();
		Invalidate(FALSE);
	}
}
void CAmdEdt_TransModeDlg::OnSelCurDoc()
{
}
void CAmdEdt_TransModeDlg::OnMoreBtn(CPoint point)
{
	CPoint pt = point;
	ClientToScreen(&pt);

	CAmdEdt_Menu m(this, IDR_MENU_TRANSDOC_MORE);
	m.SetMinWidth(CSkinMgr::Get()->m_nContextMenuMinWidth);
	m.SetSubItemMinWidth(CSkinMgr::Get()->m_nContextSubMenuMinWidth);
	m.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
	

	UINT uCmd = m.TrackPopupMenu(TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RETURNCMD,
		pt.x, pt.y, this);
	if (uCmd > 0) {
		switch (uCmd)
		{
		case ID_TRANSDOCMORE_SELECTFILE:
			OnSelFile();
			break;
		case ID_TRANSDOCMORE_ADDCURRENTDOCUMENT:
			OnSelCurDoc();
			break;
		default:
			break;
		}
	}
	
}
void CAmdEdt_TransModeDlg::OnCmbLaTo()
{
	Color clrBg = CSkinMgr::Get()->m_clrDlgBg;
	CAmdEdt_DropWnd dropwnd(this);
	dropwnd.m_bShowDropWndTop = FALSE;
	CRect rcWin = m_rcCmbLanTo;
	ClientToScreen(&rcWin);
	dropwnd.m_ptShow.x = rcWin.left;
	dropwnd.m_ptShow.y = rcWin.bottom + 1;
	dropwnd.SetMinWidth(m_rcCmbLanTo.Width());
	dropwnd.SetBgClr(clrBg);
	dropwnd.SetItemHeight(40);

	int nLans = _CountLangs();
	for (int i = 1; i < nLans; i++) {
		int iLan = -1;
		UINT uID = 0;
		_GetLang(i, iLan, uID);
		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uID);
		CAmdEdt_DropItem* p = dropwnd.AddItem(cs);
		p->SetColors(CSkinMgr::Get()->m_clrDlgCmbItemN,
			CSkinMgr::Get()->m_clrDlgCmbItemHov, CSkinMgr::Get()->m_clrDlgCmbItemSel);
		p->SetItemData(iLan);
		p->SetTextColors(CSkinMgr::Get()->m_clrDlgCmbItemTextN, CSkinMgr::Get()->m_clrDlgCmbItemTextCold,
			CSkinMgr::Get()->m_clrDlgCmbItemTextHov, CSkinMgr::Get()->m_clrDlgCmbItemTextSel);
		
	}

	if (IDOK == dropwnd.DoModal()) {
		CAmdEdt_DropItem* pSel = dropwnd.GeSelItem();
		if (pSel) {
			int iMode = pSel->GetItemData();
			if (m_iLanTo != iMode) {
				m_iLanTo = iMode;
				InvalidateRect(m_rcCmbLanTo);
			}
		}
	}
}
void CAmdEdt_TransModeDlg::OnCmbPageSubset()
{
	Color clrBg = CSkinMgr::Get()->m_clrDlgBg;
	CAmdEdt_DropWnd dropwnd(this);
	dropwnd.m_bShowDropWndTop = FALSE;
	CRect rcWin = m_rcCmbPageSubset;
	ClientToScreen(&rcWin);
	dropwnd.m_ptShow.x = rcWin.left;
	dropwnd.m_ptShow.y = rcWin.bottom + 1;
	dropwnd.SetMinWidth(m_rcCmbPageSubset.Width());
	dropwnd.SetBgClr(clrBg);
	dropwnd.SetItemHeight(40);

	UINT uStrs[] = { IDS_PRT_PAGERANGE_CUSTOMIZE, IDS_PRT_PAGERANGE_ALLPAGES };
	UINT uModes[] = { PAGERANGE_SUBSET_CUSTOMIZE,PAGERANGE_SUBSET_ALLPAGES };
	for (int i = 0; i < sizeof(uStrs)/sizeof(UINT); i++) {
		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uStrs[i]);
		CAmdEdt_DropItem* p = dropwnd.AddItem(cs);
		p->SetItemData(uModes[i]);

		p->SetColors(CSkinMgr::Get()->m_clrDlgCmbItemN,
			CSkinMgr::Get()->m_clrDlgCmbItemHov, CSkinMgr::Get()->m_clrDlgCmbItemSel);
		
		p->SetTextColors(CSkinMgr::Get()->m_clrDlgCmbItemTextN, CSkinMgr::Get()->m_clrDlgCmbItemTextCold,
			CSkinMgr::Get()->m_clrDlgCmbItemTextHov, CSkinMgr::Get()->m_clrDlgCmbItemTextSel);
		
	}

	if (IDOK == dropwnd.DoModal()) {
		CAmdEdt_DropItem* pSel = dropwnd.GeSelItem();
		if (pSel) {
			int iMode = pSel->GetItemData();
			m_iRangeSubset = iMode;
			BOOL bLastShow = GetDlgItem(IDC_EDIT_FROM)->IsWindowVisible();
			BOOL bShowEdit = iMode == PAGERANGE_SUBSET_CUSTOMIZE;
			GetDlgItem(IDC_EDIT_FROM)->ShowWindow(bShowEdit ? SW_SHOW : SW_HIDE);
			GetDlgItem(IDC_EDIT_TO)->ShowWindow(bShowEdit ? SW_SHOW : SW_HIDE);
			if (m_iRangeSubset == PAGERANGE_SUBSET_ALLPAGES) {
				SetDlgItemInt(IDC_EDIT_FROM, 1);
				SetDlgItemInt(IDC_EDIT_TO, m_nPages);
			}
			if (bLastShow != bShowEdit) {
				CRect rcInv;
				rcInv.UnionRect(m_rcPageFrom, m_rcPageTo);
				InvalidateRect(&rcInv);
			}
			CalcFileState();
			Invalidate(FALSE);
		}
	}
}
void CAmdEdt_TransModeDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLBtnDown = point;
	CRect rcClient;
	GetClientRect(&rcClient);

}
void CAmdEdt_TransModeDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_rcCloseBtn.PtInRect(point) && m_rcCloseBtn.PtInRect(m_ptLBtnDown)) {
		EndDialog(IDCANCEL);
		return;
	}
	if (m_rcMoreBtn.PtInRect(point) && m_rcMoreBtn.PtInRect(m_ptLBtnDown)) {
		OnMoreBtn(point);
		return;
	}
	if (m_rcCmbLanTo.PtInRect(point) && m_rcCmbLanTo.PtInRect(m_ptLBtnDown)) {
		OnCmbLaTo();
		return;
	}
	if (m_rcCmbPageSubset.PtInRect(point) && m_rcCmbPageSubset.PtInRect(m_ptLBtnDown)) {
		OnCmbPageSubset();
		return;
	}

	if (m_rcModeOnlyBound.PtInRect(point) && m_rcModeOnlyBound.PtInRect(m_ptLBtnDown)) {
		OnRdoOnly();
		m_rdoOnly.SetCheck(BST_CHECKED);
		
		return;
	}
	if (m_rcModeTwoBound.PtInRect(point) && m_rcModeTwoBound.PtInRect(m_ptLBtnDown)) {
		OnRdoCross();
		m_rdoTwo.SetCheck(BST_CHECKED);
		return;
	}
	if (m_rcUpgradeText.PtInRect(point) && m_rcUpgradeText.PtInRect(m_ptLBtnDown)) {
		theApp.DoBuyNow();
		return;
	}
	
	CDialogEx::OnLButtonUp(nFlags, point);
}
void CAmdEdt_TransModeDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	if (0 == (CBS_TRACKING & m_uStatus))
	{
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_LEAVE | TME_HOVER;
		tme.dwHoverTime = 1;
		if (_TrackMouseEvent(&tme))
		{
			m_uStatus |= CBS_TRACKING;
		}
		else
		{
			m_uStatus &= (~CBS_TRACKING);
		}
	}
	BOOL bHov = m_bHoverCloseBtn;
	m_bHoverCloseBtn = m_rcCloseBtn.PtInRect(point);
	if (bHov != m_bHoverCloseBtn) {
		InvalidateRect(m_rcCloseBtn);
	}
	bHov = m_bInMoreBtn;
	m_bInMoreBtn = m_rcMoreBtn.PtInRect(point);
	if (bHov != m_bInMoreBtn) {
		InvalidateRect(m_rcMoreBtn);
	}
	bHov = m_bInCmbLanTo;
	m_bInCmbLanTo = m_rcCmbLanTo.PtInRect(point);
	if (bHov != m_bInCmbLanTo) {
		InvalidateRect(m_rcCmbLanTo);
	}
	bHov = m_bInCmbPageSubset;
	m_bInCmbPageSubset = m_rcCmbPageSubset.PtInRect(point);
	if (bHov != m_bInCmbPageSubset) {
		InvalidateRect(m_rcCmbPageSubset);
	}
	bHov = m_bInModeOnlyBound;
	m_bInModeOnlyBound = m_rcModeOnlyBound.PtInRect(point);
	if (bHov != m_bInModeOnlyBound) {
		InvalidateRect(m_rcModeOnlyBound);
	}
	bHov = m_bInModeTwoBound;
	m_bInModeTwoBound = m_rcModeTwoBound.PtInRect(point);
	if (bHov != m_bInModeTwoBound) {
		InvalidateRect(m_rcModeTwoBound);
	}
	bHov = m_bInPageFrom;
	m_bInPageFrom = m_rcPageFrom.PtInRect(point);
	if (bHov != m_bInPageFrom) {
		InvalidateRect(m_rcPageFrom);
	}
	bHov = m_bInPageTo;
	m_bInPageTo = m_rcPageTo.PtInRect(point);
	if (bHov != m_bInPageTo) {
		InvalidateRect(m_rcPageTo);
	}
	if(m_rcUpgradeText.PtInRect(point)){
		::SetCursor(::LoadCursor(NULL, IDC_HAND));
	}
	else {
		::SetCursor(::LoadCursor(NULL, IDC_ARROW));
	}
	CDialogEx::OnMouseMove(nFlags, point);
}
LRESULT CAmdEdt_TransModeDlg::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);

	return 0;
}
LRESULT CAmdEdt_TransModeDlg::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;

	return 0;
}

void CAmdEdt_TransModeDlg::OnRButtonDown(UINT nFlags, CPoint point)
{
	CRect rcClient;
	GetClientRect(&rcClient);

	if (!rcClient.PtInRect(point)) {
		if (GetCapture() == this) {
			ReleaseCapture();
		}
		EndDialog(IDCANCEL);
		return;
	}
}
void CAmdEdt_TransModeDlg::OnRButtonUp(UINT nFlags, CPoint point)
{

}

BOOL CAmdEdt_TransModeDlg::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

