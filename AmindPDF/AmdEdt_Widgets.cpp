#include "pch.h"
#include "AmdEdt_Widgets.h"
#include "resource.h"
#include "Amd_Language.h"
#include "SkinMgr/SkinMgr.h"


#define FLOAT_POINT		0.000001f

static void	_GetFormatSymbolString(LPWSTR str, BOOL bInput)
{
	if (NULL == str) return;

	UINT nLangID = 0;
	
	
	if (nLangID == (0 + 13) || nLangID == (0 + 15) || nLangID == (0 + 28) || nLangID == (0 + 38))
	{
		while (*str)
		{
			if (*str == L',')
				*str = L'.';
			else if (*str == L'.' && !bInput)
				*str = L',';
			++str;
		}
	}
}




CPDE_PDNumberEdit::CPDE_PDNumberEdit()
	: m_fPrecision(0.01)
	, m_nDecimal(2)
	, m_nNumberStyle(NES_INTEGER)
	, m_bDecimalPointExist(FALSE)
	, m_bPercentSignExist(FALSE)
	, m_iPercentSignPos(-1)
	, m_nSuffixChar(0)
	, m_bDiscardUnnecessaryZero(TRUE)
	, m_MySelfOperation(FALSE)
{
	m_uMaxValue.nIntValue = -1;
	m_uMinValue.nIntValue = -1;
	m_uValue.nIntValue = 0;
}

CPDE_PDNumberEdit::~CPDE_PDNumberEdit()
{}

BEGIN_MESSAGE_MAP(CPDE_PDNumberEdit, CEdit)
	
	ON_WM_CHAR()
	
END_MESSAGE_MAP()




#define FLOAT_MAXLEN	16

static double _Round(double fValue, int nDecimal)
{
	const double fP = pow(10.0, nDecimal);
	const BOOL bNeg = fValue < 0;
	fValue = ::fabs(fValue);
	const long nValue = long(fValue * fP + 0.5);

	return (bNeg ? (double(nValue) / -fP) : (double(nValue) / fP));
}

static double	_StringToFloat(LPCTSTR lpstrValue)
{
	ASSERT(NULL != lpstrValue);
	CString strValue;
	if (_T('-') == lpstrValue[0])
		strValue = CString(&(lpstrValue[1]));
	else
		strValue = CString(lpstrValue);
	int iPos = strValue.Find(L'.', 0);
	if (iPos < 0)
		iPos = strValue.GetLength();
	CString strIntPart = strValue.Left(iPos);
	CString strDecPart = L"0" + strValue.Right(strValue.GetLength() - iPos);
	TCHAR* pEnd = NULL;
	const double fValue = _ttoi(strIntPart) + _tcstod(strDecPart, &pEnd);
	return  ((_T('-') == lpstrValue[0]) ? -fValue : fValue);
}

static inline int _FloatToString(double fValue,	
	LPTSTR lpstrValue,			
	int nLen)					
{
	ASSERT(NULL != lpstrValue);
	ASSERT(nLen > 0);

	ZeroMemory(lpstrValue, nLen / sizeof(TCHAR));

	return _sntprintf(lpstrValue, nLen, _T("%f"), fValue);
}

static inline LPCTSTR _RemoveRedundantZero(LPTSTR lpstrValue,	
	int nLen)			
{
	ASSERT(NULL != lpstrValue);
	ASSERT(nLen > 0);

	LPTSTR lpBuf = lpstrValue + nLen - 1,
		lpstrPoint = lpstrValue;
	while ((lpstrPoint < (lpstrValue + nLen - 1)) && (*lpstrPoint != '.'))
		lpstrPoint++;

	while (lpBuf != lpstrPoint && '0' == *lpBuf)
	{
		*lpBuf = 0;
		lpBuf--;
	}
	if (lpBuf == lpstrPoint && '.' == *lpstrPoint)
	{
		*lpstrPoint = 0;
	}

	return lpstrPoint - 1;
}

BOOL CPDE_PDNumberEdit::SetValueRange(int nMinValue, int nMaxValue)
{
	ASSERT(NES_INTEGER == m_nNumberStyle);

	m_uMaxValue.nIntValue = nMaxValue;
	m_uMinValue.nIntValue = nMinValue;

	return TRUE;
}

BOOL	CPDE_PDNumberEdit::SetMaxValue(float fMaxValue)
{
	ASSERT(NES_FLOAT == m_nNumberStyle || NES_PERCENT == m_nNumberStyle);

	m_uMaxValue.fFloatValue = _Round(fMaxValue, m_nDecimal);
	return TRUE;
}

BOOL CPDE_PDNumberEdit::SetValueRange(float fMinValue, float fMaxValue)
{
	ASSERT(NES_FLOAT == m_nNumberStyle || NES_PERCENT == m_nNumberStyle);

	m_uMaxValue.fFloatValue = _Round(fMaxValue, m_nDecimal);
	m_uMinValue.fFloatValue = _Round(fMinValue, m_nDecimal);

	return TRUE;
}

float CPDE_PDNumberEdit::GetFloat(void)
{
	if (::IsWindow(GetSafeHwnd()))
	{
		const int nTextLen = ::GetWindowTextLengthW(GetSafeHwnd()) + 1;
		if (nTextLen <= 0)
			return 0.0f;

		CString strValue;
		LPWSTR lpBuffer = strValue.GetBuffer(nTextLen);
		GetWindowText(lpBuffer, nTextLen);
		_GetFormatSymbolString(lpBuffer, TRUE);
		double fValue = _Round(_StringToFloat(strValue), m_nDecimal);
		
		strValue.ReleaseBuffer(nTextLen);
		if (fValue >= m_uMinValue.fFloatValue
			&&	fValue <= m_uMaxValue.fFloatValue)
		{
			m_uValue.fFloatValue = fValue;
		}
	}
	return float(m_uValue.fFloatValue);
}

int CPDE_PDNumberEdit::GetIntegerValue(void)
{
	if (::IsWindow(GetSafeHwnd()))
	{
		CString strNumber;

		GetWindowText(strNumber);
		long nValue = _ttol(strNumber);;
		if (nValue >= m_uMinValue.nIntValue && nValue <= m_uMaxValue.nIntValue)
		{
			m_uValue.nIntValue = nValue;
		}
		else
		{
			SetValue(int(m_uValue.nIntValue));
		}
	}

	return m_uValue.nIntValue;
}

BOOL CPDE_PDNumberEdit::SetValue(int nValue)
{
	ASSERT(NES_INTEGER == m_nNumberStyle);

	if ((m_uMaxValue.nIntValue != -1)
		&& (m_uMinValue.nIntValue != -1)
		&& ((nValue > m_uMaxValue.nIntValue)
			|| (nValue < m_uMinValue.nIntValue)))
	{

		return FALSE;
	}
	m_uValue.nIntValue = nValue;
	if (::IsWindow(GetSafeHwnd()))
	{
		CString strNumber;
		strNumber.Format(_T("%d"), nValue);
		if (m_nSuffixChar >= 0)
		{
			strNumber += m_nSuffixChar;
		}
		SetWindowText(strNumber);
	}
	return TRUE;
}

BOOL CPDE_PDNumberEdit::SetValue(float fValue)
{
	ASSERT(NES_FLOAT == m_nNumberStyle || NES_INTEGER == m_nNumberStyle);

	if (((m_uMaxValue.nIntValue != -1)
		&& (m_uMinValue.nIntValue != -1))
		&& ((fValue > (m_uMaxValue.fFloatValue + FLOAT_POINT))
			|| (fValue < (m_uMinValue.fFloatValue - FLOAT_POINT))))
	{

		return FALSE;
	}
	m_uValue.fFloatValue = _Round(fValue, m_nDecimal);
	if (::IsWindow(GetSafeHwnd()))
	{
		TCHAR lpstrNumber[FLOAT_MAXLEN + 1] = { 0 };
		int iNumLen = _FloatToString(m_uValue.fFloatValue, lpstrNumber, FLOAT_MAXLEN);
		ASSERT(iNumLen < FLOAT_MAXLEN);

		if (m_bDiscardUnnecessaryZero)
		{
			_RemoveRedundantZero(lpstrNumber, iNumLen);
		}
		CString strNumber = lpstrNumber;
		if (m_nSuffixChar > 0)
		{
			strNumber += m_nSuffixChar;
		}
		_GetFormatSymbolString(strNumber.GetBuffer(strNumber.GetLength()), FALSE);
		SetWindowText(strNumber);
		strNumber.ReleaseBuffer();
	}
	return TRUE;
}

void CPDE_PDNumberEdit::DiscardUnnecessaryZero(BOOL bDiscard)
{
	ASSERT(NES_FLOAT == m_nNumberStyle || NES_PERCENT == m_nNumberStyle);

	m_bDiscardUnnecessaryZero = bDiscard;
	SetValue((float)(m_uValue.fFloatValue));
}

void CPDE_PDNumberEdit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	

	if ((nChar >= '0' && nChar <= '9')
		|| (GetKeyState(VK_CONTROL) < 0)
		|| (VK_BACK == nChar)
		|| (VK_DELETE == nChar)
		|| ('.' == nChar)
		
		|| ('-' == nChar))
	{
		CEdit::OnChar(nChar, nRepCnt, nFlags);
		return;
	}
}

void CPDE_PDNumberEdit::PreSubclassWindow()
{
	
	CEdit::PreSubclassWindow();
#ifdef _DEBUG

	LONG nStyle = GetWindowLong(GetSafeHwnd(), GWL_STYLE);

	
	ASSERT(0 == (nStyle & ES_NUMBER));

#endif
}

BOOL CPDE_PDNumberEdit::ModifyNumberStyle(int nStyle)
{
	m_nNumberStyle = nStyle;

	return TRUE;
}

static inline BOOL _IsDigital(TCHAR c)
{
	return (UINT)(c - '0') < 10u;
}

void CPDE_PDNumberEdit::RemoveZero(LPTSTR szNumber, int nLen)
{
	int i = 0;
	while (('0' == szNumber[i])
		&& ((i + 1) < nLen)
		&& _IsDigital(szNumber[i + 1]))
	{
		i++;
	}
	for (int j = 0; j < nLen; j++, i++)
	{
		szNumber[j] = i < nLen ? szNumber[i] : '\0';
	}

}

BOOL  CPDE_PDNumberEdit::OnContentChange(void)
{
	if (m_MySelfOperation)
	{
		m_MySelfOperation = FALSE;
		return FALSE;
	}
	int nLen = GetWindowTextLength() + 1;
	TCHAR* lpstrText = new TCHAR[nLen];
	::ZeroMemory(lpstrText, nLen);
	GetWindowText(lpstrText, nLen);

	
	RemoveZero(lpstrText, nLen);

	BOOL bPt = FALSE;
	BOOL bSC = FALSE;
	BOOL bNG = FALSE;
	int i = 0;
	for (; i < nLen; i++)
	{
		TCHAR tc = lpstrText[i];
		if (_IsDigital(tc)) {
			continue;
		}
		if (IsFloat() && tc == tc && !bPt) {
			bPt = TRUE;
			continue;
		}
		if (IsPercent() && (tc == tc || tc == m_nSuffixChar) && !bSC) {
			bSC = TRUE;
			continue;
		}
		if (tc == '-' && !bNG) {
			bNG = TRUE;
			continue;
		}
		if (0 == tc) {
			break;
		}
		break;
	}
	if (0 != lpstrText[i]) {
		CString strNew(lpstrText, i);
		if (strNew.IsEmpty()) {
			strNew = L"0";
		}
		if (0 != m_nSuffixChar
			&& strNew.GetAt(strNew.GetLength() - 1) != m_nSuffixChar) {
			strNew += m_nSuffixChar;
		}
		if (0 != strNew.Compare(lpstrText)) {
			m_MySelfOperation = TRUE;
			SetWindowText(strNew);
		}
	}
	delete[]lpstrText;
	return m_MySelfOperation;
}

BOOL CPDE_PDNumberEdit::OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pLResult)
{
	if (WM_COMMAND == message
		&& GetSafeHwnd() == (HWND)lParam)
	{
		switch (HIWORD(wParam))
		{
		case EN_KILLFOCUS:
			OnKillFocus();
			return FALSE;
			
		case EN_CHANGE:
			if (OnContentChange())
			{
				
				return TRUE;
			}
			break;
		}
		
	}
	return CEdit::OnChildNotify(message, wParam, lParam, pLResult);
}

void CPDE_PDNumberEdit::OnKillFocus(void)
{
	CString strNumber;
	GetWindowText(strNumber);
	if (NES_FLOAT == m_nNumberStyle)
	{
		_GetFormatSymbolString(strNumber.GetBuffer(strNumber.GetLength()), FALSE);
		
		
		double fValue = _Round(_StringToFloat(strNumber), m_nDecimal);

		if (fValue > m_uMaxValue.fFloatValue + FLOAT_POINT)
		{
			fValue = m_uMaxValue.fFloatValue;
		}
		else if (fValue < m_uMinValue.fFloatValue)
		{
			fValue = m_uMinValue.fFloatValue;
		}
		m_uValue.fFloatValue = fValue;
		SetValue(float(m_uValue.fFloatValue));
	}
	else if (NES_INTEGER == m_nNumberStyle)
	{
		long nValue = _ttol(strNumber);

		if (nValue > m_uMaxValue.nIntValue || nValue < m_uMinValue.nIntValue)
		{
			int iStart = 0, iEnd = 0;
			GetSel(iStart, iEnd);


			CString strFormat = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_PAGEDESIGN_ERROVALUERANGE);
			CString strErrorMsg;
			strErrorMsg.Format(strFormat, m_uMinValue.nIntValue, m_uMaxValue.nIntValue);
			MessageBox(NULL, strErrorMsg, MB_OK | MB_ICONHAND);

			SetValue(m_uValue.nIntValue);
			SetFocus();
			SetSel(iStart, iEnd);
			return;
		}
		else
		{
			m_uValue.nIntValue = nValue;
			SetValue(m_uValue.nIntValue);
		}

	}
}

void CPDE_PDNumberEdit::Paste(void)
{
	;
}

TCHAR CPDE_PDNumberEdit::SetSuffixChar(TCHAR cSuffix)
{
	TCHAR cOldChar = m_nSuffixChar;
	m_nSuffixChar = cSuffix;

	return cOldChar;
}




#define BOUNDRY	RGB(0, 0, 0)

#define INSIDEBOUNDRY_FOCUS_LEFT	RGB(153, 198, 252)
#define INSIDEBOUNDRY_FOCUS_TOP		RGB(153, 198, 252)
#define INSIDEBOUNDRY_FOCUS_RIGHT	RGB(153, 198, 252)
#define INSIDEBOUNDRY_FOCUS_BOTTOM	RGB(153, 198, 252)

#define INSIDEBOUNDRY_LEFT		RGB(250, 196, 88)
#define INSIDEBOUNDRY_TOP		RGB(251, 202, 106)
#define INSIDEBOUNDRY_RIGHT		RGB(252, 210, 121)
#define INSIDEBOUNDRY_BOTTOM	RGB(229, 151, 0)

#define BACKGROUND_VALID	RGB(223, 222, 236)
#define BACKGROUND_INVALID	RGB(222, 223, 236)

CPDE_ColorButton::CPDE_ColorButton()
	: m_Color(RGB(0, 0, 0))
	, m_uStatus(0)
{
}

CPDE_ColorButton::~CPDE_ColorButton()
{
}


BEGIN_MESSAGE_MAP(CPDE_ColorButton, CButton)
	
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	
END_MESSAGE_MAP()




void CPDE_ColorButton::OnMouseMove(UINT nFlags, CPoint point)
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

	CButton::OnMouseMove(nFlags, point);
}

LRESULT CPDE_ColorButton::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
	m_uStatus &= (~CBS_OVER);
	m_uStatus &= (~CBS_TRACKING);
	InvalidateRect(NULL, FALSE);
	return 0;
}

LRESULT CPDE_ColorButton::OnMouseHover(WPARAM wParam, LPARAM lParam)
{
	m_uStatus |= CBS_OVER;
	InvalidateRect(NULL);
	return 0;
}

void CPDE_ColorButton::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	
	if (NULL == lpDrawItemStruct->hDC)
		return;
	CDC *pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	int nSaveDC = pDC->SaveDC();

	CRect rect = lpDrawItemStruct->rcItem;

	CSkinMgr* pSkinMgr = CSkinMgr::Get();
	
	
	pDC->FillSolidRect(&rect, pSkinMgr->m_clrDlgBg.ToCOLORREF());
	CPen boundryPen(PS_INSIDEFRAME | PS_SOLID, 1, pSkinMgr->m_clrDlgEditBorder.ToCOLORREF());
	CPen* hOldPen = pDC->SelectObject(&boundryPen);
	CBrush* pOldOuterBr = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
	const POINT pt = { 4, 4 };
	pDC->RoundRect(&rect, pt);
	pDC->SelectObject(pOldOuterBr);

	UINT state = lpDrawItemStruct->itemState;
	if (state & ODS_FOCUS)
	{
		m_uStatus |= (CBS_FOCUS | CBS_SELECTED);
	}
	else
	{
		m_uStatus &= ~(CBS_FOCUS | CBS_SELECTED);
	}
	if (state & ODS_SELECTED || state & ODS_DEFAULT)
	{
		m_uStatus |= CBS_FOCUS;
	}

	pDC->SelectObject(hOldPen);
	rect.DeflateRect(CSize(GetSystemMetrics(SM_CXEDGE), GetSystemMetrics(SM_CYEDGE)));

	CBrush* pOldBrush, bkbs;
	if (m_uStatus & CBS_OVER)
	{
		bkbs.CreateSolidBrush(RGB(223, 222, 236));
	}
	else
	{
		bkbs.CreateSolidBrush(RGB(222, 223, 236));
	}
	pOldBrush = pDC->SelectObject(&bkbs);
	DoGradientFill(pDC, &rect);
	bkbs.DeleteObject();
	int r = GetRValue(m_Color);
	int g = GetGValue(m_Color);
	int b = GetBValue(m_Color);
	HBRUSH hBrush = ::CreateSolidBrush(RGB(r, g, b));
	::FillRect(lpDrawItemStruct->hDC, &rect, hBrush);
	::DeleteObject(hBrush);

	if ((m_uStatus & CBS_OVER) || (m_uStatus & CBS_SELECTED))
	{
		DrawInsideBorder(pDC, &rect);
	}
	pDC->SelectObject(pOldBrush);
	pDC->RestoreDC(nSaveDC);
}

void CPDE_ColorButton::SetColor(COLORREF clr)
{
	m_Color = clr;
	InvalidateRect(NULL, TRUE);
}

void CPDE_ColorButton::PreSubclassWindow()
{
	
	CButton::PreSubclassWindow();
	ModifyStyle(0, BS_OWNERDRAW);
}

void CPDE_ColorButton::DoGradientFill(CDC *pDC, CRect *rect)
{
	CBrush brBk[64];
	int nWidth = rect->Width();
	int nHeight = rect->Height();
	CRect rct;

	for (int i = 0; i < 64; i++)
	{
		if (0 != (m_uStatus & CBS_OVER))
		{
			if (0 != (CBS_FOCUS & m_uStatus))
			{
				brBk[i].CreateSolidBrush(RGB(255 - (i / 4), 255 - (i / 4), 255 - (i / 3)));
			}
			else
			{
				brBk[i].CreateSolidBrush(RGB(255 - (i / 4), 255 - (i / 4), 255 - (i / 5)));
			}
		}
		else
		{
			if (0 != (CBS_FOCUS & m_uStatus))
			{
				brBk[i].CreateSolidBrush(RGB(255 - (i / 3), 255 - (i / 3), 255 - (i / 4)));
			}
			else
			{
				brBk[i].CreateSolidBrush(RGB(255 - (i / 3), 255 - (i / 3), 255 - (i / 5)));
			}
		}
	}

	for (int i = rect->top; i <= nHeight + 2; i++)
	{
		rct.SetRect(rect->left, i, nWidth + 2, i + 1);
		pDC->FillRect(&rct, &brBk[((i * 63) / nHeight)]);
	}
	for (int i = 0; i < 64; i++)
	{
		brBk[i].DeleteObject();
	}
}

void CPDE_ColorButton::DrawInsideBorder(CDC *pDC, CRect *rect)
{
	CPen leftPen, rightPen, topPen, bottomPen;

	if ((0 != (m_uStatus & CBS_SELECTED)) && (0 == (m_uStatus & CBS_OVER)))
	{
		leftPen.CreatePen(PS_INSIDEFRAME | PS_SOLID, 1, RGB(0, 166, 255));
		topPen.CreatePen(PS_INSIDEFRAME | PS_SOLID, 2, RGB(0, 166, 255));
		rightPen.CreatePen(PS_INSIDEFRAME | PS_SOLID, 1, RGB(0, 166, 255));
		bottomPen.CreatePen(PS_INSIDEFRAME | PS_SOLID, 2, RGB(0, 166, 255));
	}
	else
	{
		leftPen.CreatePen(PS_INSIDEFRAME | PS_SOLID, 1, RGB(250, 196, 88));
		rightPen.CreatePen(PS_INSIDEFRAME | PS_SOLID, 1, RGB(251, 202, 106));
		topPen.CreatePen(PS_INSIDEFRAME | PS_SOLID, 2, RGB(252, 210, 121));
		bottomPen.CreatePen(PS_INSIDEFRAME | PS_SOLID, 2, RGB(229, 151, 0));
	}

	CPoint oldPoint = pDC->MoveTo(rect->left, rect->bottom - 1);
	CPen* pOldPen = pDC->SelectObject(&leftPen);
	pDC->LineTo(rect->left, rect->top + 1);
	pDC->SelectObject(&rightPen);
	pDC->MoveTo(rect->right - 1, rect->bottom - 1);
	pDC->LineTo(rect->right - 1, rect->top);
	pDC->SelectObject(topPen);
	pDC->MoveTo(rect->left - 1, rect->top);
	pDC->LineTo(rect->right - 1, rect->top);
	pDC->SelectObject(bottomPen);
	pDC->MoveTo(rect->left, rect->bottom);
	pDC->LineTo(rect->right - 1, rect->bottom);
	pDC->SelectObject(pOldPen);
	pDC->MoveTo(oldPoint);

	if ((0 != (m_uStatus & CBS_SELECTED)) && (0 == (m_uStatus & CBS_OVER)))
	{
		DrawFocusRect(pDC->m_hDC, rect);
	}
	leftPen.DeleteObject();
	rightPen.DeleteObject();
	topPen.DeleteObject();
	bottomPen.DeleteObject();
}

COLORREF CPDE_ColorButton::GetColor(void)
{
	return m_Color;
}

BOOL CPDE_ColorButton::PreTranslateMessage(MSG* pMsg)
{
	
	if (WM_KEYDOWN == pMsg->message
		&& this == GetFocus()
		&& pMsg->hwnd == GetSafeHwnd()
		&& VK_RETURN == pMsg->wParam)
	{
		SendMessage(BM_CLICK, 0, 0);

		return TRUE;
	}

	return CButton::PreTranslateMessage(pMsg);
}



CPDE_PD_HpperLinkCtrl::CPDE_PD_HpperLinkCtrl()
	:m_uState(HLS_NOSTATE)
	, m_clrExceuted(0x9932CD)
	, m_clrButtonDown(RGB(255, 0, 0))
	, m_clrMouseHover(RGB(255, 0, 0))
	, m_clrNormal(RGB(0, 0, 255))
	, m_bExecuted(TRUE)
	, m_uStyle(0)
{
	m_bUnderline = TRUE;
}

CPDE_PD_HpperLinkCtrl::~CPDE_PD_HpperLinkCtrl()
{
}


BEGIN_MESSAGE_MAP(CPDE_PD_HpperLinkCtrl, CButton)
	
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	ON_WM_LBUTTONDOWN()
	ON_WM_SETFOCUS()
	ON_WM_KILLFOCUS()
	ON_WM_ERASEBKGND()
	
END_MESSAGE_MAP()




void CPDE_PD_HpperLinkCtrl::PreSubclassWindow()
{
	
	CButton::PreSubclassWindow();
	ModifyStyle(0, BS_OWNERDRAW);
}

void CPDE_PD_HpperLinkCtrl::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	
	CDC dc;
	CString strContent;

	dc.Attach(lpDrawItemStruct->hDC);
	GetWindowText(strContent);

	if (m_uState & HLS_EXECUTED)
	{
		dc.SetTextColor(m_clrNormal);
	}
	else
	{
		dc.SetTextColor(m_clrNormal);
	}
	





	dc.SetBkMode(TRANSPARENT);
	UINT uFormat = 0;


	if (m_uStyle & HLC_SINGLELINE)
	{
		uFormat |= DT_SINGLELINE;
	}
	

























	uFormat |= DT_VCENTER;
	uFormat |= DT_CENTER;
	CFont* pFont = dc.GetCurrentFont();
	CFont fNew;
	LOGFONT lf = { 0 };
	pFont->GetLogFont(&lf);
	lf.lfUnderline = m_bUnderline;
	fNew.CreateFontIndirect(&lf);
	dc.SelectObject(&fNew);
	dc.DrawText(strContent, &(lpDrawItemStruct->rcItem), uFormat | DT_WORDBREAK);
	dc.SelectObject(pFont);
	fNew.DeleteObject();
	dc.Detach();
}

void CPDE_PD_HpperLinkCtrl::OnMouseMove(UINT nFlags, CPoint point)
{
	
	if (0 == (m_uState & HLS_MOUSEHOVER))
	{
		SetCapture();
		m_uState |= HLS_MOUSEHOVER;
		SendMessage(WM_MOUSEHOVER);
	}
	else
	{
		CRect rcWnd;

		GetWindowRect(&rcWnd);
		ClientToScreen(&point);
		if (!rcWnd.PtInRect(point))
		{
			m_uState &= (~HLS_MOUSEHOVER);
			SendMessage(WM_MOUSELEAVE);
			ReleaseCapture();
			return;
		}
	}
	CButton::OnMouseMove(nFlags, point);
}

LRESULT CPDE_PD_HpperLinkCtrl::OnMouseLeave(WPARAM wParam,
	LPARAM lParam)
{
	return 0;
}
LRESULT CPDE_PD_HpperLinkCtrl::OnMouseHover(WPARAM wParam,
	LPARAM lParam)
{
	return 0;
}

void CPDE_PD_HpperLinkCtrl::OnLButtonDown(UINT nFlags, CPoint point)
{
	
	m_uState |= HLS_EXECUTED;
	CButton::OnLButtonDown(nFlags, point);
}

void CPDE_PD_HpperLinkCtrl::OnSetFocus(CWnd* pOldWnd)
{
	CButton::OnSetFocus(pOldWnd);
	
	m_uState |= HLS_OWNERFOCUS;
	Invalidate();
}

void CPDE_PD_HpperLinkCtrl::OnKillFocus(CWnd* pNewWnd)
{
	CButton::OnKillFocus(pNewWnd);

	
	m_uState &= (~HLS_OWNERFOCUS);
	GetParent()->RedrawWindow();
}

void CPDE_PD_HpperLinkCtrl::SetCtrStyle(UINT32 uStyle, BOOL bRedraw)
{
	m_uStyle = uStyle;
	if (bRedraw)
	{
		Invalidate();
	}
}


BOOL CPDE_PD_HpperLinkCtrl::OnEraseBkgnd(CDC* pDC)
{
	return FALSE;
}


CAmdEdt_LoadingWnd::CAmdEdt_LoadingWnd(int nMode)
{
	m_nMode = nMode;
	m_nAngle = 0;
	m_nMillSecends = 50;
}
CAmdEdt_LoadingWnd::~CAmdEdt_LoadingWnd()
{

}

BEGIN_MESSAGE_MAP(CAmdEdt_LoadingWnd, CWnd)
	ON_WM_PAINT()
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_WM_TIMER()

END_MESSAGE_MAP()
static void _Render(CDC* pDC, const CRect& rcArea, const CString& csImg, int iPage, int nAngle, int width, int height) {
	IPDF_Document* pDoc = PDSDK_NewDocument();
	int n = pDoc->Open(csImg);
	if (n != 0) {
		PDSDK_ReleaseDocument(pDoc);
		return;
	}
	IPDF_Page* pPage = pDoc->GetPage(iPage);
	pPage->ParseContent();
	int nObjs = pPage->CountPageObjects();
	for (int i = 0; i < nObjs; i++) {
		IPDF_PageObject* pObj = pPage->GetPageObject(i);
		IPDF_ImageObject* pImgObj = pObj->GetImageObject();
		if (pImgObj) {
			pObj->Rotate((float)nAngle);
		}
	}

	IPDF_Matrix* pCTM = PDSDK_NewMatrix();
	pPage->GetDisplayMatrix(pCTM, 0, 0, width, height, 0);
	IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_ARGB, width, height);
	pBmp->Clear(COLOR_ARGB_MAKE(0, 255, 255, 255));
	IPDF_RenderContext* pRender = PDSDK_NewRenderContext();
	pRender->Create(pPage, pCTM);
	RENDER_OPTION opt;
	opt.m_BackColor = COLOR_ARGB_MAKE(0, 255, 255, 255);
	opt.m_ForeColor = COLOR_ARGB_MAKE(0, 0, 0, 0);
	opt.m_ColorMode = PDSDK_RENDER_COLOR_NORMAL;
	opt.m_Flags = PDSDK_RENDER_CLEARTYPE;
	pRender->Render(pBmp, pCTM, &opt);

	pCTM->Release();
	pRender->Release();
	pPage->Release();
	pDoc->Close();
	PDSDK_ReleaseDocument(pDoc);

	int left = 0;
	int top = 0;
	if (rcArea.Width() > width) {
		left = (rcArea.Width() - width) / 2;
	}
	if (rcArea.Height() > height) {
		top = (rcArea.Height() - height) / 2;
	}
	IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
	pWinDC->Attach(pDC->GetSafeHdc());
	pWinDC->SetDIBits(pBmp, left, top);
	pWinDC->Release();
	pBmp->Release();

	
}

int CAmdEdt_LoadingWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	








	SetTimer(1, m_nMillSecends, NULL);
	return 0;
}
BOOL CAmdEdt_LoadingWnd::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}
void CAmdEdt_LoadingWnd::OnDestroy()
{
	
	CWnd::OnDestroy();
}
void CAmdEdt_LoadingWnd::OnPaint()
{
	CRect rcClient;
	GetClientRect(rcClient);
	CPaintDC dc(this);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap memBmp;
	memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&memBmp);
	memDC.SetBkMode(TRANSPARENT);

	CSkinMgr* pSkin = CSkinMgr::Get();
	
	memDC.FillSolidRect(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(),
	                    pSkin->m_clrDlgBg.ToCOLORREF());

	Gdiplus::Graphics g(memDC.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	const Gdiplus::Color accent = pSkin->m_clrAccent;
	const int d = 48;
	const int left = rcClient.left + (rcClient.Width() - d) / 2;
	const int top = rcClient.top + (rcClient.Height() - d) / 2;
	Gdiplus::Rect rcSpin(left, top, d, d);

	Gdiplus::Pen track(Gdiplus::Color(40, accent.GetR(), accent.GetG(), accent.GetB()), 3.0f);
	g.DrawArc(&track, rcSpin, 0.0f, 360.0f);

	Gdiplus::Pen pen(accent, 3.0f);
	pen.SetStartCap(Gdiplus::LineCapRound);
	pen.SetEndCap(Gdiplus::LineCapRound);
	g.DrawArc(&pen, rcSpin, (Gdiplus::REAL)m_nAngle, 270.0f);

	dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	if (pOldBmp) {
		memDC.SelectObject(pOldBmp);
	}
	memBmp.DeleteObject();
	memDC.DeleteDC();
}
void CAmdEdt_LoadingWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
}
void CAmdEdt_LoadingWnd::OnTimer(UINT_PTR nIDEvent)
{
	m_nAngle += 10;
	m_nAngle %= 360;
	
	this->Invalidate();
}