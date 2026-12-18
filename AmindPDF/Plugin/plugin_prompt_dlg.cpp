




#include "pch.h"
#include "plugin_prompt_dlg.h"			
#include "../AmindPDF.h"
#include "../Utilities.h"
#include "../Amd_Language.h"
#include "../ui_style.h"
#include "../SkinMgr/SkinMgr.h"
#include "afxdialogex.h"
#include <commctrl.h>		

IMPLEMENT_DYNAMIC(CPluginInstallPromptDlg, CDialogEx)

CPluginInstallPromptDlg::CPluginInstallPromptDlg(
	CPluginInstallPromptDlg::Mode mode,
	const std::vector<amdplugin::PluginCandidate>& items, CWnd* pParent )
	: CDialogEx(IDD, pParent)
	, m_mode(mode)
	, m_items(items)
	, m_bStaging(false)
{
	m_hBg = NULL;
}

CPluginInstallPromptDlg::~CPluginInstallPromptDlg()
{
}

void CPluginInstallPromptDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
}

#define WM_PLUGIN_STAGE_DONE (WM_APP + 40)

BEGIN_MESSAGE_MAP(CPluginInstallPromptDlg, CDialogEx)
	ON_BN_CLICKED(IDC_PLUGIN_LATER, &CPluginInstallPromptDlg::OnLater)
	ON_MESSAGE(WM_PLUGIN_STAGE_DONE, &CPluginInstallPromptDlg::OnStageDone)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

BOOL CPluginInstallPromptDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);
	CDialogEx::OnInitDialog();

	
	
	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));

	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOK, &m_btnCancel);

	




	STRID nTitleId, nWarnId, nOkId, nCancelId;
	switch (m_mode)
	{
	case ModeInstall:
		nTitleId = IDS_PLUGIN_PROMPT_TITLE;  nWarnId = IDS_PLUGIN_PROMPT_WARN;
		
		
		nOkId = IDS_PLUGIN_INSTALL_RESTART; nCancelId = IDS_PLUGIN_RESTART_CANCEL;
		break;
	case ModeRestart:
		nTitleId = IDS_PLUGIN_RESTART_TITLE; nWarnId = IDS_PLUGIN_RESTART_NOTE;
		
		
		
		nOkId = IDS_PLUGIN_INSTALL_OK; nCancelId = IDS_PLUGIN_RESTART_CANCEL;
		break;
	case ModeUninstall:
		
		
		nTitleId = IDS_PLUGIN_UNINSTALL_TITLE; nWarnId = IDS_PLUGIN_UNINSTALL_NOTE;
		nOkId = IDS_PLUGIN_UNINSTALL_OK; nCancelId = IDS_PLUGIN_MGR_RUN_CANCEL;
		break;
	default:								
		nTitleId = IDS_PLUGIN_CHANGED_TITLE; nWarnId = IDS_PLUGIN_CHANGED_NOTE;
		nOkId = IDS_PLUGIN_RESTART_OK; nCancelId = IDS_PLUGIN_RESTART_CANCEL;
		break;
	}
	m_csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", nTitleId);
	m_csWarn  = CAmdEdt_LanguageMgr::LoadString("AmindPDF", nWarnId);

	
	
	
	
	
	if (nOkId != 0)
	{
		m_btnOK.SetWindowText(CAmdEdt_LanguageMgr::LoadString("AmindPDF", nOkId));
		m_btnCancel.SetWindowText(CAmdEdt_LanguageMgr::LoadString("AmindPDF", nCancelId));
		m_btnOK.Invalidate();
		m_btnCancel.Invalidate();
	}

	




	if (m_mode == ModeInstall)
	{
		CRect rcOk;
		GetDlgItem(IDOK)->GetWindowRect(&rcOk);
		ScreenToClient(&rcOk);
		CRect rcClient;
		GetClientRect(&rcClient);
		m_progress.Create(WS_CHILD | PBS_MARQUEE,
			CRect(24, rcOk.top - 34, rcClient.right - 24, rcOk.top - 26),
			this, IDC_PLUGIN_PROGRESS);
		m_progress.ShowWindow(SW_HIDE);
	}

	if (m_mode == ModeUninstall)
	{
		CRect rcCancel;
		GetDlgItem(IDCANCEL)->GetWindowRect(&rcCancel);
		ScreenToClient(&rcCancel);
		const int nGap = max(6, rcCancel.Width() / 6);

		const CString csLater = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PLUGIN_RESTART_CANCEL);
		HWND hLater = ::CreateWindowExW(0, L"BUTTON", (LPCWSTR)csLater,
			WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 0, 0, 0, 0, m_hWnd,
			(HMENU)IDC_PLUGIN_LATER, ::AfxGetInstanceHandle(), NULL);
		if (hLater != NULL)
		{
			m_btnLater.SubclassWindow(hLater);
			m_btnLater.SetWindowText(csLater);
			m_btnLater.SetFont(GetFont());
			m_btnLater.MoveWindow(rcCancel.left - rcCancel.Width() - nGap,
				rcCancel.top, rcCancel.Width(), rcCancel.Height());

			CSkinMgr* p = CSkinMgr::Get();
			m_btnLater.SetBgClr(p->m_clrDlgBg);
			m_btnLater.SetColors(p->m_clrDlgBtnCancel, p->m_clrDlgBtnCancelHov,
				p->m_clrDlgBtnCancelDisable);
			m_btnLater.SetBorderColors(p->m_clrDlgBtnCancel, p->m_clrDlgBtnCancelHov,
				p->m_clrDlgBtnCancelDisable);
			m_btnLater.SetTextColors(p->m_clrDlgBtnCancelText, p->m_clrDlgBtnCancelTextHov,
				p->m_clrDlgBtnCancelTextDisable);
			m_btnLater.Invalidate();
		}
	}

	
	
	
	
	
	const int nMaxLines = 8;

	



















	
	
	const bool bRestart = (m_mode == ModeRestart) && !m_items.empty();

	if (bRestart && m_items.size() == 1)
	{
		const amdplugin::PluginCandidate& c = m_items[0];
		CString csFmt = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PLUGIN_RESTART_DONE);
		if (!csFmt.IsEmpty())
		{
			CString csLine;
			csLine.Format(csFmt, (LPCTSTR)c.strTitle, (LPCTSTR)c.strVersion);
			m_arrBody.Add(csLine);
		}
	}
	else
	{
		for (size_t i = 0; i < m_items.size() && m_arrBody.GetSize() < nMaxLines; ++i)
		{
			const amdplugin::PluginCandidate& c = m_items[i];
			CString csLine;
			if (c.strVersion.IsEmpty())
				csLine.Format(_T("%s"), (LPCTSTR)c.strTitle);
			else
				csLine.Format(_T("%s  v%s"), (LPCTSTR)c.strTitle, (LPCTSTR)c.strVersion);
			m_arrBody.Add(csLine);

			if (m_mode == ModeInstall && !c.strExplain.IsEmpty() && m_arrBody.GetSize() < nMaxLines)
			{
				CString csWhy = c.strExplain;
				if (csWhy.GetLength() > 60)
				{
					csWhy = csWhy.Left(60);
					csWhy += _T("…");
				}
				m_arrBody.Add(_T("    ") + csWhy);
			}
		}
		if ((int)m_items.size() > m_arrBody.GetSize())
		{
			CString csMore;
			csMore.Format(_T("    …（共 %d 个）"), (int)m_items.size());
			m_arrBody.Add(csMore);
		}
		if (bRestart && m_arrBody.GetSize() < nMaxLines)
		{
			CString csFmt = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PLUGIN_RESTART_DONE_N);
			if (!csFmt.IsEmpty())
			{
				CString csLine;
				csLine.Format(csFmt, (int)m_items.size());
				m_arrBody.Add(csLine);
			}
		}
		}

	return TRUE;
}

BOOL CPluginInstallPromptDlg::DestroyWindow()
{
	if (m_hBg)
	{
		::DeleteObject(m_hBg);
		m_hBg = NULL;
	}
	return CDialogEx::DestroyWindow();
}

HBRUSH CPluginInstallPromptDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC)
	{
		pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	if (NULL == m_hBg)
	{
		m_hBg = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}
	return m_hBg;
}

BOOL CPluginInstallPromptDlg::OnEraseBkgnd(CDC* )
{
	return TRUE;		
}

void CPluginInstallPromptDlg::OnLater()
{
	
	EndDialog(IDNO);
}

UINT AFX_CDECL PluginStageThreadProc(LPVOID p)
{
	CPluginInstallPromptDlg* d = reinterpret_cast<CPluginInstallPromptDlg*>(p);
	const bool ok = d->StageAll();
	d->PostMessage(WM_PLUGIN_STAGE_DONE, ok ? 1 : 0, 0);
	return 0;
}

bool CPluginInstallPromptDlg::StageAll()
{
	std::vector<amdplugin::PluginCandidate> ok;
	for (size_t i = 0; i < m_items.size(); ++i)
	{
		CString strErr;
		if (!StageInstall(m_items[i], strErr))
		{
			CString csTitle = m_items[i].strTitle.IsEmpty() ? m_items[i].strName : m_items[i].strTitle;
			m_csStageError.Format(_T("%s\n\n%s"), (LPCTSTR)csTitle, (LPCTSTR)strErr);
			if (!ok.empty())
				AbortPendingInstall(ok);
			return false;
		}
		ok.push_back(m_items[i]);
	}
	return true;
}

LRESULT CPluginInstallPromptDlg::OnStageDone(WPARAM wParam, LPARAM )
{
	m_bStaging = false;
	if (m_progress.GetSafeHwnd())
	{
		m_progress.SetMarquee(FALSE, 0);
		m_progress.ShowWindow(SW_HIDE);
	}
	if (wParam != 0)
	{
		EndDialog(IDOK);
		return 0;
	}
	m_btnOK.EnableWindow(TRUE);
	m_btnCancel.EnableWindow(TRUE);
	if (!m_csStageError.IsEmpty())
		AfxMessageBox(m_csStageError, MB_ICONWARNING | MB_OK);
	EndDialog(IDABORT);
	return 0;
}

void CPluginInstallPromptDlg::OnOK()
{
	if (m_mode != ModeInstall)
	{
		CDialogEx::OnOK();
		return;
	}
	if (m_bStaging)
		return;

	m_bStaging = true;
	m_btnOK.EnableWindow(FALSE);
	m_btnCancel.EnableWindow(FALSE);
	if (m_progress.GetSafeHwnd())
	{
		m_progress.ShowWindow(SW_SHOW);
		m_progress.SetMarquee(TRUE, 30);
	}
	Invalidate();
	if (::AfxBeginThread(PluginStageThreadProc, this) == NULL)
	{
		m_bStaging = false;
		if (m_progress.GetSafeHwnd())
			m_progress.ShowWindow(SW_HIDE);
		m_btnOK.EnableWindow(TRUE);
		m_btnCancel.EnableWindow(TRUE);
		AfxMessageBox(L"Could not start the install worker.", MB_ICONERROR | MB_OK);
	}
}

void CPluginInstallPromptDlg::OnPaint()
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
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg, TRUE);

	const float fBodySize = 14 * 0.75f;

	
	m_rcTitle = CRect(rcClient.left, rcClient.top, rcClient.right, rcClient.top + 40);
	RectF rf;
	rf.X = m_rcTitle.left + 12;
	rf.Width = m_rcTitle.Width() - 24;
	rf.Y = m_rcTitle.top + 10;
	rf.Height = m_rcTitle.Height() - 10;
	CSkinMgr::DrawText(g, m_csTitle, rf, FALSE, FALSE, TRUE,
	                   pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, 14 * 0.75, FontStyleBold);
	CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgSep, 1,
	                   rcClient.left, m_rcTitle.bottom, rcClient.right, m_rcTitle.bottom);

	if (m_bStaging)
	{
		CString cs = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PLUGIN_INSTALL_PROGRESS);
		RectF rf;
		rf.X = 24.f;
		rf.Width = (REAL)(rcClient.Width() - 48);
		rf.Y = (REAL)(m_rcTitle.bottom + 24);
		rf.Height = 40.f;
		CSkinMgr::DrawText(g, cs, rf, FALSE, FALSE, FALSE,
		                   pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain,
		                   fBodySize, FontStyleRegular);
		dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
		memBmp.DeleteObject();
		memDC.DeleteDC();
		return;
	}

	
	
	
	int nWarnW = 0, nWarnH = 0;
	CSkinMgr::MeasureText2(g, m_csWarn, pSkinMgr->m_csFontMain, fBodySize,
	                       FontStyleRegular, rcClient.Width() - 24, nWarnW, nWarnH);
	CRect rcOkBtn;
	GetDlgItem(IDOK)->GetWindowRect(&rcOkBtn);
	ScreenToClient(&rcOkBtn);
	const float fWarnTop = (float)(rcOkBtn.top - nWarnH - 8);	

	
	float y = (float)(m_rcTitle.bottom + 10);
	const int nLineSpace = 4;
	for (int i = 0; i < m_arrBody.GetSize(); ++i)
	{
		const CString cs = m_arrBody.GetAt(i);
		int w = 0, h = 0;
		CSkinMgr::MeasureText2(g, cs, pSkinMgr->m_csFontMain, fBodySize,
		                       FontStyleRegular, rcClient.Width() - 24, w, h);
		if (y + h > fWarnTop - 4)
			break;			
		rf.X = rcClient.left + 12;
		rf.Width = rcClient.Width() - 24;
		rf.Y = y;
		rf.Height = (float)h;
		CSkinMgr::DrawText(g, cs, rf, FALSE, FALSE, FALSE,
		                   pSkinMgr->m_clrText77, pSkinMgr->m_csFontMain, fBodySize,
		                   FontStyleRegular, FALSE, TRUE);
		y += (h + nLineSpace);
	}

	
	
	
	
	
	
	
	
	{
		rf.X = rcClient.left + 12;
		rf.Width = rcClient.Width() - 24;
		rf.Y = fWarnTop;					
		rf.Height = (float)nWarnH;
		CSkinMgr::DrawText(g, m_csWarn, rf, FALSE, FALSE, FALSE,
		                   pSkinMgr->m_clrText61, pSkinMgr->m_csFontMain, fBodySize,
		                   FontStyleRegular, FALSE, TRUE);
	}

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}
