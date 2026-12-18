#pragma once;
#include <afxrebar.h>
#include <afxtempl.h>
#include <Gdiplus.h>      
class IPDF_WindowsDevice;
class IPDF_DIBitmap;
class CAmdEdt_ToolBtnGroup;
class CAmdEdt_MainToolBtn;
class CAmdEdt_MainToolGroup;



#define ID_TOOLGROUP_FILE			0
#define ID_TOOLGROUP_EIDT			1
#define ID_TOOLGROUP_PAGES			2
#define ID_TOOLGROUP_ANNOT			3
#define ID_TOOLGROUP_PROTECT		4
#define ID_TOOLGROUP_CONVERT		5
#define ID_TOOLGROUP_TOOL			6
#define ID_TOOLGROUP_FORM			7
#define ID_TOOLGROUP_HELP			8


class CAmdEdt_Rebar : public CMFCReBar
{
	DECLARE_DYNAMIC(CAmdEdt_Rebar)
public:
	CAmdEdt_Rebar() { m_nHeight = 0; }
	~CAmdEdt_Rebar() { }
	void SetToolsHeight(int nHeight) { m_nHeight = nHeight; }
	virtual CSize CalcFixedLayout(BOOL bStretch, BOOL bHorz);
protected:
	virtual BOOL LoadState(LPCTSTR lpszProfileName = NULL, int nIndex = -1, UINT uiID = (UINT)-1);
	virtual BOOL SaveState(LPCTSTR lpszProfileName = NULL, int nIndex = -1, UINT uiID = (UINT)-1);
	afx_msg void OnPaint();
	afx_msg void OnNcPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	DECLARE_MESSAGE_MAP()
	CRgn m_rgn;
private:
	int m_nHeight;

};

class CAmdEdt_ToolPane : public CWnd
{
	DECLARE_DYNAMIC(CAmdEdt_ToolPane)
public:
	CAmdEdt_ToolPane();
	virtual ~CAmdEdt_ToolPane();
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	int GetTotalHeight() { return m_nHeight; }
	void SetDockPane(CAmdEdt_Rebar* pDockPane) {
		m_pDockedPane = pDockPane;
	}
	void SetCanDraw(BOOL bCanDraw) { m_bCanDraw = bCanDraw; }
	void SetMainToolGroupChecked(UINT uGroupID);

	
	
	
	
	
	void ApplyHidden(const CStringArray& arrNames, CStringArray* pArrUnknown = NULL);
	CAmdEdt_MainToolBtn* HitTestBtns(const CPoint& point);
	CAmdEdt_MainToolBtn* HitTestBtn(CPoint point, CAmdEdt_MainToolGroup*& pGroup, int& iBtn);
	void SetCurSelBtn(CAmdEdt_MainToolBtn* pCurSelBtn);

	













	int SelectFirstVisibleTab();
	void SetCmdTargetWnd(CWnd* pWnd);
	CWnd* GetCmdTartetWnd() { return m_pCmdTargetWnd; }
	void ReCalcToolPane();
	
	void RefreshTheme();
	void SetCurPage(int iPage, int nPageCount);
	void SetZoomFactor(float fScale);
	void SetViewLayoutMode(int nMode);
	CString GetFindWhat();
	void SetFindWhat(const CString& csFind);
	void SetSelPages(const CString& csRange);
	void GetSelPages(CString& csRange);
	HWND GetFindBtnEditHwnd();
	void CalcPaneSize(int& w, int& h);
	void RegisterPopbarToMainBtn(UINT uID, CWnd* pPopBar);
	void GetBtnRect(UINT uID, CRect& rcBtn);
	void UnCheckBtn(UINT uID);
	CRect GetAiBtnPos();
	int GetCurSelGroup() { return m_iCurSelGroup; }
	void ShowToolBarFileMenu(int x_screen, int y_screen);
	void CenterMainToolsAtHorz(int x_screen);
	








	int ZoomAreaWidth();
	void OnZoom();
	void ShowZoomMenu();

	
	
	

	






	static int ZoomFactorPercent(int nFallback);

	









	static BOOL MeasureDropArrowWidget(Gdiplus::Graphics& g, const CString& csText, int& w, int& h);

	











	static void DrawDropArrowWidget(Gdiplus::Graphics& g, IPDF_WindowsDevice* pWinDC,
	                                const CRect& rcArea, int nRightMargin, const CString& csText,
	                                BOOL bHover, CRect& rcOut);

	



	static BOOL MeasureZoomWidget(Gdiplus::Graphics& g, int nZoomPercent, int& w, int& h);

	











	static void DrawZoomWidget(Gdiplus::Graphics& g, IPDF_WindowsDevice* pWinDC,
	                           const CRect& rcArea, int nRightMargin, int nZoomPercent,
	                           BOOL bHover, CRect& rcOut);

	






	static void PopupZoomMenu(CWnd* pOwner, const CRect& rcAnchorScreen);

	
	
	

	














	void SelectMainToolGroup(int iBtn);

	









	void ClickTab(int iBtn);

	





	CAmdEdt_MainToolGroup* GetTabGroup() { return m_pEditGroup; }

	
	CAmdEdt_MainToolGroup* GetCustomRow() { return m_pCustomRow; }

	





	void SyncCustomRow();
	
	void LayoutCustomRow(int nTopBottom);
	
	void CommitPaneHeight(const CRect& rcClient);

	













	static void LoadFileTools(CAmdEdt_MainToolGroup* pGroup, CWnd* pParent, CWnd* pCmdTarget);

	









	static void ShowFileMenuAt(CWnd* pOwner, int x_screen, int y_screen);

protected:
	void LoadMainTools();
	void LoadViewGroup();
	void LoadZoomTools();
	void LoadMainEditGroup();
	void LoadRightTools();
	
	
	
	void LoadBasicTools();
	void LoadFormTools(CAmdEdt_MainToolBtn* pBtn);
	void LoadHelpTools(CAmdEdt_MainToolBtn* pBtn);
	void LoadUndoTools();
	void LoadNavCtrlGroup();
protected:
	CAmdEdt_MainToolGroup* m_pFileGroup;

	CAmdEdt_MainToolGroup* m_pEditGroup;
	CAmdEdt_MainToolGroup* m_pCustomRow;   


	





	CAmdEdt_MainToolBtn* m_pCurMouseOverBtn;
	CAmdEdt_MainToolBtn* m_pCurSelBtn;

	CFont m_fontMainBar;
	CFont m_fontSubBar;

	CToolTipCtrl m_TipCtrl;

	int m_nHeight;
	CAmdEdt_Rebar* m_pDockedPane;
	CWnd* m_pCmdTargetWnd;
	int m_iCurSelGroup;



	CRect m_rcZoomBtn;
	BOOL m_bInZoomBtn;
	CPoint m_ptLBtnDown;

	BOOL m_bCanDraw;
protected:

protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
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
	afx_msg void OnNcPaint();
	afx_msg LRESULT OnIdleUpdateCmdUI(WPARAM wParam, LPARAM);
	







	afx_msg LRESULT OnUiConfigChanged(WPARAM wParam, LPARAM lParam);
	afx_msg void OnCancelMode();
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};




BOOL AmdFileGroupLabelFromCmd(UINT uCmdID, CString& csOut);


BOOL AmdFileGroupMenuIconFromCmd(UINT uCmdID, int* pnFamily, int* pnIcon);
