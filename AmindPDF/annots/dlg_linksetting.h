#pragma once

#include "../resource.h"
#include "../AmdEdt_Widgets.h"
#include "../dlg_widgets.h"
#include "../AmdEdtLoginDlg.h"

#define ACT_TYPE_NONE 0
#define ACT_TYPE_GOTOPAGEVIEW 1
#define ACT_TYPE_URL 2
#define ACT_TYPE_FILE 3

#define LINK_BORDER_SOLID	1
#define LINK_BORDER_DASHED	2
#define LINK_BORDER_UNDERLINE	3

#define LINK_HILIGHT_NONE		0
#define LINK_HILIGHT_ARABIC		1
#define LINK_HILIGHT_OUTLINE	2
#define LINK_HILIGHT_INSET		3

class CAmdEdt_LinkSettingDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAmdEdt_LinkSettingDlg)

public:
	CAmdEdt_LinkSettingDlg(CWnd* pParent = nullptr);   
	virtual ~CAmdEdt_LinkSettingDlg();

	
	
	
	enum { IDD = IDD_INSERTLINK };
	
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    

	
public:
	
	
	
	CString m_csFile;
	CStringA m_csURL;
	int m_nActType;
	int m_nThickness;
	int m_nBorderType;
	int m_nHiglihtType;
	UINT m_clrBorder;
	BOOL m_bVisibleRect;
	BOOL m_bTransparent;

	CString m_csBtnOK;

	virtual BOOL OnInitDialog();

	afx_msg LRESULT OnSelchangeCombo(WPARAM wParam, LPARAM lParam);
	afx_msg void OnBnClickedButtonNext();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
	afx_msg void OnBnClickedRadioGotopageview();
	afx_msg void OnBnClickedRadioUrl();
	afx_msg void OnBnClickedRadioFile();
	afx_msg void OnBnClickedButtonBrows();
	afx_msg void OnBnClickedCheck1();
	afx_msg void OnBnClickedButtonColor();
	afx_msg void OnSelChangeBoder();
	afx_msg void OnSelChangeThickness();
	afx_msg void OnSelChangeHilight();

	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();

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
	DECLARE_MESSAGE_MAP()
protected:
	HBRUSH m_hBgBrush;
	
	int m_nTitleHeight;
	int m_nFrameWidth;
	BOOL m_bNCHovering;
	BOOL m_bNCTracking;
	BOOL m_bNcLBtnDown;
	
	BOOL m_bHoverCloseBtn;
	CRect m_rcCloseBtn;

	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;
	CAmdEdt_RadioBtn m_rdoGotoView;
	CAmdEdt_RadioBtn m_rdoOpenWebPage;
	CAmdEdt_RadioBtn m_rdoOpenFile;
	CAmdEdt_CheckBtn m_chkVisibleRect;
	CAmdEdt_Edit m_edtURL;
	CAmdEdt_Edit m_edtFile;
	CAmdEdt_ImgBtn m_btnBrowse;
	IPDF_DIBitmap* m_pBmpBrows;
	CPDE_ColorButton m_btnClr;
	CAmdEdt_ComboBox m_cmbBorder;
	CAmdEdt_ComboBox m_cmbThickness;
	CAmdEdt_ComboBox m_cmbHilight;
};