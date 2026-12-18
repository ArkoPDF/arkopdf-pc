#pragma once

#include "../dlg_widgets.h"
#include <afxcmn.h>		
#include "../AmdEdtLoginDlg.h"
#include "plugin_installer.h"

#include <vector>




















class CPluginInstallPromptDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CPluginInstallPromptDlg)

public:
	
















	enum Mode { ModeInstall, ModeRestart, ModeRestartChanged, ModeUninstall };

	CPluginInstallPromptDlg(Mode mode,
	                        const std::vector<amdplugin::PluginCandidate>& items,
	                        CWnd* pParent = nullptr);
	virtual ~CPluginInstallPromptDlg();

	
	bool StageAll();

	enum { IDD = IDD_PLUGIN_PROMPT };

protected:
	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;
	CAmdEdt_LoginButton m_btnLater;		
	CProgressCtrl m_progress;			

	Mode    m_mode;
	CString m_csTitle;			
	CString m_csWarn;			
	CStringArray m_arrBody;		

	HBRUSH m_hBg;
	CRect  m_rcTitle;
	bool   m_bStaging;			
	CString m_csStageError;		

	const std::vector<amdplugin::PluginCandidate>& m_items;	

	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void   OnPaint();
	afx_msg void   OnLater();
	afx_msg void   OnOK();
	afx_msg LRESULT OnStageDone(WPARAM wParam, LPARAM lParam);
	afx_msg BOOL   OnEraseBkgnd(CDC* pDC);
	DECLARE_MESSAGE_MAP()
};
