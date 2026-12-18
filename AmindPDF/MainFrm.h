



#pragma once

#include <GdiPlus.h>
#include "homepage.h"
#include "toolpane/maintoolpane.h"
#include "compare/compare_engine.h"
using namespace Gdiplus;

class CPDFAgentDlg;
class CAmdEdt_TitleBtn;
class CAmdEdt_TitleBtnGroup;
class CAmdEdt_TabMgr;
class CAmindPDFView;
class CAmdEdt_PDFView;
class CChildFrame;

class CPhotoBookView;
class CAmdEdt_CompareView;


#define  REG_SECTION_UPDATER         _T("Updater\\Date")


#define  kMsgNcPaintCoalesced        (WM_APP + 0x123)

#define TITLE_HEIGHT	46
#define TAB_HEIGHT		32

#define  WM_RESTARTPRROCESS				WM_USER+108
#define  WM_STARTINSTALL				WM_USER+109
#define WM_GETUPDATER				WM_USER+110
#define WM_ALPAHTEST_EXPRIED				WM_USER+111


#define WM_ALPHATEST_NOTICE				WM_USER+112


#define WM_UICONFIG_READY				WM_USER+113


#define WM_UICONFIG_RESET_DONE			WM_USER+117
class CAmdEdt_MainToolPane : public CPane
{
public:
	CAmdEdt_MainToolPane();
	virtual ~CAmdEdt_MainToolPane();
public:
	virtual CSize CalcFixedLayout(BOOL bStretch, BOOL bHorz);

	virtual CSize CalcSize(BOOL bVertDock);
	DECLARE_MESSAGE_MAP()
	afx_msg void OnDestroy();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
};
class CAmdEdt_SepWnd : public CWnd
{
public:
	CAmdEdt_SepWnd() {}
	~CAmdEdt_SepWnd() {}

	DECLARE_MESSAGE_MAP()
	afx_msg void OnPaint();

};

struct _UpdateInfo
{
	CString csUrl; CString csMD5; CString csUpVer; CString csSize;
	CString csDescDef; CString csDescCurLan;
};
#define TIMER_SHOWLOGINDLG	1
#define TIMER_CHECKUPDATE	2
#define TIMER_PLUGIN_CHECK	3








class CAlphaNoticeBar : public CWnd
{
	DECLARE_DYNAMIC(CAlphaNoticeBar)
public:
	CAlphaNoticeBar();
	virtual ~CAlphaNoticeBar();

	
	BOOL Create(CWnd* pParentWnd);
	
	void Show(const CString& csText, BOOL bCanUpdate);
	void Hide();
	BOOL IsShown() const { return m_bShown; }
	
	void Layout(const CRect& rcHost);

protected:
	CString m_csText;
	CFont   m_font;
	BOOL    m_bShown;
	BOOL    m_bCanUpdate;
	BOOL    m_bHot;
	BOOL    m_bTracking;
	CRect   m_rcUpdate;
	CRect   m_rcClose;

	void RecalcRects(const CRect& rcClient);

	DECLARE_MESSAGE_MAP()
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnMouseLeave();
};

class CMainFrame : public CMDIFrameWndEx
{
	DECLARE_DYNAMIC(CMainFrame)
public:
	CMainFrame() noexcept;
	int HitTestTitleBtn(CPoint point, CRect& rtButton);
	int HiTestMainTools(const CPoint& ptScreen, CRect& rcBtnScreen);
	BOOL PtInMainToolPane(const CPoint& ptScreen);
	void UnCheckToolBtn(int nCmdID);
	void AddTabToTitleTabbar(CMDIChildWnd* pChild);
	void AddTab_Wnd(CWnd* pWnd, const CString& csTitle);
	void ActiveTab(CMDIChildWnd* pChild);
	void ActiveFrm(CWnd *pWnd);
	void UpdataTabLabel(const CString& csTitle, BOOL bModified, BOOL bEnrypted, BOOL bLocked);
	CAmdEdt_TabMgr* GetTabMgr() { return m_pTabMgr; }
	void SetTabCloseCanceled(CChildFrame* pChildFrm, BOOL bCanceld);
	void HideAllChildFrm();
	CWnd* GetMDIClientAreaWnd() { return &m_wndClientArea; }
	void SetCurActiveAmdView(CAmindPDFView* pActiveView) { m_pCurActiveAmdView = pActiveView; }
	CAmindPDFView* GetCurActiveAmdView() { return m_pCurActiveAmdView; }
	CPDFAgentDlg* GetAgentDlg() const { return m_pAgentDlg; }
	void SetAgentDlg(CPDFAgentDlg* p) { m_pAgentDlg = p; }
	void SetToolPaneCmdTargetWnd(CWnd* pWnd) { m_wndToolPane.SetCmdTargetWnd(pWnd); }
	void SetCurPageToToolPane(int iPage, int nPageCount) { m_wndToolPane.SetCurPage(iPage, nPageCount); }
	void SetZoomFactor(float fScale) { m_wndToolPane.SetZoomFactor(fScale); }
	void OnZoom() { m_wndToolPane.OnZoom(); }
	void SetViewLayoutMode(int nMode) { m_wndToolPane.SetViewLayoutMode(nMode); }
	void ShowHomePage(BOOL bShow, BOOL bUpdateRecentList = FALSE);
	BOOL IsHomePageShow() { return m_bShowHomePage; }

	





	BOOL EnsureHomePage();

	



	void RepaintTitleBarIfPending();

	





	void RequestNcPaint();

	CString GetFindWhat();
	void SetFindWhat(const CString& csFind);
	void SetSelPages(const CString& csRange);
	void GetSelPages(CString& csRange);
	BOOL IsShowEditPagesMode() { return m_bShowEditPages; }
	void SetShowEditPagesMode(BOOL bEditMode) { m_bShowEditPages = bEditMode; }
	void UpdateAccountBtn(const CString& csUser);

	void SetLanuage(UINT uLanID);
	void SetCustomTitle();
	void StartCheckUpdate();

	void ShowFullScreen();
	void ExitFullScreen();
	BOOL IsFullScreen() { return m_bFullScreen; }
	CAmdEdt_PDFView* GetActivePDFView();

	










	CWnd* GetFloatHostView();

	



	CRect GetFloatHostToolBarPos(CWnd* pHost = NULL);
	
	BOOL GetFloatHostToolBarVisible(CWnd* pHost = NULL);
	CRect GetFloatHostToolBarContentRect(CWnd* pHost = NULL);
	CRect GetFloatHostFindRect(CWnd* pHost = NULL);
	CRect GetAiBtnPos();
	int GetCurSelGroup();
	void ShowToolBarSysMenu(int x_screen, int y_screen);
	




	CAmdEdt_ToolPane* GetToolPane() { return &m_wndToolPane; }
	void SetMainToolGroupChecked(UINT uGroupID);
	int GetBorderWidth() { return m_nFrameWidth; }
	void CenterMainToolsAtHorz(int x_screen);

	


















	void CenterToolGroupTabsToView(CAmdEdt_PDFView* pView);
	













	void RelayoutToolPane();
	void SwitchToTab(int iTab);

	void CreatePhotoView();
	void ClosePhotoView();
	void ShowPhotoView(BOOL bShow);

	
	void CreateCompareView(const CString& oldPath, const CString& newPath,
		const std::vector<compare::PageDiff>& pages,
		const std::vector<compare::PageRevision>& revisions,
		const compare::CompareOptions& opt,
		const compare::AiCompareResult* ai);
	void CloseCompareView();
	void ShowCompareView(BOOL bShow);
	afx_msg LRESULT OnCompareClose(WPARAM wParam, LPARAM lParam);

	
	
	
	
	
	
	
	
	
	
	void HideNonDocViews();
	void CloseNonDocView(CWnd* pWnd);


	








	BOOL IsDocViewShown();

	void SetMainToolPaneCanDraw(BOOL bDraw);

	void SetMDIActive(BOOL bCanActive) { m_bMDIActive = bCanActive; }
	BOOL CanMDIActive();
	
public:

	CAmdEdt_HomePage m_wndHome;
	CPhotoBookView* m_pPhotoBookView;
	CPDFAgentDlg* m_pAgentDlg;   
	CAmdEdt_CompareView* m_pCompareView;

public:
	BOOL IsTrailVersion() { return TRUE; }

public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL LoadFrame(UINT nIDResource, DWORD dwDefaultStyle = WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE, CWnd* pParentWnd = nullptr, CCreateContext* pContext = nullptr);
	virtual void ActivateFrame(int nCmdShow = -1);

public:
	virtual ~CMainFrame();
	virtual BOOL OnEraseMDIClientBackground(CDC* pDC);
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
	void SetRegisterBtnText(const CString& cs);
	void DleBuyNowBtn();
	void ShowVIPAccountDlg();
	void ShowInstallKeyDlg();
	void OnHasLicense();
	void OnAfterLogout();
	void OnLoginSuccess();

	
	
	
	
	
	
	
	
	
	
	
	void ApplyUiConfigFromCache();
	void ApplyUiConfigAsync();
	void ApplyUiConfigBody(const CStringA& aBody);

	






	afx_msg void OnMainMenuRestoreDefault();
	void StartUiConfigReset(int nIfRevision);

	afx_msg LRESULT OnUiConfigReady(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnUiConfigResetDone(WPARAM wParam, LPARAM lParam);

	





	afx_msg LRESULT OnPluginCheckReady(WPARAM wParam, LPARAM lParam);
	
	afx_msg LRESULT OnFirstRunCheck(WPARAM wParam, LPARAM lParam);
	
	afx_msg LRESULT OnHistoryLoaded(WPARAM wParam, LPARAM lParam);

	



	void LaunchAiBuilderPage(LPCTSTR pszNext);
	
	afx_msg void OnMainmenuAiCustom();
	
	afx_msg void OnMainmenuAiPlugin();
	
	afx_msg void OnMainmenuPlugins();

	





	afx_msg LRESULT OnLoginSucceeded(WPARAM wParam, LPARAM lParam);
	afx_msg void OnAccount();

	BOOL IsWxLogingDlgShowing() { return m_bWeixinLoginDlgShowing; }
	void SetWxLoginDlgShowing(BOOL bShowing) { m_bWeixinLoginDlgShowing = bShowing; }
	BOOL IsUpdating() { return m_bShowUpdating; }

	void ShowLoginDlg();
	void OnActiveChildFrame();
protected:  



	CAmdEdt_Rebar	m_wndReBar;
	BOOL m_bToolsColl;

	CAmdEdt_ToolPane m_wndToolPane;


	CWinThread* m_pCheckUpdateThread;
	CWinThread* m_pIsAlphaTestValideThread;
	
	
	CAlphaNoticeBar* m_pAlphaNotice;
	_UpdateInfo* m_pUpdateInfo;
	BOOL m_bShowUpdating;

	HBRUSH m_hBgBrush;

	BOOL m_bMDIActive;

protected:
	afx_msg BOOL OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnWindowManager();
	afx_msg void OnViewCustomize();
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg LRESULT OnNcPaintCoalesced(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnToolbarCreateNew(WPARAM wp, LPARAM lp);
	afx_msg void OnNcPaint();
	afx_msg void OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp);
	afx_msg LRESULT OnNcHitTest(CPoint point);
	afx_msg void OnGetMinMaxInfo(MINMAXINFO* lpMMI);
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
	afx_msg void OnCancelMode();
	afx_msg void OnUpdateMainTools(CCmdUI *pCmdUI);
	afx_msg LRESULT OnMainToolBtnPageNumChange(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMainToolBtnPageNumOver(WPARAM wParam, LPARAM lParam);
	afx_msg void OnHomePage();
	afx_msg void OnHelp();
	
	afx_msg void OnFileProperties();
	afx_msg void OnFilePrint();
	afx_msg void OnFeedback();
	afx_msg void OnSupport();
	afx_msg void OnUerGuid();
	afx_msg void OnAbout();

	afx_msg void OnPDF2Png();
	afx_msg void OnPDF2Jpeg();
	afx_msg void OnPDF2Bmp();
	afx_msg void OnPDF2Tiff();
	afx_msg void OnPDF2Gif();

	afx_msg void OnBuyNow();
	afx_msg LRESULT OnRestartProcess(WPARAM wParam, LPARAM lParam);
	afx_msg void OnViewLanEN();
	afx_msg void OnUpdateViewLanEN(CCmdUI* pCmdUI);
	afx_msg void OnViewLanEN_Indian();
	afx_msg void OnUpdateViewLanEN_Indian(CCmdUI* pCmdUI);
	afx_msg void OnViewLanFR();
	afx_msg void OnUpdateViewLanFR(CCmdUI* pCmdUI);
	afx_msg void OnViewLanDE();
	afx_msg void OnUpdateViewLanDE(CCmdUI* pCmdUI);
	afx_msg void OnViewLanIT();
	afx_msg void OnUpdateViewLanIT(CCmdUI* pCmdUI);
	afx_msg void OnViewLanES();
	afx_msg void OnUpdateViewLanES(CCmdUI* pCmdUI);
	afx_msg void OnViewLanES_Latin();
	afx_msg void OnUpdateViewLanES_Latin(CCmdUI* pCmdUI);
	afx_msg void OnViewLanPT();
	afx_msg void OnUpdateViewLanPT(CCmdUI* pCmdUI);
	afx_msg void OnViewLanPT_BR();
	afx_msg void OnUpdateViewLanPT_BR(CCmdUI* pCmdUI);
	afx_msg void OnViewLanDL();
	afx_msg void OnUpdateViewLanDL(CCmdUI* pCmdUI);

	afx_msg void OnViewLanChineseSimple();
	afx_msg void OnUpdateViewLanChineseSimple(CCmdUI* pCmdUI);
	afx_msg void OnViewLanChineseTW();
	afx_msg void OnUpdateViewLanTW(CCmdUI* pCmdUI);
	afx_msg void OnViewLanJP();
	afx_msg void OnUpdateViewLanJP(CCmdUI* pCmdUI);
	
	afx_msg void OnViewLanCZ();
	afx_msg void OnUpdateViewLanCZ(CCmdUI* pCmdUI);
	afx_msg void OnViewLanDansk();
	afx_msg void OnUpdateViewLanDansk(CCmdUI* pCmdUI);
	afx_msg void OnViewLanNorsk();
	afx_msg void OnUpdateViewLanNorsk(CCmdUI* pCmdUI);


	afx_msg void OnViewLanSvenska();
	afx_msg void OnUpdateViewLanSvenska(CCmdUI* pCmdUI);
	afx_msg void OnViewLanTR();
	afx_msg void OnUpdateViewLanTR(CCmdUI* pCmdUI);
	afx_msg void OnViewLanGreek();
	afx_msg void OnUpdateViewLanGreek(CCmdUI* pCmdUI);
	afx_msg void OnViewLanRussian();
	afx_msg void OnUpdateViewLanRussian(CCmdUI* pCmdUI);
	afx_msg void OnViewLanThai();
	
	afx_msg void OnViewLanDynamic(UINT nID);
	afx_msg void OnUpdateViewLanThai(CCmdUI* pCmdUI);

	afx_msg void OnAddWatermark();
	afx_msg void OnUpdateWatermark();
	afx_msg void OnRemoveWatermark();
	afx_msg void OnAddBackground();
	afx_msg void OnUpdateBackground();
	afx_msg void OnRemoveBackground();
	afx_msg void OnAddHeaderFooter();
	afx_msg void OnUpdateHeaderFooter();
	afx_msg void OnRemoveHeaderFooter();
	afx_msg void OnAddBates();
	afx_msg void OnUpdateBates();
	afx_msg void OnRemoveBates();
	afx_msg void OnCreateBlankDoc();
	afx_msg void OnCreateFromFile();

	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnDropFiles(HDROP hDropInfo);


	afx_msg void OnUpdateToolOpen(CCmdUI* pCmdUI);

	afx_msg void OnRecentList1();
	afx_msg void OnRecentList2();
	afx_msg void OnRecentList3();
	afx_msg void OnRecentList4();
	afx_msg void OnRecentList5();
	afx_msg void OnRecentList6();
	afx_msg void OnRecentList7();
	afx_msg void OnRecentList8();
	afx_msg void OnRecentList9();
	afx_msg void OnRecentList10();

	afx_msg void OnFileSaveToCloud();
	afx_msg void OnFileExportToImg();
	afx_msg void OnFileExportToMSWord();
	afx_msg void OnFileExportToPpt();
	afx_msg void OnFileExportToExcel();

	afx_msg void OnFileCreateBlankDoc();
	afx_msg void OnFileCreateFromWord();
	afx_msg void OnFileCreateFromExcel();
	afx_msg void OnFileCreateFromPPT();
	afx_msg void OnFileCreateFromOFD();
	afx_msg void OnFileCreateFromImg();
	afx_msg void OnFileCreateFromText();
	afx_msg void OnFileCreateFromScanner();
	afx_msg void OnFindText();

	afx_msg void OnActualSize();
	afx_msg void OnFitWidth();
	afx_msg void OnFitVisible();
	afx_msg void OnFitPage();
	afx_msg void OnFitHeight();

	afx_msg void OnDoubleLayerPdf();
	
	afx_msg void OnMainMenuAppearance();
	afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);
	afx_msg void OnSettingChange(UINT uFlags, LPCTSTR lpszSection);
	DECLARE_MESSAGE_MAP()

protected:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	void InitTitleBar();
	void OnSize_TitleBar(UINT nType, int cx, int cy);
	CAmdEdt_TitleBtn* GetTitleBtnByCmdID(int id);
	
	void OpenRecentList(int iItem);
public:
	afx_msg void OnMDIActivate(BOOL bActivate, CWnd* pActivateWnd, CWnd* pDeactivateWnd);
	
	afx_msg void OnSize(UINT nType, int cx, int cy);
	



	afx_msg void OnEnterSizeMove();
	afx_msg void OnExitSizeMove();

	



	afx_msg LRESULT OnFloatBarsSync(WPARAM wParam, LPARAM lParam);
	virtual void PreSubclassWindow();
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	afx_msg void OnWindowNext();
	afx_msg void OnMainmenuSetasdefaultpdfreader();
	afx_msg LRESULT OnGetUpdate(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnAlphaTestExpired(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnAlphaTestNotice(WPARAM wParam, LPARAM lParam);
	void LayoutAlphaNotice();
	afx_msg LRESULT OnStartInstall(WPARAM wParam, LPARAM lParam);
	BOOL IsMaximized() { return m_bWasMaximized; }
protected:
	BOOL m_bShowHomePage;
	BOOL m_bNcPaintPending;             
	BOOL m_bNcPaintQueued;              
	BOOL m_bPendingHomeConfig;          
	CStringArray m_arrPendingHomeParts;
	CStringArray m_arrPendingHomeNames;
	
	
	
	
	unsigned m_uUiConfigEpoch;
	int      m_nUiConfigRevision;
	int  m_nTitleHeight;
	int  m_nFrameWidth;
	Image *m_pBkImage;
	BOOL m_bNcLBtnDown;
	BOOL m_bNCTracking;
	BOOL m_bWasMaximized;
	BOOL m_bNCHovering;
	CRgn m_Rgn;
	

	CRect m_rcIcon;


	CAmdEdt_ToolBtnGroup* m_pTitleSysToolbar;
	CAmdEdt_ToolBtnGroup* m_pTitleAccountToolbar;
	CAmdEdt_TabMgr* m_pTabMgr;
	CAmdEdt_TitleBtn* m_pCurMouseOverBtn;

	CAmindPDFView* m_pCurActiveAmdView;
	CFont m_fontTitleBar;
	CFont m_fontTitleBar2;

	BOOL m_bShowEditPages;
	BOOL m_bWeixinLoginDlgShowing;

	CRect m_rectFramePrev;
	CRect m_rectFullScreenWindow;
	CRect m_rtNewChildFram;
	BOOL m_bFullScreen;
public:
	void RegisterPopbarToMainBtn(UINT uID, CWnd* pPopBar);
	void GetToolBtnRect(UINT uID, CRect& rcBtnWin);
	afx_msg void OnDestroy();
	afx_msg void OnClose();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnMeasureItem(int nIDCtl, LPMEASUREITEMSTRUCT lpMeasureItemStruct);
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
	afx_msg void OnNewfilebtnOpenfile();
	afx_msg void OnNewfilebtnCreateblankdocument();
	afx_msg void OnNewfilebtnCreatefrommsword();
	afx_msg void OnNewfilebtnCreatefrompowerpoint();
	afx_msg void OnNewfilebtnCreatefrommsexcel();
	afx_msg void OnNewfilebtnCreatefromimages();
	afx_msg void OnNewfilebtnCombinpdfs();
	afx_msg void OnTabmenuClosethistab();
	afx_msg void OnTabmenuPrintall();
	afx_msg void OnTabmenuPrint();
	afx_msg void OnShowNavCtrlPanel();
	afx_msg void OnUpdateNavCtrlPanel(CCmdUI* pCmdUI);
	afx_msg void OnUpdatePlaceSign(CCmdUI *pCmdUI);
	afx_msg void OnReadMode();
	afx_msg void OnEditPages();
	afx_msg void OnEditEdit();
	afx_msg void OnEditAnnots();
	afx_msg void OnEditConvert();
	afx_msg void OnEditSign();
	afx_msg void OnEditProtect();
	afx_msg void OnEditTools();
	
	
	afx_msg void OnAppExit();
};


