#pragma once

#include "../Resource.h"

class CAmdEdt_ComboBox;
class CAmdEdt_Edit;
class CAmdEdt_CheckBtn;



class CRedactUiDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CRedactUiDlg)
public:
	CRedactUiDlg(UINT nID, CWnd* pParent = NULL);
	virtual ~CRedactUiDlg();

protected:
	virtual BOOL OnInitDialog();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnNcHitTest(CPoint point);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();

	HBRUSH m_hRedactBgBrush;
	CRect  m_rcChromeClose;
	BOOL   m_bChromeHover = FALSE;
	DECLARE_MESSAGE_MAP()
};




BOOL RedactCreateSkinCombo(CAmdEdt_ComboBox& cmb, UINT nID, CWnd* pParent);


void RedactSkinEdit(CAmdEdt_Edit& edt);
void RedactSkinCheck(CAmdEdt_CheckBtn& chk);
