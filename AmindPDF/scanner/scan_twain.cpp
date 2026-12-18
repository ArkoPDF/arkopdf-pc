#include "pch.h"
#include "scan_types.h"
#include "scan_twain.h"

#include <cmath>
#include <cstddef>
#include <algorithm>
#include <vector>

#include "scan_image.h"

namespace scan {

namespace {

const wchar_t* kHostClass = L"ArkoPDFScannerTwainHost";

void CopyStr(char* dst, size_t cap, const char* src)
{
	if (cap == 0) return;
	if (src == NULL) { dst[0] = 0; return; }
	size_t n = strlen(src);
	if (n >= cap) n = cap - 1;
	memcpy(dst, src, n);
	dst[n] = 0;
}

double Fix32ToDouble(const TW_FIX32& f)
{
	return (double)f.Whole + (double)f.Frac / 65536.0;
}

TW_FIX32 IntToFix32(int value)
{
	TW_FIX32 f;
	f.Whole = (TW_INT16)value;
	f.Frac = 0;
	return f;
}

TW_FIX32 DoubleToFix32(double value)
{
	TW_FIX32 f;
	double whole = (value < 0.0) ? std::ceil(value) : std::floor(value);
	f.Whole = (TW_INT16)whole;
	double frac = (value - whole) * 65536.0;
	if (frac < 0.0) frac = 0.0;
	if (frac > 65535.0) frac = 65535.0;
	f.Frac = (TW_UINT16)(frac + 0.5);
	return f;
}

int ItemTypeSize(TW_UINT16 type)
{
	switch (type)
	{
	case TWTY_INT8:
	case TWTY_UINT8:	return 1;
	case TWTY_INT16:
	case TWTY_UINT16:
	case TWTY_BOOL:		return 2;
	case TWTY_INT32:
	case TWTY_UINT32:
	case TWTY_FIX32:	return 4;
	case TWTY_FRAME:	return (int)sizeof(TW_FRAME);
	default:			return 0;
	}
}

double DecodeItem(const BYTE* p, TW_UINT16 type)
{
	switch (type)
	{
	case TWTY_INT8:		return (double)(*(const TW_INT8*)p);
	case TWTY_UINT8:	return (double)(*(const TW_UINT8*)p);
	case TWTY_INT16:	return (double)(*(const TW_INT16*)p);
	case TWTY_UINT16:	return (double)(*(const TW_UINT16*)p);
	case TWTY_BOOL:		return (double)(*(const TW_BOOL*)p);
	case TWTY_INT32:	return (double)(*(const TW_INT32*)p);
	case TWTY_UINT32:	return (double)(*(const TW_UINT32*)p);
	case TWTY_FIX32:
	{
		TW_FIX32 f;
		memcpy(&f, p, sizeof(f));
		return Fix32ToDouble(f);
	}
	default:
		return 0.0;
	}
}

double DecodeRangeValue(TW_UINT32 raw, TW_UINT16 type)
{
	if (type == TWTY_FIX32)
	{
		TW_FIX32 f;
		memcpy(&f, &raw, sizeof(f));
		return Fix32ToDouble(f);
	}
	return (double)raw;
}

void AddUnique(std::vector<int>& v, int value)
{
	if (value <= 0) return;
	if (std::find(v.begin(), v.end(), value) == v.end())
		v.push_back(value);
}

} 

TwainSession::TwainSession()
{
	m_hDll = NULL;
	m_pEntry = NULL;
	m_hwnd = NULL;
	m_hCancel = ::CreateEvent(NULL, TRUE, FALSE, NULL);
	m_hExternalCancel = NULL;
	m_bDsmOpen = false;
	m_bDsOpen = false;
	m_bEnabled = false;
	m_bShowUI = false;
	m_nXferMech = TWSX_NATIVE;
	m_lastError = SCAN_ERR_NONE;
	memset(&m_app, 0, sizeof(m_app));
	memset(&m_src, 0, sizeof(m_src));
}

TwainSession::~TwainSession()
{
	CloseDsm();
	if (m_hCancel)
	{
		::CloseHandle(m_hCancel);
		m_hCancel = NULL;
	}
	if (m_hDll)
	{
		::FreeLibrary(m_hDll);
		m_hDll = NULL;
	}
}

void TwainSession::InitAppIdentity()
{
	memset(&m_app, 0, sizeof(m_app));
	m_app.Id = 0;
	m_app.Version.MajorNum = TWON_PROTOCOLMAJOR;
	m_app.Version.MinorNum = TWON_PROTOCOLMINOR;
	m_app.Version.Language = TWLG_ENGLISH_USA;
	m_app.Version.Country = TWCY_USA;
	CopyStr(m_app.Version.Info, sizeof(m_app.Version.Info), "ArkoPDF Scanner 1.0");
	m_app.ProtocolMajor = TWON_PROTOCOLMAJOR;
	m_app.ProtocolMinor = TWON_PROTOCOLMINOR;
	m_app.SupportedGroups = DG_IMAGE | DG_CONTROL | DF_APP2;
	CopyStr(m_app.Manufacturer, sizeof(m_app.Manufacturer), "ArkoPDF");
	CopyStr(m_app.ProductFamily, sizeof(m_app.ProductFamily), "ArkoPDF");
	CopyStr(m_app.ProductName, sizeof(m_app.ProductName), "ArkoPDF");
}

bool TwainSession::Load(CString& err)
{
	if (m_pEntry) return true;

	WCHAR szWin[MAX_PATH] = { 0 };
	::GetWindowsDirectory(szWin, MAX_PATH);
	CString csPath(szWin);
	if (!csPath.IsEmpty() && csPath.Right(1) != L"\\") csPath += L"\\";
	csPath += L"twain_32.dll";

	m_hDll = ::LoadLibraryW(csPath);
	if (NULL == m_hDll)
		m_hDll = ::LoadLibraryW(L"twain_32.dll");
	if (NULL == m_hDll)
		m_hDll = ::LoadLibraryW(L"TWAINDSM.dll");
	if (NULL == m_hDll)
	{
		err = L"TWAIN data source manager (twain_32.dll) was not found.";
		return false;
	}

	m_pEntry = (DSMENTRYPROC)::GetProcAddress(m_hDll, MAKEINTRESOURCEA(1));
	if (NULL == m_pEntry)
	{
		::FreeLibrary(m_hDll);
		m_hDll = NULL;
		err = L"The TWAIN data source manager has no DSM_Entry.";
		return false;
	}
	InitAppIdentity();
	return true;
}

bool TwainSession::CreateHostWindow(CString& err)
{
	if (m_hwnd) return true;

	static std::once_flag s_once;
	std::call_once(s_once, []()
	{
		WNDCLASSEX wc;
		memset(&wc, 0, sizeof(wc));
		wc.cbSize = sizeof(wc);
		wc.style = CS_HREDRAW | CS_VREDRAW;
		wc.lpfnWndProc = ::DefWindowProc;
		wc.hInstance = ::GetModuleHandle(NULL);
		wc.hCursor = ::LoadCursor(NULL, IDC_ARROW);
		wc.lpszClassName = kHostClass;
		::RegisterClassEx(&wc);
	});

	m_hwnd = ::CreateWindowEx(WS_EX_TOOLWINDOW, kHostClass, L"", WS_POPUP,
		-32000, -32000, 1, 1, NULL, NULL, ::GetModuleHandle(NULL), NULL);
	if (NULL == m_hwnd)
	{
		err = L"Cannot create the TWAIN host window.";
		return false;
	}
	::ShowWindow(m_hwnd, SW_SHOWNOACTIVATE);
	return true;
}

void TwainSession::DestroyHostWindow()
{
	if (m_hwnd)
	{
		::DestroyWindow(m_hwnd);
		m_hwnd = NULL;
	}
}

TW_UINT16 TwainSession::CallRaw(TW_IDENTITY* pDest, TW_UINT32 dg, TW_UINT16 dat, TW_UINT16 msg, TW_MEMREF data)
{
	if (NULL == m_pEntry) return TWRC_FAILURE;
	return (*m_pEntry)(&m_app, pDest, dg, dat, msg, data);
}

TW_UINT16 TwainSession::CallSrc(TW_UINT32 dg, TW_UINT16 dat, TW_UINT16 msg, TW_MEMREF data)
{
	return CallRaw(m_bDsOpen ? &m_src : NULL, dg, dat, msg, data);
}

void TwainSession::ReadStatus(TW_UINT16& cond)
{
	TW_STATUS st;
	memset(&st, 0, sizeof(st));
	TW_UINT16 rc = CallRaw(m_bDsOpen ? &m_src : NULL, DG_CONTROL, DAT_STATUS, MSG_GET, &st);
	cond = (rc == TWRC_SUCCESS) ? st.ConditionCode : TWCC_BUMMER;
}

ScanError TwainSession::MapCondition(TW_UINT16 cond) const
{
	switch (cond)
	{
	case TWCC_NODS:				return SCAN_ERR_NO_SOURCE;
	case TWCC_PAPERJAM:
	case TWCC_PAPERDOUBLEFEED:	return SCAN_ERR_PAPERJAM;
	case TWCC_NOMEDIA:			return SCAN_ERR_NOPAPER;
	case TWCC_CHECKDEVICEONLINE:
	case TWCC_MAXCONNECTIONS:	return SCAN_ERR_OFFLINE;
	case TWCC_INTERLOCK:		return SCAN_ERR_INTERLOCK;
	case TWCC_OPERATIONERROR:	return SCAN_ERR_BUSY;
	default:					return SCAN_ERR_GENERIC;
	}
}

void TwainSession::SetErrorFromStatus(const CString& prefix, CString& err)
{
	TW_UINT16 cond = TWCC_BUMMER;
	ReadStatus(cond);
	m_lastError = MapCondition(cond);
	err.Format(L"%s (TWAIN condition %u)", (LPCWSTR)prefix, (unsigned)cond);
}

bool TwainSession::OpenDsm(CString& err)
{
	if (m_bDsmOpen) return true;
	if (!Load(err)) return false;
	if (!CreateHostWindow(err)) return false;

	TW_UINT16 rc = CallRaw(NULL, DG_CONTROL, DAT_PARENT, MSG_OPENDSM, &m_hwnd);
	if (rc != TWRC_SUCCESS)
	{
		SetErrorFromStatus(L"Cannot open the TWAIN data source manager.", err);
		DestroyHostWindow();
		return false;
	}
	m_bDsmOpen = true;
	return true;
}

void TwainSession::CloseDsm()
{
	if (!m_bDsmOpen)
	{
		DestroyHostWindow();
		return;
	}
	Disable();
	if (m_bDsOpen)
		CloseSource();
	CallRaw(NULL, DG_CONTROL, DAT_PARENT, MSG_CLOSEDSM, &m_hwnd);
	m_bDsmOpen = false;
	DestroyHostWindow();
}

bool TwainSession::EnumerateSources(std::vector<CString>& names, CString& err)
{
	names.clear();
	if (!m_bDsmOpen)
	{
		err = L"The TWAIN data source manager is not open.";
		return false;
	}

	TW_IDENTITY id;
	memset(&id, 0, sizeof(id));
	TW_UINT16 rc = CallRaw(NULL, DG_CONTROL, DAT_IDENTITY, MSG_GETFIRST, &id);
	if (rc != TWRC_SUCCESS)
	{
		TW_UINT16 cond = TWCC_BUMMER;
		ReadStatus(cond);
		if (cond == TWCC_NODS)
		{
			err = L"No TWAIN data source was found.";
			return true;	
		}
		SetErrorFromStatus(L"Cannot enumerate TWAIN sources.", err);
		return false;
	}

	while (rc == TWRC_SUCCESS)
	{
		CString csName(id.ProductName);
		if (csName.IsEmpty()) csName = id.Manufacturer;
		if (!csName.IsEmpty())
			names.push_back(csName);

		memset(&id, 0, sizeof(id));
		rc = CallRaw(NULL, DG_CONTROL, DAT_IDENTITY, MSG_GETNEXT, &id);
	}
	if (rc != TWRC_ENDOFLIST)
	{
		SetErrorFromStatus(L"Cannot enumerate TWAIN sources.", err);
		return false;
	}
	return true;
}

bool TwainSession::OpenSource(const CString& name, CString& err)
{
	if (!m_bDsmOpen)
	{
		err = L"The TWAIN data source manager is not open.";
		return false;
	}
	if (m_bDsOpen)
		CloseSource();

	TW_IDENTITY id;
	memset(&id, 0, sizeof(id));
	TW_UINT16 rc = CallRaw(NULL, DG_CONTROL, DAT_IDENTITY, MSG_GETFIRST, &id);
	if (rc != TWRC_SUCCESS)
	{
		SetErrorFromStatus(L"Cannot open the scanner.", err);
		return false;
	}

	bool found = false;
	while (rc == TWRC_SUCCESS)
	{
		CString csName(id.ProductName);
		if (csName.IsEmpty()) csName = id.Manufacturer;
		if (name.IsEmpty() || csName.CompareNoCase(name) == 0)
		{
			m_src = id;
			found = true;
			break;
		}
		memset(&id, 0, sizeof(id));
		rc = CallRaw(NULL, DG_CONTROL, DAT_IDENTITY, MSG_GETNEXT, &id);
	}
	if (!found)
	{
		m_lastError = SCAN_ERR_OPEN;
		err.Format(L"TWAIN source not found: %s", (LPCWSTR)name);
		return false;
	}

	rc = CallRaw(NULL, DG_CONTROL, DAT_IDENTITY, MSG_OPENDS, &m_src);
	if (rc != TWRC_SUCCESS)
	{
		SetErrorFromStatus(L"Cannot open the scanner.", err);
		return false;
	}
	m_bDsOpen = true;
	return true;
}

void TwainSession::CloseSource()
{
	if (!m_bDsOpen) return;
	Disable();
	CallRaw(NULL, DG_CONTROL, DAT_IDENTITY, MSG_CLOSEDS, &m_src);
	m_bDsOpen = false;
}

bool TwainSession::GetCap(TW_UINT16 capId, TW_CAPABILITY& cap)
{
	memset(&cap, 0, sizeof(cap));
	cap.Cap = capId;
	cap.ConType = TWON_DONTCARE16;
	cap.hContainer = NULL;
	TW_UINT16 rc = CallSrc(DG_CONTROL, DAT_CAPABILITY, MSG_GET, &cap);
	if (rc != TWRC_SUCCESS)
	{
		if (cap.hContainer)
		{
			::GlobalUnlock(cap.hContainer);
			::GlobalFree(cap.hContainer);
			cap.hContainer = NULL;
		}
		return false;
	}
	return cap.hContainer != NULL;
}

void TwainSession::ReleaseCap(TW_CAPABILITY& cap)
{
	if (cap.hContainer)
	{
		::GlobalUnlock(cap.hContainer);
		::GlobalFree(cap.hContainer);
		cap.hContainer = NULL;
	}
}

bool TwainSession::GetCapBool(TW_UINT16 capId, bool& value)
{
	TW_CAPABILITY cap;
	if (!GetCap(capId, cap)) return false;

	void* p = ::GlobalLock(cap.hContainer);
	if (NULL == p)
	{
		ReleaseCap(cap);
		return false;
	}

	bool ok = false;
	double v = 0.0;
	switch (cap.ConType)
	{
	case TWON_ONEVALUE:
	{
		TW_ONEVALUE* o = (TW_ONEVALUE*)p;
		v = DecodeItem((const BYTE*)&o->Item, o->ItemType);
		ok = true;
	} break;
	case TWON_ENUMERATION:
	{
		TW_ENUMERATION* e = (TW_ENUMERATION*)p;
		int sz = ItemTypeSize(e->ItemType);
		if (sz > 0 && e->NumItems > 0 && e->CurrentIndex < e->NumItems)
		{
			v = DecodeItem(e->ItemList + (size_t)e->CurrentIndex * sz, e->ItemType);
			ok = true;
		}
	} break;
	case TWON_RANGE:
	{
		TW_RANGE* r = (TW_RANGE*)p;
		v = DecodeRangeValue(r->CurrentValue, r->ItemType);
		ok = true;
	} break;
	default:
		break;
	}

	::GlobalUnlock(cap.hContainer);
	ReleaseCap(cap);

	if (ok) value = (v != 0.0);
	return ok;
}

bool TwainSession::GetCapNumbers(TW_UINT16 capId, std::vector<int>& values)
{
	values.clear();
	TW_CAPABILITY cap;
	if (!GetCap(capId, cap)) return false;

	void* p = ::GlobalLock(cap.hContainer);
	if (NULL == p)
	{
		ReleaseCap(cap);
		return false;
	}

	switch (cap.ConType)
	{
	case TWON_ONEVALUE:
	{
		TW_ONEVALUE* o = (TW_ONEVALUE*)p;
		int v = (int)std::lround(DecodeItem((const BYTE*)&o->Item, o->ItemType));
		AddUnique(values, v);
	} break;

	case TWON_ENUMERATION:
	{
		TW_ENUMERATION* e = (TW_ENUMERATION*)p;
		int sz = ItemTypeSize(e->ItemType);
		TW_UINT32 n = e->NumItems;
		if (n > 500) n = 500;
		if (sz > 0)
		{
			for (TW_UINT32 i = 0; i < n; ++i)
			{
				int v = (int)std::lround(DecodeItem(e->ItemList + (size_t)i * sz, e->ItemType));
				AddUnique(values, v);
			}
		}
	} break;

	case TWON_ARRAY:
	{
		TW_ARRAY* a = (TW_ARRAY*)p;
		int sz = ItemTypeSize(a->ItemType);
		TW_UINT32 n = a->NumItems;
		if (n > 500) n = 500;
		if (sz > 0)
		{
			for (TW_UINT32 i = 0; i < n; ++i)
			{
				int v = (int)std::lround(DecodeItem(a->ItemList + (size_t)i * sz, a->ItemType));
				AddUnique(values, v);
			}
		}
	} break;

	case TWON_RANGE:
	{
		TW_RANGE* r = (TW_RANGE*)p;
		double dmin = DecodeRangeValue(r->MinValue, r->ItemType);
		double dmax = DecodeRangeValue(r->MaxValue, r->ItemType);
		double step = DecodeRangeValue(r->StepSize, r->ItemType);
		double cur = DecodeRangeValue(r->CurrentValue, r->ItemType);
		if (step <= 0.0)
		{
			AddUnique(values, (int)std::lround(cur));
		}
		else
		{
			double span = (dmax - dmin) / step;
			if (span > 30.0)
			{
				static const int kCommon[] = { 72, 75, 96, 100, 120, 150, 200, 240, 300, 400, 600, 800, 1200, 2400 };
				for (int i = 0; i < (int)(sizeof(kCommon) / sizeof(kCommon[0])); ++i)
				{
					double v = kCommon[i];
					if (v >= dmin - 0.01 && v <= dmax + 0.01)
						AddUnique(values, kCommon[i]);
				}
				if (values.empty())
				{
					AddUnique(values, (int)std::lround(dmin));
					AddUnique(values, (int)std::lround(dmax));
				}
			}
			else
			{
				int guard = 0;
				for (double v = dmin; v <= dmax + 0.01 && guard < 200; v += step, ++guard)
					AddUnique(values, (int)std::lround(v));
			}
		}
	} break;

	default:
		break;
	}

	::GlobalUnlock(cap.hContainer);
	ReleaseCap(cap);

	std::sort(values.begin(), values.end());
	return !values.empty();
}

void TwainSession::ReadCaps(DeviceCaps& caps)
{
	caps = DeviceCaps();
	caps.status = DETECT_OK;
	caps.selected = CString(m_src.ProductName);
	if (caps.selected.IsEmpty()) caps.selected = CString(m_src.Manufacturer);
	caps.uiControllable = true;

	std::vector<int> vals;
	if (GetCapNumbers(ICAP_PIXELTYPE, vals))
	{
		for (size_t i = 0; i < vals.size(); ++i)
		{
			int mode = -1;
			switch (vals[i])
			{
			case TWPT_BW:	mode = COLOR_BW; break;
			case TWPT_GRAY:	mode = COLOR_GRAY; break;
			case TWPT_RGB:
			case TWPT_PALETTE:
			case TWPT_SRGB:	mode = COLOR_RGB; break;
			default:		break;
			}
			if (mode >= 0 && std::find(caps.colors.begin(), caps.colors.end(), mode) == caps.colors.end())
				caps.colors.push_back(mode);
		}
	}
	if (caps.colors.empty())
	{
		caps.colors.push_back(COLOR_RGB);
		caps.colors.push_back(COLOR_GRAY);
		caps.colors.push_back(COLOR_BW);
	}

	vals.clear();
	if (GetCapNumbers(ICAP_XRESOLUTION, vals))
		caps.dpis = vals;
	if (caps.dpis.empty())
	{
		caps.dpis.push_back(75);
		caps.dpis.push_back(100);
		caps.dpis.push_back(150);
		caps.dpis.push_back(200);
		caps.dpis.push_back(300);
		caps.dpis.push_back(400);
		caps.dpis.push_back(600);
	}

	vals.clear();
	if (GetCapNumbers(ICAP_SUPPORTEDSIZES, vals))
	{
		for (size_t i = 0; i < vals.size(); ++i)
		{
			if (vals[i] == PAPER_A4 || vals[i] == PAPER_LETTER ||
				vals[i] == PAPER_LEGAL || vals[i] == PAPER_A5)
				caps.papers.push_back(vals[i]);
		}
	}

	bool b = false;
	if (GetCapBool(CAP_FEEDERENABLED, b))
		caps.feeder = true;
	if (GetCapBool(CAP_DUPLEXENABLED, b) || GetCapBool(CAP_DUPLEX, b))
		caps.duplex = true;
	if (GetCapBool(CAP_FEEDERLOADED, b))
	{
		caps.feederLoadedKnown = true;
		caps.feederLoaded = b;
	}
	if (GetCapBool(CAP_PAPERDETECTABLE, b))
		caps.paperDetectable = b;
	if (GetCapBool(CAP_UICONTROLLABLE, b))
		caps.uiControllable = b;
}

bool TwainSession::SetCapU16(TW_UINT16 capId, TW_UINT16 value)
{
	TW_CAPABILITY cap;
	memset(&cap, 0, sizeof(cap));
	cap.hContainer = ::GlobalAlloc(GHND, sizeof(TW_ONEVALUE));
	if (NULL == cap.hContainer) return false;
	TW_ONEVALUE* o = (TW_ONEVALUE*)::GlobalLock(cap.hContainer);
	o->ItemType = TWTY_UINT16;
	o->Item = value;
	::GlobalUnlock(cap.hContainer);
	cap.Cap = capId;
	cap.ConType = TWON_ONEVALUE;

	TW_UINT16 rc = CallSrc(DG_CONTROL, DAT_CAPABILITY, MSG_SET, &cap);
	::GlobalFree(cap.hContainer);
	return rc == TWRC_SUCCESS;
}

bool TwainSession::SetCapBool(TW_UINT16 capId, bool value)
{
	return SetCapU16(capId, value ? 1 : 0);
}

bool TwainSession::SetCapFix32(TW_UINT16 capId, int value)
{
	TW_CAPABILITY cap;
	memset(&cap, 0, sizeof(cap));
	cap.hContainer = ::GlobalAlloc(GHND, sizeof(TW_ONEVALUE));
	if (NULL == cap.hContainer) return false;
	TW_ONEVALUE* o = (TW_ONEVALUE*)::GlobalLock(cap.hContainer);
	o->ItemType = TWTY_FIX32;
	TW_FIX32 f = IntToFix32(value);
	memcpy(&o->Item, &f, sizeof(f));
	::GlobalUnlock(cap.hContainer);
	cap.Cap = capId;
	cap.ConType = TWON_ONEVALUE;

	TW_UINT16 rc = CallSrc(DG_CONTROL, DAT_CAPABILITY, MSG_SET, &cap);
	::GlobalFree(cap.hContainer);
	return rc == TWRC_SUCCESS;
}

bool TwainSession::SetCapFrame(TW_UINT16 capId, double left, double top, double right, double bottom)
{
	TW_CAPABILITY cap;
	memset(&cap, 0, sizeof(cap));
	cap.hContainer = ::GlobalAlloc(GHND, sizeof(TW_ONEVALUE) + sizeof(TW_FRAME));
	if (NULL == cap.hContainer) return false;
	TW_ONEVALUE* o = (TW_ONEVALUE*)::GlobalLock(cap.hContainer);
	o->ItemType = TWTY_FRAME;
	TW_FRAME frame;
	frame.Left = DoubleToFix32(left);
	frame.Top = DoubleToFix32(top);
	frame.Right = DoubleToFix32(right);
	frame.Bottom = DoubleToFix32(bottom);
	memcpy(&o->Item, &frame, sizeof(frame));
	::GlobalUnlock(cap.hContainer);
	cap.Cap = capId;
	cap.ConType = TWON_ONEVALUE;

	TW_UINT16 rc = CallSrc(DG_CONTROL, DAT_CAPABILITY, MSG_SET, &cap);
	::GlobalFree(cap.hContainer);
	return rc == TWRC_SUCCESS;
}

bool TwainSession::SetCapEnumOne(TW_UINT16 capId, TW_UINT16 value)
{
	TW_CAPABILITY cap;
	memset(&cap, 0, sizeof(cap));
	cap.hContainer = ::GlobalAlloc(GHND, sizeof(TW_ENUMERATION) + sizeof(TW_UINT16));
	if (NULL == cap.hContainer) return false;
	TW_ENUMERATION* e = (TW_ENUMERATION*)::GlobalLock(cap.hContainer);
	e->ItemType = TWTY_UINT16;
	e->NumItems = 1;
	e->CurrentIndex = 0;
	e->DefaultIndex = 0;
	e->ItemList[0] = value;
	::GlobalUnlock(cap.hContainer);
	cap.Cap = capId;
	cap.ConType = TWON_ENUMERATION;

	TW_UINT16 rc = CallSrc(DG_CONTROL, DAT_CAPABILITY, MSG_SET, &cap);
	::GlobalFree(cap.hContainer);
	return rc == TWRC_SUCCESS;
}

bool TwainSession::Configure(const Settings& s, bool showUI, bool& forcedUi, CString& err)
{
	forcedUi = false;
	m_lastError = SCAN_ERR_NONE;

	bool wantUi = showUI;
	if (IsWiaSource(CString(m_src.ProductName)))
	{
		wantUi = true;
		forcedUi = !showUI;
	}

	if (!wantUi)
	{
		
		bool feederSupported = false;
		bool feederOn = false;
		feederSupported = GetCapBool(CAP_FEEDERENABLED, feederOn);
		if (feederSupported)
		{
			bool wantFeeder = (s.source == SOURCE_FEEDER);
			if (s.source == SOURCE_AUTO)
			{
				bool loaded = false;
				bool known = GetCapBool(CAP_FEEDERLOADED, loaded);
				wantFeeder = (!known || loaded);
			}
			SetCapBool(CAP_FEEDERENABLED, wantFeeder);
			if (wantFeeder)
				SetCapBool(CAP_DUPLEXENABLED, s.duplex);
		}

		TW_UINT16 pixelType = TWPT_RGB;
		if (s.color == COLOR_GRAY) pixelType = TWPT_GRAY;
		else if (s.color == COLOR_BW) pixelType = TWPT_BW;
		SetCapU16(ICAP_PIXELTYPE, pixelType);

		SetCapFix32(ICAP_XRESOLUTION, s.dpi);
		SetCapFix32(ICAP_YRESOLUTION, s.dpi);

		if (s.paper == PAPER_CUSTOM)
		{
			SetCapU16(ICAP_UNITS, TWUN_INCHES);
			double w = (s.customWmm > 0 ? s.customWmm : 210) / 25.4;
			double h = (s.customHmm > 0 ? s.customHmm : 297) / 25.4;
			SetCapFrame(ICAP_FRAMES, 0.0, 0.0, w, h);
		}
		else if (s.paper > 0)
		{
			SetCapU16(ICAP_SUPPORTEDSIZES, (TW_UINT16)s.paper);
		}
	}

	
	if (SetCapU16(ICAP_XFERMECH, TWSX_NATIVE))
		m_nXferMech = TWSX_NATIVE;
	else if (SetCapU16(ICAP_XFERMECH, TWSX_MEMORY))
		m_nXferMech = TWSX_MEMORY;
	else
	{
		m_lastError = SCAN_ERR_TRANSFER;
		err = L"The scanner supports neither native nor memory transfer.";
		return false;
	}

	SetCapEnumOne(ICAP_COMPRESSION, TWCP_NONE);
	m_bShowUI = wantUi;
	return true;
}

bool TwainSession::Enable(bool showUI, CString& err)
{
	TW_USERINTERFACE ui;
	memset(&ui, 0, sizeof(ui));
	ui.ShowUI = showUI ? TRUE : FALSE;
	ui.ModalUI = TRUE;
	ui.hParent = (TW_HANDLE)m_hwnd;

	TW_UINT16 rc = CallSrc(DG_CONTROL, DAT_USERINTERFACE, MSG_ENABLEDS, &ui);
	if (rc == TWRC_CHECKSTATUS && !showUI)
	{
		ui.ShowUI = TRUE;
		rc = CallSrc(DG_CONTROL, DAT_USERINTERFACE, MSG_ENABLEDS, &ui);
		showUI = true;
	}
	if (rc != TWRC_SUCCESS)
	{
		SetErrorFromStatus(L"Cannot start scanning.", err);
		return false;
	}
	m_bEnabled = true;
	m_bShowUI = showUI;
	return true;
}

bool TwainSession::Disable()
{
	if (!m_bEnabled) return true;
	TW_USERINTERFACE ui;
	memset(&ui, 0, sizeof(ui));
	ui.ShowUI = m_bShowUI ? TRUE : FALSE;
	ui.ModalUI = TRUE;
	ui.hParent = (TW_HANDLE)m_hwnd;
	CallSrc(DG_CONTROL, DAT_USERINTERFACE, MSG_DISABLEDS, &ui);
	m_bEnabled = false;
	return true;
}

int TwainSession::EndXfer()
{
	TW_PENDINGXFERS p;
	memset(&p, 0, sizeof(p));
	TW_UINT16 rc = CallSrc(DG_CONTROL, DAT_PENDINGXFERS, MSG_ENDXFER, &p);
	if (rc != TWRC_SUCCESS)
	{
		ResetPending();
		return -1;
	}
	return (int)p.Count;
}

void TwainSession::ResetPending()
{
	TW_PENDINGXFERS p;
	memset(&p, 0, sizeof(p));
	CallSrc(DG_CONTROL, DAT_PENDINGXFERS, MSG_RESET, &p);
}

bool TwainSession::Pump(DWORD timeoutMs, bool& xferReady, bool& closeReq, bool& cancelled)
{
	xferReady = false;
	closeReq = false;
	cancelled = false;

	DWORD start = ::GetTickCount();
	for (;;)
	{
		MSG msg;
		while (::PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			TW_EVENT ev;
			memset(&ev, 0, sizeof(ev));
			ev.pEvent = (TW_MEMREF)&msg;
			ev.TWMessage = MSG_NULL;
			TW_UINT16 rc = CallSrc(DG_CONTROL, DAT_EVENT, MSG_PROCESSEVENT, &ev);
			if (rc == TWRC_DSEVENT)
			{
				if (ev.TWMessage == MSG_XFERREADY)
				{
					xferReady = true;
					return true;
				}
				if (ev.TWMessage == MSG_CLOSEDSREQ || ev.TWMessage == MSG_CLOSEDSOK)
				{
					closeReq = true;
					return true;
				}
			}
			else
			{
				::TranslateMessage(&msg);
				::DispatchMessage(&msg);
			}
		}

		HANDLE hWait = m_hExternalCancel ? m_hExternalCancel : m_hCancel;
		if (::WaitForSingleObject(hWait, 0) == WAIT_OBJECT_0)
		{
			cancelled = true;
			return true;
		}
		if (timeoutMs != INFINITE && ::GetTickCount() - start >= timeoutMs)
			return false;

		::MsgWaitForMultipleObjects(1, &hWait, FALSE, 20, QS_ALLINPUT);
	}
}

bool TwainSession::GetImageInfo(TW_IMAGEINFO& info, CString& err)
{
	memset(&info, 0, sizeof(info));
	TW_UINT16 rc = CallSrc(DG_IMAGE, DAT_IMAGEINFO, MSG_GET, &info);
	if (rc != TWRC_SUCCESS)
	{
		SetErrorFromStatus(L"Cannot read the scanned image information.", err);
		return false;
	}
	return true;
}

bool TwainSession::CopyNativeDib(TW_HANDLE hDib, std::vector<BYTE>& dib, CString& err)
{
	if (NULL == hDib)
	{
		err = L"The scanner returned an empty image.";
		return false;
	}
	void* p = ::GlobalLock(hDib);
	if (NULL == p)
	{
		err = L"Cannot lock the scanned image.";
		return false;
	}

	bool ok = false;
	BITMAPINFOHEADER* hdr = (BITMAPINFOHEADER*)p;
	if (hdr->biSize >= sizeof(BITMAPINFOHEADER))
	{
		int paletteEntries = 0;
		if (hdr->biClrUsed > 0) paletteEntries = (int)hdr->biClrUsed;
		else if (hdr->biBitCount <= 8) paletteEntries = 1 << hdr->biBitCount;
		size_t paletteBytes = (size_t)paletteEntries * sizeof(RGBQUAD);

		size_t imageBytes = hdr->biSizeImage;
		if (imageBytes == 0 && hdr->biWidth > 0 && hdr->biHeight != 0)
		{
			int stride = ((hdr->biWidth * hdr->biBitCount + 31) / 32) * 4;
			imageBytes = (size_t)stride * abs(hdr->biHeight);
		}
		size_t total = (size_t)hdr->biSize + paletteBytes + imageBytes;
		HGLOBAL hGlobal = (HGLOBAL)hDib;
		SIZE_T allocated = ::GlobalSize(hGlobal);
		if (total > allocated && allocated > 0) total = allocated;
		if (total >= sizeof(BITMAPINFOHEADER) && total <= 512ULL * 1024ULL * 1024ULL)
		{
			dib.assign((const BYTE*)p, (const BYTE*)p + total);
			ok = true;
		}
	}

	::GlobalUnlock(hDib);
	if (!ok)
		err = L"The scanner returned an invalid bitmap.";
	return ok;
}

bool TwainSession::TransferNative(const Settings& s, const CString& tempDir, int pageIndex,
	const TW_IMAGEINFO& info, Page& out, CString& err)
{
	TW_HANDLE hDib = NULL;
	TW_UINT16 rc = CallSrc(DG_IMAGE, DAT_IMAGENATIVEXFER, MSG_GET, &hDib);
	if (rc == TWRC_CANCEL)
	{
		err = L"The scan was cancelled.";
		if (hDib) ::GlobalFree(hDib);
		ResetPending();
		return false;
	}
	if (rc != TWRC_XFERDONE)
	{
		if (hDib) ::GlobalFree(hDib);
		SetErrorFromStatus(L"Cannot transfer the scanned image.", err);
		ResetPending();
		return false;
	}

	std::vector<BYTE> dib;
	bool ok = CopyNativeDib(hDib, dib, err);
	if (hDib) ::GlobalFree(hDib);
	if (!ok) return false;

	return SavePage(dib, s, tempDir, pageIndex, info, out, err);
}

bool TwainSession::TransferMemory(const Settings& s, const CString& tempDir, int pageIndex,
	const TW_IMAGEINFO& info, Page& out, CString& err)
{
	int width = info.ImageWidth;
	int height = info.ImageLength;
	if (width <= 0 || height <= 0)
	{
		err = L"The scanner did not report the image size.";
		return false;
	}

	int bpp = info.BitsPerPixel;
	if (bpp <= 0)
	{
		if (info.PixelType == TWPT_BW) bpp = 1;
		else if (info.PixelType == TWPT_GRAY) bpp = 8;
		else bpp = 24;
	}
	if (bpp != 1 && bpp != 8 && bpp != 24 && bpp != 32)
	{
		err = L"Unsupported bits per pixel.";
		return false;
	}

	int stride = ((width * bpp + 31) / 32) * 4;
	size_t imageBytes = (size_t)stride * height;
	if (imageBytes > 512ULL * 1024ULL * 1024ULL)
	{
		err = L"The scanned image is too large.";
		return false;
	}

	int paletteEntries = (bpp <= 8) ? (1 << bpp) : 0;
	size_t paletteBytes = (size_t)paletteEntries * sizeof(RGBQUAD);
	std::vector<BYTE> dib(sizeof(BITMAPINFOHEADER) + paletteBytes + imageBytes, 0);

	BITMAPINFOHEADER* hdr = (BITMAPINFOHEADER*)dib.data();
	hdr->biSize = sizeof(BITMAPINFOHEADER);
	hdr->biWidth = width;
	hdr->biHeight = -height;	
	hdr->biPlanes = 1;
	hdr->biBitCount = (WORD)bpp;
	hdr->biCompression = BI_RGB;
	hdr->biSizeImage = (DWORD)imageBytes;
	hdr->biXPelsPerMeter = (LONG)((double)info.XResolution.Whole / 0.0254 + 0.5);
	hdr->biYPelsPerMeter = (LONG)((double)info.YResolution.Whole / 0.0254 + 0.5);
	hdr->biClrUsed = (DWORD)paletteEntries;
	hdr->biClrImportant = (DWORD)paletteEntries;

	RGBQUAD* pal = (RGBQUAD*)(dib.data() + sizeof(BITMAPINFOHEADER));
	if (paletteEntries > 0)
	{
		bool filled = false;
		if (info.PixelType == TWPT_PALETTE)
		{
			TW_PALETTE8 twPal;
			memset(&twPal, 0, sizeof(twPal));
			if (CallSrc(DG_IMAGE, DAT_PALETTE8, MSG_GET, &twPal) == TWRC_SUCCESS)
			{
				int n = twPal.NumColors;
				if (n > paletteEntries) n = paletteEntries;
				for (int i = 0; i < n; ++i)
				{
					pal[i].rgbRed = twPal.Colors[i].Channel1;
					pal[i].rgbGreen = twPal.Colors[i].Channel2;
					pal[i].rgbBlue = twPal.Colors[i].Channel3;
					pal[i].rgbReserved = 0;
				}
				filled = true;
			}
		}
		if (!filled)
		{
			for (int i = 0; i < paletteEntries; ++i)
			{
				BYTE g = (paletteEntries > 1) ? (BYTE)(i * 255 / (paletteEntries - 1)) : 0;
				pal[i].rgbRed = pal[i].rgbGreen = pal[i].rgbBlue = g;
				pal[i].rgbReserved = 0;
			}
		}
	}

	TW_SETUPMEMXFER setup;
	memset(&setup, 0, sizeof(setup));
	CallSrc(DG_CONTROL, DAT_SETUPMEMXFER, MSG_GET, &setup);
	size_t chunkSize = setup.Preferred;
	if (chunkSize < 64 * 1024) chunkSize = 64 * 1024;
	if (chunkSize < (size_t)stride * 4) chunkSize = (size_t)stride * 4;
	if (chunkSize > 8 * 1024 * 1024) chunkSize = 8 * 1024 * 1024;
	std::vector<BYTE> chunk(chunkSize, 0);

	BYTE* bits = dib.data() + sizeof(BITMAPINFOHEADER) + paletteBytes;
	int noProgress = 0;
	for (;;)
	{
		TW_IMAGEMEMXFER xfer;
		memset(&xfer, 0, sizeof(xfer));
		xfer.Memory.Flags = TWMF_APPOWNS | TWMF_POINTER;
		xfer.Memory.Length = (TW_UINT32)chunk.size();
		xfer.Memory.TheMem = chunk.data();

		TW_UINT16 rc = CallSrc(DG_IMAGE, DAT_IMAGEMEMXFER, MSG_GET, &xfer);
		if (rc == TWRC_CANCEL)
		{
			err = L"The scan was cancelled.";
			ResetPending();
			return false;
		}
		if (rc != TWRC_SUCCESS && rc != TWRC_XFERDONE)
		{
			SetErrorFromStatus(L"Cannot transfer the scanned image.", err);
			ResetPending();
			return false;
		}

		const BYTE* src = (const BYTE*)(xfer.Memory.TheMem ? xfer.Memory.TheMem : chunk.data());
		size_t written = xfer.BytesWritten;
		if (written > chunk.size()) written = chunk.size();
		size_t dstOff = (size_t)xfer.YOffset * stride;
		if (dstOff < imageBytes && written > 0)
		{
			if (dstOff + written > imageBytes) written = imageBytes - dstOff;
			memcpy(bits + dstOff, src, written);
			noProgress = 0;
		}
		else
		{
			++noProgress;
			if (noProgress > 100)
			{
				err = L"The scanner stopped sending image data.";
				ResetPending();
				return false;
			}
		}

		if (rc == TWRC_XFERDONE)
			break;
	}

	return SavePage(dib, s, tempDir, pageIndex, info, out, err);
}

bool TwainSession::SavePage(const std::vector<BYTE>& dib, const Settings& s, const CString& tempDir,
	int pageIndex, const TW_IMAGEINFO& info, Page& out, CString& err)
{
	int actual = COLOR_RGB;
	if (info.PixelType == TWPT_BW) actual = COLOR_BW;
	else if (info.PixelType == TWPT_GRAY) actual = COLOR_GRAY;

	bool bwTarget = (s.color == COLOR_BW) || (actual == COLOR_BW);
	CString csPath;
	csPath.Format(L"%s\\page-%04d.%s", (LPCWSTR)tempDir, pageIndex, bwTarget ? L"bmp" : L"jpg");

	int dpi = (int)std::lround(Fix32ToDouble(info.XResolution));
	if (dpi <= 0) dpi = s.dpi;

	bool bwOut = false;
	if (!EncodePageFromDib(dib, csPath, s.color, s.quality, dpi, bwOut, err))
		return false;

	out.path = csPath;
	out.width = info.ImageWidth;
	out.height = info.ImageLength;
	if (out.width <= 0 || out.height <= 0)
	{
		const BITMAPINFOHEADER* hdr = (const BITMAPINFOHEADER*)dib.data();
		if (dib.size() >= sizeof(BITMAPINFOHEADER))
		{
			out.width = hdr->biWidth;
			out.height = abs(hdr->biHeight);
		}
	}
	out.dpi = dpi;
	out.bw = bwOut;
	out.color = bwOut ? COLOR_BW : actual;

	WIN32_FILE_ATTRIBUTE_DATA fad;
	memset(&fad, 0, sizeof(fad));
	out.bytes = 0;
	if (::GetFileAttributesEx(csPath, GetFileExInfoStandard, &fad))
		out.bytes = ((long long)fad.nFileSizeHigh << 32) + fad.nFileSizeLow;
	return true;
}

bool TwainSession::TransferPage(const Settings& s, const CString& tempDir, int pageIndex, Page& out, CString& err)
{
	TW_IMAGEINFO info;
	if (!GetImageInfo(info, err))
		return false;
	if (m_nXferMech == TWSX_NATIVE)
		return TransferNative(s, tempDir, pageIndex, info, out, err);
	return TransferMemory(s, tempDir, pageIndex, info, out, err);
}

} 
