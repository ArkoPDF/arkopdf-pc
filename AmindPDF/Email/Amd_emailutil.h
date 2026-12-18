#pragma once
#include <string>
#include <vector>
#define WIN32_LEAN_AND_MEAN
#include "windows.h"
#include "Amd_emailerros.h"













bool IsMAPISendMailWAvailable(const std::wstring &mapiClientName);













bool IsMapiV1Available(const std::wstring &mapiClientName);









bool IsMapiClientNeedAgent(const std::wstring &mapiClientName);











bool IsMapiClientSupportAddressBook(const std::wstring &mapiClientName);











bool IsEmailAddressValid(const wchar_t *emailAddress);









bool EmailAddressListContainsInvalidEntry(const wchar_t *emailAddressList);














std::vector<std::wstring> SplitEmailAddress(const std::wstring &emailAddressList);










std::wstring JoinEmailAddress(const std::vector<std::wstring> &emailAddresses);






std::vector<std::wstring> GetRegisteredMapiClients();










bool IsMapiClientPresent(const std::wstring &mapiClientName);









std::wstring TryGetSystemDefaultMapiClient();

EmailResult ShowAddressBook_UseAgent(std::vector<std::wstring> &toRecipients,
    std::vector<std::wstring> &ccRecipients,
    std::vector<std::wstring> &bccRecipients,
    const std::wstring &mapiClientName,HWND hWndParent,int editFields);













EmailResult ShowAddressBook_MapiV0(std::vector<std::wstring> &toRecipients,
    std::vector<std::wstring> &ccRecipients,
    std::vector<std::wstring> &bccRecipients,
    const std::wstring &mapiClientName,HWND hWndParent,int editFields);












EmailResult ShowAddressBook_MapiV1(std::vector<std::wstring> &toRecipients,
    std::vector<std::wstring> &ccRecipients,
    std::vector<std::wstring> &bccRecipients,
    const std::wstring &mapiClientName,HWND hWndParent,int editFields);

EmailResult ShowAddressBook_Simple(std::vector<std::wstring> &toRecipients,
    std::vector<std::wstring> &ccRecipients,
    std::vector<std::wstring> &bccRecipients,
    const std::wstring &mapiClientName,HWND hWndParent,int editFields,
    bool allowUseAgent = true);












bool Outlook64BitDetected();






void SetSendMailAgentPath(const std::wstring &path);






std::wstring GetSendMailAgentPath();





std::wstring Utf8ToUtf16(const std::string &utf8);





std::string Utf16ToUtf8(const std::wstring &utf16);





std::wstring Local8BitToUtf16(const std::string &local8Bit);





std::string Utf16ToLocal8Bit(const std::wstring &utf16);





















EmailResult MapiSendMail_Simple(const std::wstring &toRecipientList,
    const std::wstring &ccRecipientList,const std::wstring &bccRecipientList,
    const std::wstring &subject,const std::wstring &message,bool showUI,
    const std::wstring &attachmentPath,const std::wstring &attachmentName,
    HWND hWndParent,const std::wstring &mapiClient);











HMODULE TryLoadMapiClientDll( const std::wstring &mapiClientName );






bool IsMailAgentAvailable();






std::wstring GetOutlookVersion();







int GetOutlookMajorVersion();




bool IsMAPISendMailW_SupportedBySystem();