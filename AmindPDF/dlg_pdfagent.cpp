#include "pch.h"
#include "resource.h"
#include "dlg_pdfagent.h"
#include "online/online.h"
#include "AmindPDF.h"
#include "Amd_Language.h"
#include "dlgs_prompt.h"
#include "MainFrm.h"


#include "ui_style.h"
#include "dlg_widgets.h"
#include "widgets/menu.h"

#include "agent_ai.h"
#include "agent/agent_service.h"
#include "agent/agent_plan.h"
#include "agent/agent_text.h"
#include "agent/agent_ui.h"
#include "agent/agent_export_util.h"
#include "agent/agent_theme.h"
#include "agent/dlg_agent_rename.h"
#include "agent/dlg_agent_plan.h"
#include "SkinMgr/SkinMgr.h"

#include "arkopdf/Provider.h"
#include "arkopdf/Text.h"
#include "AmindPDFView.h"   
#include "AmindPDFDoc.h"    
#include "pdfview.h"
#include "rightpanel.h"     

#include <shlobj.h>        
#include <shellapi.h>

#define TIMER_ROTATE_AI_ICON	1

CPDFAgentDlg::CPDFAgentDlg(CWnd* pParent) : CDialogEx(IDD, pParent)
{
	m_bInClose = FALSE;
	m_pItemList = NULL;
	m_nCurListHeight = 120;

	m_pSendThread = NULL;

	m_hBgBrush = NULL;
	m_hEditBrush = NULL;


	m_pHandIcon = NULL;
	m_pAIIcon = NULL;
	m_pGoIcon = NULL;
	m_pGoIconCold = NULL;
	m_pClipIcon = NULL;
	m_nRotaeIconAngle = 0;
	m_nPendingPages = 0;
	m_nDocPages = 0;
	m_bProcessing = false;
	m_bProcessDone = false;
	m_nProcessAngle = 0;
	m_bSourceConfirmed = FALSE;
	m_nComposerExtraH = 0;
	m_bDropEnabled = false;
}

void CPDFAgentDlg::SetDocContext(const CString& csDocName)
{
	CString cs = csDocName;
	cs.Trim();
	if (cs.IsEmpty())
		m_csDocContext = AGENT_TXT(L"当前文档：无", L"No current document");
	else
		m_csDocContext = AGENT_TXT(L"当前文档：", L"Current document: ") + cs;
	Invalidate();
}


static CString _AgentDocDisplayName(CAmindPDFDoc* pDoc)
{
	if (pDoc == NULL)
		return CString();
	CString cs = pDoc->GetTitle();
	cs.Trim();
	if (!cs.IsEmpty())
		return cs;

	cs = pDoc->GetPathName();
	int nSep = cs.ReverseFind(L'\\');
	const int nSep2 = cs.ReverseFind(L'/');
	if (nSep2 > nSep) nSep = nSep2;
	if (nSep >= 0 && nSep + 1 < cs.GetLength())
		cs = cs.Mid(nSep + 1);
	return cs;
}

void CPDFAgentDlg::SetDocContextFromDoc(CAmindPDFDoc* pDoc)
{
	SetDocContext(_AgentDocDisplayName(pDoc));
}

CPDFAgentDlg::~CPDFAgentDlg()
{
	AgentUiDispatch::ClearWindow();
	AgentExportUtil::ClearUserPaths();
}

void CPDFAgentDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDC_EDIT_CMD, m_editCmd);
}
BEGIN_MESSAGE_MAP(CPDFAgentDlg, CDialogEx)
	
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_DROPFILES()
	ON_WM_SETCURSOR()
	
	
	ON_MESSAGE(WM_FINISH_SRV_CMD, OnMsgFinishSrvCmd)
	ON_MESSAGE(WM_AGENT_CONFIRM, OnMsgAgentConfirm)
	ON_MESSAGE(WM_AGENT_STEP, OnMsgAgentStep)
	ON_MESSAGE(WM_AGENT_RUN_UI, OnMsgAgentRunUi)
	ON_MESSAGE(WM_AGENT_ARTIFACT, OnMsgAgentArtifact)
	ON_MESSAGE(WM_APP_AGENT_RESET_EDIT, OnResetAgentEdit)
	ON_MESSAGE(WM_AGENT_PICK_FOLDER, OnAgentPickFolder)
	ON_COMMAND(ID_EDIT_COPY, &CPDFAgentDlg::OnEditCopy)
	ON_COMMAND(ID_EDIT_PASTE, &CPDFAgentDlg::OnEditPaste)
	ON_COMMAND(ID_EDIT_CUT, &CPDFAgentDlg::OnEditCut)
	ON_MESSAGE(WM_AMD_THEME_CHANGED, OnThemeChanged)
	ON_WM_DESTROY()
	ON_WM_CLOSE()
	ON_EN_CHANGE(IDC_EDIT_CMD, OnEditChangeCmd)
	ON_WM_ERASEBKGND()
	ON_WM_TIMER()
END_MESSAGE_MAP()

BOOL CPDFAgentDlg::OnEraseBkgnd(CDC* pDC)
{
	
	return TRUE;
}
void CPDFAgentDlg::OnEditChangeCmd()
{
	CString cs;
	m_editCmd.GetWindowText(cs);
	CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AI_CMDTIP);
	m_btnOK.EnableWindow(!cs.IsEmpty() && 0 != cs.Compare(csTip));
	
	
	m_editCmd.Invalidate(FALSE);
}
LRESULT CPDFAgentDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	LRESULT lrst = CDialog::DefWindowProc(message, wParam, lParam);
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

BOOL CPDFAgentDlg::PreTranslateMessage(MSG* pMsg)
{
	
	if (m_tip.GetSafeHwnd() != NULL)
		m_tip.RelayEvent(pMsg);

	
	if (pMsg->message == WM_CHAR && pMsg->wParam == L'@' &&
	    ::GetFocus() == m_editCmd.GetSafeHwnd() &&
	    !m_arrAttachments.empty())
	{
		m_editCmd.SendMessage(WM_CHAR, pMsg->wParam, pMsg->lParam);
		ShowAttachmentAutocomplete();
		return TRUE;
	}

	
	
	
	if (pMsg->message == WM_KEYDOWN &&
	    (::GetKeyState(VK_CONTROL) & 0x8000) &&
	    m_editCmd.GetSafeHwnd() != NULL &&
	    ::GetFocus() == m_editCmd.GetSafeHwnd())
	{
		switch (pMsg->wParam)
		{
		case 'C': m_editCmd.SendMessage(WM_COPY);  return TRUE;
		case 'V':
			
			
			if (::IsClipboardFormatAvailable(CF_HDROP) && ::OpenClipboard(m_hWnd))
			{
				HDROP hDrop = (HDROP)::GetClipboardData(CF_HDROP);
				if (hDrop != NULL)
					AddAttachmentsFromHDROP(hDrop);
				::CloseClipboard();
				return TRUE;
			}
			m_editCmd.SendMessage(WM_PASTE);
			return TRUE;
		case 'X': m_editCmd.SendMessage(WM_CUT);   return TRUE;
		case 'A': m_editCmd.SetSel(0, -1);         return TRUE;
		default: break;
		}
	}

	if (pMsg->message == WM_LBUTTONDOWN) {
		CPoint pt;
		GetCursorPos(&pt);
		CPoint ptClient = pt;
		ScreenToClient(&ptClient);

		
		CRect rcEdit;
		m_editCmd.GetWindowRect(&rcEdit);
		ScreenToClient(&rcEdit);
		if (rcEdit.PtInRect(ptClient)) {
			return CDialogEx::PreTranslateMessage(pMsg);
		}
		
		if (m_rcAttach.PtInRect(ptClient))
			return CDialogEx::PreTranslateMessage(pMsg);
		for (size_t i = 0; i < m_arrChipRects.size(); ++i) {
			if (m_arrChipRects[i].PtInRect(ptClient))
				return CDialogEx::PreTranslateMessage(pMsg);
		}

		
		
		if (m_pItemList != NULL && m_pItemList->GetSafeHwnd() != NULL) {
			CRect rcList;
			m_pItemList->GetWindowRect(&rcList);
			ScreenToClient(&rcList);
			if (rcList.PtInRect(ptClient)) {
				return CDialogEx::PreTranslateMessage(pMsg);
			}
		}

		if (!m_rcClose.PtInRect(ptClient)) {
			PostMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(pt.x, pt.y));
		}

	}
	if (WM_SYSKEYDOWN == pMsg->message && pMsg->wParam == VK_MENU) {
		return TRUE;
	}
	





	return CDialogEx::PreTranslateMessage(pMsg);
}

CString CPDFAgentDlg::GetCmdText()
{
	CString cs;
	m_editCmd.GetWindowText(cs);
	return cs;
}
void CPDFAgentDlg::ClearCmdText()
{
	m_editCmd.SetWindowText(L"");
	m_editCmd.Invalidate();
}
namespace
{
void _AgentBubble(Gdiplus::Graphics& g, const Gdiplus::RectF& r,
                  Gdiplus::Color fill, Gdiplus::Color border,
                  float tl, float tr, float br, float bl);
}

BOOL CPDFAgentDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	
	ModifyStyle(0, WS_CLIPCHILDREN);
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	
	::SetPropW(GetSafeHwnd(), L"AmdKeepOnOutsideClick", (HANDLE)1);

	
	DragAcceptFiles(TRUE);
	m_bDropEnabled = true;
	m_editCmd.DragAcceptFiles(TRUE);

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	AgentTheme::Reset();
	const AgentTheme& t = AgentTheme::Get();
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	int ws[] = { 32, 28, 24,24 };
	int hs[] = { 46, 28, 24,24 };
	int n = sizeof(ws) / sizeof(int);
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> ls;
	pSkinMgr->LoadPDFPages(ls, IDR_PDF_AI_AGENT_ICONS, -1, -1, ws, n, hs, n);
	m_pHandIcon = ls[ICON_AI_AGENT_HAND];
	m_pAIIcon = ls[ICON_AI_AGENT_SMALL];
	m_pGoIcon = ls[ICON_AI_AGENT_GO];
	m_pGoIconCold = ls[ICON_AI_AGENT_GOCOLD];

	
	pSkinMgr->LoadNavAttachementViewToolbarIcons();
	m_pClipIcon = pSkinMgr->GetNavAttachementViewToolbarIcon(ICON_NAVBAR_ATTACHMENT_ADD);

	
	m_tip.Create(this, TTS_ALWAYSTIP | TTS_NOPREFIX);
	m_tip.SetMaxTipWidth(900);
	m_tip.Activate(TRUE);

	m_btnOK.SetImgs(m_pGoIcon, NULL, NULL, m_pGoIconCold);
	{
		
		COLORREF clrArea = t.surface.ToCOLORREF();
		COLORREF clrHover = t.surface2.ToCOLORREF();
		m_btnOK.SetBgClr(clrArea);
		m_btnOK.SetColors(clrArea, clrHover, clrArea);
		m_btnOK.SetColdColors(clrArea);
	}
	m_btnOK.EnableWindow(FALSE);

	m_nDocPages = 0;
	{
		CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
		if (pMFrm != NULL && pMFrm->GetCurActiveAmdView() != NULL) {
			CAmdEdt_PDFView* pView = pMFrm->GetCurActiveAmdView()->GetPDFView();
			if (pView != NULL) {
				CAmindPDFDoc* pDoc = pView->GetAmdEdtDoc();
				if (pDoc != NULL)
					m_nDocPages = pDoc->GetPageCount();
			}
		}
	}
	









	
	
	
	
	{
		CRect rcBox;
		GetDlgItem(IDC_STATIC_CMDAREA)->GetWindowRect(&rcBox);
		ScreenToClient(&rcBox);
		const int nBoxH = t.S(64);
		rcBox.bottom = rcBox.top + nBoxH;
		GetDlgItem(IDC_STATIC_CMDAREA)->MoveWindow(rcBox);

		CRect rcEdit(rcBox.left + t.S(10), rcBox.top + t.S(8),
		             rcBox.right - t.S(72), rcBox.bottom - t.S(8));
		m_editCmd.MoveWindow(rcEdit);

		const int nBtn = t.S(26);
		CRect rcBtn(rcBox.right - nBtn - t.S(8), rcBox.bottom - nBtn - t.S(8),
		            rcBox.right - t.S(8), rcBox.bottom - t.S(8));
		m_btnOK.MoveWindow(rcBtn);

		m_rcAttach = CRect(rcBox.right - nBtn * 2 - t.S(14),
		                   rcBox.bottom - nBtn - t.S(8),
		                   rcBox.right - nBtn - t.S(14),
		                   rcBox.bottom - t.S(8));
		m_rcComposerBase = rcBox;

		CRect rcListBase;
		GetDlgItem(IDC_STATIC_LISTAREA)->GetWindowRect(&rcListBase);
		ScreenToClient(&rcListBase);
		m_rcListBase = rcListBase;
	}

	m_editCmd.SetTipID(IDS_AI_CMDTIP);
	m_editCmd.SetTip(AGENT_TXT(L"输入关于这份 PDF 的任何指令…",
	                           L"Ask anything about this PDF…"));
	m_editCmd.SetCustomColors(t.surface.ToCOLORREF(), t.text.ToCOLORREF(),
	                          t.text3.ToCOLORREF());
	
	
	m_editCmd.SetWindowText(L"");
	
	
	m_editCmd.SendMessage(WM_VSCROLL, SB_TOP, 0);
	{
		const int nFirst = m_editCmd.GetFirstVisibleLine();
		if (nFirst > 0)
			m_editCmd.LineScroll(-nFirst);
	}
	m_editCmd.SetFocus();
	
	m_editCmd.SetSel(0, 0);
	m_editCmd.SendMessage(EM_SCROLLCARET, 0, 0);
	m_editCmd.ShowCaret();



	
	
	
	{
		CRect rcThis;
		GetWindowRect(rcThis);

		CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
		CRect rcWork;                       
		if (pMFrm != NULL) {
			pMFrm->GetClientRect(&rcWork);
			pMFrm->ClientToScreen(&rcWork);
		}
		else {
			rcWork.SetRect(0, 0, GetSystemMetrics(SM_CXSCREEN),
			               GetSystemMetrics(SM_CYSCREEN));
		}

		int nRight = rcWork.right;
		if (pMFrm != NULL && pMFrm->GetCurActiveAmdView() != NULL) {
			CAmdEdt_PDFView* pView = pMFrm->GetCurActiveAmdView()->GetPDFView();
			if (pView != NULL) {
				CAmdEdt_RightPanelView* pRight = pView->GetRightView();
				if (pRight != NULL && pRight->GetSafeHwnd() != NULL &&
				    pRight->IsWindowVisible()) {
					CRect rcPanel;
					pRight->GetWindowRect(&rcPanel);
					nRight = rcPanel.left;
				}
			}
		}

		const int nMargin = AgentTheme::Get().S(12);
		const int nTop = m_rcShow.IsRectEmpty() ? rcWork.top + nMargin
		                                        : m_rcShow.bottom;
		int nLeft = nRight - nMargin - rcThis.Width();
		if (nLeft < rcWork.left + nMargin)
			nLeft = rcWork.left + nMargin;

		rcThis.MoveToXY(nLeft, nTop);
		MoveWindow(rcThis);
	}

	GetDlgItem(IDC_STATIC_SEP1)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_CMDAREA)->ShowWindow(SW_HIDE);

	UINT uStcs[] = { IDC_STATIC_SEP1,IDC_STATIC_LISTAREA, IDC_STATIC_ICON,IDC_STATICI_WEL_TIP,IDC_STATIC_WELCOM, IDC_STATIC_CMDAREA };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		GetDlgItem(uStcs[i])->ShowWindow(SW_HIDE);
	}
	if (m_csDocContext.IsEmpty())
		m_csDocContext = AGENT_TXT(L"当前文档：无", L"No current document");
	ApplyComposerLayout();

	
	
	PostMessage(WM_APP_AGENT_RESET_EDIT);
	return TRUE;
}

void CPDFAgentDlg::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	GetClientRect(&rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);

	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeHighQuality);
	g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
	g.SetCompositingQuality(CompositingQualityHighSpeed);

	const AgentTheme& t = AgentTheme::Get();
	const CString csFamily = CSkinMgr::Get() ? CSkinMgr::Get()->m_csFontMain : CString(L"Segoe UI");

	CSkinMgr::FilleRect(g, rcClient, t.bg);

	auto rcOf = [&](UINT nId) -> CRect {
		CRect rc;
		CWnd* pWnd = GetDlgItem(nId);
		if (pWnd != NULL) {
			pWnd->GetWindowRect(&rc);
			ScreenToClient(&rc);
		}
		return rc;
	};
	const CRect rcList = rcOf(IDC_STATIC_LISTAREA);
	const CRect rcCmd = rcOf(IDC_STATIC_CMDAREA);

	
	const int nHeaderH = rcList.top;
	CSkinMgr::DrawLine(g, t.border, (float)t.S(1), 0, nHeaderH - 1,
	                   rcClient.right, nHeaderH - 1);

	const int nMark = t.S(23);
	const int nMarkX = t.S(12);
	const int nMarkY = (nHeaderH - nMark) / 2;
	RectF rMark((float)nMarkX, (float)nMarkY, (float)nMark, (float)nMark);
	_AgentBubble(g, rMark, t.accentSoft, Color(0, 0, 0, 0),
	             (float)t.S(7), (float)t.S(7), (float)t.S(7), (float)t.S(7));
	RectF rSpark(rMark.X + t.S(5), rMark.Y + t.S(5),
	             (float)(nMark - t.S(10)), (float)(nMark - t.S(10)));
	AgentDrawIcon(g, AgentIconSpark, rSpark, t.accent, 1.5f);

	const int nTitleX = nMarkX + nMark + t.S(8);
	const int nTitleW = rcClient.right - nTitleX - t.S(44);
	CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AI_PDF_AGENT);
	if (csTitle.IsEmpty())
		csTitle = L"AI PDF Assistant";
	
	RectF rfTitle((float)nTitleX, 0.f,
	              (float)nTitleW, (float)nHeaderH);
	CSkinMgr::DrawText(g, csTitle, rfTitle, FALSE, FALSE, TRUE,
	                   t.text, csFamily, 9.5f, FontStyleBold);

	const int nClose = t.S(27);
	m_rcClose = CRect(rcClient.right - nClose - t.S(9), (nHeaderH - nClose) / 2,
	                  rcClient.right - t.S(9), (nHeaderH - nClose) / 2 + nClose);
	if (m_bInClose) {
		RectF rClose((float)m_rcClose.left, (float)m_rcClose.top,
		             (float)m_rcClose.Width(), (float)m_rcClose.Height());
		_AgentBubble(g, rClose, t.surface2, Color(0, 0, 0, 0),
		             (float)t.S(8), (float)t.S(8), (float)t.S(8), (float)t.S(8));
	}
	RectF rX((float)m_rcClose.left + t.S(7), (float)m_rcClose.top + t.S(7),
	         (float)(nClose - t.S(14)), (float)(nClose - t.S(14)));
	AgentDrawIcon(g, AgentIconClose, rX, m_bInClose ? t.text : t.text3, 1.5f);

	
	const bool bEmpty = (m_pItemList == NULL || m_pItemList->GetItemCount() == 0);
	m_arrSuggestionRects.clear();
	m_arrSuggestionTexts.clear();
	if (bEmpty) {
		CString csWel, csTip;
		GetDlgItemText(IDC_STATIC_WELCOM, csWel);
		GetDlgItemText(IDC_STATICI_WEL_TIP, csTip);
		if (csWel.IsEmpty())
			csWel = AGENT_TXT(L"你好，我是你的 PDF 助手。",
			                  L"Hi, I’m your PDF Assistant.");
		if (csTip.IsEmpty())
			csTip = AGENT_TXT(L"直接用自然语言描述你要做的事，不需要记命令。",
			                  L"Type what you want in natural language. No special commands required.");

		const int nIcon = t.S(62);
		const int nTitleH = t.S(20);
		const int nTipH = t.S(36);
		const int nChipH = t.S(30);
		const int nGap1 = t.S(14);
		const int nGap2 = t.S(8);
		const int nGap3 = t.S(16);
		const int nGapRow = t.S(6);
		const int nTotal = nIcon + nGap1 + nTitleH + nGap2 + nTipH + nGap3 +
		                   nChipH * 2 + nGapRow;
		int y = rcList.top + (rcList.Height() - nTotal) / 2;
		if (y < rcList.top + t.S(8))
			y = rcList.top + t.S(8);
		const int nCenterX = (rcList.left + rcList.right) / 2;

		RectF rIcon((float)(nCenterX - nIcon / 2), (float)y,
		            (float)nIcon, (float)nIcon);
		_AgentBubble(g, rIcon, t.accentSoft, t.border,
		             (float)t.S(20), (float)t.S(20),
		             (float)t.S(20), (float)t.S(20));
		RectF rSpark2(rIcon.X + t.S(17), rIcon.Y + t.S(17),
		              (float)(nIcon - t.S(34)), (float)(nIcon - t.S(34)));
		AgentDrawIcon(g, AgentIconSpark, rSpark2, t.accent, 1.7f);
		y += nIcon + nGap1;

		RectF rfW((float)rcList.left, (float)y,
		          (float)rcList.Width(), (float)nTitleH);
		CSkinMgr::DrawText(g, csWel, rfW, TRUE, FALSE, FALSE,
		                   t.text, csFamily, 10.5f, FontStyleBold, FALSE, TRUE);
		y += nTitleH + nGap2;

		RectF rfTip((float)(rcList.left + t.S(12)), (float)y,
		            (float)(rcList.Width() - t.S(24)), (float)nTipH);
		CSkinMgr::DrawText(g, csTip, rfTip, TRUE, FALSE, FALSE,
		                   t.text2, csFamily, 8.6f, FontStyleRegular, FALSE, TRUE);
		y += nTipH + nGap3;

		CString arrSug[3];
		arrSug[0] = AGENT_TXT(L"导出第 1 页为 PNG", L"Export page 1 as PNG");
		arrSug[1] = AGENT_TXT(L"总结这份 PDF", L"Summarize this PDF");
		arrSug[2] = AGENT_TXT(L"重命名这个文件", L"Rename this file");

		int arrW[3] = { 0, 0, 0 };
		for (int i = 0; i < 3; ++i) {
			int tw = 0, th = 0;
			CSkinMgr::MeasureText(g, arrSug[i], csFamily, 8.6f,
			                      FontStyleRegular, tw, th);
			arrW[i] = tw + t.S(22);
		}

		auto drawChip = [&](int nIdx, int nX) {
			CRect rcChip(nX, y, nX + arrW[nIdx], y + nChipH);
			RectF rfChip((float)rcChip.left, (float)rcChip.top,
			             (float)rcChip.Width(), (float)rcChip.Height());
			_AgentBubble(g, rfChip, t.surface, t.border,
			             (float)nChipH / 2.f, (float)nChipH / 2.f,
			             (float)nChipH / 2.f, (float)nChipH / 2.f);
			CSkinMgr::DrawText(g, arrSug[nIdx], rfChip, TRUE, FALSE, FALSE,
			                   t.text2, csFamily, 8.6f, FontStyleRegular);
			m_arrSuggestionRects.push_back(rcChip);
			m_arrSuggestionTexts.push_back(arrSug[nIdx]);
		};

		const int nRow1 = arrW[0] + arrW[1] + nGapRow;
		const int x0 = nCenterX - nRow1 / 2;
		drawChip(0, x0);
		drawChip(1, x0 + arrW[0] + nGapRow);
		y += nChipH + nGapRow;
		drawChip(2, nCenterX - arrW[2] / 2);
	}

	
	if (!bEmpty && !m_rcProgTip.IsRectEmpty()) {
		const int nAvatar = t.S(19);
		const int nAvatarX = m_rcProgTip.left + t.S(3);
		const int nAvatarY = m_rcProgTip.top + (m_rcProgTip.Height() - nAvatar) / 2;
		RectF rAv((float)nAvatarX, (float)nAvatarY, (float)nAvatar, (float)nAvatar);

		if (m_bProcessing) {
			_AgentBubble(g, rAv, t.accentSoft, Color(0, 0, 0, 0),
			             (float)nAvatar / 2.f, (float)nAvatar / 2.f,
			             (float)nAvatar / 2.f, (float)nAvatar / 2.f);
			RectF rSp(rAv.X + t.S(4), rAv.Y + t.S(4),
			          (float)(nAvatar - t.S(8)), (float)(nAvatar - t.S(8)));
			AgentDrawIcon(g, AgentIconSpark, rSp, t.accent, 1.5f);
			Pen pen(t.accent, (float)t.S(1));
			pen.SetStartCap(LineCapRound);
			pen.SetEndCap(LineCapRound);
			RectF rRing(rAv.X - t.S(2), rAv.Y - t.S(2),
			            (float)(nAvatar + t.S(4)), (float)(nAvatar + t.S(4)));
			g.DrawArc(&pen, rRing, (float)m_nProcessAngle, 270.f);
		}
		else {
			_AgentBubble(g, rAv, t.successBg, Color(0, 0, 0, 0),
			             (float)nAvatar / 2.f, (float)nAvatar / 2.f,
			             (float)nAvatar / 2.f, (float)nAvatar / 2.f);
			RectF rCh(rAv.X + t.S(4), rAv.Y + t.S(4),
			          (float)(nAvatar - t.S(8)), (float)(nAvatar - t.S(8)));
			AgentDrawIcon(g, AgentIconCheck, rCh, t.success, 1.5f);
		}

		const int nTextX = nAvatarX + nAvatar + t.S(7);
		CString csTip = m_csProgTip;
		if (csTip.IsEmpty())
			csTip = AGENT_TXT(L"处理完成", L"Process finish");

		RectF rfTip((float)nTextX, (float)m_rcProgTip.top,
		            (float)(m_rcProgTip.right - nTextX - t.S(48)),
		            (float)m_rcProgTip.Height());
		CSkinMgr::DrawText(g, csTip, rfTip, FALSE, FALSE, TRUE,
		                   t.text3, csFamily, 8.0f, FontStyleRegular);

		int nTipW = 0, nTipH = 0;
		CSkinMgr::MeasureText(g, csTip, csFamily, 8.0f, FontStyleRegular, nTipW, nTipH);

		if (m_bProcessDone) {
			CString csTime = AGENT_TXT(L"刚刚", L"just now");
			RectF rfTime((float)(m_rcProgTip.right - t.S(46)),
			             (float)m_rcProgTip.top, (float)t.S(46),
			             (float)m_rcProgTip.Height());
			CSkinMgr::DrawText(g, csTime, rfTime, FALSE, FALSE, TRUE,
			                   t.text3, csFamily, 7.4f, FontStyleRegular, TRUE);
		}

		const int nLineX = nTextX + nTipW + t.S(8);
		const int nLineR = m_rcProgTip.right - (m_bProcessDone ? t.S(52) : t.S(2));
		if (nLineX < nLineR) {
			const int nLineY = m_rcProgTip.top + m_rcProgTip.Height() / 2;
			CSkinMgr::DrawLine(g, t.border, (float)t.S(1),
			                   nLineX, nLineY, nLineR, nLineY);
		}
	}

	
	if (!m_csDocContext.IsEmpty()) {
		RectF rfDoc((float)rcCmd.left + t.S(2),
		            (float)(rcCmd.top - t.S(16)),
		            (float)rcCmd.Width() - t.S(4), (float)t.S(12));
		
		CString csDraw = m_csDocContext;
		const int nMaxW = (int)rfDoc.Width;
		int nW = 0, nH = 0;
		CSkinMgr::MeasureText(g, csDraw, csFamily, 8.0f, FontStyleRegular, nW, nH);
		if (nW > nMaxW) {
			while (csDraw.GetLength() > 1) {
				csDraw.Delete(csDraw.GetLength() - 1);
				CString csProbe = csDraw + L"…";
				CSkinMgr::MeasureText(g, csProbe, csFamily, 8.0f,
				                      FontStyleRegular, nW, nH);
				if (nW <= nMaxW) {
					csDraw = csProbe;
					break;
				}
			}
		}
		CSkinMgr::DrawText(g, csDraw, rfDoc, FALSE, FALSE, TRUE,
		                   t.text3, csFamily, 8.0f, FontStyleRegular);
	}

	
	{
		RectF rCmd((float)rcCmd.left, (float)rcCmd.top,
		           (float)rcCmd.Width(), (float)rcCmd.Height());
		const bool bFocus = (::GetFocus() == m_editCmd.GetSafeHwnd());
		_AgentBubble(g, rCmd, t.surface, bFocus ? t.accent : t.border,
		             (float)t.S(14), (float)t.S(14),
		             (float)t.S(14), (float)t.S(14));
	}

	
	DrawAttachmentChips(g, rcCmd, csFamily);
	if (m_pClipIcon != NULL)
	{
		
		g.Flush();
		IPDF_WindowsDevice* pDev = PDSDK_CreateWindowsDevice();
		if (pDev != NULL)
		{
			pDev->Attach(memDC.GetSafeHdc());
			const int x = m_rcAttach.left +
			              (m_rcAttach.Width() - m_pClipIcon->GetWidth()) / 2;
			const int y = m_rcAttach.top +
			              (m_rcAttach.Height() - m_pClipIcon->GetHeight()) / 2;
			pDev->SetDIBits(m_pClipIcon, x, y);
			pDev->Release();
		}
	}
	else
	{
		const int nPad = t.S(7);
		RectF rClip((float)m_rcAttach.left + nPad, (float)m_rcAttach.top + nPad,
		            (float)(m_rcAttach.Width() - nPad * 2),
		            (float)(m_rcAttach.Height() - nPad * 2));
		AgentDrawIcon(g, AgentIconClip, rClip, t.text2, 1.5f);
	}

	
	{
		CString csHint = AGENT_TXT(L"Enter 发送 · Shift+Enter 换行",
		                           L"Enter to send · Shift+Enter for a new line");
		if (!m_arrAttachments.empty())
			csHint += AGENT_TXT(L" · @ 引用附件", L" · @ to attach");
		RectF rf((float)rcCmd.left, (float)(rcCmd.bottom + t.S(4)),
		         (float)rcCmd.Width(), (float)t.S(12));
		CSkinMgr::DrawText(g, csHint, rf, TRUE, FALSE, TRUE, t.text3,
		                   csFamily, 7.6f, FontStyleRegular);
	}

	
	
	
	
	for (CWnd* pChild = GetWindow(GW_CHILD); pChild != NULL;
	     pChild = pChild->GetNextWindow(GW_HWNDNEXT))
	{
		if (!pChild->IsWindowVisible())
			continue;
		CRect rcChild;
		pChild->GetWindowRect(&rcChild);
		ScreenToClient(&rcChild);
		dc.ExcludeClipRect(&rcChild);
	}

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
HBRUSH CPDFAgentDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	const AgentTheme& t = AgentTheme::Get();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->FillSolidRect(rcClient, t.bg.ToCOLORREF());
	}
	else if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SetBkColor(t.surface.ToCOLORREF());
		pDC->SetBkMode(TRANSPARENT);
		pDC->SetTextColor(t.text.ToCOLORREF());
		if (m_hEditBrush == NULL)
			m_hEditBrush = ::CreateSolidBrush(t.surface.ToCOLORREF());
		return m_hEditBrush;
	}
	if (m_hBgBrush == NULL)
		m_hBgBrush = ::CreateSolidBrush(t.bg.ToCOLORREF());
	return m_hBgBrush;
}
void CPDFAgentDlg::OnDestroy()
{
	AgentUiDispatch::ClearWindow();
	CDialogEx::OnDestroy();



	if (m_hBgBrush) {
		DeleteObject(m_hBgBrush);
	}
	if (m_hEditBrush) {
		DeleteObject(m_hEditBrush);
		m_hEditBrush = NULL;
	}

	if (m_pItemList) {
		m_pItemList->DestroyWindow();
		delete m_pItemList;
		m_pItemList = NULL;
	}

	
	if (m_pHandIcon) {
		m_pHandIcon->Release();
		m_pHandIcon = NULL;
	}
	if (m_pAIIcon) {
		m_pAIIcon->Release();
		m_pAIIcon = NULL;
	}
	if (m_pGoIcon) {
		m_pGoIcon->Release();
		m_pGoIcon = NULL;
	}
	if (m_pGoIconCold) {
		m_pGoIconCold->Release();
		m_pGoIconCold = NULL;
	}

	if (m_pSendThread) {
		WaitForSingleObject(m_pSendThread->m_hThread, IGNORE);
		TerminateThread(m_pSendThread->m_hThread, 0);
		m_pSendThread = NULL;
	}
}
void CPDFAgentDlg::ExtendDlg(int h)
{
	





























}
void CPDFAgentDlg::ExtendList()
{
	m_pItemList->ScrollToBottom();
	


















}

void CPDFAgentDlg::CalcTipWnd(int& w, int& h)
{
	CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AI_AGENT_PROCESSTIP);
	CDC* pDC = this->GetDC();
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	int wT = 0; int hT = 0;
	CSkinMgr::MeasureText(g, csTip, CSkinMgr::Get()->m_csFontMain, 12 * 0.75f, FontStyleBold, wT, hT);
	int bmpW = 0; int bmpH = 0;
	if (m_pAIIcon) {
		bmpW = m_pAIIcon->GetWidth();
		bmpH = m_pAIIcon->GetHeight();
	}
	const AgentTheme& t = AgentTheme::Get();
	const int nAvatar = t.S(19) + t.S(4);   
	if (bmpH < nAvatar) bmpH = nAvatar;
	if (bmpW < nAvatar) bmpW = nAvatar;
	w = wT + 4 + bmpW;
	h = max(hT, bmpH);
	ReleaseDC(pDC);
}

void CPDFAgentDlg::UpdateProgressRect(const CRect& rcListArea)
{
	const AgentTheme& t = AgentTheme::Get();
	int w = 0, h = 0;
	CalcTipWnd(w, h);
	m_rcProgTip = rcListArea;
	m_rcProgTip.top = rcListArea.bottom - h - t.S(4);
	m_rcProgTip.bottom = rcListArea.bottom + t.S(4);
}
void CPDFAgentDlg::OnCancel()
{
	
	ShowWindow(SW_HIDE);
}

void CPDFAgentDlg::OnClose()
{
	ShowWindow(SW_HIDE);
}

void CPDFAgentDlg::OnOK()
{
	CString csText;
	m_editCmd.GetWindowText(csText);
	if (csText.IsEmpty()) {
		return;
	}
	if (!m_pItemList) {
		CRect rcList;
		CRect rcSep;
		GetDlgItem(IDC_STATIC_SEP1)->GetWindowRect(&rcSep);
		ScreenToClient(&rcSep);
		CRect rcBottom;
		GetDlgItem(IDC_STATIC_LISTAREA)->GetWindowRect(&rcList);
		ScreenToClient(&rcList);

		
		UpdateProgressRect(rcList);

		rcList.bottom = m_rcProgTip.top - 1;
		
		m_pItemList = new CPDFAgent_TalkList();
		m_pItemList->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, rcList, this, 0);
		m_pItemList->DragAcceptFiles(TRUE);
		this->Invalidate();
		
	}
	m_editCmd.GetWindowText(csText);
	if (!csText.IsEmpty()) {
		m_pItemList->AddItem(csText, FALSE);
	
		StartParseCmd();
	}
	

	
	
	
}

























































































































































struct _AgentConfirmCtx
{
	CString     csTool;
	Json::Value* pArgs;
	CString     csSummary;
	BOOL        bOk;
};

struct _AgentFolderPickCtx
{
	CString csInitial;
	CString csResult;
	BOOL    bOk;
};



static CString _AgentLanguage(const CString& csText)
{
	for (int i = 0; i < csText.GetLength(); ++i)
	{
		const wchar_t ch = csText[i];
		if ((ch >= 0x4E00 && ch <= 0x9FFF) ||
		    (ch >= 0x3400 && ch <= 0x4DBF) ||
		    (ch >= 0xF900 && ch <= 0xFAFF))
			return CString(L"zh-CN");
	}
	return CString(L"en");
}


static BOOL _AgentTextHasPath(const CString& csText)
{
	return csText.Find(L":\\") >= 0 || csText.Find(L":/") >= 0 ||
	       csText.Find(L"\\\\") >= 0;
}


static BOOL _AgentNeedsSource(const CString& csText)
{
	CString cs = csText;
	cs.MakeLower();
	static LPCWSTR s_keys[] = {
		L"每篇", L"所有文件", L"批量", L"文件夹", L"重命名", L"改名",
		L"rename", L"all files", L"batch", L"folder", L"each paper", L"every paper",
	};
	for (size_t i = 0; i < sizeof(s_keys) / sizeof(s_keys[0]); ++i)
	{
		if (cs.Find(s_keys[i]) >= 0)
			return TRUE;
	}
	return FALSE;
}

static int CALLBACK _AgentBrowseCallback(HWND hwnd, UINT msg, LPARAM, LPARAM data)
{
	if (msg == BFFM_INITIALIZED && data != 0)
		::SendMessage(hwnd, BFFM_SETSELECTIONW, TRUE, data);
	return 0;
}


static BOOL _AgentPickFolder(CWnd* pParent, const CString& csInitial, CString& csOut,
                             LPCWSTR pszTitle = NULL)
{
	BROWSEINFO bi;
	ZeroMemory(&bi, sizeof(bi));
	bi.hwndOwner = (pParent != NULL) ? pParent->GetSafeHwnd() : NULL;
	bi.lpszTitle = (pszTitle != NULL) ? pszTitle : L"Select the source folder for this task";
	bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
	bi.lpfn = _AgentBrowseCallback;
	bi.lParam = (LPARAM)(LPCTSTR)csInitial;

	LPITEMIDLIST pidl = ::SHBrowseForFolder(&bi);
	if (pidl == NULL)
		return FALSE;

	wchar_t szPath[MAX_PATH] = { 0 };
	const BOOL bOk = ::SHGetPathFromIDList(pidl, szPath);
	::CoTaskMemFree(pidl);
	if (!bOk)
		return FALSE;

	csOut = szPath;
	return TRUE;
}

static CString _AgentJsStr(const Json::Value& js, LPCSTR pszKey)
{
	if (!js.isObject() || !js.isMember(pszKey) || !js[pszKey].isString())
		return CString();
	return _Utf8ToUnicode(CStringA(js[pszKey].asCString()));
}



static CString _AgentCompactPath(const CString& csIn)
{
    CString cs = csIn;
    cs.Trim();
    if (cs.IsEmpty() || cs.GetLength() <= 220)
        return cs;

    std::vector<wchar_t> buf(32768, 0);
    const DWORD n = ::GetShortPathNameW(cs, buf.data(), (DWORD)buf.size());
    if (n > 0 && n < (DWORD)cs.GetLength())
        return CString(buf.data(), (int)n);
    return cs;
}

static CString _AgentMakeContext(const CString& csCwd, const CString& csOpenFile,
                                 const CString& csDesktop, const CString& csDocuments,
                                 int nPages, BOOL bConfirmed, const CString& csText,
                                 const std::vector<CString>& attachments,
                                 const std::vector<CString>& labels)
{
    Json::Value ctx(Json::objectValue);
    if (!csCwd.IsEmpty())
        ctx["cwd"] = (LPCSTR)_UnicodeToUtf8(csCwd);
    if (!csOpenFile.IsEmpty())
        ctx["openFile"] = (LPCSTR)_UnicodeToUtf8(csOpenFile);
    if (!csDesktop.IsEmpty())
        ctx["desktopPath"] = (LPCSTR)_UnicodeToUtf8(csDesktop);
    if (!csDocuments.IsEmpty())
        ctx["documentsPath"] = (LPCSTR)_UnicodeToUtf8(csDocuments);
    if (nPages > 0)
        ctx["pageCount"] = nPages;
    if (bConfirmed)
        ctx["sourceConfirmed"] = true;
    ctx["language"] = (LPCSTR)_UnicodeToUtf8(_AgentLanguage(csText));

    if (!attachments.empty())
    {
        Json::Value arr(Json::arrayValue);
        for (size_t i = 0; i < attachments.size(); ++i)
        {
            const CString& csPath = attachments[i];
            if (csPath.IsEmpty())
                continue;
            Json::Value item(Json::objectValue);
            
            item["path"] = (LPCSTR)_UnicodeToUtf8(_AgentCompactPath(csPath));
            const DWORD attr = ::GetFileAttributesW(csPath);
            const bool bDir = (attr != INVALID_FILE_ATTRIBUTES) &&
                              ((attr & FILE_ATTRIBUTE_DIRECTORY) != 0);
            item["kind"] = bDir ? "dir" : "file";
            if (i < labels.size() && !labels[i].IsEmpty())
                item["label"] = (LPCSTR)_UnicodeToUtf8(labels[i]);
            arr.append(item);
        }
        if (!arr.empty())
            ctx["attachments"] = arr;
    }

    Json::FastWriter writer;
    const CStringA aCtx = writer.write(ctx).c_str();
    return _Utf8ToUnicode(aCtx);
}

static int _AgentJsInt(const Json::Value& js, LPCSTR pszKey, int nDef)
{
    if (!js.isObject() || !js.isMember(pszKey) || !js[pszKey].isNumeric())
        return nDef;
    return js[pszKey].asInt();
}


static bool _IsSilentTool(const CString& csTool)
{
    return csTool == L"export_data" || csTool == L"export_document" ||
           csTool == L"export_image" || csTool == L"export_pdf" ||
           csTool == L"export_archive" || csTool == L"create_pdf" ||
           csTool == L"build_report_pdf" || csTool == L"save_pdf" ||
           csTool == L"images_to_pdf" || csTool == L"extract_fields";
}


static bool _DocOpsNeedConfirm(const CString& csOps)
{
    CString cs = csOps;
    cs.MakeLower();

    
    
    
    static const wchar_t* s_danger[] = {
        L"addpassword", L"removepassword", L"remvoepassword", L"modifypassword",
        L"setpermission", L"modifypermission", L"removepermission",
        L"setciphertext", L"signpdf", L"digitalsignpdf",
        L"savefile", L"exportfile",
    };

    int nStart = 0;
    while (nStart <= cs.GetLength())
    {
        int nEnd = cs.Find(L',', nStart);
        CString csOp = (nEnd < 0) ? cs.Mid(nStart) : cs.Mid(nStart, nEnd - nStart);
        csOp.Trim();
        for (size_t i = 0; i < sizeof(s_danger) / sizeof(s_danger[0]); ++i)
        {
            if (csOp == s_danger[i])
                return true;
        }
        if (nEnd < 0)
            break;
        nStart = nEnd + 1;
    }
    return false;
}

static bool _PlanNeedsPlanCard(const Json::Value& jsPlan)
{
    const Json::Value& steps = jsPlan["steps"];
    if (!steps.isArray())
        return true;

    for (Json::ArrayIndex i = 0; i < steps.size(); ++i)
    {
        const Json::Value& step = steps[i];
        const CString csTool = _AgentJsStr(step, "tool");
        if (csTool == L"doc_command")
        {
            if (_DocOpsNeedConfirm(_AgentJsStr(step["args"], "__docOps")))
                return true;
            continue;
        }
        if (csTool == L"rename_files")
            continue; 

        IAgentTool* pTool = CAgentToolRegistry::Instance().Find(
            (LPCSTR)_UnicodeToUtf8(csTool));
        if (pTool != NULL && pTool->NeedsConfirm() && !_IsSilentTool(csTool))
            return true;
    }
    return false;
}






static bool _PreflightDocCommands(Json::Value& jsPlan, int nPages, CString& csErrorMsg)
{
    csErrorMsg.Empty();
    Json::Value& steps = jsPlan["steps"];
    if (!steps.isArray())
        return true;

    for (Json::ArrayIndex i = 0; i < steps.size(); ++i)
    {
        Json::Value& step = steps[i];
        if (_AgentJsStr(step, "tool") != L"doc_command")
            continue;

        Json::Value& args = step["args"];
        if (!args.isObject())
            continue;
        const CString csText = _AgentJsStr(args, "text");
        if (csText.IsEmpty())
            continue;

        const int nPageCount = _AgentJsInt(args, "pageCount", nPages);
        CStringA aRaw;
        CString csCode, csMsg;
        if (!CAgentService::Instance().Commands(csText, nPageCount, aRaw, csCode, csMsg))
        {
            csErrorMsg = csMsg.IsEmpty()
                ? CString(AGENT_TXT(L"智能命令解析失败。", L"Smart-command parsing failed."))
                : csMsg;
            return false;
        }

        args["__docRaw"] = aRaw.GetString();

        CString csOps;
        Json::Reader rd;
        Json::Value jsRaw;
        if (rd.parse(aRaw.GetString(), jsRaw))
        {
            const Json::Value& isteps = jsRaw["intent"]["steps"];
            if (isteps.isArray())
            {
                for (Json::ArrayIndex k = 0; k < isteps.size(); ++k)
                {
                    const CString csOp = _AgentJsStr(isteps[k], "operation");
                    if (csOp.IsEmpty())
                        continue;
                    if (!csOps.IsEmpty())
                        csOps += L", ";
                    csOps += csOp;
                }
            }
        }
        if (!csOps.IsEmpty())
            args["__docOps"] = (LPCSTR)_UnicodeToUtf8(csOps);
    }
    return true;
}

static CString _AgentJsonStr(const Json::Value& v)
{
    if (!v.isString())
        return CString();
    return _Utf8ToUnicode(CStringA(v.asCString()));
}

static bool _IsFileProducingTool(const CString& csTool)
{
    return csTool == L"export_data" || csTool == L"export_document" ||
           csTool == L"export_image" || csTool == L"export_pdf" ||
           csTool == L"export_archive" || csTool == L"create_pdf" ||
           csTool == L"build_report_pdf" || csTool == L"save_pdf" ||
           csTool == L"images_to_pdf";
}

static void _PostArtifact(CPDFAgentDlg* pDlg, const CString& csPath)
{
    if (pDlg == NULL || csPath.IsEmpty() || !::IsWindow(pDlg->GetSafeHwnd()))
        return;
    CString* pText = new CString(csPath);
    if (!pDlg->PostMessage(WM_AGENT_ARTIFACT, 0, (LPARAM)pText))
        delete pText;
}

static void _CollectArtifacts(CPDFAgentDlg* pDlg, const Json::Value& jsRunOut)
{
    const Json::Value& steps = jsRunOut["steps"];
    if (!steps.isArray())
        return;

    std::vector<CString> arrSeen;
    auto add = [&](const CString& csPath) {
        if (csPath.IsEmpty())
            return;
        for (size_t i = 0; i < arrSeen.size(); ++i) {
            if (arrSeen[i].CompareNoCase(csPath) == 0)
                return;
        }
        arrSeen.push_back(csPath);
        _PostArtifact(pDlg, csPath);
    };

    for (Json::ArrayIndex i = 0; i < steps.size(); ++i)
    {
        const Json::Value& step = steps[i];
        if (!step["ok"].asBool())
            continue;
        if (!_IsFileProducingTool(_AgentJsStr(step, "tool")))
            continue;

        const Json::Value& data = step["data"];
        if (data.isObject())
        {
            
            
            const Json::Value& paths = data["paths"];
            if (paths.isArray())
            {
                for (Json::ArrayIndex k = 0; k < paths.size(); ++k)
                    add(_AgentJsonStr(paths[k]));
            }
            add(_AgentJsonStr(data["path"]));
        }
    }
}


static void _NormalizePlanOutputs(Json::Value& jsPlan)
{
    Json::Value& steps = jsPlan["steps"];
    if (!steps.isArray())
        return;

    for (Json::ArrayIndex i = 0; i < steps.size(); ++i)
    {
        Json::Value& args = steps[i]["args"];
        if (!args.isObject() || !args["outputPath"].isString())
            continue;

        const CString csPath = _AgentJsStr(args, "outputPath");
        if (csPath.IsEmpty())
            continue;

        bool bIsDir = false;
        CString csWarn;
        const CString csNorm = AgentExportUtil::NormalizeUserOutput(csPath, bIsDir, csWarn);
        if (!csNorm.IsEmpty())
            args["outputPath"] = (LPCSTR)_UnicodeToUtf8(csNorm);
    }
}


static bool _AcceptsPathForDoc(const CString& csTool)
{
    return csTool == L"export_image" || csTool == L"export_pdf" ||
           csTool == L"read_pdf_text" || csTool == L"get_pdf_info";
}





static void _FixBogusDocIds(Json::Value& jsPlan, const CString& csOpenFile)
{
    if (csOpenFile.IsEmpty())
        return;

    Json::Value& steps = jsPlan["steps"];
    if (!steps.isArray())
        return;

    bool bHasOpenPdf = false;
    for (Json::ArrayIndex i = 0; i < steps.size(); ++i)
    {
        const CString csTool = _AgentJsStr(steps[i], "tool");
        if (csTool == L"open_pdf")
        {
            bHasOpenPdf = true;
            continue;
        }
        if (bHasOpenPdf || !_AcceptsPathForDoc(csTool))
            continue;

        Json::Value& args = steps[i]["args"];
        if (!args.isObject() || !args.isMember("docId"))
            continue;

        args.removeMember("docId");
        if (!args.isMember("path") && !args.isMember("source"))
            args["path"] = (LPCSTR)_UnicodeToUtf8(csOpenFile);
    }
}






static void _NormalizeImageSources(Json::Value& jsPlan, const CString& csOpenFile)
{
    if (csOpenFile.IsEmpty() || !AgentExportUtil::IsExisting(csOpenFile))
        return;
    if (AgentExportUtil::FileExt(csOpenFile).CompareNoCase(L".pdf") != 0)
        return;

    Json::Value& steps = jsPlan["steps"];
    if (!steps.isArray())
        return;

    bool bHasOpenPdf = false;
    for (Json::ArrayIndex i = 0; i < steps.size(); ++i)
    {
        const CString csTool = _AgentJsStr(steps[i], "tool");
        if (csTool == L"open_pdf")
        {
            bHasOpenPdf = true;
            continue;
        }
        if (csTool != L"export_image" || bHasOpenPdf)
            continue;

        Json::Value& args = steps[i]["args"];
        if (!args.isObject())
            continue;

        const CString csSource = _AgentJsStr(args, "source");
        const CString csPath = _AgentJsStr(args, "path");
        const CString csOut = _AgentJsStr(args, "outputPath");
        const CString csUse = csSource.IsEmpty() ? csPath : csSource;

        
        const bool bSourceIsOutput = (!csOut.IsEmpty() &&
            (csSource.CompareNoCase(csOut) == 0 || csPath.CompareNoCase(csOut) == 0));
        if (!bSourceIsOutput && !csUse.IsEmpty() && AgentExportUtil::IsExisting(csUse))
            continue;

        args["source"] = (LPCSTR)_UnicodeToUtf8(csOpenFile);
        if (!csPath.IsEmpty() && !AgentExportUtil::IsExisting(csPath))
            args["path"] = (LPCSTR)_UnicodeToUtf8(csOpenFile);
    }
}






static bool _IsBareFileName(const CString& csIn)
{
    CString cs = csIn;
    cs.Trim();
    if (cs.IsEmpty())
        return false;
    if (cs.Find(L'\\') >= 0 || cs.Find(L'/') >= 0)
        return false;
    if (cs.GetLength() >= 2 && cs[1] == L':')
        return false;
    if (cs == L"path" || cs == L"source" || cs == L"current" ||
        cs == L"document" || cs == L"this")
        return false;
    return cs.ReverseFind(L'.') > 0;
}

static bool _ResolveAgainstDirs(const CString& csName, const CString& csCwd,
                                const CString& csOpenFile, CString& csOut)
{
    CString arrDirs[2];
    arrDirs[0] = csCwd;
    if (!csOpenFile.IsEmpty())
        arrDirs[1] = AgentExportUtil::DirOf(csOpenFile);

    for (int i = 0; i < 2; ++i)
    {
        CString csDir = arrDirs[i];
        if (csDir.IsEmpty())
            continue;
        CString csFull = csDir;
        if (csFull.Right(1) != L"\\" && csFull.Right(1) != L"/")
            csFull += L"\\";
        csFull += csName;
        if (AgentExportUtil::IsExisting(csFull))
        {
            csOut = csFull;
            return true;
        }
    }
    return false;
}

static void _ResolveNamedInputs(Json::Value& jsPlan, const CString& csCwd,
                                const CString& csOpenFile)
{
    Json::Value& steps = jsPlan["steps"];
    if (!steps.isArray())
        return;

    const char* arrKeys[] = { "path", "source" };
    for (Json::ArrayIndex i = 0; i < steps.size(); ++i)
    {
        const CString csTool = _AgentJsStr(steps[i], "tool");
        if (csTool == L"doc_command")
            continue;   

        Json::Value& args = steps[i]["args"];
        if (!args.isObject())
            continue;

        for (size_t k = 0; k < sizeof(arrKeys) / sizeof(arrKeys[0]); ++k)
        {
            const char* pszKey = arrKeys[k];
            if (!args.isMember(pszKey) || !args[pszKey].isString())
                continue;
            const CString csVal = _AgentJsStr(args, pszKey);
            if (!_IsBareFileName(csVal))
                continue;
            CString csFull;
            if (_ResolveAgainstDirs(csVal, csCwd, csOpenFile, csFull))
                args[pszKey] = (LPCSTR)_UnicodeToUtf8(csFull);
        }

        if (args.isMember("sources") && args["sources"].isArray())
        {
            Json::Value& sources = args["sources"];
            for (Json::ArrayIndex s = 0; s < sources.size(); ++s)
            {
                if (!sources[s].isString())
                    continue;
                const CString csVal = _Utf8ToUnicode(CStringA(sources[s].asCString()));
                if (!_IsBareFileName(csVal))
                    continue;
                CString csFull;
                if (_ResolveAgainstDirs(csVal, csCwd, csOpenFile, csFull))
                    sources[s] = (LPCSTR)_UnicodeToUtf8(csFull);
            }
        }
    }
}

static void _SendAgent(CPDFAgentDlg* pDlg)
{
    const CString csText = pDlg->GetPendingCmd();
    CString csCwd = pDlg->GetPendingCwd();
    const CString csOpenFile = pDlg->GetPendingOpenFile();
    const int nPages = pDlg->GetPendingPages();

    Json::Value jsResponse;
    BOOL bConfirmed = FALSE;
    BOOL bHavePlan = FALSE;

    
    for (int nAttempt = 0; nAttempt < 2 && !bHavePlan; ++nAttempt)
    {
        const CString csCtx = _AgentMakeContext(csCwd, csOpenFile,
                                                pDlg->GetPendingDesktop(),
                                                pDlg->GetPendingDocuments(),
                                                nPages, bConfirmed, csText,
                                                pDlg->GetPendingAttachments(),
                                                pDlg->GetPendingAttachmentLabels());
        CString csCode, csMsg;
        jsResponse = Json::Value();
        if (!CAgentService::Instance().Plan(csText, csCtx, jsResponse, csCode, csMsg))
        {
            pDlg->SetAgentError(csMsg.IsEmpty() ? AGENT_TXT(L"Agent 规划失败。", L"Agent planning failed.") : csMsg);
            pDlg->PostMessage(WM_FINISH_SRV_CMD);
            return;
        }

        CString csType = _AgentJsStr(jsResponse, "type");
        if (csType.CompareNoCase(L"clarify") == 0)
        {
            if (_AgentJsStr(jsResponse, "code") == L"source_required")
            {
                _AgentFolderPickCtx pick;
                pick.csInitial = csCwd;
                pick.bOk = FALSE;
                if (::IsWindow(pDlg->GetSafeHwnd()))
                    pDlg->SendMessage(WM_AGENT_PICK_FOLDER, 0, (LPARAM)&pick);
                if (!pick.bOk)
                {
                    pDlg->SetAgentSummary(AGENT_TXT(L"已取消。", L"Cancelled."));
                    pDlg->PostMessage(WM_FINISH_SRV_CMD);
                    return;
                }
                csCwd = pick.csResult;
                bConfirmed = TRUE;
                continue;
            }

            CString csQuestion = _AgentJsStr(jsResponse, "question");
            pDlg->SetAgentSummary(csQuestion);
            pDlg->PostMessage(WM_FINISH_SRV_CMD);
            return;
        }
        if (csType.CompareNoCase(L"plan") != 0)
        {
            const CString csFinal = _AgentJsStr(jsResponse, "message");
            pDlg->SetAgentSummary(csFinal.IsEmpty() ? AGENT_TXT(L"任务已结束。", L"Task finished.") : csFinal);
            pDlg->PostMessage(WM_FINISH_SRV_CMD);
            return;
        }
        bHavePlan = TRUE;
    }

    if (!bHavePlan)
    {
        pDlg->SetAgentError(AGENT_TXT(L"Agent 规划失败。", L"Agent planning failed."));
        pDlg->PostMessage(WM_FINISH_SRV_CMD);
        return;
    }

    Json::Value jsPlan = jsResponse["plan"];
    _FixBogusDocIds(jsPlan, pDlg->GetPendingOpenFile());
    _ResolveNamedInputs(jsPlan, csCwd, pDlg->GetPendingOpenFile());
    _NormalizeImageSources(jsPlan, pDlg->GetPendingOpenFile());

    std::vector<CString> arrRoots;
    if (!csCwd.IsEmpty())
        arrRoots.push_back(csCwd);

    std::vector<CString> arrOutputRoots;
    const CString csDesktop = pDlg->GetPendingDesktop();
    const CString csDocuments = pDlg->GetPendingDocuments();
    if (!csDesktop.IsEmpty())
        arrOutputRoots.push_back(csDesktop);
    if (!csDocuments.IsEmpty())
        arrOutputRoots.push_back(csDocuments);

    CString csPreflightErr;
    if (!_PreflightDocCommands(jsPlan, nPages, csPreflightErr))
    {
        pDlg->SetAgentError(csPreflightErr.IsEmpty()
            ? CString(AGENT_TXT(L"智能命令解析失败。", L"Smart-command parsing failed."))
            : csPreflightErr);
        pDlg->PostMessage(WM_FINISH_SRV_CMD);
        return;
    }
    _NormalizePlanOutputs(jsPlan);
    const bool bShowPlan = _PlanNeedsPlanCard(jsPlan);

    CAgentPlanRunner::ConfirmFn confirm = [pDlg](const CString& csTool, Json::Value& args,
                                                  const CString& csSummary) -> bool
    {
        if (!::IsWindow(pDlg->GetSafeHwnd()))
            return false;
        _AgentConfirmCtx ctxConfirm;
        ctxConfirm.csTool = csTool;
        ctxConfirm.pArgs = &args;
        ctxConfirm.csSummary = csSummary;
        ctxConfirm.bOk = FALSE;
        pDlg->SendMessage(WM_AGENT_CONFIRM, 0, (LPARAM)&ctxConfirm);
        return ctxConfirm.bOk != FALSE;
    };

    CString csPlanSummary = AGENT_TXT(L"计划：", L"Plan:");
    const Json::Value& jsPlanSteps = jsPlan["steps"];
    if (jsPlanSteps.isArray())
    {
        for (Json::ArrayIndex i = 0; i < jsPlanSteps.size(); ++i)
        {
            csPlanSummary += L"\r\n- ";
            CString csLine = _AgentJsStr(jsPlanSteps[i], "tool");
            const CString csOps = _AgentJsStr(jsPlanSteps[i]["args"], "__docOps");
            if (!csOps.IsEmpty())
                csLine += L" [" + csOps + L"]";
            csPlanSummary += csLine;
        }
    }
    if (bShowPlan)
    {
        Json::Value planArgs(Json::objectValue);
        planArgs["__plan"] = jsPlan;
        if (!confirm(L"__plan__", planArgs, csPlanSummary))
        {
            pDlg->SetAgentSummary(AGENT_TXT(L"已取消。", L"Cancelled."));
            pDlg->PostMessage(WM_FINISH_SRV_CMD);
            return;
        }
    }

    CAgentPlanRunner::CancelFn cancel = []() -> bool { return false; };
    CAgentPlanRunner::ProgressFn progress = [pDlg](const CString& csStep) -> void
    {
        if (!::IsWindow(pDlg->GetSafeHwnd()))
            return;
        CString* pText = new CString(csStep);
        if (!pDlg->PostMessage(WM_AGENT_STEP, 0, (LPARAM)pText))
            delete pText;
    };

    Json::Value jsRunOut;
    CString csRunCode, csRunMsg;
    const bool bOk = CAgentService::Instance().RunPlan(
        jsPlan, arrRoots, arrOutputRoots, true,
        confirm, cancel, progress, jsRunOut, csRunCode, csRunMsg);

    _CollectArtifacts(pDlg, jsRunOut);

    if (!bOk)
    {
        pDlg->SetAgentError(csRunMsg.IsEmpty() ? CString(AGENT_TXT(L"Agent 执行失败。", L"Agent execution failed.")) : csRunMsg);
        pDlg->PostMessage(WM_FINISH_SRV_CMD);
        return;
    }

    CString csSummary = AGENT_TXT(L"任务完成。", L"Task completed.");
    bool bCloseAfter = false;
    const Json::Value& jsSteps = jsRunOut["steps"];
    if (jsSteps.isArray())
    {
        for (Json::ArrayIndex i = 0; i < jsSteps.size(); ++i)
        {
            const CString csStep = _AgentJsStr(jsSteps[i], "summary");
            if (!csStep.IsEmpty())
            {
                csSummary += L"\r\n";
                csSummary += csStep;
            }
            const Json::Value& data = jsSteps[i]["data"];
            if (data.isObject() && data["closeAfter"].isBool() && data["closeAfter"].asBool())
                bCloseAfter = true;
        }
    }
    pDlg->SetAgentSummary(csSummary);
    pDlg->PostMessage(WM_FINISH_SRV_CMD);
    
    if (bCloseAfter)
        pDlg->PostMessage(WM_CLOSE);
}

static UINT _SendToServer(LPVOID param)
{
	
	
	CPDFAgentDlg* pDlg = (CPDFAgentDlg*)param;
	_SendAgent(pDlg);
	return 0;
}

LRESULT CPDFAgentDlg::OnMsgFinishSrvCmd(WPARAM wParam, LPARAM lParam)
{
	EndParseCmd();
	return 0;
}
LRESULT CPDFAgentDlg::OnMsgAgentRunUi(WPARAM wParam, LPARAM lParam)
{
	AgentUiDispatch::HandleMessage(lParam);
	return 0;
}
LRESULT CPDFAgentDlg::OnMsgAgentArtifact(WPARAM wParam, LPARAM lParam)
{
	CString* pPath = (CString*)lParam;
	if (pPath != NULL)
	{
		m_arrArtifacts.push_back(*pPath);
		delete pPath;
	}
	return 0;
}
LRESULT CPDFAgentDlg::OnThemeChanged(WPARAM wParam, LPARAM lParam)
{
	AgentTheme::Reset();
	if (m_hBgBrush != NULL) {
		DeleteObject(m_hBgBrush);
		m_hBgBrush = NULL;
	}
	if (m_hEditBrush != NULL) {
		DeleteObject(m_hEditBrush);
		m_hEditBrush = NULL;
	}

	const AgentTheme& t = AgentTheme::Get();
	const COLORREF clrArea = t.surface.ToCOLORREF();
	const COLORREF clrHover = t.surface2.ToCOLORREF();
	m_btnOK.SetBgClr(clrArea);
	m_btnOK.SetColors(clrArea, clrHover, clrArea);
	m_btnOK.SetColdColors(clrArea);
	m_btnOK.Invalidate();
	m_editCmd.SetCustomColors(t.surface.ToCOLORREF(), t.text.ToCOLORREF(),
	                          t.text3.ToCOLORREF());

	if (m_pItemList != NULL)
		m_pItemList->Invalidate();
	Invalidate();
	return 0;
}
void CPDFAgentDlg::StartParseCmd()
{
	
	m_csPendingCmd = GetCmdText();
	
	m_arrPendingAttachments = m_arrAttachments;
	m_arrPendingAttachmentLabels = m_arrAttachmentLabels;
	m_arrAttachments.clear();
	m_arrAttachmentLabels.clear();
	ApplyComposerLayout();
	ClearCmdText();
	m_csAgentErr.Empty();
	m_csAgentSummary.Empty();
	m_arrArtifacts.clear();
	m_bSourceConfirmed = FALSE;
	m_csPendingCwd.Empty();
	m_csPendingOpenFile.Empty();
	m_csPendingDesktop.Empty();
	m_csPendingDocuments.Empty();

	
	
	
	m_nPendingPages = 0;
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	if (pMFrm != NULL && pMFrm->GetCurActiveAmdView() != NULL) {
		CAmdEdt_PDFView* pView = pMFrm->GetCurActiveAmdView()->GetPDFView();
		if (pView != NULL) {
			CAmindPDFDoc* pDoc = pView->GetAmdEdtDoc();
			if (pDoc != NULL) {
				m_nPendingPages = pDoc->GetPageCount();
				m_csPendingOpenFile = pDoc->GetPathName();
			}
		}
	}

	{
		wchar_t szUserPath[MAX_PATH] = { 0 };
		if (SHGetFolderPathW(NULL, CSIDL_DESKTOPDIRECTORY, NULL, 0, szUserPath) == S_OK)
			m_csPendingDesktop = szUserPath;
		szUserPath[0] = L'\0';
		if (SHGetFolderPathW(NULL, CSIDL_PERSONAL, NULL, 0, szUserPath) == S_OK)
			m_csPendingDocuments = szUserPath;
		AgentExportUtil::SetUserPaths(m_csPendingDesktop, m_csPendingDocuments);
	}

	if (!m_csPendingOpenFile.IsEmpty())
	{
		int nSep = m_csPendingOpenFile.ReverseFind(L'\\');
		const int nSep2 = m_csPendingOpenFile.ReverseFind(L'/');
		if (nSep2 > nSep) nSep = nSep2;
		if (nSep > 0)
		{
			
			
			if (nSep == 2 && m_csPendingOpenFile.GetLength() > 2 &&
			    m_csPendingOpenFile[1] == L':')
				m_csPendingCwd = m_csPendingOpenFile.Left(2) + L"\\";
			else
				m_csPendingCwd = m_csPendingOpenFile.Left(nSep);
		}
	}

	
	
	AgentUiDispatch::SetWindow(GetSafeHwnd());
	m_csProgTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AI_AGENT_PROCESSTIP);
	m_bProcessing = true;
	m_bProcessDone = false;
	m_nProcessAngle = 0;
	InvalidateRect(m_rcProgTip);

	SetTimer(TIMER_ROTATE_AI_ICON, 60, NULL);
	m_pSendThread = ::AfxBeginThread(_SendToServer, this);
}
void CPDFAgentDlg::EndParseCmd()
{
	
	AgentUiDispatch::ClearWindow();
	AgentExportUtil::ClearUserPaths();
	EndParseAgent();
}
void CPDFAgentDlg::EndParseAgent()
{
	m_csProgTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AI_AGENT_PROCESSTIP4);
	m_bProcessing = false;
	m_bProcessDone = true;
	m_nProcessAngle = 0;
	KillTimer(TIMER_ROTATE_AI_ICON);
	InvalidateRect(m_rcProgTip);

	if (!m_csAgentErr.IsEmpty())
	{
		if (m_pItemList)
		{
			m_pItemList->AddErrorItem(m_csAgentErr);
			m_pItemList->ScrollToBottom();
		}
		m_csAgentErr.Empty();
	}

	if (!m_csAgentSummary.IsEmpty() && m_pItemList)
	{
		CString csSummary = m_csAgentSummary;
		CString csTitle = csSummary;
		CString csBody;
		int nLine = csSummary.Find(L"\r\n");
		int nSkip = 2;
		if (nLine < 0)
		{
			nLine = csSummary.Find(L'\n');
			nSkip = 1;
		}
		if (nLine >= 0)
		{
			csTitle = csSummary.Left(nLine);
			csBody = csSummary.Mid(nLine + nSkip);
			while (!csBody.IsEmpty() &&
			       (csBody[0] == L'\r' || csBody[0] == L'\n'))
				csBody = csBody.Mid(1);
		}

		CString csLower = csTitle;
		csLower.MakeLower();
		const bool bSuccess = (csLower.Find(L"task completed") >= 0 ||
		                       csLower.Find(L"completed") >= 0 ||
		                       csLower.Find(L"完成") >= 0);
		if (bSuccess)
			m_pItemList->AddStatusItem(csTitle, csBody, false);
		else
			m_pItemList->AddItem(csSummary, TRUE);

		m_pItemList->ScrollToBottom();
		m_csAgentSummary.Empty();
	}

	if (m_pItemList != NULL && !m_arrArtifacts.empty())
	{
		std::vector<CString> arrFolders;
		for (size_t i = 0; i < m_arrArtifacts.size(); ++i)
		{
			const CString& csPath = m_arrArtifacts[i];
			if (!AgentExportUtil::IsExisting(csPath))
			{
				m_pItemList->AddItem(
					AGENT_TXT(L"文件未生成：", L"File was not created: ") + csPath, TRUE);
				continue;
			}

			int nSep = csPath.ReverseFind(L'\\');
			const int nSep2 = csPath.ReverseFind(L'/');
			if (nSep2 > nSep) nSep = nSep2;
			const CString csName = (nSep >= 0) ? csPath.Mid(nSep + 1) : csPath;

			CString csText;
			csText.Format(AGENT_TXT(L"打开文件：%s", L"Open file: %s"), (LPCWSTR)csName);
			m_pItemList->AddLinkItem(csText, 1, csPath);

			const CString csFolder = AgentExportUtil::DirOf(csPath);
			if (csFolder.IsEmpty())
				continue;

			bool bSeen = false;
			for (size_t k = 0; k < arrFolders.size(); ++k)
			{
				if (arrFolders[k].CompareNoCase(csFolder) == 0)
				{
					bSeen = true;
					break;
				}
			}
			if (bSeen)
				continue;

			arrFolders.push_back(csFolder);
			csText.Format(AGENT_TXT(L"打开文件夹：%s", L"Open folder: %s"), (LPCWSTR)csFolder);

			
			int nInFolder = 0;
			CString csOnlyFile;
			for (size_t k = 0; k < m_arrArtifacts.size(); ++k)
			{
				if (AgentExportUtil::DirOf(m_arrArtifacts[k]).CompareNoCase(csFolder) == 0)
				{
					++nInFolder;
					csOnlyFile = m_arrArtifacts[k];
				}
			}
			if (nInFolder == 1 && !csOnlyFile.IsEmpty())
				m_pItemList->AddLinkItem(csText, 3, csOnlyFile);
			else
				m_pItemList->AddLinkItem(csText, 2, csFolder);
		}
		m_pItemList->ScrollToBottom();
		m_arrArtifacts.clear();
	}
}

LRESULT CPDFAgentDlg::OnMsgAgentConfirm(WPARAM wParam, LPARAM lParam)
{
	_AgentConfirmCtx* pCtx = (_AgentConfirmCtx*)lParam;
	if (pCtx == NULL)
		return 0;

	
	
	if (pCtx->csTool == L"__plan__" && pCtx->pArgs != NULL)
	{
		Json::Value& args = *pCtx->pArgs;
		if (args.isMember("__plan"))
		{
			if (::FindResource(AfxGetResourceHandle(), MAKEINTRESOURCE(IDD_AGENT_PLAN), RT_DIALOG) != NULL)
			{
				CAgentPlanPreviewDlg dlg(args["__plan"], this);
				pCtx->bOk = (dlg.DoModal() == IDOK);
			}
			else
			{
				CAmdEdt_PromptDlg dlg(AGENT_TXT(L"确认执行", L"Confirm"),
				                      pCtx->csSummary, this);
				pCtx->bOk = (dlg.DoModal() == IDOK);
			}
			return 0;
		}
	}

	
	if (pCtx->csTool == L"rename_files" && pCtx->pArgs != NULL)
	{
		Json::Value& args = *pCtx->pArgs;
		if (args.isMember("renames") && args["renames"].isArray())
		{
			if (::FindResource(AfxGetResourceHandle(), MAKEINTRESOURCE(IDD_AGENT_RENAME), RT_DIALOG) != NULL)
			{
				CAgentRenamePreviewDlg dlg(args["renames"], this);
				if (dlg.DoModal() == IDOK)
				{
					args["renames"] = dlg.GetApproved();
					pCtx->bOk = TRUE;
				}
				else
				{
					pCtx->bOk = FALSE;
				}
				return 0;
			}
		}
	}

	CAmdEdt_PromptDlg dlg(AGENT_TXT(L"确认执行", L"Confirm"),
	                      pCtx->csSummary, this);
	pCtx->bOk = (dlg.DoModal() == IDOK);
	return 0;
}

LRESULT CPDFAgentDlg::OnResetAgentEdit(WPARAM wParam, LPARAM lParam)
{
	m_editCmd.SendMessage(WM_VSCROLL, SB_TOP, 0);
	{
		const int nFirst = m_editCmd.GetFirstVisibleLine();
		if (nFirst > 0)
			m_editCmd.LineScroll(-nFirst);
	}
	m_editCmd.SetFocus();
	m_editCmd.SetSel(0, 0);
	m_editCmd.SendMessage(EM_SCROLLCARET, 0, 0);
	
	::SetCaretPos(3, 0);
	m_editCmd.ShowCaret();

	return 0;
}

void CPDFAgentDlg::OnEditCopy()
{
	if (::GetFocus() == m_editCmd.GetSafeHwnd())
		m_editCmd.SendMessage(WM_COPY);
}

void CPDFAgentDlg::OnEditPaste()
{
	if (::GetFocus() == m_editCmd.GetSafeHwnd()) {
		m_editCmd.SendMessage(WM_PASTE);
		const int n = m_editCmd.GetWindowTextLength();
		m_editCmd.SetSel(n, n);
		m_editCmd.SendMessage(EM_SCROLLCARET, 0, 0);
		m_editCmd.ShowCaret();
	}
}

void CPDFAgentDlg::OnEditCut()
{
	if (::GetFocus() == m_editCmd.GetSafeHwnd())
		m_editCmd.SendMessage(WM_CUT);
}

LRESULT CPDFAgentDlg::OnAgentPickFolder(WPARAM wParam, LPARAM lParam)
{
	_AgentFolderPickCtx* pCtx = (_AgentFolderPickCtx*)lParam;
	if (pCtx != NULL)
		pCtx->bOk = _AgentPickFolder(this, pCtx->csInitial, pCtx->csResult);
	return 0;
}

LRESULT CPDFAgentDlg::OnMsgAgentStep(WPARAM wParam, LPARAM lParam)
{
	CString* pText = (CString*)lParam;
	if (pText != NULL)
	{
		if (m_pItemList != NULL)
		{
			CString cs = *pText;
			const int nColon = cs.Find(L": ");
			if (nColon > 0 && nColon < 48)
			{
				const CString csTool = cs.Left(nColon);
				const CString csSummary = cs.Mid(nColon + 2);
				m_pItemList->AddStepItem(csTool, csSummary);
			}
			else
			{
				m_pItemList->AddItem(cs, TRUE);
			}
			m_pItemList->ScrollToBottom();
		}
		delete pText;
	}
	return 0;
}

void CPDFAgentDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	BOOL bInclose = m_bInClose;
	m_bInClose = m_rcClose.PtInRect(point);
	if (m_bInClose != bInclose) {
		InvalidateRect(m_rcClose);
	}

	
	
	CDialogEx::OnMouseMove(nFlags, point);
}
void CPDFAgentDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	for (size_t i = 0; i < m_arrChipRemoveRects.size() && i < m_arrAttachments.size(); ++i) {
		if (m_arrChipRemoveRects[i].PtInRect(point)) {
			RemoveAttachment(i);
			return;
		}
	}
	if (m_rcAttach.PtInRect(point)) {
		PickAttachments();
		return;
	}

	const bool bEmpty = (m_pItemList == NULL || m_pItemList->GetItemCount() == 0);
	if (bEmpty) {
		for (size_t i = 0; i < m_arrSuggestionRects.size() && i < m_arrSuggestionTexts.size(); ++i) {
			if (!m_arrSuggestionRects[i].PtInRect(point))
				continue;
			m_editCmd.SetWindowText(m_arrSuggestionTexts[i]);
			const int nLen = m_editCmd.GetWindowTextLength();
			m_editCmd.SetSel(nLen, nLen);
			m_editCmd.SetFocus();
			m_btnOK.EnableWindow(TRUE);
			Invalidate();
			return;
		}
	}

	CDialogEx::OnLButtonUp(nFlags, point);
	if (m_rcClose.PtInRect(point)) {
		
		ShowWindow(SW_HIDE);
	}
}

static CString _AttachmentName(const CString& csPath)
{
    int nSep = csPath.ReverseFind(L'\\');
    const int nSep2 = csPath.ReverseFind(L'/');
    if (nSep2 > nSep) nSep = nSep2;
    CString cs = (nSep >= 0 && nSep + 1 < csPath.GetLength())
        ? csPath.Mid(nSep + 1) : csPath;
    if (cs.IsEmpty())
        cs = csPath;
    return cs;
}

CString CPDFAgentDlg::MakeAttachmentLabel(const CString& csBase)
{
    CString cs = csBase;
    cs.Trim();
    if (cs.IsEmpty())
        cs = AGENT_TXT(L"附件", L"Attachment");

    CString csLabel = cs;
    int n = 2;
    for (;;) {
        bool bDup = false;
        for (size_t i = 0; i < m_arrAttachmentLabels.size(); ++i) {
            if (m_arrAttachmentLabels[i].CompareNoCase(csLabel) == 0) {
                bDup = true;
                break;
            }
        }
        if (!bDup)
            return csLabel;
        csLabel.Format(L"%s-%d", (LPCWSTR)cs, n++);
    }
}

bool CPDFAgentDlg::AddAttachment(const CString& csPathIn, bool bInsertToken)
{
    CString cs = csPathIn;
    cs.Trim();
    if (cs.GetLength() >= 2 && cs[0] == L'"' && cs[cs.GetLength() - 1] == L'"')
        cs = cs.Mid(1, cs.GetLength() - 2);
    if (cs.IsEmpty())
        return false;
    if (::GetFileAttributesW(cs) == INVALID_FILE_ATTRIBUTES)
        return false;

    for (size_t i = 0; i < m_arrAttachments.size(); ++i) {
        if (m_arrAttachments[i].CompareNoCase(cs) == 0)
            return false;
    }
    if (m_arrAttachments.size() >= 6)
        return false;

    const CString csLabel = MakeAttachmentLabel(_AttachmentName(cs));
    m_arrAttachments.push_back(cs);
    m_arrAttachmentLabels.push_back(csLabel);
    ApplyComposerLayout();
    Invalidate();

    if (bInsertToken) {
        std::vector<CString> labels;
        labels.push_back(csLabel);
        InsertAttachmentTokens(labels);
    }
    return true;
}

void CPDFAgentDlg::AddAttachmentsFromHDROP(HDROP hDrop)
{
    if (hDrop == NULL)
        return;

    std::vector<CString> labels;
    const UINT nCount = ::DragQueryFileW(hDrop, 0xFFFFFFFF, NULL, 0);
    for (UINT i = 0; i < nCount; ++i) {
        const UINT nLen = ::DragQueryFileW(hDrop, i, NULL, 0);
        if (nLen == 0)
            continue;
        std::vector<wchar_t> buf((size_t)nLen + 1, 0);
        if (::DragQueryFileW(hDrop, i, buf.data(), nLen + 1) > 0) {
            if (AddAttachment(CString(buf.data(), (int)nLen), false))
                labels.push_back(m_arrAttachmentLabels.back());
        }
    }
    if (!labels.empty())
        InsertAttachmentTokens(labels);
}

void CPDFAgentDlg::RemoveAttachment(size_t i)
{
    if (i >= m_arrAttachments.size())
        return;
    const CString csLabel = (i < m_arrAttachmentLabels.size())
        ? m_arrAttachmentLabels[i] : CString();
    m_arrAttachments.erase(m_arrAttachments.begin() + (int)i);
    if (i < m_arrAttachmentLabels.size())
        m_arrAttachmentLabels.erase(m_arrAttachmentLabels.begin() + (int)i);

    RemoveAttachmentToken(csLabel);
    ApplyComposerLayout();
    Invalidate();
}

void CPDFAgentDlg::InsertAttachmentTokens(const std::vector<CString>& labels)
{
    if (labels.empty())
        return;

    CString csInsert;
    for (size_t i = 0; i < labels.size(); ++i) {
        if (!csInsert.IsEmpty())
            csInsert += L" ";
        csInsert += L"@" + labels[i];
    }

    int nStart = 0, nEnd = 0;
    if (::GetFocus() == m_editCmd.GetSafeHwnd())
        m_editCmd.GetSel(nStart, nEnd);
    else {
        nStart = nEnd = m_editCmd.GetWindowTextLength();
    }

    CString csText;
    m_editCmd.GetWindowText(csText);
    const bool bBefore = (nStart > 0 && nStart <= csText.GetLength() &&
                          !iswspace(csText[nStart - 1]));
    const bool bAfter = (nEnd >= 0 && nEnd < csText.GetLength() &&
                         !iswspace(csText[nEnd]));
    if (bBefore)
        csInsert = L" " + csInsert;
    if (bAfter)
        csInsert += L" ";

    m_editCmd.SetSel(nStart, nStart);
    m_editCmd.ReplaceSel(csInsert, TRUE);
    const int nCaret = nStart + csInsert.GetLength();
    m_editCmd.SetSel(nCaret, nCaret);
    m_editCmd.SetFocus();
    m_editCmd.SendMessage(EM_SCROLLCARET, 0, 0);
}

void CPDFAgentDlg::RemoveAttachmentToken(const CString& csLabel)
{
    if (csLabel.IsEmpty())
        return;

    CString csToken = L"@" + csLabel;
    CString csText;
    m_editCmd.GetWindowText(csText);
    int nSearch = 0;
    int nPos = 0;
    while ((nPos = csText.Find(csToken, nSearch)) >= 0)
    {
        
        const int nAfter = nPos + csToken.GetLength();
        const bool bBoundary = (nAfter >= csText.GetLength()) ||
            iswspace(csText[nAfter]) ||
            csText[nAfter] == L',' || csText[nAfter] == L'，' ||
            csText[nAfter] == L'。' || csText[nAfter] == L'.' ||
            csText[nAfter] == L'!' || csText[nAfter] == L'?';
        if (bBoundary)
        {
            csText.Delete(nPos, csToken.GetLength());
            nSearch = nPos;
        }
        else
        {
            nSearch = nPos + 1;
        }
    }
    csText.Replace(L"  ", L" ");

    m_editCmd.SetWindowText(csText);
    m_editCmd.SetSel(csText.GetLength(), csText.GetLength());
}

void CPDFAgentDlg::ShowAttachmentAutocomplete()
{
    if (m_arrAttachments.empty())
        return;

    CAmdEdt_Menu menu(this, IDR_MENU_READ_AI);
    menu.RemoveAllTopItems();
    menu.UseIcon(FALSE);
    menu.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
    for (size_t i = 0; i < m_arrAttachmentLabels.size(); ++i)
        menu.AppendMenuItem(m_arrAttachmentLabels[i], (UINT)(100 + i));

    CPoint pt = m_editCmd.GetCaretPos();
    m_editCmd.ClientToScreen(&pt);
    pt.y += AgentTheme::Get().S(18);

    const UINT nCmd = menu.TrackPopupMenu(
        TPM_RETURNCMD | TPM_LEFTALIGN | TPM_TOPALIGN, pt.x, pt.y, this);
    if (nCmd < 100)
        return;

    const size_t i = (size_t)(nCmd - 100);
    if (i >= m_arrAttachmentLabels.size())
        return;

    int nStart = 0, nEnd = 0;
    m_editCmd.GetSel(nStart, nEnd);
    CString csText;
    m_editCmd.GetWindowText(csText);
    if (nStart > 0 && nStart <= csText.GetLength() && csText[nStart - 1] == L'@')
        m_editCmd.SetSel(nStart - 1, nStart);

    const CString csInsert = L"@" + m_arrAttachmentLabels[i] + L" ";
    m_editCmd.ReplaceSel(csInsert, TRUE);
    m_editCmd.SetFocus();
}

void CPDFAgentDlg::PickAttachments()
{
    int nSelStart = 0, nSelEnd = 0;
    m_editCmd.GetSel(nSelStart, nSelEnd);

    
    CAmdEdt_Menu menu(this, IDR_MENU_READ_AI);
    menu.RemoveAllTopItems();
    menu.UseIcon(FALSE);
    menu.SetItemHeight(CSkinMgr::Get()->m_nMenuItemHeight);
    menu.AppendMenuItem(AGENT_TXT(L"选择文件…", L"Choose files…"), 1);
    menu.AppendMenuItem(AGENT_TXT(L"选择文件夹…", L"Choose folder…"), 2);

    CPoint pt;
    ::GetCursorPos(&pt);
    const UINT nCmd = menu.TrackPopupMenu(
        TPM_RETURNCMD | TPM_LEFTALIGN | TPM_TOPALIGN, pt.x, pt.y, this);
    if (nCmd == 0)
        return;

    std::vector<CString> labels;
    if (nCmd == 1)
    {
        CFileDialog dlg(TRUE, NULL, NULL,
                        OFN_ALLOWMULTISELECT | OFN_FILEMUSTEXIST | OFN_EXPLORER,
                        L"All files (*.*)|*.*||", this);
        const CString csTitle = AGENT_TXT(L"选择附件", L"Attach files");
        dlg.m_ofn.lpstrTitle = csTitle;
        if (dlg.DoModal() == IDOK)
        {
            POSITION pos = dlg.GetStartPosition();
            while (pos != NULL) {
                if (AddAttachment(dlg.GetNextPathName(pos), false))
                    labels.push_back(m_arrAttachmentLabels.back());
            }
        }
    }
    else if (nCmd == 2)
    {
        CString csFolder;
        if (_AgentPickFolder(this, CString(), csFolder,
                             AGENT_TXT(L"选择要附加的文件夹", L"Select a folder to attach"))) {
            if (AddAttachment(csFolder, false))
                labels.push_back(m_arrAttachmentLabels.back());
        }
    }

    m_editCmd.SetFocus();
    m_editCmd.SetSel(nSelStart, nSelEnd);
    if (!labels.empty())
        InsertAttachmentTokens(labels);
}

void CPDFAgentDlg::ApplyComposerLayout()
{
    if (m_rcComposerBase.IsRectEmpty())
        return;

    const AgentTheme& t = AgentTheme::Get();
    const int nRows = ComputeAttachmentRows();
    const int nExtra = nRows * t.S(26);
    m_nComposerExtraH = nExtra;

    CRect rcBox = m_rcComposerBase;
    rcBox.top -= nExtra;                 
    GetDlgItem(IDC_STATIC_CMDAREA)->MoveWindow(rcBox);

    CRect rcEdit(rcBox.left + t.S(10), rcBox.top + nExtra + t.S(8),
                 rcBox.right - t.S(72), rcBox.bottom - t.S(8));
    m_editCmd.MoveWindow(rcEdit);

    const int nBtn = t.S(26);
    CRect rcBtn(rcBox.right - nBtn - t.S(8), rcBox.bottom - nBtn - t.S(8),
                rcBox.right - t.S(8), rcBox.bottom - t.S(8));
    m_btnOK.MoveWindow(rcBtn);
    m_rcAttach = CRect(rcBox.right - nBtn * 2 - t.S(14),
                       rcBox.bottom - nBtn - t.S(8),
                       rcBox.right - nBtn - t.S(14),
                       rcBox.bottom - t.S(8));

    if (!m_rcListBase.IsRectEmpty()) {
        CRect rcList = m_rcListBase;
        
        
        rcList.bottom -= (nExtra + t.S(24));
        if (rcList.bottom < rcList.top + t.S(24))
            rcList.bottom = rcList.top + t.S(24);
        GetDlgItem(IDC_STATIC_LISTAREA)->MoveWindow(rcList);
        UpdateProgressRect(rcList);
        if (m_pItemList != NULL && m_pItemList->GetSafeHwnd() != NULL) {
            
            CRect rcTalk = rcList;
            rcTalk.bottom = m_rcProgTip.top - 1;
            if (rcTalk.bottom < rcTalk.top + t.S(24))
                rcTalk.bottom = rcTalk.top + t.S(24);
            m_pItemList->MoveWindow(rcTalk);
        }
    }

    LayoutAttachmentChips();
    RebuildTooltips();
    Invalidate();
}


int CPDFAgentDlg::ComputeAttachmentRows()
{
    m_arrChipWidths.clear();
    if (m_arrAttachments.empty() || m_rcComposerBase.IsRectEmpty())
        return 0;

    const AgentTheme& t = AgentTheme::Get();
    CClientDC dc(this);
    Gdiplus::Graphics g(dc.GetSafeHdc());
    const CString csFamily = CSkinMgr::Get()
        ? CSkinMgr::Get()->m_csFontMain : CString(L"Segoe UI");

    const int nAvail = m_rcComposerBase.Width() - t.S(20);
    const int nGap = t.S(6);
    const int nMinW = t.S(90);
    const int nMaxW = t.S(200);

    int nRows = 1;
    int x = 0;
    for (size_t i = 0; i < m_arrAttachments.size(); ++i)
    {
        const CString csLabel = (i < m_arrAttachmentLabels.size())
            ? m_arrAttachmentLabels[i] : _AttachmentName(m_arrAttachments[i]);
        int nTextW = 0, nTextH = 0;
        CSkinMgr::MeasureText(g, csLabel, csFamily,
                              7.6f, FontStyleRegular, nTextW, nTextH);
        int nW = nTextW + t.S(30);
        if (nW < nMinW) nW = nMinW;
        if (nW > nMaxW) nW = nMaxW;

        if (x > 0 && x + nW > nAvail)
        {
            ++nRows;
            x = 0;
        }
        m_arrChipWidths.push_back(nW);
        x += nW + nGap;
    }
    return nRows;
}

void CPDFAgentDlg::LayoutAttachmentChips()
{
    m_arrChipRects.clear();
    m_arrChipRemoveRects.clear();
    if (m_arrAttachments.empty() || m_arrChipWidths.size() != m_arrAttachments.size())
        return;

    const AgentTheme& t = AgentTheme::Get();
    CRect rcBox;
    GetDlgItem(IDC_STATIC_CMDAREA)->GetWindowRect(&rcBox);
    ScreenToClient(&rcBox);

    const int nChipH = t.S(22);
    const int nGap = t.S(6);
    const int nAvail = rcBox.Width() - t.S(20);

    int nRow = 0;
    int x = 0;
    for (size_t i = 0; i < m_arrAttachments.size(); ++i)
    {
        const int nW = m_arrChipWidths[i];
        if (x > 0 && x + nW > nAvail)
        {
            ++nRow;
            x = 0;
        }
        const int left = rcBox.left + t.S(10) + x;
        const int top = rcBox.top + t.S(4) + nRow * t.S(26);
        m_arrChipRects.push_back(CRect(left, top, left + nW, top + nChipH));
        m_arrChipRemoveRects.push_back(CRect(left + nW - t.S(22), top,
                                             left + nW, top + nChipH));
        x += nW + nGap;
    }
}

void CPDFAgentDlg::RebuildTooltips()
{
    if (!::IsWindow(m_tip.GetSafeHwnd()))
        return;

    for (UINT nId = 9001; nId <= 9010; ++nId)
    {
        TOOLINFO ti = {};
        ti.cbSize = sizeof(TOOLINFO);
        ti.hwnd = m_hWnd;
        ti.uId = nId;
        m_tip.SendMessage(TTM_DELTOOL, 0, (LPARAM)&ti);
    }

    auto addTip = [&](UINT nId, const CRect& rc, const CString& csText) {
        TOOLINFO ti = {};
        ti.cbSize = sizeof(TOOLINFO);
        ti.hwnd = m_hWnd;
        ti.uId = nId;
        ti.rect = rc;
        ti.lpszText = (LPTSTR)(LPCTSTR)csText;
        m_tip.SendMessage(TTM_ADDTOOL, 0, (LPARAM)&ti);
    };

    addTip(9001, m_rcAttach,
           AGENT_TXT(L"添加附件：文件或文件夹", L"Attach files or folders"));

    for (size_t i = 0; i < m_arrChipRects.size() && i < 9; ++i)
    {
        const DWORD attr = ::GetFileAttributesW(m_arrAttachments[i]);
        const bool bDir = (attr != INVALID_FILE_ATTRIBUTES) &&
                          ((attr & FILE_ATTRIBUTE_DIRECTORY) != 0);
        CString csTip;
        csTip.Format(AGENT_TXT(L"%s\r\n%s：%s",
                               L"%s\r\n%s: %s"),
                     (LPCWSTR)m_arrAttachmentLabels[i],
                     (LPCWSTR)CString(AGENT_TXT(L"文件夹", L"folder")),
                     (LPCWSTR)m_arrAttachments[i]);
        if (!bDir)
            csTip.Format(AGENT_TXT(L"%s\r\n文件：%s", L"%s\r\nfile: %s"),
                         (LPCWSTR)m_arrAttachmentLabels[i],
                         (LPCWSTR)m_arrAttachments[i]);
        addTip((UINT)(9002 + i), m_arrChipRects[i], csTip);
    }
}

void CPDFAgentDlg::DrawAttachmentChips(Gdiplus::Graphics& g, const CRect& rcBox,
                                       const CString& csFamily)
{
    (void)rcBox;
    if (m_arrAttachments.empty() ||
        m_arrChipRects.size() != m_arrAttachments.size())
        return;

    const AgentTheme& t = AgentTheme::Get();
    for (size_t i = 0; i < m_arrAttachments.size(); ++i) {
        const CRect& rcChip = m_arrChipRects[i];
        const int nChipW = rcChip.Width();

        RectF rf((float)rcChip.left, (float)rcChip.top,
                 (float)rcChip.Width(), (float)rcChip.Height());
        _AgentBubble(g, rf, t.surface2, t.border,
                     (float)t.S(8), (float)t.S(8),
                     (float)t.S(8), (float)t.S(8));

        CString csName = (i < m_arrAttachmentLabels.size())
            ? m_arrAttachmentLabels[i] : _AttachmentName(m_arrAttachments[i]);
        const int nMaxTextW = nChipW - t.S(30);
        int nNameW = 0, nNameH = 0;
        CSkinMgr::MeasureText(g, csName, csFamily, 7.6f, FontStyleRegular,
                              nNameW, nNameH);
        if (nNameW > nMaxTextW) {
            while (csName.GetLength() > 1) {
                csName.Delete(csName.GetLength() - 1);
                CString csProbe = csName + L"…";
                CSkinMgr::MeasureText(g, csProbe, csFamily, 7.6f,
                                      FontStyleRegular, nNameW, nNameH);
                if (nNameW <= nMaxTextW) {
                    csName = csProbe;
                    break;
                }
            }
        }
        RectF rfText((float)(rcChip.left + t.S(8)), (float)(rcChip.top + t.S(3)),
                     (float)(nChipW - t.S(28)),
                     (float)(rcChip.Height() - t.S(4)));
        CSkinMgr::DrawText(g, csName, rfText, FALSE, FALSE, TRUE,
                           t.text2, csFamily, 7.6f, FontStyleRegular);

        RectF rx((float)(rcChip.right - t.S(18)), (float)(rcChip.top + t.S(5)),
                 (float)t.S(10), (float)t.S(10));
        AgentDrawIcon(g, AgentIconClose, rx, t.text3, 1.3f);
    }
}

void CPDFAgentDlg::OnDropFiles(HDROP hDrop)
{
    AddAttachmentsFromHDROP(hDrop);
    ::DragFinish(hDrop);
}

BOOL CPDFAgentDlg::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
    CPoint pt;
    ::GetCursorPos(&pt);
    ScreenToClient(&pt);

    if (m_rcAttach.PtInRect(pt)) {
        ::SetCursor(::LoadCursor(NULL, IDC_HAND));
        return TRUE;
    }
    for (size_t i = 0; i < m_arrChipRemoveRects.size(); ++i) {
        if (m_arrChipRemoveRects[i].PtInRect(pt)) {
            ::SetCursor(::LoadCursor(NULL, IDC_HAND));
            return TRUE;
        }
    }
    return CDialogEx::OnSetCursor(pWnd, nHitTest, message);
}

void CPDFAgentDlg::RotateAIIcon()
{
	m_nRotaeIconAngle = (m_nRotaeIconAngle+20) % 360;
	if (m_pAIIcon) {
		m_pAIIcon->Release();
	}
	m_pAIIcon = CSkinMgr::Get()->LoadPDFPage(IDR_PDF_AI_AGENT_ICONS, ICON_AI_AGENT_SMALL, 28, 28, m_nRotaeIconAngle);
	CRect rc = m_rcProgTip;
	rc.right = rc.left + 28;
	InvalidateRect(rc);

}

void CPDFAgentDlg::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == TIMER_ROTATE_AI_ICON) {
		if (m_bProcessing) {
			m_nProcessAngle = (m_nProcessAngle + 18) % 360;
			CRect rc = m_rcProgTip;
			if (!rc.IsRectEmpty()) {
				rc.InflateRect(AgentTheme::Get().S(4), AgentTheme::Get().S(2));
				InvalidateRect(&rc, FALSE);
			}
		}
	}
}


namespace
{
const float kAgentBodyPt = 9.0f;    
const float kAgentCodePt = 7.5f;    
const float kAgentTitlePt = 9.0f;
const float kAgentHeadingPt = 10.5f; 

CString _AgentFamily()
{
    CSkinMgr* pSkin = CSkinMgr::Get();
    return pSkin ? pSkin->m_csFontMain : CString(L"Segoe UI");
}

CString _AgentCodeFamily()
{
    return CString(L"Consolas");
}

int _AgentFontStyle(bool bBold, bool bItalic)
{
    return (bBold ? FontStyleBold : 0) | (bItalic ? FontStyleItalic : 0);
}

void _AgentRoundPath(GraphicsPath& path, const RectF& r,
                     float tl, float tr, float br, float bl)
{
    const float maxR = (std::min)(r.Width, r.Height) * 0.5f;
    if (tl < 0.f) tl = 0.f;
    if (tr < 0.f) tr = 0.f;
    if (br < 0.f) br = 0.f;
    if (bl < 0.f) bl = 0.f;
    tl = (std::min)(tl, maxR);
    tr = (std::min)(tr, maxR);
    br = (std::min)(br, maxR);
    bl = (std::min)(bl, maxR);

    path.AddLine(r.X + tl, r.Y, r.X + r.Width - tr, r.Y);
    if (tr > 0.f)
        path.AddArc(r.X + r.Width - tr * 2.f, r.Y, tr * 2.f, tr * 2.f, 270.f, 90.f);
    path.AddLine(r.X + r.Width, r.Y + tr, r.X + r.Width, r.Y + r.Height - br);
    if (br > 0.f)
        path.AddArc(r.X + r.Width - br * 2.f, r.Y + r.Height - br * 2.f,
                    br * 2.f, br * 2.f, 0.f, 90.f);
    path.AddLine(r.X + r.Width - br, r.Y + r.Height, r.X + bl, r.Y + r.Height);
    if (bl > 0.f)
        path.AddArc(r.X, r.Y + r.Height - bl * 2.f, bl * 2.f, bl * 2.f, 90.f, 90.f);
    path.AddLine(r.X, r.Y + r.Height - bl, r.X, r.Y + tl);
    if (tl > 0.f)
        path.AddArc(r.X, r.Y, tl * 2.f, tl * 2.f, 180.f, 90.f);
    path.CloseFigure();
}

void _AgentBubble(Graphics& g, const RectF& r, Color fill, Color border,
                  float tl, float tr, float br, float bl)
{
    GraphicsPath path;
    _AgentRoundPath(path, r, tl, tr, br, bl);
    SolidBrush brush(fill);
    g.FillPath(&brush, &path);
    if (border.GetA() > 0)
    {
        Pen pen(border, (float)AgentTheme::Get().S(1));
        g.DrawPath(&pen, &path);
    }
}

CString _AgentEllipsize(Graphics& g, const CString& csText, const CString& csFamily,
                        float fSize, int nStyle, int nMaxW)
{
    if (nMaxW <= 0)
        return CString();
    int w = 0, h = 0;
    CSkinMgr::MeasureText(g, csText, csFamily, fSize, nStyle, w, h);
    if (w <= nMaxW)
        return csText;

    CString cs = csText;
    while (cs.GetLength() > 0)
    {
        cs = cs.Left(cs.GetLength() - 1);
        CString csProbe = cs + L"…";
        CSkinMgr::MeasureText(g, csProbe, csFamily, fSize, nStyle, w, h);
        if (w <= nMaxW)
            return csProbe;
    }
    return CString(L"…");
}
} 

void CPDFAgent_TalkItem::_ParseRuns()
{
    m_runs.clear();
    const CString cs = m_csText;
    const int nLen = cs.GetLength();

    auto add = [&](const CString& csText, bool bBold, bool bItalic, bool bCode,
                   const CString& csHref)
    {
        if (csText.IsEmpty())
            return;
        Run r;
        r.text = csText;
        r.bold = bBold;
        r.italic = bItalic;
        r.code = bCode;
        r.link = !csHref.IsEmpty();
        r.href = csHref;
        r.size = 0.f;
        m_runs.push_back(r);
    };

    CString csPlain;
    int i = 0;
    while (i < nLen)
    {
        const wchar_t ch = cs[i];

        if (ch == L'`')
        {
            const int nEnd = cs.Find(L'`', i + 1);
            if (nEnd > i)
            {
                add(csPlain, false, false, false, CString());
                csPlain.Empty();
                add(cs.Mid(i + 1, nEnd - i - 1), false, false, true, CString());
                i = nEnd + 1;
                continue;
            }
        }

        if (ch == L'*' && i + 1 < nLen && cs[i + 1] == L'*')
        {
            const int nEnd = cs.Find(L"**", i + 2);
            if (nEnd > i)
            {
                add(csPlain, false, false, false, CString());
                csPlain.Empty();
                add(cs.Mid(i + 2, nEnd - i - 2), true, false, false, CString());
                i = nEnd + 2;
                continue;
            }
        }

        if (ch == L'*')
        {
            const int nEnd = cs.Find(L'*', i + 1);
            if (nEnd > i)
            {
                add(csPlain, false, false, false, CString());
                csPlain.Empty();
                add(cs.Mid(i + 1, nEnd - i - 1), false, true, false, CString());
                i = nEnd + 1;
                continue;
            }
        }

        if (ch == L'[')
        {
            const int nRb = cs.Find(L']', i + 1);
            if (nRb > i && nRb + 1 < nLen && cs[nRb + 1] == L'(')
            {
                const int nRp = cs.Find(L')', nRb + 2);
                if (nRp > nRb + 1)
                {
                    add(csPlain, false, false, false, CString());
                    csPlain.Empty();
                    add(cs.Mid(i + 1, nRb - i - 1), false, false, false,
                        cs.Mid(nRb + 2, nRp - nRb - 2));
                    i = nRp + 1;
                    continue;
                }
            }
        }

        csPlain += ch;
        ++i;
    }

    add(csPlain, false, false, false, CString());
    m_bLayoutDirty = FALSE;
}

int CPDFAgent_TalkItem::_MeasureRun(CDC* pDC, const Run& run, const CString& csText)
{
    Gdiplus::Graphics g(pDC->GetSafeHdc());
    int w = 0, h = 0;
    const float fSize = run.size > 0.f ? run.size
        : (run.code ? kAgentCodePt : kAgentBodyPt);
    CSkinMgr::MeasureText(g, csText,
                          run.code ? _AgentCodeFamily() : _AgentFamily(),
                          fSize, _AgentFontStyle(run.bold, run.italic), w, h);
    return w;
}

void CPDFAgent_TalkItem::_Layout(CDC* pDC, int nMaxWidth)
{
    m_lines.clear();
    m_nContentW = 0;
    m_nContentH = 0;

    const int nMaxW = (std::max)(nMaxWidth, 24);
    Gdiplus::Graphics g(pDC->GetSafeHdc());
    const CString csFamily = _AgentFamily();
    const CString csCodeFamily = _AgentCodeFamily();
    const AgentTheme& theme = AgentTheme::Get();

    
    std::vector<std::vector<Run> > paras;
    std::vector<Run> cur;
    for (size_t r = 0; r < m_runs.size(); ++r)
    {
        const Run& run = m_runs[r];
        const CString cs = run.text;
        int nStart = 0;
        while (true)
        {
            const int nNl = cs.Find(L'\n', nStart);
            const CString csPart = (nNl < 0) ? cs.Mid(nStart)
                                             : cs.Mid(nStart, nNl - nStart);
            if (!csPart.IsEmpty())
            {
                Run rr = run;
                rr.text = csPart;
                cur.push_back(rr);
            }
            if (nNl < 0)
                break;
            paras.push_back(cur);
            cur.clear();
            nStart = nNl + 1;
        }
    }
    if (!cur.empty() || paras.empty())
        paras.push_back(cur);

    struct Token
    {
        CString text;
        bool bold;
        bool italic;
        bool code;
        bool link;
        CString href;
        float size;
        Token() : bold(false), italic(false), code(false), link(false), size(0.f) {}
    };

    for (size_t p = 0; p < paras.size(); ++p)
    {
        std::vector<Run>& para = paras[p];

        bool bBullet = false;
        bool bOrdered = false;
        CString csPrefix;
        float fHeading = 0.f;

        
        for (size_t r = 0; r < para.size(); ++r)
        {
            CString cs = para[r].text;
            if (cs.IsEmpty())
                continue;

            int nLead = 0;
            while (nLead < cs.GetLength() && (cs[nLead] == L' ' || cs[nLead] == L'\t'))
                ++nLead;
            const CString csTrim = cs.Mid(nLead);
            int nSkip = 0;

            if (csTrim.Left(2) == L"- " || csTrim.Left(2) == L"* ")
            {
                bBullet = true;
                nSkip = 2;
            }
            else if (csTrim.Left(1) == L"#")
            {
                int k = 0;
                while (k < csTrim.GetLength() && csTrim[k] == L'#')
                    ++k;
                if (k < csTrim.GetLength() && csTrim[k] == L' ')
                {
                    fHeading = kAgentHeadingPt;
                    nSkip = k + 1;
                }
            }
            else
            {
                int d = 0;
                while (d < csTrim.GetLength() && iswdigit(csTrim[d]))
                    ++d;
                if (d > 0 && d + 1 < csTrim.GetLength() &&
                    csTrim[d] == L'.' && csTrim[d + 1] == L' ')
                {
                    bOrdered = true;
                    csPrefix = csTrim.Left(d + 1);
                    nSkip = d + 2;
                }
            }

            if (nSkip > 0)
                para[r].text = cs.Mid(nLead + nSkip);
            break;
        }

        
        std::vector<Token> toks;
        for (size_t r = 0; r < para.size(); ++r)
        {
            const Run& run = para[r];
            const CString cs = run.text;
            CString csWord;

            auto flushWord = [&]()
            {
                if (csWord.IsEmpty())
                    return;
                Token tk;
                tk.text = csWord;
                tk.bold = run.bold || fHeading > 0.f;
                tk.italic = run.italic;
                tk.code = run.code;
                tk.link = run.link;
                tk.href = run.href;
                tk.size = fHeading > 0.f ? fHeading
                    : (run.code ? kAgentCodePt : kAgentBodyPt);
                toks.push_back(tk);
                csWord.Empty();
            };

            for (int i = 0; i < cs.GetLength(); ++i)
            {
                const wchar_t ch = cs[i];
                if (ch == L' ' || ch == L'\t')
                {
                    flushWord();
                    Token tk;
                    tk.text = CString(L" ");
                    tk.bold = run.bold || fHeading > 0.f;
                    tk.italic = run.italic;
                    tk.code = run.code;
                    tk.link = run.link;
                    tk.href = run.href;
                    tk.size = fHeading > 0.f ? fHeading
                        : (run.code ? kAgentCodePt : kAgentBodyPt);
                    toks.push_back(tk);
                }
                else if (ch >= 0x2E80 || ch >= 0xFF00)
                {
                    flushWord();
                    Token tk;
                    tk.text = CString(ch);
                    tk.bold = run.bold || fHeading > 0.f;
                    tk.italic = run.italic;
                    tk.code = run.code;
                    tk.link = run.link;
                    tk.href = run.href;
                    tk.size = fHeading > 0.f ? fHeading
                        : (run.code ? kAgentCodePt : kAgentBodyPt);
                    toks.push_back(tk);
                }
                else
                {
                    csWord += ch;
                }
            }
            flushWord();
        }

        Line line;
        int x = 0;
        int nIndent = 0;
        bool bHas = false;

        if (bBullet || bOrdered)
        {
            const CString csMark = bBullet ? CString(L"•") : csPrefix;
            int w = 0, h = 0;
            CSkinMgr::MeasureText(g, csMark, csFamily, kAgentBodyPt,
                                  FontStyleRegular, w, h);
            Piece pc;
            pc.text = csMark;
            pc.size = kAgentBodyPt;
            pc.x = 0;
            pc.w = w;
            line.pieces.push_back(pc);
            line.h = h;
            x = w + theme.S(6);
            nIndent = x;
            bHas = true;
        }

        for (size_t k = 0; k < toks.size(); ++k)
        {
            const Token& tk = toks[k];
            if (tk.text == L" " && !bHas)
                continue;

            int w = 0, h = 0;
            const CString csFam = tk.code ? csCodeFamily : csFamily;
            CSkinMgr::MeasureText(g, tk.text, csFam, tk.size,
                                  _AgentFontStyle(tk.bold, tk.italic), w, h);

            if (bHas && x + w > nMaxW)
            {
                m_lines.push_back(line);
                line = Line();
                x = nIndent;
                bHas = false;
                if (tk.text == L" ")
                    continue;
            }

            Piece pc;
            pc.text = tk.text;
            pc.bold = tk.bold;
            pc.italic = tk.italic;
            pc.code = tk.code;
            pc.link = tk.link;
            pc.href = tk.href;
            pc.size = tk.size;
            pc.x = x;
            pc.w = w;
            line.pieces.push_back(pc);
            line.h = (std::max)(line.h, h);
            x += w;
            bHas = true;
        }

        if (bHas)
            m_lines.push_back(line);

        if (p + 1 < paras.size())
        {
            Line gap;
            gap.h = theme.S(3);
            m_lines.push_back(gap);
        }
    }

    for (size_t i = 0; i < m_lines.size(); ++i)
    {
        const Line& line = m_lines[i];
        m_nContentH += line.h;
        for (size_t k = 0; k < line.pieces.size(); ++k)
        {
            const Piece& pc = line.pieces[k];
            m_nContentW = (std::max)(m_nContentW, pc.x + pc.w);
        }
    }
    m_bLayoutDirty = FALSE;
}

void CPDFAgent_TalkItem::DrawItem(CDC* pDC, int nOffsetY)
{
    CRect rc = m_rect;
    rc.OffsetRect(0, nOffsetY);

    const AgentTheme& theme = AgentTheme::Get();
    Gdiplus::Graphics g(pDC->GetSafeHdc());
    g.SetSmoothingMode(SmoothingModeHighQuality);
    g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
    g.SetCompositingQuality(CompositingQualityHighSpeed);

    const CString csFamily = _AgentFamily();
    const CString csCodeFamily = _AgentCodeFamily();
    const int nPadX = theme.S(11);
    const int nPadY = theme.S(9);
    const float fRad = (float)theme.S(14);
    const float fTight = (float)theme.S(5);
    const RectF rf((float)rc.left, (float)rc.top,
                   (float)rc.Width(), (float)rc.Height());

    
    if (m_kind == KindLinkFile || m_kind == KindLinkFolder)
    {
        _AgentBubble(g, rf, theme.linkBg, theme.linkBorder, fRad, fRad, fRad, fRad);

        const int nIcon = theme.S(27);
        const RectF rIcon(rf.X + theme.S(9),
                          rf.Y + (rf.Height - nIcon) * 0.5f,
                          (float)nIcon, (float)nIcon);
        _AgentBubble(g, rIcon, theme.surface, theme.linkBorder,
                     (float)theme.S(8), (float)theme.S(8),
                     (float)theme.S(8), (float)theme.S(8));
        const RectF rGlyph(rIcon.X + theme.S(6), rIcon.Y + theme.S(6),
                           (float)(nIcon - theme.S(12)),
                           (float)(nIcon - theme.S(12)));
        AgentDrawIcon(g,
                      m_kind == KindLinkFile ? AgentIconFile : AgentIconFolder,
                      rGlyph, theme.linkText, 1.5f);

        const int nTextX = (int)(rIcon.X + nIcon + theme.S(9));
        const int nTextW = rc.right - nTextX - theme.S(28);
        CString csTitle = (m_kind == KindLinkFile)
            ? CString(AGENT_TXT(L"打开文件", L"Open file"))
            : CString(AGENT_TXT(L"打开文件夹", L"Open folder"));
        RectF rfTitle((float)nTextX, rf.Y + theme.S(8),
                      (float)nTextW, (float)theme.S(16));
        CSkinMgr::DrawText(g, csTitle, rfTitle, FALSE, FALSE, TRUE,
                           theme.text, csFamily, 8.25f, FontStyleBold);

        CString csSub = m_csLinkPath;
        if (m_kind == KindLinkFile)
        {
            int nSep = csSub.ReverseFind(L'\\');
            const int nSep2 = csSub.ReverseFind(L'/');
            if (nSep2 > nSep) nSep = nSep2;
            if (nSep >= 0 && nSep + 1 < csSub.GetLength())
                csSub = csSub.Mid(nSep + 1);
        }
        else if (m_nLinkAction == 3)
        {
            
            int nSep = csSub.ReverseFind(L'\\');
            const int nSep2 = csSub.ReverseFind(L'/');
            if (nSep2 > nSep) nSep = nSep2;
            if (nSep > 0)
                csSub = csSub.Left(nSep);
        }
        csSub = _AgentEllipsize(g, csSub, csFamily, 7.6f,
                                FontStyleRegular, nTextW);
        RectF rfSub((float)nTextX, rf.Y + theme.S(24),
                    (float)nTextW, (float)theme.S(14));
        
        CSkinMgr::DrawText(g, csSub, rfSub, FALSE, FALSE, TRUE,
                           theme.text2, csFamily, 7.6f, FontStyleRegular);

        const RectF rChev(rf.X + rf.Width - theme.S(21),
                          rf.Y + (rf.Height - theme.S(13)) * 0.5f,
                          (float)theme.S(13), (float)theme.S(13));
        AgentDrawIcon(g, AgentIconChevron, rChev, theme.linkText, 1.5f);
        return;
    }

    
    Color fill = theme.assistantBg;
    Color border = theme.assistantBorder;
    Color textColor = theme.text;
    float tl = fRad, tr = fRad, br = fRad, bl = fTight;

    if (m_kind == KindUser)
    {
        fill = theme.userBg;
        border = Color(0, 0, 0, 0);
        textColor = theme.userText;
        br = fTight;
        bl = fRad;
    }
    else if (m_kind == KindStep)
    {
        fill = theme.surface2;
        border = theme.border;
        tl = tr = br = (float)theme.S(12);
        bl = fTight;
    }
    else if (m_kind == KindSuccess)
    {
        fill = theme.successBg;
        border = theme.successBorder;
    }
    else if (m_kind == KindWarning)
    {
        fill = theme.warningBg;
        border = theme.warningBorder;
    }
    else if (m_kind == KindError)
    {
        fill = theme.errorBg;
        border = theme.errorBorder;
    }

    _AgentBubble(g, rf, fill, border, tl, tr, br, bl);

    if (m_kind == KindTyping)
    {
        SolidBrush brush(theme.text3);
        const float cy = rf.Y + rf.Height * 0.5f;
        for (int i = 0; i < 3; ++i)
        {
            const float cx = rf.X + rf.Width * 0.5f + (i - 1) * theme.S(5);
            g.FillEllipse(&brush, cx - theme.S(1.5f), cy - theme.S(1.5f),
                          (float)theme.S(3), (float)theme.S(3));
        }
        return;
    }

    
    auto drawLines = [&](int nX, int nY0)
    {
        int y = nY0;
        for (size_t i = 0; i < m_lines.size(); ++i)
        {
            const Line& line = m_lines[i];
            int x = nX;
            for (size_t k = 0; k < line.pieces.size(); ++k)
            {
                const Piece& pc = line.pieces[k];
                if (pc.text.IsEmpty())
                    continue;

                Color clr = (m_kind == KindUser)
                    ? theme.userText
                    : (pc.code ? theme.codeText
                               : (pc.link ? theme.linkText : textColor));

                if (pc.code && !pc.text.IsEmpty())
                {
                    const RectF rCode((float)x - theme.S(2), (float)y - theme.S(1),
                                      (float)pc.w + theme.S(4),
                                      (float)line.h + theme.S(2));
                    _AgentBubble(g, rCode,
                                 m_kind == KindUser
                                     ? Color(42, 255, 255, 255)
                                     : theme.codeBg,
                                 Color(0, 0, 0, 0),
                                 (float)theme.S(4), (float)theme.S(4),
                                 (float)theme.S(4), (float)theme.S(4));
                }

                CSkinMgr::DrawText(g, pc.text, (float)x, (float)y, clr,
                                   pc.code ? csCodeFamily : csFamily,
                                   pc.size,
                                   _AgentFontStyle(pc.bold, pc.italic));

                if (pc.link)
                {
                    Pen pen(clr, (float)theme.S(1));
                    const float uy = (float)y + pc.size * 1.32f;
                    g.DrawLine(&pen, (float)x, uy, (float)(x + pc.w), uy);
                }
                x += pc.w;
            }
            y += line.h;
        }
    };

    if (m_kind == KindStep)
    {
        const int nHeaderH = theme.S(20);
        const int nIcon = theme.S(16);
        const int nIconX = rc.left + nPadX;
        const int nIconY = rc.top + nPadY;
        SolidBrush bIcon(theme.successBg);
        g.FillEllipse(&bIcon, (float)nIconX, (float)nIconY,
                      (float)nIcon, (float)nIcon);
        RectF rCheck((float)nIconX + theme.S(3), (float)nIconY + theme.S(3),
                     (float)(nIcon - theme.S(6)), (float)(nIcon - theme.S(6)));
        AgentDrawIcon(g, AgentIconCheck, rCheck, theme.success, 1.5f);

        if (!m_csTool.IsEmpty())
        {
            int tw = 0, th = 0;
            CSkinMgr::MeasureText(g, m_csTool, csCodeFamily, kAgentCodePt,
                                  FontStyleRegular, tw, th);
            const int nTagH = theme.S(16);
            const int nTagX = nIconX + nIcon + theme.S(6);
            const int nTagY = nIconY + (nIcon - nTagH) / 2;
            RectF rTag((float)nTagX, (float)nTagY,
                       (float)(tw + theme.S(10)), (float)nTagH);
            _AgentBubble(g, rTag, theme.codeBg, Color(0, 0, 0, 0),
                         (float)theme.S(4), (float)theme.S(4),
                         (float)theme.S(4), (float)theme.S(4));
            CSkinMgr::DrawText(g, m_csTool, (float)(nTagX + theme.S(5)),
                               (float)(nTagY + theme.S(2)),
                               theme.codeText, csCodeFamily, kAgentCodePt,
                               FontStyleRegular);

            if (!m_csState.IsEmpty())
            {
                RectF rState((float)(rc.right - nPadX - theme.S(52)),
                             (float)nTagY, (float)theme.S(52), (float)nTagH);
                CString csState = m_csState;
                csState.MakeUpper();
                CSkinMgr::DrawText(g, csState, rState, FALSE, FALSE, TRUE,
                                   theme.text3, csFamily, 6.8f,
                                   FontStyleRegular, TRUE);
            }
        }

        drawLines(rc.left + nPadX, rc.top + nPadY + nHeaderH);
        return;
    }

    if (m_kind == KindSuccess || m_kind == KindWarning || m_kind == KindError)
    {
        Color clrStatus = (m_kind == KindSuccess) ? theme.success
            : (m_kind == KindWarning ? theme.warning : theme.error);
        AgentIconId icon = (m_kind == KindSuccess) ? AgentIconCheck
            : (m_kind == KindWarning ? AgentIconInfo : AgentIconAlert);

        const int nIcon = theme.S(14);
        const int nIconX = rc.left + nPadX;
        const int nIconY = rc.top + nPadY + theme.S(2);
        RectF rIcon((float)nIconX, (float)nIconY, (float)nIcon, (float)nIcon);
        AgentDrawIcon(g, icon, rIcon, clrStatus, 1.5f);

        const int nTitleX = nIconX + nIcon + theme.S(6);
        RectF rfTitle((float)nTitleX, (float)(rc.top + nPadY),
                      (float)(rc.right - nTitleX - nPadX),
                      (float)theme.S(16));
        CSkinMgr::DrawText(g, m_csTitle, rfTitle, FALSE, FALSE, TRUE,
                           clrStatus, csFamily, kAgentTitlePt, FontStyleBold);

        drawLines(rc.left + nPadX, rc.top + nPadY + theme.S(18));
        return;
    }

    
    drawLines(rc.left + nPadX, rc.top + nPadY);
}

void CPDFAgent_TalkItem::CalcSize(CDC* pDC, CRect rc, int& w, int & h)
{
    const AgentTheme& theme = AgentTheme::Get();
    const int nPadX = theme.S(11);
    const int nPadY = theme.S(9);

    if (m_kind == KindLinkFile || m_kind == KindLinkFolder)
    {
        w = rc.Width();
        h = theme.S(48);
        return;
    }
    if (m_kind == KindTyping)
    {
        w = theme.S(48);
        h = theme.S(30);
        return;
    }

    int nMaxBubble = rc.Width() * 84 / 100;
    if (m_kind == KindStep)
        nMaxBubble = rc.Width() * 96 / 100;
    if (nMaxBubble < theme.S(80))
        nMaxBubble = theme.S(80);

    const int nMaxContent = (std::max)(theme.S(40), nMaxBubble - 2 * nPadX);

    if (m_bLayoutDirty)
        _ParseRuns();
    _Layout(pDC, nMaxContent);

    if (m_kind == KindStep)
    {
        w = nMaxBubble;
        h = theme.S(20) + m_nContentH + 2 * nPadY;
    }
    else if (m_kind == KindSuccess || m_kind == KindWarning || m_kind == KindError)
    {
        w = (std::min)(m_nContentW + 2 * nPadX, nMaxBubble);
        if (w < theme.S(140))
            w = (std::min)(theme.S(140), nMaxBubble);
        h = theme.S(18) + m_nContentH + 2 * nPadY;
    }
    else
    {
        w = (std::min)(m_nContentW + 2 * nPadX, nMaxBubble);
        if (w < theme.S(28))
            w = theme.S(28);
        h = m_nContentH + 2 * nPadY;
    }

    if (h < theme.S(20))
        h = theme.S(20);

    m_nBubbleW = w;
    m_nBubbleH = h;
}

void CPDFAgent_TalkList::LayoutItems()
{
	const AgentTheme& theme = AgentTheme::Get();
	CDC* pDC = this->GetDC();

	CRect rcClient;
	GetClientRect(&rcClient);
	int y = theme.S(10);
	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		int w = 0;
		int h = 0;
		CPDFAgent_TalkItem* p = m_arrItems[i];
		if (p == NULL)
			continue;

		CRect rc = rcClient;
		p->CalcSize(pDC, rc, w, h);

		CRect rcItem;
		rcItem.top = y;
		rcItem.bottom = y + h;
		if (p->GetKind() == CPDFAgent_TalkItem::KindUser) {
			rcItem.right = rcClient.right;
			rcItem.left = rcItem.right - w;
		}
		else {
			rcItem.left = 0;
			rcItem.right = w;
		}

		p->SetRect(rcItem);

		const bool bAction = (p->GetKind() == CPDFAgent_TalkItem::KindLinkFile ||
		                      p->GetKind() == CPDFAgent_TalkItem::KindLinkFolder);
		y += h + (bAction ? theme.S(9) : theme.S(6));
	}
	m_nTotalHeight = y + theme.S(2);

	this->ReleaseDC(pDC);
}

void CPDFAgent_TalkList::AddItem(const CString& csText, BOOL bShowLeft)
{
	CPDFAgent_TalkItem* pItem = new CPDFAgent_TalkItem();
	pItem->SetLeft(bShowLeft);
	pItem->SetKind(bShowLeft ? CPDFAgent_TalkItem::KindAssistant
	                         : CPDFAgent_TalkItem::KindUser);
	pItem->SetText(csText);
	m_arrItems.Add(pItem);
	LayoutItems();
	ScrollToBottom();
	Invalidate();
}
void CPDFAgent_TalkList::AddLinkItem(const CString& csText, int nAction, const CString& csPath)
{
	CPDFAgent_TalkItem* pItem = new CPDFAgent_TalkItem();
	pItem->SetLeft(TRUE);
	pItem->SetKind(nAction == 1 ? CPDFAgent_TalkItem::KindLinkFile
	                            : CPDFAgent_TalkItem::KindLinkFolder);
	pItem->SetText(csText);
	pItem->SetLinkAction(nAction, csPath);
	m_arrItems.Add(pItem);
	LayoutItems();
	ScrollToBottom();
	Invalidate();
}
void CPDFAgent_TalkList::AddStepItem(const CString& csTool, const CString& csSummary)
{
	CPDFAgent_TalkItem* pItem = new CPDFAgent_TalkItem();
	pItem->SetLeft(TRUE);
	pItem->SetKind(CPDFAgent_TalkItem::KindStep);
	pItem->SetToolState(csTool, CString(L"DONE"));
	pItem->SetText(csSummary);
	m_arrItems.Add(pItem);
	LayoutItems();
	ScrollToBottom();
	Invalidate();
}
void CPDFAgent_TalkList::AddStatusItem(const CString& csTitle, const CString& csBody,
                                       bool bError)
{
	CPDFAgent_TalkItem* pItem = new CPDFAgent_TalkItem();
	pItem->SetLeft(TRUE);
	pItem->SetKind(bError ? CPDFAgent_TalkItem::KindError
	                      : CPDFAgent_TalkItem::KindSuccess);
	pItem->SetBodyTitle(csTitle);
	pItem->SetText(csBody);
	m_arrItems.Add(pItem);
	LayoutItems();
	ScrollToBottom();
	Invalidate();
}
void CPDFAgent_TalkList::AddErrorItem(const CString& csText)
{
	AddStatusItem(AGENT_TXT(L"执行失败。", L"Failed."), csText, true);
}
void CPDFAgent_TalkList::OnLButtonUp(UINT nFlags, CPoint point)
{
	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CPDFAgent_TalkItem* p = m_arrItems[i];
		if (p == NULL || p->GetLinkAction() == 0)
			continue;

		CRect rc = p->GetRect();
		rc.OffsetRect(0, m_nOffsetY);
		if (!rc.PtInRect(point))
			continue;

		const CString csPath = p->GetLinkPath();
		if (csPath.IsEmpty())
			return;
		if (GetFileAttributes(csPath) == INVALID_FILE_ATTRIBUTES)
			return;

		if (p->GetLinkAction() == 3)
		{
			
			CString csArgs;
			csArgs.Format(L"/select,\"%s\"", (LPCWSTR)csPath);
			::ShellExecuteW(NULL, L"open", L"explorer.exe", csArgs,
			                NULL, SW_SHOWNORMAL);
			return;
		}

		::ShellExecuteW(NULL, L"open", csPath, NULL, NULL, SW_SHOWNORMAL);
		return;
	}
	CWnd::OnLButtonUp(nFlags, point);
}
void CPDFAgent_TalkList::OnDropFiles(HDROP hDrop)
{
    CWnd* pParent = GetParent();
    if (pParent != NULL && ::IsWindow(pParent->GetSafeHwnd()))
        pParent->SendMessage(WM_DROPFILES, (WPARAM)hDrop, 0);
    else
        ::DragFinish(hDrop);
}
BOOL CPDFAgent_TalkList::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
	CPoint pt;
	::GetCursorPos(&pt);
	ScreenToClient(&pt);

	const int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; ++i)
	{
		CPDFAgent_TalkItem* p = m_arrItems[i];
		if (p == NULL || p->GetLinkAction() == 0)
			continue;
		CRect rc = p->GetRect();
		rc.OffsetRect(0, m_nOffsetY);
		if (rc.PtInRect(pt))
		{
			::SetCursor(::LoadCursor(NULL, IDC_HAND));
			return TRUE;
		}
	}
	return CWnd::OnSetCursor(pWnd, nHitTest, message);
}
void CPDFAgent_TalkList::ScrollToBottom()
{
	int nMarginV = 0;
	int nItems = m_arrItems.GetSize();
	if (nItems > 0) {
		
		CRect rcClient;
		GetClientRect(&rcClient);
		if (m_nTotalHeight <= rcClient.Height()) {
			m_nOffsetY = rcClient.Height() - m_nTotalHeight;
		}
		else {
			CPDFAgent_TalkItem* p = m_arrItems[nItems - 1];
			if (p) {
				CRect rcItem = p->GetRect();
				
				if (rcItem.bottom > rcClient.bottom) {
					m_nOffsetY = rcClient.bottom - rcItem.bottom;
					Invalidate();
				}
			}
		}
		
	}
}
int CPDFAgent_TalkList::GetListHeight()
{
	int h = 0;
	int nItems = m_arrItems.GetSize();
	if (nItems > 0) {
		CRect rcItem1;
		CPDFAgent_TalkItem* p1 = m_arrItems[0];
		if (p1) {
			rcItem1 = p1->GetRect();
			h = rcItem1.Height();
		}
		CPDFAgent_TalkItem* p2 = m_arrItems[nItems - 1];
		if (p2) {
			CRect rcItem = p2->GetRect();
			rcItem.UnionRect(rcItem, rcItem1);
			h = rcItem.Height();
		}
	}
	return h;
}
BEGIN_MESSAGE_MAP(CPDFAgent_TalkList, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_SIZE()
	
	ON_WM_ERASEBKGND()

	ON_WM_VSCROLL()
	ON_WM_MOUSEWHEEL()
	ON_WM_LBUTTONUP()
	ON_WM_SETCURSOR()
	ON_WM_DROPFILES()
END_MESSAGE_MAP()

BOOL CPDFAgent_TalkList::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CPDFAgent_TalkList::OnPaint()
{
	CPaintDC dc(this);
	CRect rcClient;
	this->GetClientRect(rcClient);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
	CSkinMgr::FilleRect(g, rcClient, AgentTheme::Get().bg);




	CFont* pOldFont = memDC.SelectObject(&m_fontText);
	int nItems = m_arrItems.GetSize();
	for (int i = 0; i < nItems; i++) {
		CPDFAgent_TalkItem* p = m_arrItems[i];
		if (p) {
			p->DrawItem(&memDC, m_nOffsetY);
		}
	}
	memDC.SelectObject(pOldFont);

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);


	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}

int CPDFAgent_TalkList::OnCreate(LPCREATESTRUCT lpCreateStruct)
{

	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	EnableScrollBar(SB_VERT, ESB_DISABLE_BOTH);
	m_fontText.CreateFont(22, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);












	return 0;

}


void CPDFAgent_TalkList::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	if (cx == 0 || cy == 0)
		return;

	CRect rcClient;
	this->GetClientRect(rcClient);
	
	LayoutItems();
}

void CPDFAgent_TalkList::OnDestroy()
{
	CWnd::OnDestroy();
	

	if (m_fontText.GetSafeHandle()) {
		m_fontText.DeleteObject();
	}
	
}


BOOL CPDFAgent_TalkList::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	CRect rcClient;
	GetClientRect(&rcClient);


	return CWnd::OnMouseWheel(nFlags, zDelta, pt);
}
void CPDFAgent_TalkList::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CWnd::OnHScroll(nSBCode, nPos, pScrollBar);
}
void CPDFAgent_TalkList::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CWnd::OnVScroll(nSBCode, nPos, pScrollBar);
}




typedef BOOL(*ParseFunc)(void*, int, Json::Value& op);

BOOL ParseParm_Open(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_Open(iOp, op);
}
BOOL ParseParm_Search(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_Search(iOp, op);
}
BOOL ParseParm_AdvSearch(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_AdvSearch(iOp, op);
}
BOOL ParseParm_Replace(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_Replace(iOp, op);
}
BOOL ParseParm_Edit(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_Edit(iOp, op);
}
BOOL ParseParm_AddBlankPage(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_AddBlankPage(iOp, op);
}
BOOL ParseParm_Convert(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_Convert(iOp, op);
}
BOOL ParseParm_DeletePages(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_DeletePages(iOp, op);
}
BOOL ParseParm_ExtactPages(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_ExtactPages(iOp, op);
}
BOOL ParseParm_MovePages(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_MovePages(iOp, op);
}
BOOL ParseParm_RotatePages(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_RotatePages(iOp, op);
}
BOOL ParseParm_InsertPages(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_InsertPages(iOp, op);
}
BOOL ParseParm_ReplacePages(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_ReplacePages(iOp, op);
}
BOOL ParseParm_AddBackground(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_AddBackground(iOp, op);
}
BOOL ParseParm_ModifyBackground(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_ModifyBackground(iOp, op);
}
BOOL ParseParm_RemoveBackgound(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_RemoveBackgound(iOp, op);
}
BOOL ParseParm_AddWatermark(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_AddWatermark(iOp, op);
}
BOOL ParseParm_EditWatermark(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_EditWatermark(iOp, op);
}
BOOL ParseParm_RemoveWatermark(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_RemoveWatermark(iOp, op);
}
BOOL ParseParm_AddHeaderFooter(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_AddHeaderFooter(iOp, op);
}
BOOL ParseParm_ModifyHeaderFooter(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_ModifyHeaderFooter(iOp, op);
}
BOOL ParseParm_RemoveHeaderFooter(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_RemoveHeaderFooter(iOp, op);
}
BOOL ParseParm_AddBates(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_AddBates(iOp, op);
}
BOOL ParseParm_RemoveBates(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_RemoveBates(iOp, op);
}
BOOL ParseParm_AddPwd(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_AddPwd(iOp, op);
}
BOOL ParseParm_RemovePwd(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_RemovePwd(iOp, op);
}
BOOL ParseParm_ModifyPwd(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_ModifyPwd(iOp, op);
}
BOOL ParseParm_SetPermission(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_SetPermission(iOp, op);
}
BOOL ParseParm_RemovePermisssion(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_RemovePermisssion(iOp, op);
}
BOOL ParseParm_Redact(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_Redact(iOp, op);
}
BOOL ParseParm_Save(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_Save(iOp, op);
}
BOOL ParseParm_SaveAs(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_SaveAs(iOp, op);
}
BOOL ParseParm_SplitPDF(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_SplitPDF(iOp, op);
}
BOOL ParseParm_CombinPDF(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_CombinPDF(iOp, op);
}
BOOL ParseParm_ExportImgs(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_ExportImgs(iOp, op);
}
BOOL ParseParm_RemoveImgs(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_RemoveImgs(iOp, op);
}
BOOL ParseParm_TranslatePDF(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) {
		return FALSE;
	}
	return pCmdParser->ParseParm_TranslatePDF(iOp, op);
}
BOOL ParseParm_SummarizePDF(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) return FALSE;
	return pCmdParser->ParseParm_SummarizePDF(iOp, op);
}
BOOL ParseParm_MindmapPDF(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) return FALSE;
	return pCmdParser->ParseParm_MindmapPDF(iOp, op);
}
BOOL ParseParm_ChatPDF(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) return FALSE;
	return pCmdParser->ParseParm_ChatPDF(iOp, op);
}

BOOL ParseParm_OCRPDF(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) return FALSE;
	return pCmdParser->ParseParm_OCRPDF(iOp, op);
}

BOOL ParseParm_DoubleLayerPDF(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) return FALSE;
	return pCmdParser->ParseParm_DoubleLayerPDF(iOp, op);
}

BOOL ParseParm_CompressPDF(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) return FALSE;
	return pCmdParser->ParseParm_CompressPDF(iOp, op);
}

BOOL ParseParm_ComparePDF(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) return FALSE;
	return pCmdParser->ParseParm_ComparePDF(iOp, op);
}

BOOL ParseParm_SignPDF(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) return FALSE;
	return pCmdParser->ParseParm_SignPDF(iOp, op);
}

BOOL ParseParm_DigitalSignPDF(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) return FALSE;
	return pCmdParser->ParseParm_DigitalSignPDF(iOp, op);
}

BOOL ParseParm_AddStamp(void* pParser, int iOp, Json::Value& op)
{
	CPDFAgentCmdParser* pCmdParser = (CPDFAgentCmdParser*)pParser;
	if (NULL == pCmdParser) return FALSE;
	return pCmdParser->ParseParm_AddStamp(iOp, op);
}
struct _SRVCMDITEM {
	LPCSTR csOpName;
	ParseFunc pFunc;
};
static _SRVCMDITEM arrSvrOp[] = {
	{"open", &ParseParm_Open},
	{"search", &ParseParm_Search},
	{"advancedSearch", &ParseParm_AdvSearch},
	{"replace", &ParseParm_Replace},
	{"edit", &ParseParm_Edit},
	{"addBlankPage", &ParseParm_AddBlankPage},
	{"convert", &ParseParm_Convert},
	{"deletePage", &ParseParm_DeletePages},
	{"extractPage", &ParseParm_ExtactPages},
	{"movePage", &ParseParm_MovePages},
	{"rotatePage", &ParseParm_RotatePages},
	{"insertPage", &ParseParm_InsertPages},
	{"replacePage", &ParseParm_ReplacePages},
	{"addBackground", &ParseParm_AddBackground},
	{"modifyBackground", &ParseParm_ModifyBackground},
	{"removeBackground", &ParseParm_RemoveBackgound},
	{"addWatermark", &ParseParm_AddWatermark},
	{"modifyWatermark", &ParseParm_EditWatermark},
	{"removeWatermark", &ParseParm_RemoveWatermark},
	{"addHeaderFooter", &ParseParm_AddHeaderFooter},
	{"modifyHeaderFooter", &ParseParm_ModifyHeaderFooter},
	{"removeHeaderFooter", &ParseParm_RemoveHeaderFooter},
	{"addBatesNumber", &ParseParm_AddBates},
	{"removeBatesNumber", &ParseParm_RemoveBates},
	{"addPassword", &ParseParm_AddPwd},
	{"remvoePassword", &ParseParm_RemovePwd},
	{"modifyPassword", &ParseParm_ModifyPwd},
	{"setPermission", &ParseParm_SetPermission},
	{"modifyPermission", &ParseParm_SetPermission},
	{"removePermission", &ParseParm_RemovePermisssion},
	
	
	
	{"removePassword", &ParseParm_RemovePwd},
	{"setCipherText", &ParseParm_Redact},
	{"saveFile", &ParseParm_Save},
	{"exportFile", &ParseParm_SaveAs},
	{"splitPDF", &ParseParm_SplitPDF},
	{"mergePDF", &ParseParm_CombinPDF},
	{"exportImages", &ParseParm_ExportImgs},
	{"removeImages", &ParseParm_RemoveImgs},
	{"translatePDF", &ParseParm_TranslatePDF},
	{"summarizePDF", &ParseParm_SummarizePDF},
	{"mindmapPDF", &ParseParm_MindmapPDF},
	{"chatPDF", &ParseParm_ChatPDF},
	{"ocrPDF", &ParseParm_OCRPDF},
	{"doubleLayerPDF", &ParseParm_DoubleLayerPDF},
	{"compressPDF", &ParseParm_CompressPDF},
	{"comparePDF", &ParseParm_ComparePDF},
	{"signPDF", &ParseParm_SignPDF},
	{"digitalSignPDF", &ParseParm_DigitalSignPDF},
	{"addStamp", &ParseParm_AddStamp}
};

BOOL CPDFAgentCmdParser::Parse(const CStringA csJson)
{
	if (csJson.IsEmpty()) {
		return FALSE;
	}

	Json::Reader rd;
	Json::Value root;
	if (!rd.parse((LPCSTR)csJson, root)) {
		return FALSE;
	}

	
	
	
	
	
	
	
	
	
	
	const Json::Value& intent = root["intent"];
	if (!intent.isObject()) {
		return FALSE;
	}
	const Json::Value& steps = intent["steps"];
	if (!steps.isArray()) {
		return FALSE;
	}

	BOOL bRet = FALSE;
	const int nSteps = (int)steps.size();
	for (int i = 0; i < nSteps; i++) {
		const Json::Value& step = steps[i];
		if (!step.isObject()) {
			continue;
		}

		CStringA csOp = step["operation"].asCString();
		if (csOp.IsEmpty()) {
			continue;
		}
		
		if (csOp.Compare("unknown") == 0) {
			m_csErroMsg = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AI_AGENT_NOT_UNDERSTOOD);
			continue;
		}

		
		
		
		
		
		
		Json::Value seg = step["params"];
		if (!seg.isObject()) {
			seg = Json::Value(Json::objectValue);
		}
		seg["subCode"] = 0;

		const Json::Value& scope = step["scope"];
		if (scope.isObject()) {
			
			
			
			
			int nStart = scope.isMember("start_page") ? Json::Value(scope["start_page"]).asInt()
			                                          : Json::Value(scope["startPage"]).asInt();
			int nEnd = scope.isMember("end_page") ? Json::Value(scope["end_page"]).asInt()
			                                      : Json::Value(scope["endPage"]).asInt();
			seg["sPage"] = nStart;
			seg["ePage"] = nEnd;

			CStringA csOdd = scope.isMember("odd_even") ? scope["odd_even"].asCString()
			                                            : scope["oddEven"].asCString();
			if (csOdd.Compare("odd") == 0) {
				seg["pageRange"] = 1;
			}
			else if (csOdd.Compare("even") == 0) {
				seg["pageRange"] = 2;
			}
			else if (csOdd.Compare("all") == 0) {
				seg["pageRange"] = 3;
			}
		}

		Json::Value arrParams(Json::arrayValue);
		arrParams.append(seg);
		Json::Value op(Json::objectValue);
		op["operation"] = step["operation"];
		op["subCode"] = 0;
		op["params"] = arrParams;

		const int nFuncs = sizeof(arrSvrOp) / sizeof(_SRVCMDITEM);
		for (int iFunc = 0; iFunc < nFuncs; iFunc++) {
			
			CStringA csFunc = arrSvrOp[iFunc].csOpName;
			if (csFunc.Compare(csOp) == 0) {
				bRet = arrSvrOp[iFunc].pFunc(this, iFunc, op);
				break;
			}
		}
	}
	return bRet;
}
BOOL CPDFAgentCmdParser::DoJob()
{
	
	
	
	
	
	int nItems = m_arrCmds.GetSize();
	for (int i = 0; i < nItems; i++) {
		CAmdEdt_AiAgent ag;
		BOOL bOk = ag.DoJob(m_arrCmds[i]);
		
		CString csMsg = ag.GetResultMsg();
		if (!csMsg.IsEmpty()) {
			if (!m_csResultMsg.IsEmpty()) {
				m_csResultMsg += L"\r\n";
			}
			m_csResultMsg += csMsg;
		}
		if (!bOk) {
			return FALSE;
		}
	}
	return nItems > 0;
}
CString CPDFAgentCmdParser::GetFormatCmds()
{
	int nItems = m_arrCmds.GetSize();
	if (nItems > 0) {
		return m_arrCmds[nItems - 1]->m_csFormatCmd;
	}
	return L"";
}
CString CPDFAgentCmdParser::GetAllFormatCmds()
{
	CString csAll;
	int nItems = m_arrCmds.GetSize();
	for (int i = 0; i < nItems; i++) {
		if (m_arrCmds[i] == NULL || m_arrCmds[i]->m_csFormatCmd.IsEmpty())
			continue;
		if (!csAll.IsEmpty())
			csAll += L"\r\n";
		csAll += m_arrCmds[i]->m_csFormatCmd;
	}
	return csAll;
}
CPDFAgentCmdParser::~CPDFAgentCmdParser()
{
	int nItems = m_arrCmds.GetSize();
	for (int i = 0; i < nItems; i++) {
		_CmdItem* pItem = m_arrCmds[i];
		if (pItem) {
			delete pItem;
		}
	}
	m_arrCmds.RemoveAll();
}
struct _DisplayModeItem{
	LPCSTR mode;
	int nMode;
	
};
static _DisplayModeItem DisplayModeMap[] = {
	{"single", PDF_SHOWMODE_SINGLE},
	{"singleRoll", PDF_SHOWMODE_CONTINUOUS},
	{"double", PDF_SHOWMODE_SINGLE_FACING},
	{"doubleRoll", PDF_SHOWMODE_CONTINUOUS_FACING},
	{"coverPage", 4}
};
static int _ChangeDisplayMode(LPCSTR lpszMode) {
	CStringA cs = lpszMode;
	int n = sizeof(DisplayModeMap) / sizeof(_DisplayModeItem);
	for (int i = 0; i < n; i++) {
		if (cs.Compare(DisplayModeMap[i].mode) == 0) {
			return DisplayModeMap[i].nMode;
		}
	}
	return PDF_SHOWMODE_CONTINUOUS;
}
static _DisplayModeItem ZoomModeMap[] = {
	{"fitPage", PDF_ZOOMEMODE_FIT_PAGE},
	{"originalProportion ", PDF_ZOOMEMODE_ACTUAL_SIZE},
	{"fitWidth", PDF_ZOOMEMODE_FIT_WIDTH},
	{"fitHeight", PDF_ZOOMEMODE_FIT_HEIGHT},
	{"fitVisibility", PDF_ZOOMEMODE_FIT_VISIBLE}
};
static int _ChangeZoomMode(LPCSTR lpszMode) {
	CStringA cs = lpszMode;
	int n = sizeof(ZoomModeMap) / sizeof(_DisplayModeItem);
	for (int i = 0; i < n; i++) {
		if (cs.Compare(ZoomModeMap[i].mode) == 0) {
			return ZoomModeMap[i].nMode;
		}
	}
	return PDF_ZOOMEMODE_FIT_WIDTH;
}
static void _ChangePathToWin(CString& csPath) {
	csPath.Replace(L'/', L'\\');
}
BOOL CPDFAgentCmdParser::ParseParm_Open(int iOp, Json::Value& op)
{

		Json::Value params = op["params"];
		if (params.isArray()) {
			_CmdItem* pItem = new _CmdItem();
			pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_OPEN);
			pItem->m_csFormatCmd += L"\r\n";
			pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				int iGotoPage = 0;
				if (!seg["page"].isNull()) {
					iGotoPage = seg["page"].asInt()-1;
				}
				pItem->m_iPage = iGotoPage;
				CString csPage = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAGE);
				CString csIndex;
				csIndex.Format(L"%d", iGotoPage + 1);
				pItem->m_csFormatCmd += csPage + csIndex;
				pItem->m_csFormatCmd += L"\r\n";

				CStringA csDisplayMode;
				if (!seg["displayMode"].isNull()) {
					csDisplayMode = seg["displayMode"].asCString();
					int nMode = _ChangeDisplayMode(csDisplayMode);
					pItem->m_nDisplayMode = nMode;

					CString csMode = _Utf8ToUnicode(csDisplayMode);
					pItem->m_csFormatCmd += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_DISPLAY_MODE);
					pItem->m_csFormatCmd += csMode;
					pItem->m_csFormatCmd += L"\r\n";
				}
				
				CStringA csZoomMode;
				if (!seg["zoomMode"].isNull()) {
					csZoomMode = seg["zoomMode"].asCString();
					int nMode = _ChangeZoomMode(csZoomMode);
					pItem->m_nZoomMode = nMode;

					CString csMode = _Utf8ToUnicode(csDisplayMode);
					pItem->m_csFormatCmd += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ZOOM_MODE);
					pItem->m_csFormatCmd += csMode;

					pItem->m_csFormatCmd += L"\r\n";
				}
				float zoom = 1.f;
				if (!seg["zoomFactor"].isNull()) {
					zoom = seg["zoomFactor"].asFloat();
					pItem->m_fScale = zoom;

					CString csZoom = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ZOOM_FACTOR);
					CString csF;
					csF.Format(L"%.3f", zoom);
					pItem->m_csFormatCmd += csZoom + csF;
					pItem->m_csFormatCmd += L"\r\n";
				}
			}
			m_arrCmds.Add(pItem);
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_Search(int iOp, Json::Value& op)
{

		Json::Value params = op["params"];
		if (params.isArray()) {
			_CmdItem* pItem = new _CmdItem();
			pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_SEARCH);
			pItem->m_csFormatCmd += L"\r\n";
			pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				CString csKey;
				if (!seg["key"].isNull()) {
					csKey = _Utf8ToUnicode(seg["key"].asCString());
					pItem->m_csFindWhat = csKey;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_SCH_KEY);
					pItem->m_csFormatCmd += cs + csKey;
					pItem->m_csFormatCmd += L"\r\n";
				}
				int iStartPage = 0;
				if (!seg["sPage"].isNull()) {
					iStartPage = seg["sPage"].asInt();
				}
				int iEndPage = 0;
				if (!seg["ePage"].isNull()) {
					iEndPage = seg["ePage"].asInt();
				}
				CString csPages;
				csPages.Format(L"%d-%d", iStartPage, iEndPage);
				pItem->m_csPageRange = csPages;
				CString csRange = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAGE_RANGE);
				if (iStartPage > 0 && iEndPage > 0) {
					CString csR;
					csR.Format(L"%d-%d", iStartPage, iEndPage);
					csRange += csR;
				}
				else {
					csRange += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ALL_PAGES);
				}
				pItem->m_csFormatCmd += csRange;
				pItem->m_csFormatCmd += L"\r\n";
			}
			m_arrCmds.Add(pItem);
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_AdvSearch(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {
			_CmdItem* pItem = new _CmdItem();
			pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_SEARCH);
			pItem->m_csFormatCmd += L"\r\n";
			pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				CString csKey;
				if (!seg["key"].isNull()) {
					csKey = _Utf8ToUnicode(seg["key"].asCString());
					pItem->m_csFindWhat = csKey;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_SCH_KEY);
					pItem->m_csFormatCmd += cs + csKey;
					pItem->m_csFormatCmd += L"\r\n";
				}
				
				if (!seg["path"].isNull()) {
					CString csPath = _Utf8ToUnicode(seg["path"].asCString());
					_ChangePathToWin(csPath);
					pItem->m_arrSrcPDF.Add(csPath);
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_SEARCH_IN_FOLDER);
					
					pItem->m_csFormatCmd += cs+csPath;
					pItem->m_csFormatCmd += L"\r\n";
				}
			}
			m_arrCmds.Add(pItem);
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_Replace(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {
			_CmdItem* pItem = new _CmdItem();
			pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_REPLACE_TEXT);
			pItem->m_csFormatCmd += L"\r\n";
			pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				CString csKey;
				if (!seg["source"].isNull()) {
					csKey = _Utf8ToUnicode(seg["source"].asCString());
					pItem->m_csFindWhat = csKey;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ORG_TEXT);
					
					pItem->m_csFormatCmd += cs + csKey;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["target"].isNull()) {
					csKey = _Utf8ToUnicode(seg["target"].asCString());
					pItem->m_csReplace = csKey;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_REPLACE_TO);
					
					pItem->m_csFormatCmd += cs + csKey;
					pItem->m_csFormatCmd += L"\r\n";
				}
				int iStartPage = 0;
				if (!seg["sPage"].isNull()) {
					iStartPage = seg["sPage"].asInt();
				}
				int iEndPage = 0;
				if (!seg["ePage"].isNull()) {
					iEndPage = seg["ePage"].asInt();
				}
				CString csPages;
				csPages.Format(L"%d-%d", iStartPage, iEndPage);
				pItem->m_csPageRange = csPages;
				CString csRange = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAGE_RANGE);
				if (iStartPage > 0 && iEndPage > 0) {
					CString csR;
					csR.Format(L"%d-%d", iStartPage, iEndPage);
					csRange += csR;
				}
				else {
					csRange += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ALL_PAGES);
				}
				pItem->m_csFormatCmd += csRange;
				pItem->m_csFormatCmd += L"\r\n";
			}
			m_arrCmds.Add(pItem);
			return TRUE;
		}

	return FALSE;
}
struct _ClrItem {
	LPCWSTR clrName;
	COLORREF rgb;
};
static _ClrItem _ColorMap[] = {
	{L"red", RGB(255, 0, 0)},
	{L"orange", RGB(255, 165, 0)},
	{L"yellow", RGB(255, 255, 0)},
	{L"green", RGB(0, 255, 0)},
	{L"blue", RGB(0, 0, 255)},
	{L"indigo", RGB(75,0,130)},
	{L"purple", RGB(128,0,128)},
	{L"white", RGB(255,255,255)},
	{L"black", RGB(0,0,0)},
	{L"gray", RGB(125,125,125)}
};
static int Hex2Oct(wchar_t ch) {
	switch (ch)
	{
	case L'0':
		return 0;
	case L'1':
		return 1;
	case L'2':
		return 2;
	case L'3':
		return 3;
	case L'4':
		return 4;
	case L'5':
		return 5;
	case L'6':
		return 6;
	case L'7':
		return 7;
	case L'8':
		return 8;
	case L'9':
		return 9;
	case L'A':
		return 10;
	case L'B':
		return 11;
	case L'C':
		return 12;
	case L'D':
		return 13;
	case L'E':
		return 14;
	case L'F':
		return 15;
	default:
		break;
	}
	return 0;
}
static COLORREF _ChageClr(CString csClr) {
	int n = sizeof(_ColorMap) / sizeof(_ClrItem);
	for (int i = 0; i < n; i++) {
		if (csClr.Compare(_ColorMap[i].clrName) == 0) {
			return _ColorMap[i].rgb;
		}
	}
	if (csClr.Find(L'#') == 0) {
		CString csSub = csClr.Right(csClr.GetLength() - 1);
		if (csSub.GetLength() == 8) {
			csSub = csSub.Right(6);
		}
		if (csSub.GetLength() == 6) {
			CString csR = csSub.Left(2);
			csR.MakeUpper();
			int r = 16* Hex2Oct(csR[0])+Hex2Oct(csR[1]);

			CString csG = csSub.Mid(2, 2);
			csG.MakeUpper();
			int g = 16 * Hex2Oct(csG[0]) + Hex2Oct(csG[1]);
			CString csB = csSub.Right(2);
			csB.MakeUpper();
			int b = 16 * Hex2Oct(csB[0]) + Hex2Oct(csB[1]);

			return COLOR_MAKERGB(r, g, b);
		}
	}
	if (csClr.Find(L"0x") == 0) {
		CString csSub = csClr.Right(csClr.GetLength() - 2);
		if (csSub.GetLength() == 8) {
			csSub = csSub.Right(6);
		}
		if (csSub.GetLength() == 6) {
			CString csR = csSub.Left(2);
			csR.MakeUpper();
			int r = 16 * Hex2Oct(csR[0]) + Hex2Oct(csR[1]);

			CString csG = csSub.Mid(2, 2);
			csG.MakeUpper();
			int g = 16 * Hex2Oct(csG[0]) + Hex2Oct(csG[1]);
			CString csB = csSub.Right(2);
			csB.MakeUpper();
			int b = 16 * Hex2Oct(csB[0]) + Hex2Oct(csB[1]);

			return COLOR_MAKERGB(r, g, b);
		}
	}
	if (csClr.Find(L"RGB") == 0) {
		CString csSub = csClr.Mid(4, csClr.GetLength() - 5);
		int nPos = csSub.Find(L',');
		if (nPos > 0) {
			CString csR = csSub.Left(nPos);
			int r = _wtoi(csR);
			int nPos2 = csSub.Find(L',', nPos+1);
			if (nPos2 > 0) {
				CString csG = csSub.Mid(nPos+1, nPos2-nPos-1);
				int g = _wtoi(csG);
				CString csB = csSub.Right(csSub.GetLength()-nPos2-1);
				int b = _wtoi(csB);
				return COLOR_MAKERGB(r, g, b);
			}
			
			
		}
	}
	return 0;
}

BOOL CPDFAgentCmdParser::ParseParm_Edit(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {
			_CmdItem* pItem = new _CmdItem();
			pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_EIDTTEXT);
			pItem->m_csFormatCmd += L"\r\n";
			pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				CString csKey;
				if (!seg["source"].isNull()) {
					csKey = _Utf8ToUnicode(seg["source"].asCString());
					pItem->m_csFindWhat = csKey;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ORG_TEXT);
					
					pItem->m_csFormatCmd += cs + csKey;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["target"].isNull()) {
					csKey = _Utf8ToUnicode(seg["target"].asCString());
					pItem->m_csReplace = csKey;
					CString cs=CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_EDIT_TO);
					pItem->m_csFormatCmd += cs + csKey;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["color"].isNull()) {
					CString csClr = _Utf8ToUnicode(seg["color"].asCString());
					COLORREF clr = _ChageClr(csClr);
					pItem->m_clrText = clr;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT_CLR);
					
					pItem->m_csFormatCmd += cs + csClr;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["font"].isNull()) {
					CString csFont = _Utf8ToUnicode(seg["font"].asCString());
					pItem->m_csFont = csFont;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT);
					
					pItem->m_csFormatCmd += cs + csFont;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["size"].isNull()) {
					
					pItem->m_nFontSize = seg["size"].asInt();
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT_SIZE);
					CString csSize;
					csSize.Format(L"%d", int(pItem->m_nFontSize));
					pItem->m_csFormatCmd += cs + csSize;
					pItem->m_csFormatCmd += L"\r\n";
				}
				BOOL bBold = FALSE;
				if (!seg["bold"].isNull()) {
					bBold = seg["bold"].asInt();
					pItem->m_nBold = bBold ? 1 : 0;
					
				}
				BOOL bItalic = FALSE;
				if (!seg["italic"].isNull()) {
					bItalic = seg["italic"].asInt();
					pItem->m_nItalic = bItalic ? 1 : 0;;
				}
				CString csStyle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT_STYLE);
				if (bBold) {
					csStyle += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT_BOLD);
				}
				else if (bItalic) {
					csStyle += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT_ITALIC);
				}
				else {
					csStyle += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT_NORMAL);
				}
				csStyle += L"\r\n";
				pItem->m_csFormatCmd += csStyle;

				int iStartPage = 0;
				if (!seg["sPage"].isNull()) {
					iStartPage = seg["sPage"].asInt();
				}
				int iEndPage = 0;
				if (!seg["ePage"].isNull()) {
					iEndPage = seg["ePage"].asInt();
				}
				CString csPages;
				csPages.Format(L"%d-%d", iStartPage, iEndPage);
				pItem->m_csPageRange = csPages;

				CString csRange = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAGE_RANGE);
				if (iStartPage > 0 && iEndPage > 0) {
					CString csR;
					csR.Format(L"%d-%d", iStartPage, iEndPage);
					csRange += csR;
				}
				else {
					csRange += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ALL_PAGES);
				}
				pItem->m_csFormatCmd += csRange;
				pItem->m_csFormatCmd += L"\r\n";
			}
			m_arrCmds.Add(pItem);
			return TRUE;
		}

	return FALSE;
}
static void _ChangePaperToPageSize(CString csPaper, float& width, float& height) {
	CString csFixeSizes = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_FIXEDPAGESIZE);
	
	CString csName = wcstok((LPWSTR)(LPCWSTR)csFixeSizes, L"\n");
	CString csWidth = wcstok(NULL, L"\n");
	int w = _wtoi(csWidth);
	CString csHeight = wcstok(NULL, L"\n");
	int h = _wtoi(csHeight);
	if (csName.CompareNoCase(csPaper) == 0) {
		width = w/100.f;
		height = h / 100.f;
		return;
	}

	wchar_t* szFixedSizeName;
	while (szFixedSizeName = wcstok(NULL, L"\n")) {
		CString csPaperName = szFixedSizeName;
		if (csPaperName.CompareNoCase(csPaper) == 0) {
			CString csWidth = wcstok(NULL, L"\n");
			width = _wtoi(csWidth) / 100.f;
			CString csHeight = wcstok(NULL, L"\n");
			height = _wtoi(csHeight) / 100.f;
			return;
		}
	}
}
BOOL CPDFAgentCmdParser::ParseParm_AddBlankPage(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {
			
			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_INSERT_BLANKPAGE);
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
				pItem->m_csFormatCmd += L"\r\n";

				if (!seg["pageSize"].isNull()) {
					CString cs = _Utf8ToUnicode(seg["pageSize"].asCString());
					pItem->m_csPaper = cs;
					pItem->m_fPageWidth = 612.f;
					pItem->m_fPageHeight = 792.f;
					_ChangePaperToPageSize(cs, pItem->m_fPageWidth, pItem->m_fPageHeight);
					CString csPager = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAPER_SIZE);
					
					pItem->m_csFormatCmd += csPager + cs;
					pItem->m_csFormatCmd += L"\r\n";
				}
				else {

					if (!seg["width"].isNull()) {
						int w = seg["width"].asInt();
						pItem->m_fPageWidth = w;
						CString csW = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_WIDTH);
						CString cs;cs.Format(L"%d", w);
						pItem->m_csFormatCmd += csW + cs;
						pItem->m_csFormatCmd += L"\r\n";
					}

					if (!seg["height"].isNull()) {
						int h = seg["height"].asInt();
						pItem->m_fPageHeight = h;
						CString csH = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_HEIGHT);
						CString cs; cs.Format(L"%d", h);
						pItem->m_csFormatCmd += csH + cs;
						pItem->m_csFormatCmd += L"\r\n";
					}
				}
				if (!seg["insertPage"].isNull()) {
					int insertAt = seg["insertPage"].asInt();
					pItem->m_iInsertAt = insertAt - 1;
					CString csInsertAt = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_INSERT_AT);
					CString cs;
					if (insertAt == -1) {
						cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_INSERT_AT_HEADER);
					}
					else if (insertAt == 0) {
						cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_INSERT_AT_TAIL);
					}
					else {
						cs.Format(L"%d", insertAt);
					}
					
					pItem->m_csFormatCmd += csInsertAt + cs;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["location"].isNull()) {
					CString cs = _Utf8ToUnicode(seg["location"].asCString());
					if (cs.Compare(L"behind") == 0) {
						pItem->m_iInsertAt += 1;
					}
				}
				m_arrCmds.Add(pItem);
			}
			
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_Convert(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {
			_CmdItem* pItem = new _CmdItem();
			pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_CONVERT);
			pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
			pItem->m_csFormatCmd += L"\r\n";

			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				if (!seg["path"].isNull()) {
					CString cs = _Utf8ToUnicode(seg["path"].asCString());
					if (!cs.IsEmpty()) {
						_ChangePathToWin(cs);
						pItem->m_arrSrcPDF.Add(cs);
						CString csSrc = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_SOURCE_FILE);
						
						pItem->m_csFormatCmd += csSrc + cs;
						pItem->m_csFormatCmd += L"\r\n";
					}
					
				}
				
				if (!seg["target"].isNull()) {
					CString cs = _Utf8ToUnicode(seg["target"].asCString());
					if (!cs.IsEmpty()) {
						_ChangePathToWin(cs);
						pItem->m_csDest = cs;
						CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_DEST_FORMAT);
						
						pItem->m_csFormatCmd += csTip + pItem->m_csDest;
						pItem->m_csFormatCmd += L"\r\n";
					}
					
				}
		

				if (!seg["targetPath"].isNull()) {
					CString cs = _Utf8ToUnicode(seg["targetPath"].asCString());
					if (!cs.IsEmpty()) {
						_ChangePathToWin(cs);
						pItem->m_csSavePath = cs;
						CString csTip = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_DEST_FILE);
						
						pItem->m_csFormatCmd += csTip + pItem->m_csSavePath;
						pItem->m_csFormatCmd += L"\r\n";
					}
					
				}
				





			}
			m_arrCmds.Add(pItem);
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_DeletePages(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {
			_CmdItem* pItem = new _CmdItem();
			pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_DELETE_PAGE);
			pItem->m_csFormatCmd += L"\r\n";
			pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				CString csRange;
				if (!seg["sPage"].isNull()) {
					int iStart = seg["sPage"].asInt();
					CString cs;
					cs.Format(L"%d-", iStart);
					csRange += cs;
				}

				if (!seg["ePage"].isNull()) {
					int iEnd = seg["ePage"].asInt();
					CString cs;
					cs.Format(L"%d", iEnd);
					csRange += cs;
				}
				csRange += L",";
			
			
			
				pItem->m_csPageRange += csRange;

			}
			if (!pItem->m_csPageRange.IsEmpty()) {
				CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAGE_RANGE);
				
				pItem->m_csFormatCmd += cs + pItem->m_csPageRange;
				pItem->m_csFormatCmd += L"\r\n";
			}

			m_arrCmds.Add(pItem);
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_ExtactPages(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {
			_CmdItem* pItem = new _CmdItem();
			pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_EXTRACT_PAGE);
			pItem->m_csFormatCmd += L"\r\n";
			pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				CString csRange;
				if (!seg["sPage"].isNull()) {
					int iStart = seg["sPage"].asInt();
					CString cs;
					cs.Format(L"%d-", iStart);
					csRange += cs;
				}

				if (!seg["ePage"].isNull()) {
					int iEnd = seg["ePage"].asInt();
					CString cs;
					cs.Format(L"%d", iEnd);
					csRange += cs;
				}
				csRange += L",";
				
				
				
				pItem->m_csPageRange += csRange;

				if (i == 0) {
					if (!seg["pageSave"].isNull()) {
						int bSaveSingle = seg["pageSave"].asInt();
						pItem->m_bIntoOnePDF = !bSaveSingle;
						CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_SAVE_AS_SINGLE);
						CString csYesNo = CAmdEdt_LanguageMgr::LoadString("AmindPDF", bSaveSingle ? IDS_AGENT_PARAM_YES : IDS_AGENT_PARAM_NO);
						pItem->m_csFormatCmd += cs + csYesNo;
						pItem->m_csFormatCmd += L"\r\n";
					}

					if (!seg["pageRange"].isNull()) {
						int nOddEven = seg["pageRange"].asInt();
						pItem->m_nOddEven = nOddEven;
						CString cs=CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ODDEVEN);
						CString csOE = CAmdEdt_LanguageMgr::LoadString("AmindPDF", (nOddEven == 1 ? IDS_AGENT_PARAM_ODD : (nOddEven == 2 ? IDS_AGENT_PARAM_EVEN : IDS_AGENT_PARAM_ALL_RANGE)));
						
						pItem->m_csFormatCmd += cs + csOE;
						pItem->m_csFormatCmd += L"\r\n";
					}
					if (!seg["targetPath"].isNull()) {
						CString csPath = _Utf8ToUnicode(seg["targetPath"].asCString());
						_ChangePathToWin(csPath);
						pItem->m_csSavePath = csPath;
						CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_DEST_FILE);
						
						pItem->m_csFormatCmd += cs + csPath;
						pItem->m_csFormatCmd += L"\r\n";
					}
				}
				

			}
			if (!pItem->m_csPageRange.IsEmpty()) {
				CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAGE_RANGE);
				
				pItem->m_csFormatCmd += cs + pItem->m_csPageRange;
				pItem->m_csFormatCmd += L"\r\n";
			}

			m_arrCmds.Add(pItem);
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_MovePages(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {
			
			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {

				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_MOVE_PAGE);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				CString csRange;
				if (!seg["sPage"].isNull()) {
					int iStart = seg["sPage"].asInt();
					CString cs;
					cs.Format(L"%d-", iStart);
					csRange += cs;
				}

				if (!seg["ePage"].isNull()) {
					int iEnd = seg["ePage"].asInt();
					CString cs;
					cs.Format(L"%d", iEnd);
					csRange += cs;
				}
				
				pItem->m_csPageRange += csRange;
				CString cs2 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAGE_RANGE);
				
				pItem->m_csFormatCmd += cs2+ csRange;
				pItem->m_csFormatCmd += L"\r\n";
				

				if (!seg["locationPage"].isNull()) {
					int iInsertAt = seg["locationPage"].asInt();
					if (iInsertAt > 0) {
						if (!seg["location"].isNull()) {
							CStringA csLocation = seg["location"].asCString();
							if (csLocation.Compare("front") == 0) {
								iInsertAt--;
							}
						}
					}
					pItem->m_iInsertAt = iInsertAt - 1;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAGE_RANGE);
					CString csTo; csTo.Format(L"%d", iInsertAt);
					pItem->m_csFormatCmd += cs + csTo;
					pItem->m_csFormatCmd += L"\r\n";
				}

				m_arrCmds.Add(pItem);
			}
			

			
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_RotatePages(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {

			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {

				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_ROTATE_PAGE);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				CString csRange;
				if (!seg["sPage"].isNull()) {
					int iStart = seg["sPage"].asInt();
					CString cs;
					cs.Format(L"%d-", iStart);
					csRange += cs;
				}

				if (!seg["ePage"].isNull()) {
					int iEnd = seg["ePage"].asInt();
					CString cs;
					cs.Format(L"%d", iEnd);
					csRange += cs;
				}
				csRange += L",";
				pItem->m_csPageRange += csRange;
				CString cs2 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAGE_RANGE);
				
				pItem->m_csFormatCmd += cs2 + csRange;
				pItem->m_csFormatCmd += L"\r\n";

				if (!seg["rotate"].isNull()) {
					int r = seg["rotate"].asInt();
					pItem->m_nRotaeAngle = r;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ROTATE_ANGLE);
					CString csR; csR.Format(L"%d", r);
					pItem->m_csFormatCmd += cs + csR;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["pageRange"].isNull()) {
					int nOddEven = seg["pageRange"].asInt();
					pItem->m_nOddEven = nOddEven;

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ODDEVEN);
					CString csOE = CAmdEdt_LanguageMgr::LoadString("AmindPDF", (nOddEven == 1 ? IDS_AGENT_PARAM_ODD : (nOddEven == 2 ? IDS_AGENT_PARAM_EVEN : IDS_AGENT_PARAM_ALL_RANGE)));
					
					pItem->m_csFormatCmd += cs + csOE;
					pItem->m_csFormatCmd += L"\r\n";
				}

				m_arrCmds.Add(pItem);
			}
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_InsertPages(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {

			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {

				
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_INSERT_PAGE);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

				CString csRange;
				if (!seg["sPage"].isNull()) {
					int iStart = seg["sPage"].asInt();
					CString cs;
					cs.Format(L"%d-", iStart);
					csRange += cs;
				}

				if (!seg["ePage"].isNull()) {
					int iEnd = seg["ePage"].asInt();
					CString cs;
					cs.Format(L"%d", iEnd);
					csRange += cs;
				}
				csRange += L",";
				pItem->m_csPageRange += csRange;
				CString cs2 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAGE_RANGE);
				
				pItem->m_csFormatCmd += cs2 + csRange;
				pItem->m_csFormatCmd += L"\r\n";

				if (!seg["pageRange"].isNull()) {
					int nOddEven = seg["pageRange"].asInt();
					pItem->m_nOddEven = nOddEven;

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ODDEVEN);
					CString csOE = CAmdEdt_LanguageMgr::LoadString("AmindPDF", (nOddEven == 1 ? IDS_AGENT_PARAM_ODD : (nOddEven == 2 ? IDS_AGENT_PARAM_EVEN : IDS_AGENT_PARAM_ALL_RANGE)));
					
					pItem->m_csFormatCmd += cs + csOE;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["sourcePath"].isNull()) {
					CString csSrc = _Utf8ToUnicode(seg["sourcePath"].asCString());
					_ChangePathToWin(csSrc);
					pItem->m_csInsertFrom = csSrc;

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_SOURCE_FILE);
					
					pItem->m_csFormatCmd += cs + csSrc;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["targetPath"].isNull()) {
					CString csDest = _Utf8ToUnicode(seg["targetPath"].asCString());
					_ChangePathToWin(csDest);
					pItem->m_csDest = csDest;

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_DEST_FILE);
					
					pItem->m_csFormatCmd += cs + csDest;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["insertPage"].isNull()) {
					int iInsertAt = seg["insertPage"].asInt();
					if (iInsertAt > 0) {
						if (!seg["location"].isNull()) {
							CStringA csLocation = seg["location"].asCString();
							if (csLocation.Compare("front") == 0) {
								iInsertAt--;
							}
						}
					}
					pItem->m_iInsertAt = iInsertAt;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_INSERT_AT);
					CString csTo; csTo.Format(L"%d", iInsertAt);
					pItem->m_csFormatCmd += cs + csTo;
					pItem->m_csFormatCmd += L"\r\n";
				}

				m_arrCmds.Add(pItem);
			}
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_ReplacePages(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {

			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_REPLACE_PAGE);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

				if (!seg["sourcePath"].isNull()) {
					CString csSrc = _Utf8ToUnicode(seg["sourcePath"].asCString());
					_ChangePathToWin(csSrc);
					pItem->m_csInsertFrom = csSrc;

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_REPLACE_FROM);
					
					pItem->m_csFormatCmd += cs + csSrc;
					pItem->m_csFormatCmd += L"\r\n";
				}
				CString csRange2;
				if (!seg["resPage"].isNull()) {
					int iStart = seg["resPage"].asInt();
					CString cs;
					cs.Format(L"%d-", iStart);
					csRange2 += cs;
				}

				if (!seg["redPage"].isNull()) {
					int iEnd = seg["redPage"].asInt();
					CString cs;
					cs.Format(L"%d", iEnd);
					csRange2 += cs;
				}
				csRange2 += L",";
				pItem->m_csSrcPageRange += csRange2;

				CString cs3 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_SOURCE_RANGE);
				
				pItem->m_csFormatCmd += cs3 + csRange2;
				pItem->m_csFormatCmd += L"\r\n";

				
				
				
				if (!seg["targetPath"].isNull()) {
					CString csDest = _Utf8ToUnicode(seg["targetPath"].asCString());
					_ChangePathToWin(csDest);
					pItem->m_arrSrcPDF.Add(csDest);

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_REPLACE_TO);
					
					pItem->m_csFormatCmd += cs + csDest;
					pItem->m_csFormatCmd += L"\r\n";
				}
				CString csRange;
				if (!seg["sPage"].isNull()) {
					int iStart = seg["sPage"].asInt();
					CString cs;
					cs.Format(L"%d-", iStart);
					csRange += cs;
				}

				if (!seg["ePage"].isNull()) {
					int iEnd = seg["ePage"].asInt();
					CString cs;
					cs.Format(L"%d", iEnd);
					csRange += cs;
				}
				csRange += L",";
				pItem->m_csPageRange += csRange;
				CString cs2 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_REPLACE_TO_RANGE);
				
				pItem->m_csFormatCmd += cs2 + csRange;
				pItem->m_csFormatCmd += L"\r\n";

				m_arrCmds.Add(pItem);
			}
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_AddBackground(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {

			
			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_ADD_BG);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

				if (!seg["targetPath"].isNull()) {
					CString csDest = _Utf8ToUnicode(seg["targetPath"].asCString());
					_ChangePathToWin(csDest);
					pItem->m_arrSrcPDF.Add(csDest);

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FILE);
					
					pItem->m_csFormatCmd += cs + csDest;
					pItem->m_csFormatCmd += L"\r\n";
				}

				
				CString csRange;
				if (!seg["sPage"].isNull()) {
					int iStart = seg["sPage"].asInt();
					CString cs;
					cs.Format(L"%d-", iStart);
					csRange += cs;
				}

				if (!seg["ePage"].isNull()) {
					int iEnd = seg["ePage"].asInt();
					CString cs;
					cs.Format(L"%d", iEnd);
					csRange += cs;
				}
				csRange += L",";
				pItem->m_csPageRange += csRange;
				CString cs2 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAGE_RANGE);
				
				pItem->m_csFormatCmd += cs2 + csRange;
				pItem->m_csFormatCmd += L"\r\n";

				if (!seg["type"].isNull()) {
					pItem->m_nSrcType = seg["type"].asInt();
				}
				if (pItem->m_nSrcType == 1) {
					if (!seg["color"].isNull()) {
						CString csClr = _Utf8ToUnicode(seg["color"].asCString());
						COLORREF clr = _ChageClr(csClr);
						pItem->m_clrBg = clr;
						CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_BG_CLR);
						
						pItem->m_csFormatCmd += cs + csClr;
						pItem->m_csFormatCmd += L"\r\n";
					}
				}
				else {
					if (!seg["backgroundFile"].isNull()) {
						CString csFile = _Utf8ToUnicode(seg["backgroundFile"].asCString());
						_ChangePathToWin(csFile);
						pItem->m_csBgFile += csFile;
						CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_BG_SRC);
						
						pItem->m_csFormatCmd += cs + csFile;
						pItem->m_csFormatCmd += L"\r\n";
					}
				}
				if (!seg["transparency"].isNull()) {
					float op = seg["transparency"].asFloat();
					pItem->m_fOpacity = op;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_OPACITY);
					CString csO; csO.Format(L"%d", (int)(op * 100));
					pItem->m_csFormatCmd += cs + csO;
					pItem->m_csFormatCmd += L"\r\n";
				}
				

				
				m_arrCmds.Add(pItem);
			}
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_ModifyBackground(int iOp, Json::Value& op){
	Json::Value params = op["params"];
	if (params.isArray()) {


		int nParams = params.size();
		for (int i = 0; i < nParams; i++) {
			Json::Value seg = params[i];
			if (seg["subCode"].asInt() == 1) {
				continue;
			}
			_CmdItem* pItem = new _CmdItem();
			pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_MODIFY_BG);
			pItem->m_csFormatCmd += L"\r\n";
			pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

			if (!seg["targetPath"].isNull()) {
				CString csDest = _Utf8ToUnicode(seg["targetPath"].asCString());
				_ChangePathToWin(csDest);
				pItem->m_arrSrcPDF.Add(csDest);

				CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FILE);
				
				pItem->m_csFormatCmd += cs + csDest;
				pItem->m_csFormatCmd += L"\r\n";
			}

			CString csRange;
			if (!seg["sPage"].isNull()) {
				int iStart = seg["sPage"].asInt();
				CString cs;
				cs.Format(L"%d-", iStart);
				csRange += cs;
			}

			if (!seg["ePage"].isNull()) {
				int iEnd = seg["ePage"].asInt();
				CString cs;
				cs.Format(L"%d", iEnd);
				csRange += cs;
			}
			csRange += L",";
			pItem->m_csPageRange += csRange;
			CString cs2 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAGE_RANGE);
			
			pItem->m_csFormatCmd += cs2 + csRange;
			pItem->m_csFormatCmd += L"\r\n";

			if (!seg["type"].isNull()) {
				pItem->m_nSrcType = seg["type"].asInt();
			}
			if (pItem->m_nSrcType == 1) {
				if (!seg["color"].isNull()) {
					CString csClr = _Utf8ToUnicode(seg["color"].asCString());
					COLORREF clr = _ChageClr(csClr);
					pItem->m_clrBg = clr;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_BG_CLR);
					
					pItem->m_csFormatCmd += cs + csClr;
					pItem->m_csFormatCmd += L"\r\n";
				}
			}
			else {
				if (!seg["backgroundFile"].isNull()) {
					CString csFile = _Utf8ToUnicode(seg["backgroundFile"].asCString());
					_ChangePathToWin(csFile);
					pItem->m_csBgFile += csFile;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_BG_SRC);
					
					pItem->m_csFormatCmd += cs + csFile;
					pItem->m_csFormatCmd += L"\r\n";
				}
			}
			if (!seg["transparency"].isNull()) {
				float op = seg["transparency"].asFloat();
				pItem->m_fOpacity = op;
				CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_OPACITY);
				CString csO; csO.Format(L"%d", (int)(op * 100));
				pItem->m_csFormatCmd += cs + csO;
				pItem->m_csFormatCmd += L"\r\n";
			}



			m_arrCmds.Add(pItem);

			m_arrCmds.Add(pItem);
		}
		return TRUE;
	}
	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_RemoveBackgound(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {


			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_REMOVE_BG);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;


				BOOL bAllPages = FALSE;
				CString csRange;
				if (!seg["sPage"].isNull()) {
					int iStart = seg["sPage"].asInt();
					bAllPages = (-1 == iStart);
					CString cs;
					cs.Format(L"%d-", iStart);
					csRange += cs;
				}

				if (!seg["ePage"].isNull()) {
					int iEnd = seg["ePage"].asInt();
					CString cs;
					cs.Format(L"%d", iEnd);
					csRange += cs;
					bAllPages = (-1 == iEnd);
				}
				
				pItem->m_csPageRange += csRange;

				CString cs2 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAGE_RANGE);
				if (bAllPages) {
					cs2 += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ALL_PAGES);
				}
				else {
					cs2 += csRange;
				}
				pItem->m_csFormatCmd += cs2;
				pItem->m_csFormatCmd += L"\r\n";

				if (!seg["open"].isNull()) {
					int bAllOpen = seg["open"].asInt();
					pItem->m_bAllOpenedDoc = bAllOpen;

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FILE);
					pItem->m_csFormatCmd += cs;
					if (bAllOpen) {
						pItem->m_csFormatCmd += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ALL_OPENED_DOC);
					}
					pItem->m_csFormatCmd += L"\r\n";
				}

				m_arrCmds.Add(pItem);

				
			}
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_AddWatermark(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {


			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_ADD_WM);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

				if (!seg["targetPath"].isNull()) {
					CString csDest = _Utf8ToUnicode(seg["targetPath"].asCString());
					_ChangePathToWin(csDest);
					pItem->m_arrSrcPDF.Add(csDest);

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FILE);
					
					pItem->m_csFormatCmd += cs+ csDest;
					pItem->m_csFormatCmd += L"\r\n";
				}

				BOOL bAllPages = FALSE;
				CString csRange;
				if (!seg["sPage"].isNull()) {
					int iStart = seg["sPage"].asInt();
					bAllPages = (-1 == iStart);
					CString cs;
					cs.Format(L"%d-", iStart);
					csRange += cs;
				}

				if (!seg["ePage"].isNull()) {
					int iEnd = seg["ePage"].asInt();
					CString cs;
					cs.Format(L"%d", iEnd);
					csRange += cs;
					bAllPages = (-1 == iEnd);
				}
				csRange += L",";
				pItem->m_csPageRange += csRange;

				CString cs2 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAGE_RANGE);
				if (bAllPages) {
					cs2 += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ALL_PAGES);
				}
				else {
					cs2 += csRange;
				}
				pItem->m_csFormatCmd += cs2;
				pItem->m_csFormatCmd += L"\r\n";

				if (!seg["type"].isNull()) {
					pItem->m_nSrcType = seg["type"].asInt();
				}
				if (pItem->m_nSrcType == 1) {
					if (!seg["text"].isNull()) {
						CString csText= _Utf8ToUnicode(seg["text"].asCString());
						pItem->m_csWMText = csText;
						CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_WM_TEXT);
						
						pItem->m_csFormatCmd += cs + csText;
						pItem->m_csFormatCmd += L"\r\n";
					}
					if (!seg["color"].isNull()) {
						CString csClr = _Utf8ToUnicode(seg["color"].asCString());;
						pItem->m_clrText = _ChageClr(csClr);

						CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT_CLR);
						
						pItem->m_csFormatCmd += cs + csClr;
						pItem->m_csFormatCmd += L"\r\n";
					}
					if (!seg["font"].isNull()) {
						CString csFont = _Utf8ToUnicode(seg["font"].asCString());;
						pItem->m_csFont = csFont;

						CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT);
						
						pItem->m_csFormatCmd += cs + csFont;
						pItem->m_csFormatCmd += L"\r\n";
					}
					if (!seg["fontSize"].isNull()) {
						int s = seg["fontSize"].asInt();
						pItem->m_nFontSize = s;

						CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT_SIZE);
						CString csSize; csSize.Format(L"%d", s);
						pItem->m_csFormatCmd += cs + csSize;
						pItem->m_csFormatCmd += L"\r\n";
					}
				}
				else {
					if (!seg["watermarkFile"].isNull()) {
						CString csFile = _Utf8ToUnicode(seg["watermarkFile"].asCString());
						_ChangePathToWin(csFile);
						pItem->m_csWMFile += csFile;
						CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_WM_SRC_FILE);
						
						pItem->m_csFormatCmd += cs + csFile;
						pItem->m_csFormatCmd += L"\r\n";
					}
				}
				if (!seg["transparency"].isNull()) {
					float op = seg["transparency"].asFloat();
					pItem->m_fOpacity = op;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_OPACITY);
					CString csO; csO.Format(L"%d", (int)(op * 100));
					pItem->m_csFormatCmd += cs + csO;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["rotate"].isNull()) {
					int r = seg["rotate"].asInt();
					pItem->m_nRotaeAngle = r;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ROTATE_ANGLE);
					CString csR; csR.Format(L"%d", r);
					pItem->m_csFormatCmd += cs + csR;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["location"].isNull()) {
					CString csLayout = _Utf8ToUnicode(seg["location"].asCString());
					pItem->m_csLayout = csLayout;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_WM_LAYOUT);
					
					pItem->m_csFormatCmd += cs + csLayout;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["zOrder"].isNull()) {
					CString csLayout = _Utf8ToUnicode(seg["zOrder"].asCString());
					pItem->m_nTopOrBottom = (csLayout.Compare(L"front") == 0 ? 1 : 2);

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_WM_BEHIND);
					
					pItem->m_csFormatCmd += cs + CAmdEdt_LanguageMgr::LoadString("AmindPDF", ((pItem->m_nTopOrBottom == 2) ? IDS_AGENT_PARAM_NO : IDS_AGENT_PARAM_YES));
					pItem->m_csFormatCmd += L"\r\n";
				}
				


				m_arrCmds.Add(pItem);
			}
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_EditWatermark(int iOp, Json::Value& op){
	Json::Value params = op["params"];
	if (params.isArray()) {


		int nParams = params.size();
		for (int i = 0; i < nParams; i++) {
			Json::Value seg = params[i];
			if (seg["subCode"].asInt() == 1) {
				continue;
			}
			_CmdItem* pItem = new _CmdItem();
			pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_EDIT_WM);
			pItem->m_csFormatCmd += L"\r\n";
			pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

			BOOL bAllPages = FALSE;
			CString csRange;
			if (!seg["sPage"].isNull()) {
				int iStart = seg["sPage"].asInt();
				bAllPages = (-1 == iStart);
				CString cs;
				cs.Format(L"%d-", iStart);
				csRange += cs;
			}

			if (!seg["ePage"].isNull()) {
				int iEnd = seg["ePage"].asInt();
				CString cs;
				cs.Format(L"%d", iEnd);
				csRange += cs;
				bAllPages = (-1 == iEnd);
			}
			csRange += L",";
			pItem->m_csPageRange += csRange;

			CString cs2 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAGE_RANGE);
			if (bAllPages) {
				cs2 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ALL_PAGES);
			}
			else {
				cs2 += csRange;
			}
			pItem->m_csFormatCmd += cs2;
			pItem->m_csFormatCmd += L"\r\n";

			if (!seg["type"].isNull()) {
				pItem->m_nSrcType = seg["type"].asInt();
			}
			if (pItem->m_nSrcType == 1) {
				if (!seg["text"].isNull()) {
					CString csText = _Utf8ToUnicode(seg["text"].asCString());
					pItem->m_csWMText = csText;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_WM_TEXT);
					
					pItem->m_csFormatCmd += cs + csText;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["color"].isNull()) {
					CString csClr = _Utf8ToUnicode(seg["color"].asCString());;
					pItem->m_clrText = _ChageClr(csClr);

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT_CLR);
					
					pItem->m_csFormatCmd += cs + csClr;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["font"].isNull()) {
					CString csFont = _Utf8ToUnicode(seg["font"].asCString());;
					pItem->m_csFont = csFont;

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT);
					
					pItem->m_csFormatCmd += cs + csFont;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["fontSize"].isNull()) {
					int s = seg["fontSize"].asInt();
					pItem->m_nFontSize = s;

					CString cs= CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT_SIZE);
					CString csS; csS.Format(L"%d", s);
					pItem->m_csFormatCmd += cs + csS;
					pItem->m_csFormatCmd += L"\r\n";
				}
			}
			else {
				if (!seg["watermarkFile"].isNull()) {
					CString csFile = _Utf8ToUnicode(seg["watermarkFile"].asCString());
					_ChangePathToWin(csFile);
					pItem->m_csWMFile += csFile;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_WM_SRC_FILE);
					
					pItem->m_csFormatCmd += cs + csFile;
					pItem->m_csFormatCmd += L"\r\n";
				}
			}
			if (!seg["transparency"].isNull()) {
				float op = seg["transparency"].asFloat();
				pItem->m_fOpacity = op;
				CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_OPACITY);
				CString csO; csO.Format(L"%d", (int)(op * 100));
				pItem->m_csFormatCmd += cs + csO;
				pItem->m_csFormatCmd += L"\r\n";
			}
			if (!seg["rotate"].isNull()) {
				int r = seg["rotate"].asInt();
				pItem->m_nRotaeAngle = r;
				CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ROTATE_ANGLE);
				CString csR; csR.Format(L"%d", r);
				pItem->m_csFormatCmd += cs + csR;
				pItem->m_csFormatCmd += L"\r\n";
			}
			if (!seg["location"].isNull()) {
				CString csLayout = _Utf8ToUnicode(seg["location"].asCString());
				pItem->m_csLayout = csLayout;
				CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_WM_LAYOUT);
				
				pItem->m_csFormatCmd += cs + csLayout;
				pItem->m_csFormatCmd += L"\r\n";
			}
			if (!seg["zOrder"].isNull()) {
				CString csLayout = _Utf8ToUnicode(seg["zOrder"].asCString());
				pItem->m_nTopOrBottom = (csLayout.Compare(L"front") == 0 ? 1 : 2);

				CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_WM_BEHIND);
				
				pItem->m_csFormatCmd += cs + CAmdEdt_LanguageMgr::LoadString("AmindPDF", ((pItem->m_nTopOrBottom == 2) ? IDS_AGENT_PARAM_NO : IDS_AGENT_PARAM_YES));
				pItem->m_csFormatCmd += L"\r\n";
			}
			if (!seg["targetPath"].isNull()) {
				CString csDest = _Utf8ToUnicode(seg["targetPath"].asCString());
				_ChangePathToWin(csDest);
				pItem->m_arrSrcPDF.Add(csDest);

				CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FILE);
				
				pItem->m_csFormatCmd += cs + csDest;
				pItem->m_csFormatCmd += L"\r\n";
			}


			m_arrCmds.Add(pItem);
		}
		return TRUE;
	}
	
	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_RemoveWatermark(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {


			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_DELETE_WM);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

				BOOL bAllPages = FALSE;
				CString csRange;
				if (!seg["sPage"].isNull()) {
					int iStart = seg["sPage"].asInt();
					bAllPages = (-1 == iStart);
					CString cs;
					cs.Format(L"%d-", iStart);
					csRange += cs;
				}

				if (!seg["ePage"].isNull()) {
					int iEnd = seg["ePage"].asInt();
					CString cs;
					cs.Format(L"%d", iEnd);
					csRange += cs;
					bAllPages = (-1 == iEnd);
				}

				pItem->m_csPageRange += csRange;

				CString cs2 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAGE_RANGE);
				if (bAllPages) {
					cs2 += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ALL_PAGES);
				}
				else {
					cs2 += csRange;
				}
				pItem->m_csFormatCmd += cs2;
				pItem->m_csFormatCmd += L"\r\n";

				if (!seg["pageRange"].isNull()) {
					int nOddEven = seg["pageRange"].asInt();
					pItem->m_nOddEven = nOddEven;

					pItem->m_nOddEven = nOddEven;
					
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ODDEVEN);
					CString csOE = CAmdEdt_LanguageMgr::LoadString("AmindPDF", (nOddEven == 1 ? IDS_AGENT_PARAM_ODD : (nOddEven == 2 ? IDS_AGENT_PARAM_EVEN : IDS_AGENT_PARAM_ALL_RANGE)));
					
					pItem->m_csFormatCmd += cs + csOE;

					pItem->m_csFormatCmd += L"\r\n";
				}

				if (!seg["open"].isNull()) {
					int bAllOpen = seg["open"].asInt();
					pItem->m_bAllOpenedDoc = bAllOpen;

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FILE);
					cs += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ALL_OPENED_DOC);
					pItem->m_csFormatCmd += cs;
					pItem->m_csFormatCmd += L"\r\n";
				}

				m_arrCmds.Add(pItem);


			}
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_AddHeaderFooter(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {


			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_ADD_HF);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

				BOOL bAllPages = FALSE;
				CString csRange;
				if (!seg["sPage"].isNull()) {
					int iStart = seg["sPage"].asInt();
					bAllPages = (-1 == iStart);
					CString cs;
					cs.Format(L"%d-", iStart);
					csRange += cs;
				}

				if (!seg["ePage"].isNull()) {
					int iEnd = seg["ePage"].asInt();
					CString cs;
					cs.Format(L"%d", iEnd);
					csRange += cs;
					bAllPages = (-1 == iEnd);
				}
				csRange += L",";
				pItem->m_csPageRange += csRange;

				CString cs2 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAGE_RANGE);
				if (bAllPages) {
					cs2 += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ALL_PAGES);
				}
				else {
					cs2+=csRange;
				}
				pItem->m_csFormatCmd += cs2;
				pItem->m_csFormatCmd += L"\r\n";

				if (!seg["pageRange"].isNull()) {
					int nOddEven = seg["pageRange"].asInt();
					
					pItem->m_nOddEven = nOddEven;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ODDEVEN);
					CString csOE = CAmdEdt_LanguageMgr::LoadString("AmindPDF", (nOddEven == 1 ? IDS_AGENT_PARAM_ODD : (nOddEven == 2 ? IDS_AGENT_PARAM_EVEN : IDS_AGENT_PARAM_ALL_RANGE)));
					
					pItem->m_csFormatCmd += cs + csOE;
					pItem->m_csFormatCmd += L"\r\n";
				}

				if (!seg["open"].isNull()) {
					int bAllOpen = seg["open"].asInt();
					pItem->m_bAllOpenedDoc = bAllOpen;

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FILE);
					cs += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ALL_OPENED_DOC);
					pItem->m_csFormatCmd += cs;
					pItem->m_csFormatCmd += L"\r\n";
				}

				
				if (!seg["headerText"].isNull()) {
					if (!seg["headerLocation"].isNull()) {
						pItem->m_csHeaderLayout = _Utf8ToUnicode(seg["headerLocation"].asCString());
					}

					CString csHeader = _Utf8ToUnicode(seg["headerText"].asCString());
					if (pItem->m_csHeaderLayout.Compare(L"left") == 0) {
						pItem->m_csTopLeft = csHeader;
					}
					else if (pItem->m_csHeaderLayout.Compare(L"center") == 0) {
						pItem->m_csTopCenter = csHeader;
					}
					else if (pItem->m_csHeaderLayout.Compare(L"right") == 0){
						pItem->m_csTopRight = csHeader;
					}

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_HEAD_TEXT);
					
					pItem->m_csFormatCmd += cs + csHeader;
					pItem->m_csFormatCmd += L"\r\n";

					
				}
				if (!seg["footerText"].isNull()) {
					if (!seg["footerLocation"].isNull()) {
						pItem->m_csFooterLayout = _Utf8ToUnicode(seg["footerLocation"].asCString());
					}

					CString csHeader = _Utf8ToUnicode(seg["footerText"].asCString());
					if (pItem->m_csFooterLayout.Compare(L"left") == 0) {
						pItem->m_csBottomLeft = csHeader;
					}
					else if (pItem->m_csFooterLayout.Compare(L"center") == 0) {
						pItem->m_csBottomCenter = csHeader;
					}
					else if (pItem->m_csFooterLayout.Compare(L"right") == 0) {
						pItem->m_csBottomRight = csHeader;
					}

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FOOTER_TEXT);
					
					pItem->m_csFormatCmd += cs + csHeader;
					pItem->m_csFormatCmd += L"\r\n";

					
				}

				if (!seg["color"].isNull()) {
					CString csClr = _Utf8ToUnicode(seg["color"].asCString());;
					pItem->m_clrText = _ChageClr(csClr);

					CString cs= CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT_CLR);
					
					pItem->m_csFormatCmd += cs + csClr;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["font"].isNull()) {
					CString csFont = _Utf8ToUnicode(seg["font"].asCString());;
					pItem->m_csFont = csFont;

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT);
					
					pItem->m_csFormatCmd += cs + csFont;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["fontSize"].isNull()) {
					int s = seg["fontSize"].asInt();
					pItem->m_nFontSize = s;

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT_SIZE);
					CString csSize; csSize.Format(L"%d", s);
					pItem->m_csFormatCmd += cs + csSize;
					pItem->m_csFormatCmd += L"\r\n";
				}
				CString csStyle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT_STYLE);
				if (!seg["bold"].isNull()) {
					int s = seg["bold"].asInt();
					pItem->m_nBold = s ? 1 : 0;

					if (pItem->m_nBold) {
						csStyle += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT_BOLD);
					}
					
				}
				if (!seg["italic"].isNull()) {
					int s = seg["italic"].asInt();
					pItem->m_nItalic = s ? 1 : 0;

					if (pItem->m_nItalic) {
						csStyle += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT_ITALIC);
					}
				}
				pItem->m_csFormatCmd += L"\r\n";
				m_arrCmds.Add(pItem);


			}
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_ModifyHeaderFooter(int iOp, Json::Value& op){
	return ParseParm_AddHeaderFooter(iOp, op);
}
BOOL CPDFAgentCmdParser::ParseParm_RemoveHeaderFooter(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {


			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_DELETE_HF);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

				BOOL bAllPages = FALSE;
				CString csRange;
				if (!seg["sPage"].isNull()) {
					int iStart = seg["sPage"].asInt();
					bAllPages = (-1 == iStart);
					CString cs;
					cs.Format(L"%d-", iStart);
					csRange += cs;
				}

				if (!seg["ePage"].isNull()) {
					int iEnd = seg["ePage"].asInt();
					CString cs;
					cs.Format(L"%d", iEnd);
					csRange += cs;
					bAllPages = (-1 == iEnd);
				}

				pItem->m_csPageRange += csRange;

				CString cs2 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAGE_RANGE);
				if (bAllPages) {
					cs2 += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ALL_PAGES);
				}
				else {
					cs2 += csRange;
				}
				pItem->m_csFormatCmd += cs2;
				pItem->m_csFormatCmd += L"\r\n";

				if (!seg["pageRange"].isNull()) {
					int nOddEven = seg["pageRange"].asInt();
					pItem->m_nOddEven = nOddEven;

					pItem->m_nOddEven = nOddEven;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ODDEVEN);
					CString csOE = CAmdEdt_LanguageMgr::LoadString("AmindPDF", (nOddEven == 1 ? IDS_AGENT_PARAM_ODD : (nOddEven == 2 ? IDS_AGENT_PARAM_EVEN : IDS_AGENT_PARAM_ALL_RANGE)));
					
					pItem->m_csFormatCmd += cs + csOE;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["type"].isNull()) {
					int type = seg["type"].asInt();
				}

				if (!seg["open"].isNull()) {
					int bAllOpen = seg["open"].asInt();
					pItem->m_bAllOpenedDoc = bAllOpen;

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FILE);
					cs += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ALL_OPENED_DOC);
					pItem->m_csFormatCmd += cs;
					pItem->m_csFormatCmd += L"\r\n";
				}

				m_arrCmds.Add(pItem);


			}
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_AddBates(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {


			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_ADD_BATES);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

				if (!seg["prefix"].isNull()) {
					CString csPrefix = _Utf8ToUnicode(seg["prefix"].asCString());;
					pItem->m_csPrefix = csPrefix;

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_BATES_PREFIX);
					
					pItem->m_csFormatCmd += cs + csPrefix;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["suffix"].isNull()) {
					CString csSuffix = _Utf8ToUnicode(seg["suffix"].asCString());;
					pItem->m_csSufix = csSuffix;

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_BATES_SUFFIX);
					
					pItem->m_csFormatCmd += cs + csSuffix;
					pItem->m_csFormatCmd += L"\r\n";
				}

				if (!seg["startNumber"].isNull()) {
					CString csStart = _Utf8ToUnicode(seg["startNumber"].asCString());;
					pItem->m_csStartNumber = csStart;

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_BATES_START_N);
					
					pItem->m_csFormatCmd += cs + csStart;
					pItem->m_csFormatCmd += L"\r\n";
				}

				if (!seg["targetPath"].isNull()) {
					CString csFile = _Utf8ToUnicode(seg["targetPath"].asCString());
					_ChangePathToWin(csFile);
					pItem->m_arrSrcPDF.Add(csFile);

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FILE);
					
					pItem->m_csFormatCmd += cs + csFile;
					pItem->m_csFormatCmd += L"\r\n";
				}

				if (!seg["open"].isNull()) {
					int bAllOpen = seg["open"].asInt();
					pItem->m_bAllOpenedDoc = bAllOpen;

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FILE);
					cs += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ALL_OPENED_DOC);
					pItem->m_csFormatCmd += cs;
					pItem->m_csFormatCmd += L"\r\n";
				}

				

				if (!seg["color"].isNull()) {
					CString csClr = _Utf8ToUnicode(seg["color"].asCString());;
					pItem->m_clrText = _ChageClr(csClr);

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT_CLR);
					
					pItem->m_csFormatCmd += cs + csClr;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["font"].isNull()) {
					CString csFont = _Utf8ToUnicode(seg["font"].asCString());;
					pItem->m_csFont = csFont;

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT);
					
					pItem->m_csFormatCmd += cs + csFont;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["fontSize"].isNull()) {
					int s = seg["fontSize"].asInt();
					pItem->m_nFontSize = s;

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT_SIZE);
					CString csS; csS.Format(L"%d", s);
					pItem->m_csFormatCmd += cs + csS;
					pItem->m_csFormatCmd += L"\r\n";
				}
				CString csStyle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT_STYLE);
				if (!seg["bold"].isNull()) {
					int s = seg["bold"].asInt();
					pItem->m_nBold = s ? 1 : 0;;

					if (pItem->m_nBold) {
						csStyle += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT_BOLD);
					}
				}
				if (!seg["italic"].isNull()) {
					int s = seg["italic"].asInt();
					pItem->m_nItalic = s ? 1 : 0;;

					if (pItem->m_nItalic) {
						csStyle += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FONT_ITALIC);
					}
					
				}
				pItem->m_csFormatCmd += L"\r\n";
				m_arrCmds.Add(pItem);


			}
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_RemoveBates(int iOp, Json::Value& op){
	
	
	
	
	Json::Value params = op["params"];
	if (params.isArray()) {
		for (Json::ArrayIndex i = 0; i < params.size(); i++) {
			Json::Value seg = params[i];
			if (seg["subCode"].asInt() == 1) {
				continue;
			}
			_CmdItem* pItem = new _CmdItem();
			pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_DELETE_BATES);
			pItem->m_csFormatCmd += L"\r\n";
			pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
			m_arrCmds.Add(pItem);
		}
		return TRUE;
	}
	
	if (params.isObject()) {
		if (params["subCode"].asInt() == 1) {
			return FALSE;
		}
		_CmdItem* pItem = new _CmdItem();
		pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_DELETE_BATES);
		pItem->m_csFormatCmd += L"\r\n";
		pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
		m_arrCmds.Add(pItem);
		return TRUE;
	}
	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_AddPwd(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {


			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_ADD_PWD);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

				if (!seg["password"].isNull()) {
					CString csPwd = _Utf8ToUnicode(seg["password"].asCString());
					pItem->m_csOpenPwd = csPwd;
				}
				m_arrCmds.Add(pItem);


			}
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_RemovePwd(int iOp, Json::Value& op){
	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_ModifyPwd(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {


			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_MODIFY_PWD);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

				if (!seg["password"].isNull()) {
					CString csPwd = _Utf8ToUnicode(seg["password"].asCString());
					pItem->m_csOpenPwd = csPwd;
				}

				if (!seg["originalPassword"].isNull()) {
					CString csPwd = _Utf8ToUnicode(seg["originalPassword"].asCString());
					pItem->m_csSrcOpenPwd = csPwd;
				}

				m_arrCmds.Add(pItem);


			}
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_SetPermission(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {


			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_SET_PERMS);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

				if (!seg["password"].isNull()) {
					CString csPwd = _Utf8ToUnicode(seg["password"].asCString());
					pItem->m_csPerPwd = csPwd;
				}

				if (!seg["addAnnotation"].isNull()) {
					int n = seg["addAnnotation"].asInt();
					pItem->m_bComment = n;

					CString cs;
					cs.Format(L"%s%s", CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_PARAM_PERMS_COMMENT), CAmdEdt_LanguageMgr::LoadString("AmindPDF", (n == 0) ? IDS_AGENT_OP_PARAM_PERMS_ALLOW : IDS_AGENT_OP_PARAM_PERMS_DISTRIBUT));
					pItem->m_csFormatCmd += cs;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["editForm"].isNull()) {
					int n = seg["editForm"].asInt();
					pItem->m_bInterForm = n;

					CString cs;
					cs.Format(L"%s%s", CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_PARAM_PERMS_FORM), CAmdEdt_LanguageMgr::LoadString("AmindPDF", (n == 0) ? IDS_AGENT_OP_PARAM_PERMS_ALLOW : IDS_AGENT_OP_PARAM_PERMS_DISTRIBUT));
					
					pItem->m_csFormatCmd += cs;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["extractPage"].isNull()) {
					int n = seg["extractPage"].asInt();
					pItem->m_bExtactPages = n;

					CString cs;
					cs.Format(L"%s%s", CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_PARAM_PERMS_EXTRACT), CAmdEdt_LanguageMgr::LoadString("AmindPDF", (n == 0) ? IDS_AGENT_OP_PARAM_PERMS_ALLOW : IDS_AGENT_OP_PARAM_PERMS_DISTRIBUT));
					
					pItem->m_csFormatCmd += cs;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["copyText"].isNull()) {
					int n = seg["copyText"].asInt();
					pItem->m_bCopyText = n;

					CString cs;
					cs.Format(L"%s%s", CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_PARAM_PERMS_COPY), CAmdEdt_LanguageMgr::LoadString("AmindPDF", (n == 0) ? IDS_AGENT_OP_PARAM_PERMS_ALLOW : IDS_AGENT_OP_PARAM_PERMS_DISTRIBUT));
					
					pItem->m_csFormatCmd += cs;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["print"].isNull()) {
					int n = seg["print"].asInt();
					pItem->m_bPrint = n;

					CString cs;
					cs.Format(L"%s%s", CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_PARAM_PERMS_PRT), CAmdEdt_LanguageMgr::LoadString("AmindPDF", (n == 0) ? IDS_AGENT_OP_PARAM_PERMS_ALLOW : IDS_AGENT_OP_PARAM_PERMS_DISTRIBUT));
					
					pItem->m_csFormatCmd += cs;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["edit"].isNull()) {
					int n = seg["edit"].asInt();
					pItem->m_bEdit = n;

					CString cs;
					cs.Format(L"%s%s", CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_PARAM_PERMS_EDIT), CAmdEdt_LanguageMgr::LoadString("AmindPDF", (n == 0) ? IDS_AGENT_OP_PARAM_PERMS_ALLOW : IDS_AGENT_OP_PARAM_PERMS_DISTRIBUT));
					
					pItem->m_csFormatCmd += cs;
					pItem->m_csFormatCmd += L"\r\n";
				}
				
				if (!seg["targetPath"].isNull()) {
					CString csFile = _Utf8ToUnicode(seg["targetPath"].asCString());;
					pItem->m_arrSrcPDF.Add(csFile);

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FILE);
					
					pItem->m_csFormatCmd += cs + csFile;
					pItem->m_csFormatCmd += L"\r\n";
				}


				m_arrCmds.Add(pItem);


			}
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_RemovePermisssion(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {


			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_DELETE_PERMS);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

				
				if (!seg["targetPath"].isNull()) {
					CString csFile = _Utf8ToUnicode(seg["targetPath"].asCString());
					_ChangePathToWin(csFile);
					pItem->m_arrSrcPDF.Add(csFile);

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_FILE);
					
					pItem->m_csFormatCmd += cs + csFile;
					pItem->m_csFormatCmd += L"\r\n";
				}


				m_arrCmds.Add(pItem);


			}
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_Redact(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {

			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_REDACT);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

				if (!seg["text"].isNull()) {
					CString csText = _Utf8ToUnicode(seg["text"].asCString());
					pItem->m_csEditText = csText;

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_PARAM_REDACT_TEXT);
					
					pItem->m_csFormatCmd += cs + csText;
					pItem->m_csFormatCmd += L"\r\n";
				}

				BOOL bAllPages = FALSE;
				CString csRange;
				if (!seg["sPage"].isNull()) {
					int iStart = seg["sPage"].asInt();
					bAllPages = (-1 == iStart);
					CString cs;
					cs.Format(L"%d-", iStart);
					csRange += cs;
				}

				if (!seg["ePage"].isNull()) {
					int iEnd = seg["ePage"].asInt();
					CString cs;
					cs.Format(L"%d", iEnd);
					csRange += cs;
					bAllPages = (-1 == iEnd);
				}

				pItem->m_csPageRange += csRange;

				CString cs2 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAGE_RANGE);
				if (bAllPages) {
					cs2 += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ALL_PAGES);
				}
				else {
					cs2+= csRange;
				}
				pItem->m_csFormatCmd += cs2;
				pItem->m_csFormatCmd += L"\r\n";

				if (!seg["color"].isNull()) {
					CString csClr = _Utf8ToUnicode(seg["color"].asCString());;
					pItem->m_clrText = _ChageClr(csClr);

					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_PARAM_OVER_CLR);
					
					pItem->m_csFormatCmd += cs + csClr;
					pItem->m_csFormatCmd += L"\r\n";
				}
				

				m_arrCmds.Add(pItem);


			}
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_Save(int iOp, Json::Value& op){

	_CmdItem* pItem = new _CmdItem();
	pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_SAVE);
	pItem->m_csFormatCmd += L"\r\n";
	pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
	m_arrCmds.Add(pItem);
	return TRUE;
}
BOOL CPDFAgentCmdParser::ParseParm_SaveAs(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {


			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_SAVE_AS);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

				if (!seg["targetPath"].isNull()) {
					CString csPath = _Utf8ToUnicode(seg["targetPath"].asCString());
					_ChangePathToWin(csPath);
					pItem->m_csSavePath = csPath;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_DEST_FILE);
					
					pItem->m_csFormatCmd += cs + csPath;
					pItem->m_csFormatCmd += L"\r\n";
				}

				

				m_arrCmds.Add(pItem);


			}
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_SplitPDF(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {


			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_SPLIT);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
				if (!seg["type"].isNull()) {
					int nType = seg["type"].asInt();
					pItem->m_nSplitMode = nType;

					
				}
				CString csMode = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_PARAM_SPLIT_MODE);
				if (pItem->m_nSplitMode == 1) {
					if (!seg["volume"].isNull()) {
						pItem->m_fDocSize = seg["volume"].asFloat();

						CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_PARAM_SPLIT_MAXSIZE);
						CString csSize; csSize.Format(L"%fMB", pItem->m_fDocSize);
						pItem->m_csFormatCmd += cs + csSize;
						

					}
				}
				else if (pItem->m_nSplitMode == 2) {
					CString cs= CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_PARAM_SPLIT_TOPBM);
					
					pItem->m_csFormatCmd += cs;
					
				}
				else if (pItem->m_nSplitMode == 3) {
					if (!seg["page"].isNull()) {
						pItem->m_nDestPageNum = seg["page"].asFloat();

						CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_PARAM_SPLIT_MAXPAGES);
						CString csN;
						csN.Format(L"%d", pItem->m_nDestPageNum);
						pItem->m_csFormatCmd += cs+ csN;

					}
				}
				pItem->m_csFormatCmd += L"\r\n";

				if (!seg["targetPath"].isNull()) {
					CString csPath = _Utf8ToUnicode(seg["targetPath"].asCString());
					_ChangePathToWin(csPath);
					pItem->m_arrSrcPDF.Add(csPath);
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_DEST_FILE);
					
					pItem->m_csFormatCmd += cs + csPath;
					pItem->m_csFormatCmd += L"\r\n";
				}
				m_arrCmds.Add(pItem);


			}
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_CombinPDF(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {


			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_COMBINPDF);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

				if (!seg["fileType"].isNull()) {
					CString csType = _Utf8ToUnicode(seg["fileType"].asCString());
					pItem->m_csCombinFileSrcType = csType;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_SOURCE_TYPE);
					
					pItem->m_csFormatCmd += cs + csType;
					pItem->m_csFormatCmd += L"\r\n";
				}
				
				if (!seg["targetPath"].isNull()) {
					CString csPath = _Utf8ToUnicode(seg["targetPath"].asCString());
					_ChangePathToWin(csPath);
					pItem->m_csSavePath = csPath;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_DEST_FILE);
					
					pItem->m_csFormatCmd += cs + csPath;
					pItem->m_csFormatCmd += L"\r\n";
				}
				if (!seg["path"].isNull()) {
					CString csPath = _Utf8ToUnicode(seg["path"].asCString());
					_ChangePathToWin(csPath);
					int iStart = 0;
					int nPos = csPath.Find(L',', iStart);
					if (nPos > 0) {
						while (nPos > 0) {
							CString csSub = csPath.Mid(iStart, nPos - iStart);
							pItem->m_arrSrcPDF.Add(csSub);
							iStart = nPos + 1;
							if (iStart >= csPath.GetLength()) {
								break;
							}
							nPos = csPath.Find(L',', iStart);
						}
						if (iStart > 0 && iStart < csPath.GetLength()) {
							CString csSub = csPath.Mid(iStart, csPath.GetLength()-1 - iStart);
							pItem->m_arrSrcPDF.Add(csSub);
						}
					}
					else {
						pItem->m_arrSrcPDF.Add(csPath);
					}
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_COMBIN_SOURCE);
					
					pItem->m_csFormatCmd += cs + csPath;
					pItem->m_csFormatCmd += L"\r\n";
				}
				m_arrCmds.Add(pItem);


			}
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_ExportImgs(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {


			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_EXPORT_IMGS);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

				BOOL bAllPages = FALSE;
				CString csRange;
				if (!seg["sPage"].isNull()) {
					int iStart = seg["sPage"].asInt();
					bAllPages = (-1 == iStart);
					CString cs;
					cs.Format(L"%d-", iStart);
					csRange += cs;
				}

				if (!seg["ePage"].isNull()) {
					int iEnd = seg["ePage"].asInt();
					CString cs;
					cs.Format(L"%d", iEnd);
					csRange += cs;
					bAllPages = (-1 == iEnd);
				}

				pItem->m_csPageRange += csRange;

				CString cs2 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAGE_RANGE);
				if (bAllPages) {
					cs2 += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ALL_PAGES);
				}
				else {
					cs2 += csRange;
				}
				pItem->m_csFormatCmd += cs2;
				pItem->m_csFormatCmd += L"\r\n";

				if (!seg["pageRange"].isNull()) {
					int nOddEven = seg["pageRange"].asInt();

					pItem->m_nOddEven = nOddEven;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ODDEVEN);
					cs += CAmdEdt_LanguageMgr::LoadString("AmindPDF", (nOddEven == 1 ? IDS_AGENT_PARAM_ODD : (nOddEven == 2 ? IDS_AGENT_PARAM_EVEN : IDS_AGENT_PARAM_ALL_RANGE)));
					pItem->m_csFormatCmd += cs;
					pItem->m_csFormatCmd += L"\r\n";
				}
				m_arrCmds.Add(pItem);


			}
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_RemoveImgs(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {


			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_REMOVE_IMGS);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

				BOOL bAllPages = FALSE;
				CString csRange;
				if (!seg["sPage"].isNull()) {
					int iStart = seg["sPage"].asInt();
					bAllPages = (-1 == iStart);
					CString cs;
					cs.Format(L"%d-", iStart);
					csRange += cs;
				}

				if (!seg["ePage"].isNull()) {
					int iEnd = seg["ePage"].asInt();
					CString cs;
					cs.Format(L"%d", iEnd);
					csRange += cs;
					bAllPages = (-1 == iEnd);
				}

				pItem->m_csPageRange += csRange;

				CString cs2 = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_PAGE_RANGE);
				if (bAllPages) {
					cs2 += CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ALL_PAGES);
				}
				else {
					cs2 += csRange;
				}
				pItem->m_csFormatCmd += cs2;
				pItem->m_csFormatCmd += L"\r\n";

				if (!seg["pageRange"].isNull()) {
					int nOddEven = seg["pageRange"].asInt();

					pItem->m_nOddEven = nOddEven;
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_ODDEVEN);
					cs += CAmdEdt_LanguageMgr::LoadString("AmindPDF", (nOddEven == 1 ? IDS_AGENT_PARAM_ODD : (nOddEven == 2 ? IDS_AGENT_PARAM_EVEN : IDS_AGENT_PARAM_ALL_RANGE)));
					pItem->m_csFormatCmd += cs;
					pItem->m_csFormatCmd += L"\r\n";
				}
				m_arrCmds.Add(pItem);


			}
			return TRUE;
		}

	return FALSE;
}
BOOL CPDFAgentCmdParser::ParseParm_TranslatePDF(int iOp, Json::Value& op){

		Json::Value params = op["params"];
		if (params.isArray()) {


			int nParams = params.size();
			for (int i = 0; i < nParams; i++) {
				Json::Value seg = params[i];
				if (seg["subCode"].asInt() == 1) {
					continue;
				}
				_CmdItem* pItem = new _CmdItem();
				pItem->m_csFormatCmd = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_OP_TRANSLATE_PDF);
				pItem->m_csFormatCmd += L"\r\n";
				pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

				
				if (!seg["languages"].isNull()) {
					CString csLan = _Utf8ToUnicode(seg["languages"].asCString());
					int iStart = 0;
					int nPos = csLan.Find(L',', iStart);
					if (nPos > 0) {
						while (nPos > 0) {
							CString csSub = csLan.Mid(iStart, nPos - iStart);
							pItem->m_arrDestLan.Add(csSub);
							iStart = nPos + 1;
							if (iStart >= csLan.GetLength()) {
								break;
							}
							nPos = csLan.Find(L',', iStart);
						}
						if (iStart > 0 && iStart < csLan.GetLength()) {
							CString csSub = csLan.Mid(iStart, csLan.GetLength() - 1 - iStart);
							pItem->m_arrDestLan.Add(csSub);
						}
					}
					else {
						pItem->m_arrDestLan.Add(csLan);
					}
					CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AGENT_PARAM_TRANSLATE_TO);
					
					pItem->m_csFormatCmd += cs + csLan;
					pItem->m_csFormatCmd += L"\r\n";
				}

				m_arrCmds.Add(pItem);
			}
			return TRUE;
		}

	return FALSE;
}

BOOL CPDFAgentCmdParser::ParseParm_SummarizePDF(int iOp, Json::Value& op)
{
	_CmdItem* pItem = new _CmdItem();
	pItem->m_csFormatCmd = L"Action: AI Summary";
	pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
	m_arrCmds.Add(pItem);
	m_bCloseAfterJob = TRUE;
	return TRUE;
}
BOOL CPDFAgentCmdParser::ParseParm_MindmapPDF(int iOp, Json::Value& op)
{
	_CmdItem* pItem = new _CmdItem();
	pItem->m_csFormatCmd = L"Action: AI Mind Map";
	pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
	m_arrCmds.Add(pItem);
	m_bCloseAfterJob = TRUE;
	return TRUE;
}
BOOL CPDFAgentCmdParser::ParseParm_ChatPDF(int iOp, Json::Value& op)
{
	_CmdItem* pItem = new _CmdItem();
	pItem->m_csFormatCmd = L"Action: Talk with PDF";
	pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

	Json::Value params = op["params"];
	if (params.isArray() && params.size() > 0) {
		Json::Value seg = params[0];
		if (!seg["question"].isNull()) {
			pItem->m_csQuestion = _Utf8ToUnicode(seg["question"].asCString());
			pItem->m_csFormatCmd += L"\r\n";
			pItem->m_csFormatCmd += pItem->m_csQuestion;
		}
	}
	m_arrCmds.Add(pItem);
	m_bCloseAfterJob = TRUE;
	return TRUE;
}

BOOL CPDFAgentCmdParser::ParseParm_OCRPDF(int iOp, Json::Value& op)
{
	_CmdItem* pItem = new _CmdItem();
	pItem->m_csFormatCmd = L"Action: OCR";
	pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
	m_arrCmds.Add(pItem);
	m_bCloseAfterJob = TRUE;
	return TRUE;
}
BOOL CPDFAgentCmdParser::ParseParm_DoubleLayerPDF(int iOp, Json::Value& op)
{
	_CmdItem* pItem = new _CmdItem();
	pItem->m_csFormatCmd = L"Action: Double-layer PDF";
	pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
	m_arrCmds.Add(pItem);
	m_bCloseAfterJob = TRUE;
	return TRUE;
}
BOOL CPDFAgentCmdParser::ParseParm_CompressPDF(int iOp, Json::Value& op)
{
	_CmdItem* pItem = new _CmdItem();
	pItem->m_csFormatCmd = L"Action: Compress PDF";
	pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
	m_arrCmds.Add(pItem);
	m_bCloseAfterJob = TRUE;
	return TRUE;
}
BOOL CPDFAgentCmdParser::ParseParm_ComparePDF(int iOp, Json::Value& op)
{
	_CmdItem* pItem = new _CmdItem();
	pItem->m_csFormatCmd = L"Action: Compare Documents";
	pItem->m_csCmdName = arrSvrOp[iOp].csOpName;

	Json::Value params = op["params"];
	if (params.isArray() && params.size() > 0) {
		Json::Value seg = params[0];
		if (!seg["path"].isNull()) {
			pItem->m_csInsertFrom = _Utf8ToUnicode(seg["path"].asCString());
			pItem->m_csFormatCmd += L"\r\n";
			pItem->m_csFormatCmd += pItem->m_csInsertFrom;
		}
	}
	m_arrCmds.Add(pItem);
	m_bCloseAfterJob = TRUE;
	return TRUE;
}

static void _ReadSignPlacement(Json::Value& op, _CmdItem* pItem)
{
	Json::Value params = op["params"];
	if (!params.isArray() || params.size() == 0) {
		return;
	}
	Json::Value seg = params[0];
	if (!seg["position"].isNull()) {
		CStringA cs = seg["position"].asCString();
		if (cs.CompareNoCase("top-left") == 0) pItem->m_nPosition = 0;
		else if (cs.CompareNoCase("top-right") == 0) pItem->m_nPosition = 1;
		else if (cs.CompareNoCase("bottom-left") == 0) pItem->m_nPosition = 2;
		else if (cs.CompareNoCase("bottom-right") == 0) pItem->m_nPosition = 3;
		else if (cs.CompareNoCase("center") == 0) pItem->m_nPosition = 4;
	}
	int nS = seg["sPage"].asInt();
	int nE = seg["ePage"].asInt();
	if (nS > 0) {
		CString csRange;
		csRange.Format(L"%d-%d,", nS, (nE > 0) ? nE : nS);
		pItem->m_csPageRange = csRange;
	}
	if (!seg["pageRange"].isNull()) {
		pItem->m_nOddEven = seg["pageRange"].asInt();
	}
}
BOOL CPDFAgentCmdParser::ParseParm_SignPDF(int iOp, Json::Value& op)
{
	_CmdItem* pItem = new _CmdItem();
	pItem->m_csFormatCmd = L"Action: Signature";
	pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
	_ReadSignPlacement(op, pItem);
	m_arrCmds.Add(pItem);
	m_bCloseAfterJob = TRUE;
	return TRUE;
}
BOOL CPDFAgentCmdParser::ParseParm_DigitalSignPDF(int iOp, Json::Value& op)
{
	_CmdItem* pItem = new _CmdItem();
	pItem->m_csFormatCmd = L"Action: Digital Signature";
	pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
	_ReadSignPlacement(op, pItem);
	m_arrCmds.Add(pItem);
	m_bCloseAfterJob = TRUE;
	return TRUE;
}
BOOL CPDFAgentCmdParser::ParseParm_AddStamp(int iOp, Json::Value& op)
{
	_CmdItem* pItem = new _CmdItem();
	pItem->m_csFormatCmd = L"Action: Stamp";
	pItem->m_csCmdName = arrSvrOp[iOp].csOpName;
	_ReadSignPlacement(op, pItem);
	m_arrCmds.Add(pItem);
	m_bCloseAfterJob = TRUE;
	return TRUE;
}
