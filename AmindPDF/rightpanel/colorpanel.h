#pragma once
#include "../Resource.h"

class CAmdEdt_ColorPanel : public CDialogEx
{
	
public:
	CAmdEdt_ColorPanel(CWnd* pParent, const CRect& rcPos, BOOL bTransparentVisible);
	virtual ~CAmdEdt_ColorPanel();

public:
	
		
	enum { IDD = IDD_COLORPANEL};
	




	
	
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual void OnOK();
	virtual void OnCancel();
	virtual BOOL DestroyWindow();
	virtual BOOL OnInitDialog();
	virtual	BOOL PreTranslateMessage(MSG* pMsg);
	

	COLORREF	m_color;
	BOOL		m_bTransparent;
	CWnd* m_pCancelModeWnd;
	
protected:
	CRect           GetColorRect(DWORD dwItem);
	CRect           GetSelectedRect(DWORD dwItem);
	COLORREF        GetColor(DWORD dwItem);

	void            HLSToRGB(float hue, float luminance, float saturation, COLORREF& rgb);

	BOOL         m_bTransparentVisible;
	CFont           m_cFont;
	LONG            m_iFontHeight;
	DWORD        m_dwCurrentSel;
	HWND			m_hParent;
	
	CRect			m_rcPosition;

	
	
	afx_msg void OnPaint();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	
	DECLARE_MESSAGE_MAP()
};