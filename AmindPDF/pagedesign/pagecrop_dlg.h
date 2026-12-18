#pragma once

#include "../AmdEdt_Widgets.h"
#include "pagecrop_preview.h"
#include "../resource.h"
#include "../dlg_widgets.h"
#include "../AmdEdtLoginDlg.h"

class CCropPageDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CCropPageDlg)

public:
	CCropPageDlg(IPDF_Document* pPDFDoc, IPDF_Page* pPage, CWnd* pParent = nullptr);   
	virtual ~CCropPageDlg();
	
	
	enum { IDD = IDD_PAGESETUP };
	CUIntArray m_arrPages;
	CAmdEdt_CropPrevView m_wndPrevView;
	void UpdateMargins(float top, float bottom, float left, float right);
	void NotifyPrevViewMargins();
	void GetSubsetPages(CUIntArray& arrPages);

	
	int m_nTab;                 
	CRect m_rcTabCrop;
	CRect m_rcTabSplit;
	int m_nTabHover;
	BOOL m_bTabTracking;
	void CalcTabRects();
	void SetPrimaryButtonText();
	void SwitchTab(int nTab);

	
	CAmdEdt_RadioBtn  m_rbCur, m_rbAll;
	CAmdEdt_RadioBtn  m_rbRows, m_rbCols, m_rbGrid;
	CAmdEdt_CheckBtn  m_chkKeep;
	CAmdEdt_ComboBox  m_cmbRows, m_cmbCols, m_cmbGr, m_cmbGc;
	CAmdEdt_ImgBtn    m_btnSplitReset, m_btnPrevPage, m_btnNextPage;
	IPDF_Page*        m_pSplitPageObj;
	int               m_nSplitPage;
	int               m_nSplitMode;   
	int               m_nSplitFirstPage;  
	void CreateSplitControls();
	void LoadSplitPage();
	void ApplySplitMode();
	void UpdateSplitLabels();
	BOOL DoSplit();
public:
	BOOL m_bDidSplit;          
	void OnSplitChanged();   
public:

	
	float m_Left;
	float m_Right;
	float m_Top;
	float m_Bottom;
	
	void SetPageIndex(int iPage) {
		m_iPage = iPage;
	}
protected:
	BOOL m_bInitdone;
	IPDF_Document* m_pPDFDoc;
	IPDF_Page* m_pPage;
	int m_iPage;
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> m_lsIcons;
	CAmdEdt_ImgBtn m_btnReset;
	





	CAmdEdt_Edit m_edtTopMargin;
	CAmdEdt_ImgBtn m_btnTopUp;
	CAmdEdt_ImgBtn m_btnTopDown;
	CAmdEdt_Edit m_edtBottomMargin;
	CAmdEdt_ImgBtn m_btnBottomUp;
	CAmdEdt_ImgBtn m_btnBottomDown;
	CAmdEdt_Edit m_edtLeftMargin;
	CAmdEdt_ImgBtn m_btnLeftUp;
	CAmdEdt_ImgBtn m_btnLeftDown;
	CAmdEdt_Edit m_edtRightMargin;
	CAmdEdt_ImgBtn m_btnRightUp;
	CAmdEdt_ImgBtn m_btnRightDown;

	CAmdEdt_ComboBox m_cmbUnits;
	CAmdEdt_ComboBox m_cmbPageRange;
	CAmdEdt_ComboBox m_cmbSubset;

	CAmdEdt_Edit m_edtCustomRange;

	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;

	UINT m_nUnit;
	UINT m_nSubset;

	HBRUSH m_hBgBrush;

	
	int m_nTitleHeight;
	int m_nFrameWidth;
	BOOL m_bNCHovering;
	BOOL m_bNCTracking;
	BOOL m_bNcLBtnDown;
	CRgn m_Rgn;
	BOOL m_bHoverCloseBtn;
	CRect m_rcCloseBtn;
	CFont m_fontTitleBar;
	CFont m_fontBtn;
protected:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	virtual void OnCancel();

	void DrawSpinBound(CDC* pDC, CAmdEdt_Edit& edt, CAmdEdt_ImgBtn& btn);

	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg void OnBnClickedSplitMode();
	afx_msg void OnBnClickedSplitReset();
	afx_msg void OnBnClickedSplitPage();
	afx_msg void OnBnClickedSplitNav();
	afx_msg void OnDestroy();
	afx_msg LRESULT OnSelchangeCombo(WPARAM wParam, LPARAM lParam);
	afx_msg void OnBnClickedBtnTopUp();
	afx_msg void OnBnClickedBtnTopDwon();
	afx_msg void OnBnClickedBtnLeftUp();
	afx_msg void OnBnClickedBtnLeftDwon();
	afx_msg void OnBnClickedBtnBottomUp();
	afx_msg void OnBnClickedBtnBottomDwon();
	afx_msg void OnBnClickedBtnRightUp();
	afx_msg void OnBnClickedBtnRightDwon();
	
	afx_msg void OnEditChange_PosTop();
	afx_msg void OnDeltaposMarginTop(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEditChange_PosBottom();
	afx_msg void OnDeltaposMarginBottom(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEditChange_PosLeft();
	afx_msg void OnDeltaposMarginLeft(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEditChange_PosRight();
	afx_msg void OnDeltaposMarginRight(NMHDR* pNMHDR, LRESULT* pResult);
	
	afx_msg void OnSelchangeUnit();
	afx_msg void OnSelchangeSubset();
	afx_msg void OnSelchangePageRange();
	afx_msg void OnReset();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	
	DECLARE_MESSAGE_MAP()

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
};
