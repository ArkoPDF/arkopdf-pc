#include "pch.h"
#include "sign_place_dlg.h"
#include "afxdialogex.h"
#include "../Utilities.h"
#include "../Amd_Language.h"
#include "../AmindPDF.h"
#include "../SkinMgr/SkinMgr.h"
#include "../dlg_widgets.h"

IMPLEMENT_DYNAMIC(CPlaceSignDlg, CDialogEx)


CPlaceSignDlg::CPlaceSignDlg(CWnd* pParent)
	: CDialogEx(CPlaceSignDlg::IDD, pParent)
{
	m_iSelBtn = -1;
	m_iHovering = -1;

	m_nTitleHeight = 42;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	m_bClickCloseBtn = FALSE;
	m_bHoverCloseBtn = FALSE;
}

CPlaceSignDlg::~CPlaceSignDlg()
{
}


void CPlaceSignDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);



	DDX_Control(pDX, IDC_BUTTON_CLEAR, m_btnClear);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);


}









BOOL CPlaceSignDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	CRect rcArea;
	GetDlgItem(IDC_STATIC_AREA)->GetWindowRect(rcArea);
	GetDlgItem(IDC_STATIC_AREA)->ShowWindow(SW_HIDE);
	ScreenToClient(rcArea);

	m_wndDraw.Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 0);
	m_wndDraw.MoveWindow(&rcArea);
	m_wndDraw.SetCurrentObjType(OBJ_FREEHAND);
	m_wndDraw.ShowWindow(SW_HIDE);

	m_wndImg.Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 0);
	m_wndImg.MoveWindow(&rcArea);
	m_wndImg.ShowWindow(SW_HIDE);

	m_edtInput.Create( WS_CHILD | WS_VISIBLE
		 | ES_AUTOHSCROLL | ES_CENTER,  
		
		rcArea, this, 0);    
	float xScale = 1.f; float yScale = 1.f;
	theApp.GetCurDPIScale(xScale, yScale);
	float scale = min(xScale, yScale);
	int acp = GetACP();

		CString csFamily = L"Segoe Script";
		LOGFONT logFont;
		memset(&logFont, 0, sizeof(logFont));
		logFont.lfCharSet = 0;
		memset(logFont.lfFaceName, 0, sizeof(logFont.lfFaceName));
		memcpy(logFont.lfFaceName, (void*)(LPCWSTR)csFamily, csFamily.GetLength() * sizeof(wchar_t));
		logFont.lfHeight = 96 * scale + 0.5f;
		logFont.lfWeight = FW_BLACK;
		m_fontType.CreateFontIndirect(&logFont);
		m_edtInput.SetFont(&m_fontType);
	
		m_edtInput.SetSel(0, 1);
		m_edtInput.SetFocus();
		m_edtInput.ShowCaret();
		
	
		


	m_edtInput.ShowWindow(SW_SHOW);
	m_iSelBtn = 0;

	CheckDlgButton(IDC_BUTTON_TYPE, BST_CHECKED);

	UINT IDs[3] = { IDC_BUTTON_TYPE,IDC_BUTTON_DRAW,IDC_BUTTON_IMG};
	CRect* btns[3] = { &m_rcTypeBtn, &m_rcDrawBtn, &m_rcImageBtn };
	int nBtns = sizeof(btns) / sizeof(CRect*);
	for (int i = 0; i < nBtns; i++) {
		CRect rc;
		GetDlgItem(IDs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		*btns[i] = rc;

		GetDlgItem(IDs[i])->ShowWindow(SW_HIDE);
	}


	pSkinMgr->SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);
	
	m_btnClear.SetColors(pSkinMgr->m_clrDlgBtnOk.ToCOLORREF());

	if (m_Rgn.GetSafeHandle()) {
		m_Rgn.DeleteObject();
	}
	CRect rc;
	GetWindowRect(&rc); 
	rc -= rc.TopLeft();
	m_Rgn.CreateRoundRectRgn(rc.left, rc.top, rc.right, rc.bottom, 8, 8); 
	SetWindowRgn(m_Rgn, TRUE); 

	return FALSE;
}
void CPlaceSignDlg::OnPaint()
{
	CPaintDC dc(this);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	CRect rcClient;
	GetClientRect(rcClient);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), pSkinMgr->m_clrDlgBg.ToCOLORREF());
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	

	
	UINT IDs[3] = { IDC_BUTTON_TYPE,IDC_BUTTON_DRAW,IDC_BUTTON_IMG };
	CRect* btns[3] = { &m_rcTypeBtn, &m_rcDrawBtn, &m_rcImageBtn };
	int nBtns = sizeof(btns) / sizeof(CRect*);
	for (int i = 0; i < nBtns; i++) {
		
		const bool bSel = (m_iSelBtn == i);
		const bool bHover = (m_iHovering == i);
		Color clrBorder = (bSel || bHover) ? pSkinMgr->m_clrDlgBtnOk : pSkinMgr->m_clrDlgBlockBorder;
		Color clrFill = bSel ? pSkinMgr->m_clrDlgTabBtnBgN : pSkinMgr->m_clrDlgBg;
		CSkinMgr::DrawRoundRect(g, *btns[i], 6, 1, clrBorder, TRUE, clrFill);
		CString csTitle;
		GetDlgItem(IDs[i])->GetWindowText(csTitle);
		RectF rf;
		rf.X = btns[i]->left; rf.Y = btns[i]->top; rf.Width = btns[i]->Width();
		rf.Height = btns[i]->Height();
		Color clrText = bSel ? pSkinMgr->m_clrDlgBtnOk : pSkinMgr->m_clrText61;
		CSkinMgr::DrawText(g, csTitle, rf, TRUE, FALSE, TRUE, clrText, pSkinMgr->m_csFontMain, 12 * 0.75f, FontStyleRegular);
	}
	CRect rcArea;
	GetDlgItem(IDC_STATIC_AREA)->GetWindowRect(rcArea);
	ScreenToClient(rcArea);
	rcArea.InflateRect(2, 2);
	
	CSkinMgr::DrawRoundRect(g, rcArea, 6, 1, pSkinMgr->m_clrDlgBlockBorder, TRUE, Color(255, 255, 255, 255));


	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}
static void _GetTypedImg(CEdit& edt, CImage& img, CFont& font) {
	CRect rcClient;
	edt.GetClientRect(rcClient);
	CString csText;
	edt.GetWindowText(csText);

	CDC* pDC = edt.GetDC();
	CFont* pFont = pDC->SelectObject(&font);
	CRect rcText;
	pDC->DrawText(csText, rcText, DT_CALCRECT);
	pDC->SelectObject(pFont);

	img.Create(rcText.Width(), rcText.Height(), 24);
	CDC DC;
	DC.CreateCompatibleDC(pDC);
	DC.SelectObject(img);
	int x = rcClient.Width() / 2 - rcText.Width() / 2;
	DC.BitBlt(0, 0, rcText.Width(), rcText.Height(), pDC, x, 0, SRCCOPY);

	edt.ReleaseDC(pDC);
}

void CPlaceSignDlg::OnOK()
{
	wchar_t tempPath[255];
	DWORD dwSize = 255;
	GetTempPath(dwSize, tempPath);
	CString csImgPath = tempPath;
	csImgPath += L"tmp_amd_placesign.jpg";
	if (m_wndDraw.IsWindowVisible()) {
		int n = m_wndDraw.m_image.Save(csImgPath);
		if (E_FAIL == n) {
			return;
		}
	}
	else if (m_edtInput.IsWindowVisible())
	{
		CImage img;
		_GetTypedImg(m_edtInput, img, m_fontType);
		int n = img.Save(csImgPath);
		img.Destroy();
		if (E_FAIL == n) {
			return;
		}
	}
	else if (m_wndImg.IsWindowVisible()) {
		int n = m_wndImg.m_image.Save(csImgPath);
		if (E_FAIL == n) {
			return;
		}
	}
	




	
	IPDF_Document* pPDFDoc = PDSDK_NewDocument();
	if (pPDFDoc) {
		IPDF_Signer* pSigner = PDSDK_CreateSigner();
		if (pSigner) {
			pSigner->CreateSignature(csImgPath, pPDFDoc);

			
			CString csSign;
			GetCurDataSignFile(csSign);
			DWORD flag = PDF_CREATE_NO_ORIGINAL;

			BOOL bCanceled = FALSE;
			IPDF_Creator* pCreator = PDSDK_NewCreator();
			if (pCreator) {
				pCreator->Init(pPDFDoc, flag);
				pCreator->Create(csSign, NULL, NULL);
				pCreator->Release();

				m_csCurSign = csSign;
			}

			
		}
		PDSDK_ReleaseDocument(pPDFDoc);
	}
	
	CDialogEx::OnOK();
}

void CPlaceSignDlg::OnCancel()
{

	CDialogEx::OnCancel();
}

BEGIN_MESSAGE_MAP(CPlaceSignDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_DESTROY()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()

	ON_WM_NCLBUTTONDOWN()
	ON_WM_NCLBUTTONUP()
	ON_WM_NCRBUTTONUP()
	ON_WM_NCRBUTTONDOWN()
	ON_WM_NCMOUSEMOVE()
	ON_WM_NCMOUSEHOVER()
	ON_WM_NCMOUSELEAVE()
	ON_WM_NCLBUTTONDBLCLK()
	ON_WM_NCCREATE()
	ON_WM_NCPAINT()
	ON_WM_NCCALCSIZE()
	ON_WM_NCACTIVATE()
	ON_WM_NCHITTEST()
	ON_BN_CLICKED(IDC_BUTTON_CLEAR, OnClear)
	ON_BN_CLICKED(IDC_BUTTON_TYPE, OnBtnType)
	ON_BN_CLICKED(IDC_BUTTON_DRAW, OnBtnDraw)
	ON_BN_CLICKED(IDC_BUTTON_IMG, OnBtnImg)

END_MESSAGE_MAP()

HBRUSH CPlaceSignDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_EDIT) {
		CSkinMgr* p = CSkinMgr::Get();
		pDC->SetTextColor(p->m_clrDlgEditText.ToCOLORREF());
		pDC->SetBkColor(p->m_clrDlgEditBg.ToCOLORREF());
		return p->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	}
	return CSkinMgr::Get()->ApplyDlgField(pDC, pWnd->IsWindowEnabled());
	
}

void CPlaceSignDlg::InitTitleBar()
{
	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}

void CPlaceSignDlg::OnDestroy()
{
	m_wndDraw.DestroyWindow();
	m_edtInput.DestroyWindow(); 
	m_wndImg.DestroyWindow();
	m_fontType.DeleteObject();
	if (m_Rgn.GetSafeHandle()) {
		m_Rgn.DeleteObject();
	}
	CDialogEx::OnDestroy();
}
void CPlaceSignDlg::OnClear()
{
	m_csCurSign = L"";
	if (m_wndDraw.IsWindowVisible()) {
		m_wndDraw.m_image.Destroy();
		m_wndDraw.Invalidate();
	}
	else if(m_edtInput.IsWindowVisible()){
		m_edtInput.SetWindowText(L"");
	}
	else if (m_wndImg.IsWindowVisible()) {
		m_wndImg.m_image.Destroy();
		m_wndImg.Invalidate();
	}
	
}
void CPlaceSignDlg::OnBtnType()
{
	m_wndDraw.ShowWindow(SW_HIDE);
	m_edtInput.ShowWindow(SW_SHOW);
	m_wndImg.ShowWindow(SW_HIDE);
	m_edtInput.SetFocus();



}
void CPlaceSignDlg::OnBtnDraw()
{
	m_wndDraw.ShowWindow(SW_SHOW);
	m_wndDraw.SetFocus();
	m_edtInput.ShowWindow(SW_HIDE);
	m_wndImg.ShowWindow(SW_HIDE);




}
void CPlaceSignDlg::OnBtnImg()
{
	m_wndDraw.ShowWindow(SW_HIDE);
	m_edtInput.ShowWindow(SW_HIDE);
	m_wndImg.ShowWindow(SW_SHOW);
	m_wndImg.SetFocus();





	CString csFilter = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ADDIMAGE_FILTER);
	CFileDialog dlg(TRUE, L"jpg", NULL, OFN_ENABLESIZING | OFN_HIDEREADONLY, csFilter);

	if (IDOK == dlg.DoModal()){
		CString csFile = dlg.GetPathName();
		m_wndImg.SetImage(csFile);
	}
}

void CPlaceSignDlg::GetCurDataSignFolder(CString& csPath)
{
	TCHAR sAppDataPath[MAX_PATH];
	if (SHGetSpecialFolderPath(NULL, sAppDataPath, CSIDL_APPDATA, TRUE) == FALSE) {
		return;
	}
	TCHAR tchProfileFile[MAX_PATH] = { 0 };
	_stprintf(tchProfileFile, _T("%s\\%s"), sAppDataPath, L"ArkoPDF\\PlaceSign");
	int res = SHCreateDirectory(NULL, tchProfileFile);
	BOOL bContinue = (ERROR_SUCCESS == res || ERROR_FILE_EXISTS == res || ERROR_ALREADY_EXISTS == res);
	if (!bContinue) {
		return;
	}
	csPath = tchProfileFile;
	









}
void CPlaceSignDlg::GetCurDataSignFile(CString& csFile)
{
	CString csFolder;
	GetCurDataSignFolder(csFolder);
	CString csFind = csFolder;
	csFind += L"\\";
	csFind += L"*.pdf";
	CStringArray arrSigners;
	int iFile = 0;
	CFileFind finder;
	BOOL bFind = finder.FindFile(csFind);
	while (bFind) {
		bFind = finder.FindNextFile();
		if (finder.IsDots())
			continue;
		if (finder.IsDirectory()) {
			continue;
		}
		else{
			CString csTitle = finder.GetFileTitle();
			if (csTitle.GetLength() == 1) {
				arrSigners.Add(csTitle);
				int n = _wtoi(csTitle);
				iFile = max(iFile, n);
			}
			
		}
	}

	
	int nFiles = arrSigners.GetSize();
	for (int i = nFiles-1; i >= 0; i--) {
		CString csTitle = arrSigners.GetAt(i);
		int n = _wtoi(csTitle)+1;
		CString cs;
		cs.Format(L"%d.pdf", n);
		CString csNew = csFolder;
		csNew += L"\\";
		csNew += cs;

		CString csOld = csFolder;
		csOld += L"\\";
		csOld += csTitle;
		csOld += L".pdf";
		CFile::Rename(csOld, csNew);
		if (n > 5) {
			CFile::Remove(csNew);
		}
	}

	CString cs;
	cs.Format(L"%d.pdf", 1);
	csFile = csFolder;
	csFile += L"\\";
	csFile += cs;
}

void CPlaceSignDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bClickCloseBtn = m_rcCloseBtn.PtInRect(point);

	int iSel = m_iSelBtn;
	CRect* btns[3] = { &m_rcTypeBtn, &m_rcDrawBtn, &m_rcImageBtn };
	int nBtns = sizeof(btns) / sizeof(CRect*);
	for (int i = 0; i < nBtns; i++) {
		if (btns[i]->PtInRect(point)) {
			iSel = i;
			break;
		}
	}
	if (iSel != m_iSelBtn) {
		CRect rcOld = *btns[m_iSelBtn];
		m_iSelBtn = iSel;
		CRect rcSel = *btns[m_iSelBtn];
		CRect rcInv;
		rcInv.UnionRect(rcOld, rcSel);
		InvalidateRect(rcInv);
		if (m_iSelBtn == 0) {
			OnBtnType();
		}
		else if (m_iSelBtn == 1) {
			OnBtnDraw();
		}
		else if (2 == m_iSelBtn) {
			OnBtnImg();
		}
	}

	CDialogEx::OnLButtonDown(nFlags, point);
}
void CPlaceSignDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonUp(nFlags, point);
	if (m_bClickCloseBtn && m_rcCloseBtn.PtInRect(point)) {
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
		return;
	}

}
void CPlaceSignDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	if (!m_bHoverCloseBtn) {
		if (m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = TRUE;
			InvalidateRect(&m_rcCloseBtn);
		}
	}
	else {
		if (!m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = FALSE;
			InvalidateRect(&m_rcCloseBtn);
		}
	}
	int iHov = -1;
	CRect* btns[3] = { &m_rcTypeBtn, &m_rcDrawBtn, &m_rcImageBtn };
	int nBtns = sizeof(btns) / sizeof(CRect*);
	for (int i = 0; i < nBtns; i++) {
		if (btns[i]->PtInRect(point)) {
			iHov = i;
			break;
		}
	}
	if (iHov >= 0) {
		if (iHov != m_iSelBtn && iHov != m_iHovering) {
			CRect rcOld = *btns[m_iHovering == -1 ? iHov : m_iHovering];
			m_iHovering = iHov;
			CRect rcInv;
			rcInv.UnionRect(rcOld, *btns[m_iHovering]);
			InvalidateRect(rcInv);
		}
	}
	else {
		if (m_iHovering >= 0) {
			CRect rcInv = *btns[m_iHovering];
			m_iHovering = -1;
		
		
			InvalidateRect(rcInv);
		}
		
	}

	CDialogEx::OnMouseMove(nFlags, point);
}

void CPlaceSignDlg::OnNcPaint()
{
	
	CWindowDC dc(this);
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	CDC MemDC;
	
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	rcWindow.OffsetRect(-rcWindow.left, -rcWindow.top);


	CRect rcClient;
	GetClientRect(&rcClient);

	
	rcClient.OffsetRect(m_nFrameWidth, m_nTitleHeight);
	dc.ExcludeClipRect(rcClient.left, rcClient.top,
		rcClient.right, rcClient.bottom);


	MemDC.CreateCompatibleDC(&dc);

	CBitmap bmp;
	bmp.CreateCompatibleBitmap(&dc, rcWindow.Width(), rcWindow.Height());
	CBitmap* pOldBmp = MemDC.SelectObject(&bmp);
	MemDC.SetBkMode(TRANSPARENT);


	Gdiplus::Graphics graphics(MemDC.GetSafeHdc());
	graphics.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(MemDC.GetSafeHdc());


	RectF destRect;
	SolidBrush br_bg(pSkinMgr->m_clrDlgTitleBarBg);

	destRect.X = 0;
	destRect.Y = 0;
	destRect.Width = rcWindow.Width();
	destRect.Height = rcWindow.Height();
	graphics.FillRectangle(&br_bg, destRect);




	
	{
		CRect rcText(rcWindow.left + 32, rcWindow.top, rcWindow.right, rcWindow.top + m_nTitleHeight);
		RectF rf;
		rf.X = rcText.left;
		rf.Y = rcText.top;
		rf.Width = rcText.Width();
		rf.Height = rcText.Height();
		CString csTitle;
		GetWindowText(csTitle);
		CSkinMgr::DrawText(graphics, csTitle, rf, FALSE, FALSE, TRUE, pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain,
			12 * 0.75f, FontStyleBold);

		Gdiplus::Pen pen(pSkinMgr->m_clrDlgTitleSep, 2);
		
		pen.SetStartCap(Gdiplus::LineCapRound); 
		pen.SetEndCap(Gdiplus::LineCapRound);   
		graphics.DrawLine(&pen, 0, rcText.bottom-1, rcText.right, rcText.bottom-1);
	}
	
	{
		CSkinMgr::DrawRoundRect(graphics, rcWindow, 6, 1,
			pSkinMgr->m_clrDlgBlockBorder, FALSE, pSkinMgr->m_clrDlgBlockBorder);
	}
	
	{
		int nMargin = 12;
		int nBtnSize = 28;
		m_rcCloseBtn = CRect(rcWindow.right - nMargin - nBtnSize, rcWindow.top + 12, rcWindow.right - nMargin, rcWindow.top + 40);
		Color clrbg = m_bHoverCloseBtn ? pSkinMgr->m_clrTitleBarBtnHovering : pSkinMgr->m_clrDlgBg;
		CSkinMgr::DrawRoundRect(graphics, m_rcCloseBtn, 6, 1, clrbg, TRUE, clrbg);

		
		CRect rcInner = m_rcCloseBtn;
		rcInner.DeflateRect(8, 8);
		Point pt1, pt2, pt3, pt4;
		pt1.X = rcInner.left; pt1.Y = rcInner.top;
		pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
		pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
		pt4.X = rcInner.right; pt4.Y = rcInner.top;

		Pen p2(m_bHoverCloseBtn ? pSkinMgr->m_clrDlgCloseBtnHov : pSkinMgr->m_clrDlgCloseBtn, 2);
		graphics.DrawLine(&p2, pt1, pt2);
		graphics.DrawLine(&p2, pt3, pt4);

	}
	










	dc.BitBlt(0, 0, rcWindow.Width(), rcWindow.Height(), &MemDC, 0, 0, SRCCOPY);

	pWinDC->Release();
	dc.SelectClipRgn(NULL);
	if (pOldBmp) {
		MemDC.SelectObject(pOldBmp);
	}
	bmp.DeleteObject();
	MemDC.DeleteDC();

}

void CPlaceSignDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}

}
LRESULT CPlaceSignDlg::OnNcHitTest(CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	if (m_rcCloseBtn.PtInRect(pt)) {
		return HTCLOSE;
	}

	return CDialogEx::OnNcHitTest(point);
}



BOOL CPlaceSignDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CPlaceSignDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}

void CPlaceSignDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;



	if (nHitTest >= HTLEFT && nHitTest <= HTBOTTOMRIGHT || nHitTest == HTCAPTION) {
		m_bNcLBtnDown = TRUE;
		CDialogEx::OnNcLButtonDown(nHitTest, point);
		return;
	}
	
}

void CPlaceSignDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	if (m_rcCloseBtn.PtInRect(pt)) {
		m_bNcLBtnDown = FALSE;
		SendMessage(WM_SYSCOMMAND, SC_CLOSE, 0);
	}
	m_bNcLBtnDown = FALSE;
	CDialogEx::OnNcLButtonUp(nHitTest, point);


}
void CPlaceSignDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CPlaceSignDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CPlaceSignDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
{
	if (!m_bNCTracking) {
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_NONCLIENT | TME_HOVER | TME_LEAVE;
		tme.dwHoverTime = 1;
		m_bNCTracking = _TrackMouseEvent(&tme);
	}

	if (nHitTest >= HTLEFT && nHitTest <= HTBOTTOMRIGHT ||
		nHitTest == HTCAPTION) {
		CDialogEx::OnNcMouseMove(nHitTest, point);

	}

	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	point.x -= rcWindow.left;
	point.y -= rcWindow.top;
	if (!m_bHoverCloseBtn) {
		if (m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = TRUE;
			OnNcPaint();
		}
	}
	else {
		if (!m_rcCloseBtn.PtInRect(point)) {
			m_bHoverCloseBtn = FALSE;
			OnNcPaint();
		}
	}


	if (m_bNcLBtnDown)
		OnNcPaint();
}

void CPlaceSignDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CPlaceSignDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CPlaceSignDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CPlaceSignDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	if (nType == SIZE_MAXIMIZED ||
		nType == SIZE_RESTORED) {
		OnNcPaint();
	}
}


LRESULT CPlaceSignDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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

BOOL CPlaceSignDlg::PreTranslateMessage(MSG* pMsg)
{
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}

	return CDialogEx::PreTranslateMessage(pMsg);
}

LRESULT CPlaceSignDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == 0x125) {
		OnNcPaint();
	}

	if (message == 0x00AE ||
		message == 0x00AF)
	{
		OnNcPaint();
		return 0;
	}

	return CDialogEx::WindowProc(message, wParam, lParam);
}