#include "pch.h"
#include "module_textpage.h"
#include "tool_seltext.h"
#include "../internalSDK/iAmdEdt_Names.h"
#include "../internalSDK/iAmdEdt_App.h"

CAmdEdt_TextModule::CAmdEdt_TextModule() 
{
	m_pSelTextTool = NULL;
	m_pApp = NULL;
}
CAmdEdt_TextModule::~CAmdEdt_TextModule()
{
	if (m_pSelTextTool) {
		m_pSelTextTool->Destroy();
	
		m_pSelTextTool = NULL;
	}
}

const char* CAmdEdt_TextModule::GetName()
{
	return MNAME_SELECTTEXT;
}
void CAmdEdt_TextModule::Init(iAmdEdt_App* pApp)
{
	m_pApp = pApp;
	
}
void CAmdEdt_TextModule::Exit()
{
	
	delete this;
}
void CAmdEdt_TextModule::Execute(int iCmdID)
{

}
void CAmdEdt_TextModule::LoadTools()
{
	m_pSelTextTool = new CAmdEdt_SelTextTool;
	m_pSelTextTool->Init(m_pApp);
	m_pApp->AddTool(m_pSelTextTool);
}

iAmdEdt_Module* AmdEdt_CreateTextModule(HMODULE hModule, iAmdEdt_App* pApp)
{
	CAmdEdt_TextModule* pModule = new CAmdEdt_TextModule;
	pModule->Init(pApp);
	return pModule;
}