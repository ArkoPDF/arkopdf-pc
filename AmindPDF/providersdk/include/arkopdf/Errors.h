#pragma once

#include "Types.h"


CString AmdErrText(int nErr, LPCTSTR pszServerMsg);
CString AmdAiErrText(int nErr, LPCTSTR pszServerMsg);
CString AmdApiErrorText(const CApiError& err);
