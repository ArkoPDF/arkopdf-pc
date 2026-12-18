#pragma once

#include "arkopdf/IOcrService.h"


class CGenericOcr : public IOcrService
{
public:
	BOOL IsAvailable() const override { return FALSE; }
	BOOL Recognize(LPCTSTR, LPCTSTR, LPCTSTR, CString&, iAmdEdt_Progress*,
	               CString& csErrOut, int* pnErrOut = NULL) override
	{
		if (pnErrOut) *pnErrOut = AmdApiErrUnsupported;
		return FALSE;
	}
};
