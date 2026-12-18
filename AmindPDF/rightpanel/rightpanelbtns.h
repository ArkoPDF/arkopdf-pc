#pragma once
#include "../titlebar/mainfrm_titlebtns.h"

class CAmdEdt_TextFormatBtn;
class CAmdEdt_TextFormatGroup;
#define WM_SETCURCOLOR WM_USER + 121


class CAmdEdt_TextFormatBtn : public CAmdEdt_TitleBtn
{
public:
	CAmdEdt_TextFormatBtn();
	virtual ~CAmdEdt_TextFormatBtn();
	
	
	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC);
	virtual void CalcSize(int& width, int& height, BOOL bShowTilte = TRUE);
	virtual void LButtonDown(const CPoint& pt);
	virtual void LButtonUp(const CPoint& pt);
};

class CAmdEdt_TextFormatGroup : public CAmdEdt_ToolBtnGroup
{
public:
	CAmdEdt_TextFormatGroup(CWnd* pParent, BOOL bVert);
	virtual ~CAmdEdt_TextFormatGroup() {}
	virtual void DrawBtns(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC);
	BOOL m_bDrawBorder;

	void SetBkClr(COLORREF clrSelBk, COLORREF crlHoverBk, COLORREF clrNormalBK = RGB(255,255,255));
protected:
	COLORREF m_clrSelBK;
	COLORREF m_clrHoverBK;
	COLORREF m_clrNormalBK;
};
class CAmdEdt_ColorBtn : public CAmdEdt_TitleBtn
{
public:
	CAmdEdt_ColorBtn();
	virtual ~CAmdEdt_ColorBtn();
	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC);
	virtual void CalcSize(int& width, int& height, BOOL bShowTilte = TRUE);
	




	void SetTransparence(BOOL bTrans) { m_bTrans = bTrans; }
	BOOL IsTransparence() { return m_bTrans; }
	void SetClr(COLORREF clr) { m_Clr = clr; }
	COLORREF GetClr() { return m_Clr; }
	int m_nInnerSize;
	BOOL m_bFillState;
protected:
	COLORREF m_Clr;
	BOOL m_bTrans;
};
class CAmdEdt_ColorSelBtn : public CAmdEdt_ColorBtn
{
public:
	CAmdEdt_ColorSelBtn();
	virtual ~CAmdEdt_ColorSelBtn();
	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC);
	virtual void CalcSize(int& width, int& height, BOOL bShowTilte = TRUE);
	virtual void LButtonDown(const CPoint& pt);
	virtual void LButtonUp(const CPoint& pt);

	CRect GetDropBtnRect();
	CWnd* m_pCancelModeWnd;
protected:
	
};

class CAmdEdt_ImgEditBtn : public CAmdEdt_TitleBtn
{
public:
	CAmdEdt_ImgEditBtn();
	virtual ~CAmdEdt_ImgEditBtn();


	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC);
	void SetBorderInfo(BOOL bRound, BOOL bDrawBorder) { m_bRound = bRound; m_bDrawBorder = bDrawBorder; }




protected:
	BOOL m_bRound;
	BOOL m_bDrawBorder;
};
