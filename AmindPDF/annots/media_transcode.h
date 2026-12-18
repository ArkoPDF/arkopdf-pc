#pragma once

#include <windows.h>






struct CAmdTranscodeJob
{
	CAmdTranscodeJob()
		: lCancel(0)
		, lProgress(0)		
		, lState(0)			
		, fDuration(0.0)
	{
	}
	CString			csSrc;
	CString			csDst;
	volatile LONG	lCancel;
	volatile LONG	lProgress;
	volatile LONG	lState;
	CString			csError;
	double			fDuration;
};


UINT AFX_CDECL AmdTranscodeThreadProc(LPVOID pParam);



CString AmdTranscodeMakeTempPath(const CString& csSrcPath);
