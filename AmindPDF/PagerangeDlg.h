#pragma once

#include "dlg_widgets.h"


class CPagerangeDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CPagerangeDlg)

public:
	CPagerangeDlg(CWnd* pParent = nullptr);   
	virtual ~CPagerangeDlg();
	void DrawBackground(CDC* pCmpDC, CDC* pDC, const CRect& rcDest, int xSrc, int ySrc);
	void BuildBackground();


	enum { IDD = IDD_PAGERANGE };

	CRect m_rcShow;
	BOOL m_bShowAtTop;
	void SetPageCount(int nPages);
	void GetPageRange(int* iStart, int* iEnd, BOOL* bOdd, BOOL* bEven);
	void SetPageRange(int iStart, int iEnd, BOOL bOdd, BOOL bEven);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual void OnOK();
	virtual void OnCancel();
	void DrawSpinBound(CDC* pDC, CAmdEdt_Edit& edt, CAmdEdt_ImgBtn& btn);
	afx_msg void OnPaint();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	
	enum {
		SS_ALL,
		SS_EVEN,
		SS_ODD
	};

private:
	BOOL SendPRMsgToParent(void);
	BOOL	IsValidPageRange(void);
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> m_lsUpDownIcons;
protected:
	
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();
	void UpdatePageRangeUIData(void);
	void EnableAllPages(BOOL bAll = FALSE);
	void OnSelChangePageRange();
	afx_msg LRESULT OnSelchangeCombo(WPARAM wParam, LPARAM lParam);
	afx_msg void OnCmAllpages();
	afx_msg void OnCmPagesselect();
	afx_msg void OnSelchangeCmCbSubset();
	afx_msg void OnDeltaposCmSpFrom(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposCmSpTo(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnKillfocusCmEtFrom();
	afx_msg void OnKillfocusCmEtTo();
	afx_msg void OnChangeCmEtFrom();
	afx_msg void OnBnClickedBtnFromUp();
	afx_msg void OnBnClickedBtnFromDwon();
	afx_msg void OnBnClickedBtnToUp();
	afx_msg void OnBnClickedBtnToDwon();
	DECLARE_MESSAGE_MAP()
private:
	
public:
	CBitmap* m_pBackGround;
	HBRUSH m_hBgBrush;
	CAmdEdt_ComboBox m_cmbRange;
	CAmdEdt_ComboBox m_cmbOddEven;
	CAmdEdt_Edit m_edtFrom;
	CAmdEdt_Edit m_edtTo;
	CAmdEdt_ImgBtn m_btnFromUp;
	CAmdEdt_ImgBtn m_btnFromDown;
	CAmdEdt_ImgBtn m_btnToUp;
	CAmdEdt_ImgBtn m_btnToDown;
	
	BOOL			m_bAllPages;
	UINT			m_uSubSet;
	int 			m_uPageCount;
	int				m_nFrom;
	int				m_nTo;

	
	BOOL			m_bCancelPages;
	int				m_nCancelFrom;
	int				m_nCancelTo;
	UINT			m_uCancelSet;

public:
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
};
