#pragma once
#include "../internalSDK/iAmdEdt_Tool.h"
#include "../internalSDK/iAmdEdt_Events.h"

class iAmdEdt_PageView;
class IPDF_Annot;
class CFreeTextPropPane;
class CAmdEdt_FreeTextAnnotHandler;
struct AmdFreeTextChange;
class IPDF_Paragraph;
class IPDF_Font;
class CAmdEdt_PDFView;
struct PDSDK_FloatPoint;
struct PDSDK_FloatRect;

















class CAmdEdt_FreeTextTool : public iAmdEdt_Tool, public iAmdEdt_DocumentEvent
{
public:
	CAmdEdt_FreeTextTool(int nFreeTextType, const char* pszToolName, UINT uBtnID);
	virtual ~CAmdEdt_FreeTextTool();

	virtual void			Init(iAmdEdt_App* pApp);
	virtual void			Destroy();
	virtual const char*		GetName();
	UINT					GetToolBtnID() { return m_uBtnID; }
	
	void					BeginEditAnnot(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView)
	{
		m_bNewAnnot = FALSE;		
		BeginEdit(pAnnot, pPageView);
		
		SelectAllText();
	}

	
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
	virtual int				OnChar(UINT nChar, UINT nFlags);

	virtual int				IsProcessing();
	
	

	
	virtual void			OnAfterUndoRedo();

	
	
	
	
	virtual void			OnDocActive(iAmdEdt_Document* pDoc) {}
	virtual void			OnDocDeActive(iAmdEdt_Document* pDoc) {}
	virtual void			OnDocWillOpen(iAmdEdt_Document* pDoc) {}
	virtual void			OnDocDidOpen(iAmdEdt_Document* pDoc) {}
	virtual void			OnDocWillClose(iAmdEdt_Document* pDoc) {}
	virtual void			OnDocDidClose(iAmdEdt_Document* pDoc);
	virtual void			OnDocWillSave(iAmdEdt_Document* pDoc) {}
	virtual void			OnDocDidSave(iAmdEdt_Document* pDoc) {}
	virtual void			OnDocWillPrint(iAmdEdt_Document* pDoc) {}
	virtual void			OnDocDidPrint(iAmdEdt_Document* pDoc) {}
	
	void					SetPendingCaret(int iCaret) { m_iPendingCaret = iCaret; }
	
	void					OnPropPaneChanged(const AmdFreeTextChange& ch);
	
	IPDF_Annot*				GetEditingAnnot() const { return (FT_STATE_EDITING == m_nState) ? m_pAnnot : NULL; }
	int						GetCaretIndex() const { return m_iCaret; }
	BOOL					IsNewAnnot() const { return m_bNewAnnot; }
	
	BOOL					StopEditingForBar();
	
	BOOL					HasTypingStyle() const { return m_bTypingStyle; }
	COLORREF				GetTypingTextColor() const { return m_clrTypingText; }
	float					GetTypingFontSize() const { return m_fTypingSize; }
	const CString&			GetTypingFont() const { return m_csTypingFont; }
	void					ClearTypingStyle() { m_bTypingStyle = FALSE; }

	
	BOOL					OnCaretTimer();
	
	BOOL					IsEditing() { return (FT_STATE_EDITING == m_nState) ? TRUE : FALSE; }

protected:
	enum { FT_STATE_IDLE = 0, FT_STATE_CREATING, FT_STATE_PICK_ANCHOR, FT_STATE_EDITING };

	BOOL		CreateAnnot(const CPoint& ptStart, const CPoint& ptEnd);
	
	
	
	BOOL		CreateAnnotDefault(const CPoint& ptStart);
	void		UpdateAnnotRect(const CPoint& ptEnd);
	void		BeginEdit(IPDF_Annot* pAnnot, iAmdEdt_PageView* pPageView);
	void		EndEdit(BOOL bKeepTool);
	
	
	BOOL		IsCurrentTextEmpty();
	void		DeleteCurrentAnnot();
	void		RefreshPara();			
	
	void		ResetEditContext();
	
	void		SelectAllText();
	BOOL		DeleteSelection();
	void		DrawSelection(iAmdEdt_PageView* pPageView, HDC hDC);
	void		StartCaretBlink(iAmdEdt_PageView* pPageView);
	void		StopCaretBlink();
	
	BOOL		GetCaretPoints(PDSDK_FloatPoint& top, PDSDK_FloatPoint& bottom);
	void		DrawCaret(iAmdEdt_PageView* pPageView, HDC hDC);
	
	void		DrawEditFrame(iAmdEdt_PageView* pPageView, HDC hDC);
	void		DrawCreatingPreview(iAmdEdt_PageView* pPageView, HDC hDC);
	void		DrawAnchorPreview(iAmdEdt_PageView* pPageView, HDC hDC);
	IPDF_Font*	GetFontForChar(UINT nChar);
	CAmdEdt_FreeTextAnnotHandler* GetFreeTextHandler();
	void		SetCaretFromPoint(iAmdEdt_PageView* pPageView, const CPoint& point);
	void		AfterTextChanged();
	
	
	void*		CaptureTextOp(int& iCaretBefore);
	void		CommitTextOp(void* pStateBefore, int iCaretBefore);

	iAmdEdt_App*		m_pApp;
	int					m_nFreeTextType;	
	CStringA			m_csToolName;
	UINT				m_uBtnID;

	int					m_nState;
	BOOL				m_bLbtnDown;
	CPoint				m_ptStart;
	CPoint				m_ptEnd;
	CPoint				m_ptAnchorPreview;	
	PDSDK_FloatPoint	m_ptCalloutAnchorPdf;	
	iAmdEdt_PageView*	m_pCurPageView;
	iAmdEdt_Document*	m_pCurDoc;		
	IPDF_Annot*			m_pAnnot;
	void*				m_pAnnotDict;	
	IPDF_Paragraph*		m_pPara;
	BOOL				m_bNewAnnot;	
	int					m_nUndoDepthAtCreate;	
	int					m_iCaret;
	int					m_iSelEnd;		
	int					m_iPendingCaret;	
	BOOL				m_bCaretOn;		
	BOOL				m_bSelDragging;	
	int					m_iSelAnchor;	
	BOOL				m_bTypingStyle;	
	COLORREF			m_clrTypingText;
	float				m_fTypingSize;
	CString				m_csTypingFont;
	CFreeTextPropPane*	m_pPropPane;	
};



CAmdEdt_FreeTextTool* AmdEdt_AsFreeTextTool(iAmdEdt_Tool* pTool);
