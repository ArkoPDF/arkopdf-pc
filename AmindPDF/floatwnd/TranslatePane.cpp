#include "pch.h"
#include "arkopdf/Provider.h"
#include "TranslatePane.h"
#include "../resource.h"
#include "../Amd_Language.h"

#include "../titlebar/mainfrm_titlebtns.h"
#include "../Translator.h"
#include "../AmindPDF.h"
#include "../ui_style.h"
#include "../annots/module_annots.h"
#include "../annots/annot_undo.h"
#include "../editcontent/editcontent_undo.h"
#include "../AmdEdt_Widgets.h"
#include "../SkinMgr/SkinMgr.h"


static void _SetClipBoardText(const CString& csText)
{
	BOOL bOpened = ::OpenClipboard(NULL);
	if (!bOpened) {
		return;
	}
	::EmptyClipboard();
	
	if (!csText.IsEmpty())
	{
		DWORD dwBytes = csText.GetLength() * 2 + 32;
		HGLOBAL hMem;
		hMem = ::GlobalAlloc(0, dwBytes);
		wchar_t* pMem = (wchar_t*)::GlobalLock(hMem);

		if (pMem == NULL) {

			
			
			return;
		}
		memset(pMem, 0, dwBytes);
		wcscpy_s(pMem, csText.GetLength() + 1, (LPCWSTR)csText);

		::GlobalUnlock(hMem);
		::SetClipboardData(CF_UNICODETEXT, hMem);
	}
	::CloseClipboard();
}
CPDFTransPane::CPDFTransPane(CWnd* pParent) : CDialogEx(IDD, pParent) 
{
	m_hBg = NULL;
	m_pTool = NULL;
	m_pPageView = NULL;
	m_iInsertText = -1;


	m_bHoverCloseBtn = FALSE;
	m_bInCmbLanTo = FALSE;
	m_bInLeftCopyBtn = FALSE;
	m_bInRightCopyBtn = FALSE;
	m_bInResultEdit = FALSE;
	m_bInNoteBtn = FALSE;
	m_bInHilightBtn = FALSE;
	
	m_bInCopyBtn = FALSE;
	
	m_iEngine =  ENGINE_TRANS_AI; 

	m_iLanTo = -1;






	m_pThread = NULL;
	m_nAngle = 0;

	m_pSrcEdit = NULL;
	m_pRsltEdit = NULL;
	m_pPromptWnd = NULL;
}
CPDFTransPane::~CPDFTransPane()
{
	if (m_pSrcEdit) {
		delete m_pSrcEdit;
	}
	if (m_pRsltEdit) {
		delete m_pRsltEdit;
	}
	if (m_pPromptWnd) {
		delete m_pPromptWnd;
	}
}

BEGIN_MESSAGE_MAP(CPDFTransPane, CDialogEx)

	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()

	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	ON_WM_MOVE()
	ON_WM_MOVING()
	ON_WM_TIMER()
	ON_WM_MOUSEWHEEL()

END_MESSAGE_MAP()
LRESULT CPDFTransPane::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
BOOL CPDFTransPane::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN) {
		CPoint pt;
		GetCursorPos(&pt);
		CPoint ptClient = pt;
		ScreenToClient(&ptClient);
		if (m_rcTitleBar.PtInRect(ptClient) 
			&& !m_rcCloseBtn.PtInRect(ptClient)
			&& !m_rcCmbLanTo.PtInRect(ptClient)) {
			PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(pt.x, pt.y));
		}

	}
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}
HBRUSH CPDFTransPane::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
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
void CPDFTransPane::OnOK()
{
	CDialogEx::OnOK();
}
void CPDFTransPane::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}
static void _SplitParaTextByReturn(const CString& cs, CStringArray& arrParas) {
	int nPos = cs.ReverseFind(L'\n');
	if (-1 == nPos) {
		arrParas.Add(cs);
		return;
	}
	CString csTemp = cs;
	int iLast = csTemp.GetLength();
	while (nPos > 0) {
		CString csSub = csTemp.Right(iLast - nPos - 1);
		arrParas.InsertAt(0, csSub);
		iLast = nPos;
		csTemp = csTemp.Left(nPos);
		nPos = csTemp.ReverseFind(L'\n');
	}
	if (iLast > 0) {
		CString csSub = csTemp.Left(iLast);
		arrParas.InsertAt(0, csSub);
	}
}
void CPDFTransPane::GetOrgSource(CString& cs, BOOL bUseLineFeed) {
	CString csSep = L"[R_T_N]";
	if (bUseLineFeed) {
		csSep = L"\r\n";
	}
	int nParas = m_arrSrcParas.GetSize();
	for (int i = 0; i < nParas; i++) {
		cs += m_arrSrcParas[i];
		if (i < nParas - 1) {
			cs += csSep;
		}
	}
	
}
void CPDFTransPane::StopJob() 
{ 
	if (m_pThread) {
		TerminateThread(m_pThread->m_hThread, 0);
		m_pThread = NULL;
	}
}
void CPDFTransPane::DoAI(int nType)
{
	m_iInsertText = -1;

	CString csTotal;
	GetOrgSource(csTotal);
	if (csTotal.IsEmpty()) {
		return;
	}


	OpenProcessWnd();



	m_csResult = L"";
	if (m_pRsltEdit) {
		m_pRsltEdit->SetString(m_csResult);
	}
	CString csResult;
	ITranslateService* pTrans = (theApp.GetProvider() != NULL) ? theApp.GetProvider()->Translate() : NULL;
	if (pTrans == NULL) { CloseProcessWnd(); return; }
	if (pTrans->DoTranslate(m_iEngine, 0, m_iLanTo, csTotal, csResult, nType)) {
		CString csSplit = L"[R_T_N]";
		m_csResult = csResult;
		m_csResult.Replace(csSplit, L"\r\n");
		
		SetTimer(TIMER_AI_PANE_TRANS_INSERTTEXT, 30, NULL);
	}
	else {

	}
	CloseProcessWnd();


}
void CPDFTransPane::DoTranslate()
{
	DoAI(0);
}

void CPDFTransPane::DoExplain()
{
	DoAI(3);
}
void CPDFTransPane::DoSummary()
{
	DoAI(4);
}

















































void CPDFTransPane::OpenProcessWnd()
{


	if (m_rcProg.IsRectEmpty()) {
		int w = 40;
		int x = m_rcResultEdit.left + (m_rcResultEdit.Width() - w) / 2;
		int y = m_rcResultEdit.top + (m_rcResultEdit.Height() - w) / 2;
		m_rcProg = CRect(x - w / 2, y - w / 2, x + w / 2, y + w / 2);
	}
	SetTimer(TIMER_AI_PANE_TRANS_PRG, 0, NULL);
}
void CPDFTransPane::CloseProcessWnd()
{
	m_rcProg.SetRectEmpty();
	KillTimer(TIMER_AI_PANE_TRANS_PRG);
}
static UINT _DoJobThreadProc(LPVOID param) {
	CPDFTransPane* pDlg = (CPDFTransPane*)param;
	int iMode = AI_MODE_TRANSLATE;
	if (iMode == AI_MODE_TRANSLATE) {
		pDlg->DoTranslate();
	}
	else if (iMode == AI_MODE_EXPLAIN) {
		pDlg->DoExplain();
	}
	else if (iMode == AI_MODE_SUMMARY) {
		pDlg->DoSummary();
	}
	return 0L;
}
void CPDFTransPane::LoadTexts()
{
	m_arrSrcParas.RemoveAll();
	IPDF_PageText* pPageText = m_pPageView->GetPageText();
	if (pPageText) {
		IPDF_LogicalStructAnalyser* pAnalyser = m_pPageView->GetLogicalStructAnalyser();
		if (pAnalyser) {
			int iStart = -1;
			int iEnd = -1;
			m_pPageView->GetSelText(iStart, iEnd);
			CString csTemp = pPageText->GetSelectedChars(iStart, iEnd);
			if (iStart != -1 && iEnd != -1 && iEnd != iStart) {
				PDSDK_FloatPoint pt_start_top;
				pt_start_top.x = pt_start_top.y = -1;
				PDSDK_FloatPoint pt_start_bottom;
				pt_start_bottom.x = pt_start_bottom.y = -1;
				pPageText->GetCaretPos(iStart, &pt_start_top, &pt_start_bottom);

				PDSDK_FloatPoint pt_end_top;
				pt_end_top.x = pt_end_top.y = -1;
				PDSDK_FloatPoint pt_end_bottom;
				pt_end_bottom.x = pt_end_bottom.y = -1;
				pPageText->GetCaretPos(iEnd, &pt_end_top, &pt_end_bottom);

				BOOL bParaStart = FALSE;
				int nParas = pAnalyser->GetParagraphCount();
				for (int i = 0; i < nParas; i++) {
					IPDF_Paragraph* pPara = pAnalyser->GetParagraph(i);
					if (pPara) {
						
						PDSDK_FloatBox box;
						pPara->GetBBox(&box);
						PDSDK_FloatRect rcBox(box.left_bottom_x, box.left_bottom_y, box.right_top_x, box.right_top_y);
						rcBox.Normalize();
						int iCaretStart = -1; int iCaretEnd = -1;
						BOOL bInStart = FALSE;
						PDSDK_FloatPoint ptStart;
						ptStart.x = pt_start_top.x;
						ptStart.y = pt_start_top.y - (pt_start_top.y - pt_start_bottom.y) / 2.f;
						if (rcBox.IsPointIn(ptStart.x, ptStart.y)) {
							bInStart = TRUE;
							if (!bParaStart) {
								bParaStart = TRUE;
							}
							iCaretStart = pPara->GetCaretAt(&ptStart);

						}
						BOOL bInEnd = FALSE;
						PDSDK_FloatPoint ptEnd;
						ptEnd.x = pt_end_top.x;
						ptEnd.y = pt_end_top.y - (pt_end_top.y - pt_end_bottom.y) / 2.f;
						if (rcBox.IsPointIn(ptEnd.x, ptEnd.y)) {
							bInEnd = TRUE;
							iCaretEnd = pPara->GetCaretAt(&ptEnd);

						}
						BOOL bBreak = FALSE;
						CString csSel;
						if (bInStart&&bInEnd) {
							csSel = pPara->GetText(iCaretStart, iCaretEnd);
							bBreak = TRUE;
						}
						else if (bInStart) {
							int iSelEnd = pPara->CountCarets() - 1;
							csSel = pPara->GetText(iCaretStart, iSelEnd);
						}
						else if (bInEnd) {
							if (bParaStart) {
								if (iCaretEnd > 0) {
									csSel = pPara->GetText(0, iCaretEnd);
								}

								bBreak = TRUE;
							}

						}
						else {
							if (bParaStart) {
								int iSelEnd = pPara->CountCarets() - 1;
								if (iSelEnd > 0) {
									csSel = pPara->GetText(0, iSelEnd);
								}
							}
						}
						if (!csSel.IsEmpty()) {
							CStringArray arrP;
							_SplitParaTextByReturn(csSel, arrP);
							m_arrSrcParas.Append(arrP);
						}
						if (bBreak) {
							break;
						}
					}
				}
			}

		}
	}
	
	if (m_arrSrcParas.IsEmpty()) {
		int iStart = -1;
		int iEnd = -1;
		m_pPageView->GetSelText(iStart, iEnd);
		if (iStart != -1 && iEnd != -1 && iEnd != iStart) {
			CString csText = pPageText->GetSelectedChars(iStart, iEnd);
			if (!csText.IsEmpty()) {
				m_arrSrcParas.Add(csText);
			}
		}
	}
}
BOOL CPDFTransPane::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUNDSMALL_A);
	
	
	

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	
	int ws[] = { 20, 26, 26, 18, 14 };
	int nIcons = sizeof(ws) / sizeof(int);
	
	pSkinMgr->LoadPDFPages(m_lsIcons, IDR_PDF_TRANS_PANE_ICONS, -1, -1, ws, nIcons, ws, nIcons);

	GetDlgItemText(IDC_STATIC_TITLE, m_csTitle);
	
	UINT uIDs[6] = { IDC_STATIC_LANTOCOMBO,IDC_STATIC_NOTE,IDC_STATIC_HILIGHT,IDC_STATIC_COPY,
	IDC_STATIC_ORGAREA,IDC_STATIC_DESTAREA };
	CRect* Rects[6] = { &m_rcCmbLanTo, &m_rcNoteBtn, &m_rcHilightBtn, &m_rcCopyBtn,
		&m_rcSourcEdit, &m_rcResultEdit };
	int n = sizeof(Rects) / sizeof(CRect*);
	for (int i = 0; i < n; i++) {
		CRect rc;
		GetDlgItem(uIDs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		(*Rects[i]) = rc;

		GetDlgItem(uIDs[i])->ShowWindow(SW_HIDE);
	}
	GetDlgItem(IDC_STATIC_TITLE)->ShowWindow(SW_HIDE);;
	GetDlgItem(IDC_STATIC_ORGTEXT)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_DESTTEXT)->ShowWindow(SW_HIDE);
	
	
	UINT uIDs2[] = { IDC_STATIC_ORGAREA,IDC_STATIC_DESTAREA };
	for (int i = 0; i < sizeof(uIDs2) / sizeof(UINT); i++) {
		CRect * p = i == 0 ? &m_rcSourcEdit : &m_rcResultEdit;
		GetDlgItem(uIDs2[i])->GetWindowRect(p);
		ScreenToClient(p);
	}
	

	LANGID id = CAmdEdt_LanguageMgr::GetCurrrentLanguage();
	if (id == 0) {
		id = LANGUAGE_NAME_ENGLISH;
	}
	m_iLanTo = id;

	m_pSrcEdit = new CNoWindowTextBox();
	m_pSrcEdit->SetPos(m_rcSourcEdit.left, m_rcSourcEdit.top, m_rcSourcEdit.Width(), m_rcSourcEdit.Height());
	LoadTexts();
	CString csTotal;
	GetOrgSource(csTotal, TRUE);
	if (!csTotal.IsEmpty()) {
		m_pSrcEdit->SetString(csTotal);
	}

	m_pRsltEdit = new CNoWindowTextBox();
	m_pRsltEdit->SetPos(m_rcResultEdit.left, m_rcResultEdit.top, m_rcResultEdit.Width(), m_rcResultEdit.Height());
	
	if (m_pPageView) {
		StartJob(m_pPageView);
	}
	
	
	return TRUE;
}
void CPDFTransPane::StartJob(iAmdEdt_PageView* pPageView) {
	m_pPageView = pPageView;

	m_pThread = ::AfxBeginThread(_DoJobThreadProc, this);
}
BOOL CPDFTransPane::DestroyWindow()
{
	int nBmps = m_lsIcons.GetSize();
	for (int i = 0; i < nBmps; i++) {
		IPDF_DIBitmap* p = m_lsIcons.GetAt(i);
		if (p) {
			p->Release();
		}
	}
	StopJob();
	CloseProcessWnd();
	return CDialogEx::DestroyWindow();
}

static void _DrawCmnBtn(CDC* pDC, IPDF_WindowsDevice* pWinDC, Gdiplus::Graphics& g, 
	CRect rcBtn, IPDF_DIBitmap* pIcon, const CString& csTitle, Color clrBorder, Color clrBg, Color clrText, BOOL bHov){

	CSkinMgr::DrawRoundRect(g, rcBtn, 6, 1, clrBorder, TRUE, clrBg);

	int nSpace = 8;
	int wBtn = pIcon ? (pIcon->GetWidth()+ nSpace) : 0;
	int w = 0, h = 0;
	CSkinMgr::MeasureText(g, csTitle, CSkinMgr::Get()->m_csFontMain, 12 * 0.75f, FontStyleRegular, w, h);
	wBtn += w;
	int left = rcBtn.left + (rcBtn.Width() - wBtn) / 2;
	if (pIcon) {
		int top = rcBtn.top + (rcBtn.Height() - pIcon->GetHeight()) / 2;
		pWinDC->SetDIBits(pIcon, left, top);
		left += pIcon->GetWidth();
		left += nSpace;
	}
	RectF rf;
	rf.X = left; rf.Width = rcBtn.Width() - (left - rcBtn.left); rf.Y = rcBtn.top; rf.Height = rcBtn.Height();
	CSkinMgr::DrawText(g, csTitle, rf, FALSE, TRUE, TRUE,
		clrText, CSkinMgr::Get()->m_csFontMain, 12 * 0.75f, FontStyleRegular);
}
static void _DrawCombo(CDC* pDC, Gdiplus::Graphics& g,
	IPDF_WindowsDevice* pWinDC, CRect rcBtn, IPDF_DIBitmap* pIcon,IPDF_DIBitmap* pDropBmp,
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
static CString _GetModeText(int nMode) {
	CString cs;
	if (nMode == AI_MODE_TRANSLATE) {
		cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TRANSLATION);
	}
	else if (nMode == AI_MODE_EXPLAIN) {
		cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_EXPLAIN);
	}
	else if (nMode == AI_MODE_SUMMARY) {
		cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_SUMMARY);
	}
	return cs;
}

void CPDFTransPane::OnPaint()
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
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), CLR_DLG_BG);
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
		m_rcTitleBar = rcClient;
		m_rcTitleBar.bottom = rcClient.top + yCenter * 2;
		
		int w = 0, h = 0;
		CSkinMgr::MeasureText(g, m_csTitle, pSkinMgr->m_csFontMain, 14 * 0.75, FontStyleBold, w, h);
		CRect rcTitle;
		GetDlgItem(IDC_STATIC_TITLE)->GetWindowRect(&rcTitle);
		ScreenToClient(&rcTitle);

		int left = rcTitle.left;
		{
			CRect rcDot(0, 0, 6, 6);
			int dy = rcTitle.top + (rcTitle.Height() - rcDot.Height()) / 2;
			rcDot.OffsetRect(left, dy);
			Gdiplus::Rect r; r.X = rcDot.left; r.Width = rcDot.Width(); r.Y = rcDot.top; r.Height = rcDot.Height();
			Gdiplus::SolidBrush br(pSkinMgr->m_clrTransPaneTitleDot);
			g.FillEllipse(&br, r);
			left += rcDot.Width();
			left += 4;
		}
		
		Gdiplus::RectF rf; rf.X = left; rf.Width = w;
		rf.Y = rcTitle.top; rf.Height = rcTitle.Height();

		CSkinMgr::DrawText(g, m_csTitle, rf, FALSE, FALSE, TRUE,
			pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold);
		left += w;
		left += 14;
		int dx = left - m_rcCmbLanTo.left;
		m_rcCmbLanTo.OffsetRect(dx, 0);
		CString csLan = _GetLanTitle(m_iLanTo);
		Color clrBg = m_bInCmbLanTo ? pSkinMgr->m_clrTransPaneCmbEngineBgHov : pSkinMgr->m_clrTransPaneCmbEngineBg;
		Color clrBorder = m_bInCmbLanTo ? pSkinMgr->m_clrTransPaneCmbEngineBorderHov : pSkinMgr->m_clrTransPaneCmbEngineBorder;
		_DrawCombo(&memDC, g, pWinDC, m_rcCmbLanTo, m_lsIcons[ICON_TRANSPANE_ICON],pSkinMgr->GetDropArrowBmp(),
			clrBg, clrBorder, csLan);

		
		{
			CRect rcL, rcR;
			UINT uIDs[] = { IDC_STATIC_ORGAREA,IDC_STATIC_DESTAREA };
			for (int i = 0; i < sizeof(uIDs) / sizeof(UINT); i++) {
				CRect * p = i == 0 ? &rcL : &rcR;
				GetDlgItem(uIDs[i])->GetWindowRect(p);
				ScreenToClient(p);
			}
			int s = (rcR.left - rcL.right) / 2;
			int mid = rcL.right + s;
			CRect rcLeft = rcL;
			rcLeft.left = 0;
			rcLeft.right = mid;
			rcLeft.top = m_rcTitleBar.bottom;
			
			CSkinMgr::DrawRoundRect(g, rcLeft, 2, 1,
				pSkinMgr->m_clrTransPaneAreaBorder, TRUE, pSkinMgr->m_clrTransPaneSrcAreaBg);

			

			CRect rcRight = rcR;
			rcRight.left = mid;
			rcRight.right = rcClient.right;
			rcRight.top = m_rcTitleBar.bottom;
			CSkinMgr::DrawRoundRect(g, rcRight, 2, 1,
				pSkinMgr->m_clrTransPaneAreaBorder, TRUE, pSkinMgr->m_clrTransPaneResultAreaBg);

			
			{
				CRect rcTL, rcTR;
				CString csL, csR;
				UINT uIDs[] = { IDC_STATIC_ORGTEXT,IDC_STATIC_DESTTEXT };
				for (int i = 0; i < sizeof(uIDs) / sizeof(UINT); i++) {
					CRect * p = i == 0 ? &rcTL : &rcTR;
					GetDlgItem(uIDs[i])->GetWindowRect(p);
					ScreenToClient(p);
					CString* pStr = i == 0 ? &csL : &csR;
					GetDlgItemText(uIDs[i], *pStr);
				}
				int dx = rcTR.left - mid;
				

				int nSpace = 10;
				int nFlagW = 4;

				int w = 0; h = 0;
				CRect rcFlagL = rcTL;
				CSkinMgr::MeasureText(g, csL, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold, w, h);
				rcFlagL.top = rcTL.top + (rcTL.Height() - h) / 2;
				rcFlagL.bottom = rcFlagL.top + h;
				rcFlagL.right = rcFlagL.left + nFlagW;
				rcFlagL.DeflateRect(0, 3);
				CSkinMgr::DrawCircleRect_V(g, rcFlagL, 1, pSkinMgr->m_clrMainBlue, TRUE, pSkinMgr->m_clrMainBlue);
				int left = rcFlagL.right + nSpace;
				RectF rf; rf.X = left; rf.Width = rcTL.Width(); rf.Y = rcTL.top; rf.Height = rcTL.Height();
				CSkinMgr::DrawText(g, csL, rf, FALSE, FALSE, TRUE,
					pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold);
				
				if (m_lsIcons[ICON_TRANSPANE_COPY]) {
					IPDF_DIBitmap* pBmp = m_lsIcons[ICON_TRANSPANE_COPY];
					m_rcLeftCopyBtn.right = m_rcSourcEdit.right;
					m_rcLeftCopyBtn.left = m_rcLeftCopyBtn.right - pBmp->GetWidth();
					m_rcLeftCopyBtn.top = rcTL.top + (rcTL.Height() - pBmp->GetHeight()) / 2;
					m_rcLeftCopyBtn.bottom = m_rcLeftCopyBtn.top + pBmp->GetHeight();
					Color clrBg = m_bInLeftCopyBtn ? pSkinMgr->m_clrDlgBtnHov : pSkinMgr->m_clrTransPaneSrcAreaBg;
					CSkinMgr::DrawRoundRect(g, m_rcLeftCopyBtn, 6, 1, clrBg, TRUE, clrBg);
					pWinDC->SetDIBits(pBmp, m_rcLeftCopyBtn.left, m_rcLeftCopyBtn.top);
				}


				CRect rcFlagR = rcTR;
				CSkinMgr::MeasureText(g, csR, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold, w, h);
				rcFlagR.top = rcTR.top + (rcTR.Height() - h) / 2;
				rcFlagR.bottom = rcFlagR.top + h;
				rcFlagR.right = rcFlagR.left + nFlagW;
				rcFlagR.DeflateRect(0, 3);
				CSkinMgr::DrawCircleRect_V(g, rcFlagR, 1, pSkinMgr->m_clrMainBlue, TRUE, pSkinMgr->m_clrMainBlue);
				left = rcFlagR.right + nSpace;
				rf.X = left; rf.Width = rcTR.Width(); rf.Y = rcTR.top; rf.Height = rcTR.Height();
				CSkinMgr::DrawText(g, csR, rf, FALSE, FALSE, TRUE,
					pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold);
				
				if (m_lsIcons[ICON_TRANSPANE_COPY]) {
					IPDF_DIBitmap* pBmp = m_lsIcons[ICON_TRANSPANE_COPY];
					m_rcRightCopyBtn.right = m_rcResultEdit.right;
					m_rcRightCopyBtn.left = m_rcRightCopyBtn.right - pBmp->GetWidth();
					m_rcRightCopyBtn.top = rcTL.top + (rcTL.Height() - pBmp->GetHeight()) / 2;
					m_rcRightCopyBtn.bottom = m_rcRightCopyBtn.top + pBmp->GetHeight();
					Color clrBg = m_bInRightCopyBtn ? pSkinMgr->m_clrDlgBtnHov : pSkinMgr->m_clrTransPaneResultAreaBg;
					CSkinMgr::DrawRoundRect(g, m_rcRightCopyBtn, 6, 1, clrBg, TRUE, clrBg);
					pWinDC->SetDIBits(pBmp, m_rcRightCopyBtn.left, m_rcRightCopyBtn.top);
				}
			}
			
			
		}

		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgSep, 1, rcClient.left, m_rcTitleBar.bottom, rcClient.right, m_rcTitleBar.bottom);

	}
	
	{
		if (m_pSrcEdit) {
			m_pSrcEdit->Draw(memDC.GetSafeHdc());
		}
		if (m_pRsltEdit) {
			m_pRsltEdit->Draw(memDC.GetSafeHdc());
		}
	}

	
	{
	UINT uIDs[] = { IDC_STATIC_NOTE , IDC_STATIC_HILIGHT , IDC_STATIC_COPY };
	BOOL bIns[] = { m_bInNoteBtn, m_bInHilightBtn, m_bInCopyBtn };
	int icons[] = { ICON_TRANSPANE_NOTE,ICON_PROMPT_HILIGHT,ICON_TRANSPANE_COPY_WHITE };
	CRect* rects[] = { &m_rcNoteBtn, &m_rcHilightBtn, &m_rcCopyBtn };
	for (int i = 0; i < sizeof(uIDs) / sizeof(UINT); i++) {
		CString cs;
		GetDlgItemText(uIDs[i], cs);
		BOOL bHov = bIns[i];
		Color clrBorder = bHov ? pSkinMgr->m_clrTransPaneBtnBgHov : pSkinMgr->m_clrTransPaneBtnBg;
		Color clrBg = bHov ? pSkinMgr->m_clrTransPaneBtnBgHov : pSkinMgr->m_clrTransPaneBtnBg;
		Color clrText = pSkinMgr->m_clrText89;
		if (uIDs[i] == IDC_STATIC_COPY) {
			clrBorder = bHov ? pSkinMgr->m_clrTransPaneToolBtnN : pSkinMgr->m_clrTransPaneToolBtnHov;
			clrBg = bHov ? pSkinMgr->m_clrTransPaneToolBtnN : pSkinMgr->m_clrTransPaneToolBtnHov;
			clrText = pSkinMgr->m_clrWhiter;
		}
		_DrawCmnBtn(&memDC, pWinDC, g, *rects[i], m_lsIcons[icons[i]],
			cs, clrBorder, clrBg, clrText, bHov);
	}
	

	}
	
	if (!m_rcProg.IsRectEmpty()) {
		CRect rc = m_rcProg;
		PointF center;
		center.X = rc.left + rc.Width() / 2;
		center.Y = rc.top + rc.Height() / 2;
		int nRadius = rc.Width() / 2;
		
		Pen penGray(pSkinMgr->m_clrAiUploadDlgProgBg, 2);
		g.DrawEllipse(&penGray,
			center.X - nRadius,
			center.Y - nRadius,
			nRadius * 2.0f,
			nRadius * 2.0f);

		
		Pen penDark(pSkinMgr->m_clrAiUploadDlgProgHilight, 2);
		g.DrawArc(&penDark,
			center.X - nRadius,
			center.Y - nRadius,
			nRadius * 2.0f,
			nRadius * 2.0f,
			(float)m_nAngle,
			180.0f);   
	}


	

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	pWinDC->Release();
	memBmp.DeleteObject();
	memDC.DeleteDC();
}


void CPDFTransPane::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptLBtnDown = point;
	CRect rcClient;
	GetClientRect(&rcClient);

	if (!rcClient.PtInRect(point)) {
		if (GetCapture() == this) {
			ReleaseCapture();
		}
		EndDialog(IDCANCEL);
		return;
	}

	if (m_pSrcEdit) {
		if (m_rcSourcEdit.PtInRect(point)) {
			CString csSel = m_pSrcEdit->GetSelectedText();
			if (!csSel.IsEmpty()) {
				m_pSrcEdit->ClearSelection();
				InvalidateRect(m_rcSourcEdit);
			}

			m_pSrcEdit->OnLButtonDown(nFlags, point);
			
		}
	}else if (m_pRsltEdit) {
		if (m_rcResultEdit.PtInRect(point)) {
			CString csSel = m_pRsltEdit->GetSelectedText();
			if (!csSel.IsEmpty()) {
				m_pRsltEdit->ClearSelection();
				InvalidateRect(m_rcResultEdit);
			}

			m_pRsltEdit->OnLButtonUp(nFlags, point);
		}
	}

}
void CPDFTransPane::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_rcCloseBtn.PtInRect(point) && m_rcCloseBtn.PtInRect(m_ptLBtnDown)) {
		EndDialog(IDCANCEL);
		return;
	}
	if (m_rcCmbLanTo.PtInRect(point) && m_rcCmbLanTo.PtInRect(m_ptLBtnDown)) {
		OnClickLanToBtn();
		return;
	}
	if (m_pSrcEdit) {
		if (m_rcSourcEdit.PtInRect(point)) {
			m_pSrcEdit->OnLButtonUp(nFlags, point);
			return;
		}
	}
	if (m_pRsltEdit) {
		if (m_rcResultEdit.PtInRect(point)) {
			m_pRsltEdit->OnLButtonUp(nFlags, point);
			return;
		}
	}
	if (m_rcLeftCopyBtn.PtInRect(point) && m_rcLeftCopyBtn.PtInRect(m_ptLBtnDown)) {
		
		CString csTotal;
		int n = m_arrSrcParas.GetSize();
		for (int i = 0; i < n; i++) {
			CString cs = m_arrSrcParas.GetAt(i);
			csTotal += cs;
		}
		_SetClipBoardText(csTotal);
		ShowCopiedTip();
		
		return;
	}
	if (m_rcRightCopyBtn.PtInRect(point) && m_rcRightCopyBtn.PtInRect(m_ptLBtnDown)) {
		OnClickCopyBtn();
		return;
	}
	if (m_rcCopyBtn.PtInRect(point) && m_rcCopyBtn.PtInRect(m_ptLBtnDown)) {
		OnClickCopyBtn();
		return;
	}
	if (m_rcNoteBtn.PtInRect(point) && m_rcNoteBtn.PtInRect(m_ptLBtnDown)) {
		OnClickNoteBtn();
		return;
	}
	if (m_rcHilightBtn.PtInRect(point) && m_rcHilightBtn.PtInRect(m_ptLBtnDown)) {
		OnClickHilightBtn();
		return;
	}
	CDialogEx::OnLButtonUp(nFlags, point);
}
void CPDFTransPane::ShowCopiedTip()
{
	if (!m_pPromptWnd) {
		CRect rcClient;
		GetClientRect(&rcClient);
		int xCenter = rcClient.left + rcClient.Width() / 2;
		int yCenter = rcClient.top + rcClient.Height() / 2;
		int w = 360, h = 40;
		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_COPIED_TIP);
		m_pPromptWnd = new CAlphaPromptWnd(cs);
		m_pPromptWnd->Create(NULL, NULL, WS_CHILD | WS_CLIPCHILDREN, 
			CRect(xCenter - w / 2, yCenter - h / 2, xCenter + w / 2, yCenter + h / 2), this, 0);
	}
	m_pPromptWnd->Show(500);
}
BOOL CPDFTransPane::PtInBtns(CPoint pt)
{
	
	return FALSE;
}
BOOL CPDFTransPane::ProcessBtnStates(CRect rcBtn, BOOL& bInBtn, BOOL bEnable, CPoint point)
{
	
	return FALSE;
}
void CPDFTransPane::OnMouseMove(UINT nFlags, CPoint point)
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
	if (m_rcTitleBar.PtInRect(point)) {
		if (GetCapture() == this) {
			ReleaseCapture();
		}
	}
	else {
		if (GetCapture() != this) {
			SetCapture();
		}
	}
	BOOL bHov = m_bHoverCloseBtn;
	m_bHoverCloseBtn = m_rcCloseBtn.PtInRect(point);
	if (bHov != m_bHoverCloseBtn) {
		InvalidateRect(m_rcCloseBtn);
	}
	bHov = m_bInCmbLanTo;
	m_bInCmbLanTo = m_rcCmbLanTo.PtInRect(point);
	if (bHov != m_bInCmbLanTo) {
		InvalidateRect(m_rcCmbLanTo);
	}
	bHov = m_bInLeftCopyBtn;
	m_bInLeftCopyBtn = m_rcLeftCopyBtn.PtInRect(point);
	if (bHov != m_bInLeftCopyBtn) {
		InvalidateRect(m_rcLeftCopyBtn);
	}
	bHov = m_bInRightCopyBtn;
	m_bInRightCopyBtn = m_rcRightCopyBtn.PtInRect(point);
	if (bHov != m_bInRightCopyBtn) {
		InvalidateRect(m_rcRightCopyBtn);
	}

	bHov = m_bInCopyBtn;
	m_bInCopyBtn = m_rcCopyBtn.PtInRect(point);
	if (bHov != m_bInCopyBtn) {
		InvalidateRect(m_rcCopyBtn);
	}
	bHov = m_bInNoteBtn;
	m_bInNoteBtn = m_rcNoteBtn.PtInRect(point);
	if (bHov != m_bInNoteBtn) {
		InvalidateRect(m_rcNoteBtn);
	}
	bHov = m_bInHilightBtn;
	m_bInHilightBtn = m_rcHilightBtn.PtInRect(point);
	if (bHov != m_bInHilightBtn) {
		InvalidateRect(m_rcHilightBtn);
	}
	if (m_pSrcEdit) {
		if (m_rcSourcEdit.PtInRect(point)) {
			m_pSrcEdit->OnMouseMove(nFlags, point);
			if ((nFlags & MK_LBUTTON)) {
				CString csSel = m_pSrcEdit->GetSelectedText();
				if (!csSel.IsEmpty()) {
					InvalidateRect(m_rcSourcEdit);
				}
				
			}
			return;
		}
	}
	if (m_pRsltEdit) {
		if (m_rcResultEdit.PtInRect(point)) {
			m_pRsltEdit->OnMouseMove(nFlags, point);
			if ((nFlags & MK_LBUTTON)) {
				CString csSel = m_pRsltEdit->GetSelectedText();
				if (!csSel.IsEmpty()) {
					InvalidateRect(m_rcResultEdit);
				}

			}
			return;
		}
	}
	CDialogEx::OnMouseMove(nFlags, point);
}
LRESULT CPDFTransPane::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);

	return 0;
}
LRESULT CPDFTransPane::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;

	return 0;
}

void CPDFTransPane::OnRButtonDown(UINT nFlags, CPoint point)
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
void CPDFTransPane::OnRButtonUp(UINT nFlags, CPoint point)
{

}

BOOL CPDFTransPane::OnEraseBkgnd(CDC* pDC) 
{
	return TRUE;
}
BOOL CPDFTransPane::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	CPoint ptClient = pt;
	ScreenToClient(&ptClient);
	if (m_rcSourcEdit.PtInRect(ptClient)) {
		if (m_pSrcEdit) {
			m_pSrcEdit->OnMouseWheel(nFlags, zDelta, ptClient);
			InvalidateRect(m_rcSourcEdit);
			return TRUE;
		}
	}
	return CDialogEx::OnMouseWheel(nFlags, zDelta, pt);
}
void CPDFTransPane::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == TIMER_AI_PANE_TRANS_INSERTTEXT) {
		
		int nLen = m_csResult.GetLength();
		if (nLen > 0) {
			if (nLen <= 10) {
				m_iInsertText = -1;
				m_pRsltEdit->SetString(m_csResult);
				KillTimer(TIMER_AI_PANE_TRANS_INSERTTEXT);
			
				InvalidateRect(m_rcResultEdit);
			}
			else {
				++m_iInsertText;
				if (m_iInsertText >= nLen) {
					
					KillTimer(TIMER_AI_PANE_TRANS_INSERTTEXT);
					m_iInsertText = -1;
				
					InvalidateRect(m_rcResultEdit);
				}
				else {
					CString cs = m_csResult.Mid(m_iInsertText, 1);
					m_pRsltEdit->AppendText(cs);
					InvalidateRect(m_rcResultEdit);
				}
			}
		}
		else {
			KillTimer(TIMER_AI_PANE_TRANS_INSERTTEXT);
		
		
		}
	}
	else if (TIMER_AI_PANE_TRANS_PRG == nIDEvent) {
		if (!m_csResult.IsEmpty()) {
			KillTimer(TIMER_AI_PANE_TRANS_PRG);
			m_rcProg.SetRectEmpty();
		}
		if (!m_rcProg.IsRectEmpty()) {
			m_nAngle+=10;
			if (m_nAngle >= 360)
				m_nAngle = 0;
			CRect rc = m_rcProg;
			rc.InflateRect(4, 4);
			InvalidateRect(rc);
		}
		
	}
	
	CDialogEx::OnTimer(nIDEvent);
}

void CPDFTransPane::DoModeChanged(int iMode)
{
	





}
void CPDFTransPane::DoEnginChanged(int iEng)
{
	







}
void CPDFTransPane::DoLanToChanged(int iLang)
{
	if (m_iLanTo == iLang) {
		return;
	}
	m_iLanTo = iLang;

	if (m_pRsltEdit) {
		m_pRsltEdit->SetString(L"");
		InvalidateRect(m_rcResultEdit);
	}

	this->StopJob();
	StartJob(m_pPageView);
}

void CPDFTransPane::OnClickLanToBtn()
{
	
	KillTimer(TIMER_AI_PANE_TRANS_INSERTTEXT);
	KillTimer(TIMER_AI_PANE_TRANS_PRG);
	m_rcProg.SetRectEmpty();
	

	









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
			
				InvalidateRect(m_rcCmbLanTo);
				DoLanToChanged(iMode);
			}

		}
	}
}
static int _CalcEditHeight(CDC* pDC, const CStringArray& arr, int width) {
	int n = arr.GetSize();
	CString cs;
	for (int i = 0; i < n; i++) {
		cs += arr.GetAt(i);
		if (i < n - 1) {
			cs += L"\r\n"; 
		}
	}
	CRect rcCalc;
	rcCalc.right = width;
	pDC->DrawText(cs, &rcCalc, DT_CALCRECT | DT_LEFT | DT_WORDBREAK);
	return rcCalc.Height();
}

static void _FitCharBoxsToLineBox(IPDF_PageText* pPageText,
	int iStart, int iEnd, CTypedPtrArray<CPtrArray, PDSDK_FloatRect*>& arrLineBoxs) {
	int nCharBox = pPageText->CountSelectedCharBox(iStart, iEnd);
	PDSDK_FloatRect  rcLine;
	BOOL bNewLine = FALSE;
	BOOL bAddTo = FALSE;
	for (int i = 0; i < nCharBox; i++) {
		PDSDK_FloatRect rc;
		pPageText->GetSelectedCharBox(i, &rc);
		if (i == 0) {
			rcLine = rc;
		}
		else {

			float rcCenterY = rc.top + rc.Height() / 2;
			float rcLineY = rcLine.top + rcLine.Height() / 2;
			BOOL bNewLine = rcCenterY < rcLine.bottom || rc.left < (rcLine.right - 2.f);
			if (bNewLine) {
				PDSDK_FloatRect* pNew = new PDSDK_FloatRect(rcLine.left, rcLine.bottom, rcLine.right, rcLine.top);

				int iInsertAt = -1;
				int nLines = arrLineBoxs.GetSize();
				for (int j = nLines - 1; j >= 0; j--) {
					PDSDK_FloatRect* pOld = arrLineBoxs[j];
					if (pNew->bottom >= pOld->bottom) {
						iInsertAt = j;
						break;
					}
				}
				if (iInsertAt == -1) {
					arrLineBoxs.Add(pNew);
				}
				else {
					arrLineBoxs.InsertAt(iInsertAt, pNew);
				}

				rcLine = rc;
			}
			else {
				PDSDK_FloatRect rcUnion = rcLine;
				rcUnion.left = min(rcLine.left, rc.left);
				rcUnion.right = max(rcLine.right, rc.right);
				rcUnion.top = max(rcLine.top, rc.top);
				rcUnion.bottom = min(rcLine.bottom, rc.bottom);
				rcLine = rcUnion;

			}
		}
		if (i == nCharBox - 1) {
			PDSDK_FloatRect* pNew = new PDSDK_FloatRect(rcLine.left, rcLine.bottom, rcLine.right, rcLine.top);

			int iInsertAt = -1;
			int nLines = arrLineBoxs.GetSize();
			for (int j = nLines - 1; j >= 0; j--) {
				PDSDK_FloatRect* pOld = arrLineBoxs[j];
				if (pNew->bottom >= pOld->bottom) {
					iInsertAt = j;
					break;
				}
			}
			if (iInsertAt == -1) {
				arrLineBoxs.Add(pNew);
			}
			else {
				arrLineBoxs.InsertAt(iInsertAt, pNew);
			}


		}
	}
}
static IPDF_Annot* _AddCommentAnnotBySelText(iAmdEdt_PageView* pPageView, const CString& csContents, int nAnnotType)
{
	IPDF_PageText* pPageText = pPageView->GetPageText();
	if (NULL == pPageText) {
		return NULL;
	}
	if (!pPageText->IsParsed()) {
		pPageText->ParseText();
	}

	CRect rcInv;
	IPDF_AnnotList* pAnnots = pPageView->GetAnnotList();
	if (pAnnots) {
		IPDF_Annot* pAnnot = pAnnots->AddAnnot(nAnnotType);
		if (pAnnot) {
			
			CStringA csDate = Annot_GenerateDateString();
			pAnnot->SetFlags(ANNOT_FLAG_PRINT);
			CAmdEdt_AnnotSetting* pSetting = CAmdEdt_AnnotsModule::GetSettingMgr()->GetSetting(nAnnotType);

			pAnnot->SetColor(pSetting->m_clrBorder);
			pAnnot->SetBorderWidth(pSetting->m_nBorderWidth);
			pAnnot->SetBorderStyle(pSetting->m_nBorderEffect);
			pAnnot->SetOpacity(pSetting->m_fOpacity);
			pAnnot->SetAuthor(pSetting->m_csAuthor);
			pAnnot->SetSubject(pSetting->m_csSubject);
			CStringA csName = Annot_GenerateName();
			pAnnot->SetAnnotName(csName);
			pAnnot->SetDate(csDate, 0);
			pAnnot->SetDate(csDate, 1);
			pAnnot->SetContents(csContents, FALSE);
			int iStart = -1; int iEnd = -1;
			pPageView->GetSelText(iStart, iEnd);
			if (iStart >= 0 && iEnd >= 0) {
				CTypedPtrArray<CPtrArray, PDSDK_FloatRect*> arrLineBoxs;
				_FitCharBoxsToLineBox(pPageText, iStart, iEnd, arrLineBoxs);
				int nLines = arrLineBoxs.GetSize();
				if (nAnnotType == ANNOT_TYPE_TEXT) {
					PDSDK_FloatRect* pLine = arrLineBoxs.GetAt(0);
					PDSDK_FloatPoint ptLB;
					ptLB.x = pLine->left;
					ptLB.y = pLine->top;
					PDSDK_FloatPoint ptRT;
					ptRT.x = pLine->left + 20.f;
					ptRT.y = pLine->top+20;
					PDSDK_FloatPoint* arrPoints[2] = { &ptLB, &ptRT };
					pAnnot->SetPoints(arrPoints, 2);
				}
				else {
					int nPoints = nLines * 4;
					PDSDK_FloatPoint** arrPoints = (PDSDK_FloatPoint**)malloc(sizeof(PDSDK_FloatPoint*)*nPoints);
					for (int i = 0; i < nLines; i++) {
						
						
						PDSDK_FloatRect* pLine = arrLineBoxs.GetAt(i);
						CRect rcView;
						pPageView->PDFToView(*pLine, rcView);
						if (rcInv.IsRectEmpty()) {
							rcInv = rcView;
						}
						else {
							rcInv.UnionRect(rcInv, rcView);
						}
						PDSDK_FloatPoint* p1 = new PDSDK_FloatPoint;
						p1->x = pLine->left;
						p1->y = pLine->top;
						arrPoints[i * 4] = p1;
						PDSDK_FloatPoint* p2 = new PDSDK_FloatPoint;
						p2->x = pLine->right;
						p2->y = pLine->top;
						arrPoints[i * 4 + 1] = p2;
						PDSDK_FloatPoint* p3 = new PDSDK_FloatPoint;
						p3->x = pLine->left;
						p3->y = pLine->bottom;
						arrPoints[i * 4 + 2] = p3;
						PDSDK_FloatPoint* p4 = new PDSDK_FloatPoint;
						p4->x = pLine->right;
						p4->y = pLine->bottom;
						arrPoints[i * 4 + 3] = p4;

						delete pLine;
					}
					arrLineBoxs.RemoveAll();
					pAnnot->SetPoints(arrPoints, nPoints);
					for (int i = 0; i < nPoints; i++) {
						PDSDK_FloatPoint* p = arrPoints[i];
						delete p;
					}
					free(arrPoints);
				}
			}

			pPageView->GetDocument()->SetChanged(TRUE);

			
			IPDF_Annot* pPopup = Annot_CreatPopup(pAnnot, pPageView);

			int index = -1;
			iAmdEdt_PageView* pCurView = pPageView->GetDocument()->GetCurPageView(&index);
			if (pCurView == pPageView) {
				IPDF_Page* pPage = pCurView->GetPDPage();
				if (pPage) {
					void* page_handler = pPage->GetHandler();
					CAmdEdt_AnnotUndo_Create* pUndoItem = new CAmdEdt_AnnotUndo_Create(pPageView->GetDocument(), index,
						page_handler, pAnnot->GetAnnotHandler(), pPopup->GetAnnotHandler());

					pPageView->GetDocument()->GetUndo()->AddItem(pUndoItem);
				}

			}


			return pAnnot;
			
		}

	}
	return NULL;
}
void CPDFTransPane::AddComment(int nAnnotType) {
	if (m_csResult.IsEmpty()) {
		return;
	}
	IPDF_Annot* pAnnot = _AddCommentAnnotBySelText(m_pPageView, m_csResult, nAnnotType);
	if (pAnnot) {
		m_pPageView->GetContainView()->OnAddAnnot(m_pPageView, pAnnot);
		





	}

	m_pPageView->SetSelText(-1, -1, 1);
	m_pPageView->GetContainView()->InvalidateView();
}
void CPDFTransPane::OnClickNoteBtn()
{
	AddComment(ANNOT_TYPE_TEXT);
	
}
void CPDFTransPane::OnClickHilightBtn()
{
	AddComment(ANNOT_TYPE_HIGHLIGHT);
}
static void _GetCharset(int iLan, int& charset, CString& csFontName) {
	if (iLan == LANGUAGE_NAME_ARABIC) {
		charset = PDSDK_FONT_ARABIC_CHARSET;
		csFontName = L"Arail";
	}
	else if (iLan == LANGUAGE_NAME_CHINESE_SIMPLIFIED) {
		charset = PDSDK_FONT_GB2312_CHARSET;
		csFontName = L"宋体";
	}
	else if (iLan == LANGUAGE_NAME_CHINESE_TRADITIONAL) {
		charset = PDSDK_FONT_CHINESEBIG5_CHARSET;
		csFontName = L"宋体";
	}
	else if (iLan == LANGUAGE_NAME_JAPANESE) {
		charset = PDSDK_FONT_SHIFTJIS_CHARSET;
		csFontName = L"宋体";
	}
	else if (iLan == LANGUAGE_NAME_RUSSIAN) {
		charset = PDSDK_FONT_RUSSIAN_CHARSET;
		csFontName = L"Arail";
	}
	else if (iLan == LANGUAGE_NAME_KOREAN) {
		charset = PDSDK_FONT_HANGEUL_CHARSET;
		csFontName = L"宋体";
	}
	else if (iLan == LANGUAGE_NAME_THAI) {
		charset = PDSDK_FONT_THAI_CHARSET;
		csFontName = L"Arail";
	}
	else {
		charset = PDSDK_FONT_ANSI_CHARSET;
		csFontName = L"Arail";
	}
}





































































































































































void CPDFTransPane::OnClickCopyBtn()
{
	ShowCopiedTip();
	_SetClipBoardText(m_csResult);
	
}





















































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































CNoWindowTextBox::CNoWindowTextBox():
	m_pFont(nullptr), 
	m_pBrush(nullptr), 
	m_pSelBackgroundBrush(nullptr)
	, m_pSelTextBrush(nullptr)
	, m_nX(0), m_nY(0), m_nWidth(0), m_nHeight(0)
	, m_fTextTotalH(0)
	, m_fScrollOffset(0)
	, m_bSelecting(FALSE)
	, m_nStartChar(0)
	, m_nEndChar(0)
{
	
	m_pFont = new Gdiplus::Font(CSkinMgr::Get()->m_csFontMain, 14*0.75f, FontStyleRegular, Gdiplus::UnitPoint);
	
	m_pBrush = new SolidBrush(CSkinMgr::Get()->m_clrTransPaneEditText);
	m_pSelBackgroundBrush = new SolidBrush(CSkinMgr::Get()->m_clrTransPaneBtnBg);
	m_pSelTextBrush = new SolidBrush(CSkinMgr::Get()->m_clrTransPaneEditText);
}

CNoWindowTextBox::~CNoWindowTextBox()
{
	
	if (m_pBrush) delete m_pBrush;
	if (m_pFont) delete m_pFont;
	if (m_pSelBackgroundBrush) delete m_pSelBackgroundBrush;
	if (m_pSelTextBrush) delete m_pSelTextBrush;

}



void CNoWindowTextBox::SetPos(int x, int y, int nWidth, int nHeight)
{
	m_nX = x;
	m_nY = y;
	m_nWidth = nWidth;
	m_nHeight = nHeight;
}


void CNoWindowTextBox::SetString(const CString& strText)
{
	m_strText = strText;
	UpdateTextLayout();  

}


void CNoWindowTextBox::AppendText(const CString& strText)
{
	m_strText += strText;
	UpdateTextLayout();
	ScrollToBottom();  
}


void CNoWindowTextBox::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	
	CRect rc(m_nX, m_nY, m_nX + m_nWidth, m_nY + m_nHeight);
	if (!rc.PtInRect(pt))
		return;

	
	const int nScrollStep = 20;  
	if (zDelta > 0)
	{
		m_fScrollOffset -= nScrollStep;
		
		if (m_fScrollOffset < 0)
			m_fScrollOffset = 0;
	}
	else
	{
		m_fScrollOffset += nScrollStep;
		
		REAL maxOffset = m_fTextTotalH - m_nHeight;
		if (maxOffset < 0) maxOffset = 0;
		if (m_fScrollOffset > maxOffset)
			m_fScrollOffset = maxOffset;
	}
}
void CNoWindowTextBox::OnLButtonDown(UINT nFlags, CPoint pt)
{
	CRect rc(m_nX, m_nY, m_nX + m_nWidth, m_nY + m_nHeight);
	if (!rc.PtInRect(pt)) return;

	m_bSelecting = TRUE;
	m_nStartChar = GetCharIndexFromPoint(pt);
	m_nEndChar = m_nStartChar;
}


void CNoWindowTextBox::OnMouseMove(UINT nFlags, CPoint pt)
{
	if (!(nFlags & MK_LBUTTON)){
		m_bSelecting = FALSE;
		return;
	}

	if (!m_bSelecting) {
		return;
	}
	m_nEndChar = GetCharIndexFromPoint(pt);
}


void CNoWindowTextBox::OnLButtonUp(UINT nFlags, CPoint pt)
{
	if (m_bSelecting) {
		m_bSelecting = FALSE;
		if (m_nStartChar > m_nEndChar){
			std::swap(m_nStartChar, m_nEndChar);
		}
	}
}


void CNoWindowTextBox::ClearSelection()
{
	m_bSelecting = FALSE;
	m_nStartChar = m_nEndChar = 0;
}


CString CNoWindowTextBox::GetSelectedText()
{
	int start = min(m_nStartChar, m_nEndChar);
	int end = max(m_nStartChar, m_nEndChar);
	if (start >= end) return _T("");
	return m_strText.Mid(start, end - start);
}


int CNoWindowTextBox::GetCharIndexFromPoint(CPoint pt)
{
	Graphics g((HWND)NULL);
	RectF layout(0, 0, (REAL)m_nWidth, 100000);
	StringFormat fmt;
	fmt.SetAlignment(StringAlignmentNear);

	int offsetX = pt.x - m_nX;
	int offsetY = pt.y - m_nY + (int)m_fScrollOffset;

	WCHAR buf[1024 * 4] = { 0 };
	wcscpy_s(buf, m_strText);

	int index = 0;
	g.MeasureCharacterRanges(buf, -1, m_pFont, layout, &fmt, 1, NULL);
	layout.X = 0;
	layout.Y = (REAL)-m_fScrollOffset;

	for (int i = 0; i < m_strText.GetLength(); i++) {
		RectF rc;
		WCHAR ch = m_strText[i];
		CString tmp;
		tmp = m_strText.Left(i + 1);
		g.MeasureString(tmp, tmp.GetLength(), m_pFont, layout, &rc);

		if (rc.Contains((REAL)offsetX, (REAL)offsetY)) {
			index = i;
			break;
		}
		index = i + 1;
	}
	return index;
}


void CNoWindowTextBox::DrawSelectionBackground(Graphics& g)
{
	int nStart = min(m_nStartChar, m_nEndChar);
	int nEnd = max(m_nStartChar, m_nEndChar);
	if (nStart >= nEnd || m_strText.IsEmpty())
		return;

	StringFormat fmt;
	fmt.SetAlignment(StringAlignmentNear);
	fmt.SetLineAlignment(StringAlignmentNear);
	fmt.SetFormatFlags(StringFormatFlagsLineLimit);

	
	RectF layoutRect(
		(REAL)m_nX,
		(REAL)m_nY - m_fScrollOffset,
		(REAL)m_nWidth,
		100000.0f
	);

	int nCharCount = m_strText.GetLength();
	CharacterRange charRanges[1];
	charRanges[0] = CharacterRange(nStart, nEnd - nStart);

	
	fmt.SetMeasurableCharacterRanges(1, charRanges);


	Region region;   
	Status status = g.MeasureCharacterRanges(
		m_strText.GetString(),
		m_strText.GetLength(),
		m_pFont,
		layoutRect,
		&fmt,
		1,                
		&region           
	);

	
	if (status == Ok)
	{
		RectF selBounds;
		region.GetBounds(&selBounds, &g);
		g.FillRectangle(m_pSelBackgroundBrush, selBounds);
	}
}


void CNoWindowTextBox::Draw(HDC hdc)
{
	if (m_strText.IsEmpty() || m_nWidth == 0 || m_nHeight == 0)
		return;

	Graphics graphics(hdc);
	graphics.SetSmoothingMode(SmoothingModeAntiAlias);       
	graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);
	graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);
	graphics.SetCompositingQuality(CompositingQualityHighQuality);
	graphics.SetInterpolationMode(InterpolationModeHighQualityBicubic);

	
	graphics.SetClip(Rect(m_nX, m_nY, m_nWidth, m_nHeight));

	
	WCHAR szText[1024 * 4] = { 0 };
	wcscpy_s(szText, m_strText);

	
	RectF drawRect(
		(REAL)m_nX,
		(REAL)m_nY - m_fScrollOffset,  
		(REAL)m_nWidth,
		(REAL)m_fTextTotalH
	);

	
	StringFormat format;
	format.SetAlignment(StringAlignmentNear);
	format.SetLineAlignment(StringAlignmentNear);
	format.SetFormatFlags(StringFormatFlagsLineLimit);

	
	DrawSelectionBackground(graphics);

	
	graphics.DrawString(
		szText,
		-1,
		m_pFont,
		drawRect,
		&format,
		m_pBrush
	);
}


void CNoWindowTextBox::UpdateTextLayout()
{
	if (m_strText.IsEmpty() || m_nWidth == 0)
	{
		m_fTextTotalH = 0;
		return;
	}

	
	Bitmap bmp(1, 1);
	Graphics graphics(&bmp);

	WCHAR szText[1024 * 4] = { 0 };
	wcscpy_s(szText, m_strText);

	RectF layoutRect(0, 0, (REAL)m_nWidth, 100000);
	RectF boundRect;
	StringFormat format;

	
	graphics.MeasureString(
		szText,
		-1,
		m_pFont,
		layoutRect,
		&format,
		&boundRect
	);

	m_fTextTotalH = boundRect.Height;
}


void CNoWindowTextBox::ScrollToBottom()
{
	REAL maxOffset = m_fTextTotalH - m_nHeight;
	if (maxOffset > 0)
		m_fScrollOffset = maxOffset;
	else
		m_fScrollOffset = 0;
}