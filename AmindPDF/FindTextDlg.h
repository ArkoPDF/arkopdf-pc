#pragma once

#include "AmdEdtLoginDlg.h"
#include "dlg_widgets.h"
class IPDF_PageText;
class CAmdEdt_PDFView;
class CFindTextDlg : public CDialogEx
{
public:
	CFindTextDlg(CWnd* pParent = nullptr);
	~CFindTextDlg();
		
		
	enum { IDD = IDD_FINDTEXT};
	
	void InitFind(int iStartPage) { m_iStartPage = iStartPage; }
	
	
	


protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	
	IPDF_PageText* GetPageText();
	void ClearFind();
	void FindNext();
	void FindPrev();
	
	BOOL m_bNewPage;
	

	CRgn m_Rgn;
	HBRUSH m_hBgBrush;
	
	
	

	CRect m_rcCaption;
	CRect m_rcClose;
	BOOL m_bInClose;



	CFont m_fontBtn;

	CAmdEdt_Edit m_edtSearchWhat;
	CAmdEdt_ImgBtn m_btnSearch;
	CAmdEdt_CheckBtn m_chckCase;
	CAmdEdt_CheckBtn m_chckWord;
	CAmdEdt_LoginButton m_btnNext;
	CAmdEdt_LoginButton m_btnPrev;
	BOOL m_bCase;
	BOOL m_bWord;
	BOOL m_bEditHovering;
	CString m_csSearchWhat;
	int m_iStartPage;
	CAmdEdt_PDFView* m_pPDFView;

protected:
	
	virtual BOOL OnInitDialog();


	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnBtnClickPrev();
	afx_msg void OnBtnClickNext();
	afx_msg void OnCheckCase();
	afx_msg void OnCheckWord();
	afx_msg void OnEditChange_FindText();
	afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);
	
	
	DECLARE_MESSAGE_MAP()
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};