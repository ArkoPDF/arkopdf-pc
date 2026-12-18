#pragma once
#include "../internalSDK/iAmdEdt_Tool.h"
#include "../internalSDK/iAmdEdt_Events.h"

class IPDF_Paragraph;
class IPDF_Font;
class iAmd_XmlElement;

class CEditTextPane;

class CAmdEdt_ImgObjHandler;
class CAmdEdt_PathObjHandler;

#define PARA_STATE_NONE			0
#define PARA_STATE_HILIGHT		1
#define PARA_STATE_MOVING		2
#define PARA_STATE_DRAGING		3
#define PARA_STATE_EDITING		4

#define PARA_DRAGRECT_NONE			-1
#define PARA_DRAGRECT_LEFTBOTTOM	0
#define PARA_DRAGRECT_BOTTOMMID		1
#define PARA_DRAGRECT_RIGHTBOTTOM	2
#define PARA_DRAGRECT_RIGHTMID		3
#define PARA_DRAGRECT_RIGHTTOP		4
#define PARA_DRAGRECT_TOPMID		5
#define PARA_DRAGRECT_LEFTTOP		6
#define PARA_DRAGRECT_LEFTMID		7
struct _AmdEdt_EditParaInfo {
	iAmdEdt_PageView* m_pPageView;
	IPDF_Paragraph* m_pPara;
	int m_iCaret;
	
	int m_iLastCaret;
	int m_iEndCaret;
	IPDF_Font* m_pCurFont;
	float m_fFontSize;
	unsigned int m_clrText;
	BOOL m_bItalic;
	BOOL m_bUnderline;
	BOOL m_bStrikeout;
	BOOL m_bBold;
	int m_nScript;
	float m_fCharSpace;
	float m_fWordSpace;
	float m_fLineSpace;
	int m_nAlign;
	int m_iSelFont;
	int m_iLastSelFont;

	
	int m_nCurParaState;
	CRect m_rcLastMoving;
	int m_iCurSelDragRect;

BOOL m_bNewAdd;

	_AmdEdt_EditParaInfo() {
		Init();
	}
	void Init() {
		m_pPageView = 0; m_pPara = 0; m_iCaret = -1; m_iEndCaret = -1; m_iLastCaret = -1; m_pCurFont = 0; m_bBold = 0;
		m_fFontSize = 0.f; m_clrText = COLOR_ARGB_MAKE(255, 0, 0, 0); m_bItalic = 0; m_bUnderline = 0; m_bStrikeout = 0;
		m_nScript = -1; m_fCharSpace = 0.f; m_fWordSpace = 0.f; m_fLineSpace = 0.f; m_nAlign = -1;
		m_nCurParaState = PARA_DRAGRECT_NONE; m_iCurSelDragRect = PARA_DRAGRECT_NONE; m_iSelFont = -1;
		m_bNewAdd = FALSE; m_iLastSelFont = -1;
	}
};


class CAmdEdt_SelectionNode : public iAmdEdt_ContentSelectionNode
{
public:
	CAmdEdt_SelectionNode(int nDataType, void* data) { m_nDataType = nDataType; m_pData = data; }
	~CAmdEdt_SelectionNode(){}
	virtual int GetDataType() { return m_nDataType; }
	virtual void* GetData() { return m_pData; }
	virtual void Release() { delete this; }
protected:
	int m_nDataType;
	void* m_pData;
};

struct _TextSeg {
	IPDF_Font* m_pFont;
	CString m_csText;
	int m_Charset;
	int m_index;
BOOL m_bAddLineFeed;
	_TextSeg() {
		m_pFont = NULL;
		m_index = -1;
		m_Charset = 0;
		m_bAddLineFeed = FALSE;
	}
};
class CAmdEdt_EditParaTool : public iAmdEdt_Tool, public iAmdEdt_DocumentEvent, public iAmdEdt_FormatEvent
{
public:
	CAmdEdt_EditParaTool();
	~CAmdEdt_EditParaTool();

	virtual void			Init(iAmdEdt_App* pApp);
	virtual void			Destroy();
	virtual const char*		GetName();
	virtual void			SetPrivateData(void* data) { m_bAddTextModel = (BOOL)data; }
	virtual void*			GetPrivateData() { return (void*)m_bAddTextModel; }
	virtual void			Clear(IPDF_Paragraph* pPara, iAmdEdt_PageView* pPageView);
	
	virtual void			OnActivate(int bPersistent);
	virtual void			OnDeactivate(iAmdEdt_Tool* pWillActiveTool);

	
	virtual int				OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	virtual int				OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	virtual int				OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	virtual int				OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	virtual int				OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	virtual int				OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	virtual int				OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point);
	virtual int				OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point);

	virtual int				OnDraw(iAmdEdt_PageView* pPageView, HDC hDC);

	virtual int				OnKeyDown(UINT nKeyCode, UINT nFlags);
	virtual int				OnKeyUp(UINT nKeyCode, UINT nFlags);
	virtual int				OnChar(UINT nKeyCode, UINT nFlags);

	virtual int				IsProcessing();

	virtual int				DoCopy(iAmdEdt_PageView* pPageView);
	virtual int				DoCut(iAmdEdt_PageView* pPageView);
	virtual int				DoReplace(iAmdEdt_PageView* pPageView);
	virtual int				DoDelete(iAmdEdt_PageView* pPageView);
	virtual int				DoPaste(iAmdEdt_PageView* pPageView);
	virtual int				DoSelectAll(iAmdEdt_PageView* pPageView);
	virtual int				DoDeselectAll(iAmdEdt_PageView* pPageView);

	int CopyAndCut(iAmdEdt_PageView* pPageView, BOOL bCut);
	
	
public:
	virtual void OnDocActive(iAmdEdt_Document* pDoc);
	virtual void OnDocDeActive(iAmdEdt_Document* pDoc);
	virtual void OnDocWillOpen(iAmdEdt_Document* pDoc);
	virtual void OnDocDidOpen(iAmdEdt_Document* pDoc);
	virtual void OnDocWillClose(iAmdEdt_Document* pDoc);
	virtual void OnDocDidClose(iAmdEdt_Document* pDoc);
	virtual void OnDocWillSave(iAmdEdt_Document* pDoc);
	virtual void OnDocDidSave(iAmdEdt_Document* pDoc);
	virtual void OnDocWillPrint(iAmdEdt_Document* pDoc);
	virtual void OnDocDidPrint(iAmdEdt_Document* pDoc);
	virtual void OnAppMinimized(iAmdEdt_PageView* pPageView);
	
public:
	virtual void OnFontDefault(int iFont);
	virtual void OnFontChanged(int iFont);
	virtual void OnFontSizeChanged(float font_size);
	virtual void OnAlignChanged(int nAlign);
	virtual void OnItalicChanged(BOOL bItalic);
	virtual void OnBoldChanged(BOOL bBold);
	virtual void OnUnderlineChanged(BOOL bUnderline);
	virtual void OnStrikeoutChanged(BOOL bStrikeout);
	virtual void OnFontClrChanged(unsigned int clr);
	virtual void OnScriptChanged(int nScript);
	virtual void OnCharSpaceChanged(float charSpace);
	virtual void OnWordSpaceChanged(float wordSpace);
	virtual void OnLineSpaceChanged(float lineSpace);
	virtual void OnHScaleChanged(float scale);
public:
	void SetDragAndMoveCursor(iAmdEdt_PageView* pPageView, const CPoint& point);
	int StartTextEditing(IPDF_Paragraph* pPara, iAmdEdt_PageView* pPageView, const CPoint& point);
	int EndTextEditing(IPDF_Paragraph* pPara, iAmdEdt_PageView* pPageView);
	void ShowCaret();
	void ClearSelection();
	IPDF_Font* GetFont(UINT nChar, BOOL bUpdateFormatPane = TRUE);

protected:
	
	
BOOL m_bSelectAll;
	void DeselectAll(iAmdEdt_PageView* pPageView);
	void SelectAll(iAmdEdt_PageView* pPageView);
BOOL SelectByBound(iAmdEdt_PageView* pPageView, const CRect& rcBound);
	void DoMultiSelection(iAmdEdt_PageView* pPageView, const CPoint& point);
	iAmdEdt_ContentSelectionNode* GetSelNode(iAmdEdt_PageView* pPageView, const CPoint& point);
	void DrawMultiMovingState(iAmdEdt_PageView* pPageView, HDC hDC);
	void MoveSelectedContent(iAmdEdt_PageView* pPageView, float xOffset, float yOffset);
BOOL XML2Clipboard(LPBYTE pData, DWORD nLen);
	iAmd_XmlElement* GetClipboardXML();
	int m_nClipBoardFormatXML;

	iAmdEdt_PageView* m_pLbtnDownPageView;
	CRect m_rcSelBound;
BOOL m_bMovingMulti;

	void OffsetPara(iAmdEdt_PageView* pPageView, IPDF_Paragraph* pPara, float dx, float dy);
protected:
	iAmdEdt_App* m_pApp;
BOOL m_bAddTextModel;
	_AmdEdt_EditParaInfo m_curEditInfo;
	IPDF_Paragraph* m_pCurHilightPara;


	
	CPoint m_ptLBtnDown;
	CPoint m_ptOld;
	CPoint m_ptCurMouse;


	
BOOL m_bLBtnDown;
	void GetSelRgn(CRgn& lastRgn, CRgn& curRgn);
	void DrawSelection_Moving();
	void DrawSelection(CDC* pDC);
	void ShowFormatPane(const CPoint& point);
	void CloseFormatPane();

	
	CAmdEdt_ImgObjHandler* m_pImgObjHandler;
	CAmdEdt_PathObjHandler* m_pPathHandler;
	IPDF_PageObject* GetObjectAt(iAmdEdt_PageView* pPageView, const CPoint& point);

	int SplitByFont(const CString& csText, CTypedPtrArray<CPtrArray, _TextSeg*>& arrSegs);

	CEditTextPane* m_pFormatPane;
};