#include "pch.h"
#include "module_editconten.h"
#include "tool_editpara.h"
#include "tool_editimage.h"
#include "tool_editobj.h"
#include "../internalSDK/iAmdEdt_Names.h"
#include "../internalSDK/iAmdEdt_App.h"

CAmdEdt_EditContentModule::CAmdEdt_EditContentModule()
{
	m_pParaTool = NULL;
	m_pImageTool = NULL;
	m_pObjectTool = NULL;
	m_pApp = NULL;

}
CAmdEdt_EditContentModule::~CAmdEdt_EditContentModule()
{
	if (m_pParaTool) {
		delete m_pParaTool;
		m_pParaTool = NULL;
	}
	if (m_pImageTool) {
		delete m_pImageTool;
		m_pImageTool = NULL;
	}
	if (m_pObjectTool) {
		delete m_pObjectTool;
		m_pObjectTool = NULL;
	}
}

const char* CAmdEdt_EditContentModule::GetName()
{
	return MNAME_EIDTCONTENT;
}
void CAmdEdt_EditContentModule::Init(iAmdEdt_App* pApp)
{
	m_pApp = pApp;
}
void CAmdEdt_EditContentModule::Exit() 
{

	delete this;
}

void CAmdEdt_EditContentModule::Execute(int iCmdID)
{

}
void CAmdEdt_EditContentModule::LoadTools()
{
	m_pParaTool = new CAmdEdt_EditParaTool;
	m_pParaTool->Init(m_pApp);
	m_pApp->AddTool(m_pParaTool);
	m_pApp->RegisterDocumentEvent(m_pParaTool);
	m_pApp->RegisterTextFormatEvent(m_pParaTool);

	m_pImageTool = new CAmdEdt_AddImageTool;
	m_pImageTool->Init(m_pApp);
	m_pApp->AddTool(m_pImageTool);




}

iAmdEdt_Module* AmdEdt_CreateEditContentModule(HMODULE hModule, iAmdEdt_App* pApp)
{
	CAmdEdt_EditContentModule* pModule = new CAmdEdt_EditContentModule;
	pModule->Init(pApp);
	return pModule;
}




CAmdEdt_PageObjHandlerParam::CAmdEdt_PageObjHandlerParam(IPDF_PageObject* pPageObj, iAmdEdt_PageView* pPageView)
{
	m_pPageObj = pPageObj;
	m_pPageView = pPageView;
	
}
CStringA CAmdEdt_PageObjHandlerParam::GetType()
{
	if (m_csSelType.IsEmpty()) {
		if (m_pPageObj->GetImageObject()) {
			m_csSelType = "ImgObj";
		}
		else if (m_pPageObj->GetPathObject()) {
			m_csSelType = "PathObj";
		}
		else {
			m_csSelType = "PageObj";
		}
	}
	
	return m_csSelType;
}
void* CAmdEdt_PageObjHandlerParam::GetPrivate()
{
	return m_pPageObj;
}
int CAmdEdt_PageObjHandlerParam::GetSubType() {
	if (m_pPageObj->GetImageObject()) {
		return PAGEOBJ_IMAGE;
	}
	else if (m_pPageObj->GetPathObject()) {
		return PAGEOBJ_PATH;
	}
	return 0;
	
}
CStringA CAmdEdt_PageObjHandlerParam::GetSelectionType()
{
	return GetType();
}
iAmdEdt_HandlerParam* CAmdEdt_PageObjHandlerParam::Clone()
{
	CAmdEdt_PageObjHandlerParam* pClone = new CAmdEdt_PageObjHandlerParam(m_pPageObj, m_pPageView);
	return pClone;
}

















































































































