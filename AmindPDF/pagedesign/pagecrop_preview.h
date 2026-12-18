#pragma once

namespace Gdiplus { class Graphics; }
class IPDF_Page;
class IPDF_Matrix;
class IPDF_DIBitmap;

#define AMD_SPLIT_MAX_LINES 8
struct AmdSplitModel
{
	float fH[AMD_SPLIT_MAX_LINES];   
	int   nH;
	float fV[AMD_SPLIT_MAX_LINES];   
	int   nV;
	AmdSplitModel() : nH(0), nV(0) {}
	int  Blocks() const { return (nH + 1) * (nV + 1); }
	void Clear() { nH = 0; nV = 0; }
	void Reset(int nRows, int nCols);
	void Normalize();
	bool AddHSmart(float t, float gap);
	bool AddVSmart(float t, float gap);
	void RemoveH(int i);
	void RemoveV(int i);
};

class CAmdEdt_CropPrevView : public CWnd
{
public:
	CAmdEdt_CropPrevView();
	~CAmdEdt_CropPrevView();
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
	IPDF_Page* m_pPage;
	int m_nPages;

	void SetMargin(float top, float bottom, float left, float right);
	void GetCropSize(float& w, float& h);

	
	void SetSplitMode(BOOL bSplit);
	void ReloadPage(IPDF_Page* pPage);
	BOOL IsSplitMode() const { return m_bSplit; }
	void ResetSplit(int nRows, int nCols);
	AmdSplitModel& Split() { return m_split; }
	CRect GetPageRect() const { return m_rcPageView; }
protected:
	void CalcDisplayMatrix();
	void CalcPreviewRect();
	void DrawCropBox(CDC* pDC);

	IPDF_DIBitmap* m_pPrevBmp;
	IPDF_Matrix* m_pDisplayMatrix;
	CRect m_rcPageView;
	CRect m_rcCrop;

	CPoint m_ptLBtn;
	CPoint m_ptMove;
	BOOL m_bLBtn;
	int m_iDragRect;

	
	BOOL m_bSplit;
	AmdSplitModel m_split;
	int m_nDragH;
	int m_nDragV;
	int m_nHoverAdd;
	void GetAddRects(CRect& rcTop, CRect& rcLeft) const;
	int  HitTestAdd(CPoint pt) const;
	int  HitTestLine(CPoint pt, BOOL& bHorizontal) const;
	CRect GetRemoveRect(CPoint pt, BOOL bHorizontal, int i) const;
	int  HitTestRemove(CPoint pt, BOOL& bHorizontal) const;
	void DrawSplitOverlay(Gdiplus::Graphics& g, CDC* pDC);
	void NotifySplitChanged();

	float m_TopMargin;
	float m_BottomMargin;
	float m_LeftMargin;
	float m_RightMargin;
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);

	DECLARE_MESSAGE_MAP()
};