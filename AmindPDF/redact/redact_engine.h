#pragma once

#include "../internalSDK/iAmdEdt_App.h"
#include "../internalSDK/iAmdEdt_Document.h"
#include "../internalSDK/iAmdEdt_PageView.h"
#include "../PDSDK/include/ipdf_annots.h"
#include "../PDSDK/include/ipdf_page.h"

#include <vector>

struct RedactApplyResult
{
	int marks;
	int objects;
	int pages;
	int error;		
};


struct RedactAppearance
{
	COLORREF fill;
	BOOL overlay;
	CString overlayText;
	CString fontName;
	int fontSize;
	COLORREF fontColor;
	int align;		
};

struct RedactMarkInfo
{
	int page;
	int index;
	IPDF_Annot* annot;
	PDSDK_FloatRect rect;
	CString text;
};

typedef void (*RedactProgressFn)(int percent, void* user);

class CAmdEdt_RedactEngine
{
public:
	static RedactAppearance& Appearance();

	static const wchar_t* MarkSubject();
	static const wchar_t* AppliedSubject();

	static bool IsMark(IPDF_Annot* pAnnot);

	static int CountMarks(iAmdEdt_Document* pDoc);
	static void CollectMarks(iAmdEdt_Document* pDoc, std::vector<RedactMarkInfo>& marks);

	static IPDF_Annot* CreateMark(iAmdEdt_PageView* pPageView, PDSDK_FloatRect rect);
	static CString GetMarkText(IPDF_Annot* pAnnot);
	static void SetMarkText(IPDF_Annot* pAnnot, const CString& text);

	static RedactApplyResult Apply(iAmdEdt_App* pApp, RedactProgressFn fn = NULL, void* user = NULL, int pageFrom = -1, int pageTo = -1);
	static int ClearMarks(iAmdEdt_App* pApp);
	static bool RemoveMark(iAmdEdt_App* pApp, IPDF_Annot* pAnnot);
	static int RemoveAttachmentsAndBookmarks(iAmdEdt_Document* pDoc);
};
