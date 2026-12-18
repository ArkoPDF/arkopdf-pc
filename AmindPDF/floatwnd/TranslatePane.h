#pragma once
#include "CMyComboBox.h"
#include "SelTextPane.h"
class IPDF_Font;
class CAmdEdt_LoadingWnd;
class CAlphaPromptWnd;
class CNoWindowTextBox;

#define TIMER_TANSVIEW_DOTRANS					1
#define TIMER_AI_PANE_TRANS_INSERTTEXT			2
#define TIMER_AI_PANE_TRANS_PRG			3

#define AI_MODE_TRANSLATE		0
#define AI_MODE_EXPLAIN			1
#define AI_MODE_SUMMARY			2

class CPDFTransPane : public CDialogEx
{
	

public:
	CPDFTransPane(CWnd* pParent = nullptr);   
	virtual ~CPDFTransPane();
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	
	enum { IDD = IDD_TRANSPANE_NEW };

	void SetToolAndPageView(iAmdEdt_Tool* pTool, iAmdEdt_PageView* pPageView) {
		m_pTool = pTool; m_pPageView = pPageView;
	}



	int GetLanTo() { return m_iLanTo; }
	void GetOrgSource(CString& cs, BOOL bUseLineFeed=FALSE);
	void StartJob(iAmdEdt_PageView* pPageView);
	void DoTranslate();
	void DoExplain();
	void DoSummary();
	void StopJob();
public:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	BOOL PtInBtns(CPoint pt);
	BOOL ProcessBtnStates(CRect rcBtn, BOOL& bInBtn, BOOL bEnable, CPoint point);
	void LoadTexts();
	void DoAI(int nType);
	void OpenProcessWnd();
	void CloseProcessWnd();
	virtual void OnOK();
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();


	afx_msg void OnPaint();

	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	DECLARE_MESSAGE_MAP()

	void DoModeChanged(int iMode);
	void DoEnginChanged(int iEng);
	void DoLanToChanged(int iLang);

	void AddComment(int nAnnotType);


	void OnClickLanToBtn();


	void OnClickNoteBtn();
	void OnClickHilightBtn();


	void OnClickCopyBtn();


	void ShowCopiedTip();
protected:

	HBRUSH m_hBg;
	int m_nAngle;
	CPoint m_ptLBtnDown;
	iAmdEdt_Tool* m_pTool;
	iAmdEdt_PageView* m_pPageView;
	CWinThread* m_pThread;
	CString m_csResult;
	int m_iInsertText;
	
	CString m_csTitle;
	CRect m_rcTitleBar;
	CRect m_rcCmbLanTo;
	BOOL m_bInCmbLanTo;
	CRect m_rcCloseBtn;
	BOOL m_bHoverCloseBtn;
	
	CRect m_rcSourcEdit;
	CRect m_rcResultEdit;
	BOOL m_bInResultEdit;

	CRect m_rcNoteBtn;
	BOOL m_bInNoteBtn;

	CRect m_rcHilightBtn;
	BOOL m_bInHilightBtn;


	CRect m_rcCopyBtn;
	BOOL m_bInCopyBtn;

	CRect m_rcLeftCopyBtn;
	BOOL m_bInLeftCopyBtn;
	CRect m_rcRightCopyBtn;
	BOOL m_bInRightCopyBtn;




	CStringArray m_arrSrcParas;

	CNoWindowTextBox* m_pSrcEdit;
	CNoWindowTextBox* m_pRsltEdit;
	CRect m_rcProg;


	int m_iEngine;

	int m_iLanTo;

	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> m_lsIcons;

	CAlphaPromptWnd* m_pPromptWnd;
};



class CNoWindowTextBox
{
public:
	CNoWindowTextBox();
	~CNoWindowTextBox();

	void SetPos(int x, int y, int nWidth, int nHeight);  
	void SetString(const CString& strText);              
	void AppendText(const CString& strText);             
	void OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);  
	void Draw(HDC hdc);

	
	void OnLButtonDown(UINT nFlags, CPoint pt);   
	void OnMouseMove(UINT nFlags, CPoint pt);    
	void OnLButtonUp(UINT nFlags, CPoint pt);    
	void ClearSelection();                       
	CString GetSelectedText();                   
private:
	
	void UpdateTextLayout();  
	void ScrollToBottom();    
	int  GetCharIndexFromPoint(CPoint pt);       
	void DrawSelectionBackground(Graphics& g);   
private:

	Gdiplus::Font*               m_pFont;
	Gdiplus::SolidBrush*         m_pBrush;

	
	int m_nX;          
	int m_nY;          
	int m_nWidth;      
	int m_nHeight;     

	
	CString m_strText;       
	REAL    m_fTextTotalH;   
	REAL    m_fScrollOffset; 

	
	Gdiplus::SolidBrush*         m_pSelBackgroundBrush;   
	Gdiplus::SolidBrush*         m_pSelTextBrush;         
	BOOL    m_bSelecting;        
	int     m_nStartChar;        
	int     m_nEndChar;          
};



























































































































































