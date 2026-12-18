#pragma once
#include "titlebar/mainfrm_titlebtns.h"
class CAmindPDFDoc;
class CAmdEdt_PDFView;
class CAmdEdt_NavPanelView;
class iAmdEdt_PageView;
class iAmdEdt_Tool;


class CAmdEdt_TextFormatView;
class CAmdEdt_ImagePropertyView;
class CAmdEdt_GraphicPropertyView;
class CAmdEdt_AnnotPropertyView;
class CAmdEdt_FindResultView;
class CAmdEdt_PlaceSignView;
class CAmdEdt_TranslateView;
class CAmdEdt_AiChatView;
class CAmdEdt_RedactView;
class CAmdEdt_SignatureView;

#define VIEW_INDEX_TEXT		0
#define VIEW_INDEX_IMAGE	1
#define VIEW_INDEX_ANNOT	2
#define VIEW_INDEX_FIND		3
#define VIEW_INDEX_PLACESIGN 4
#define VIEW_INDEX_TRANSLATE 5

#define VIEW_INDEX_AI		6
#define VIEW_INDEX_REDACT	7
#define VIEW_INDEX_SIGNATURE 8



#define TYPE_RIGHT_PANE_AI	8
#define TYPE_RIGHT_PANE_REDACT	9
#define TYPE_RIGHT_PANE_SIGNATURE 10
class CAmdEdt_AiChatView;

class CAmdEdt_RightPanelView : public CView
{
	DECLARE_DYNCREATE(CAmdEdt_RightPanelView)
public:
	CAmdEdt_RightPanelView();
	virtual ~CAmdEdt_RightPanelView();
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	void SetTransPageViewTool(iAmdEdt_PageView* pPageView, iAmdEdt_Tool* pTool) {
		m_pPageView = pPageView; m_pTool = pTool;
	}
	void SetAmdEdtDoc(CAmindPDFDoc* pDoc) { m_pAmdEdtDoc = pDoc; }
	CAmindPDFDoc* GetAmdEdtDoc() { return m_pAmdEdtDoc; }
	void SetSiblingView(CAmdEdt_NavPanelView* pNavView, CAmdEdt_PDFView* pPDFView);
	void SetDemoImgObj(iAmdEdt_PageView* pPageView, IPDF_PageObject* pPageObj, BOOL bReDraw);
	void SetDemoAnnot(iAmdEdt_PageView* pPageView, IPDF_Annot* pAnnot, BOOL bReDraw);
	void UpdateFormatUI(IPDF_Font* pFont, float font_size, int align,
	BOOL bItalic, BOOL bBold, BOOL bUnderline, BOOL bStrikeout, int nScript, COLORREF clrText,
		float char_space, float word_space, float line_space);
	void Expand(BOOL bMustExpand);
	void Collage();
BOOL IsExpand() { return m_bExpand; }

	void ShowView(int iView);
	CString GetCurTitle();
	void SetExpandBtn(BOOL bExpand);
	CAmdEdt_TitleBtn* HitTestBtns(const CPoint& point);
BOOL RightPanelIsVisible(int nType);
	int GetViewIndex(int nType);

	
	
	
	CAmdEdt_AiChatView* GetAiView();
	CAmdEdt_RedactView* GetRedactView();
	CAmdEdt_SignatureView* GetSignatureView();

	void StartSearch(const CString& csFind);
	void StopSearching();

	void GotoPageView(int iPage, PDSDK_FloatRect* dest);
	void AddPlaceSign(const CString& csSign, BOOL bSetSel = FALSE);
	int CalcFixedWidth(int nViewType);
	void DoTranslate(iAmdEdt_PageView* pPageView, const CString& csSrc);
	CAmdEdt_PDFView* m_pPDFView;
public:
	virtual void OnInitialUpdate();
	virtual void OnDraw(CDC* pDC);  

protected:
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnClose();
	afx_msg void OnDestroy();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);

	afx_msg void OnExpand();
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
protected:
	
	CAmindPDFDoc* m_pAmdEdtDoc;
	
	CAmdEdt_NavPanelView* m_pNavView;
	CRect m_rcTitle;
	CRect m_rcSlider;
	CAmdEdt_ToolBtnGroup* m_pTitleToolGroup;
	CAmdEdt_TitleBtn* m_pCurMouseOverBtn;
	
BOOL m_bExpand;
	CFont m_fontTitle;
	
	CAmdEdt_TextFormatView* m_pTextFormatView;
	CAmdEdt_ImagePropertyView* m_pImagePropertyView;
	CAmdEdt_GraphicPropertyView* m_pGraphicPropertyView;
	CAmdEdt_AnnotPropertyView* m_pAnnotPropertyView;
	CAmdEdt_FindResultView* m_pFindResultView;
	CAmdEdt_PlaceSignView* m_pPlaceSignView;
	CAmdEdt_TranslateView* m_pTranslateView;
	CAmdEdt_AiChatView* m_pAiView;
	CAmdEdt_RedactView* m_pRedactView;
	CAmdEdt_SignatureView* m_pSignatureView;
	CTypedPtrArray <CPtrArray, CView*> m_ViewList;
	int m_iCurView;

	iAmdEdt_PageView* m_pPageView;
	iAmdEdt_Tool* m_pTool;
public:
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
};
class CExpandBtn : public CAmdEdt_TitleBtn
{
public:
	CExpandBtn();
	virtual ~CExpandBtn();
	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC);

	virtual void CalcSize(int& width, int& height, BOOL bShowTitle = TRUE);

	void SetExpand(BOOL bExpand) { m_bExpand = bExpand; }
BOOL GetExpand() { return m_bExpand; }
BOOL m_bLeftView;
protected:
BOOL m_bExpand;
	IPDF_DIBitmap* m_pExpandBmp;
	IPDF_DIBitmap* m_pCollageBmp;
};