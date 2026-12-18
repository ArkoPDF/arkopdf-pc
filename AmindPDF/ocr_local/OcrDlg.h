#pragma once

#include <afxtempl.h>   

#include "arkopdf/Progress.h"
#include "dlg_widgets.h"






#define WM_OCR_DONE (WM_USER + 200)
#define WM_OCR_INSTALL_DONE (WM_USER + 202)

class COcrDlg : public CDialogEx
{
	DECLARE_DYNAMIC(COcrDlg)

public:
	COcrDlg(CWnd* pParent = nullptr);
	virtual ~COcrDlg();

	enum { IDD = IDD_OCRPROGRESS };

	CString m_csOcrFile;
	CString m_csOcrPwd;
	void RunOcr();   

protected:
	friend class COcrDlgProgress;
	friend class COcrInstallProgress;

	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg LRESULT OnNcHitTest(CPoint point);
	afx_msg LRESULT OnOcrDone(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnOcrProgress(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnComboSelChange(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnLangPicked(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnInstallDone(WPARAM wParam, LPARAM lParam);

	DECLARE_MESSAGE_MAP()

private:
	enum State { StSettings, StInstalling, StRunning, StDone, StUnavailable };
	enum Hot { HotNone = 0, HotClose, HotChange, HotStart, HotCancel, HotOpenFile, HotOpenFolder, HotLangSet };

	void Layout();
	void PaintHeader(CDC& dc);
	void PaintSettings(CDC& dc);
	void PaintInstalling(CDC& dc);
	void PaintRunning(CDC& dc);
	void PaintDone(CDC& dc);
	void PaintUnavailable(CDC& dc);

	void BuildCombos();
	void FillEngineCombo();
	void FillLangCombo(const CString& csSelectTag);
	void SyncComboVisibility();
	int SelectedProvider();
	void Start();
	void StartInstall(int nItem);
	void RunInstall();
	void SetProgress(int nPercent);
	CString BuildDestPath() const;

	State m_state = StSettings;
	int m_nHot = HotNone;
	int m_nProgress = 0;
	CWinThread* m_pOcrThread = nullptr;
	CWinThread* m_pInstallThread = nullptr;
	BOOL m_bOcrCanceled = FALSE;
	BOOL m_bInstallCanceled = FALSE;
	BOOL m_bFillingCombos = FALSE;
	int m_nLangSel = 0;              
	int m_nProviderSel = 0;          
	int m_nMarquee = 0;              
	CString m_csOcrDest;
	CStringArray m_arrLangTags;
	CArray<BOOL, BOOL> m_arrLangInstalled;
	CString m_csInstallTag;
	CString m_csInstallName;
	CString m_csErr;
	CString m_csRunLang;
	int m_nRunProvider = 0;          
	CStringA m_csRunToken;           
	bool m_bRunEditable = false;
	BOOL m_bSameFolder = FALSE;      
	BOOL m_bCustomDest = FALSE;      
	CString m_csFileName;
	CString m_csFileMeta;

	CFont m_fTitle, m_fBold, m_fBody, m_fSmall, m_fTiny;

	CAmdEdt_ComboBox m_cmbLang;
	CAmdEdt_ComboBox m_cmbType;
	CAmdEdt_ComboBox m_cmbEngine;
	CStatic m_areaLang, m_areaType, m_areaEngine;

	CRect m_rcClose, m_rcFile, m_rcLang, m_rcType, m_rcEngine, m_rcOut, m_rcChange;
	CRect m_rcSameFolder;
	CRect m_rcStart, m_rcCancel, m_rcOpenFile, m_rcOpenFolder, m_rcLangSet;
};

class COcrDlgProgress : public iAmdEdt_Progress
{
public:
	explicit COcrDlgProgress(COcrDlg* dlg) : m_dlg(dlg), m_max(0.f) {}
	int IsCancel() override { return m_dlg->m_bOcrCanceled ? 1 : 0; }
	void SetRange(float, float max) override { m_max = max; }
	void SetCurPos(float pos) override;
private:
	COcrDlg* m_dlg;
	float m_max;
};



class COcrInstallProgress : public iAmdEdt_Progress
{
public:
	explicit COcrInstallProgress(COcrDlg* dlg) : m_dlg(dlg) {}
	int IsCancel() override { return m_dlg->m_bInstallCanceled ? 1 : 0; }
	void SetRange(float, float) override {}
	void SetCurPos(float) override {}
private:
	COcrDlg* m_dlg;
};
