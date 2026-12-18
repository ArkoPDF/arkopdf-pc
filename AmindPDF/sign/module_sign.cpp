#include "pch.h"
#include "module_sign.h"
#include "sign_place_tool.h"
#include "../internalSDK/iAmdEdt_Names.h"
#include "../internalSDK/iAmdEdt_App.h"

CAmdEdt_SignModule::CAmdEdt_SignModule()
{
	m_pApp = NULL;
	m_pPlaceSignTool = NULL;
}

CAmdEdt_SignModule::~CAmdEdt_SignModule()
{
	if (m_pPlaceSignTool) {
		delete m_pPlaceSignTool;

	}
}

const char* CAmdEdt_SignModule::GetName()
{
	return "Signature";
}
void CAmdEdt_SignModule::Init(iAmdEdt_App* pApp)
{
	m_pApp = pApp;

}
void CAmdEdt_SignModule::Exit()
{
	delete this;
}

void CAmdEdt_SignModule::Execute(int iCmdID) {}
void CAmdEdt_SignModule::LoadTools()
{
	m_pPlaceSignTool = new CAmdEdt_PlaceSignTool;
	m_pPlaceSignTool->Init(m_pApp);
	m_pApp->AddTool(m_pPlaceSignTool);
	m_pApp->RegisterDocumentEvent(m_pPlaceSignTool);
	m_pApp->RegisterPlaceSignEvents(m_pPlaceSignTool);
}

iAmdEdt_Module* AmdEdt_CreateSignModule(HMODULE hModule, iAmdEdt_App* pApp)
{
	CAmdEdt_SignModule* pModule = new CAmdEdt_SignModule;
	pModule->Init(pApp);
	return pModule;
}