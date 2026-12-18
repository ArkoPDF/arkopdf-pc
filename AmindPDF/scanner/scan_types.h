#pragma once

#include <vector>
#include <deque>
#include <mutex>
#include <atomic>

#define WM_SCAN_EVENT (WM_APP + 130)

namespace scan {


enum ColorMode
{
	COLOR_RGB = 0,
	COLOR_GRAY = 1,
	COLOR_BW = 2
};


enum SourceMode
{
	SOURCE_AUTO = 0,
	SOURCE_FLATBED = 1,
	SOURCE_FEEDER = 2
};


enum PaperMode
{
	PAPER_AUTO = -1,
	PAPER_A4 = 1,
	PAPER_LETTER = 3,
	PAPER_LEGAL = 4,
	PAPER_A5 = 5,
	PAPER_CUSTOM = 1000
};


enum QualityMode
{
	QUALITY_HIGH = 90,
	QUALITY_STD = 75,
	QUALITY_LOW = 55
};


enum ScanError
{
	SCAN_ERR_NONE = 0,
	SCAN_ERR_TWAIN_MISSING,
	SCAN_ERR_NO_SOURCE,
	SCAN_ERR_OPEN,
	SCAN_ERR_TRANSFER,
	SCAN_ERR_PAPERJAM,
	SCAN_ERR_NOPAPER,
	SCAN_ERR_OFFLINE,
	SCAN_ERR_BUSY,
	SCAN_ERR_INTERLOCK,
	SCAN_ERR_GENERIC,
	SCAN_ERR_CREATE_PDF
};

enum DetectStatus
{
	DETECT_OK = 0,
	DETECT_TWAIN_MISSING,
	DETECT_NO_SOURCE,
	DETECT_OPEN_FAILED
};

enum ScanStatus
{
	SCAN_OK = 0,
	SCAN_CANCELLED,
	SCAN_FAILED,
	SCAN_NO_PAGES
};

enum BuildStatus
{
	BUILD_OK = 0,
	BUILD_CANCELLED,
	BUILD_FAIL_NO_PAGES,
	BUILD_FAIL_MERGE,
	BUILD_FAIL_OPTIMIZE
};

struct Settings
{
	CString	device;
	int		source;
	bool	duplex;
	int		color;
	int		dpi;
	int		paper;
	int		customWmm;
	int		customHmm;
	int		quality;
	bool	promptMore;
	bool	useDriverUI;

	Settings()
	{
		source = SOURCE_AUTO;
		duplex = false;
		color = COLOR_RGB;
		dpi = 300;
		paper = PAPER_A4;
		customWmm = 210;
		customHmm = 297;
		quality = QUALITY_STD;
		promptMore = true;
		useDriverUI = false;
	}
};

struct Page
{
	CString		path;
	int			width;
	int			height;
	int			dpi;
	int			color;		
	long long	bytes;
	bool		bw;			

	Page()
	{
		width = 0;
		height = 0;
		dpi = 300;
		color = COLOR_RGB;
		bytes = 0;
		bw = false;
	}
};

struct DeviceCaps
{
	DetectStatus	status;
	CString			selected;
	std::vector<CString>	devices;
	bool			feeder;
	bool			duplex;
	bool			feederLoaded;
	bool			feederLoadedKnown;
	bool			paperDetectable;
	bool			uiControllable;
	std::vector<int>	colors;
	std::vector<int>	dpis;
	std::vector<int>	papers;		
	CString			error;

	DeviceCaps()
	{
		status = DETECT_TWAIN_MISSING;
		feeder = false;
		duplex = false;
		feederLoaded = false;
		feederLoadedKnown = false;
		paperDetectable = false;
		uiControllable = false;
	}
};

struct ScanEvent
{
	enum Type
	{
		EV_PAGE_BEGIN = 0,
		EV_PAGE_DONE,
		EV_BATCH_DONE,
		EV_SCAN_DONE,
		EV_BUILD_PROGRESS,
		EV_BUILD_DONE,
		EV_DETECT_FOUND,	
		EV_DETECT_DONE
	};

	int			type;
	int			pageIndex;		
	Page		page;
	int			status;
	int			error;
	int			percent;
	int			stage;
	CString		text;
	DeviceCaps	caps;
	std::vector<Page> pages;

	ScanEvent()
	{
		type = EV_PAGE_BEGIN;
		pageIndex = 0;
		status = 0;
		error = 0;
		percent = 0;
		stage = 0;
	}
};



class UiNotifier
{
public:
	UiNotifier(HWND hwnd) : m_hwnd(hwnd), m_alive(true) {}

	void Post(const ScanEvent& e)
	{
		HWND h = NULL;
		{
			std::lock_guard<std::mutex> lk(m_mtx);
			if (!m_alive) return;
			m_queue.push_back(e);
			h = m_hwnd;
		}
		if (h && ::IsWindow(h)) ::PostMessage(h, WM_SCAN_EVENT, 0, 0);
	}

	std::vector<ScanEvent> Drain()
	{
		std::vector<ScanEvent> out;
		{
			std::lock_guard<std::mutex> lk(m_mtx);
			out.assign(m_queue.begin(), m_queue.end());
			m_queue.clear();
		}
		return out;
	}

	void Close()
	{
		std::lock_guard<std::mutex> lk(m_mtx);
		m_alive = false;
		m_queue.clear();
		m_hwnd = NULL;
	}

	bool IsAlive()
	{
		std::lock_guard<std::mutex> lk(m_mtx);
		return m_alive;
	}

private:
	std::mutex			m_mtx;
	std::deque<ScanEvent>	m_queue;
	HWND				m_hwnd;
	bool				m_alive;
};

CString FormatBytes(long long nBytes);
CString FormatDuration(DWORD ms);
bool IsWiaSource(const CString& name);

} 
