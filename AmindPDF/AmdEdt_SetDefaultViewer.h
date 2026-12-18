#pragma once
#include <string>













BOOL  RegisterWin8Default(std::wstring wsProgid, std::wstring wsFileExt, std::wstring wsFilePath);





DWORD RegGetDword(HKEY hKey, LPCWSTR lpSubKey, LPCWSTR lpValueName, BOOL *pbKeyExist);








BOOL SetDefault(std::wstring wsProgid, std::wstring wsExtension, std::wstring wsFilePath);

