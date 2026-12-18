#pragma once

#include "../AmdEdt_Widgets.h"
#include "bates_preview.h"
#include "../resource.h"
#include "../dlg_widgets.h"

class CBatesDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CBatesDlg)

public:
	CBatesDlg(IPDF_PageDesigner* pDesigner, int iPage,  CWnd* pParent = nullptr);   
	virtual ~CBatesDlg();

	

	enum { IDD = IDD_BATES};
	CUIntArray m_arrPages;
	CToolTipCtrl m_TipCtrl;
	void SetDefault();
	BOOL IsUpdate() { return m_bUpdate; }
	CString m_csTitle;
public:
	virtual INT_PTR DoModal();
protected:
	float m_dScaleX;
	float m_dScaleY;
	int m_nScrollPos = 0;
	void UpdateScrollBar();
	void ScrollContent(int nDelta);


	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> m_lsTemplIcons;
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> m_lsLayoutIcons;
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> m_lsMarginIcons;
	IPDF_PageDesigner* m_pDesigner;
	int m_iCurPage;
	IPDF_Page* m_pCurPage;
	UINT m_nSubset;
	BOOL					m_bUpdate;
	BOOL					m_bInitdone;
	int m_iStartPage;
	COLORREF m_clrText;
	CRect m_rcCloseBtn;
	BOOL m_bHoverCloseBtn;
	
	int m_nTitleHeight;
	int m_nFrameWidth;
	BOOL m_bNCHovering;
	BOOL m_bNCTracking;
	BOOL m_bNcLBtnDown;
	CRgn m_Rgn;
	CAmdEdt_BatesPrevView m_PreView;

	int m_iStart;
	int m_iEnd;
	BOOL m_bEven;
	BOOL m_bOdd;

	int m_nUnit;
	CString m_csBates;
	HBRUSH m_hBgBrush;

	CFont m_fontItemTitle;
	CFont m_fontTitleBar;
	CFont m_fontBgTitle;

	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;
	CAmdEdt_ImgBtn m_btnTL;
	CAmdEdt_ImgBtn m_btnTC;
	CAmdEdt_ImgBtn m_btnTR;
	CAmdEdt_ImgBtn m_btnBL;
	CAmdEdt_ImgBtn m_btnBC;
	CAmdEdt_ImgBtn m_btnBR;
	
	CPDE_ColorButton m_btnSelColor;

	CAmdEdt_ComboBox m_cmbFont;
	CAmdEdt_ComboBox m_cmbFontSize;

	CAmdEdt_ComboBox m_cmbTempl;
	CAmdEdt_ComboBox m_cmbUnits;


	CAmdEdt_Slider m_ctlOpacity;



	CAmdEdt_ImgBtn m_btnTopImg;
	CAmdEdt_ImgBtn m_btnBottomImg;
	CAmdEdt_ImgBtn m_btnLeftImg;
	CAmdEdt_ImgBtn m_btnRightImg;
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

	CAmdEdt_Edit m_edtPrefix;
	CAmdEdt_Edit m_edtSuffix;
	CAmdEdt_Edit m_edtStartAt;
	CAmdEdt_Edit m_edtPreview;




	CAmdEdt_ImgBtn m_btnDelTempl;
	CAmdEdt_ImgBtn m_btnAddTempl;
	CAmdEdt_ImgBtn m_btnMutipl;

	CAmdEdt_ImgBtn m_btnPageRange;
	CAmdEdt_EditEx* m_pEdtOpacity;
	CAmdEdt_EditEx* ReplaceEdit(UINT uID, BOOL bUpDownBtns);
	CAmdEdt_SelectPagePane* m_pSelPagePane;

	int m_nIncreamentMode;

	BOOL m_bHeaderLeft;
	BOOL m_bHeaderCenter;
	BOOL m_bHeaderRight;
	BOOL m_bFooterLeft;
	BOOL m_bFooterCenter;
	BOOL m_bFooterRight;
	void DrawSpinBound(CDC* pDC, CAmdEdt_Edit& edt, CAmdEdt_ImgBtn& btn);
	void InitUIBatesInfo();
	void SetFont(BOOL bDefualt = FALSE);
	void InitFonts();
	void InitFontSize();
	void InitUI();
	void InitUIData();
	void SetBatesToDesigner();
	CString GetBatesFormatString();
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	virtual void OnCancel();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg LRESULT OnSelchangeCombo(WPARAM wParam, LPARAM lParam);
	afx_msg void OnDestroy();
	afx_msg void OnSelChangeSetting();
	afx_msg void OnDeleteSet();
	afx_msg void OnSaveSet();
	afx_msg void OnBtnMultiple();

	afx_msg void OnSelChangeFont();
	afx_msg void OnSelChangeFontSize();
	afx_msg void OnEditChange_FontSize();
	afx_msg void OnDeltaposFontSize(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnBtnColor();
	afx_msg void OnBtnBold();
	afx_msg void OnBtnItalic();
	
	afx_msg void OnReleasedcaptureSdOpacity(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnChangeEditOpacity();
	

	afx_msg void OnEditChange_Prefix();
	afx_msg void OnEditChange_StartAt();
	afx_msg void OnEditChange_Suffix();

	
	afx_msg void OnCheckHL();
	afx_msg void OnCheckHC();
	afx_msg void OnCheckHR();
	afx_msg void OnCheckFL();
	afx_msg void OnCheckFC();
	afx_msg void OnCheckFR();
	afx_msg void OnEditChange_PosTop();
	afx_msg void OnDeltaposPosTop(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEditChange_PosBottom();
	afx_msg void OnDeltaposPosBottom(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEditChange_PosLeft();
	afx_msg void OnDeltaposPosLeft(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEditChange_PosRight();
	afx_msg void OnDeltaposPosRight(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelChangeUnit();
	afx_msg void OnBtnPageRange();
	afx_msg void OnPageChanged();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnPaint();


	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);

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
public:
	afx_msg void OnBnClickedBtnTopUp();
	afx_msg void OnBnClickedBtnTopDwon();
	afx_msg void OnBnClickedBtnLeftUp();
	afx_msg void OnBnClickedBtnLeftDwon();
	afx_msg void OnBnClickedBtnBottomUp();
	afx_msg void OnBnClickedBtnBottomDwon();
	afx_msg void OnBnClickedBtnRightUp();
	afx_msg void OnBnClickedBtnRightDwon();
	afx_msg void OnBnClickedBtnTopleft();
	afx_msg void OnBnClickedBtnTopcenter();
	afx_msg void OnBnClickedBtnTopright();
	afx_msg void OnBnClickedBtnBottomleft();
	afx_msg void OnBnClickedBtnBottomcenter();
	afx_msg void OnBnClickedBtnBottomright();
};