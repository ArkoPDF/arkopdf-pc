


#include "pch.h"
#include "AmindPDF.h"
#include "AmdEdt_OCRProgressDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "online/online.h"
#include "ocr_local/LocalOcr.h"

#include "arkopdf/Provider.h"
#include "resource.h"   
#include "ExternalModule/json/include/json/json.h"
#include "resource.h"
#include "Utilities.h"
#include "dlgs_prompt.h"

#include "ui_style.h"
#include "SkinMgr/SkinMgr.h"

int CAmdEdt_OCRProress::IsCancel()
{
	if (m_pOCRDlg->m_bCanceled) {
		return 1;
	}
	return 0;
}
void CAmdEdt_OCRProress::SetRange(float min, float max)
{

}
void CAmdEdt_OCRProress::SetCurPos(float pos)
{
	if (!m_pOCRDlg->m_bCanceled) {
		m_pOCRDlg->SetCurPos(((int)(pos + 0.5f)));
	}
	
}



IMPLEMENT_DYNAMIC(CAmdEdt_OCRProgressDlg, CDialogEx)

CAmdEdt_OCRProgressDlg::CAmdEdt_OCRProgressDlg(CWnd* pParent )
	: CDialogEx(IDD_OCRPROGRESS, pParent)
{
	m_pThread = NULL;
	m_bCanceled = FALSE;
	m_nCurTaskProgress = -1;
	m_pOCRProgress = NULL;
	m_pThreadDownload = NULL;
	m_nCurTaskType = TYPE_TAST_UNKNOWN;

	m_nFileLen = 0;

	m_hBg = NULL;

	m_bClickCloseBtn = FALSE;
	m_bHoverCloseBtn = FALSE;
	

	m_nTitleHeight = 42;
	m_nFrameWidth = 4;
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	m_csOp = L"";
}

CAmdEdt_OCRProgressDlg::~CAmdEdt_OCRProgressDlg()
{
}

void CAmdEdt_OCRProgressDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PROGRESS1, m_Progress);

	DDX_Control(pDX, IDC_BUTTON_OPEN, m_btnOpen);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
}


BEGIN_MESSAGE_MAP(CAmdEdt_OCRProgressDlg, CDialogEx)
	ON_BN_CLICKED(IDCANCEL, &CAmdEdt_OCRProgressDlg::OnBnClickedCancel)
	ON_WM_PAINT()
	ON_WM_DESTROY()
	ON_WM_TIMER()
	ON_WM_SIZE()
	ON_MESSAGE(MSG_DOWNLOAD_FINISH, OnMsgDownloadFinish)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BUTTON_OPEN, &CAmdEdt_OCRProgressDlg::OnBnClickedButtonOpen)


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
END_MESSAGE_MAP()

HBRUSH CAmdEdt_OCRProgressDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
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



static UINT _StartOCRThreadProc(LPVOID param) {
	CAmdEdt_OCRProgressDlg* pDlg = (CAmdEdt_OCRProgressDlg*)param;
	pDlg->DoOCR();
	return 0L;
}

void CAmdEdt_OCRProgressDlg::DoOCR()
{
	if (m_nCurTaskType == TYPE_TAST_OCR) {
		DoLocalOcr();
		return;
	}
	DoOperat_OnePDF2Other(m_csFile, m_nFileLen, this);

	
}
namespace {

class COcrLocalProgress : public iAmdEdt_Progress
{
public:
	explicit COcrLocalProgress(CAmdEdt_OCRProgressDlg* dlg) : m_dlg(dlg), m_max(0.f) {}
	int IsCancel() override { return m_dlg->m_bCanceled ? 1 : 0; }
	void SetRange(float, float max) override { m_max = max; }
	void SetCurPos(float pos) override
	{
		const int pct = (m_max > 0.f) ? (int)(pos * 100.f / m_max + 0.5f) : 0;
		m_dlg->SetLocalProgress(pct);
	}
private:
	CAmdEdt_OCRProgressDlg* m_dlg;
	float m_max;
};

} 

void CAmdEdt_OCRProgressDlg::SetLocalProgress(int nPercent)
{
	if (nPercent < 0) nPercent = 0;
	if (nPercent > 100) nPercent = 100;
	m_Progress.SetPos(nPercent);
	CString cs;
	cs.Format(L"%d%%", nPercent);
	SetDlgItemText(IDC_STATIC_PROGNUM, cs);
	
	
	CWnd* pNumWnd = GetDlgItem(IDC_STATIC_PROGNUM);
	if (pNumWnd) {
		CRect rcNum;
		pNumWnd->GetWindowRect(&rcNum);
		ScreenToClient(&rcNum);
		InvalidateRect(&rcNum, FALSE);
	}
}

void CAmdEdt_OCRProgressDlg::DoLocalOcr()
{
	CString csPrompt = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TIP_TASK_ANALYSING);
	SetDlgItemText(IDC_STATIC_PROMPT, csPrompt);
	GetDlgItem(IDC_STATIC_PROMPT)->ShowWindow(SW_SHOW);
	GetDlgItem(IDC_STATIC_PROGNUM)->ShowWindow(SW_SHOW);

	CString csDest;
	const int nPos = m_csFile.ReverseFind(L'\\');
	const int nDot = m_csFile.ReverseFind(L'.');
	if (nPos > 0 && nDot > nPos) {
		csDest = m_csFile.Left(nPos + 1);
		csDest += m_csFile.Mid(nPos + 1, nDot - nPos - 1);
		CString csSuffix;
		csSuffix.Format(L"_%s.pdf",
		                (LPCWSTR)CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_OCR_SUFFIX));
		csDest += csSuffix;
	}
	if (csDest.IsEmpty()) {
		m_csDest.Empty();
		PostMessage(MSG_DOWNLOAD_FINISH);
		return;
	}

	ocr::LocalOcrOptions opt;
	opt.csLangTag = m_csLans;   
	opt.csPassword = m_csPwd;
	opt.bEditable = false;

	COcrLocalProgress prog(this);
	CString csErr;
	if (!ocr::RunLocalOcr(m_csFile, csDest, opt, &prog, csErr)) {
		m_csDest.Empty();
		if (m_bCanceled)
			return;
		CString csFormat = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TIP_OCR_FAIL);
		CString csTip;
		csTip.Format(csFormat, 1010);
		csTip += L"\n";
		csTip += csErr;
		MessageBox(csTip);
		PostMessage(MSG_DOWNLOAD_FINISH);
		return;
	}

	if (m_bCanceled)
		return;

	m_csDest = csDest;
	SetLocalProgress(100);
	PostMessage(MSG_DOWNLOAD_FINISH);
}

static UINT _StartDownloadThreadProc(LPVOID param) {
	CAmdEdt_OCRProgressDlg* pDlg = (CAmdEdt_OCRProgressDlg*)param;
	pDlg->DownloadFile();
	return 0L;
}
static CString _GetDownloadExt(int nType) {
	CString csExt;
	switch (nType)
	{
	case TYPE_TAST_OCR:
		csExt.Format(L"_%s.pdf",
		             (LPCWSTR)CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_OCR_SUFFIX));
		break;
	case TYPE_TAST_PDF2WORD:
		csExt = L".docx";
		break;
	case TYPE_TAST_WORD2PDF:
		csExt = L".pdf";
		break;
	case TYPE_TAST_PDF2EXCEL:
		csExt = L".xlsx";
		break;
	case TYPE_TAST_EXCEL2PDF:
		csExt = L".pdf";
		break;
	case TYPE_TAST_PDF2PPT:
		csExt = L".pptx";
		break;
	case TYPE_TAST_PPT2PDF:
		csExt = L".pdf";
		break;
	case TYPE_TAST_PDF2HTML:
		csExt = L".html.zip";
		break;
	case TYPE_TAST_HTML2PDF:
		csExt = L".pdf";
		break;
	case TYPE_TAST_PDF2TEXT:
		csExt = L".txt";
		break;
	case TYPE_TAST_TEXT2PDF:
		csExt = L".pdf";
		break;
	default:
		break;
	}
	return csExt;
}
void CAmdEdt_OCRProgressDlg::DownloadFile()
{
	PostMessage(MSG_DOWNLOAD_FINISH);
}
BOOL CAmdEdt_OCRProgressDlg::OnInitDialog()
{
	theApp.EnableWindowRoundedCorners(GetSafeHwnd(), DWMWCP_ROUND_A);

	CDialogEx::OnInitDialog();

	

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	
	UINT uTitleID = 0;
	switch (m_nCurTaskType)
	{
	case TYPE_TAST_PDF2WORD:
		uTitleID = IDS_TASK_TITLE_PDF2WORD;
		m_csOp = L"pdf-to-word";
		break;
	case TYPE_TAST_WORD2PDF:
		uTitleID = IDS_TASK_TITLE_WORD2PDF;
		m_csOp = L"word-to-pdf";
		break;
	case TYPE_TAST_PDF2EXCEL:
		uTitleID = IDS_TASK_TITLE_PDF2EXCEL;
		m_csOp = L"pdf-to-excel";
		break;
	case TYPE_TAST_EXCEL2PDF:
		uTitleID = IDS_TASK_TITLE_EXCEL2PDF;
		m_csOp = L"excel-to-pdf";
		break;
	case TYPE_TAST_PDF2PPT:
		uTitleID = IDS_TASK_TITLE_PDF2PPT;
		m_csOp = L"pdf-to-ppt";
		break;
	case TYPE_TAST_PPT2PDF:
		uTitleID = IDS_TASK_TITLE_PPT2PDF;
		m_csOp = L"ppt-to-pdf";
		break;
	case TYPE_TAST_PDF2HTML:
		uTitleID = IDS_TASK_TITLE_PDF2HTML;
		m_csOp = L"pdf-to-html";
		break;
	case TYPE_TAST_HTML2PDF:
		uTitleID = IDS_TASK_TITLE_HTML2PDF;
		m_csOp = L"html-to-pdf";
		break;
	case TYPE_TAST_PDF2TEXT:
		uTitleID = IDS_TASK_TITLE_PDF2TEXT;
		m_csOp = L"pdf-to-text";
		break;
	case TYPE_TAST_TEXT2PDF:
		uTitleID = IDS_TASK_TITLE_TEXT2PDF;
		m_csOp = L"text-to-pdf";
		break;
	case TYPE_TAST_OCR:
		uTitleID = IDS_HOMEPAGE_OCR;
		m_csOp = L"pdf-to-ocr";
		break;
	default:
		break;
	}
	if (uTitleID > 0) {
		CString csTitle = CAmdEdt_LanguageMgr::LoadString("AmindPDF", uTitleID);
		if (!csTitle.IsEmpty()) {
			SetWindowText(csTitle);
		}
	}
	GetDlgItem(IDC_BUTTON_OPEN)->EnableWindow(FALSE);


	
	CFileStatus s;
	if (CFile::GetStatus(m_csFile, s)) {
		m_nFileLen = s.m_size;
	}
	CSkinMgr::SetDlgOkCancelBtnsColor(&m_btnOpen, &m_btnCancel);
	m_btnOpen.EnableWindow(FALSE);






	m_pOCRProgress = new CAmdEdt_OCRProress;
	m_pOCRProgress->SetUIProgress(this);
	m_Progress.SetRange(0, 100);
	m_pThread = ::AfxBeginThread(_StartOCRThreadProc, this);

	

	GetDlgItem(IDC_STATIC_PROMPT)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_PROGNUM)->ShowWindow(SW_HIDE);
	return TRUE;  
				  
}
void CAmdEdt_OCRProgressDlg::SetCurPos(int iPos)
{
	if (iPos > 100) {
		iPos = 100;
	}
	float nPos = 100.f / iPos;
	if (0 == m_nCurTaskProgress) {
		int nCur = 30.f / nPos;
		m_Progress.SetPos(nCur);
		
	}
	else if (1 == m_nCurTaskProgress) {
		int nCur = 31 + 40.f / nPos;
		m_Progress.SetPos(nCur);
	}
	else if (2 == m_nCurTaskProgress) {
		int nCur = 71 + 30.f / nPos;
		m_Progress.SetPos(nCur);
	}
	int n = m_Progress.GetPos();
	CString cs;
	cs.Format(L"%d%%", n);
	SetDlgItemText(IDC_STATIC_PROGNUM, cs);
}

void CAmdEdt_OCRProgressDlg::OnBnClickedCancel()
{
	KillTimer(TIMER_QUERY_OCR_PROG);
	m_bCanceled = TRUE;
	
	if (m_pThread) {
		WaitForSingleObject(m_pThread->m_hThread, IGNORE);   
		TerminateThread(m_pThread->m_hThread, 0);
		m_pThread = NULL;
	}
	if (m_pThreadDownload) {
		WaitForSingleObject(m_pThreadDownload->m_hThread, IGNORE);   
		TerminateThread(m_pThreadDownload->m_hThread, 0);
		m_pThreadDownload = NULL;
	}
	
	CDialogEx::OnCancel();
}


void CAmdEdt_OCRProgressDlg::OnDestroy()
{
	m_bCanceled = TRUE;
	KillTimer(TIMER_QUERY_OCR_PROG);
	
	if (m_pThread) {
		WaitForSingleObject(m_pThread->m_hThread, IGNORE);   
		TerminateThread(m_pThread->m_hThread, 0);
		m_pThread = NULL;
	}
	if (m_pThreadDownload) {
		WaitForSingleObject(m_pThreadDownload->m_hThread, IGNORE);   
		TerminateThread(m_pThreadDownload->m_hThread, 0);
		m_pThreadDownload = NULL;
	}
	if (m_pOCRProgress) {
		delete m_pOCRProgress;
		m_pOCRProgress = NULL;
	}
	
	if (m_hBg) {
		::DeleteObject(m_hBg);
	}
	
	CDialogEx::OnDestroy();
}


void CAmdEdt_OCRProgressDlg::OnTimer(UINT_PTR nIDEvent)
{
	CDialogEx::OnTimer(nIDEvent);
}

LRESULT CAmdEdt_OCRProgressDlg::OnMsgDownloadFinish(WPARAM wParam, LPARAM lParam)
{
	m_pThreadDownload = NULL;

	
	Invalidate();
	GetDlgItem(IDC_BUTTON_OPEN)->EnableWindow(TRUE);
	if (!m_csDest.IsEmpty()) {
		
		
		CString csFinished = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TIP_TASK_FINISHED);
		SetDlgItemText(IDC_STATIC_PROMPT, csFinished);
		GetDlgItem(IDC_STATIC_PROMPT)->ShowWindow(SW_SHOW);
	}
	else {
		GetDlgItem(IDC_STATIC_PROMPT)->ShowWindow(SW_HIDE);
	}
	Invalidate(FALSE);



	
	if (!m_csDest.IsEmpty()) {
		if (m_nCurTaskType == TYPE_TAST_OCR) {

			theApp.OpenDocumentFile(m_csDest);
			EndDialog(IDOK);
		}
	}

	













	return 0L;
}

void CAmdEdt_OCRProgressDlg::OnBnClickedButtonOpen()
{
	CString csParam(L"/select,");
	csParam += m_csDest;
	ShellExecute(0, L"open", L"Explorer.exe", csParam, 0, SW_SHOW);
	EndDialog(IDOK);
}
void CAmdEdt_OCRProgressDlg::OnStnClickedStaticDestfile()
{
	CString csParam(L"/select,");
	csParam += m_csDest;
	ShellExecute(0, L"open", L"Explorer.exe", csParam, 0, SW_SHOW);
}
static void _DrawImage(const CString& csImg, CRect rect, CDC* pDC, BOOL bAlignLeft = FALSE) {
	CImage img;
	if (E_FAIL == img.Load(csImg)) {
		return;
	}
	int img_w = img.GetWidth();
	int img_h = img.GetHeight();
	float scale_w = (float)rect.Width() / (float)img_w;
	float scale_h = (float)rect.Height() / (float)img_h;
	float sc = min(scale_w, scale_h);
	img_w *= sc;
	img_h *= sc;
	int left = bAlignLeft ? rect.left : rect.left + (rect.Width() - img_w) / 2;
	int top = bAlignLeft ? rect.top : rect.top + (rect.Height() - img_h) / 2;
	CRect rcBanner = rect;
	rcBanner.left = left;
	rcBanner.right = left + img_w;
	rcBanner.bottom = top + img_h;
	img.Draw(pDC->GetSafeHdc(), rcBanner);
}
void CAmdEdt_OCRProgressDlg::OnPaint()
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
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), RGB(240, 240, 240));
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality); 

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	CSkinMgr::FilleRect(g, rcClient, pSkinMgr->m_clrDlgBg);
	
	{
		int y = rcClient.top;
		CSkinMgr::DrawLine(g, pSkinMgr->m_clrDlgTitleSep, 2, rcClient.left, y, rcClient.right, y);
	}
	UINT uStcs[] = { IDC_STATIC_PROMPT,IDC_STATIC_PROGNUM };
	for (int i = 0; i < sizeof(uStcs) / sizeof(UINT); i++) {
		CWnd* pStatic = GetDlgItem(uStcs[i]);
		if (NULL == pStatic || !pStatic->IsWindowVisible()) {
			continue;
		}
		CRect rc;
		pStatic->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CString cs;
		GetDlgItemText(uStcs[i], cs);
		CSkinMgr::FilleRect(g, rc, pSkinMgr->m_clrDlgBg);
		RectF rf; rf.X = rc.left; rf.Width = rc.Width(); rf.Y = rc.top; rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, TRUE, TRUE,
			pSkinMgr->m_clrText91, pSkinMgr->m_csFontMain, 
			12 * 0.75f, FontStyleRegular, IDC_STATIC_PROGNUM == uStcs[i]);

	}















	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}










static void _ReportConvertError(CWnd* pWnd, int nErr, const CString& csErr)
{
	if (pWnd == NULL) {
		return;
	}
	CString csText = csErr;
	if (csText.IsEmpty()) {
		csText = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TIP_TASK_CONVERT_FAIL);
		if (csText.IsEmpty()) {
			csText = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_ERR_GENERIC);
		}
	}

	if (nErr == AmdApiErrTrialExhausted) {
		
		if (pWnd->MessageBox(csText, NULL, MB_OKCANCEL | MB_ICONINFORMATION) == IDOK) {
			theApp.DoBuyNow();
		}
		return;
	}
	pWnd->MessageBox(csText);
}

void CAmdEdt_OCRProgressDlg::DoOperat_OnePDF2Other(LPCWSTR csFile, int nFileLen, void* pThis)
{
	
	
	
	IConvertService* pConvert = (theApp.GetProvider() != NULL) ? theApp.GetProvider()->Convert() : NULL;
	if (pConvert == NULL) {
		CString csFail = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TIP_TASK_CONVERT_FAIL);
		MessageBox(csFail);
		m_csDest = L"";
		PostMessage(MSG_DOWNLOAD_FINISH);
		return;
	}
	CString csTool = pConvert->ResolveToolId(m_csOp, csFile);
	if (csTool.IsEmpty()) {
		
		
		CString csFail = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TIP_TASK_CONVERT_FAIL);
		MessageBox(csFail);
		m_csDest = L"";
		PostMessage(MSG_DOWNLOAD_FINISH);
		return;
	}

	{
		CString csPrompt = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TIP_TASK_ANALYSING);
		SetDlgItemText(IDC_STATIC_PROMPT, csPrompt);
		CRect rcPrompt;
		GetDlgItem(IDC_STATIC_PROMPT)->GetWindowRect(&rcPrompt);
		ScreenToClient(&rcPrompt);
		InvalidateRect(rcPrompt);
	}

	CString csErr;
	int nErr = AmdApiOk;

	
	m_nCurTaskProgress = 0;
	m_csTaskID = L"";
	if (!pConvert->Submit(csFile, csTool, m_csPwd, m_csTaskID, csErr, &nErr, m_pOCRProgress)) {
		if (m_bCanceled) {
			return;
		}
		_ReportConvertError(this, nErr, csErr);
		m_csDest = L"";
		PostMessage(MSG_DOWNLOAD_FINISH);
		return;
	}
	if (m_bCanceled) {
		return;
	}

	
	m_nCurTaskProgress = 1;
	{
		CString csPrompt = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TIP_TASK_CONVERTING);
		SetDlgItemText(IDC_STATIC_PROMPT, csPrompt);
	}
	m_csDestFileName = L"";
	{
		int nQueryFails = 0;
		while (1) {
			if (m_bCanceled) {
				return;
			}

			AmdConvertState state;
			CString csQueryErr;
			int nQueryErr = AmdApiOk;
			if (!pConvert->Query(m_csTaskID, state, csQueryErr, &nQueryErr)) {
				
				
				if (++nQueryFails >= 10) {
					_ReportConvertError(this, nQueryErr, csQueryErr);
					m_csDest = L"";
					PostMessage(MSG_DOWNLOAD_FINISH);
					return;
				}
				Sleep(1000);
				continue;
			}
			nQueryFails = 0;

			if (state.csStatus == L"completed") {
				m_csDestFileName = state.csFileName;
				break;
			}
			if (state.csStatus == L"failed") {
				
				m_csConvMessage = state.csError;
				_ReportConvertError(this, AmdApiErrServer, state.csError);
				m_csDest = L"";
				PostMessage(MSG_DOWNLOAD_FINISH);
				return;
			}
			if (state.csStatus == L"cancelled") {
				m_csDest = L"";
				PostMessage(MSG_DOWNLOAD_FINISH);
				return;
			}
			
			if (m_pOCRProgress != NULL && state.nProgress > 0) {
				m_pOCRProgress->SetCurPos((float)state.nProgress);
			}
			Sleep(1000);
		}
	}

	if (m_csDestFileName.IsEmpty()) {
		
		_ReportConvertError(this, AmdApiErrServer, CString());
		m_csDest = L"";
		PostMessage(MSG_DOWNLOAD_FINISH);
		return;
	}

	
	m_nCurTaskProgress = 2;
	{
		CString csPrompt = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_TIP_TASK_SAVING);
		SetDlgItemText(IDC_STATIC_PROMPT, csPrompt);
	}
	DownloadFile_Amd();
}

void CAmdEdt_OCRProgressDlg::DownloadFile_Amd()
{
	CString csDstExt = _GetDownloadExt(m_nCurTaskType);
	if (csDstExt.IsEmpty()) {
		return;
	}
	CString csDest;
	m_csDest = L"";
	int nPos = m_csFile.ReverseFind(L'\\');
	if (nPos > 0) {
		csDest = m_csFile.Left(nPos + 1);
		int nPos2 = m_csFile.ReverseFind(L'.');
		if (nPos2 > nPos) {
			CString csExt = _GetDownloadExt(m_nCurTaskType);
			CString csTitle = m_csFile.Mid(nPos + 1, nPos2 - nPos - 1);
			csTitle += csExt;
			csDest += csTitle;
			m_csDest = csDest;
			m_Progress.SetPos(72);
			int n = m_Progress.GetPos();
			CString cs;
			cs.Format(L"%d%%", n);
			SetDlgItemText(IDC_STATIC_PROGNUM, cs);
			CRect rcProg;
			GetDlgItem(IDC_STATIC_PROGNUM)->GetWindowRect(&rcProg);
			ScreenToClient(&rcProg);
			InvalidateRect(rcProg);
			if (m_bCanceled) {
				return;
			}

			
			
			IConvertService* pConvert = (theApp.GetProvider() != NULL) ? theApp.GetProvider()->Convert() : NULL;
			if (pConvert == NULL) { return; }
			CString csErr;
			int nErr = AmdApiOk;
			if (!pConvert->Download(m_csTaskID, m_csDestFileName, csDest, m_pOCRProgress, &csErr, &nErr)) {
				if (m_bCanceled) {
					return;
				}
				_ReportConvertError(this, nErr, csErr);
				
				m_csDest = L"";
				return;
			}

			if (m_bCanceled) {
				return;
			}
			m_Progress.SetPos(100);

			cs.Format(L"%d%%", 100);
			SetDlgItemText(IDC_STATIC_PROGNUM, cs);

			InvalidateRect(rcProg);
		}
	}
	if (!m_bCanceled && GetSafeHwnd()) {
		
		PostMessage(MSG_DOWNLOAD_FINISH);
	}
	m_btnOpen.EnableWindow(TRUE);
}

void CAmdEdt_OCRProgressDlg::OnNcPaint()
{
	
	CWindowDC dc(this);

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
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	RectF destRect;
	SolidBrush br_bg(CSkinMgr::Get()->m_clrDlgTitleBarBg);

	destRect.X = 0;
	destRect.Y = 0;
	destRect.Width = rcWindow.Width();
	destRect.Height = rcWindow.Height();
	graphics.FillRectangle(&br_bg, destRect);
	
	
	
		
	{
		CString csTitle;
		GetWindowText(csTitle);
		CRect rcText(rcWindow.left + 32, rcWindow.top + m_nFrameWidth, rcWindow.right, rcWindow.top + m_nFrameWidth + m_nTitleHeight);

		RectF rf; rf.X = rcText.left; rf.Width = rcText.Width();
		rf.Y = rcText.top; rf.Height = rcText.Height();
		CSkinMgr::DrawText(graphics, csTitle, rf, FALSE, TRUE, TRUE, pSkinMgr->m_clrText36,
			pSkinMgr->m_csFontMain, 14 * 0.75f, FontStyleBold);
	}
	
	{
		CSkinMgr::DrawRoundRect(graphics, rcWindow, 6, 1, CSkinMgr::Get()->m_clrDlgBlockBorder.ToCOLORREF(), FALSE, 0);
	}
	
	{
		int nMargin = 20;
		int nBtnSize = 24;
		m_rcCloseBtn = CRect(rcWindow.right - nMargin - nBtnSize, rcWindow.top - 5, rcWindow.right - nMargin, rcWindow.top + nBtnSize - 5);
		int nTitleHeight = m_nFrameWidth * 2 + m_nTitleHeight;
		int dy = (nTitleHeight - m_rcCloseBtn.Height()) / 2;
		if (dy > 0) {
			m_rcCloseBtn.OffsetRect(0, dy);
		}
		COLORREF clrbg = m_bHoverCloseBtn ? CSkinMgr::Get()->m_clrDlgBtnHov.ToCOLORREF() : CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF();
		CPen pen;
		pen.CreatePen(PS_SOLID, 1, clrbg);
		CPen* pOldPen = MemDC.SelectObject(&pen);
		CBrush br;
		br.CreateSolidBrush(clrbg);
		CBrush* pOldBr = (CBrush*)MemDC.SelectObject(&br);
		MemDC.RoundRect(&m_rcCloseBtn, CPoint(6, 6));

		
		CRect rcInner = m_rcCloseBtn;
		rcInner.DeflateRect(6, 6);
		Point pt1, pt2, pt3, pt4;
		pt1.X = rcInner.left; pt1.Y = rcInner.top;
		pt2.X = rcInner.right; pt2.Y = rcInner.bottom;
		pt3.X = rcInner.left; pt3.Y = rcInner.bottom;
		pt4.X = rcInner.right; pt4.Y = rcInner.top;

		Pen p2(m_bHoverCloseBtn ? CSkinMgr::Get()->m_clrDlgCloseBtnHov : CSkinMgr::Get()->m_clrDlgCloseBtn, 2);
		graphics.DrawLine(&p2, pt1, pt2);
		graphics.DrawLine(&p2, pt3, pt4);

		MemDC.SelectObject(pOldPen);
		MemDC.SelectObject(pOldBr);
		pen.DeleteObject();
		br.DeleteObject();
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

void CAmdEdt_OCRProgressDlg::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
	

	if (bCalcValidRects) {

		CRect& rc = (CRect&)lpncsp->rgrc[0];
		rc.top += m_nTitleHeight;
		
		
		
		rc.left += m_nFrameWidth;
		rc.bottom -= m_nFrameWidth;
		rc.right -= m_nFrameWidth;
	}

}
LRESULT CAmdEdt_OCRProgressDlg::OnNcHitTest(CPoint point)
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



BOOL CAmdEdt_OCRProgressDlg::OnNcActivate(BOOL bActive)
{
	OnNcPaint();
	return TRUE;
}

void CAmdEdt_OCRProgressDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{

}

void CAmdEdt_OCRProgressDlg::OnNcLButtonDown(UINT nHitTest, CPoint point)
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

void CAmdEdt_OCRProgressDlg::OnNcLButtonUp(UINT nHitTest, CPoint point)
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
void CAmdEdt_OCRProgressDlg::OnNcRButtonDown(UINT nHitTest, CPoint point)
{
	CRect rtButton;
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	CPoint pt = point;
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;

	CDialogEx::OnNcRButtonDown(nHitTest, point);
}
void CAmdEdt_OCRProgressDlg::OnNcRButtonUp(UINT nHitTest, CPoint point)
{
	CDialogEx::OnNcRButtonUp(nHitTest, point);
}
void CAmdEdt_OCRProgressDlg::OnNcMouseMove(UINT nHitTest, CPoint point)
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

void CAmdEdt_OCRProgressDlg::OnNcMouseHover(UINT nFlags, CPoint point)
{
	m_bNCHovering = TRUE;
}

void CAmdEdt_OCRProgressDlg::OnNcMouseLeave()
{
	m_bNCTracking = FALSE;
	m_bNCHovering = FALSE;
	m_bNcLBtnDown = FALSE;

	m_bHoverCloseBtn = FALSE;
	OnNcPaint();
}


BOOL CAmdEdt_OCRProgressDlg::OnNcCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (!CDialogEx::OnNcCreate(lpCreateStruct))
		return FALSE;
	InitTitleBar();

	return TRUE;
}
void CAmdEdt_OCRProgressDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	

	if (nType == SIZE_MAXIMIZED ||
		nType == SIZE_RESTORED) {
		OnNcPaint();
	}
}
void CAmdEdt_OCRProgressDlg::InitTitleBar()
{
	m_nTitleHeight = 50;
	m_nFrameWidth = ::GetSystemMetrics(SM_CXFRAME);
	m_bNCHovering = FALSE;
	m_bNCTracking = FALSE;
	m_bNcLBtnDown = FALSE;
	
}
LRESULT CAmdEdt_OCRProgressDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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