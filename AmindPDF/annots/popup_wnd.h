#pragma once
#include <afxcmn.h>
#include "../AmdEdtLoginDlg.h"
#include "../resource.h"
#include "../widgets/roundtipwnd.h"
class CAmdEdt_AnnotPopupWnd;
class CAmdEdt_PoupRope;
class iAmdEdt_PageView;

class CSelBgBar;

#define POPUP_NOTE_MINWIDTH 50
#define POPUP_NOTE_MINHEIGHT 50

#define POPUP_FONTSIZE_LARGE	22
#define POPUP_FONTSIZE_MIDLL	16
#define POPUP_FONTSIZE_SAMLL	12

class CAmdEdt_ToolBtnGroup;
class CAmdEdt_TitleBtn;
class CAmdEdt_AnnotPopupWnd : public CDialogEx
{
public:
	CAmdEdt_AnnotPopupWnd(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, CWnd* pParent = nullptr);
	~CAmdEdt_AnnotPopupWnd();
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	enum { IDD = IDD_ANNOTPOPUP };
	UINT m_uStatus;
	void SetAnnot(IPDF_Annot* pAnnot);
	IPDF_Annot* GetAnnot() { return m_pAnnot; }
	void ShowRope(BOOL bShow);
	void FillRopeColor();
	void ResetPos();
	void ClipByPageView(CRect& rcChild);
	void UpdateContents();

	void OnEditCopy();
	void OnEditCut();
	void OnEditPaste();
	void OnEditUndo();
	void OnEditRedo();

	void SetToTop();
	void ScrollContentWnd(int nConHeight);

	void OnBgChanged(Color clrBg);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint point);
protected:
	void LayoutRope();
	CAmdEdt_TitleBtn* HitTestBtns(const CPoint& point, CAmdEdt_ToolBtnGroup*& pFindGroup);
	
	void InitEditScrollBar();
	void SetEditVScrollAutoShow(UINT nEditID);
public:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);

	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);



	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnEnChangeEdit();





	afx_msg void OnBtnSave();
	DECLARE_MESSAGE_MAP()
protected:
	HBRUSH m_hBg;
	HBRUSH m_hBgEdit;
	CAmdEdt_LoginButton m_btnSave;
	IPDF_Annot* m_pAnnot;
	Gdiplus::Color m_clrBg;

	CRect m_rcTitle;
	CRect m_rcCloseBtn;
	CPoint m_ptLbtnDown;
	IPDF_DIBitmap* m_pCloseBtnImg;
	IPDF_DIBitmap* m_pDropDownIcon;
	BOOL m_bInCloseBtn;



	
	BOOL m_bLBtnDown;


	PDSDK_FloatPoint m_ptOrg;
	BOOL m_bContentChanged;

	CFont m_fontEdit;
	int m_nFontSize;
	void CreateEditFont(int nSize);

	
	
	iAmdEdt_PageView* m_pPageView;
	BOOL m_bFocused;

	long m_nScrollY;
	CRect m_rcTitleBar;

	CRect m_rcSelBgBtn;
	BOOL m_bInSelBgBtn;
	CRect m_rcCmbFontSize;
	BOOL m_bInCmbFontSize;
	CString m_csFontTitle;


	CSelBgBar* m_pSelBar;
public:
	afx_msg void OnMoving(UINT fwSide, LPRECT pRect);
	afx_msg void OnMove(int x, int y);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
};


class CSelBgBar : public CDialogEx
{
public:
	CSelBgBar();
	~CSelBgBar();
	
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	enum { IDD = IDD_ANNOTPOPUP_SELBG };
	void SetTopTip(BOOL bTop) { m_bTopTip = bTop; }
	
	void SetSelColor(Gdiplus::Color clr);
	Gdiplus::Color GetSelColor();
public:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	
protected:
	DECLARE_MESSAGE_MAP()
	afx_msg void OnDestroy();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnPaint();

	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
private:
	UINT m_uStatus;
	HBRUSH m_hBg;
	CRect m_rcBtn1;
	CRect m_rcBtn2;
	CRect m_rcBtn3;
	CRect m_rcBtn4;
	CRect m_rcBtn5;
	int m_iHovBtn;
	int m_iSelBtn;
	int m_nBtnW;
	int m_nBtnH;
	Gdiplus::Color GetColor(int iBtn);

	BOOL m_bTopTip;
	Color m_clrBg;
	CPoint m_ptLBtnDown;
};

class CAnnotPopTip : public CDialogEx
{
public:
	CAnnotPopTip(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, CPoint pt, CWnd* pParent);
	~CAnnotPopTip();

	
	enum { IDD = IDD_ANNOTPOPTIP};
	IPDF_Annot* GetAnnot() { return m_pAnnot; }
	
public:

	protected:

	virtual BOOL OnInitDialog();

protected:
	DECLARE_MESSAGE_MAP()
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
private:
	HBRUSH m_hBg;
	IPDF_Annot* m_pAnnot;
	iAmdEdt_PageView* m_pPageView;
	CString m_csContent;
	CPoint m_ptShow;
	CRect m_rcContent;
	
	
	int m_nMeasureType;
	CString m_csMeasureTitle;
	CString m_csMeasureRows[3];
};