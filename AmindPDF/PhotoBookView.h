#pragma once
#include "resource.h"
#include <list>
#include <vector>
using namespace std;

class CAmdEdt_ScrollBar;
class CPhotoPageSettingsDlg;

class CPhotoPageSizeDlg : public CDialogEx
{
public:
	CPhotoPageSizeDlg(CWnd* pParent = nullptr);   
	virtual ~CPhotoPageSizeDlg();
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	CRect m_rcParentCmb;
	void SetSel(int iSel) { m_iSelItem = iSel; }
	void GetSelPaperSize(int& iSize, CString& csSize, int& w, int & h);
	void SetPaperSize(int w, int h) {
		m_fW = w; m_fH = h;
	}
	
	enum { IDD = IDD_PHOTOPAGES};
	virtual void OnOK();
protected:
	LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();
	afx_msg void OnPaint();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	DECLARE_MESSAGE_MAP()

	void GetCurrentSel(int& iSize, CString& csSize, int& page_width, int& page_height);
	int m_fW;
	int m_fH;
	CString m_csCurItemTitle;
protected:
	UINT m_uStatus;
	HBRUSH m_hBg;
	int m_iSelItem;
	int m_iHovItem;
	
};

class CPhotoPageSettingsDlg : public CDialogEx
{
public:
	CPhotoPageSettingsDlg(CWnd* pParent = nullptr);   
	virtual ~CPhotoPageSettingsDlg();
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	
	
	enum { IDD = IDD_PHOTOSETTINGS};
	virtual BOOL DestroyWindow();
	void OnPaperChanged(int iPaper, const CString& csItem, int w, int h);
protected:
	LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL OnInitDialog();
	
	afx_msg void OnPaint();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	DECLARE_MESSAGE_MAP()
protected:
	UINT m_uStatus;
	CPoint m_ptLBtnDown;
	HBRUSH m_hBg;
	IPDF_DIBitmap* m_pCheckBmp;

	CRect m_rcCmbPageSize;
	BOOL m_bInCmbPageSize;
	CString m_csCurPageSize;
	int m_iPageSize;
	int m_paperW = 0;
	int m_paperH = 0;

	int m_iSelLayout;

	CRect m_rcStyle1;
	BOOL m_bInStyle1;
	CRect m_rcStyle2;
	BOOL m_bInStyle2;
	CRect m_rcStyle3;
	BOOL m_bInStyle3;
	CRect m_rcStyleDemo1;
	CRect m_rcStyleDemo2;
	CRect m_rcStyleDemo3;

	void _DrawLayoutModes(Gdiplus::Graphics& g, IPDF_WindowsDevice* pWinDC);
	void OnClickCmbPageSize();
};


enum PaperType
{
	PAPER_LETTER,
	PAPER_LETTER_H,
	PAPER_PORTRAIT,
	PAPER_A4,
	PAPER_A5,
	PAPER_CUSTOM
};


struct PhotoLayout
{
	float x;        
	float y;
	float width;    
	float height;
};


struct PageMargins
{
	float top = 45.0f;   
	float bottom = 45.0f;   
	float left = 36.0f;   
	float right = 36.0f;   
};


struct PreviewScaleResult
{
	float scale;
	float previewW;
	float previewH;
};

struct PhotoNode
{
	CString m_csFile;		
	int m_nHVMode;			

	
	PhotoNode* m_pPrev;
	PhotoNode* m_pNext;
	Gdiplus::Image* m_pImg;
	Gdiplus::Bitmap* m_pSmallImg;
	Gdiplus::Bitmap* m_pPreviewImg;
	
	PhotoNode() : m_pPrev(NULL), m_pNext(NULL), m_nHVMode(1), 
		m_pImg(NULL), m_pSmallImg(NULL), m_pPreviewImg(NULL){}
	PhotoNode(CString file, int hv) : m_csFile(file), m_nHVMode(hv), m_pPrev(NULL),
		m_pNext(NULL), m_pImg(NULL), m_pSmallImg(NULL), m_pPreviewImg(NULL) {}
	~PhotoNode() {
		if (m_pImg) {
			delete m_pImg;
		}
		if (m_pSmallImg) {
			delete m_pSmallImg;
		}
		if (m_pPreviewImg) {
			delete m_pPreviewImg;
		}
	}
	void LoadImg();
	CRect m_rcPos;
};


class CThumbPage
{
public:
	CThumbPage(PaperType paperType, int cols, int rows);
	~CThumbPage();
	CRect m_rcPage;

	
	list<PhotoNode*>& GetPhotos() { return m_lstPhotos; }
public:
	list<PhotoNode*> m_lstPhotos;	
	int m_nPageIndex;				
	static constexpr float DEFAULT_RATIO_VERTICAL = 5.0f / 7.0f;  
	static constexpr float DEFAULT_RATIO_HORIZONTAL = 7.0f / 5.0f;
public:
	void CalculateLayout(const PageMargins& margins = PageMargins(),
		float hSpacing = 6.0f,  
		float vSpacing = 6.0f   
	);
	
	
	void GetPaperSize(float& w, float& h) const
	{
		w = m_paperW;
		h = m_paperH;
	}
	void SetPaperSize(float w, float h) {
		m_paperW = w;
		m_paperH = h;
	}

	
	void SetPhotoRatio(float ratio)
	{
		m_photoRatio = ratio;
	}
	

	void DrawThumbnailImage(Gdiplus::Graphics& g, int xStart, int yStart, int targetWidth, int targetHeight);
protected:
	
	
	PreviewScaleResult CalculatePreviewScale(float containerW, float containerH)
	{
		PreviewScaleResult res;
		float paperRatio = m_paperW / m_paperH;
		float containerRatio = containerW / containerH;

		if (containerRatio > paperRatio)
		{
			res.scale = containerH / m_paperH;
		}
		else
		{
			res.scale = containerW / m_paperW;
		}

		res.previewW = m_paperW * res.scale;
		res.previewH = m_paperH * res.scale;
		return res;
	}

	PaperType m_paper;
	int       m_cols = 1;
	int       m_rows = 1;
	float     m_photoRatio;  

	float     m_paperW = 0.0f;
	float     m_paperH = 0.0f;

	std::vector<PhotoLayout> m_lsLayouts;
	
	
};


class CPhotoBookView : public CWnd 
{
public:
	CPhotoBookView();
	~CPhotoBookView();
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	void DeletePhotos(list<PhotoNode*>& ls);
	void OnPaperChange(int iPaper, int w, int h);
	void OnPhotoLayoutChanged(int cols, int rows);
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	DECLARE_MESSAGE_MAP()
protected:
	void AddPhotos();
	void LayoutPhotos();
	
	void GeneratePages();
	void LayoutPages();
	int CountImages();
	void GetPageSize(PaperType ePaper, float& ptW, float& ptH);
	void CreatePhotoBook();
	

	
	void SelectPhoto(PhotoNode* pNode, BOOL bCtrl);
	void DeleteSelectedPhotos();
	void MovePhoto(PhotoNode* pInsertAfterNode, BOOL bInsertAtHeader);

	void DeletePageAt(CPoint point);
	void DeletePhotoAt(CPoint point);
	void DeletePhoto(PhotoNode* pNode);
protected:
	CAmdEdt_ScrollBar* m_pVScrollBar;
	CAmdEdt_ScrollBar* m_pHScrollBar;
	CPhotoPageSettingsDlg* m_pSettingsDlg;
	IPDF_DIBitmap* m_pBmpEmpty;
	IPDF_DIBitmap* m_pBmpPlus;
	IPDF_DIBitmap* m_pBmpPlusHov;
	IPDF_DIBitmap* m_pBmpPrevViewDel;
	IPDF_DIBitmap* m_pBmpPhotoDel;
	int m_nMaxWidth;
	int m_nMaxPagesHeight;
	UINT m_uStatus;
	CPoint m_ptLBtnDown;
	CRect m_rcRight;
	CRect m_rcToolArea;
	CRect m_rcPhotoArea;
	CRect m_rcPreView;

	BOOL _IsImgEmpty();
	void _CalcEmptyEmlements();
	void _CalcRightEmlements();
	void _DrawEmpty(Gdiplus::Graphics& g, IPDF_WindowsDevice* pWinDC);
	void _DrawRight(Gdiplus::Graphics& g, CDC* pDC, IPDF_WindowsDevice* pWinDC);
	void SetScrolls();
	void ScrollToLeft();
	void ScrollToRight();
	void GetInsertPos(CPoint point);
	CRect m_rcEmptyImg;
	CRect m_rcEmptyTitle;
	CRect m_rcEmptyDesc;
	CRect m_rcBtnAdd;
	BOOL m_bInAddBtn;
	CRect m_rcBtnApply;
	BOOL m_bInApplyBtn;
	CRect m_rcPreviewTitle;
	CRect m_rcBtnPrevDel;
	CRect m_rcBtnPhotoDel;
	CRect m_rcInsertPos;

	CString m_csEmptyTitle;
	CString m_csEmptyDesc;
	CString m_csAddImgs;
	CString m_csApply;
	CString m_csImgs;
	CString m_csDragTip;
	CString m_csPreView;

protected:
	
	PhotoNode* m_pPhotoHead;
	
	list<PhotoNode*> m_lstSelected;
	PhotoNode* m_pInsertAfterNode;

	
	vector<CThumbPage*> m_vPages;

	CThumbPage* m_pCurHovPage;
	PhotoNode* m_pCurHovNode;
	
	int m_nRows;		
	int m_nCols;		
	PaperType m_nPaper;
	CSize m_customPaper;
	
	int m_nScrollOffset;
	
	int m_nPreviewScrollOffset;
	
	BOOL m_bDragging;
	CPoint m_ptDraging;
	
};