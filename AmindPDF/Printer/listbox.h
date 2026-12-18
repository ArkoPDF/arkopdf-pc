#pragma once

class CPDE_PrinterHListBox : public CListBox
{
	DECLARE_DYNAMIC(CPDE_PrinterHListBox)
public:
	CPDE_PrinterHListBox();
	virtual ~CPDE_PrinterHListBox();

public:
	int	AddString(LPCTSTR lpszItem);
	int	DeleteString(UINT nIndex);

	int m_nMaxWidth;
	CListBox	m_lListTest;

protected:
	DECLARE_MESSAGE_MAP()
};


