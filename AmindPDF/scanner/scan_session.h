#pragma once

#include <memory>
#include <atomic>
#include <mutex>
#include <condition_variable>

#include "scan_types.h"

class IPDF_Document;

namespace scan {


class DetectTask : public std::enable_shared_from_this<DetectTask>
{
public:
	static std::shared_ptr<DetectTask> Start(std::shared_ptr<UiNotifier> notify, const CString& preferred);
	void Cancel();

private:
	DetectTask(std::shared_ptr<UiNotifier> notify, const CString& preferred);
	void Run();

	std::shared_ptr<UiNotifier>	m_notify;
	std::atomic<bool>			m_cancel;
	CString						m_preferred;
};



class ScanSession : public std::enable_shared_from_this<ScanSession>
{
public:
	static std::shared_ptr<ScanSession> Start(std::shared_ptr<UiNotifier> notify,
		const Settings& settings, const CString& tempDir, const std::vector<Page>& existingPages);

	void Cancel();
	void ContinueMore(bool keepSettings);
	void FinishMore();

public:
	
	ScanSession(std::shared_ptr<UiNotifier> notify, const Settings& settings,
		const CString& tempDir, const std::vector<Page>& existingPages);
	~ScanSession();

private:
	void Run();
	int WaitMore(bool& keepSettings);

	std::shared_ptr<UiNotifier>	m_notify;
	Settings					m_settings;
	CString						m_tempDir;
	std::vector<Page>			m_pages;
	std::atomic<bool>			m_cancel;
	HANDLE						m_hCancel;
	std::mutex					m_moreMtx;
	std::condition_variable		m_moreCv;
	int							m_moreDecision;	
	bool						m_moreKeep;
};


class BuildTask : public std::enable_shared_from_this<BuildTask>
{
public:
	static std::shared_ptr<BuildTask> Start(std::shared_ptr<UiNotifier> notify,
		const std::vector<Page>& pages);

	
	IPDF_Document* TakeDocument();
	void Cancel();
	int Status() const { return m_status; }

public:
	
	BuildTask(std::shared_ptr<UiNotifier> notify, const std::vector<Page>& pages);
	~BuildTask();

private:
	void Run();

	std::shared_ptr<UiNotifier>	m_notify;
	std::vector<Page>			m_pages;
	HANDLE						m_hCancel;
	std::atomic<int>			m_status;
	std::mutex					m_docMtx;
	IPDF_Document*				m_pDoc;
};

} 
