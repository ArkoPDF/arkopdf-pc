#pragma once

#include <vector>

class iAmdEdt_Progress;










namespace ocr {


struct OcrLangOption
{
	CString csTag;      
	CString csName;     
	bool bInstalled;    
};









void ListOcrLangOptions(std::vector<OcrLangOption>& out);

enum LangCapResult
{
	LangCapOk = 0,
	LangCapCanceled,        
	LangCapNotFound,        
	LangCapInstallFailed,   
	LangCapUnsupported,     
};



LangCapResult IsLangCapInstalled(const CString& csTag, bool& bInstalled, CString& csDetail);


LangCapResult ListInstalledLangCaps(CStringArray& arrTags, CString& csDetail);



LangCapResult InstallLangCap(const CString& csTag, iAmdEdt_Progress* pProgress,
                             CString& csDetail);

} 
