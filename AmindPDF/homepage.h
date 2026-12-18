#pragma once
#include "OleDropTargetEx.h"
#include "homepage_item.h"      
#include "./titlebar/mainfrm_titlebtns.h"
#include "./toolpane/filelistWnd.h"
#include "home/StarFileWnd.h"
#include "home/CloudFileWnd.h"
#include "home/FileMgrWnd.h"
#include "online/online.h"
class CAmdEdt_TitleBtn;
class CAmdEdt_ToolBtnGroup;
class CAmdEdt_MainToolGroup;

class COMBIN_DOC_INFO;
class CAmdEdt_ProgressPanel;

class CAmdEdt_HomePage;



class CAmdEdt_HomeQuikGroup : public CAmdEdt_ToolBtnGroup
{
public:
	CAmdEdt_HomeQuikGroup(CWnd* pParent, BOOL bVert);
	~CAmdEdt_HomeQuikGroup() {}
	virtual void LayoutBtns();
	void GetBtnSize(int& w, int &h) { w = m_btnW; h = m_btnH; }
protected:
	int m_btnW;
	int m_btnH;
};
class CAmdEdt_HomePage : public CWnd 
{
	DECLARE_DYNCREATE(CAmdEdt_HomePage)
public:
	CAmdEdt_HomePage();
	~CAmdEdt_HomePage();
	void UpdateRecentList();
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	CToolTipCtrl m_TipCtrl;
	
	void OnAfterLogout();
	CAmdEdt_FileListWnd* GetCurrentListWnd();

	
protected:	





	CAmdEdt_FileListWnd* m_pRecentListWnd;
	CAmdEdt_FileListWnd* m_pStarredWnd;
	CAmdEdt_FileListWnd* m_pCloudWnd;
	CAmdEdt_TitleBtn* HitTestBtns(const CPoint& point);
	
	CPoint m_ptLBtnDown;
	
	int m_nShowSubWindow;

	int m_nMinOpenBtnWidth;
	int m_nMinQuickBtnWidth;
	int m_nMinListItemWidth;

	
	CRect m_rcQuickAccess;
	CRect m_rcAllFile;

	
	
	
	CRect m_rcQuickPanel;
	CRect m_rcFilesPanel;

	
	CRect m_rcOpenBtnImg;
	CRect m_rcCreateBtnImg;
	IPDF_DIBitmap* m_pBmpOpenImage;
	IPDF_DIBitmap* m_pBmpCreateImage;

	
	
	
	
	
	
	
	
	
	
	CHomeItem m_items[HOME_ITEM_COUNT];

	CHomeItem&       Item(int i)       { return m_items[i]; }
	const CHomeItem& Item(int i) const { return m_items[i]; }

	CString m_csQuickAcc;
	CString m_csAllFiles;

	CString m_csOpenPDF;
	CString m_csOpenDesc;
	CString m_csCreatePDF;
	CString m_csCreateDesc;

	
	
	
	
	
	
	
	CString m_csSearch;

	
	int m_nListTop;
	int m_nListLeft;
	
	
	
	int m_nListItemWidth;
	
	
	
	
	
	
	
	

	void InitBtnsFromSkinMgr();
	void OffsetWidgets(int dx, int dy);
	void ShringkWidgets();
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	
	
	
	
	
	
	
	
	
	
	
	
	
	
	void ApplyHidden(const CStringArray& arrParts, const CStringArray& arrButtons);

private:
	
	void ApplyHomeHidden();
	BOOL IsHomePartHidden(LPCTSTR pszName) const;
	CStringArray m_arrHiddenParts;
	CStringArray m_arrHiddenButtons;

protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	
	afx_msg void OnBatchPrintTemp();
	
	
	afx_msg void OnPluginCmd(UINT nID);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);
	afx_msg void OnTools(UINT nID);
	afx_msg void OnCompressPDFs();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnShowRecentFiles();
	afx_msg void OnShowStarredFiles();
	afx_msg void OnShowCloudFiles();
	afx_msg void OnShowClassicFiles();

	






	void OnShowPhotoBook();
	

	DECLARE_MESSAGE_MAP()
	void OnBtnOpenFile();
public:
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);

	
	void OnShowFaPiao();
};

class CHomePageOpenBtn : public CAmdEdt_TitleBtn
{
public:
	CHomePageOpenBtn() {}
	virtual ~CHomePageOpenBtn() {}
	virtual void CalcSize(int& width, int& height, BOOL bShowTitle = TRUE);
	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWindDC);
	virtual void CreateButton(LPCTSTR lpszCaption, LPCTSTR lpszTip, LPRECT lpRect, 
		CWnd* pParent, CWnd* pTargetCmdWnd, const CString& csIconFile, UINT nID = 0);
};

class CHomePageToolBtn : public CAmdEdt_TitleBtn
{
public:
	CHomePageToolBtn() {}
	virtual ~CHomePageToolBtn() {}

	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC);
	virtual void CreateButton(LPCTSTR lpszCaption, LPCTSTR lpszTip, LPRECT lpRect,
		CWnd* pParent, CWnd* pTargetCmdWnd, const CString& csIconFile, UINT nID = 0);
	virtual void CalcSize(int& width, int& height, BOOL bShowTitle = TRUE);
};


class CHomePageQuikeToolBtn : public CAmdEdt_TitleBtn
{
public:
	CHomePageQuikeToolBtn() { m_pBGBmp = NULL; m_pTipFont = NULL; }
	virtual ~CHomePageQuikeToolBtn() {}
	void SetBgBmp(IPDF_DIBitmap* pBmp) { m_pBGBmp = pBmp; }
	void SetTipFont(CFont* pFont) { m_pTipFont = pFont; }
	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWindDC);
	
	virtual void CalcSize(int& width, int& height, BOOL bShowTitle = TRUE);
protected:
	IPDF_DIBitmap* m_pBGBmp;
	CFont* m_pTipFont;
};
