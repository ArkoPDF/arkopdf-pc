#include "pch.h"
#include "pdfprint.h"
#include "prt_uiwiget.h"
#include "prt_define.h"
#include <mapi.h>

#ifdef _DEBUG

#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif



CPDE_PrinterPageRangeEdit::CPDE_PrinterPageRangeEdit()
{
	this->m_nCurrNum=0;
	this->m_nNumFrom=0;
	this->m_nNumTo=0;
	m_nTempCurrNum = 0;

	m_dbTempCurrNum = 0.0;
	m_dbCurrNum =0.0;
	m_dbNumFrom = 0.0;
	m_dbNumTo = 0.0;

	m_dbStepNum = 1.0;
	m_nStepNum =1;

	this->m_nUserMsg=0;	
	this->m_bLock=FALSE;
	m_bIsDouble = FALSE;

	m_pReader_PrintProvider = NULL;

	m_nType = -1;
	m_bUserKillInput = FALSE;
}



CPDE_PrinterPageRangeEdit::~CPDE_PrinterPageRangeEdit()
{
}


BEGIN_MESSAGE_MAP(CPDE_PrinterPageRangeEdit, CEdit)
	
	ON_WM_CREATE()
	ON_WM_VSCROLL()
	ON_WM_MOUSEWHEEL()

	ON_WM_SETFOCUS()
	ON_WM_KILLFOCUS()
	
END_MESSAGE_MAP()

void CPDE_PrinterPageRangeEdit::InitProvider(iAmdEdt_PrintProvider*	pReader_PrintProvider)
{
	m_pReader_PrintProvider = pReader_PrintProvider;;
}

void CPDE_PrinterPageRangeEdit::RE_Init(long nNumFrom,long nNumTo,long nNum,int nUserMsg)
{
	if(nNum<nNumFrom || nNum>nNumTo)
	{
		this->m_nCurrNum=nNumFrom;
		this->m_nTempCurrNum = nNumFrom;
	}
	else{
		this->m_nCurrNum=nNum;
		this->m_nTempCurrNum = nNum;
	}

	this->m_nNumFrom=nNumFrom;
	this->m_nNumTo=nNumTo;
	this->m_nUserMsg=nUserMsg;
	
	this->RE_SetNum(m_nCurrNum);
}

void CPDE_PrinterPageRangeEdit::RE_InitDB(double dbNumFrom,double dbNumTo,double dbNum,int nUserMsg)
{
	m_bIsDouble = TRUE;
	if(dbNum<dbNumFrom || dbNum>dbNumTo)
	{
		this->m_dbCurrNum=dbNumFrom;
		this->m_dbTempCurrNum=dbNumFrom;
	}
	else
	{
		this->m_dbCurrNum=dbNum;
		this->m_dbTempCurrNum=dbNum;
	}
	
	this->m_dbNumFrom=dbNumFrom;
	this->m_dbNumTo=dbNumTo;
	this->m_nUserMsg=nUserMsg;
	

	this->RE_SetNumDB(m_dbCurrNum);
}

void CPDE_PrinterPageRangeEdit::RE_InitDB_Units (double dbNumFrom , double dbNumTo ,
									double dbNum, int nType, int nUserMsg)
	
{
	m_bIsDouble = TRUE;
	m_nType = nType;
	if(dbNum<dbNumFrom || dbNum>dbNumTo)
	{
		this->m_dbCurrNum=dbNumFrom;
		this->m_dbTempCurrNum=dbNumFrom;
	}
	else
	{
		this->m_dbCurrNum=dbNum;
		this->m_dbTempCurrNum=dbNum;
	}
	
	this->m_dbNumFrom=dbNumFrom;
	this->m_dbNumTo=dbNumTo;
	this->m_nUserMsg=nUserMsg;
	
	this->RE_SetNumDB_Units(m_dbCurrNum);
}

void CPDE_PrinterPageRangeEdit::RE_SetRange(long nNumFrom,long nNumTo)
{
	this->m_nNumFrom=nNumFrom;
	this->m_nNumTo=nNumTo;
	return;
}

void CPDE_PrinterPageRangeEdit::RE_SetRangeDB(double dbNumFrom, double dbNumTo)
{
	m_dbNumFrom = dbNumFrom;
	m_dbNumTo = dbNumTo;
	return;
}

void CPDE_PrinterPageRangeEdit::RE_SetRangeDB_Units(double dbNumFrom, double dbNumTo)
{
	m_dbNumFrom = dbNumFrom;
	m_dbNumTo = dbNumTo;
	return;
}

void CPDE_PrinterPageRangeEdit::RE_SetUserMsg(int nUserMsg)
{
	this->m_nUserMsg=nUserMsg;
}


BOOL CPDE_PrinterPageRangeEdit::RE_GetLineNum(int nLine,long &nNum)
{ 
	wchar_t szNum[MAX_PATH];
	if(this->GetLine(nLine,szNum,MAX_PATH)<=0) return FALSE;	
	nNum = _wtoi(szNum);
	return TRUE;
}

BOOL CPDE_PrinterPageRangeEdit::RE_GetLineNumDB(int nLine, double &dbNum)
{
	BOOL beSucc = TRUE;
	
	CString szNum;
	this->GetWindowText(szNum);
	if(m_pReader_PrintProvider)
		iAmdEdt_PrintProvider::GetFormatSymbolString((LPWSTR)(LPCWSTR)szNum,TRUE);
 	
 	
	
	szNum.Replace(L"\r\n",L"");
	CString wstrNum = (LPCWSTR)szNum;
	if (wstrNum.Find(L"%")!=-1&&!m_bUserKillInput)
	{
		if (wstrNum.Right(1)==L"%")
		{
			wstrNum = wstrNum.Left(wstrNum.GetLength()-1);
		}
		else
		{
			wstrNum.Format(L"%lf",m_dbCurrNum);
			beSucc = FALSE;
		}
	}
	dbNum = (double)_wtof(wstrNum);
					
	return beSucc;
}

BOOL CPDE_PrinterPageRangeEdit::RE_GetLineNumDB_Units(int nLine, double &dbNum)
{
	BOOL beSucc = TRUE;
	
	CString szNum;
	this->GetWindowText(szNum);
	if(m_pReader_PrintProvider)
		iAmdEdt_PrintProvider::GetFormatSymbolString((LPWSTR)(LPCWSTR)szNum,TRUE);

	szNum.Replace(L"\r\n",L"");
	CString wstrNum = (LPCWSTR)szNum;
	CString wstrUnit;
	wstrUnit = iAmdEdt_PrintProvider::LoadUnitString(m_nType);
	if (wstrNum.Find(wstrUnit)!=-1&&!m_bUserKillInput)
	{
		if (wstrNum.Right(wstrUnit.GetLength())==wstrUnit)
		{
			wstrNum = wstrNum.Left(wstrNum.GetLength()-wstrUnit.GetLength());
		}
		else
		{
			wstrNum.Format(L"%lf",m_dbCurrNum);
			beSucc = FALSE;
		}
	}
	else
	{
		if (!m_bUserKillInput)
		{
			int strLen = wstrNum.GetLength();
			for (int i=0;i<strLen;i++)
			{
				WCHAR wchar = wstrNum.GetAt(i);
				if (!(wchar>='0'&&wchar<='9' || wchar=='.') && i<strLen-1)
				{
					for (int j=i+1;j<wstrNum.GetLength();j++)
					{
						wchar = wstrNum.GetAt(j);
						if (wchar>='0'&&wchar<='9')
						{
							wstrNum.Format(L"%lf",m_dbCurrNum);
							beSucc = FALSE;
							break;
						}
					}
					if (!beSucc)
						break;
				}
			}
		}
	}
	dbNum = (double)_wtof(wstrNum);			
	return beSucc;
}

BOOL  CPDE_PrinterPageRangeEdit::RE_GetFirstLineNum(long & nNum)
{	
	return this->RE_GetLineNum(0,nNum);
}

BOOL CPDE_PrinterPageRangeEdit::RE_GetFirstLineNumDB(double & dbNum)
{
	return RE_GetLineNumDB(0,dbNum);
}

BOOL CPDE_PrinterPageRangeEdit::RE_GetFirstLineNumDB_Units(double & dbNum)
{
	return RE_GetLineNumDB_Units(0,dbNum);
}

void CPDE_PrinterPageRangeEdit::RE_SetNum(long nNum)
{

	ASSERT(nNum>=m_nNumFrom && nNum<=m_nNumTo);
	this->m_bLock=TRUE;
	this->m_nCurrNum=nNum;
	this->m_nTempCurrNum = nNum;

	
	
	
	CString csNum=L"";
	csNum.Format(L"%ld",nNum);
	CString csText=csNum;
	for(int i=0;i<CUSTOM_RNAGE_LINE_COUNT-1;i++)
	{		
		csText+="\r\n";	
	}


	iAmdEdt_PrintProvider::GetFormatSymbolString((LPWSTR)(LPCWSTR)csNum,FALSE);
	this->SetWindowText(csText);
	
	int k=this->LineLength(0);
	if(k>0)
	{
		this->SetSel(0,k);
		this->ReplaceSel(csNum); 
	}
	this->m_bLock=FALSE;
}

void CPDE_PrinterPageRangeEdit::RE_SetNumDB(double dbNum)
{
	this->m_bLock=TRUE;
	this->m_dbCurrNum=dbNum;
	this->m_dbTempCurrNum = dbNum;
	
	
	
	CPoint point = GetCaretPos();
	CString csNum=L"";
	CString csTempNum;
	csTempNum.Format(L"%.2lf",dbNum);	
	CPDE_PrinterFormat mat;
	csNum=mat.DelZero(csTempNum);

	CString csText=csNum;	

 	for(int i=0;i<CUSTOM_RNAGE_LINE_COUNT-1;i++){		
 		csText+="\r\n";	
 	}
	
	
	iAmdEdt_PrintProvider::GetFormatSymbolString((LPWSTR)(LPCWSTR)csNum,FALSE);
	this->SetWindowText(csText);
	
	int k=this->LineLength(0);
	if(k>0)
	{
		this->SetSel(0,k);
		this->ReplaceSel(csNum); 
	}
	SetCaretPos(point);
	this->m_bLock=FALSE;
}

void CPDE_PrinterPageRangeEdit::RE_SetNumDB_Units(double dbNum)
{
	
	
	if (dbNum<m_dbNumFrom) dbNum = m_dbNumFrom;
	if (dbNum>m_dbNumTo) dbNum = m_dbNumTo;
		
	
	this->m_bLock=TRUE;
	this->m_dbCurrNum=dbNum;
	this->m_dbTempCurrNum = dbNum;
	


	
	
	CPoint point = GetCaretPos();
	CString csNum=L"";
	switch (m_nType)
	{
	case UNIT_POINT:
	case UNIT_MM:
		{
			csNum.Format(L"%.1lf",dbNum);
		
		}
		break;
	case UNIT_INCH:
		{
			csNum.Format(L"%.3lf",dbNum);
		
		}
		break;
	case UNIT_CM:
		{
			csNum.Format(L"%.2lf",dbNum);
		
		}
		break;
	case UNIT_PICA:
		{
			csNum.Format(L"%.2lf",dbNum);
		
		}
		break;
	default:
		break;
	}
	
	CString csText=csNum;	
	
	for(int i=0;i<CUSTOM_RNAGE_LINE_COUNT-1;i++){		
		csText+="\r\n";	
	}
	
	
	iAmdEdt_PrintProvider::GetFormatSymbolString((LPWSTR)(LPCWSTR)csNum,FALSE);
	this->SetWindowText(csText);
	
	int k=this->LineLength(0);
	if(k>0)
	{
		this->SetSel(0,k);
		this->ReplaceSel(csNum); 
	}
	SetCaretPos(point);
	this->m_bLock=FALSE;
}

long  CPDE_PrinterPageRangeEdit::RE_GetNum()
{
	return this->m_nCurrNum;
}

double CPDE_PrinterPageRangeEdit::RE_GetDBNum()
{
	return m_dbCurrNum;
}

double CPDE_PrinterPageRangeEdit::RE_GetDBNum_Units()
{
	return m_dbCurrNum;
}

void CPDE_PrinterPageRangeEdit::RE_SetLineNum(int nLine,long nNum){

	ASSERT(nLine<CUSTOM_RNAGE_LINE_COUNT);
	CPoint point = GetCaretPos();
	CString csNum=L"";
	csNum.Format(L"%d", nNum);	
    int k=this->LineLength(nLine);
	if(k<=0) return;
	this->SetSel(0,k);
	this->ReplaceSel(csNum);
	SetCaretPos(point);	
}

void CPDE_PrinterPageRangeEdit::RE_SetLineNumDB(int nLine,double dbNum)
{	
	ASSERT(nLine<CUSTOM_RNAGE_LINE_COUNT);
	
	CString csNum=L"";
	csNum.Format(L"%lf", dbNum);	
    int k=this->LineLength(nLine);
	if(k<=0) return;
	this->SetSel(0,k);
	this->ReplaceSel(csNum);
}

void CPDE_PrinterPageRangeEdit::RE_SetLineNumDB_Units(int nLine,double dbNum)
{	
	ASSERT(nLine<CUSTOM_RNAGE_LINE_COUNT);
	
	CString csNum=L"";
	csNum.Format(L"%lf", dbNum);	
    int k=this->LineLength(nLine);
	if(k<=0) return;
	this->SetSel(0,k);
	this->ReplaceSel(csNum);
}

void  CPDE_PrinterPageRangeEdit::RE_SetFirstLineNum(long nNum)
{

	this->RE_SetLineNum(0,nNum);
}

void  CPDE_PrinterPageRangeEdit::RE_SetFirstLineNumDB(double dbNum)
{	
	this->RE_SetLineNumDB(0,dbNum);
}

void  CPDE_PrinterPageRangeEdit::RE_SetFirstLineNumDB_Units(double dbNum)
{	
	this->RE_SetLineNumDB_Units(0,dbNum);
}

int CPDE_PrinterPageRangeEdit::RE_GetCurrentLineNum()
{
	int nPos = this->CharFromPos(this->GetCaretPos());
	int nLineIndex = HIWORD(nPos);	
	return nLineIndex;
}

void  CPDE_PrinterPageRangeEdit::RE_SetStepNum(int nStepNum)
{
	m_nStepNum = nStepNum;
}

void CPDE_PrinterPageRangeEdit::RE_SetStepNumDB(double dbStepNum)
{
	m_dbStepNum = dbStepNum;
}

void CPDE_PrinterPageRangeEdit::RE_SetStepNumDB_Units(double dbStepNum)
{
	m_dbStepNum = dbStepNum;
	switch (m_nType)
	{
	case UNIT_POINT:
	case UNIT_MM:
		{
			m_dbStepNum = 0.1;
		}
		break;
	case UNIT_INCH:
		{
			m_dbStepNum = 0.001;
		}
		break;
	case UNIT_CM:
		{
			m_dbStepNum = 0.01;
		}
		break;
	case UNIT_PICA:
		{
			m_dbStepNum = 0.01;
		}
		break;
	default:
		break;
	}
}



int CPDE_PrinterPageRangeEdit::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CEdit::OnCreate(lpCreateStruct) == -1)
		return -1;	
	
	return 0;
}

void CPDE_PrinterPageRangeEdit::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	
	switch(nSBCode)
	{
	    case SB_LINEDOWN:
			{
				if(m_bIsDouble && m_nType==-1)
				{
					double dTemp = m_dbTempCurrNum-this->m_dbNumFrom-m_dbStepNum;
					if(dTemp<-0.00001)
						break;
					this->m_dbTempCurrNum -= m_dbStepNum;
					this->m_dbCurrNum = this->m_dbTempCurrNum;
					RE_SetNumDB(this->m_dbTempCurrNum);
				}
				else if (m_bIsDouble && m_nType!=-1)
				{
					double dTemp = m_dbTempCurrNum-this->m_dbNumFrom-m_dbStepNum;
					if(dTemp<-0.00001)
						break;
					this->m_dbTempCurrNum -= m_dbStepNum;
					this->m_dbCurrNum = this->m_dbTempCurrNum;
					RE_SetNumDB_Units(this->m_dbTempCurrNum);
				}
				else
				{
					if(m_nTempCurrNum<=this->m_nNumFrom)
						break;
					this->m_nTempCurrNum -= m_nStepNum;
					this->m_nCurrNum = this->m_nTempCurrNum;
					RE_SetNum(this->m_nTempCurrNum);
				}
	
			}
			break;								 
		case SB_LINEUP:	
			{
				if(m_bIsDouble && m_nType==-1)
				{
					double dTemp = m_dbTempCurrNum-this->m_dbNumTo+m_dbStepNum;
					if(dTemp>0.00001)
						break;
					this->m_dbTempCurrNum += m_dbStepNum;
					this->m_dbCurrNum = this->m_dbTempCurrNum;
					this->RE_SetNumDB(this->m_dbTempCurrNum);
				}
				else if (m_bIsDouble && m_nType!=-1)
				{
					double dTemp = m_dbTempCurrNum-this->m_dbNumTo+m_dbStepNum;
					if(dTemp>0.00001)
						break;
					this->m_dbTempCurrNum += m_dbStepNum;
					this->m_dbCurrNum = this->m_dbTempCurrNum;
					this->RE_SetNumDB_Units(this->m_dbTempCurrNum);
				}
				else
				{
					if(m_nTempCurrNum>=this->m_nNumTo)
						break;
					this->m_nTempCurrNum +=  m_nStepNum;
					this->m_nCurrNum = this->m_nTempCurrNum;
					this->RE_SetNum(this->m_nTempCurrNum);
				}					
			}
			break;	
		default:
			break;
	}
	
}

BOOL CPDE_PrinterPageRangeEdit::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	if (zDelta > 0)
	{
		if(m_bIsDouble && m_nType==-1)
		{
			double dTemp = m_dbTempCurrNum-this->m_dbNumTo+m_dbStepNum;
			if(dTemp>0.00001)
				return TRUE;
			this->m_dbTempCurrNum += m_dbStepNum;
			this->m_dbCurrNum = this->m_dbTempCurrNum;
			this->RE_SetNumDB(this->m_dbTempCurrNum);
		}
		else if (m_bIsDouble && m_nType!=-1)
		{
			double dTemp = m_dbTempCurrNum-this->m_dbNumTo+m_dbStepNum;
			if(dTemp>0.00001)
				return TRUE;
			this->m_dbTempCurrNum += m_dbStepNum;
			this->m_dbCurrNum = this->m_dbTempCurrNum;
			this->RE_SetNumDB_Units(this->m_dbTempCurrNum);
		}
		else
		{
			if(m_nTempCurrNum>=this->m_nNumTo)
				return TRUE;
			this->m_nTempCurrNum +=  m_nStepNum;
			this->m_nCurrNum = this->m_nTempCurrNum;
			this->RE_SetNum(this->m_nTempCurrNum);
		}					
	}
	else if (zDelta < 0)
	{
		if(m_bIsDouble && m_nType==-1)
		{
			double dTemp = m_dbTempCurrNum-this->m_dbNumFrom-m_dbStepNum;
			if(dTemp<-0.00001)
				return TRUE;
			this->m_dbTempCurrNum -= m_dbStepNum;
			this->m_dbCurrNum = this->m_dbTempCurrNum;
			RE_SetNumDB(this->m_dbTempCurrNum);
		}
		else if (m_bIsDouble && m_nType!=-1)
		{
			double dTemp = m_dbTempCurrNum-this->m_dbNumFrom-m_dbStepNum;
			if(dTemp<-0.00001)
				return TRUE;
			this->m_dbTempCurrNum -= m_dbStepNum;
			this->m_dbCurrNum = this->m_dbTempCurrNum;
			RE_SetNumDB_Units(this->m_dbTempCurrNum);
		}
		else
		{
			if(m_nTempCurrNum<=this->m_nNumFrom)
				return TRUE;
			this->m_nTempCurrNum -= m_nStepNum;
			this->m_nCurrNum = this->m_nTempCurrNum;
			RE_SetNum(this->m_nTempCurrNum);
		}
	}
	return	TRUE;
}
void CPDE_PrinterPageRangeEdit::OnChange() 
{
	
	
	
	
	

	
	if(this->m_nUserMsg!=0)
	{ 
		if (GetParent()) {
			this->GetParent()->SendMessage(this->m_nUserMsg, MAKEWPARAM(EN_CHANGE, BN_CLICKED), (LPARAM)GetSafeHwnd());
		}
		
	}
	
 	if(this->m_bLock) return ;	
	m_bUserKillInput = FALSE;
	DoChangeInputNum();
	return;
}

void CPDE_PrinterPageRangeEdit::DoChangeInputNum()
{
	long nNum=0;
	double dbNum = 0.0;
	int nLineIndex=this->GetFirstVisibleLine();
	if(m_bIsDouble && m_nType==-1)
	{
		if(!this->RE_GetLineNumDB(nLineIndex,dbNum))
		{
			RE_SetNumDB(m_dbCurrNum);
			return ;
		}
	}
	else if (m_bIsDouble && m_nType!=-1)
	{
		if(!this->RE_GetLineNumDB_Units(nLineIndex,dbNum))
		{
			RE_SetNumDB_Units(m_dbCurrNum);
			return ;
		}
	}
	else 
	{
		if(!this->RE_GetLineNum(nLineIndex,nNum))
			return ;
	}
	if(m_bIsDouble && m_nType==-1)
	{
		this->m_dbTempCurrNum=dbNum;
		double dTemp=m_dbTempCurrNum-m_dbNumTo;
		if (dTemp>=0.00001)
		{
			m_dbCurrNum = m_dbTempCurrNum = m_dbNumTo;
			RE_SetNumDB(m_dbCurrNum);
		}
	}
	else if (m_bIsDouble && m_nType!=-1)
	{
		this->m_dbTempCurrNum=dbNum;
		double dTemp=m_dbTempCurrNum-m_dbNumTo;
		if (dTemp>=0.00001)
		{
			m_dbCurrNum = m_dbTempCurrNum = m_dbNumTo;
			RE_SetNumDB_Units(m_dbCurrNum);
		}
	}
	else
	{
		this->m_nTempCurrNum=nNum;
		this->m_nCurrNum = nNum;
		if (m_nTempCurrNum>m_nNumTo)
		{
			m_nCurrNum = m_nTempCurrNum = m_nNumTo;
		}
		RE_SetNum(m_nCurrNum);
	}
}

void CPDE_PrinterPageRangeEdit::ChangeNum(BOOL beKillFocus)
{
	long nNum=0;
	double dbNum = 0.0;
	int nLineIndex=this->GetFirstVisibleLine();
	
	if(m_bIsDouble && m_nType==-1)
	{
		if(!this->RE_GetLineNumDB(nLineIndex,dbNum)&&!beKillFocus)
			return ;
	}
	else if (m_bIsDouble && m_nType!=-1)
	{
		if(!this->RE_GetLineNumDB_Units(nLineIndex,dbNum)&&!beKillFocus)
			return ;
	}
	else 
	{
		if(!this->RE_GetLineNum(nLineIndex,nNum)&&!beKillFocus)
			return ;
	}
	if(m_bIsDouble && m_nType==-1)
	{
		
		
		double dTempFrom = dbNum-m_dbNumFrom;
		double dTempTo = dbNum-m_dbNumTo;
		if (dTempFrom>=-0.00001 && dTempTo<0.00001)
		{ 
			this->m_dbCurrNum=dbNum;
			RE_SetNumDB(m_dbCurrNum);
		}
	}
	else if (m_bIsDouble && m_nType!=-1)
	{
		
		
		double dTempFrom = dbNum-m_dbNumFrom;
		double dTempTo = dbNum-m_dbNumTo;
		if (dTempFrom>=-0.00001 && dTempTo<0.00001)
		{ 
			this->m_dbCurrNum=dbNum;
			RE_SetNumDB_Units(m_dbCurrNum);
		}
	}
	else
	{
		if( nNum>=this->m_nNumFrom && nNum <=this->m_nNumTo)
		{ 
			this->m_nCurrNum=nNum;
			RE_SetNum(m_nCurrNum);
		}
	}
}

void CPDE_PrinterPageRangeEdit::OnSetFocus(CWnd * pWnd)
{
	CEdit::OnSetFocus(pWnd);
}

void CPDE_PrinterPageRangeEdit::OnKillFocus(CWnd* pNewWnd)
{
	m_bUserKillInput = TRUE;
	CEdit::OnKillFocus(pNewWnd);
	ChangeNum(TRUE);
}

BOOL CPDE_PrinterPageRangeEdit::PreTranslateMessage(MSG* pMsg) 
{
	

	if (pMsg->message == WM_CHAR)
	{
		if(pMsg->wParam == '.')
		{
			CString str;
			int nPos = 0;
			this->GetWindowText(str); 
			nPos = str.Find('.'); 
			if(nPos>=0)
			{
				return TRUE; 
			}
		}
		
		if (pMsg->wParam!='.' && (pMsg->wParam<0x30 || pMsg->wParam>0x39) && pMsg->wParam!=VK_BACK)
		{
			return TRUE;
		}
		DoChangeInputNum();
	}
	if(pMsg->message==WM_KEYDOWN ||pMsg->message==WM_KEYUP)
	{	
		if(pMsg->wParam==VK_UP || pMsg->wParam==VK_DOWN || pMsg->wParam==VK_HOME ||
			pMsg->wParam==VK_END || pMsg->wParam==VK_PRIOR || pMsg->wParam==VK_NEXT || pMsg->wParam==VK_RETURN)
		{
			return TRUE;
		}
		else if(pMsg->wParam==VK_RIGHT || pMsg->wParam==VK_LEFT)
		{
			int k=this->LineLength(0);
			int nPos = this->CharFromPos(this->GetCaretPos());
			int nCharIndex = LOWORD(nPos);
			if(nCharIndex>=k && pMsg->wParam==VK_RIGHT) return TRUE;
		}
		else if (pMsg->wParam == VK_ESCAPE) {
			DoChangeInputNum();
		}
	}
	
	return CEdit::PreTranslateMessage(pMsg);
}






CPDE_PrinterBmpBtn::CPDE_PrinterBmpBtn()
{
	m_bIsPressed		= FALSE;
	m_bIsFocused		= FALSE;
	m_bIsDisabled		= FALSE;
	m_bMouseOnButton	= FALSE;

	m_pFX_BitmapList[0] = NULL;
	m_pFX_BitmapList[1] = NULL;
	m_pFX_BitmapList[2] = NULL;
	
	m_bIsFlat = TRUE;
  
	
	m_bDrawBorder = TRUE; 
  
	
	m_byAlign = FX_ALIGN_HORIZ; 
  
	
	m_bDrawFlatFocus = FALSE;
	
	
	m_bIsCheckBox = FALSE;
	m_nCheck = 0;
	
	m_bIsDefault = FALSE;
	
	
	m_nTypeStyle = SS_TYPEMASK;

	m_bUseFXDIB = FALSE;
	
	
	SetDefaultColors(FALSE);
	FreeResources(FALSE);

	
	m_hCursor = NULL;

	m_bShowDisabledBitmap = TRUE;
	m_bHasDisableBitmap = FALSE;

}
CPDE_PrinterBmpBtn::~CPDE_PrinterBmpBtn()
{
	FreeResources();
}

BEGIN_MESSAGE_MAP(CPDE_PrinterBmpBtn, CButton)
	
		
	ON_WM_SETCURSOR()
	ON_WM_KILLFOCUS()
	ON_WM_MOUSEMOVE()
	ON_WM_ACTIVATE()
	ON_WM_ENABLE()
	ON_CONTROL_REFLECT_EX(BN_CLICKED, OnClicked)

	
END_MESSAGE_MAP()

void CPDE_PrinterBmpBtn::PreSubclassWindow() 
{
	UINT nBS;

	nBS = GetButtonStyle();

	
	m_nTypeStyle = nBS & SS_TYPEMASK;

	
	if (nBS & BS_CHECKBOX) m_bIsCheckBox = TRUE;

	
	if (m_nTypeStyle == BS_DEFPUSHBUTTON)
	{
		
		m_bIsDefault = TRUE;

		
		m_nTypeStyle = BS_PUSHBUTTON;
	} 

	
	
	
	ASSERT(m_nTypeStyle != BS_OWNERDRAW);

	
	ModifyStyle(SS_TYPEMASK, BS_OWNERDRAW, SWP_FRAMECHANGED);

	CButton::PreSubclassWindow();
} 


void  CPDE_PrinterBmpBtn::SetBitmaps(IPDF_DIBitmap* pFXBitmapIn, IPDF_DIBitmap* pFXBitmapOut,IPDF_DIBitmap* pFXBitmapDisabled)
{
	FreeResources();
	m_pFX_BitmapList[0]	= pFXBitmapIn;
	m_pFX_BitmapList[1]	= pFXBitmapOut;
	m_pFX_BitmapList[2] = pFXBitmapDisabled;
	m_bUseFXDIB = TRUE;
	if (m_pFX_BitmapList[2] != NULL)
	{
		m_bHasDisableBitmap = TRUE;
	}
}

DWORD CPDE_PrinterBmpBtn::SetBitmaps(int nBitmapIn,      COLORREF crTransColorIn,
								 int nBitmapOut,     COLORREF crTransColorOut,
								 int nBitmapDisable, COLORREF crTransColorDisable)
{
	HBITMAP		hBitmapIn		= NULL;
	HBITMAP		hBitmapOut		= NULL;
	HBITMAP		hBitmapDisable  = NULL;
	HINSTANCE	hInstResource	= NULL;
	
	
	hInstResource = AfxFindResourceHandle(MAKEINTRESOURCE(nBitmapIn), RT_BITMAP);
	m_bUseFXDIB = FALSE;
	
	hBitmapIn = (HBITMAP)::LoadImage(hInstResource, MAKEINTRESOURCE(nBitmapIn), IMAGE_BITMAP, 0, 0, 0);

	
	if (nBitmapOut)
		hBitmapOut = (HBITMAP)::LoadImage(hInstResource, MAKEINTRESOURCE(nBitmapOut), IMAGE_BITMAP, 0, 0, 0);

	if(nBitmapDisable)
		hBitmapDisable=(HBITMAP)::LoadImage(hInstResource, MAKEINTRESOURCE(nBitmapDisable), IMAGE_BITMAP, 0, 0, 0);

	return SetBitmaps(hBitmapIn, crTransColorIn, hBitmapOut, crTransColorOut,hBitmapDisable,crTransColorDisable);
} 

DWORD CPDE_PrinterBmpBtn::SetBitmaps(HBITMAP hBitmapIn, COLORREF crTransColorIn, 
								 HBITMAP hBitmapOut, COLORREF crTransColorOut,
								 HBITMAP hBitmapDisable , COLORREF crTransColorDisable)
{	
		FreeResources();
		m_bUseFXDIB = FALSE;
	if (hBitmapIn){
		if(SetBitmapInfo(m_csBitmaps[0],hBitmapIn,crTransColorIn)==FX_BTN_FAILEDMASK) return FX_BTN_FAILEDMASK;
		if (hBitmapOut){
			if(SetBitmapInfo(m_csBitmaps[1],hBitmapOut,crTransColorOut)==FX_BTN_FAILEDMASK) return  FX_BTN_FAILEDMASK;
		} 
		if (hBitmapDisable){
			if(SetBitmapInfo(m_csBitmaps[2],hBitmapDisable,crTransColorDisable)==FX_BTN_FAILEDMASK) return FX_BTN_FAILEDMASK;
			m_bHasDisableBitmap=TRUE;
		} 

	} 
	
	Invalidate();
	return FX_BTN_OK;
 
} 

DWORD CPDE_PrinterBmpBtn::SetDefaultColors(BOOL bRepaint)
{
	m_crColors[FX_BTN_COLOR_BK_IN]		= ::GetSysColor(COLOR_BTNFACE);
	m_crColors[FX_BTN_COLOR_FG_IN]		= ::GetSysColor(COLOR_BTNTEXT);
	m_crColors[FX_BTN_COLOR_BK_OUT]		= ::GetSysColor(COLOR_BTNFACE);
	m_crColors[FX_BTN_COLOR_FG_OUT]		= ::GetSysColor(COLOR_BTNTEXT);
	m_crColors[FX_BTN_COLOR_BK_FOCUS]	= ::GetSysColor(COLOR_BTNFACE);
	m_crColors[FX_BTN_COLOR_FG_FOCUS]	= ::GetSysColor(COLOR_BTNTEXT);

	if (bRepaint)	Invalidate();

	return FX_BTN_OK;
} 























DWORD CPDE_PrinterBmpBtn::SetColor(BYTE byColorIndex, COLORREF crColor, BOOL bRepaint)
{
	if (byColorIndex >= FX_BTN_MAX_COLORS)	return FX_BTN_INVALIDINDEX;

	
	m_crColors[byColorIndex] = crColor;

	if (bRepaint)	Invalidate();

	return FX_BTN_OK;
} 

















DWORD CPDE_PrinterBmpBtn::GetColor(BYTE byColorIndex, COLORREF* crpColor)
{
	if (byColorIndex >= FX_BTN_MAX_COLORS)	return FX_BTN_INVALIDINDEX;

	
	*crpColor = m_crColors[byColorIndex];

	return FX_BTN_OK;
} 
























DWORD CPDE_PrinterBmpBtn::OffsetColor(BYTE byColorIndex, short shOffset, BOOL bRepaint)
{
	BYTE	byRed = 0;
	BYTE	byGreen = 0;
	BYTE	byBlue = 0;
	short	shOffsetR = shOffset;
	short	shOffsetG = shOffset;
	short	shOffsetB = shOffset;

	if (byColorIndex >= FX_BTN_MAX_COLORS)	return FX_BTN_INVALIDINDEX;
	if (shOffset < -255 || shOffset > 255)	return FX_BTN_BADPARAM;

	
	byRed = GetRValue(m_crColors[byColorIndex]);
	byGreen = GetGValue(m_crColors[byColorIndex]);
	byBlue = GetBValue(m_crColors[byColorIndex]);

	
	if (shOffset > 0)
	{
		if (byRed + shOffset > 255)		shOffsetR = 255 - byRed;
		if (byGreen + shOffset > 255)	shOffsetG = 255 - byGreen;
		if (byBlue + shOffset > 255)	shOffsetB = 255 - byBlue;

		shOffset = min(min(shOffsetR, shOffsetG), shOffsetB);
	} 
	else
	{
		if (byRed + shOffset < 0)		shOffsetR = -byRed;
		if (byGreen + shOffset < 0)		shOffsetG = -byGreen;
		if (byBlue + shOffset < 0)		shOffsetB = -byBlue;

		shOffset = max(max(shOffsetR, shOffsetG), shOffsetB);
	} 

	
	m_crColors[byColorIndex] = RGB(byRed + shOffset, byGreen + shOffset, byBlue + shOffset);

	if (bRepaint)	Invalidate();

	return FX_BTN_OK;
} 




















void CPDE_PrinterBmpBtn::PrepareImageRect(BOOL bHasTitle, RECT* rpItem, CRect* rpTitle, BOOL bIsPressed,
										DWORD dwWidth, DWORD dwHeight, CRect* rpImage)
{
	CRect rBtn;

	rpImage->CopyRect(rpItem);

	switch (m_byAlign)
	{
		case FX_ALIGN_HORIZ:
			if (bHasTitle == FALSE)
			{
				
				rpImage->left += ((rpImage->Width() - (long)dwWidth)/2);
			}
			else
			{
				
				rpImage->left += 3;  
				rpTitle->left += dwWidth + 3;
			}
			
			rpImage->top += ((rpImage->Height() - (long)dwHeight)/2);
			break;

		case FX_ALIGN_HORIZ_RIGHT:
			GetClientRect(&rBtn);
			if (bHasTitle == FALSE)
			{
				
				rpImage->left += ((rpImage->Width() - (long)dwWidth)/2);
			}
			else
			{
				
				rpTitle->right = rpTitle->Width() - dwWidth - 3;
				rpTitle->left = 3;
				rpImage->left = rBtn.right - dwWidth - 3;
				
				rpImage->top += ((rpImage->Height() - (long)dwHeight)/2);
			}
			break;
		
		case FX_ALIGN_VERT:
			
			rpImage->left += ((rpImage->Width() - (long)dwWidth)/2);
			if (bHasTitle == FALSE)
			{
				
				rpImage->top += ((rpImage->Height() - (long)dwHeight)/2);           
			}
			else
			{
				rpImage->top = 3;
				rpTitle->top += dwHeight;
			}
			break;
	}
    
	
	if (bIsPressed && m_bIsCheckBox == FALSE)
		rpImage->OffsetRect(1, 1);
} 

void CPDE_PrinterBmpBtn::DrawBitmap(CDC* pDC, BOOL bHasTitle, RECT *rItem, CRect *rCaption, BOOL bIsPressed, BOOL bIsDisabled)
{
	HDC			hdcBmpMem	= NULL;
	HBITMAP		hbmOldBmp	= NULL;
	HDC			hdcMem		= NULL;
	HBITMAP		hbmT		= NULL;

	BYTE		byIndex		= 0;

	
	if (bIsDisabled && m_bHasDisableBitmap){
		byIndex=2;
	}
	else{
		if ((m_bIsCheckBox && bIsPressed) || (!m_bIsCheckBox && (bIsPressed || m_bMouseOnButton)))
			byIndex = 0;
		else{
			if (m_bUseFXDIB)
			{
				byIndex = (m_pFX_BitmapList[1] == NULL ? 0 : 1);
			}
			else
			{
				byIndex = (m_csBitmaps[1].hBitmap == NULL ? 0 : 1);
			}
			
		}
	}

	CRect	rImage;

	if (!m_bUseFXDIB)
	{
		PrepareImageRect(bHasTitle, rItem, rCaption, bIsPressed, m_csBitmaps[byIndex].dwWidth,
			m_csBitmaps[byIndex].dwHeight, &rImage);
	}
	else
	{
		
		PrepareImageRect(bHasTitle, rItem, rCaption, bIsPressed, m_pFX_BitmapList[byIndex]->GetWidth(),
			m_pFX_BitmapList[byIndex]->GetHeight(), &rImage);
	}

	hdcBmpMem = ::CreateCompatibleDC(pDC->m_hDC);

	hbmOldBmp = (HBITMAP)::SelectObject(hdcBmpMem, m_csBitmaps[byIndex].hBitmap);

	hdcMem = ::CreateCompatibleDC(NULL);

	hbmT = (HBITMAP)::SelectObject(hdcMem, m_csBitmaps[byIndex].hMask);

	if (bIsDisabled && m_bHasDisableBitmap)
	{
		if(!m_bUseFXDIB)
		{
			::BitBlt(pDC->m_hDC, rImage.left, rImage.top, m_csBitmaps[byIndex].dwWidth, m_csBitmaps[byIndex].dwHeight, hdcMem, 0, 0, SRCAND);		
			::BitBlt(pDC->m_hDC, rImage.left, rImage.top, m_csBitmaps[byIndex].dwWidth, m_csBitmaps[byIndex].dwHeight, hdcBmpMem, 0, 0, SRCPAINT);
		}
		else
		{
			IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
			pWinDC->Attach(pDC->m_hDC);
			pWinDC->SetDIBits(m_pFX_BitmapList[byIndex], rImage.left, rImage.top);
			pWinDC->Release();
		}
		
	
	} 
	else if(bIsDisabled){
		HDC		hDC = NULL;
		HBITMAP	hBitmap = NULL;
		
		hDC = ::CreateCompatibleDC(pDC->m_hDC);
		hBitmap = ::CreateCompatibleBitmap(pDC->m_hDC, m_csBitmaps[byIndex].dwWidth, m_csBitmaps[byIndex].dwHeight);
		HBITMAP	hOldBmp2 = (HBITMAP)::SelectObject(hDC, hBitmap);
		
		RECT	rRect;
		rRect.left = 0;
		rRect.top = 0;
		rRect.right = rImage.right + 1;
		rRect.bottom = rImage.bottom + 1;
		::FillRect(hDC, &rRect, (HBRUSH)RGB(255, 255, 255));
		
		COLORREF crOldColor = ::SetBkColor(hDC, RGB(255,255,255));

		if(!m_bUseFXDIB)
		{		
			::BitBlt(hDC, 0, 0, m_csBitmaps[byIndex].dwWidth, m_csBitmaps[byIndex].dwHeight, hdcMem, 0, 0, SRCAND);
			::BitBlt(hDC, 0, 0, m_csBitmaps[byIndex].dwWidth, m_csBitmaps[byIndex].dwHeight, hdcBmpMem, 0, 0, SRCPAINT);
		}
		else
		{
			IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
			pWinDC->Attach(hDC);
			pWinDC->SetDIBits(m_pFX_BitmapList[byIndex], 0, 0);
			pWinDC->Release();

			
		}
		::SetBkColor(hDC, crOldColor);
		::SelectObject(hDC, hOldBmp2);
		::DeleteDC(hDC);
		
		if(hBitmap)
		{
			pDC->DrawState(	CPoint(rImage.left, rImage.top), 
				CSize(m_csBitmaps[byIndex].dwWidth, m_csBitmaps[byIndex].dwHeight), 
				hBitmap, DST_BITMAP | DSS_DISABLED);
	
			::DeleteObject(hBitmap);	
		}
	}
	else
	{
		if(!m_bUseFXDIB)
		{	
			::BitBlt(pDC->m_hDC, rImage.left, rImage.top, m_csBitmaps[byIndex].dwWidth, m_csBitmaps[byIndex].dwHeight, hdcMem, 0, 0, SRCAND);
			::BitBlt(pDC->m_hDC, rImage.left, rImage.top, m_csBitmaps[byIndex].dwWidth, m_csBitmaps[byIndex].dwHeight, hdcBmpMem, 0, 0, SRCPAINT);
		}
		else
		{
			IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
			pWinDC->Attach(pDC->m_hDC);
			pWinDC->SetDIBits(m_pFX_BitmapList[byIndex], rImage.left, rImage.top);
			pWinDC->Release();
		}

	} 

	::SelectObject(hdcMem, hbmT);
	::DeleteDC(hdcMem);

	::SelectObject(hdcBmpMem, hbmOldBmp);
	::DeleteDC(hdcBmpMem);

} 

DWORD CPDE_PrinterBmpBtn::OnDrawBackground(CDC* pDC, LPCRECT pRect)
{
	COLORREF	crColor;

	if (m_bMouseOnButton || m_bIsPressed)
		crColor = m_crColors[FX_BTN_COLOR_BK_IN];
	else
	{
		if (m_bIsFocused)
			crColor = m_crColors[FX_BTN_COLOR_BK_FOCUS];
		else
			crColor = m_crColors[FX_BTN_COLOR_BK_OUT];
	} 

	CBrush		brBackground(crColor);

	pDC->FillRect(pRect, &brBackground);

	return FX_BTN_OK;
} 


DWORD CPDE_PrinterBmpBtn::OnDrawBorder(CDC* pDC, LPCRECT pRect)
{
	if (m_bIsPressed)
		pDC->Draw3dRect(pRect, ::GetSysColor(COLOR_BTNSHADOW), ::GetSysColor(COLOR_BTNHILIGHT));
	else
		pDC->Draw3dRect(pRect, ::GetSysColor(COLOR_BTNHILIGHT), ::GetSysColor(COLOR_BTNSHADOW));

	return FX_BTN_OK;
} 


void CPDE_PrinterBmpBtn::DrawItem(LPDRAWITEMSTRUCT lpDIS) 
{
	

	CDC*	pDC = CDC::FromHandle(lpDIS->hDC);
	CPen*	pOldPen;
	
		
	if (m_bIsCheckBox)
	{
		m_bIsPressed  =  (lpDIS->itemState & ODS_SELECTED) || (m_nCheck != 0);
	} 
	else	
	{
		m_bIsPressed = (lpDIS->itemState & ODS_SELECTED);
	} 
	m_bIsFocused  = (lpDIS->itemState & ODS_FOCUS);
	m_bIsDisabled = (lpDIS->itemState & ODS_DISABLED);

	CRect itemRect = lpDIS->rcItem;

	pDC->SetBkMode(TRANSPARENT);

	if (m_bIsFlat == FALSE)
	{
		if (m_bIsFocused || m_bIsDefault)
		{
			CBrush br(RGB(0,0,0));  
			pDC->FrameRect(&itemRect, &br);
			itemRect.DeflateRect(1, 1);
		}
	} 

	

	OnDrawBackground(pDC, &itemRect);
	
	if (m_bIsPressed)
	{
		if (m_bIsFlat)
		{
			if (m_bDrawBorder)
				OnDrawBorder(pDC, &itemRect);
		}
		else    
		{
			CBrush brBtnShadow(GetSysColor(COLOR_BTNSHADOW));
			pDC->FrameRect(&itemRect, &brBtnShadow);
		}
	}
	else 
	{
		CPen penBtnHiLight(PS_SOLID, 0, GetSysColor(COLOR_BTNHILIGHT)); 
		CPen pen3DLight(PS_SOLID, 0, GetSysColor(COLOR_3DLIGHT));       
		CPen penBtnShadow(PS_SOLID, 0, GetSysColor(COLOR_BTNSHADOW));   
		CPen pen3DDKShadow(PS_SOLID, 0, GetSysColor(COLOR_3DDKSHADOW)); 

		if (m_bIsFlat)
		{
			if (m_bMouseOnButton && m_bDrawBorder)
				OnDrawBorder(pDC, &itemRect);
		}
		else
		{
			
			
			pOldPen = pDC->SelectObject(&penBtnHiLight);
			pDC->MoveTo(itemRect.left, itemRect.bottom-1);
			pDC->LineTo(itemRect.left, itemRect.top);
			pDC->LineTo(itemRect.right, itemRect.top);
			
			pDC->SelectObject(pen3DLight);
			pDC->MoveTo(itemRect.left+1, itemRect.bottom-1);
			pDC->LineTo(itemRect.left+1, itemRect.top+1);
			pDC->LineTo(itemRect.right, itemRect.top+1);
			
			
			pDC->SelectObject(pen3DDKShadow);
			pDC->MoveTo(itemRect.left, itemRect.bottom-1);
			pDC->LineTo(itemRect.right-1, itemRect.bottom-1);
			pDC->LineTo(itemRect.right-1, itemRect.top-1);
			
			pDC->SelectObject(penBtnShadow);
			pDC->MoveTo(itemRect.left+1, itemRect.bottom-2);
			pDC->LineTo(itemRect.right-2, itemRect.bottom-2);
			pDC->LineTo(itemRect.right-2, itemRect.top);
			
			pDC->SelectObject(pOldPen);
		} 
	} 

	
	CString sTitle;
	GetWindowText(sTitle);

	CRect captionRect = lpDIS->rcItem;

	
	pDC->SetBkColor(RGB(255,255,255));
	DrawBitmap(pDC, !sTitle.IsEmpty(), &lpDIS->rcItem, &captionRect, m_bIsPressed, m_bIsDisabled);
	

	
	if (sTitle.IsEmpty() == FALSE)
	{
		
		
		if (m_bIsPressed && m_bIsCheckBox == FALSE)
			captionRect.OffsetRect(1, 1);
    
		
		
		

		
		CRect centerRect = captionRect;
		pDC->DrawText(sTitle, -1, captionRect, DT_WORDBREAK | DT_CENTER | DT_CALCRECT);
		captionRect.OffsetRect((centerRect.Width() - captionRect.Width())/2, (centerRect.Height() - captionRect.Height())/2);
		




		pDC->SetBkMode(TRANSPARENT);
		



		if (m_bIsDisabled)
		{
			captionRect.OffsetRect(1, 1);
			pDC->SetTextColor(::GetSysColor(COLOR_3DHILIGHT));
			pDC->DrawText(sTitle, -1, captionRect, DT_WORDBREAK | DT_CENTER);
			captionRect.OffsetRect(-1, -1);
			pDC->SetTextColor(::GetSysColor(COLOR_3DSHADOW));
			pDC->DrawText(sTitle, -1, captionRect, DT_WORDBREAK | DT_CENTER);
		} 
		else
		{
			if (m_bMouseOnButton || m_bIsPressed) 
			{
				pDC->SetTextColor(m_crColors[FX_BTN_COLOR_FG_IN]);
				pDC->SetBkColor(m_crColors[FX_BTN_COLOR_BK_IN]);
			} 
			else 
			{
				pDC->SetTextColor(m_crColors[FX_BTN_COLOR_FG_OUT]);
				pDC->SetBkColor(m_crColors[FX_BTN_COLOR_BK_OUT]);
			} 
			pDC->DrawText(sTitle, -1, captionRect, DT_WORDBREAK | DT_CENTER);
		} 
	} 

	if (m_bIsFlat == FALSE || (m_bIsFlat && m_bDrawFlatFocus))
	{
		
		if (m_bIsFocused)
		{
			CRect focusRect = itemRect;
			focusRect.DeflateRect(3, 3);
			pDC->DrawFocusRect(&focusRect);
		} 
	} 
}

LRESULT CPDE_PrinterBmpBtn::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	if (message == WM_LBUTTONDBLCLK)
	{
		message = WM_LBUTTONDOWN;
	} 
	return CButton::DefWindowProc(message, wParam, lParam);
} 

BOOL CPDE_PrinterBmpBtn::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	
	if (m_hCursor != NULL)
	{
		
		return TRUE;
	} 

	return CButton::OnSetCursor(pWnd, nHitTest, message);
} 

void CPDE_PrinterBmpBtn::OnKillFocus(CWnd * pNewWnd)
{
	CButton::OnKillFocus(pNewWnd);
	CancelHover();
} 

 void CPDE_PrinterBmpBtn::OnEnable(BOOL bEnable) 
{
	CButton::OnEnable(bEnable);
	
	if (bEnable == FALSE){
		CancelHover();
	} 
} 

 void CPDE_PrinterBmpBtn::CancelHover()
{
	
	if (m_bIsFlat)
	{
		if (m_bMouseOnButton)
		{
			m_bMouseOnButton = FALSE;
			Invalidate();
		} 
	} 
} 

 void CPDE_PrinterBmpBtn::FreeResources(BOOL bCheckForNULL)
{
	if (bCheckForNULL)
	{
		
		if (m_csBitmaps[0].hBitmap)	::DeleteObject(m_csBitmaps[0].hBitmap);
		if (m_csBitmaps[1].hBitmap)	::DeleteObject(m_csBitmaps[1].hBitmap);
		if (m_csBitmaps[2].hBitmap)	::DeleteObject(m_csBitmaps[2].hBitmap);

		
		if (m_csBitmaps[0].hMask)	::DeleteObject(m_csBitmaps[0].hMask);
		if (m_csBitmaps[1].hMask)	::DeleteObject(m_csBitmaps[1].hMask);
		if (m_csBitmaps[2].hMask)	::DeleteObject(m_csBitmaps[2].hMask);

		if (m_pFX_BitmapList[0]) {
			m_pFX_BitmapList[0] ->Release();
		}
		if (m_pFX_BitmapList[1]) {
			m_pFX_BitmapList[1]->Release();
		}
		if (m_pFX_BitmapList[2]) {
			m_pFX_BitmapList[2]->Release();
		}
	} 

	::ZeroMemory(&m_csBitmaps, sizeof(m_csBitmaps));	
} 

 DWORD  CPDE_PrinterBmpBtn::SetBitmapInfo(STRUCT_BITMAPS &bmpinfo,HBITMAP hBitmap,COLORREF crTransColor){

	int		nRetValue;
	BITMAP	csBitmapSize;
	m_bUseFXDIB = FALSE;
	bmpinfo.hBitmap = hBitmap;
	bmpinfo.crTransparent = crTransColor;
	
	nRetValue = ::GetObject(hBitmap, sizeof(csBitmapSize), &csBitmapSize);
	if (nRetValue == 0)
	{
		FreeResources();
		return FX_BTN_INVALIDRESOURCE;
	} 
	bmpinfo.dwWidth = (DWORD)csBitmapSize.bmWidth;
	bmpinfo.dwHeight = (DWORD)csBitmapSize.bmHeight;
	
	
	::DeleteObject(bmpinfo.hMask);
	bmpinfo.hMask = CreateBitmapMask(hBitmap, bmpinfo.dwWidth, bmpinfo.dwHeight, crTransColor);
	if (bmpinfo.hMask == NULL)
	{
		FreeResources();
		return FX_BTN_FAILEDMASK;
	} 
	return FX_BTN_OK;
}

 HBITMAP CPDE_PrinterBmpBtn::CreateBitmapMask(HBITMAP hSourceBitmap, DWORD dwWidth, DWORD dwHeight, COLORREF crTransColor)
{
	HBITMAP		hMask		= NULL;
	HDC			hdcSrc		= NULL;
	HDC			hdcDest		= NULL;
	HBITMAP		hbmSrcT		= NULL;
	HBITMAP		hbmDestT	= NULL;
	COLORREF	crSaveBk;
	COLORREF	crSaveDestText;

	hMask = ::CreateBitmap(dwWidth, dwHeight, 1, 1, NULL);
	if (hMask == NULL)	return NULL;

	hdcSrc	= ::CreateCompatibleDC(NULL);
	hdcDest	= ::CreateCompatibleDC(NULL);

	hbmSrcT = (HBITMAP)::SelectObject(hdcSrc, hSourceBitmap);
	hbmDestT = (HBITMAP)::SelectObject(hdcDest, hMask);

	crSaveBk = ::SetBkColor(hdcSrc, crTransColor);

	::BitBlt(hdcDest, 0, 0, dwWidth, dwHeight, hdcSrc, 0, 0, SRCCOPY);

	crSaveDestText = ::SetTextColor(hdcSrc, RGB(255, 255, 255));
	::SetBkColor(hdcSrc,RGB(0, 0, 0));

	::BitBlt(hdcSrc, 0, 0, dwWidth, dwHeight, hdcDest, 0, 0, SRCAND);

	SetTextColor(hdcDest, crSaveDestText);

	::SetBkColor(hdcSrc, crSaveBk);
	::SelectObject(hdcSrc, hbmSrcT);
	::SelectObject(hdcDest, hbmDestT);

	::DeleteDC(hdcSrc);
	::DeleteDC(hdcDest);

	return hMask;
} 
 

 BOOL CPDE_PrinterBmpBtn::OnClicked() 
{	
	SetFocus();

	if (m_bIsCheckBox)
	{
		m_nCheck = !m_nCheck;
		Invalidate();
	} 
	return FALSE;
} 









CPDE_PrinterGradientProgressCtrl::CPDE_PrinterGradientProgressCtrl()
{
	
	m_clrStart = RGB(255, 0, 0);
	m_clrEnd = RGB(0, 0, 255);
	m_clrBkGround = ::GetSysColor(COLOR_3DFACE);
	m_clrText = RGB(255, 255, 255);
	
	m_bShowPercent = FALSE;
}

CPDE_PrinterGradientProgressCtrl::~CPDE_PrinterGradientProgressCtrl()
{
}


BEGIN_MESSAGE_MAP(CPDE_PrinterGradientProgressCtrl, CProgressCtrl)
	
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_MESSAGE(PBM_SETPOS, OnSetPos)	
	ON_MESSAGE(PBM_STEPIT, OnStepIt)
	ON_MESSAGE(PBM_SETSTEP, OnSetStep)
	
END_MESSAGE_MAP()




LRESULT CPDE_PrinterGradientProgressCtrl::OnSetPos(WPARAM newPos, LPARAM)
{

	return Default();
}

LRESULT CPDE_PrinterGradientProgressCtrl::OnSetStep(WPARAM nStepInc, LPARAM)
{

	return Default();
}

LRESULT CPDE_PrinterGradientProgressCtrl::OnStepIt(WPARAM, LPARAM)
{


	return Default();
}


BOOL CPDE_PrinterGradientProgressCtrl::OnEraseBkgnd(CDC* pDC) 
{
	
	
	return TRUE;
}

class CFXProgressCtrlMemDC : public CDC
{
public:
	CFXProgressCtrlMemDC(CDC* pDC);
	CFXProgressCtrlMemDC* operator->() { return this; }
	operator CFXProgressCtrlMemDC*() { return this; }
	virtual ~CFXProgressCtrlMemDC();

private:
	CBitmap	m_bitmap;
	CBitmap*	m_pOldBitmap;
	CDC*	m_pDC;
	CRect	m_rect;
	BOOL	m_bMemDC;


};

CFXProgressCtrlMemDC::CFXProgressCtrlMemDC(CDC* pDC) :CDC()
{

	ASSERT(pDC != NULL);

	m_pDC = pDC;
	m_pOldBitmap = NULL;
	m_bMemDC = !pDC->IsPrinting();
	
	if (m_bMemDC)
	{
		pDC->GetClipBox(&m_rect);
		CreateCompatibleDC(pDC);
		m_bitmap.CreateCompatibleBitmap(pDC, m_rect.Width(), m_rect.Height());
		m_pOldBitmap = SelectObject(&m_bitmap);
		SetWindowOrg(m_rect.left, m_rect.top);
	}
	else		
	{
		m_bPrinting = pDC->m_bPrinting;
		m_hDC = pDC->m_hDC;
		m_hAttribDC = pDC->m_hAttribDC;
	}

}

CFXProgressCtrlMemDC::~CFXProgressCtrlMemDC()
{
	if (m_bMemDC)
	{
		m_pDC->BitBlt(m_rect.left, m_rect.top, m_rect.Width(), m_rect.Height(),
			this, m_rect.left, m_rect.top, SRCCOPY);
		SelectObject(m_pOldBitmap);
	}
	else
	{
		m_hDC = m_hAttribDC = NULL;
	}


}
void CPDE_PrinterGradientProgressCtrl::DrawGradient(CPaintDC *pDC, const RECT &rectClient, const int &nMaxWidth)
{
	RECT	rectFill;		
	float	fStep;			
	CBrush	brush;			
	CFXProgressCtrlMemDC	memDC(pDC);	

	int		r,g,b;
	float	rStep,gStep,bStep;
	
	r = GetRValue(m_clrEnd) - GetRValue(m_clrStart);
	g = GetGValue(m_clrEnd) - GetGValue(m_clrStart);
	b = GetBValue(m_clrEnd) - GetBValue(m_clrStart);
	
	int	nSteps = max(abs(r), max(abs(g), abs(b)));
	
	fStep = (float)rectClient.right/(float)nSteps;
	
	rStep = r/(float)nSteps;
	gStep = g/(float)nSteps;
	bStep = b/(float)nSteps;

	r = GetRValue(m_clrStart);
	g = GetGValue(m_clrStart);
	b = GetBValue(m_clrStart);

	
	for(int iOnBand=0; iOnBand < nSteps; iOnBand++)
	{
		::SetRect(&rectFill,
			
							(int)(iOnBand*fStep),
							0,
							(int)((iOnBand+1)*fStep),
							rectClient.bottom+1);
		
		VERIFY(brush.CreateSolidBrush(RGB(r + rStep*iOnBand, g + gStep*iOnBand, b + bStep*iOnBand)));
		memDC.FillRect(&rectFill, &brush);
		VERIFY(brush.DeleteObject());
		
		if(rectFill.right > nMaxWidth)
		{
			::SetRect(&rectFill,rectFill.right,0,rectClient.right,rectClient.bottom);
			VERIFY(brush.CreateSolidBrush(m_clrBkGround));
			memDC.FillRect(&rectFill, &brush);
			VERIFY(brush.DeleteObject());
			return;
		}
	}
}


void CPDE_PrinterGradientProgressCtrl::OnPaint() 
{
	CPaintDC dc(this); 
	
	
	int nLower,nUpper;
	GetRange(nLower, nUpper);
	int nPos;
	nPos = GetPos();
	if(nPos <= nLower||nPos >= nUpper)
	{
		CRect rect;
		GetClientRect(rect);
		CBrush brush;
		brush.CreateSolidBrush(::GetSysColor(COLOR_3DFACE));
		dc.FillRect(&rect, &brush);
		VERIFY(brush.DeleteObject());
		return;
	}

	CRect rectClient;
	GetClientRect(rectClient);
	float maxWidth = (float)nPos/(float)nUpper*(float)rectClient.right;
	
	
	DrawGradient(&dc, rectClient, (int)maxWidth);
	
	if(m_bShowPercent)
	{
		CString percent;
		percent.Format(L"%d%%", (int)(100*(float)nPos/nUpper));
		dc.SetTextColor(m_clrText);
		dc.SetBkMode(TRANSPARENT);
		dc.DrawText(percent, &rectClient, DT_VCENTER|DT_CENTER|DT_SINGLELINE);
	}

	
}

