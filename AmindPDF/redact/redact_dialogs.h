#pragma once

#include "../Resource.h"
#include "../dlg_widgets.h"
#include "../AmdEdtLoginDlg.h"
#include "../AmdEdt_ProgresseCtrl.h"
#include "../PDSDK/include/ipdf_base.h"
#include "redact_ui.h"

#include <vector>

class CRedactPanelDlg;
struct RedactMarkInfo;

class CRedactApplyDlg : public CRedactUiDlg
{
public:
	CRedactApplyDlg(CWnd* pParent = NULL);
	enum { IDD = IDD_REDACT_APPLY };

	int m_nMarks;
	int m_nPages;
	BOOL m_bBackup;
	BOOL m_bAttach;
	int m_nRange;	
	int m_nSignatures;		

protected:
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual void OnOK();
	DECLARE_MESSAGE_MAP()

	CAmdEdt_ComboBox m_cmbRange;
	CAmdEdt_CheckBtn m_chkBackup;
	CAmdEdt_CheckBtn m_chkMeta;
	CAmdEdt_CheckBtn m_chkAttach;
	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;
};

class CRedactProgressDlg : public CRedactUiDlg
{
public:
	CRedactProgressDlg(CWnd* pParent = NULL);
	enum { IDD = IDD_REDACT_PROGRESS };
	void SetPercent(int percent);

protected:
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);
	CAmdEdt_ProgressCtrl m_progress;
	DECLARE_MESSAGE_MAP()
};

class CRedactAppearanceDlg : public CRedactUiDlg
{
public:
	CRedactAppearanceDlg(CWnd* pParent = NULL);
	enum { IDD = IDD_REDACT_APPEARANCE };

protected:
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual void OnOK();
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
	afx_msg void OnChanged();
	afx_msg LRESULT OnComboSelChange(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
	void UpdatePreview();

	CAmdEdt_ComboBox m_cmbFill;
	CAmdEdt_ComboBox m_cmbAlign;
	CAmdEdt_Edit m_edtText;
	CAmdEdt_Edit m_edtSize;
	CAmdEdt_CheckBtn m_chkOverlay;
	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;
	BOOL m_bInitDone;
};

class iAmdEdt_Document;

class CRedactResultDlg : public CRedactUiDlg
{
public:
	CRedactResultDlg(CWnd* pParent = NULL);
	enum { IDD = IDD_REDACT_RESULT };
	int m_nMarks;
	int m_nPages;
	int m_nObjects;
	iAmdEdt_Document* m_pDoc;
	CString m_csSource;
protected:
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);
	afx_msg void OnSaveCopy();
	afx_msg void OnExport();
	DECLARE_MESSAGE_MAP()

	CAmdEdt_LoginButton m_btnSave;
	CAmdEdt_LoginButton m_btnExport;
	CAmdEdt_LoginButton m_btnDone;
};

class CRedactFirstUseDlg : public CRedactUiDlg
{
public:
	CRedactFirstUseDlg(CWnd* pParent = NULL);
	enum { IDD = IDD_REDACT_FIRST_USE };
protected:
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual void OnOK();
	DECLARE_MESSAGE_MAP()

	CAmdEdt_CheckBtn m_chkNoShow;
	CAmdEdt_LoginButton m_btnOK;
};

class CRedactSearchDlg : public CRedactUiDlg
{
public:
	CRedactSearchDlg(CRedactPanelDlg* pPanel, CWnd* pParent = NULL);
	enum { IDD = IDD_REDACT_SEARCH };

protected:
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);
	afx_msg void OnScan();
	afx_msg void OnMarkSelected();
	DECLARE_MESSAGE_MAP()

	struct _Item {
		int page;
		std::vector<PDSDK_FloatRect> rects;
		CString text;
	};
	CRedactPanelDlg* m_pPanel;
	std::vector<_Item> m_results;
	CListBox m_list;
	CAmdEdt_Edit m_edtInput;
	CAmdEdt_ComboBox m_cmbPreset;
	CAmdEdt_ComboBox m_cmbScope;
	CAmdEdt_LoginButton m_btnScan;
	CAmdEdt_LoginButton m_btnMark;
	CAmdEdt_LoginButton m_btnCancel;
};
