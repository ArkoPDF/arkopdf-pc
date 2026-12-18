


#include "pch.h"
#include "AmindPDF.h"
#include "Properties_DocInfoDlg.h"
#include "afxdialogex.h"
#include "Amd_Language.h"
#include "online/online.h"
#include "Utilities.h"
#include "ui_style.h"
#include "SkinMgr/SkinMgr.h"

#define CLR_DOCINFODLG_ITEM_BACKGROUND RGB(225, 228, 231)



IMPLEMENT_DYNAMIC(CDocInfoDlg, CDialogEx)

CDocInfoDlg::CDocInfoDlg(CWnd* pParent )
	: CDialogEx(IDD_DOCINFO, pParent)
{
	m_pAmdDoc = NULL;
	m_hBg = m_hBg2 = NULL;
}

CDocInfoDlg::~CDocInfoDlg()
{
}

void CDocInfoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDocInfoDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_DESTROY()
END_MESSAGE_MAP()



HBRUSH CDocInfoDlg::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
	UINT uID = pWnd->GetDlgCtrlID();
	CRect rcClient;
	pWnd->GetClientRect(rcClient);
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->SetTextColor(RGB(61, 61, 61));
		if (uID == IDC_STATIC_DESCTITLE
			|| uID == IDC_STATIC_ADVTITLE) {
			pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
			pDC->SelectObject(&m_fontItemTitle);
		}
		else {
			pDC->FillSolidRect(rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());
			if (NULL == m_hBg2) {
				m_hBg2 = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
			}

			return m_hBg2;
		}
	}
	if (NULL == m_hBg) {
		m_hBg = ::CreateSolidBrush(pSkinMgr->m_clrDlgBg.ToCOLORREF());
	}

	return m_hBg;
}
void CDocInfoDlg::OnDestroy()
{
	CDialogEx::OnDestroy();
	if (m_hBg) {
		::DeleteObject(m_hBg);
		m_hBg = NULL;
	}
	if (m_hBg2) {
		::DeleteObject(m_hBg2);
		m_hBg2 = NULL;
	}
	m_fontItemTitle.DeleteObject();
}
void CDocInfoDlg::DrawBlockTitle(Gdiplus::Graphics& g)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	UINT uBlockIDs[] = { IDC_STATIC_DESCTITLE,IDC_STATIC_ADVTITLE };
	int n = sizeof(uBlockIDs) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		GetDlgItem(uBlockIDs[i])->ShowWindow(SW_HIDE);

		CString cs;
		GetDlgItem(uBlockIDs[i])->GetWindowText(cs);
		CRect rc;
		GetDlgItem(uBlockIDs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		RectF rf;
		rf.X = rc.left; rf.Y = rc.top; rf.Width = rc.Width(); rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, FALSE, TRUE, pSkinMgr->m_clrText89, pSkinMgr->m_csFontMain, 13 * 0.75f, FontStyleRegular);
	}
}
void CDocInfoDlg::DrawItemTitles(Gdiplus::Graphics& g)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	UINT uItemIDs[] = { IDC_STATIC_FILE,IDC_STATIC_TITLE, IDC_STATIC_AUTHOR, 
		IDC_STATIC_SUBJECT,IDC_STATIC_KEY, IDC_STATIC_PDFCREATEDATE, IDC_STATIC_PDFMODDATE ,
	IDC_STATIC_CREATEDATE, IDC_STATIC_MODIFYDATE,
	IDC_STATIC_PRODUCT,IDC_STATIC_PDFVER,IDC_STATIC_PAEGSIZE,IDC_STATIC_PAGECOUNT,
	IDC_STC_PDFPRODUCTOR,IDC_PDFVERSION,IDC_PAGESIZE,IDC_PAGECOUNT };

	int n = sizeof(uItemIDs) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		GetDlgItem(uItemIDs[i])->ShowWindow(SW_HIDE);

		CString cs;
		GetDlgItem(uItemIDs[i])->GetWindowText(cs);
		CRect rc;
		GetDlgItem(uItemIDs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		RectF rf;
		rf.X = rc.left; rf.Y = rc.top; rf.Width = rc.Width(); rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, FALSE, TRUE, pSkinMgr->m_clrText89, pSkinMgr->m_csFontMain, 11 * 0.75f, FontStyleRegular);
	}
}
void CDocInfoDlg::DrawEditBorders(Gdiplus::Graphics& g)
{
	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	UINT uEditIDs[] = { IDC_EDIT_FILE, IDC_EDIT_FILE2, IDC_EDIT_FILE3, IDC_EDIT_FILE4, IDC_EDIT_FILE5};
	int n = sizeof(uEditIDs) / sizeof(UINT);
	for (int i = 0; i < n; i++) {
		GetDlgItem(uEditIDs[i])->ShowWindow(SW_HIDE);

		CString cs;
		GetDlgItem(uEditIDs[i])->GetWindowText(cs);
		CRect rc;
		GetDlgItem(uEditIDs[i])->GetWindowRect(&rc);
		ScreenToClient(&rc);
		CRect rcBorder = rc;
		rcBorder.InflateRect(1, 1);
		CSkinMgr::DrawRoundRect(g, rc, 6, 1, pSkinMgr->m_clrDlgEditBorder, FALSE, Color(255, 255, 255, 255));
		RectF rf;
		rf.X = rc.left; rf.Y = rc.top; rf.Width = rc.Width(); rf.Height = rc.Height();
		CSkinMgr::DrawText(g, cs, rf, FALSE, FALSE, TRUE, pSkinMgr->m_clrText89, pSkinMgr->m_csFontMain, 11 * 0.75f, FontStyleRegular);
		
	}
}
void CDocInfoDlg::OnPaint()
{
	CPaintDC dc(this); 
	CSkinMgr* pSkinMgr = CSkinMgr::Get();

	CRect rcClient;
	GetClientRect(rcClient);
	CRect rcReal = rcClient;
	rcReal.DeflateRect(6, 6);

	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);
	
	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	memDC.FillSolidRect(&rcClient, pSkinMgr->m_clrDlgBg.ToCOLORREF());

	DrawBlockTitle(g);
	DrawItemTitles(g);
	DrawEditBorders(g);
	












	
	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memBmp.DeleteObject();
	memDC.DeleteDC();
}
BOOL CDocInfoDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	CAmdEdt_LanguageMgr::TranslateDialog("AmindPDF", m_hWnd, MAKEINTRESOURCE(IDD));
	m_fontItemTitle.CreateFont(20, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, FONT_MAIN_USED);
	
	if (m_pAmdDoc) {
		int nPages = m_pAmdDoc->GetPageCount();
		CString csPath = m_pAmdDoc->GetPath();
		SetDlgItemText(IDC_EDIT_FILE, csPath);
		CStringA csTitle = m_pAmdDoc->GetPDDoc()->GetTitle();
		CString wTitle = _Utf8ToUnicode(csTitle);
		SetDlgItemText(IDC_EDIT_FILE2, wTitle);
		CStringA csAuthor = m_pAmdDoc->GetPDDoc()->GetAuthor();
		CString wAuthor = _Utf8ToUnicode(csAuthor);
		SetDlgItemText(IDC_EDIT_FILE3, wAuthor);
		CStringA csSubject = m_pAmdDoc->GetPDDoc()->GetSubject();
		CString wSub = _Utf8ToUnicode(csSubject);
		SetDlgItemText(IDC_EDIT_FILE4, wSub);

		CStringA csCreateDate = m_pAmdDoc->GetPDDoc()->GetCreationDate();
		CString wCreateDate = _Utf8ToUnicode(csCreateDate);
		SetDlgItemText(IDC_STATIC_CREATEDATE, wCreateDate);
		CStringA csModDate = m_pAmdDoc->GetPDDoc()->GetModifyDate();
		CString wModDate = _Utf8ToUnicode(csModDate);
		SetDlgItemText(IDC_STATIC_MODIFYDATE, wModDate);
		float w = m_pAmdDoc->GetCurPageView()->GetPDPage()->GetWidth();
		float h = m_pAmdDoc->GetCurPageView()->GetPDPage()->GetHeight();
		CString csInch = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_INCH);
		CString csSize;
		csSize.Format(L"%.2f * %.2f %s", w, h, csInch);
		SetDlgItemText(IDC_PAGESIZE, csSize);

		CStringA csProductor = m_pAmdDoc->GetPDDoc()->GetProductor();
		CString wProductor = _Utf8ToUnicode(csProductor);
		SetDlgItemText(IDC_STC_PDFPRODUCTOR, wProductor);

		CString csVersion;
		CStdioFile file;
		if (file.Open(csPath, CFile::modeRead | CFile::typeText | CFile::shareDenyNone)) {
			file.ReadString(csVersion);
			int nIndex = csVersion.Find(L"%", 0);
			csVersion = csVersion.Right(csVersion.GetLength() - nIndex - 1);
			if (csVersion.GetLength() > 7) {
				csVersion = csVersion.Left(7);
			}
			file.Close();
			SetDlgItemText(IDC_PDFVERSION, csVersion);
		}

		CString csPages;
		csPages.Format(L"%d", nPages);
		SetDlgItemText(IDC_PAGECOUNT, csPages);
	}
	GetDlgItem(IDC_STATIC_DESC)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_ADVANCE)->ShowWindow(SW_HIDE);

	return TRUE;  
				  
}
