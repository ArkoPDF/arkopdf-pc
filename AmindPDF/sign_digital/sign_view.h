#pragma once

#include "../Resource.h"

class CAmindPDFDoc;
class CAmdEdt_PDFView;
class CSignaturePanelDlg;

class CAmdEdt_SignatureView : public CView
{
	DECLARE_DYNCREATE(CAmdEdt_SignatureView)
public:
	CAmdEdt_SignatureView();
	virtual ~CAmdEdt_SignatureView();

	void SetAmdEdtDoc(CAmindPDFDoc* pDoc) { m_pAmdEdtDoc = pDoc; }
	void SetPDFView(CAmdEdt_PDFView* pPDFView) { m_pPDFView = pPDFView; }
	CAmindPDFDoc* GetAmdEdtDoc() { return m_pAmdEdtDoc; }
	CAmdEdt_PDFView* GetPDFView() { return m_pPDFView; }

	void Refresh(BOOL bForce = FALSE);
	void HidePanel();
	virtual void OnDraw(CDC* pDC) {}
	CSignaturePanelDlg* GetPanel() { return m_pPanel; }

protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnDestroy();
	DECLARE_MESSAGE_MAP()

	CSignaturePanelDlg* m_pPanel;
	CAmindPDFDoc* m_pAmdEdtDoc;
	CAmdEdt_PDFView* m_pPDFView;
};
