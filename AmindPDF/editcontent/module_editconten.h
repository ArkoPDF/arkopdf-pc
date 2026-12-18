#pragma once
#include "../internalSDK/iAmdEdt_Module.h"
#include "../internalSDK/iAmdEdt_Handlers.h"

class CAmdEdt_EditParaTool;
class CAmdEdt_AddImageTool;
class CAmdEdt_EditObjectTool;

class IPDF_PageObject;


class CAmdEdt_PageObjMousePointHanderMgr;

class CAmdEdt_EditContentModule : public iAmdEdt_Module
{
public:
	CAmdEdt_EditContentModule();
	virtual ~CAmdEdt_EditContentModule();

	virtual const char* GetName();
	virtual void Init(iAmdEdt_App* pApp);
	virtual void Exit();

	virtual void Execute(int iCmdID);
	virtual void LoadTools();

protected:
	CAmdEdt_EditParaTool* m_pParaTool;
	
	iAmdEdt_App* m_pApp;
	CAmdEdt_AddImageTool* m_pImageTool;
	CAmdEdt_EditObjectTool* m_pObjectTool;
	
};

iAmdEdt_Module* AmdEdt_CreateEditContentModule(HMODULE hModule, iAmdEdt_App* pApp);



class CAmdEdt_PageObjHandlerParam : public iAmdEdt_HandlerParam
{
public:
	CAmdEdt_PageObjHandlerParam(IPDF_PageObject* pPageObj, iAmdEdt_PageView* pPageView);
	~CAmdEdt_PageObjHandlerParam() {}
	virtual void Release() { delete this; }
	virtual CStringA GetType();
	virtual void* GetPrivate();
	virtual int GetSubType();
	virtual CStringA GetSelectionType();
	virtual iAmdEdt_HandlerParam* Clone();
	virtual iAmdEdt_PageView* GetPageView() { return m_pPageView; }


	void ResetAnnot(IPDF_PageObject* pPageObj) { m_pPageObj = pPageObj; }
protected:
	iAmdEdt_PageView* m_pPageView;
	IPDF_PageObject* m_pPageObj;
	CStringA m_csSelType;

};







































