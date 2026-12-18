#pragma once

#include "Types.h"
#include "Progress.h"
#include "Stream.h"
#include "IAccountService.h"
#include "ICloudService.h"
#include "IConvertService.h"
#include "IAiService.h"
#include "ITranslateService.h"
#include "IOcrService.h"












class IArkoProvider
{
public:
	virtual ~IArkoProvider() {}

	virtual IAccountService*   Account()   = 0;
	virtual ICloudService*     Cloud()     = 0;
	virtual IConvertService*   Convert()   = 0;
	virtual IAiService*        Ai()        = 0;
	virtual ITranslateService* Translate() = 0;
	virtual IOcrService*       Ocr()       = 0;
};


IArkoProvider* CreateArkoProvider();


void DestroyArkoProvider(IArkoProvider* pProvider);
