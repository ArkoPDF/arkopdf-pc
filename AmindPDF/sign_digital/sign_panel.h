#pragma once

#include "../Resource.h"
#include "sign_crypto.h"

#include <gdiplus.h>
#include <afxwin.h>
#include <vector>

class CAmdEdt_SignatureView;



class CSignaturePanelDlg : public CWnd
{
	DECLARE_DYNAMIC(CSignaturePanelDlg)
public:
	CSignaturePanelDlg(CWnd* pParent = NULL);
	virtual ~CSignaturePanelDlg();

	BOOL CreatePanel(CWnd* pParent);
	void Refresh(BOOL bForce = FALSE);

protected:
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	DECLARE_MESSAGE_MAP()

	CAmdEdt_SignatureView* Owner();
	void Layout(const CRect& rcClient);
	void Draw(Gdiplus::Graphics& g, CDC* pDC, const CRect& rcClient);
	void DrawCard(Gdiplus::Graphics& g, int index, const CRect& rc);
	void DrawEmpty(Gdiplus::Graphics& g, const CRect& rc);
	void DrawFooter(Gdiplus::Graphics& g, const CRect& rc);
	void Activate(int kind, int index);

	enum HitKind {
		HIT_NONE = 0,
		HIT_CLOSE,
		HIT_VERIFY,
		HIT_PROPS,
		HIT_LOCATE,
		HIT_VALIDATE,
		HIT_IDS
	};

	int HitTest(const CPoint& pt, int* pIndex);

	std::vector<DigitalSignatureItem> m_sigs;
	int m_nScroll;
	int m_nPressKind;
	int m_nPressIndex;
	int m_nHoverKind;
	int m_nHoverIndex;

	CRect m_rcClose;
	CRect m_rcSummary;
	CRect m_rcSection;
	CRect m_rcFooter;
	CRect m_rcValidate;
	CRect m_rcIds;
	std::vector<CRect> m_cardRects;
	std::vector<CRect> m_verifyRects;
	std::vector<CRect> m_propsRects;
	std::vector<CRect> m_locateRects;
	int m_nContentH;
};
