#pragma once

#include "../internalSDK/iAmdEdt_Module.h"
#include "../internalSDK/iAmdEdt_Handlers.h"

class CAmdEdt_PlaceSignTool;

class CAmdEdt_SignModule : public iAmdEdt_Module
{
public:
	CAmdEdt_SignModule();
	virtual ~CAmdEdt_SignModule();

	virtual const char* GetName();
	virtual void Init(iAmdEdt_App* pApp);
	virtual void Exit();

	virtual void Execute(int iCmdID);
	virtual void LoadTools();

protected:
	CAmdEdt_PlaceSignTool* m_pPlaceSignTool;
	iAmdEdt_App* m_pApp;
};

iAmdEdt_Module* AmdEdt_CreateSignModule(HMODULE hModule, iAmdEdt_App* pApp);
