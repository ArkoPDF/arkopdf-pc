#pragma once
#include "../Resource.h"
#include "../AmdEdtLoginDlg.h"

#include "../dlg_widgets.h"
class IPDF_DIBitmap;
class CSignItem : public CButton
{
public:
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0; }
	
public:
	CSignItem();
	~CSignItem();

	void SetCheck(BOOL bCheck);
	BOOL IsChecked() { return m_bCheck; }
	void SetSignerPDF(const CString& csSign);
	CString GetSignerPDF() { return m_csSignerPDF; }
public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	

	virtual void PreSubclassWindow();

	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);

	DECLARE_MESSAGE_MAP()
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
protected:
	void LoadBmp(const CString& csImg, int width, int height);

	UINT m_uStatus;
	BOOL m_bCheck;
	IPDF_DIBitmap* m_pSignBmp;
	CString m_csSignerPDF;
};


class CSignPane : public CDialogEx
{
public:
	CSignPane(CWnd* pParent);
	virtual ~CSignPane();



	void SetBtnCmdID(UINT uID) { m_uToolBtnID = uID; }

public:
	
		
	enum { IDD = IDD_Sign_PANE};
	

	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual void OnOK();
	virtual void OnCancel();
	virtual BOOL DestroyWindow();
	virtual BOOL OnInitDialog();

protected:

	BOOL PtInBtns(const CPoint& point);
	BOOL PtInMainTools(const CPoint& point);
	int LoadLocalSignerPDFs();

	CFont m_fontClrTitle;
	CSignItem m_btn1;
	CSignItem m_btn2;
	CSignItem m_btn3;
	CSignItem m_btn4;
	CSignItem m_btn5;
	CAmdEdt_LoginButton m_btnCreate;
	UINT m_uToolBtnID;
	BOOL m_bMouseEnter;
	CRect m_rcNote;	
	int m_nSignerPDF;
	CRect m_rcItemBase;	
	CRect m_rcCreateBase;	
	int m_nItemGap;		
	int m_nNoteH;		
	void RelayoutSigns();
	IPDF_DIBitmap* m_pNoSignerBmp;
	CWnd* m_pParentWnd;
	
	
	afx_msg void OnPaint();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);

	afx_msg void OnBnClickedBtnItem1();
	afx_msg void OnBnClickedBtnItem2();
	afx_msg void OnBnClickedBtnItem3();
	afx_msg void OnBnClickedBtnItem4();
	afx_msg void OnBnClickedBtnItem5();
	afx_msg void OnBnClickedButtonCreate();
	afx_msg void OnCancelMode();
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	
	DECLARE_MESSAGE_MAP()

	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};

	UINT m_uStatus;
};

class CAmdEdt_PlaceSignTool;
class CPlaceSignContextPane : public CDialogEx
{
	
public:
	CPlaceSignContextPane(CWnd* pParent);
	virtual ~CPlaceSignContextPane();



	void SetSignObj(IPDF_PageObject* pObj, iAmdEdt_PageView* pPageView)
	{
		m_pSignObj = pObj; m_pPageView = pPageView;
	}
	void SetSignTool(CAmdEdt_PlaceSignTool* pTool) { m_pPlaceSignTool = pTool; }
public:
	
		
	enum { IDD = IDD_PLACESIGN_CONTEXT_PANE };
	




	
	
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL DestroyWindow();
	virtual BOOL OnInitDialog();
	virtual	BOOL PreTranslateMessage(MSG* pMsg);

	

	
protected:
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> m_lsIcons;
	BOOL PtInBtns(const CPoint& point);
	CToolTipCtrl m_TipCtrl;
	CBitmap* m_pBackGround;
	CFont m_fontClrTitle;
	CAmdEdt_ImgBtn m_btnCopy;
	CAmdEdt_ImgBtn m_btnDel;

	IPDF_PageObject* m_pSignObj;
	iAmdEdt_PageView* m_pPageView;
	CAmdEdt_PlaceSignTool* m_pPlaceSignTool;
	
	
	afx_msg void OnPaint();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);

	afx_msg void OnBnClickedBtnCopy();
	afx_msg void OnBnClickedBtnDelete();


	afx_msg void OnCancelMode();
	
	DECLARE_MESSAGE_MAP()

public:
	
	
};