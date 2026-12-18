#pragma once
#include "Amd_emailsender.h"
#define WIN32_LEAN_AND_MEAN
#include "Windows.h"

#include <string>
#include "Outlook2010MAPIHeaders\MAPIDefS.h"
#include "Outlook2010MAPIHeaders\MAPIForm.h"
#include "Outlook2010MAPIHeaders\MAPIUtil.h"





class LPADRLISTWrapper
{
public:
	LPADRLISTWrapper(LPADRLIST pAdrList)
		:pAdrList_(pAdrList)
	{
		assert(pAdrList);
	}
	virtual ~LPADRLISTWrapper()
	{
		FreePadrlist(pAdrList_);
	}
private:
	LPADRLISTWrapper(const LPADRLISTWrapper &);
	LPADRLISTWrapper &operator = (const LPADRLISTWrapper &);
	LPADRLIST pAdrList_;
};

class LPSRowSetWrapper
{
public:
	LPSRowSetWrapper(LPSRowSet pRowSet)
		:pRowSet_(pRowSet)
	{
		assert(pRowSet);
	}
	virtual ~LPSRowSetWrapper()
	{
		FreeProws(pRowSet_);
	}
private:
	LPSRowSetWrapper(const LPSRowSetWrapper &);
	LPSRowSetWrapper &operator=(const LPSRowSetWrapper);
	LPSRowSet pRowSet_;
};






class MapiEmailSender : public HelperEmailSender
{
public:
	







    MapiEmailSender(const std::wstring &mapiClientName, HWND hParentWnd, 
        bool showUI, bool allowUseAgent);
    virtual EmailResult SendImpl();

private:
	




    EmailResult SendImpl_MapiV0();
	




    EmailResult SendImpl_MapiV1();

	





	EmailResult SendImpl_SendMailW(bool loadMapi32FromSystem);

	



	EmailResult SendImpl_OOM();

	EmailResult FillInAttachments(LPMESSAGE lpMessage);

	





	EmailResult FillRecipients(LPMAPISESSION lpMapiSession, LPMESSAGE lpMessage);

	




    EmailResult SendImpl_UseAgent();

	




	HRESULT InitMapiV1();

	


	HRESULT LogonSession(LPMAPISESSION *lppSession);

	template<class Prop>
	EmailResult HandleError(EmailResult::ErrorCode errorCode,
		HRESULT hResult,Prop prop)
	{
		EmailResult result;
		 
		LPMAPIERROR mapiError = 0;
		UINT ret = prop->GetLastError(hResult,MAPI_UNICODE,&mapiError);
		if(ret == S_OK)
		{
			if(mapiError && mapiError->lpszError)
			{
				result.setSpecificErrorMessage(mapiError->lpszError);
			}
		}

		result.setErrorCode(errorCode);
		result.setSpecificErrorCode(hResult);
		return result;
	}

	template<class Prop>
	void ShowErrorMessage(
		HRESULT hResult,Prop prop)
	{
		LPMAPIERROR mapiError = 0;
		UINT ret = prop->GetLastError(hResult,MAPI_UNICODE,&mapiError);
		if(ret == S_OK)
		{
			if(mapiError && mapiError->lpszError)
			{
				MessageBox(hParentWnd_,mapiError->lpszError,L"Microsoft Outlook",MB_OK|MB_ICONWARNING);
			}
		}

	}

	EmailResult HandleError(EmailResult::ErrorCode errorCode,
		HRESULT hResult)
	{
		EmailResult result;

		result.setErrorCode(errorCode);
		result.setSpecificErrorCode(hResult);
		return result;
	}

	std::wstring mapiClientName_;
    bool showUI_;
    HWND hParentWnd_;
    bool allowUseAgent_;  
};
