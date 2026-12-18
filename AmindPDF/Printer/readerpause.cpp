


#include "pch.h"
#include "pdfprint.h"

#include <winspool.h>

#include "baseprinter.h"
#include "process.h"

#include "ptprocess.h"
#include "dlgprinter.h"
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#define new DEBUG_NEW
#endif

CReader_Pause::CReader_Pause()
: m_Ticks(0)
, m_StartTime(0)
{

}

CReader_Pause::~CReader_Pause()
{

}

void CReader_Pause::SetTicks(DWORD ticks)
{
	this->m_StartTime = GetTickCount();
	this->m_Ticks = ticks;
}


BOOL CReader_Pause::NeedToPause()
{

	DWORD curTime = 0;
	curTime = GetTickCount();
	if ((curTime - m_StartTime)>this->m_Ticks){
		return TRUE;
	}
	else{
		return FALSE;
	}
	return TRUE;
}
