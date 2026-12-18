#pragma once

#include <afxwin.h>





































namespace aipanel
{

class PlaceholderEdit : public CEdit
{
public:
	PlaceholderEdit();
	virtual ~PlaceholderEdit();

	






	void SetPlaceholder(LPCTSTR pszText, CFont* pHintFont, CFont* pNormalFont);

	
	BOOL IsShowingPlaceholder() const { return m_bShowing; }

	
	CString GetRealText() const;

	







	BOOL IsHovered() const { return m_bHover; }

	


	BOOL HasFocusNow() const;

	
	void Clear();

protected:
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

private:
	void ShowPlaceholder();
	void HidePlaceholder();
	
	void NotifyParentFrame();

	CString m_csPlaceholder;
	
	BOOL    m_bShowing;
	
	BOOL    m_bHover;
	
	BOOL    m_bTracking;
	CFont*  m_pHintFont;
	CFont*  m_pNormalFont;
};

} 
