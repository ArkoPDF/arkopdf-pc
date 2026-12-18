#pragma once
#include <afxtempl.h>
#include <map>
#include <Gdiplus.h>
using namespace Gdiplus;

class CMainFrame;
class CThumbBaseDlg;
class CAmdEdt_TitleBtn;
class CAmdEdt_ToolBtnGroup;
class CAmdEdt_CmdUI;
class IPDF_DIBitmap;
class IPDF_WindowsDevice;
using namespace Gdiplus;
#define BTN_DROP_WIDTH 12

typedef void(*_ShowBtnMenu)(void*, int x, int y);
class CAmdEdt_CmdUI : public CCmdUI
{
public:
	CAmdEdt_CmdUI(CAmdEdt_TitleBtn* pBtn);
	~CAmdEdt_CmdUI();

	virtual void Enable(BOOL bOn = TRUE);
	virtual void SetCheck(int nCheck = 1);   
	virtual void SetRadio(BOOL bOn = TRUE);
	virtual void SetText(LPCTSTR lpszText);
private:
	CAmdEdt_TitleBtn* m_pBtn;
};

#define TOOLBTN_POPBAR_NOPOP					0
#define TOOLBTN_POPBAR_POP_HOVER				0x01 
#define TOOLBTN_POPBAR_POP_CHECKANDHOVER		0x02 
#define TOOLBTN_POPBAR_POP_LBTNUP				0x04 

class CAmdEdt_TitleBtn
{
public:
	CAmdEdt_TitleBtn();

	virtual ~CAmdEdt_TitleBtn();
	virtual CAmdEdt_ToolBtnGroup* GetSubBtns() { return NULL; }
	void SetMenuID(int nID) { m_MenuID = nID; }
	virtual void SetRect(LPCRECT lpRect);
	void GetRect(LPRECT lpRect) { *lpRect = *m_rect; }
	BOOL PtInButton(const CPoint& point) { return m_rect.PtInRect(point); }
	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWindDC);
	virtual void CreateButton(LPCTSTR lpszCaption, LPCTSTR lpszTip, LPRECT lpRect, CWnd* pParent, CWnd* pTargetCmdWnd, const CString& csIconFile, UINT nID = 0);
	virtual void CalcSize(int& width, int& height, BOOL bShowTitle = TRUE);
	int GetDropAreaWidth();
	




	void SetDropAreaWidth(int w) { m_nDropAreaWidth = w; }
	void EnableButton(BOOL bEnable);
	void SetCheck(BOOL bCheck);
	BOOL IsCheck() { return m_bCheck; }
	BOOL IsPressed() { return m_bPressed; }
	void SetPressed(BOOL b) { m_bPressed = b; }
	void SetIgnorCheck(BOOL bIgnor = TRUE) { m_bIgnorCheck = bIgnor; }
	UINT GetCmdID() { return m_nCmdID; };
	void DoCommand();
	void DoUpdate();
	virtual void LButtonDown(const CPoint& pt);
	virtual void LButtonUp(const CPoint& pt);
	virtual void MouseHover();
	virtual void MouseLeave();
	virtual void ShowMenu(const CPoint& pt);
	void GetImgSize(int& width, int& height);
	void GetText(CString& cs) { cs = m_csText; }
	void GetTextSize(int& width, int& height);
	void SetText(const CString& csText) { m_csText = csText; }
	void SetTip(const CString& csTip) { m_csTip = csTip; }
	CString GetTip() { return m_csTip; }
	void SetCmdTargetWnd(CWnd* pWnd);
	CWnd* GetCmdTargetWnd() { return m_pCmdTargetWnd; }
	CWnd* GetParentWnd() { return m_pParent; }
	



	void SetParentWnd(CWnd* pParent) { m_pParent = pParent; }

	void SetBmpWidth(int width, int height) {
		m_nBmpWidth = width; m_nBmpHeight = height;
	}
	void SetBmps(IPDF_DIBitmap* pBmp, IPDF_DIBitmap* pColdBmp=NULL, IPDF_DIBitmap* pSelBmp = NULL) {
		m_pBmp = pBmp;
		m_pColdBmp = pColdBmp;
		m_pSelBmp = pSelBmp;
	}
	void SetNormalBmp(IPDF_DIBitmap* pBmp){ m_pBmp = pBmp; }

	












	void SetThemeTintedBmps(IPDF_DIBitmap* pBmp, IPDF_DIBitmap* pSelBmp);
	void SyncThemeTint(BOOL bForce = FALSE);

	
	
	
	IPDF_DIBitmap* GetNormalBmp() { return m_pBmp; }
	void SetSep(BOOL bSep) { m_bSep = bSep; }
	BOOL IsSep() { return m_bSep; }
	void SetTextClr(Color clr) { m_clrText = clr; }
	void SetTextHoverClr(Color clr) { m_clrHoverText = clr; }
	void SetTextSelClr(Color clr) { m_clrSelText = clr; }
	void SetTitleFont(CFont* pFont) {  }
	void SetShouMenuFunc(_ShowBtnMenu pFunc) { m_pFuncShowMenu = pFunc; }
	virtual BOOL IsVisible() { return m_bVisible; }
	virtual void SetVisible(BOOL bVisible) { m_bVisible = bVisible; }
	void SetMarginH(int nMargin) { m_nMarginH = nMargin; }
	void SetMarginV(int nMargin) { m_nMarginV = nMargin; }
	
	void SetHovering(BOOL bHov) { m_bHovering = bHov; if (!bHov) m_bHoverDrop = FALSE; }
	BOOL IsHovering() {return m_bHovering;}
	void SetIconTextSpace(int nSpace) { m_nIconTextSpace = nSpace; }
	BOOL IsDropDownBtn() { return (m_MenuID > 0) || NULL != m_pFuncShowMenu; }

	void ShowTitle(BOOL bShow) { m_bShowTitle = bShow; }
	virtual void LockSubWnd() {}
	virtual void UnLockSubWnd() {}
	BOOL m_bTransparent;
	BOOL m_bShowMenuInMainFrame;
	BOOL m_bShowMenuInTitleBar;
	void SetShowDropArrow(BOOL bShowDropArrow);

	


















	void SetSplitBtn(BOOL bSplitBtn) { m_bSplitBtn = bSplitBtn; }
	BOOL IsSplitBtn() { return m_bSplitBtn; }

	



	IPDF_DIBitmap* GetIconBitmap(BOOL bHover, BOOL bSel)
	{
		
		
		if (m_bThemeTint) SyncThemeTint();
		if (bSel && m_pSelBmp != NULL) return m_pSelBmp;
		if (bHover && m_pHilightBmp != NULL) return m_pHilightBmp;
		return m_pBmp;
	}
	int GetIconWidth() const { return m_nBmpWidth; }
	int GetIconHeight() const { return m_nBmpHeight; }
	BOOL IsCheck() const { return m_bCheck; }
	BOOL IsHovering() const { return m_bHovering; }
	Gdiplus::Color GetSelBg() const { return m_clrSelBg; }
	Gdiplus::Color GetHoverBg() const { return m_clrHoveringBg; }
	
	BOOL IsPtInDropArea(const CPoint& pt);
	
	BOOL IsDropPressed() { return m_bDropPressed; }

	








	void SetHoverDrop(BOOL bHoverDrop);
	BOOL IsHoverDrop() { return m_bHoverDrop; }
	
	BOOL IsSplitHover() { return m_bSplitBtn && m_bHovering && !m_bCheck; }
	
	CRect GetHoverZoneRect();
	





	CRect GetIconZoneRect();

	void SetPopBar(CWnd* pBar) { m_pWndPopBar = pBar; }
	void HidePopBar() { if (m_pWndPopBar) m_pWndPopBar->ShowWindow(SW_HIDE); }
	
	void SetPopOnly(BOOL bPopOnly) { m_bPopOnly = bPopOnly; }
	BOOL IsShowPopBarBtn() { return m_pWndPopBar != NULL; }
	void SetPopFlag(int nFlag) { m_nPopupFlag = nFlag; }
	void SetBgClr(Color clr) { m_clrBg = clr; }
	void SetSelBgClr(Color clr) { m_clrSelBg = clr; }
	void SetHoveringBg(Color clr) { m_clrHoveringBg = clr; }
	void AddDelMenuItem(UINT uID) { m_arrDelMenuItems.Add(uID); }
	void SetFontStyle(float emSize, Gdiplus::FontStyle eStyle)
	{
		m_fFontSize = emSize;
		m_eFontStyle = eStyle;
	}
	void SetUnderLineBottom(int y) { m_nBottom = y; }
protected:
	CRect	m_rect;
	int m_nDropAreaWidth;   
	IPDF_DIBitmap* m_pBmp;
	IPDF_DIBitmap* m_pHilightBmp;
	IPDF_DIBitmap* m_pSelBmp;
	IPDF_DIBitmap* m_pColdBmp;
	
	
	BOOL	m_bThemeTint;
	IPDF_DIBitmap* m_pTintSrcN;
	IPDF_DIBitmap* m_pTintSrcS;
	IPDF_DIBitmap* m_pTintOwnN;
	IPDF_DIBitmap* m_pTintOwnS;
	DWORD	m_uTintClrN;
	DWORD	m_uTintClrS;

	int		m_nCmdID;
	BOOL	m_bHovering;
	BOOL	m_bPressed;
	BOOL	m_bDisabled;
	BOOL	m_bPopOnly;
	BOOL	m_bCheck;
	CWnd*	m_pCmdTargetWnd;
	CWnd*	m_pParent;
	CString m_csText;
	CString m_csTip;
	int m_MenuID;
	BOOL m_bSep;
	BOOL m_bIgnorCheck;
	CUIntArray m_arrDelMenuItems;
	CAmdEdt_CmdUI m_cmdUI;
	_ShowBtnMenu m_pFuncShowMenu;

	int m_nBmpWidth;
	int m_nBmpHeight;
	Color m_clrText;
	Color m_clrHoverText;
	Color m_clrSelText;
	Color m_clrHoveringBg;
	Color m_clrBg;
	Color m_clrSelBg;
	
	CFont* m_pFont;
	
	BOOL m_bVisible;
	int m_nMarginH;
	int m_nMarginV;
	int m_nIconTextSpace;
	BOOL m_bShowTitle;
	BOOL m_bShowDropArrow;
	
	BOOL m_bSplitBtn;
	
	BOOL m_bDropPressed;
	
	BOOL m_bHoverDrop;
	
	
	
	BOOL m_bSkipBaseBg;

	CWnd* m_pWndPopBar;
	int m_nPopupFlag;
	CThumbBaseDlg* m_pDlg;
	float m_fFontSize;
	Gdiplus::FontStyle m_eFontStyle;
	int m_nBottom;
};

class CAmdEdt_ToolBtnGroup
{
public:
	CAmdEdt_ToolBtnGroup(CWnd* pParent, BOOL bVert);
	virtual ~CAmdEdt_ToolBtnGroup();

	void SetStartPos(const CPoint& point, BOOL bLayout);
	
	void AddBtn(CAmdEdt_TitleBtn* pBtn, UINT nID=0);
	virtual void LayoutBtns();
	CRect GetRect();
	virtual void SetRect(CRect& rect, BOOL bVCenterBtns);
	BOOL IsPointInGroup(const CPoint& point);
	CAmdEdt_TitleBtn* GetBtn(const CPoint& point);
	int GetBtnCount();
	CAmdEdt_TitleBtn* GetBtn(int index);
	CAmdEdt_TitleBtn* GetBtnByCmdID(int cmd);
	virtual void DrawBtns(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC);
	void Offset(int dx, int dy);
	void SetBtnSpace(int nSpace) { m_nBtnSpace = nSpace; }
	virtual void SetVisible(BOOL bVisible);
	virtual BOOL IsVisible() { return m_bVisible; }

	














	void SetGroupVisible(BOOL bVisible) { m_bVisible = bVisible; }
	void SetInnerMargin(int nMargin) { m_nBtnInnerMargin = nMargin; }
	void RemoveAt(int iBtn) { m_arrBtns.RemoveAt(iBtn); }
	void RemoveBtn(CAmdEdt_TitleBtn* pBtn);
	
	
	
	
	void ApplyHidden(const CStringArray& arrNames, CStringArray* pArrUnknown = NULL);

	













	void CleanupSeparators();
	void ShowTitle(BOOL bShow, BOOL bCalcLayout = TRUE);
	virtual void LockSubWnd();
	virtual void UnLockSubWnd();

	void SetFixedBtnSize(int w, int h) 
	{
		m_bFixedBtnSize = TRUE; m_szBtn = CSize(w, h);
	}
	void SetFixedWidth(int w) { m_bFixedWidth = TRUE; m_nFixedWidth = w; }
	void DeflateBtns(int dx, int dy);
	
protected:
	CTypedPtrArray <CPtrArray, CAmdEdt_TitleBtn*> m_arrBtns;
	CPoint m_ptStart;
	CRect m_rect;
	BOOL m_bVert;
	CWnd* m_pParent;
	int m_nBtnSpace;
	BOOL m_bVisible;
	int m_nBtnInnerMargin;
	BOOL m_bShowTitle;
	BOOL m_bFixedBtnSize;
	CSize m_szBtn;
	BOOL m_bFixedWidth;
	int m_nFixedWidth;



};










LPCSTR AmdUiNameFromCmdID(UINT nCmdID);













BOOL AmdUiCmdIDFromName(LPCSTR pszName, UINT& nCmdID);
