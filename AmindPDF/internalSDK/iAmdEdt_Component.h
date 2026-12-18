#pragma once










enum iAmdEdt_ComponentStatus
{
	AMDCOMP_OK = 0,             
	AMDCOMP_NEEDS_INSTALL = 1,  
	AMDCOMP_DECLINED = 2,       
	AMDCOMP_FAILED = 3,         
	AMDCOMP_UNSUPPORTED = 4     
};

struct iAmdEdt_Component
{
	unsigned structSize;   

	
	int (*Status)(const char* id, const char* minVersion);

	
	
	
	int (*Ensure)(const char* id, const char* minVersion, wchar_t* err, int cchErr);

	
	
	const wchar_t* (*Path)(const char* id);
};
