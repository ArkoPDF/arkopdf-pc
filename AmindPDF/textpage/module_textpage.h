#pragma once;
#include "../internalSDK/iAmdEdt_Module.h"

class CAmdEdt_SelTextTool;
class CAmdEdt_TextModule : public iAmdEdt_Module
{
public:
	CAmdEdt_TextModule();
	virtual ~CAmdEdt_TextModule();

	virtual const char* GetName();
	virtual void Init(iAmdEdt_App* pApp);
	virtual void Exit();

	virtual void Execute(int iCmdID);
	virtual void LoadTools();

protected:
	CAmdEdt_SelTextTool* m_pSelTextTool;
	iAmdEdt_App* m_pApp;
};

iAmdEdt_Module* AmdEdt_CreateTextModule(HMODULE hModule, iAmdEdt_App* pApp);

