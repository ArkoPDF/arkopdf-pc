#pragma once
#include "resource.h" 
class CMaskWnd;
class CAmdEdt_BaseBtn : public CButton
{
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0; }
public:
	CAmdEdt_BaseBtn();
	virtual ~CAmdEdt_BaseBtn();
	
public:
	virtual void DrawNormal(CDC* pDC, CRect rect) {}
	virtual void DrawFoucs(CDC* pDC, CRect rect) {}
	virtual void DrawSelected(CDC* pDC, CRect rect) {}
	virtual void DrawDisabled(CDC* pDC, CRect rect) {}
	virtual void DrawChecked(CDC* pDC, CRect rect) {}
public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual void PreSubclassWindow();

protected:
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008,
		CBS_CHECKED = 0x00000010
	};
	UINT m_uStatus;
	
};

class CAmdEdt_LinkButton : public CAmdEdt_BaseBtn
{
public:
	CAmdEdt_LinkButton() { m_csFontName = L""; m_nSize = 0; m_nWeight = 0; m_clrBk = 0; m_clrFont = 0; m_pFont = NULL; }
	~CAmdEdt_LinkButton();
	void SetBkClr(COLORREF bkClr) { m_clrBk = bkClr; }
	void SetFontClr(COLORREF fontClr) { m_clrFont = fontClr; }
	void SetFontInfo(CString csFontName, int nSize, int nWeight) { m_csFontName = csFontName; m_nSize = nSize; m_nWeight = nWeight; }
	void SetUrl(CString& csURL, BOOL bReCalcSize, CRect* pNewPos);
	void GetUrl(CString& csURL) { csURL = m_csURL; }
	virtual void DrawNormal(CDC* pDC, CRect rect);
	virtual void DrawFoucs(CDC* pDC, CRect rect);
	virtual void DrawSelected(CDC* pDC, CRect rect);
	virtual void DrawDisabled(CDC* pDC, CRect rect);
protected:
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
protected:
	CFont* LoadFont();
	CString m_csFontName;
	int m_nSize;
	int m_nWeight;
	COLORREF m_clrBk;
	COLORREF m_clrFont;
	CString m_csURL;

	CFont* m_pFont;
private:
};

class CAmdEdt_ImageCtrl : public CStatic
{
public:
	CAmdEdt_ImageCtrl() { m_clrBK = RGB(255, 255, 255); m_nBmpID = 0; m_pImg = NULL; }
	~CAmdEdt_ImageCtrl() {}
	void SetImgID(UINT uImgID) { m_nBmpID = uImgID; }
	void SetBkClr(COLORREF clr) { m_clrBK = clr; }

protected:
	afx_msg void OnPaint();
	DECLARE_MESSAGE_MAP()
private:
	UINT m_nBmpID;
	IPDF_DIBitmap* m_pImg;
	COLORREF m_clrBK;
};



class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg() noexcept;
	~CAboutDlg();


	
	
	
	enum { IDD = IDD_ABOUTBOX };
	
	void LoadStcFont();
	
	
public:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	

	

	IPDF_DIBitmap* m_pBmpBanner;
	IPDF_DIBitmap* m_pBmpLogo;
	HBRUSH m_hBgBrush;







	CRect m_rcClose;
	CRect m_rcLeftBorder;
	CRect m_rcRightBorder;
	CRect m_rcBottomBorder;
	CRect m_rcIcon;
	BOOL m_bInClose;
	

	CFont m_fontItemTitle;
	CFont m_fontItemVer;
	CRgn m_Rgn;
	CMaskWnd* m_pMaskWnd;
protected:
	
	virtual BOOL OnInitDialog();

	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnBnClickedVisitURL();
	
	
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
};
