

#include "pch.h"
#include "pdfprint.h"
#include "listbox.h"



IMPLEMENT_DYNAMIC(CPDE_PrinterHListBox, CListBox)

CPDE_PrinterHListBox::CPDE_PrinterHListBox()
{
	m_nMaxWidth = 0;   
}

CPDE_PrinterHListBox::~CPDE_PrinterHListBox()
{
}

int CPDE_PrinterHListBox::AddString(LPCTSTR lpszItem)   
{   
	int nRet = CListBox::AddString(lpszItem);   

	CString strItem(lpszItem);

	SIZE sSize;   
	CClientDC	myDC(this);   
	CFont* pListBoxFont=GetFont();   

	if(pListBoxFont!=NULL)   
	{   
		CFont* pOldFont=myDC.SelectObject(pListBoxFont);   
		GetTextExtentPoint32(myDC.m_hDC, strItem, strItem.GetLength(), &sSize);   
		m_nMaxWidth= max(m_nMaxWidth, (int)sSize.cx);  
		SetHorizontalExtent(m_nMaxWidth + 3);   
		myDC.SelectObject(pOldFont);             
	}  
	return	nRet;   
}   

int CPDE_PrinterHListBox::DeleteString(UINT nIndex) 
{
	CListBox::DeleteString(nIndex); 
	m_nMaxWidth = 0;

	for ( int i = 0; i < GetCount(); i++ )
	{
		CString strItem;
		GetText(i, strItem);

		SIZE sSize;   
		CClientDC	myDC(this);   
		CFont* pListBoxFont=GetFont();   

		if(pListBoxFont!=NULL)   
		{   
			CFont* pOldFont=myDC.SelectObject(pListBoxFont);   
			GetTextExtentPoint32(myDC.m_hDC, strItem, strItem.GetLength(), &sSize);   
			m_nMaxWidth= max(m_nMaxWidth, (int)sSize.cx);  
			  
			myDC.SelectObject(pOldFont);             
		}  
	}

	SetHorizontalExtent(m_nMaxWidth + 3); 
	
	return 0;
}

BEGIN_MESSAGE_MAP(CPDE_PrinterHListBox, CListBox)
END_MESSAGE_MAP()






