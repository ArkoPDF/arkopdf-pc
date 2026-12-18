#pragma once

#include "arkopdf/Progress.h"
#include "dlg_widgets.h"





#define WM_DL_DONE (WM_USER + 210)
#define WM_DL_INSTALL_DONE (WM_USER + 212)

class CDoubleLayerDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CDoubleLayerDlg)

public:
	CDoubleLayerDlg(CWnd* pParent = nullptr);
	virtual ~CDoubleLayerDlg();

	enum { IDD = IDD_OCRPROGRESS };

	CString m_csFile;
	CString m_csPassword;
	BOOL    m_bWantBatch = FALSE;   

	void Run();   

protected:
	friend class CDlProgress;
	friend class CDlInstallProgress;

	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg LRESULT OnNcHitTest(CPoint point);
	afx_msg LRESULT OnDone(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnProgress(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnComboSelChange(WPARAM wParam, LPARAM lParam);
	afx_msg void OnRangeFocus();
	afx_msg void OnRangeKillFocus();
	afx_msg LRESULT OnLangPicked(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnInstallDone(WPARAM wParam, LPARAM lParam);

	DECLARE_MESSAGE_MAP()

private:
	enum State { StSettings, StInstalling, StRunning, StDone, StUnavailable };
	enum Hot { HotNone = 0, HotClose, HotChange, HotStart, HotCancel, HotOpenFile,
	           HotOpenFolder, HotLangSet, HotBatch };

	void Layout();
	void PaintHeader(CDC& dc);
	void PaintSettings(CDC& dc);
	void PaintInstalling(CDC& dc);
	void PaintRunning(CDC& dc);
	void PaintDone(CDC& dc);
	void PaintUnavailable(CDC& dc);

	void BuildControls();
	void FillLangCombo(const CString& csSelectTag);
	void SyncControlVisibility();
	void Start();
	void StartInstall(int nItem);
	void RunInstall();
	void SetProgress(int nPercent);
	CString BuildDestPath() const;
	CString ReadPageRange() const;

	State m_state = StSettings;
	int m_nHot = HotNone;
	int m_nProgress = 0;
	CWinThread* m_pWorkThread = nullptr;
	CWinThread* m_pInstallThread = nullptr;
	BOOL m_bWorkCanceled = FALSE;
	BOOL m_bInstallCanceled = FALSE;
	BOOL m_bFillingCombos = FALSE;
	BOOL m_bRangeCue = FALSE;   
	int m_nLangSel = 0;
	int m_nMarquee = 0;
	CString m_csDest;
	CStringArray m_arrLangTags;
	CArray<BOOL, BOOL> m_arrLangInstalled;
	CString m_csInstallTag;
	CString m_csInstallName;
	CString m_csErr;
	CString m_csRunLang;
	CString m_csFileName;
	CString m_csFileMeta;

	CFont m_fTitle, m_fBold, m_fBody, m_fSmall, m_fTiny;

	CAmdEdt_ComboBox m_cmbLang;
	CAmdEdt_Edit m_edtRange;
	CStatic m_areaLang, m_areaRange;

	CRect m_rcClose, m_rcFile, m_rcLang, m_rcRange, m_rcOut, m_rcChange;
	CRect m_rcStart, m_rcCancel, m_rcOpenFile, m_rcOpenFolder, m_rcLangSet, m_rcBatch;
};

class CDlProgress : public iAmdEdt_Progress
{
public:
	explicit CDlProgress(CDoubleLayerDlg* dlg) : m_dlg(dlg), m_max(0.f) {}
	int IsCancel() override { return m_dlg->m_bWorkCanceled ? 1 : 0; }
	void SetRange(float, float max) override { m_max = max; }
	void SetCurPos(float pos) override;
private:
	CDoubleLayerDlg* m_dlg;
	float m_max;
};

class CDlInstallProgress : public iAmdEdt_Progress
{
public:
	explicit CDlInstallProgress(CDoubleLayerDlg* dlg) : m_dlg(dlg) {}
	int IsCancel() override { return m_dlg->m_bInstallCanceled ? 1 : 0; }
	void SetRange(float, float) override {}
	void SetCurPos(float) override {}
private:
	CDoubleLayerDlg* m_dlg;
};
