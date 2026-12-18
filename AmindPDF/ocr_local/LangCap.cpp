











#include "pch.h"

#include <shellapi.h>
#include <stdio.h>

#include <algorithm>
#include <string>

#include "LangCap.h"
#include "WinOcrEngine.h"
#include "arkopdf/Progress.h"

#pragma comment(lib, "shell32.lib")

namespace ocr {

namespace {

const wchar_t* kScriptFormat =
	L"$ErrorActionPreference = 'Stop'\n"
	L"$log = '%s'\n"
	L"function W($m) { $m | Out-File -FilePath $log -Append -Encoding utf8 }\n"
	L"try {\n"
	L"  $caps = Get-WindowsCapability -Online | Where-Object { $_.Name -like 'Language.OCR~~~%s~*' }\n"
	L"  if (-not $caps) { W 'ERR capability-not-found'; exit 2 }\n"
	L"  $cap = $caps | Select-Object -First 1\n"
	L"  W ('STATE-BEFORE ' + $cap.State + ' ' + $cap.Name)\n"
	L"  if ($cap.State -ne 'Installed') {\n"
	L"    $r = Add-WindowsCapability -Online -Name $cap.Name\n"
	L"    W ('ADD restart=' + $r.RestartNeeded)\n"
	L"  } else {\n"
	L"    W 'ADD skipped=already-installed'\n"
	L"  }\n"
	L"  $now = Get-WindowsCapability -Online -Name $cap.Name\n"
	L"  W ('STATE-AFTER ' + $now.State)\n"
	L"  exit 0\n"
	L"} catch {\n"
	L"  W ('ERR ' + $_.Exception.Message)\n"
	L"  W ('HRESULT 0x{0:X8}' -f $_.Exception.HResult)\n"
	L"  exit 1\n"
	L"}\n";

const wchar_t* kListScriptFormat =
	L"$log = '%s'\n"
	L"$caps = Get-WindowsCapability -Online | Where-Object { $_.Name -like 'Language.OCR*' -and $_.State -eq 'Installed' }\n"
	L"$caps | ForEach-Object { $_.Name -replace '^Language\\.OCR~~~', '' -replace '~.*$', '' } | "
	L"Out-File -FilePath $log -Encoding utf8\n";





const wchar_t* kOcrLangTags[] = {
	L"ar-SA", L"bg-BG", L"bs-LATN-BA", L"cs-CZ", L"da-DK",
	L"de-DE", L"el-GR", L"en-GB", L"en-US", L"es-ES",
	L"es-MX", L"fi-FI", L"fr-CA", L"fr-FR", L"hr-HR",
	L"hu-HU", L"it-IT", L"ja-JP", L"ko-KR", L"nb-NO",
	L"nl-NL", L"pl-PL", L"pt-BR", L"pt-PT", L"ro-RO",
	L"ru-RU", L"sk-SK", L"sl-SI", L"sr-CYRL-RS", L"sr-LATN-RS",
	L"sv-SE", L"tr-TR", L"zh-CN", L"zh-HK", L"zh-TW",
};

bool IsElevated()
{
	BOOL b = FALSE;
	HANDLE token = NULL;
	if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
		TOKEN_ELEVATION e = {};
		DWORD cb = 0;
		if (GetTokenInformation(token, TokenElevation, &e, sizeof(e), &cb))
			b = e.TokenIsElevated != 0;
		CloseHandle(token);
	}
	return b != FALSE;
}

bool IsWow64()
{
	BOOL wow = FALSE;
	IsWow64Process(GetCurrentProcess(), &wow);
	return wow != FALSE;
}

CString PowerShellPath()
{
	wchar_t win[MAX_PATH] = {};
	GetWindowsDirectoryW(win, MAX_PATH);
	CString csDir(win);
	
	
	
	return csDir + L"\\System32\\WindowsPowerShell\\v1.0\\powershell.exe";
}

CString TempFile(LPCTSTR pszSuffix)
{
	wchar_t tmp[MAX_PATH] = {};
	GetTempPathW(MAX_PATH, tmp);
	CString cs;
	
	
	
	cs.Format(L"%sarkopdf_ocr_%lu_%llu%s", tmp, GetCurrentProcessId(), GetTickCount64(),
	          pszSuffix);
	return cs;
}

bool WriteUtf8Bom(const CString& csPath, const CString& csText)
{
	FILE* f = NULL;
	if (_wfopen_s(&f, csPath, L"wb") != 0 || f == NULL)
		return false;

	const unsigned char bom[3] = { 0xEF, 0xBB, 0xBF };
	fwrite(bom, 1, 3, f);

	int n = WideCharToMultiByte(CP_UTF8, 0, csText, csText.GetLength(), NULL, 0, NULL, NULL);
	if (n > 0) {
		std::string u8((size_t)n, '\0');
		WideCharToMultiByte(CP_UTF8, 0, csText, csText.GetLength(), &u8[0], n, NULL, NULL);
		fwrite(u8.data(), 1, u8.size(), f);
	}
	fclose(f);
	return true;
}

CString ReadUtf8(const CString& csPath)
{
	FILE* f = NULL;
	if (_wfopen_s(&f, csPath, L"rb") != 0 || f == NULL)
		return CString();

	fseek(f, 0, SEEK_END);
	long len = ftell(f);
	fseek(f, 0, SEEK_SET);

	std::string raw((size_t)(len > 0 ? len : 0), '\0');
	if (!raw.empty())
		fread(&raw[0], 1, raw.size(), f);
	fclose(f);

	size_t off = 0;
	if (raw.size() >= 3 && (unsigned char)raw[0] == 0xEF &&
	    (unsigned char)raw[1] == 0xBB && (unsigned char)raw[2] == 0xBF)
		off = 3;

	int n = MultiByteToWideChar(CP_UTF8, 0, raw.data() + off, (int)(raw.size() - off), NULL, 0);
	if (n <= 0)
		return CString();

	CString cs;
	MultiByteToWideChar(CP_UTF8, 0, raw.data() + off, (int)(raw.size() - off),
	                    cs.GetBuffer(n), n);
	cs.ReleaseBuffer(n);
	return cs;
}

bool ValidTag(const CString& csTag)
{
	if (csTag.IsEmpty() || csTag.GetLength() > 20)
		return false;
	for (int i = 0; i < csTag.GetLength(); ++i) {
		wchar_t c = csTag[i];
		if (!((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') ||
		      (c >= L'0' && c <= L'9') || c == L'-'))
			return false;
	}
	return true;
}



LangCapResult RunPowerShell(const CString& csPs1, iAmdEdt_Progress* pProgress,
                            CString& csDetail)
{
	CString csPs = PowerShellPath();
	
	
	PVOID pOldRedir = NULL;
	BOOL bDisabledRedir = (IsWow64() && Wow64DisableWow64FsRedirection(&pOldRedir)) ? TRUE : FALSE;
	if (GetFileAttributesW(csPs) == INVALID_FILE_ATTRIBUTES) {
		if (bDisabledRedir) Wow64RevertWow64FsRedirection(pOldRedir);
		csDetail = L"powershell.exe not found";
		return LangCapUnsupported;
	}

	CString csParams;
	csParams.Format(L"-NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File \"%s\"",
	                (LPCWSTR)csPs1);

	SHELLEXECUTEINFOW sei = {};
	sei.cbSize = sizeof(sei);
	sei.fMask = SEE_MASK_NOCLOSEPROCESS;
	sei.lpVerb = IsElevated() ? NULL : L"runas";
	sei.lpFile = csPs;
	sei.lpParameters = csParams;
	sei.nShow = SW_HIDE;

	BOOL bShellOk = ShellExecuteExW(&sei);
	DWORD shellErr = bShellOk ? 0 : GetLastError();
	
	if (bDisabledRedir) Wow64RevertWow64FsRedirection(pOldRedir);
	if (!bShellOk) {
		if (shellErr == ERROR_CANCELLED)
			csDetail = L"elevation canceled";
		else {
			csDetail.Format(L"ShellExecuteEx failed: %lu", shellErr);
		}
		return shellErr == ERROR_CANCELLED ? LangCapCanceled : LangCapUnsupported;
	}

	LangCapResult result = LangCapOk;
	for (;;) {
		DWORD w = WaitForSingleObject(sei.hProcess, 250);
		if (w == WAIT_OBJECT_0)
			break;
		if (pProgress && pProgress->IsCancel()) {
			TerminateProcess(sei.hProcess, 1);
			WaitForSingleObject(sei.hProcess, 5000);
			csDetail = L"canceled";
			result = LangCapCanceled;
			break;
		}
	}

	DWORD exitCode = 0;
	GetExitCodeProcess(sei.hProcess, &exitCode);
	CloseHandle(sei.hProcess);

	if (result == LangCapCanceled)
		return result;

	if (exitCode != 0) {
		csDetail.Format(L"helper exit code %lu", exitCode);
		return LangCapInstallFailed;
	}
	return LangCapOk;
}

CString DismPath()
{
	wchar_t win[MAX_PATH] = {};
	GetWindowsDirectoryW(win, MAX_PATH);
	CString csDir(win);
	return csDir + L"\\System32\\Dism.exe";
}



LangCapResult RunDism(const CString& csArgs, iAmdEdt_Progress* pProgress,
                      CString& csDetail)
{
	CString csExe = DismPath();
	PVOID pOldRedir = NULL;
	BOOL bDisabledRedir = (IsWow64() && Wow64DisableWow64FsRedirection(&pOldRedir)) ? TRUE : FALSE;
	if (GetFileAttributesW(csExe) == INVALID_FILE_ATTRIBUTES) {
		if (bDisabledRedir) Wow64RevertWow64FsRedirection(pOldRedir);
		csDetail = L"dism.exe not found";
		return LangCapUnsupported;
	}

	SHELLEXECUTEINFOW sei = {};
	sei.cbSize = sizeof(sei);
	sei.fMask = SEE_MASK_NOCLOSEPROCESS;
	sei.lpVerb = IsElevated() ? NULL : L"runas";
	sei.lpFile = csExe;
	sei.lpParameters = csArgs;
	sei.nShow = SW_HIDE;

	BOOL bShellOk = ShellExecuteExW(&sei);
	DWORD shellErr = bShellOk ? 0 : GetLastError();
	if (bDisabledRedir) Wow64RevertWow64FsRedirection(pOldRedir);
	if (!bShellOk) {
		if (shellErr == ERROR_CANCELLED) {
			csDetail = L"elevation canceled";
			return LangCapCanceled;
		}
		csDetail.Format(L"ShellExecuteEx failed: %lu", shellErr);
		return LangCapUnsupported;
	}

	LangCapResult result = LangCapOk;
	for (;;) {
		DWORD w = WaitForSingleObject(sei.hProcess, 250);
		if (w == WAIT_OBJECT_0)
			break;
		if (pProgress && pProgress->IsCancel()) {
			TerminateProcess(sei.hProcess, 1);
			WaitForSingleObject(sei.hProcess, 5000);
			csDetail = L"canceled";
			result = LangCapCanceled;
			break;
		}
	}

	DWORD exitCode = 0;
	GetExitCodeProcess(sei.hProcess, &exitCode);
	CloseHandle(sei.hProcess);

	if (result == LangCapCanceled)
		return result;

	
	if (exitCode == 0 || exitCode == 3010 || exitCode == 1641)
		return LangCapOk;

	if (exitCode == 0x800F080C) {   
		csDetail = L"capability not found";
		return LangCapNotFound;
	}
	csDetail.Format(L"dism exit 0x%08X", exitCode);
	return LangCapInstallFailed;
}

} 

LangCapResult IsLangCapInstalled(const CString& csTag, bool& bInstalled, CString& csDetail)
{
	bInstalled = false;
	CStringArray arr;
	LangCapResult r = ListInstalledLangCaps(arr, csDetail);
	if (r != LangCapOk)
		return r;

	
	CString csBase = csTag;
	int nDash = csBase.Find(L'-');
	if (nDash > 0)
		csBase = csBase.Left(nDash);

	for (int i = 0; i < arr.GetSize(); ++i) {
		if (arr[i].CompareNoCase(csTag) == 0 || arr[i].CompareNoCase(csBase) == 0) {
			bInstalled = true;
			break;
		}
	}
	return LangCapOk;
}

LangCapResult ListInstalledLangCaps(CStringArray& arrTags, CString& csDetail)
{
	arrTags.RemoveAll();

	CString csPs1 = TempFile(L".ps1");
	CString csLog = TempFile(L".log");

	CString csScript;
	csScript.Format(kListScriptFormat, (LPCWSTR)csLog);
	if (!WriteUtf8Bom(csPs1, csScript)) {
		csDetail = L"cannot write temp script";
		return LangCapUnsupported;
	}

	LangCapResult r = RunPowerShell(csPs1, NULL, csDetail);
	CString csLogText = ReadUtf8(csLog);
	DeleteFileW(csPs1);
	DeleteFileW(csLog);
	if (r != LangCapOk)
		return r;

	int pos = 0;
	while (pos < csLogText.GetLength()) {
		int end = csLogText.Find(L'\n', pos);
		if (end < 0)
			end = csLogText.GetLength();
		CString csLine = csLogText.Mid(pos, end - pos);
		csLine.Trim();
		if (!csLine.IsEmpty())
			arrTags.Add(csLine);
		pos = end + 1;
	}
	return LangCapOk;
}

void ListOcrLangOptions(std::vector<OcrLangOption>& out)
{
	out.clear();
	for (int i = 0; i < _countof(kOcrLangTags); ++i) {
		OcrLangOption o;
		o.csTag = kOcrLangTags[i];

		const std::wstring name = DescribeLanguage(kOcrLangTags[i]);
		o.csName = name.empty() ? CString(kOcrLangTags[i]) : CString(name.c_str());
		o.bInstalled = IsLanguageAvailable(kOcrLangTags[i]);
		out.push_back(o);
	}

	
	
	static const wchar_t* kPriorityTags[] = {
		L"en-US", L"en-GB", L"fr-FR", L"de-DE", L"ru-RU", L"ja-JP", L"ko-KR",
		L"it-IT", L"es-ES", L"pt-PT",
	};

	
	
	std::sort(out.begin(), out.end(), [](const OcrLangOption& a, const OcrLangOption& b) {
		const int r = ::CompareStringEx(LOCALE_NAME_USER_DEFAULT, 0,
		                                a.csName, a.csName.GetLength(),
		                                b.csName, b.csName.GetLength(),
		                                NULL, NULL, 0);
		if (r != 0)
			return r == CSTR_LESS_THAN;
		return a.csName < b.csName;
	});

	std::vector<OcrLangOption> ordered;
	ordered.reserve(out.size());
	std::vector<bool> used(out.size(), false);
	for (int p = 0; p < _countof(kPriorityTags); ++p) {
		for (size_t i = 0; i < out.size(); ++i) {
			if (!used[i] && out[i].csTag.CompareNoCase(kPriorityTags[p]) == 0) {
				ordered.push_back(out[i]);
				used[i] = true;
				break;
			}
		}
	}
	for (size_t i = 0; i < out.size(); ++i)
		if (!used[i])
			ordered.push_back(out[i]);
	out.swap(ordered);
}

LangCapResult InstallLangCap(const CString& csTag, iAmdEdt_Progress* pProgress,
                             CString& csDetail)
{
	if (!ValidTag(csTag)) {
		csDetail = L"invalid language tag";
		return LangCapNotFound;
	}

	
	
	
	
	CString csCap;
	csCap.Format(L"Language.OCR~~~%s~0.0.1.0", (LPCWSTR)csTag);
	CString csArgs;
	csArgs.Format(L"/English /Online /Add-Capability /CapabilityName:%s /Quiet /NoRestart",
		(LPCWSTR)csCap);
	return RunDism(csArgs, pProgress, csDetail);
}

} 
