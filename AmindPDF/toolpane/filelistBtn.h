#pragma once
#include "../toolpane/maintoolpane_btns.h"
class CAmdEdt_FileListItem;

#define FILELISTITEM_PROCESSSTATE_WAIT			-1
#define FILELISTITEM_PROCESSSTATE_SUCESS		0
#define FILELISTITEM_PROCESSSTATE_PROCESSING	1
#define FILELISTITEM_PROCESSSTATE_FAIL			2

class IListDbClikedNotify
{
public:
	virtual void OnDbClick(CAmdEdt_FileListItem* pItem) = 0;
};

struct _FloatToolGroupBtn {
	int uCmdID;
	int uTitleID;
	UINT uTipID;
	LPCWSTR pszIcon;
};

class CAmdEdt_FileListItem : public CAmdEdt_TitleBtn
{
public:
	CAmdEdt_FileListItem();
	virtual ~CAmdEdt_FileListItem();
	virtual void SetRect(LPCRECT lpRect);
	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWindDC);
	virtual void LButtonDown(const CPoint& pt){}
	virtual void LButtonUp(const CPoint& pt){}
	virtual void MouseHover();
	virtual void MouseLeave();
	virtual void CreateButton(LPCTSTR lpszCaption, LPCTSTR lpszTip, LPRECT lpRect, CWnd* pParent, CWnd* pTargetCmdWnd, const CString& csIconFile, UINT nID = 0);
	
	
	
	void SetSimpleMode(BOOL bSimple) { m_bSimpleMode = bSimple; }
	CString GetFile() { return m_csFile; }
	virtual void SetFile(const CString& csFile);


























	void SetStarred(BOOL bStarred){ m_bStarred = bStarred; }
	BOOL IsStarred() { return m_bStarred; }

	void SetCloud(BOOL bCloud) { m_bCloud = bCloud; }
	BOOL IsCloud() { return m_bCloud; }

	void Invalidate();




	void SetShowDate(BOOL bShow) { m_bShowDate = bShow; }
	void SetFileSize(const CString& csSize) { m_csFileSize = csSize; }
	CString GetFileSize() { return m_csFileSize; }
	void SetFileLastModifiedData(const CString& csData) { m_csLastModifiedDate = csData; }
	CString GetFileLastModifiedDate() { return m_csLastModifiedDate; }
	void SetFileID(const CString& csID) { m_csFileID = csID; }
	CString GetFileID() { return m_csFileID; }
	void SetMoreBtnHov(BOOL bHov) { m_bHoverignMoreBtn = bHov; }
	BOOL IsMoreBtnHov() { return m_bHoverignMoreBtn; }
	BOOL IsPtInMoreBtn(const CPoint& pt) { return m_rcMoreBtn.PtInRect(pt); }
	UINT GetMoreBtnMenuID() { return m_uMoreMenuID; }
	void SetMoreBtnMenuID(UINT uID) {
		m_uMoreMenuID = uID;
	}
	BOOL IsPtInStarBtn(const CPoint& pt) { return m_rcStarBtn.PtInRect(pt); }
	BOOL IsStarBtnHov() { return m_bHoverignStarBtn; }
	void SetStarBtnHov(BOOL bHov) { m_bHoverignStarBtn = bHov; }
	void GetProgPos(int& left, int& right) { left = m_xProgLeft; right = m_xProgRight; }
protected:
	void Layout();
	
	BOOL m_bSimpleMode;
	CString m_csFile;
	CRect m_rcMoreBtn;
	BOOL m_bHoverignMoreBtn;

	CRect m_rcStarBtn;
	BOOL m_bHoverignStarBtn;

	


	BOOL m_bStarred;
	BOOL m_bCloud;

	BOOL m_bShowDate;
	






	CString m_csLastModifiedDate;
	CString m_csFileSize;
	CString m_csFileID;

	UINT m_uMoreMenuID;
	BOOL m_bShowFloatBtns;
	int m_xProgLeft;
	int m_xProgRight;
};

class CAmdEdt_FileListIcon : public CAmdEdt_FileListItem
{
public:
	CAmdEdt_FileListIcon();
	virtual ~CAmdEdt_FileListIcon();

	virtual void SetRect(LPCRECT lpRect);
	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWindDC);
	virtual void LButtonDown(const CPoint& pt) {}
	virtual void LButtonUp(const CPoint& pt) {}
	virtual void MouseHover();
	virtual void MouseLeave();
	virtual void CreateButton(LPCTSTR lpszCaption, LPCTSTR lpszTip, LPRECT lpRect, CWnd* pParent, CWnd* pTargetCmdWnd, const CString& csIconFile, UINT nID = 0);
	

	void SetThumbModeMoreBtnIcon(IPDF_DIBitmap* pBmp) { m_pBmpIconMoreBtn = pBmp; }
protected:
	void LoadThumbBmp();
	IPDF_DIBitmap* m_pPageThumbBmp;
	IPDF_DIBitmap* m_pBmpIconMoreBtn;

	CRect m_rcCloudIcon;
	CRect m_rcDate;
	CRect m_rcFileSize;
	CRect m_rcTitle;
};

class CAmdEdt_FileClassicBtn : public CAmdEdt_FileListItem
{
public:
	CAmdEdt_FileClassicBtn(){}
	virtual ~CAmdEdt_FileClassicBtn(){}

	virtual void SetRect(LPCRECT lpRect){m_rect = *lpRect; }
	virtual void DrawButton(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWindDC);
	virtual void LButtonDown(const CPoint& pt) {}
	virtual void LButtonUp(const CPoint& pt) {}
	virtual void MouseHover();
	virtual void MouseLeave();
	virtual void CreateButton(LPCTSTR lpszCaption, LPCTSTR lpszTip, LPRECT lpRect, CWnd* pParent, CWnd* pTargetCmdWnd, const CString& csIconFile, UINT nID = 0);
	
protected:
	
};

#define FILE_LIST_MODE_ITEM      0
#define FILE_LIST_MODE_ICON      1
class CAmdEdt_FileListGroup : public CAmdEdt_ToolBtnGroup
{
public:
	CAmdEdt_FileListGroup(CWnd* pParent, BOOL bVert);
	virtual ~CAmdEdt_FileListGroup();

	int GetListMode() { return m_nListMode; }
	void SetListMode(int nMode, BOOL bReLayout);
	virtual void LayoutBtns();
	virtual void SetRect(CRect& rect, BOOL bVCenterBtns);
	virtual void DrawBtns(Gdiplus::Graphics&  graphics, CDC* pDC, IPDF_WindowsDevice* pWinDC);
	void GetColumnPos(int& x_name, int& x_date, int& x_size);
	void SetItemHeight(int h) { m_nItemHeight = h; }
	int CountTotalItemHeight();

	void MoveUp(CAmdEdt_FileListItem* pItem);
	void MoveDown(CAmdEdt_FileListItem* pItem);
	void MoveTop(CAmdEdt_FileListItem* pItem);

	void SetBtnSize(int w, int h) { m_btnWidth = w; m_btnHeight = h; }

	void DeleteItem(CAmdEdt_FileListItem* pItem);
	void SetBgClr(COLORREF clr, COLORREF clrSel, COLORREF clrHover) 
	{
		m_clrBg = clr; m_clrBgSel = clrSel; m_clrBgHover = clrHover;
	}
	void SetItemSpaceV(int space) { m_nSpaceV = space; }
protected:
	int m_nListMode;
	int m_nItemHeight;
	int m_btnWidth;
	int m_btnHeight;
	int m_nSpaceV;

	COLORREF m_clrBg;
	COLORREF m_clrBgSel;
	COLORREF m_clrBgHover;
};


class CAmdEdt_FileListToolMoreBtn : public CAmdEdt_TitleBtn
{
public:
	CAmdEdt_FileListToolMoreBtn();
	virtual ~CAmdEdt_FileListToolMoreBtn();

	virtual void LButtonDown(const CPoint& pt);
	virtual void LButtonUp(const CPoint& pt);
	BOOL m_bShowStarItem;
	int m_nCloudFileState;
};

class CAmdEdt_CloudFileListItem : public CAmdEdt_FileListItem
{
public:
	CAmdEdt_CloudFileListItem() {}
	virtual ~CAmdEdt_CloudFileListItem() {}

	virtual void SetFile(const CString& csFile);
};

class CAmdEdt_CloudFileListIcon : public CAmdEdt_FileListIcon
{
public:
	CAmdEdt_CloudFileListIcon() {}
	virtual ~CAmdEdt_CloudFileListIcon() {}

	virtual void SetFile(const CString& csFile);
};
