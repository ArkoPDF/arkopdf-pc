#pragma once

#include <vector>

#include "scan_types.h"
#include "twain.h"



namespace scan {

class TwainSession
{
public:
	TwainSession();
	~TwainSession();

	
	bool Load(CString& err);

	
	bool OpenDsm(CString& err);
	void CloseDsm();
	bool IsDsmOpen() const { return m_bDsmOpen; }

	
	bool EnumerateSources(std::vector<CString>& names, CString& err);

	
	bool OpenSource(const CString& name, CString& err);
	void CloseSource();
	bool IsSourceOpen() const { return m_bDsOpen; }

	
	void ReadCaps(DeviceCaps& caps);

	
	bool Configure(const Settings& s, bool showUI, bool& forcedUi, CString& err);

	bool Enable(bool showUI, CString& err);
	bool Disable();

	
	int EndXfer();
	void ResetPending();

	
	bool Pump(DWORD timeoutMs, bool& xferReady, bool& closeReq, bool& cancelled);

	
	bool TransferPage(const Settings& s, const CString& tempDir, int pageIndex, Page& out, CString& err);

	void Cancel() { ::SetEvent(m_hCancel); if (m_hExternalCancel) ::SetEvent(m_hExternalCancel); }
	bool IsCancelled() const
	{
		if (::WaitForSingleObject(m_hCancel, 0) == WAIT_OBJECT_0) return true;
		if (m_hExternalCancel && ::WaitForSingleObject(m_hExternalCancel, 0) == WAIT_OBJECT_0) return true;
		return false;
	}
	void ResetCancel()
	{
		::ResetEvent(m_hCancel);
		if (m_hExternalCancel) ::ResetEvent(m_hExternalCancel);
	}
	void SetExternalCancel(HANDLE h) { m_hExternalCancel = h; }

	HWND HostWindow() const { return m_hwnd; }
	int TransferMechanism() const { return m_nXferMech; }
	ScanError LastError() const { return m_lastError; }

private:
	TW_UINT16 CallRaw(TW_IDENTITY* pDest, TW_UINT32 dg, TW_UINT16 dat, TW_UINT16 msg, TW_MEMREF data);
	TW_UINT16 CallSrc(TW_UINT32 dg, TW_UINT16 dat, TW_UINT16 msg, TW_MEMREF data);
	void InitAppIdentity();
	bool CreateHostWindow(CString& err);
	void DestroyHostWindow();
	void ReadStatus(TW_UINT16& cond);

	bool GetCap(TW_UINT16 capId, TW_CAPABILITY& cap);
	void ReleaseCap(TW_CAPABILITY& cap);
	bool SetCapU16(TW_UINT16 capId, TW_UINT16 value);
	bool SetCapBool(TW_UINT16 capId, bool value);
	bool SetCapFix32(TW_UINT16 capId, int value);
	bool SetCapFrame(TW_UINT16 capId, double left, double top, double right, double bottom);
	bool SetCapEnumOne(TW_UINT16 capId, TW_UINT16 value);
	bool GetCapBool(TW_UINT16 capId, bool& value);
	bool GetCapNumbers(TW_UINT16 capId, std::vector<int>& values);

	bool GetImageInfo(TW_IMAGEINFO& info, CString& err);
	bool TransferNative(const Settings& s, const CString& tempDir, int pageIndex,
		const TW_IMAGEINFO& info, Page& out, CString& err);
	bool TransferMemory(const Settings& s, const CString& tempDir, int pageIndex,
		const TW_IMAGEINFO& info, Page& out, CString& err);
	bool SavePage(const std::vector<BYTE>& dib, const Settings& s, const CString& tempDir,
		int pageIndex, const TW_IMAGEINFO& info, Page& out, CString& err);

	ScanError MapCondition(TW_UINT16 cond) const;
	void SetErrorFromStatus(const CString& prefix, CString& err);
	bool CopyNativeDib(TW_HANDLE hDib, std::vector<BYTE>& dib, CString& err);

	HINSTANCE		m_hDll;
	DSMENTRYPROC	m_pEntry;
	TW_IDENTITY		m_app;
	TW_IDENTITY		m_src;
	HWND			m_hwnd;
	HANDLE			m_hCancel;
	HANDLE			m_hExternalCancel;
	bool			m_bDsmOpen;
	bool			m_bDsOpen;
	bool			m_bEnabled;
	bool			m_bShowUI;
	int				m_nXferMech;
	ScanError		m_lastError;
};

} 
