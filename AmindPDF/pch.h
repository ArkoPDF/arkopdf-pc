





#ifndef PCH_H
#define PCH_H


#include "framework.h"
#include "PDSDK/include/ipdf_base.h"
#include "PDSDK/include/ipdf_document.h"
#include "PDSDK/include/ipdf_page.h"
#include "PDSDK/include/ipdf_pageobject.h"
#include "PDSDK/include/ipdf_pagetext.h"
#include "PDSDK/include/ipdf_pageprocess.h"
#include "PDSDK/include/ipdf_annots.h"
#include "PDSDK/include/ipdf_bookmark.h"
#include "PDSDK/include/ipdf_paragraph.h"
#include "PDSDK/include/ipdf_render.h"
#include "PDSDK/include/ipdf_sign.h"
#include "PDSDK/include/ipdf_formfill.h"
#include "PDSDK/include/ipdf_attatchment.h"
#include "PDSDK/include/ipdf_photobook.h"

#ifdef _DEBUG
#pragma comment(lib, "../sdk/lib/debug/ArkoPDFCore.lib")


#else
#pragma comment(lib, "../sdk/lib/release/ArkoPDFCore.lib")
#endif

#pragma comment(lib, "Rpcrt4.lib")
#pragma warning(disable:4786)











#pragma comment(lib, "mapi32")


#include "internalSDK/iAmdEdt_Names.h"
#include "internalSDK/iAmdEdt_Module.h"
#include "internalSDK/iAmdEdt_App.h"
#include "internalSDK/iAmdEdt_Document.h"
#include "internalSDK/iAmdEdt_PageView.h"
#include "internalSDK/iAmdEdt_Tool.h"
#include "internalSDK/iAmdEdt_Events.h"
#include "internalSDK/iAmdEdt_FontMapper.h"
#include <afxcontrolbars.h>



BOOL AmdConfirmTrialSave();








#endif 
