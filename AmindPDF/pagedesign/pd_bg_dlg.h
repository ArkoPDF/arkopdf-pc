#pragma once
#include "pd_bg_preview.h"
#include "../AmdEdt_Widgets.h"
#include "../AmdEdtLoginDlg.h"
#include "../dlg_widgets.h"
#include "../resource.h"

class CBackgroundDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CBackgroundDlg)

public:
	CBackgroundDlg(IPDF_PageDesigner* pDesigner, int iPage, BOOL bUpdate, CWnd* pParent = nullptr);   
	virtual ~CBackgroundDlg();
	CToolTipCtrl m_TipCtrl;
	CString m_csTitle;
	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;
	CAmdEdt_MulTabBtn	m_btnColor;
	CAmdEdt_MulTabBtn	m_btnImg;
	CAmdEdt_MulTabBtn	m_btnPDF;
	CAmdEdt_ImgBtn m_btnSelColor;
	CAmdEdt_ImgBtn m_btnSelImg;
	CAmdEdt_ImgBtn m_btnSelPDF;
















	CAmdEdt_ComboBox m_cmbRotation;
	CAmdEdt_ComboBox m_cmbTempl;

	CAmdEdt_ImgBtn m_btnDelTempl;
	CAmdEdt_ImgBtn m_btnAddTempl;
	CAmdEdt_ImgBtn m_btnMutipl;
	CAmdEdt_ImgBtn m_btnApperance;
	CAmdEdt_ImgBtn m_btnPageRange;

	CAmdEdt_Edit m_edtImg;
	CAmdEdt_Edit m_edtPDF;
	CAmdEdt_Edit m_edtPageIndex;

	CAmdEdt_SelectPagePane* m_pSelPagePane;

	CAmdEdt_Slider m_ctlScale;
	CAmdEdt_Slider m_ctlOpacity;


	
	
	
	enum { IDD = IDD_BACKGROUND};
	CUIntArray m_arrPages;
	CAmdEdt_BackgroundPrevView m_Preview;
	void SetDefault();
	BOOL IsUpdate() { return m_bUpdate; }
public:
	virtual INT_PTR DoModal();
protected:
	float m_dScaleX= 1.f;
	float m_dScaleY = 1.f;
	int m_nScrollPos = 0;
	void UpdateScrollBar();
	void ScrollContent(int nDelta);

	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> m_lsWMIcons;
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> m_lsTemplIcons;

	IPDF_PageDesigner* m_pDesigner;
	int m_iCurPage;
	IPDF_Page* m_pCurPage;
	UINT m_nSubset;
	int m_nPDFSoucePages;

	BOOL					m_bUpdate;
	BOOL					m_bInitdone;
	COLORREF m_Color;
	
	HBRUSH m_hBgBrush;

	CFont m_fontItemTitle;
	CFont m_fontTitleBar;
	CFont m_fontBgTitle;
	CString m_csBg;
	
	CRect m_rcCloseBtn;
	BOOL m_bHoverCloseBtn;
	
	int m_nTitleHeight;
	int m_nFrameWidth;
	BOOL m_bNCHovering;
	BOOL m_bNCTracking;
	BOOL m_bNcLBtnDown;
	CRgn m_Rgn;
	IPDF_DIBitmap* m_pPageBmp;

	CAmdEdt_EditEx* m_pEdtRotate;
	CAmdEdt_EditEx* m_pEdtOpacity;
	CAmdEdt_EditEx* m_pEdtScale;
	CAmdEdt_EditEx* ReplaceEdit(UINT uID, BOOL bUpDownBtns);
protected:
	void InitUI();
	void InitUIData();
	void ShowSourceArea(int iSource);
	void GetImgSelBound(CRect& rcBound);
	void DrawDemoView(CDC* pDC);
	void InvalidateDemoView();
	void LoadDemoPDFView();
	void EnableSourcePage(BOOL bEnable);
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	void GotoPage();
	virtual void OnOK();
	virtual void OnCancel();

	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);

	afx_msg void OnPageChanged();
	afx_msg void OnDestroy();
	afx_msg void OnSelChangeSetting();
	afx_msg void OnDeleteSet();
	afx_msg void OnSaveSet();
	afx_msg void OnBtnMultiple();

	afx_msg void OnBtnColor();
	afx_msg void OnBtnBrowse(BOOL bSelPDF);
	afx_msg void OnEditChange_SourcePageNo();
	afx_msg void OnDeltaposSourcePageNo(NMHDR* pNMHDR, LRESULT* pResult);
	
	afx_msg void OnEditChange_Opacity();
	afx_msg void OnReleasedcaptureSdOpacity(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnReleasedcaptureSdScale(NMHDR* pNMHDR, LRESULT* pResult);

	afx_msg void OnChangeEditRotate();
	afx_msg void OnChangeEditScale();
	afx_msg void OnChangeEditOpacity();

	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	
	afx_msg LRESULT OnSelchangeCombo(WPARAM wParam, LPARAM lParam);
	
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedBtnColor();
	afx_msg void OnBnClickedBtnImage();
	afx_msg void OnBnClickedBtnPdf();
	afx_msg void OnBnClickedBtnSelcolor2();
	afx_msg void OnBnClickedPrtBtnPagerang();
	afx_msg void OnBnClickedBtnSelImg();
	afx_msg void OnBnClickedBtnSelPdf();
	afx_msg void OnPaint();
	afx_msg void OnTimer(UINT_PTR nIDEvent);

	protected:
		afx_msg void OnNcPaint();
		afx_msg void OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp);
		afx_msg LRESULT OnNcHitTest(CPoint point);
		afx_msg BOOL OnNcActivate(BOOL bActive);
		afx_msg void OnNcLButtonDblClk(UINT nHitTest, CPoint point);
		afx_msg void OnNcLButtonDown(UINT nHitTest, CPoint point);
		afx_msg void OnNcLButtonUp(UINT nHitTest, CPoint point);
		afx_msg void OnNcRButtonUp(UINT nHitTest, CPoint point);
		afx_msg void OnNcRButtonDown(UINT nHitTest, CPoint point);
		afx_msg void OnNcMouseMove(UINT nHitTest, CPoint point);
		afx_msg void OnNcMouseHover(UINT nFlags, CPoint point);
		afx_msg void OnNcMouseLeave();
		afx_msg BOOL OnNcCreate(LPCREATESTRUCT lpCreateStruct);
		afx_msg void OnSize(UINT nType, int cx, int cy);

		virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
		void InitTitleBar();
		virtual BOOL PreTranslateMessage(MSG* pMsg);
};