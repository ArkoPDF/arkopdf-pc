#include "pch.h"

#include "Amd_emailsender.h"
#include "Amd_emailerros.h"

#include "Amd_mapiemailsender.h"
#include "Amd_emailutil.h"
#define INITGUID
#define USES_IID_IPersistMessage
#define USES_IID_IMAPIForm
#define USES_IID_IMAPIViewAdviseSink
#define USES_IID_IMAPIViewContext
#define USES_IID_IMAPIMessageSite
#define USES_PS
#include <guiddef.h>
#include <libloaderapi.h>







#include "Outlook2010MAPIHeaders\MAPIGuid.h"
#include "Outlook2010MAPIHeaders\MAPI.h"
#include "Outlook2010MAPIHeaders\mapix.h"
#include "Outlook2010MAPIHeaders\MAPIForm.h"
#include "Outlook2010MAPIHeaders\MAPIUtil.h"
#include "Outlook2010MAPIHeaders\edkmdb.h"
#include "MapiStubLibrary\StubUtils.h"


#include <vector>
#include <comdef.h>
#include <atltypes.h>




#include <atlcom.h>




using namespace std;

#define PRINT_REF(pObj) pObj;


DEFINE_OLEGUID(PSETID_Common,MAKELONG(0x2000+(0x8),0x0006),0,0);

#define MAPI_SEND_NO_RICH_INFO          ((ULONG) 0x00010000)
#define ENCODING_PREFERENCE             ((ULONG) 0x00020000)
#define ENCODING_MIME                   ((ULONG) 0x00040000)
#define BODY_ENCODING_HTML              ((ULONG) 0x00080000)
#define BODY_ENCODING_TEXT_AND_HTML     ((ULONG) 0x00100000)
#define MAC_ATTACH_ENCODING_UUENCODE    ((ULONG) 0x00200000)
#define MAC_ATTACH_ENCODING_APPLESINGLE ((ULONG) 0x00400000)
#define MAC_ATTACH_ENCODING_APPLEDOUBLE ((ULONG) 0x00600000)
#define OOP_DONT_LOOKUP                 ((ULONG) 0x10000000)

typedef struct
{ 
	DWORD dwFlags; 
	BYTE ProviderUID[16]; 
	DWORD dwBitmask; 
} ONEOFFEIDHEADER, FAR *LPONEOFFEIDHEADER;

EmailResult MapiEmailSender::SendImpl()
{
    EmailResult result;

    
	
	if(mail_.CanConvertToLocal8Bit())
	{
		result = SendImpl_MapiV0();
	}
	else if(mapiClientName_ == L"Microsoft Outlook"
		&& GetOutlookMajorVersion() < 15)
	{
		
		result = SendImpl_MapiV0();
	}
	else if(IsMAPISendMailW_SupportedBySystem())
	{
		
		result = SendImpl_SendMailW(true);
	}
	
	
	
	
	
	else if(allowUseAgent_ 
		&& IsMapiClientNeedAgent(mapiClientName_))
    {
        
		
		if(IsMailAgentAvailable())
		{
			result = SendImpl_UseAgent();
		}
		else
		{
			
			result = SendImpl_MapiV0();
		}
    }
	else if(IsMAPISendMailWAvailable(mapiClientName_))
	{
		result = SendImpl_SendMailW(false);
	}
	
	
	
	
	
	
	else
    {
        
        result = SendImpl_MapiV0();
    }

	if(result.errorCode() == EmailResult::NoError)
	{
		NotifySendProgress(1);
	}
	else
	{
		NotifySendProgress(0);
	}
    NotifySendFinished(result);
    return result;
}

static bool CanConvertToLocal8Bit(const std::wstring &src)
{
    if(src.empty())
    {
        return TRUE;
    }
    BOOL bUsedDefaultChar = FALSE;
    int nSizeRequired = WideCharToMultiByte(CP_ACP,WC_NO_BEST_FIT_CHARS,src.c_str(),src.size(),
        0,0,"?",&bUsedDefaultChar);
    if(!nSizeRequired || bUsedDefaultChar)
    {
        return false;
    }
    else
    {
        return true;
    }
}


class SendImpl_MapiV0_Resources
{
public:
    SendImpl_MapiV0_Resources()
    {

    }
    ~SendImpl_MapiV0_Resources()
    {
        
        for(int i = 0; i < attachmentsToDelete.size(); i++)
        {
            BOOL deleteFileOk = DeleteFileW(attachmentsToDelete[i].c_str());
			int lastError = GetLastError();
            assert(deleteFileOk && "Could not delete copied attachment.");
			
        }
        for(int i = 0; i < directoriesToDelete.size(); i++)
        {
            BOOL removeDirectoryOk = RemoveDirectoryW(directoriesToDelete[i].c_str());
			int lastError = GetLastError();
            assert(removeDirectoryOk && "Could not remove the temp directory created");
			if(!removeDirectoryOk)
			{
				
			}
        }

    }

    vector<wstring> directoriesToDelete;
    vector<wstring> attachmentsToDelete;
private:
    SendImpl_MapiV0_Resources(const SendImpl_MapiV0_Resources &);
    SendImpl_MapiV0_Resources &operator=(const SendImpl_MapiV0_Resources &);
};

EmailResult MapiEmailSender::SendImpl_MapiV0()
{
    
	EmailResult result;

	NotifySendProgress(0.25);

    
    SendImpl_MapiV0_Resources resources;

	
    SetMAPIHandle(LoadMAPIFromSystemDir());

	NotifySendProgress(0.35);


	
	if(IsAborting())
	{
		result.setErrorCode(EmailResult::UserCancelled);
		return result;
	}

    
    
    
    MapiMessage message;
    memset(&message, 0, sizeof(message));
    message.ulReserved = 0;
    
    
    std::string subject = Utf16ToLocal8Bit(mail_.subject());
    message.lpszSubject = const_cast<LPSTR>(subject.c_str());
    std::string bodyText = Utf16ToLocal8Bit(mail_.message());
    message.lpszNoteText = const_cast<LPSTR>(bodyText.c_str());
    message.lpszMessageType = 0;  
    message.lpszDateReceived = 0;  
    message.lpszConversationID = 0;  
    message.flFlags = 0;
    message.lpOriginator = 0;  

    
    message.nRecipCount = mail_.toRecipientCount();  
    message.nRecipCount += mail_.ccRecipientCount();
    message.nRecipCount += mail_.bccRecipientCount();
    unique_ptr<MapiRecipDesc[]> recips;
    if(message.nRecipCount)
    {
        recips.reset(new MapiRecipDesc[message.nRecipCount]);
    }
    else
    {
        showUI_ = true;
    }

    
    
    
    
    
    
    
    vector<string> names;
    vector<string> addresses;
    names.resize(message.nRecipCount);
    addresses.resize(message.nRecipCount);

    int index = 0;
    for(int i = 0; i < mail_.toRecipientCount(); i++)
    {
        recips[index].ulReserved = 0;
        recips[index].ulRecipClass = MAPI_TO;

        names[index] = Utf16ToLocal8Bit(mail_.toRecipient(i));
        recips[index].lpszName = const_cast<LPSTR>(names[index].c_str());

        addresses[index] = "SMTP:";
        addresses[index] += Utf16ToLocal8Bit(mail_.toRecipient(i));
        recips[index].lpszAddress = const_cast<LPSTR>(addresses[index].c_str());
        recips[index].ulEIDSize = 0;
        recips[index].lpEntryID = 0;
        index++;
    }
    for(int i = 0; i < mail_.ccRecipientCount(); i++)
    {
        recips[index].ulReserved = 0;
        recips[index].ulRecipClass = MAPI_CC;

        names[index] = Utf16ToLocal8Bit(mail_.ccRecipient(i));
        recips[index].lpszName = const_cast<LPSTR>(names[index].c_str());
        addresses[index] = "SMTP:";
        addresses[index] += Utf16ToLocal8Bit(mail_.ccRecipient(i));
        recips[index].lpszAddress = const_cast<LPSTR>(addresses[index].c_str());
        recips[index].ulEIDSize = 0;
        recips[index].lpEntryID = 0;
        index++;
    }
    for(int i = 0; i < mail_.bccRecipientCount(); i++)
    {
        recips[index].ulReserved = 0;
        recips[index].ulRecipClass = MAPI_BCC;

        names[index] = Utf16ToLocal8Bit(mail_.bccRecipient(i));
        recips[index].lpszName = const_cast<LPSTR>(names[index].c_str());
        addresses[index] = "SMTP:";
        addresses[index] += Utf16ToLocal8Bit(mail_.bccRecipient(i));
        recips[index].lpszAddress = const_cast<LPSTR>(addresses[index].c_str());
        recips[index].ulEIDSize = 0;
        recips[index].lpEntryID = 0;
        index++;
    }

    message.lpRecips = recips.get();  

    
    message.nFileCount = mail_.attachmentCount();
    unique_ptr<MapiFileDesc[]> files;
    if(message.nFileCount != 0)
    {
        files.reset(new MapiFileDesc[message.nFileCount]);
		memset(files.get(),0,sizeof(MapiFileDesc) * message.nFileCount); 
    }
    
    vector<string> attachmentPaths;
    vector<string> attachmentNames;
    attachmentPaths.resize(message.nFileCount);
    attachmentNames.resize(message.nFileCount);
    for(int i = 0; i < message.nFileCount; i++)
    {
        std::wstring attachmentName = mail_.attachment(i).displayName();
        std::wstring attachmentPath = mail_.attachment(i).fullPath();
        if(attachmentPath.empty())
        {
            continue;
        }

        
        if(attachmentName.empty())
        {
            size_t pos = attachmentPath.rfind(L'\\');
            if(pos == std::wstring::npos)
            {
                EmailResult error;
                error.setErrorCode(EmailResult::AttachmentError);
                return error;
            }
            attachmentName = attachmentPath.substr(pos+1);
            if(attachmentName.empty())
            {
               EmailResult error;
                error.setErrorCode(EmailResult::AttachmentError);
                return error;
            }
        }
        
        
        std::wstring attachmentExt;
        size_t pos = attachmentName.rfind(L'.');
        if(pos != std::wstring::npos)
        {
            attachmentExt = attachmentName.substr(pos+1);
        }

        
        if(!CanConvertToLocal8Bit(attachmentExt))
        {
            attachmentExt = L"";
        }

        
        
        
        if(!CanConvertToLocal8Bit(attachmentName))
        {
            attachmentName = L"attachment";  
            if(i != 0)
            {
                wchar_t buf[100] = L"";
                _itow_s(i,buf,10);
                attachmentName += buf;
            }
            if(!attachmentExt.empty())
            {
                attachmentName += L".";
                attachmentName += attachmentExt;
            }
        }

        
        
        bool attachmentCopied = false;
        if(!CanConvertToLocal8Bit(attachmentPath))
        {
           
            wchar_t tempPathBuf[MAX_PATH] = L"";
            GetTempPathW(MAX_PATH,tempPathBuf);
            wchar_t tempFilePath[MAX_PATH] = L"";
            UINT getTempFileNameRet = GetTempFileNameW(tempPathBuf,L"arkopdf",0,tempFilePath);
            assert(getTempFileNameRet != 0 && "GetTempFileNameW failed.");
            BOOL delFileRet = DeleteFileW(tempFilePath);
            assert(delFileRet && "DeleteFile failed.");
            BOOL createDirRet = CreateDirectory(tempFilePath,NULL);
            assert(createDirRet && "CreateDirectory failed.");
            resources.directoriesToDelete.push_back(tempFilePath);

            std::wstring attachmentCopiedPath = tempFilePath;
            if(attachmentCopiedPath.back() != L'\\')
            {
                attachmentCopiedPath += L"\\";
            }
            attachmentCopiedPath += L"attachment";

            
            BOOL ret = CopyFile(attachmentPath.c_str(),attachmentCopiedPath.c_str(),FALSE);
            assert(ret && "CopyFile failed.");
            if(!ret)
            {
                EmailResult error;
                error.setErrorCode(EmailResult::AttachmentError);
                return error;
            }

			
			assert(attachmentCopiedPath.size() < MAX_PATH);
			DWORD attribute = GetFileAttributes(attachmentCopiedPath.c_str());
			if(attribute != INVALID_FILE_ATTRIBUTES)
			{
				if(attribute & FILE_ATTRIBUTE_READONLY)
				{
				BOOL ok = SetFileAttributes(attachmentCopiedPath.c_str(),attribute & ~FILE_ATTRIBUTE_READONLY);
					
				}
			}
			else
			{
				
			}

            resources.attachmentsToDelete.push_back(attachmentCopiedPath);

            attachmentPath = attachmentCopiedPath;
        }

        files[i].ulReserved = 0;
        files[i].flFlags = 0;
		if(mail_.message().empty())
		{
			
			files[i].nPosition = (ULONG)-1;
		}
		else
		{
			
			files[i].nPosition = (ULONG)0;  
		}
        attachmentPaths[i] = Utf16ToLocal8Bit(attachmentPath);
        files[i].lpszPathName = const_cast<LPSTR>(attachmentPaths[i].c_str());  
        attachmentNames[i] = Utf16ToLocal8Bit(attachmentName);
        files[i].lpszFileName = const_cast<LPSTR>(attachmentNames[i].c_str());
        files[i].lpFileType = NULL;
    }
    message.lpFiles = files.get();  

    FLAGS flags = MAPI_LOGON_UI;  
    if(showUI_)
    {
        flags = MAPI_DIALOG;
    }

	
	if(IsAborting())
	{
		result.setErrorCode(EmailResult::UserCancelled);
		return result;
	}




    

	NotifySendNotify(L"BeforeShowUI");


    ULONG ret =  MAPISendMail(0,  
        (ULONG_PTR)hParentWnd_, 
        &message,
        flags,  
        0);

	NotifySendNotify(L"AfterShowUI");



	
	if(IsAborting())
	{
		result.setErrorCode(EmailResult::UserCancelled);
		return result;
	}

    
    result.setSpecificErrorCode(ret);

    if(ret == SUCCESS_SUCCESS )
    {
        result.setErrorCode(EmailResult::NoError);
    }
    else if(ret == MAPI_USER_ABORT)
    {
        result.setErrorCode(EmailResult::UserCancelled);
    }
	else if(ret == MAPI_E_ATTACHMENT_OPEN_FAILURE)
	{
		result.setErrorCode(EmailResult::OpenAttachmentFailed);
	}
    else
    {
        result.setErrorCode(EmailResult::GeneralFailure);
    }

    return result;

}






class MapiEmailSender_ResourceKeeper
{
public:
	MapiEmailSender_ResourceKeeper()
		:mapiInited(false)
		,lpMapiSession(0)
		,lpMsgStoreTable(0)
		,lpMDB(0)
		,lpOutFolder(0)
		,lpMessage(0)
	{
	}
	virtual ~MapiEmailSender_ResourceKeeper()
	{
		if(lpMessage)
		{
			
			ULONG messageRefCount = lpMessage->Release();
			assert(messageRefCount == 0);
			lpMessage = 0;
		}

		if(lpOutFolder)
		{
			
			ULONG refCount = lpOutFolder->Release();
			assert(refCount == 0);
			lpOutFolder = 0;
		}
		if(lpMDB)
		{
			
			
			int waitCount = 0;
			while(true)
			{
				lpMDB->AddRef();
				ULONG curRefCount = lpMDB->Release();
				if(curRefCount == 1)
				{
					break;
				}
				Sleep(100);

				
				
				
				
				
			}
		
			ULONG refCount = lpMDB->Release();

			assert(refCount == 0);
			lpMDB = 0;
		}

		if(lpMsgStoreTable)
		{
	
			ULONG refCount = lpMsgStoreTable->Release();
			assert(refCount == 0);
			lpMsgStoreTable = 0;
		}

		if(lpMapiSession)
		{
			
			int waitCount = 0;
			while(true)
			{
				lpMapiSession->AddRef();
				ULONG curRefCount = lpMapiSession->Release();
				if(curRefCount == 1)
				{
					break;
				}
				Sleep(100);
			}

			HRESULT hResult = lpMapiSession->Logoff(0,0,0);
			
			
			ULONG refCount = lpMapiSession->Release();
			assert(refCount == 0);
			lpMapiSession = 0;
		}

		if(mapiInited)
		{
			MAPIUninitialize();
		}
	}

BOOL mapiInited;
	LPMAPISESSION lpMapiSession;
	LPMAPITABLE lpMsgStoreTable;
	LPMDB lpMDB;
	LPMAPIFOLDER lpOutFolder;
	LPMESSAGE lpMessage;
	LPMAPITABLE lpRecipTable;
	LPSRowSet lpRowEntryIds;
};


EmailResult MapiEmailSender::SendImpl_MapiV1()
{

	MapiEmailSender_ResourceKeeper resourceKeeper;

	HRESULT hResult = S_OK;
	EmailResult result;


	
	TryLoadMapiClientDll(mapiClientName_);

	if (IsAborting())
	{
		result.setErrorCode(EmailResult::UserCancelled);
		return result;
	}

	
	hResult = InitMapiV1();
	if (hResult != S_OK)
	{
		return HandleError(EmailResult::MapiV1InitFailed, hResult);
	}

	resourceKeeper.mapiInited = true;

	
	LPMAPISESSION lpMapiSession = 0;
	hResult = LogonSession(&lpMapiSession);
	if (hResult == MAPI_E_USER_CANCEL)
	{
		return HandleError(EmailResult::GeneralFailure, hResult);
	}
	else if (hResult != S_OK)
	{
		
		return HandleError(EmailResult::GeneralFailure, hResult);
	}
	resourceKeeper.lpMapiSession = lpMapiSession;

	PRINT_REF(lpMapiSession);

	
	
	LPMAPITABLE lpMsgStoreTable = 0;
	hResult = lpMapiSession->GetMsgStoresTable(0, &lpMsgStoreTable);
	if (hResult != S_OK)
	{
		return HandleError(EmailResult::GeneralFailure, hResult, lpMapiSession);
	}
	assert(lpMsgStoreTable);
	resourceKeeper.lpMsgStoreTable = lpMsgStoreTable;

	
	
	static const SizedSPropTagArray(1, columns) =
	{
		1,
		PR_ENTRYID,
	};
	hResult = lpMsgStoreTable->SetColumns((LPSPropTagArray)&columns, TBL_BATCH);
	if (hResult != S_OK)
	{
		return HandleError(EmailResult::GeneralFailure, hResult, lpMsgStoreTable);
	}

	
	
	SPropValue spv;
	SRestriction sres;
	sres.rt = RES_PROPERTY;  
	sres.res.resProperty.relop = RELOP_EQ; 
	sres.res.resProperty.ulPropTag = PR_DEFAULT_STORE;  
	sres.res.resProperty.lpProp = &spv;  
	spv.ulPropTag = PR_DEFAULT_STORE;
	spv.Value.b = true;

	LPSRowSet pRow = 0;
	hResult = HrQueryAllRows(lpMsgStoreTable, (LPSPropTagArray)&columns, &sres, NULL, 0, &pRow);
	if (hResult != S_OK)
	{
		
		return HandleError(EmailResult::GeneralFailure, hResult);
	}

	LPMDB lpMDB = 0;
	SBinary eid = pRow->aRow[0].lpProps[0].Value.bin;
	hResult = lpMapiSession->OpenMsgStore(NULL, eid.cb, (LPENTRYID)eid.lpb, NULL, MDB_WRITE, &lpMDB);
	assert(pRow);
	FreeProws(pRow);
	if (hResult != S_OK)
	{
		return HandleError(EmailResult::GeneralFailure, hResult, lpMapiSession);
	}
	resourceKeeper.lpMDB = lpMDB;

	
	
	static const SizedSPropTagArray(1, validFolderMaskTag) =
	{
		1,
		PR_VALID_FOLDER_MASK,
	};
	ULONG cValues = 0;
	LPSPropValue propValidFolderMask = 0;
	hResult = lpMDB->GetProps((LPSPropTagArray)&validFolderMaskTag, MAPI_UNICODE, &cValues, &propValidFolderMask);
	if (hResult != S_OK)
	{
		assert(!propValidFolderMask);
		return HandleError(EmailResult::GeneralFailure, hResult, lpMDB);
	}
	assert(cValues == 1);
	assert(propValidFolderMask);
	long validFolderMask = propValidFolderMask[0].Value.l;
	MAPIFreeBuffer(propValidFolderMask);

	
	if (!(validFolderMask & FOLDER_IPM_OUTBOX_VALID))
	{
		return HandleError(EmailResult::GeneralFailure, 0);
	}

	
	
	LPSPropValue propOutboxEid = 0;
	cValues = 0;
	static const SizedSPropTagArray(1, outboxEntryIdTag) =
	{
		1,
		PR_IPM_OUTBOX_ENTRYID,
	};
	hResult = lpMDB->GetProps((LPSPropTagArray)&outboxEntryIdTag, MAPI_UNICODE, &cValues, (LPSPropValue *)&propOutboxEid);
	if (hResult != S_OK)
	{
		assert(!propOutboxEid);
		return HandleError(EmailResult::GeneralFailure, hResult, lpMDB);
	}
	assert(cValues == 1);
	assert(propOutboxEid);
	assert(propOutboxEid->ulPropTag == PR_IPM_OUTBOX_ENTRYID);

	
	LPMAPIFOLDER lpOutFolder = 0;
	ULONG type = 0;
	hResult = lpMDB->OpenEntry(propOutboxEid[0].Value.bin.cb, (LPENTRYID)propOutboxEid[0].Value.bin.lpb,
		NULL, MAPI_BEST_ACCESS, &type, (LPUNKNOWN *)&lpOutFolder);
	MAPIFreeBuffer(propOutboxEid);
	propOutboxEid = 0;
	if (hResult != S_OK)
	{
		return HandleError(EmailResult::GeneralFailure, hResult, lpMDB);
	}
	resourceKeeper.lpOutFolder = lpOutFolder;
	assert(lpOutFolder);

	
	LPMESSAGE lpMessage = 0;
	hResult = lpOutFolder->CreateMessage(NULL, 0, &lpMessage);
	if (hResult != S_OK)
	{
		return HandleError(EmailResult::GeneralFailure, hResult, lpOutFolder);
	}
	resourceKeeper.lpMessage = lpMessage;


	
	result = FillRecipients(lpMapiSession, lpMessage);
	if (result.errorCode() != EmailResult::NoError)
	{
		return result;
	}

	
	enum { PROP_SUBJECT, PROP_BODY,PROP_NUM };
	SPropValue messageProps[PROP_NUM] = { 0 };

	std::wstring subject = mail_.subject();
	std::wstring message = mail_.message();
	messageProps[PROP_SUBJECT].ulPropTag = PR_SUBJECT_W;
	messageProps[PROP_SUBJECT].Value.lpszW = (LPWSTR)subject.c_str();

	messageProps[PROP_BODY].ulPropTag = PR_BODY_W;
	messageProps[PROP_BODY].Value.lpszW = (LPWSTR)message.c_str();


	hResult = lpMessage->SetProps(PROP_NUM, messageProps, NULL);
	if (hResult != S_OK)
	{
		return HandleError(EmailResult::GeneralFailure, hResult, lpMessage);
	}

	
	result = FillInAttachments(lpMessage);
	if (result.errorCode() != EmailResult::NoError)
	{
		return result;
	}

	
	
	if (!showUI_)
	{
		
		hResult = lpMessage->SubmitMessage(0);
		if (hResult != S_OK)
		{
			return HandleError(EmailResult::GeneralFailure, hResult, lpMessage);
		}
	}
	else	
	{

		assert(lpMessage);
		assert(lpMapiSession);
		assert(lpOutFolder);

		ULONG cValuesShow = 0;
		enum
		{
			FLAGS,
			
			
			
			NUM_COLS
		};
		static const SizedSPropTagArray(NUM_COLS, sptaShowForm) =
		{
			NUM_COLS,
			PR_MESSAGE_FLAGS,
			
			
			
		};
		LPSPropValue lpspvaShow = NULL;
		hResult = lpMessage->GetProps((LPSPropTagArray)&sptaShowForm, fMapiUnicode, &cValuesShow, &lpspvaShow);
		assert(hResult == S_OK);
		if (FAILED(hResult))
		{
			return HandleError(EmailResult::GeneralFailure, hResult, lpMessage);
		}
		if (!lpspvaShow)
		{
			return HandleError(EmailResult::GeneralFailure, hResult, lpMessage);
		}
		ULONG messageFlags = lpspvaShow[FLAGS].Value.ul;
		MAPIFreeBuffer(lpspvaShow);

		ULONG ulMessageStatus = NULL;


		
		LPMAPIFORMMGR lpFormMgr = 0;
		hResult = MAPIOpenFormMgr(lpMapiSession, &lpFormMgr);
		if (hResult != S_OK)
		{
			return HandleError(EmailResult::GeneralFailure, hResult);
		}
		assert(lpFormMgr);
		IUnknownPtr lpFormMgrPtr(lpFormMgr, false);

		PRINT_REF(lpMapiSession);


		
		LPMAPIFORMINFO lpMAPIFormInfo = 0;
		hResult = lpFormMgr->ResolveMessageClass("IPM.Note", MAPIFORM_EXACTMATCH, NULL, &lpMAPIFormInfo);
		if (hResult != S_OK)
		{
			return HandleError(EmailResult::GeneralFailure, hResult, lpFormMgr);
		}
		assert(lpMAPIFormInfo);
		IUnknownPtr lpMAPIFormInfoPtr(lpMAPIFormInfo, false);

		
		LPPERSISTMESSAGE	lpPersistMessage = NULL;
		hResult = lpFormMgr->CreateForm((ULONG_PTR)hParentWnd_, MAPI_DIALOG, lpMAPIFormInfo, IID_IPersistMessage, (LPVOID *)&lpPersistMessage);
		if (hResult != S_OK)
		{
			return HandleError(EmailResult::GeneralFailure, hResult, lpFormMgr);
		}
		assert(lpPersistMessage);
		IUnknownPtr lpPersistMessagePtr(lpPersistMessage, false);


		PRINT_REF(lpPersistMessage);



		return result;
	}
	return result;
}

EmailResult MapiEmailSender::SendImpl_UseAgent()
{
	EmailResult result;
    return result;

}

MapiEmailSender::MapiEmailSender( 
    const std::wstring &mapiClientName, HWND hParentWnd, bool showUI ,bool allowUseAgent)
    :mapiClientName_(mapiClientName),hParentWnd_(hParentWnd),showUI_(showUI)
    ,allowUseAgent_(allowUseAgent)
{

}

HRESULT MapiEmailSender::InitMapiV1()
{
	HRESULT hResult = S_OK;
	MAPIINIT_0 MAPIINIT= { MAPI_INIT_VERSION, MAPI_MULTITHREAD_NOTIFICATIONS} ;
	hResult = MAPIInitialize(&MAPIINIT);
	return hResult;
}

HRESULT MapiEmailSender::LogonSession( LPMAPISESSION *lppSession )
{
	
	
	
	
	HRESULT hResult = S_OK;

	const int profileMode = MAPI_USE_DEFAULT;

	if(profileMode == MAPI_EXPLICIT_PROFILE)
	{
		NotifySendNotify(L"BeforeShowUI");
	}

	hResult = MAPILogonEx(
		(ULONG_PTR)hParentWnd_,
		NULL,  
		NULL,  
		profileMode | MAPI_UNICODE | MAPI_EXTENDED | MAPI_LOGON_UI ,
		lppSession);

	if(profileMode == MAPI_EXPLICIT_PROFILE)
	{
		NotifySendNotify(L"BeforeShowUI");
	}

	return hResult;
}



EmailResult MapiEmailSender::FillRecipients( LPMAPISESSION lpMapiSession, LPMESSAGE lpMessage )
{
	EmailResult result;
	HRESULT hResult = S_OK;
	int recipientCount = mail_.totalRecipientCount();
	if(!recipientCount)
	{
		return result;
	}

	
	LPADRBOOK lpAdrBook = 0;
	hResult = lpMapiSession->OpenAddressBook(reinterpret_cast<ULONG_PTR>(hParentWnd_),NULL,NULL,&lpAdrBook);
	if(hResult != MAPI_W_ERRORS_RETURNED && hResult != S_OK)
	{
		assert(!"What OpenAddressBook returns is neither S_OK nor MAPI_W_ERRORS_RETURNED");

		result.setErrorCode(EmailResult::GeneralFailure);
		result.setSpecificErrorCode(hResult);
		return result;
	}
	assert(lpAdrBook);
	IUnknownPtr lpAdrBookPtr(lpAdrBook,false);

	LPADRLIST adrList = 0;
	hResult = MAPIAllocateBuffer(CbNewADRLIST(recipientCount),(LPVOID *)&adrList);
	if(hResult != S_OK)
	{
		return HandleError(EmailResult::GeneralFailure,hResult);
	}
	LPADRLISTWrapper adrListUniquePtr(adrList);

	ZeroMemory(adrList,CbNewADRLIST(recipientCount));
	adrList->cEntries = recipientCount;

	int index = 0;
	const int recipAttrSize = 5;  
	for(int i = 0; i < mail_.toRecipientCount(); i++)
	{
		adrList->aEntries[index].cValues = recipAttrSize;

		MAPIAllocateBuffer(recipAttrSize*sizeof(SPropValue),(LPVOID *)&(adrList->aEntries[index].rgPropVals));
		ZeroMemory(adrList->aEntries[index].rgPropVals,recipAttrSize*sizeof(SPropValue));

		adrList->aEntries[index].rgPropVals[0].ulPropTag = PR_DISPLAY_NAME_W;
		MAPIAllocateMore((mail_.toRecipient(i).size()+1) * 2, adrList->aEntries[index].rgPropVals, (LPVOID*)&adrList->aEntries[index].rgPropVals[0].Value.lpszW);
		wcscpy_s(adrList->aEntries[index].rgPropVals[0].Value.lpszW, mail_.toRecipient(i).size()+1, mail_.toRecipient(i).c_str());

		adrList->aEntries[index].rgPropVals[1].ulPropTag = PR_EMAIL_ADDRESS_W;
		MAPIAllocateMore((mail_.toRecipient(i).size()+1) * 2, adrList->aEntries[index].rgPropVals, (LPVOID*)&adrList->aEntries[index].rgPropVals[1].Value.lpszW);
		wcscpy_s(adrList->aEntries[index].rgPropVals[1].Value.lpszW, mail_.toRecipient(i).size()+1, mail_.toRecipient(i).c_str());

		adrList->aEntries[index].rgPropVals[2].ulPropTag = PR_ADDRTYPE_W;
		std::wstring wsAddrType = L"SMTP";
		MAPIAllocateMore((wsAddrType.size()+1) * 2, adrList->aEntries[index].rgPropVals, (LPVOID*)&adrList->aEntries[index].rgPropVals[2].Value.lpszW);
		wcscpy_s(adrList->aEntries[index].rgPropVals[2].Value.lpszW, wsAddrType.size()+1, wsAddrType.c_str());

		adrList->aEntries[index].rgPropVals[3].ulPropTag = PR_RECIPIENT_TYPE;
		adrList->aEntries[index].rgPropVals[3].Value.l = MAPI_TO;

		adrList->aEntries[index].rgPropVals[4].ulPropTag = PR_ENTRYID;
		adrList->aEntries[index].rgPropVals[4].Value.bin.lpb = 0;

		lpAdrBook->CreateOneOff(adrList->aEntries[index].rgPropVals[0].Value.lpszW,
			adrList->aEntries[index].rgPropVals[2].Value.lpszW,
			adrList->aEntries[index].rgPropVals[1].Value.lpszW,
			MAPI_SEND_NO_RICH_INFO|MAPI_UNICODE,
			&adrList->aEntries[index].rgPropVals[4].Value.bin.cb,
			(LPENTRYID *)&adrList->aEntries[index].rgPropVals[4].Value.bin.lpb);

		index++;
	}

	for(int i = 0; i < mail_.ccRecipientCount(); i++)
	{
		adrList->aEntries[index].cValues = recipAttrSize;

		MAPIAllocateBuffer(recipAttrSize*sizeof(SPropValue),(LPVOID *)&(adrList->aEntries[index].rgPropVals));
		ZeroMemory(adrList->aEntries[index].rgPropVals,recipAttrSize*sizeof(SPropValue));

		adrList->aEntries[index].rgPropVals[0].ulPropTag = PR_DISPLAY_NAME_W;
		MAPIAllocateMore((mail_.ccRecipient(i).size()+1) * 2, adrList->aEntries[index].rgPropVals, (LPVOID*)&adrList->aEntries[index].rgPropVals[0].Value.lpszW);
		wcscpy_s(adrList->aEntries[index].rgPropVals[0].Value.lpszW, mail_.ccRecipient(i).size()+1, mail_.ccRecipient(i).c_str());

		adrList->aEntries[index].rgPropVals[1].ulPropTag = PR_EMAIL_ADDRESS_W;
		MAPIAllocateMore((mail_.ccRecipient(i).size()+1) * 2, adrList->aEntries[index].rgPropVals, (LPVOID*)&adrList->aEntries[index].rgPropVals[1].Value.lpszW);
		wcscpy_s(adrList->aEntries[index].rgPropVals[1].Value.lpszW, mail_.ccRecipient(i).size()+1, mail_.ccRecipient(i).c_str());

		adrList->aEntries[index].rgPropVals[2].ulPropTag = PR_ADDRTYPE_W;
		std::wstring wsAddrType = L"SMTP";
		MAPIAllocateMore((wsAddrType.size()+1) * 2, adrList->aEntries[index].rgPropVals, (LPVOID*)&adrList->aEntries[index].rgPropVals[2].Value.lpszW);
		wcscpy_s(adrList->aEntries[index].rgPropVals[2].Value.lpszW, wsAddrType.size()+1, wsAddrType.c_str());

		adrList->aEntries[index].rgPropVals[3].ulPropTag = PR_RECIPIENT_TYPE;
		adrList->aEntries[index].rgPropVals[3].Value.l = MAPI_CC;

		adrList->aEntries[index].rgPropVals[4].ulPropTag = PR_ENTRYID;
		adrList->aEntries[index].rgPropVals[4].Value.bin.lpb = 0;

		lpAdrBook->CreateOneOff(adrList->aEntries[index].rgPropVals[0].Value.lpszW,
			adrList->aEntries[index].rgPropVals[2].Value.lpszW,
			adrList->aEntries[index].rgPropVals[1].Value.lpszW,
			MAPI_SEND_NO_RICH_INFO|MAPI_UNICODE,
			&adrList->aEntries[index].rgPropVals[4].Value.bin.cb,
			(LPENTRYID *)&adrList->aEntries[index].rgPropVals[4].Value.bin.lpb);


		index++;
	}

	for(int i = 0; i < mail_.bccRecipientCount(); i++)
	{
		adrList->aEntries[index].cValues = recipAttrSize;

		MAPIAllocateBuffer(recipAttrSize*sizeof(SPropValue),(LPVOID *)&(adrList->aEntries[index].rgPropVals));
		ZeroMemory(adrList->aEntries[index].rgPropVals,recipAttrSize*sizeof(SPropValue));

		adrList->aEntries[index].rgPropVals[0].ulPropTag = PR_DISPLAY_NAME_W;
		MAPIAllocateMore((mail_.bccRecipient(i).size()+1) * 2, adrList->aEntries[index].rgPropVals, (LPVOID*)&adrList->aEntries[index].rgPropVals[0].Value.lpszW);
		wcscpy_s(adrList->aEntries[index].rgPropVals[0].Value.lpszW, mail_.bccRecipient(i).size()+1, mail_.bccRecipient(i).c_str());

		adrList->aEntries[index].rgPropVals[1].ulPropTag = PR_EMAIL_ADDRESS_W;
		MAPIAllocateMore((mail_.bccRecipient(i).size()+1) * 2, adrList->aEntries[index].rgPropVals, (LPVOID*)&adrList->aEntries[index].rgPropVals[1].Value.lpszW);
		wcscpy_s(adrList->aEntries[index].rgPropVals[1].Value.lpszW, mail_.bccRecipient(i).size()+1, mail_.bccRecipient(i).c_str());

		adrList->aEntries[index].rgPropVals[2].ulPropTag = PR_ADDRTYPE_W;
		std::wstring wsAddrType = L"SMTP";
		MAPIAllocateMore((wsAddrType.size()+1) * 2, adrList->aEntries[index].rgPropVals, (LPVOID*)&adrList->aEntries[index].rgPropVals[2].Value.lpszW);
		wcscpy_s(adrList->aEntries[index].rgPropVals[2].Value.lpszW, wsAddrType.size()+1, wsAddrType.c_str());

		adrList->aEntries[index].rgPropVals[3].ulPropTag = PR_RECIPIENT_TYPE;
		adrList->aEntries[index].rgPropVals[3].Value.l = MAPI_BCC;

		adrList->aEntries[index].rgPropVals[4].ulPropTag = PR_ENTRYID;
		adrList->aEntries[index].rgPropVals[4].Value.bin.lpb = 0;

		lpAdrBook->CreateOneOff(adrList->aEntries[index].rgPropVals[0].Value.lpszW,
			adrList->aEntries[index].rgPropVals[2].Value.lpszW,
			adrList->aEntries[index].rgPropVals[1].Value.lpszW,
			MAPI_SEND_NO_RICH_INFO|MAPI_UNICODE,
			&adrList->aEntries[index].rgPropVals[4].Value.bin.cb,
			(LPENTRYID *)&adrList->aEntries[index].rgPropVals[4].Value.bin.lpb);


		index++;
	}




	for(int i = 0; i < adrList->cEntries; i++)
	{
		for(int j = 0; j < adrList->aEntries[i].cValues; j++)
		{
			if(adrList->aEntries[i].rgPropVals[j].ulPropTag == PR_ENTRYID)
			{
				LPONEOFFEIDHEADER header = (LPONEOFFEIDHEADER)adrList->aEntries[i].rgPropVals[j].Value.bin.lpb;
				header->dwBitmask |= MAPI_SEND_NO_RICH_INFO;
				if(header->dwBitmask & MAPI_SEND_NO_RICH_INFO)
				{
					header->dwBitmask |= (ENCODING_MIME |ENCODING_PREFERENCE);
				}
			}
		}
	}

	hResult = lpMessage->ModifyRecipients(MODRECIP_ADD,adrList);
	if(hResult != S_OK)
	{
		return HandleError(EmailResult::GeneralFailure,hResult,lpMessage);
	}

	return result;
}

EmailResult MapiEmailSender::FillInAttachments( LPMESSAGE lpMessage )
{
	EmailResult result;
	HRESULT hResult = S_OK;

	if(mail_.attachmentCount())
	{
		vector<wstring> attachmentPaths;
		vector<wstring> attachmentNames;
		vector<wstring> attachmentExts;
		attachmentPaths.resize(mail_.attachmentCount());
		attachmentNames.resize(mail_.attachmentCount());
		for(int i = 0; i < mail_.attachmentCount(); i++)
		{
			
			attachmentPaths[i] = mail_.attachment(i).fullPath();
			attachmentNames[i] = mail_.attachment(i).displayName();
			if(attachmentNames[i].empty())
			{
				size_t pos = attachmentPaths[i].rfind(L'\\');
				if(pos != wstring::npos)
				{
					attachmentNames[i] = attachmentPaths[i].substr(pos+1);
				}
			}

			ULONG attachNum = 0;
			LPATTACH lpAttach = 0;
			hResult = lpMessage->CreateAttach(NULL,0,&attachNum,&lpAttach);
			if(hResult != S_OK)
			{
				return HandleError(EmailResult::AttachmentError,hResult,lpMessage);
			}
			IUnknownPtr lpAttachScopedPtr(lpAttach, false);

			
			enum {ATTACH_METHOD,ATTACH_RENDERING_POSITION,
				ATTACH_DISPLAY_NAME,
				ATTACH_FILENAME,ATTACH_PROP_NUM};
			SPropValue attachProps[ATTACH_PROP_NUM];

			attachProps[ATTACH_METHOD].ulPropTag = PR_ATTACH_METHOD;
			attachProps[ATTACH_METHOD].Value.l = ATTACH_BY_VALUE;

			attachProps[ATTACH_RENDERING_POSITION].ulPropTag = PR_RENDERING_POSITION;
			attachProps[ATTACH_RENDERING_POSITION].Value.l = -1;

			
			
			

			attachProps[ATTACH_DISPLAY_NAME].ulPropTag = PR_DISPLAY_NAME_W;
			attachProps[ATTACH_DISPLAY_NAME].Value.lpszW = (LPWSTR)attachmentNames[i].c_str();

			attachProps[ATTACH_FILENAME].ulPropTag = PR_ATTACH_LONG_FILENAME_W;
			attachProps[ATTACH_FILENAME].Value.lpszW = (LPWSTR)attachmentNames[i].c_str();

			hResult = lpAttach->SetProps(ATTACH_PROP_NUM,attachProps,NULL);
			if(hResult != S_OK)
			{
				return HandleError(EmailResult::AttachmentError,hResult,lpAttach);
			}

			
			LPSTREAM pSourceStream = NULL;
			LPSTREAM pDestStream = NULL;
			STATSTG statInfo = {0};
			hResult = OpenStreamOnFileW(MAPIAllocateBuffer,MAPIFreeBuffer,
				STGM_READ,attachmentPaths[i].c_str(),NULL,&pSourceStream);
			if(hResult != S_OK)
			{
				return HandleError(EmailResult::AttachmentError,hResult);
			}
			assert(pSourceStream);
			IUnknownPtr pSourceStreamScopedPtr(pSourceStream, false);

			
			hResult = lpAttach->OpenProperty(PR_ATTACH_DATA_BIN,&IID_IStream,0,
				MAPI_MODIFY | MAPI_CREATE,(LPUNKNOWN *)&pDestStream);
			if(hResult != S_OK)
			{
				return HandleError(EmailResult::AttachmentError,hResult,lpAttach);
			}
			assert(pDestStream);
			IUnknownPtr pDestStreamScopedPtr(pDestStream, false);

			hResult = pSourceStream->Stat(&statInfo, STATFLAG_NONAME);
			if(hResult != S_OK)
			{
				return HandleError(EmailResult::AttachmentError,hResult);
			}
			
			hResult = pSourceStream->CopyTo(pDestStream,statInfo.cbSize,NULL,NULL);
			if(hResult != S_OK)
			{
				return HandleError(EmailResult::AttachmentError,hResult);
			}

			hResult = pDestStream->Commit(STGC_DEFAULT);
			if(hResult != S_OK)
			{
				return HandleError(EmailResult::AttachmentError,hResult);
			}

			hResult = lpAttach->SaveChanges(KEEP_OPEN_READWRITE);
			if(hResult != S_OK)
			{
				return HandleError(EmailResult::AttachmentError,hResult,lpAttach);
			}

		}
	}
	return result;
}

EmailResult MapiEmailSender::SendImpl_OOM()
{
	EmailResult result;
	
	return result;
}

EmailResult MapiEmailSender::SendImpl_SendMailW(bool loadMapi32FromSystem)
{
	
	
	EmailResult result;
	
	NotifySendProgress(0.25);

	if(loadMapi32FromSystem)
	{
		SetMAPIHandle(LoadMAPIFromSystemDir());
	}
	else
	{
		TryLoadMapiClientDll(mapiClientName_);
	}

	NotifySendProgress(0.35);


	
	if(IsAborting())
	{
		result.setErrorCode(EmailResult::UserCancelled);
		return result;
	}

	

	MapiMessageW message;
	memset(&message, 0, sizeof(message));
	message.ulReserved = 0;
	
	
	std::wstring subject = mail_.subject();
	message.lpszSubject = const_cast<LPWSTR>(subject.c_str());
	
	std::wstring bodyText = mail_.message();
	message.lpszNoteText = const_cast<LPWSTR>(bodyText.c_str());
	
	message.lpszMessageType = 0;  
	message.lpszDateReceived = 0;  
	message.lpszConversationID = 0;  
	message.flFlags = 0;
	message.lpOriginator = 0;  

	
	
	message.nRecipCount = mail_.toRecipientCount();  
	message.nRecipCount += mail_.ccRecipientCount();
	message.nRecipCount += mail_.bccRecipientCount();
	unique_ptr<MapiRecipDescW[]> recips;
	if(message.nRecipCount)
	{
		recips.reset(new MapiRecipDescW[message.nRecipCount]);
	}
	else
	{
		showUI_ = true;
	}

	
	
	
	
	
	
	
	vector<wstring> names;
	vector<wstring> addresses;
	names.resize(message.nRecipCount);
	addresses.resize(message.nRecipCount);

	int index = 0;
	for(int i = 0; i < mail_.toRecipientCount(); i++)
	{
		recips[index].ulReserved = 0;
		recips[index].ulRecipClass = MAPI_TO;

		names[index] = mail_.toRecipient(i);
		recips[index].lpszName = const_cast<LPWSTR>(names[index].c_str());

		addresses[index] = L"SMTP:";
		addresses[index] += mail_.toRecipient(i);
		recips[index].lpszAddress = const_cast<LPWSTR>(addresses[index].c_str());
		recips[index].ulEIDSize = 0;
		recips[index].lpEntryID = 0;
		index++;
	}
	for(int i = 0; i < mail_.ccRecipientCount(); i++)
	{
		recips[index].ulReserved = 0;
		recips[index].ulRecipClass = MAPI_CC;

		names[index] = mail_.ccRecipient(i);
		recips[index].lpszName = const_cast<LPWSTR>(names[index].c_str());
		addresses[index] = L"SMTP:";
		addresses[index] += mail_.ccRecipient(i);
		recips[index].lpszAddress = const_cast<LPWSTR>(addresses[index].c_str());
		recips[index].ulEIDSize = 0;
		recips[index].lpEntryID = 0;
		index++;
	}
	for(int i = 0; i < mail_.bccRecipientCount(); i++)
	{
		recips[index].ulReserved = 0;
		recips[index].ulRecipClass = MAPI_BCC;

		names[index] = mail_.bccRecipient(i);
		recips[index].lpszName = const_cast<LPWSTR>(names[index].c_str());
		addresses[index] = L"SMTP:";
		addresses[index] += mail_.bccRecipient(i);
		recips[index].lpszAddress = const_cast<LPWSTR>(addresses[index].c_str());
		recips[index].ulEIDSize = 0;
		recips[index].lpEntryID = 0;
		index++;
	}

	message.lpRecips = recips.get();  

	
	message.nFileCount = mail_.attachmentCount();
	unique_ptr<MapiFileDescW[]> files;
	if(message.nFileCount != 0)
	{
		files.reset(new MapiFileDescW[message.nFileCount]);
		memset(files.get(),0,sizeof(MapiFileDescW) * message.nFileCount); 
	}
	
	vector<wstring> attachmentPaths;
	vector<wstring> attachmentNames;
	attachmentPaths.resize(message.nFileCount);
	attachmentNames.resize(message.nFileCount);
	for(int i = 0; i < message.nFileCount; i++)
	{
		std::wstring attachmentName = mail_.attachment(i).displayName();
		std::wstring attachmentPath = mail_.attachment(i).fullPath();
		if(attachmentPath.empty())
		{
			continue;
		}

		
		if(attachmentName.empty())
		{
			size_t pos = attachmentPath.rfind(L'\\');
			if(pos == std::wstring::npos)
			{
				EmailResult error;
				error.setErrorCode(EmailResult::AttachmentError);
				return error;
			}
			attachmentName = attachmentPath.substr(pos+1);
			if(attachmentName.empty())
			{
				EmailResult error;
				error.setErrorCode(EmailResult::AttachmentError);
				return error;
			}
		}

		
		std::wstring attachmentExt;
		size_t pos = attachmentName.rfind(L'.');
		if(pos != std::wstring::npos)
		{
			attachmentExt = attachmentName.substr(pos+1);
		}

		files[i].ulReserved = 0;
		files[i].flFlags = 0;
		if(mail_.message().empty())
		{
			
			files[i].nPosition = (ULONG)-1;
		}
		else
		{
			
			files[i].nPosition = (ULONG)0;  
		}
		attachmentPaths[i] = attachmentPath;
		files[i].lpszPathName = const_cast<LPWSTR>(attachmentPaths[i].c_str());  
		attachmentNames[i] = attachmentName;
		files[i].lpszFileName = const_cast<LPWSTR>(attachmentNames[i].c_str());
		files[i].lpFileType = NULL;
	}
	message.lpFiles = files.get();  

	FLAGS flags = MAPI_LOGON_UI;  
	if(showUI_)
	{
		flags = MAPI_DIALOG;
	}

	
	if(IsAborting())
	{
		result.setErrorCode(EmailResult::UserCancelled);
		return result;
	}

	
	NotifySendNotify(L"BeforeShowUI");

	ULONG ret = MAPISendMailW(0,   
		(ULONG_PTR)hParentWnd_, 
		&message,
		flags,   
		0  
	);
	NotifySendNotify(L"AfterShowUI");


	
	if(IsAborting())
	{
		result.setErrorCode(EmailResult::UserCancelled);
		return result;
	}

	
	result.setSpecificErrorCode(ret);

	if(ret == SUCCESS_SUCCESS )
	{
		result.setErrorCode(EmailResult::NoError);
	}
	else if(ret == MAPI_USER_ABORT)
	{
		result.setErrorCode(EmailResult::UserCancelled);
	}
	else if(ret == MAPI_E_ATTACHMENT_OPEN_FAILURE)
	{
		result.setErrorCode(EmailResult::OpenAttachmentFailed);
	}
	else
	{
		result.setErrorCode(EmailResult::GeneralFailure);
	}
	
	return result;
}
