#pragma once
#include "resource.h"
#include"dlg_widgets.h"
#include "AmdEdtLoginDlg.h"
#include "AmdEdt_Widgets.h"
class CWatermarkPositionDlg;

struct _HF_Margins {
	float left;
	float right;
	float top;
	float bottom;
};
class CWatermarkPreview : public CWnd {
public:
	CWatermarkPreview(IPDF_PageDesigner* pDesigner);
	~CWatermarkPreview();
	void SetCurPageView(int iPage);
	int GetCurPageView() { return m_iCurPage; }
	void UpdateView(BOOL bUpdateArts = TRUE);
	BOOL IsSelPage();
	BOOL m_bUpdate;
	BOOL m_bRemoveLast;
	BOOL m_bDoNothing;
	static BOOL RegisterPreview();
	static void UnregisterPreview();

	void SetTopMargin(float left, float right, float top);
	void SetBottomMargin(float left, float right, float bottom);
protected:
	void DrawMarginLines(CDC* pDC, IPDF_Page* pPage, IPDF_Matrix* pUser2Device, CRect rcPage);
	virtual void PreSubclassWindow();
	
	afx_msg void OnPaint();
	afx_msg void OnDestroy();
	
	DECLARE_MESSAGE_MAP()
protected:
	IPDF_PageDesigner* m_pDesigner;
	int m_iCurPage;
	IPDF_Page* m_pCurPage;

	int m_nArtType;

	_HF_Margins* m_pTopMargins;
	_HF_Margins* m_pBottomMargins;
	int m_nPreViewOffsetX;
	int m_nPreViewOffsetY;
};

inline static BOOL _EqualF(FLOAT f1, FLOAT f2)
{
	FLOAT fSum = f1 - f2;

	return fSum >= -0.0001f
		&& fSum <= 0.0001f;
}



float gUIUnit2DocUnit(float fValue, float fUserUnit, UINT nUnit);
float gDocUnit2UIUnit(float fValue, float fUserUnit, UINT nUnit);


class CAmdEdt_EditEx;
class IPDF_PageDesigner;
class CwatermarksettinDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CwatermarksettinDlg)

public:
	CwatermarksettinDlg(IPDF_PageDesigner* pDesigner, BOOL bUpdate, CWnd* pParent = nullptr);   
	virtual ~CwatermarksettinDlg();
	void SetPageDesigner(IPDF_PageDesigner* pDesigner) { m_pDesigner = pDesigner; }
	CString m_csTitle;


	enum { IDD = IDD_WATERMARK2 };





	CToolTipCtrl m_TipCtrl;
	int			m_iCurPreView;
	CString m_csBM;
	HBRUSH m_hBgBrush;

	CFont m_fontItemTitle;
	CFont m_fontTitleBar;
	CFont m_fontBgTitle;
	COLORREF m_clrText;
	CRect m_rcCloseBtn;
	BOOL m_bHoverCloseBtn;
	
	int m_nTitleHeight;
	int m_nFrameWidth;
	BOOL m_bNCHovering;
	BOOL m_bNCTracking;
	BOOL m_bNcLBtnDown;
	CRgn m_Rgn;
	IPDF_DIBitmap* m_pPageBmp;

	BOOL IsUpdateWM() { return m_bUpdate; }
public:
	virtual INT_PTR DoModal();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	void InitFontSize();
	void InitFonts();
	void SetFont();
	IPDF_PageDesigner* m_pDesigner;
	int m_nPDFSoucePages;

	CWatermarkPreview m_Preview;
protected:
	float m_dScaleX;
	float m_dScaleY;
	int m_nScrollPos = 0;
	void UpdateScrollBar();
	void ScrollContent(int nDelta);
	
	
	void OnInitUIData(void);


	
	
	void GetImgSelBound(CRect& rcBound);
	virtual BOOL OnInitDialog();
	void ShowSourceArea(int iSource);
	void LoadDemoPDFView();
	void InvalidateDemoView();
	void DrawDemoView(CDC* pDC);
	void DrawSpinBound(CDC* pDC, CAmdEdt_Edit& edt, CAmdEdt_ImgBtn& btn);
	afx_msg LRESULT OnSelchangeCombo(WPARAM wParam, LPARAM lParam);



	afx_msg void OnWmBtLocationTop();
	afx_msg void OnWmBtLocationBehind();

	afx_msg void OnReleasedcaptureWmSdOpacity(NMHDR* pNMHDR, LRESULT* pResult);

	afx_msg void OnChangeWmText();
	afx_msg void OnWmTextcolor();
	afx_msg void OnWmOpenfile(BOOL bSelPDF);
	afx_msg void OnEditChange_SourcePageNo();
	afx_msg void OnSelchangeWmCbFontname();
	afx_msg void OnSelchangeWmCbFontsize();

	afx_msg LRESULT OnPositionChanged(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnPageRangeChanged(WPARAM wParam, LPARAM lParam);
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnCok();
	afx_msg void OnChangeWmEtRotation();
	afx_msg void OnEditchangeWmCbFontsize();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnWmAppearance();
	afx_msg void OnWMShowPreview();
	afx_msg void OnSelChangeSetting();
	afx_msg void OnDeleteWMSet();
	afx_msg void OnSaveWMSet();
	afx_msg void OnBtnMultiple();
	afx_msg void OnWMPageRange();
	afx_msg void OnClose();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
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

private:
	void CheckRotation(UINT nid);
	void OnInitUI(void);
	BOOL _IsLastLeftTabOrder(void);
	void	_aPuckerDialog(BOOL bPucker);
	void    SetDefault();
public:



private:
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> m_lsWMIcons;
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> m_lsTemplIcons;
	BOOL					m_bUpdate;
	BOOL					m_bInitdone;
	int						m_iCountPage;
	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;
	CAmdEdt_MulTabBtn	m_btnText;
	CAmdEdt_MulTabBtn	m_btnImg;
	CAmdEdt_MulTabBtn	m_btnPDF;

	CPDE_ColorButton m_btnSelColor;

	CAmdEdt_ImgBtn m_btnSelImg;
	CAmdEdt_ImgBtn m_btnSelPDF;
	CAmdEdt_Edit m_edtText;

	CAmdEdt_ComboBox m_cmbFont;
	CAmdEdt_ComboBox m_cmbFontSize;
	CAmdEdt_ComboBox m_cmbRotation;

	CAmdEdt_ComboBox m_cmbTempl;
	
	CAmdEdt_ComboBox m_cmbUnits;
	CAmdEdt_ComboBox m_cmbAlignH;
	CAmdEdt_ComboBox m_cmbAlignV;

	CAmdEdt_Slider m_ctlScale;
	CAmdEdt_Slider m_ctlOpacity;


	CAmdEdt_ImgBtn m_btnDelTempl;
	CAmdEdt_ImgBtn m_btnAddTempl;
	CAmdEdt_ImgBtn m_btnMutipl;
	CAmdEdt_ImgBtn m_btnPageRange;

	CAmdEdt_Edit m_edtImg;
	CAmdEdt_Edit m_edtPDF;
	CAmdEdt_Edit m_edtPageIndex;
	CAmdEdt_SelectPagePane* m_pSelPagePane;

	CAmdEdt_MulTabBtn	m_btnFrontView;
	CAmdEdt_MulTabBtn	m_btnBackView;

	CAmdEdt_EditEx* m_pEdtRotate;
	CAmdEdt_EditEx* m_pEdtOpacity;
	CAmdEdt_EditEx* m_pEdtScale;
	CAmdEdt_EditEx* m_pEdtAlignH;
	CAmdEdt_EditEx* m_pEdtAlignV;
	CAmdEdt_EditEx* ReplaceEdit(UINT uID, BOOL bUpDownBtns);
	


public:
	afx_msg void OnDestroy();
	afx_msg void OnBnClickedBtnText();
	afx_msg void OnBnClickedBtnImage();
	afx_msg void OnBnClickedBtnPdf();
	afx_msg void OnBnClickedBtnSelImg();
	afx_msg void OnBnClickedBtnSelPdf();
	afx_msg void OnReleasedcaptureSdOpacity(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnReleasedcaptureSdScale(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnPaint();
	afx_msg void OnPageChanged();
	afx_msg void OnChangeEditRotate();
	afx_msg void OnChangeEditScale();
	afx_msg void OnChangeEditOpacity();
	afx_msg void OnChangeEditAlignH();
	afx_msg void OnChangeEditAlignV();




	afx_msg void OnEnChangeEtHorizontal();
	afx_msg void OnEnChangeEtVeritical();




	afx_msg void OnEnSetfocusWmText();
};


