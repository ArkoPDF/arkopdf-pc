#pragma once

#define WIN32_LEAN_AND_MEAN
#include "Windows.h"

#include "..\Outlook2010MAPIHeaders\MAPI.h"
#include "..\Outlook2010MAPIHeaders\MAPIDefS.h"



HMODULE GetPrivateMAPI();
void SetMAPIHandle(HMODULE hinstMAPI);
void UnLoadPrivateMAPI();
void ForceOutlookMAPI();
HMODULE LoadRegisteredMapiClient(LPCWSTR pwzProviderOverride);
HMODULE LoadMAPIFromSystemDir();

extern "C" ULONG WINAPI MAPISendMailW(
    _In_  LHANDLE lhSession,
    _In_  ULONG_PTR ulUIParam,
    _In_  lpMapiMessageW lpMessage,
    _In_  FLAGS flFlags,
    ULONG ulReserved
    );

extern "C" HRESULT __stdcall OpenStreamOnFileW(
	LPALLOCATEBUFFER lpAllocateBuffer,
	LPFREEBUFFER lpFreeBuffer,
	ULONG ulFlags,
	__in LPCWSTR lpszFileName,
	__in_opt LPCWSTR lpszPrefix,
	LPSTREAM FAR * lppStream);
