#include "pch.h"
#include "colorpanel.h"
#include "../Amd_Language.h"
#include "../resource.h"


#define GW_COLORPANEL_WINDOWCLASS					L"classAmdEdtColorPanel"

#define GW_HLS_CONSTANT        240 
#define GW_HORISAMPLERATE      12
#define GW_VERTSAMPLERATE      7
#define GW_RECTWIDTH           1
#define GW_RECTSIZE            10
#define GW_RECTSPACE           6
#define GW_MARGIN              2
#define GW_SELCOLOR            RGB(159, 170, 242)
#define GW_RECTCOLOR           RGB(196, 171, 121)



CAmdEdt_ColorPanel::CAmdEdt_ColorPanel(CWnd* pParent, const CRect& rcPos, BOOL bTransparentVisible)
	:CDialogEx(IDD, pParent),

	m_bTransparentVisible(bTransparentVisible),
	m_rcPosition(rcPos),
	m_color(0),
	m_bTransparent(FALSE),
	m_iFontHeight(9),
	m_dwCurrentSel(0)
{
	m_pCancelModeWnd = NULL;
}

CAmdEdt_ColorPanel::~CAmdEdt_ColorPanel()
{
	if (m_cFont.GetSafeHandle())
		m_cFont.DeleteObject();

}


void CAmdEdt_ColorPanel::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	
	
}

BEGIN_MESSAGE_MAP(CAmdEdt_ColorPanel, CDialogEx)
	
	ON_WM_PAINT()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	
END_MESSAGE_MAP()

BOOL CAmdEdt_ColorPanel::OnInitDialog()
{
	

	CDialogEx::OnInitDialog();
	m_cFont.CreateFont(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Tahoma");

	LOGFONT lf;
	m_cFont.GetLogFont(&lf);
	HDC hDC = ::GetDC(GetSafeHwnd());
	m_iFontHeight = lf.lfHeight * 72 / ::GetDeviceCaps(hDC, LOGPIXELSY);
	::ReleaseDC(GetSafeHwnd(), hDC);
	if (m_iFontHeight < GW_RECTSPACE + GW_RECTSIZE + GW_RECTWIDTH * 2)
		m_iFontHeight = GW_RECTSPACE + GW_RECTSIZE + GW_RECTWIDTH * 2;

	m_dwCurrentSel = 0;
	if (!m_bTransparent)
	{
		BOOL bBreak = FALSE;
		for (int i = 0; i < GW_HORISAMPLERATE + 1; i++)
		{
			for (int j = 0; j < GW_VERTSAMPLERATE; j++)
			{
				m_dwCurrentSel++;

				COLORREF color = GetColor(m_dwCurrentSel);
				if (color == m_color)
				{
					bBreak = TRUE;
					break;
				}
			}
			if (bBreak) break;
		}
		if (bBreak == FALSE) m_dwCurrentSel++;
	}

	LONG x = ::GetSystemMetrics(SM_CXEDGE) * 3 + GW_MARGIN * 2;
	LONG y = ::GetSystemMetrics(SM_CYEDGE) * 3 + GW_MARGIN * 2;
	CRect rt;
	if (m_bTransparentVisible) y += m_iFontHeight;
	x += (GW_RECTSPACE + GW_RECTSIZE + GW_RECTWIDTH * 2) * (GW_HORISAMPLERATE + 1);
	y += (GW_RECTSPACE + GW_RECTSIZE + GW_RECTWIDTH * 2) * GW_VERTSAMPLERATE;
	y += m_iFontHeight;
	rt.left = m_rcPosition.left;
	rt.top = m_rcPosition.bottom;
	rt.right = rt.left + x;
	rt.bottom = rt.top + y;
	CWnd* pScreen = GetDesktopWindow();
	CRect rtScreen;
	pScreen->GetClientRect(&rtScreen);

	if (rt.bottom > rtScreen.bottom)
	{
		if (m_rcPosition.top > rtScreen.bottom)
			rt.OffsetRect(0, -(rt.bottom - rtScreen.bottom));
		else
			rt.OffsetRect(0, -(rt.bottom - m_rcPosition.top));
	}
	if (rt.right > rtScreen.right)
	{
		if (m_rcPosition.left > rtScreen.right)
			rt.OffsetRect(-(rt.right - rtScreen.right), 0);
		else
			rt.OffsetRect(-(rt.right - m_rcPosition.left), -m_rcPosition.Height());
	}
	if (rt.top < rtScreen.top)
	{
		if (m_rcPosition.bottom < rtScreen.top)
			rt.OffsetRect(0, rtScreen.top - rt.top);
		else
			rt.OffsetRect(0, m_rcPosition.bottom - rt.top);
	}
	if (rt.left < rtScreen.left)
	{
		if (m_rcPosition.right < rtScreen.left)
			rt.OffsetRect(rtScreen.left - rt.left, 0);
		else
			rt.OffsetRect(m_rcPosition.right - rt.left, -m_rcPosition.Height());
	}

	MoveWindow(&rt);

	SetCapture();

	return TRUE;
}

void CAmdEdt_ColorPanel::OnPaint()
{
	CPaintDC dc(this); 

	CRect rcClient;
	GetClientRect(rcClient);
	dc.FillSolidRect(rcClient, RGB(255, 255, 255));
	CBrush brush;
	CBrush* pOldBrush;
	CPen pen;
	CPen* pOldPen;
	CString csColor;
	dc.SetTextColor(0);
	dc.SetBkMode(TRANSPARENT);
	
	CFont* pOldFont = (CFont*)dc.SelectObject(&m_cFont);

	DWORD dwCount = 0;
	CRect crSel, crColor;
	if (m_bTransparentVisible)
	{
		crSel = GetSelectedRect(dwCount);
		if (m_dwCurrentSel == dwCount)
		{
			brush.CreateSolidBrush(GW_SELCOLOR);
			dc.FillRect(&crSel, &brush);
			brush.DeleteObject();
		}

		csColor = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_NOCOLOR);
		
		::DrawTextW(dc.GetSafeHdc(), csColor, csColor.GetLength(), crSel, DT_CENTER | DT_SINGLELINE | DT_VCENTER);

		crColor = GetColorRect(dwCount);
		brush.CreateSolidBrush(GetColor(dwCount));
		pOldBrush = (CBrush*)dc.SelectObject(&brush);
		dc.Rectangle(&crColor);
		pen.CreatePen(PS_GEOMETRIC | PS_SOLID, 3, RGB(255, 0, 0));
		pOldPen = (CPen*)dc.SelectObject(&pen);
		dc.MoveTo(crColor.left + 1, crColor.bottom - 2);
		dc.LineTo(crColor.right - 3, crColor.top + 2);
		dc.SelectObject(pOldBrush);
		brush.DeleteObject();
		dc.SelectObject(pOldPen);
		pen.DeleteObject();
		LOGBRUSH lb;
		lb.lbStyle = BS_HOLLOW;
		brush.CreateBrushIndirect(&lb);
		pOldBrush = (CBrush*)dc.SelectObject(&brush);
		pen.CreatePen(PS_GEOMETRIC | PS_SOLID, GW_RECTWIDTH, GW_RECTCOLOR);
		pOldPen = (CPen*)dc.SelectObject(&pen);
		dc.Rectangle(&crColor);
		dc.SelectObject(pOldBrush);
		brush.DeleteObject();
		dc.SelectObject(pOldPen);
		pen.DeleteObject();
	}

	crSel = GetSelectedRect((GW_HORISAMPLERATE + 1) * GW_VERTSAMPLERATE + 1);
	if (m_dwCurrentSel == (GW_HORISAMPLERATE + 1) * GW_VERTSAMPLERATE + 1)
	{
		brush.CreateSolidBrush(GW_SELCOLOR);
		dc.FillRect(&crSel, &brush);
		brush.DeleteObject();
	}

	
	csColor = CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_OTHERCOLOR);
	::DrawTextW(dc.GetSafeHdc(), csColor, csColor.GetLength(), crSel, DT_CENTER | DT_SINGLELINE | DT_VCENTER);

	pen.CreatePen(PS_GEOMETRIC | PS_SOLID, GW_RECTWIDTH, GW_RECTCOLOR);
	pOldPen = (CPen*)dc.SelectObject(&pen);
	int i, j;
	for (i = 0; i < GW_HORISAMPLERATE + 1; i++)
	{
		for (j = 0; j < GW_VERTSAMPLERATE; j++)
		{
			dwCount++;
			if (m_dwCurrentSel == dwCount)
			{
				crSel = GetSelectedRect(dwCount);
				brush.CreateSolidBrush(GW_SELCOLOR);
				dc.FillRect(&crSel, &brush);
				brush.DeleteObject();
			}

			crColor = GetColorRect(dwCount);
			COLORREF color = GetColor(dwCount);
			brush.CreateSolidBrush(color);
			pOldBrush = (CBrush*)dc.SelectObject(&brush);
			dc.Rectangle(&crColor);
			dc.SelectObject(pOldBrush);
			brush.DeleteObject();
		}
	}

	dwCount++;
	crColor = GetColorRect(dwCount);
	brush.CreateSolidBrush(m_color);
	pOldBrush = (CBrush*)dc.SelectObject(&brush);
	dc.Rectangle(&crColor);
	dc.SelectObject(pOldBrush);
	brush.DeleteObject();

	dc.SelectObject(pOldPen);
	pen.DeleteObject();
	dc.SelectObject(pOldFont);
}

void CAmdEdt_ColorPanel::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == VK_ESCAPE)
	{
		EndDialog(IDCANCEL);
		return;
	}

	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}

BOOL CAmdEdt_ColorPanel::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN)
	{
		DWORD dwOldSel = m_dwCurrentSel;
		switch (pMsg->wParam)
		{
		case VK_LEFT:
			if (m_dwCurrentSel == 0)
				m_dwCurrentSel = (GW_HORISAMPLERATE + 1) * GW_VERTSAMPLERATE + 1;
			else if (m_dwCurrentSel == (GW_HORISAMPLERATE + 1) * GW_VERTSAMPLERATE + 1)
				m_dwCurrentSel = (GW_HORISAMPLERATE + 1) * GW_VERTSAMPLERATE;
			else if (m_dwCurrentSel == 1)
			{
				if (m_bTransparentVisible)
					m_dwCurrentSel = 0;
				else
					m_dwCurrentSel = (GW_HORISAMPLERATE + 1) * GW_VERTSAMPLERATE + 1;
			}
			else if (m_dwCurrentSel > GW_VERTSAMPLERATE)
				m_dwCurrentSel -= 7;
			else if (m_dwCurrentSel > 1)
				m_dwCurrentSel = m_dwCurrentSel + GW_HORISAMPLERATE * GW_VERTSAMPLERATE - 1;
			else
				m_dwCurrentSel = (GW_HORISAMPLERATE + 1) * GW_VERTSAMPLERATE;
			break;
		case VK_RIGHT:
			if (m_dwCurrentSel == 0)
				m_dwCurrentSel = 1;
			else if (m_dwCurrentSel == (GW_HORISAMPLERATE + 1) * GW_VERTSAMPLERATE + 1)
			{
				if (m_bTransparentVisible)
					m_dwCurrentSel = 0;
				else
					m_dwCurrentSel = 1;
			}
			else if (m_dwCurrentSel == (GW_HORISAMPLERATE + 1) * GW_VERTSAMPLERATE)
				m_dwCurrentSel = (GW_HORISAMPLERATE + 1) * GW_VERTSAMPLERATE + 1;
			else if (m_dwCurrentSel <= GW_HORISAMPLERATE * GW_VERTSAMPLERATE)
				m_dwCurrentSel += 7;
			else
				m_dwCurrentSel = m_dwCurrentSel % 7 + 1;
			break;
		case VK_UP:
			if (m_dwCurrentSel == 0)
				break;
			else if (m_dwCurrentSel == (GW_HORISAMPLERATE + 1) * GW_VERTSAMPLERATE + 1)
				m_dwCurrentSel = (GW_HORISAMPLERATE + 1) * GW_VERTSAMPLERATE;
			else if ((m_dwCurrentSel - 1) % GW_VERTSAMPLERATE != 0)
				m_dwCurrentSel--;
			else if (m_bTransparentVisible)
				m_dwCurrentSel = 0;
			break;
		case VK_DOWN:
			if (m_dwCurrentSel == 0)
				m_dwCurrentSel = 1;
			else if (m_dwCurrentSel == (GW_HORISAMPLERATE + 1) * GW_VERTSAMPLERATE + 1)
				break;
			else if (m_dwCurrentSel % GW_VERTSAMPLERATE == 0)
				m_dwCurrentSel = (GW_HORISAMPLERATE + 1) * GW_VERTSAMPLERATE + 1;
			else if (m_dwCurrentSel < (GW_HORISAMPLERATE + 1) * GW_VERTSAMPLERATE)
				m_dwCurrentSel++;
			break;
		case VK_SPACE:
			OnOK();
			break;
		}
		if (dwOldSel != m_dwCurrentSel)
		{
			CRect rect = GetSelectedRect(dwOldSel);
			InvalidateRect(&rect);
			rect = GetSelectedRect(m_dwCurrentSel);
			InvalidateRect(&rect);
		}
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}


void CAmdEdt_ColorPanel::OnLButtonDown(UINT nFlags, CPoint point)
{
	CPoint pKeep = point;

	CRect rect;
	GetWindowRect(&rect);
	ClientToScreen(&point);
	if (!rect.PtInRect(point))
	{
		EndDialog(IDCANCEL);
		if (m_pCancelModeWnd) {
			m_pCancelModeWnd->SendMessage(ID_WM_CACELMODE, point.x, point.y);
		}
		return;
	}

	DWORD i = 0;
	for (; i < (GW_HORISAMPLERATE + 1)*GW_VERTSAMPLERATE + 2; i++)
	{
		if (i == 0 && !m_bTransparentVisible)
			continue;

		rect = GetSelectedRect(i);
		if (rect.PtInRect(pKeep))
		{
			if (m_dwCurrentSel == i)
			{
				if (i < (GW_HORISAMPLERATE + 1) * GW_VERTSAMPLERATE + 1)
				{
					m_color = GetColor(i);
					m_bTransparent = (i == 0);

					EndDialog(IDOK);
					return;
				}
				else
				{
					CColorDialog dlg(m_color, CC_FULLOPEN, this);
					if (dlg.DoModal() == IDOK)
					{
						m_color = dlg.GetColor();
						m_bTransparent = FALSE;

						EndDialog(IDOK);
					}
					else
					{
						EndDialog(IDCANCEL);
					}

					return;
				}
			}
		}
	}

	CDialogEx::OnLButtonDown(nFlags, pKeep);
}

void CAmdEdt_ColorPanel::OnRButtonDown(UINT nFlags, CPoint point)
{
	CRect rcWindow;
	GetWindowRect(&rcWindow);
	ClientToScreen(&point);
	if (!rcWindow.PtInRect(point))
	{
		EndDialog(IDCANCEL);
		return;
	}

	CDialogEx::OnRButtonDown(nFlags, point);
}

void CAmdEdt_ColorPanel::OnMouseMove(UINT nFlags, CPoint point)
{
	
	if (GetCapture() != this) SetCapture();

	SetCursor(AfxGetApp()->LoadStandardCursor(IDC_ARROW));

	CRect rcWindow;
	GetClientRect(&rcWindow);
	if (!rcWindow.PtInRect(point)) {
		return;
	}

	CRect crOld, crNew, crInvalidated;
	for (DWORD i = 0; i < (GW_HORISAMPLERATE + 1) * GW_VERTSAMPLERATE + 2; i++)
	{
		if (i == 0 && !m_bTransparentVisible) {
			continue;
		}

		crNew = GetSelectedRect(i);
		if (crNew.PtInRect(point)){
			if (m_dwCurrentSel != i){
				crOld = GetSelectedRect(m_dwCurrentSel);
				m_dwCurrentSel = i;
				crInvalidated = crNew | crOld;
				InvalidateRect(&crInvalidated);
				return;
			}
		}
	}

	CDialogEx::OnMouseMove(nFlags, point);
}

BOOL CAmdEdt_ColorPanel::DestroyWindow()
{
	
	if (GetCapture() == this)
		ReleaseCapture();

	if (m_cFont.GetSafeHandle())
		m_cFont.DeleteObject();

	return CDialogEx::DestroyWindow();
}

CRect CAmdEdt_ColorPanel::GetColorRect(DWORD iItem)
{
	CRect rtItem, rtClient;
	GetClientRect(&rtClient);

	LONG x = GW_MARGIN + GW_RECTSPACE / 2;
	LONG y = GW_MARGIN;
	if (iItem == 0)
	{
		rtItem.left = x;
		rtItem.top = y + (m_iFontHeight - GW_RECTSIZE - GW_RECTWIDTH * 2) / 2;
		rtItem.right = rtItem.left + GW_RECTSIZE + GW_RECTWIDTH * 2;
		rtItem.bottom = rtItem.top + GW_RECTSIZE + GW_RECTWIDTH * 2;
		rtItem.OffsetRect((GW_RECTSPACE + GW_RECTSIZE + GW_RECTWIDTH * 2) * GW_HORISAMPLERATE, 0);
		return rtItem;
	}

	if (m_bTransparentVisible) y += m_iFontHeight;
	DWORD dwCount = 0;
	int i, j;
	for (i = 0; i < GW_HORISAMPLERATE + 1; i++)
	{
		rtItem.left = x;
		rtItem.top = y + GW_RECTSPACE / 2;
		rtItem.right = rtItem.left + GW_RECTSIZE + GW_RECTWIDTH * 2;
		rtItem.bottom = rtItem.top + GW_RECTSIZE + GW_RECTWIDTH * 2;
		for (j = 0; j < GW_VERTSAMPLERATE; j++)
		{
			dwCount++;
			if (iItem == dwCount) return rtItem;
			rtItem.OffsetRect(0, GW_RECTSPACE + GW_RECTSIZE + GW_RECTWIDTH * 2);
		}
		x += GW_RECTSPACE + GW_RECTSIZE + GW_RECTWIDTH * 2;
	}

	rtItem.left = GW_MARGIN + GW_RECTSPACE / 2;
	rtItem.bottom = rtClient.bottom - GW_MARGIN;
	rtItem.top = rtItem.bottom - (m_iFontHeight + GW_RECTSIZE + GW_RECTWIDTH * 2) / 2;
	rtItem.right = rtItem.left + GW_RECTSIZE + GW_RECTWIDTH * 2;
	rtItem.bottom = rtItem.top + GW_RECTSIZE + GW_RECTWIDTH * 2;
	rtItem.OffsetRect((GW_RECTSPACE + GW_RECTSIZE + GW_RECTWIDTH * 2) * GW_HORISAMPLERATE, 0);
	return rtItem;
}

CRect CAmdEdt_ColorPanel::GetSelectedRect(DWORD iItem)
{
	CRect rtItem, rtClient;
	GetClientRect(&rtClient);

	LONG x = GW_MARGIN;
	LONG y = GW_MARGIN;
	if (iItem == 0)
	{
		rtItem.left = rtClient.left + GW_MARGIN;
		rtItem.top = rtClient.top + GW_MARGIN;
		rtItem.right = rtClient.right - GW_MARGIN;
		rtItem.bottom = rtItem.top + m_iFontHeight;
		return rtItem;
	}

	if (m_bTransparentVisible) y += m_iFontHeight;
	DWORD dwCount = 0;
	int i, j;
	for (i = 0; i < GW_HORISAMPLERATE + 1; i++)
	{
		rtItem.left = x;
		rtItem.top = y;
		rtItem.right = rtItem.left + GW_RECTSPACE + GW_RECTSIZE + GW_RECTWIDTH * 2;
		rtItem.bottom = rtItem.top + GW_RECTSPACE + GW_RECTSIZE + GW_RECTWIDTH * 2;
		for (j = 0; j < GW_VERTSAMPLERATE; j++)
		{
			dwCount++;
			if (iItem == dwCount) return rtItem;
			rtItem.OffsetRect(0, GW_RECTSPACE + GW_RECTSIZE + GW_RECTWIDTH * 2);
		}
		x += GW_RECTSPACE + GW_RECTSIZE + GW_RECTWIDTH * 2;
	}

	rtItem.left = rtClient.left + GW_MARGIN;
	rtItem.bottom = rtClient.bottom - GW_MARGIN;
	rtItem.right = rtClient.right - GW_MARGIN;
	rtItem.top = rtItem.bottom - m_iFontHeight;
	return rtItem;
}

COLORREF CAmdEdt_ColorPanel::GetColor(DWORD iItem)
{
	if (iItem == 0)
		return RGB(255, 255, 255);

	float h = 0.0f;
	float l = 0.0f;
	float s = GW_HLS_CONSTANT;

	DWORD dwCount = 0;

	for (int i = 0; i < GW_HORISAMPLERATE + 1; i++)
	{
		if (i == GW_HORISAMPLERATE)
		{
			s = 0.0f;
			l = GW_HLS_CONSTANT;
		}
		else
		{
			l = GW_HLS_CONSTANT - GW_HLS_CONSTANT / (GW_VERTSAMPLERATE + 1);
		}

		for (int j = 0; j < GW_VERTSAMPLERATE; j++)
		{
			dwCount++;

			if (dwCount == iItem)
			{
				COLORREF color = 0;
				HLSToRGB(h, l, s, color);
				return color;
			}

			if (i == GW_HORISAMPLERATE)
				l -= GW_HLS_CONSTANT / (GW_VERTSAMPLERATE - 1);
			else
				l -= GW_HLS_CONSTANT / (GW_VERTSAMPLERATE + 1);
		}

		h += GW_HLS_CONSTANT / GW_HORISAMPLERATE;
	}

	return m_color;
}

void CAmdEdt_ColorPanel::HLSToRGB(float hue, float luminance, float saturation, COLORREF& rgb)
{
	float fh, fs, fl;
	float fr, fg, fb;
	float temp1, temp2;

	fh = hue / GW_HLS_CONSTANT;
	fs = saturation / GW_HLS_CONSTANT;
	fl = luminance / GW_HLS_CONSTANT;

	if (fs <= 0.0001f)
	{
		fr = fg = fb = fl;
	}
	else
	{
		if (fl < 0.5)
			temp2 = fl * (1.0f + fs);
		else
			temp2 = fl + fs - fl * fs;

		temp1 = 2.0f * fl - temp2;

		fr = fh + 1.0f / 3.0f;
		if (fr < 0.0f)
			fr = fr + 1.0f;
		if (fr > 1.0f)
			fr = fr - 1.0f;
		if (fr * 6.0f < 1.0f)
			fr = temp1 + (temp2 - temp1) * 6.0f * fr;
		else if (fr * 2.0f < 1.0f)
			fr = temp2;
		else if (fr * 3.0f < 2.0f)
			fr = temp1 + (temp2 - temp1) * (2.0f / 3.0f - fr) * 6.0f;
		else
			fr = temp1;

		fg = fh;
		if (fg < 0.0f)
			fg = fg + 1.0f;
		if (fg > 1.0f)
			fg = fg - 1.0f;
		if (fg * 6.0f < 1.0f)
			fg = temp1 + (temp2 - temp1) * 6.0f * fg;
		else if (fg * 2.0f < 1.0f)
			fg = temp2;
		else if (fg * 3.0f < 2.0f)
			fg = temp1 + (temp2 - temp1) * (2.0f / 3.0f - fg) * 6.0f;
		else
			fg = temp1;

		fb = fh - 1.0f / 3.0f;
		if (fb < 0.0f)
			fb = fb + 1.0f;
		if (fb > 1.0f)
			fb = fb - 1.0f;
		if (fb * 6.0f < 1.0f)
			fb = temp1 + (temp2 - temp1) * 6.0f * fb;
		else if (fb * 2.0f < 1.0f)
			fb = temp2;
		else if (fb * 3.0f < 2.0f)
			fb = temp1 + (temp2 - temp1) * (2.0f / 3.0f - fb) * 6.0f;
		else
			fb = temp1;
	}

	BYTE r = (BYTE)(fr * 255.0f + 0.5f);
	BYTE g = (BYTE)(fg * 255.0f + 0.5f);
	BYTE b = (BYTE)(fb * 255.0f + 0.5f);

	rgb = RGB(r, g, b) & 0x00FFFFFFL;
}

void CAmdEdt_ColorPanel::OnOK()
{
	CRect rect = GetSelectedRect(m_dwCurrentSel);
	this->OnLButtonDown(0, CPoint((rect.left + rect.right) / 2, (rect.top + rect.bottom) / 2));
}

void CAmdEdt_ColorPanel::OnCancel()
{
	CDialog::OnCancel();
}