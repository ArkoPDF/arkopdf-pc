#pragma once

#include "../dlg_widgets.h"			
#include "../AmdEdtLoginDlg.h"
#include "plugin_installer.h"		

#include <vector>
#include <set>

namespace amdplugin
{
struct InstalledPluginInfo;






bool RunTaskPluginInteractive(CWnd* pParent, const CString& pluginId,
                              const std::vector<CString>& inputs,
                              const CString& outputDir = CString());


void RunTaskPluginForFile(CWnd* pParent, const CString& inputPath);
}



















class CPluginManagerDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CPluginManagerDlg)

public:
	CPluginManagerDlg(CWnd* pParent = nullptr);
	virtual ~CPluginManagerDlg();

	
	void UpdateHotRow(int nRow);
	
	void SetButtonHover(HWND hWnd, bool bHover);

	enum { IDD = IDD_PLUGIN_MANAGER };

protected:
	CImageList m_rowImages;		
	CListCtrl m_list;			
	CButton   m_btnMore;		
	CButton   m_btnEmptyCatalog;
	bool      m_bChanged;		
	
	
	std::vector<amdplugin::InstalledPluginInfo> m_items;
	
	std::vector<CString> m_removed;
	
	CRect m_rcTitleBar;
	CRect m_rcCloseBtn;
	bool  m_bHoverCloseBtn;
	bool  m_bClickCloseBtn;
	int   m_nHotRow;			
	int   m_nFootH;			
	bool  m_bFootWrap;		
	std::set<HWND> m_hoverButtons;	
	
	
	std::vector<CString> m_changedNames;

	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	virtual void OnCancel();
	virtual void OnOK();

	afx_msg void OnEnablePlugin();
	afx_msg void OnDisablePlugin();
	afx_msg void OnUninstallPlugin();
	afx_msg void OnOpenCatalog();
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
	afx_msg void OnNMItemChanged(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnMore();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	
	void ApplySkinToControls();

	
	void CreateDynamicControls();
	
	void LayoutControls();
	
	void UpdateActionButtons();
	
	void ShowActionsMenu(CPoint ptScreen, bool bIncludeRun);

	
	void DrawListRow(LPDRAWITEMSTRUCT lp);
	
	void DrawTitleBar(Gdiplus::Graphics& g, const CRect& rcClient);
	void DrawListHeader(Gdiplus::Graphics& g);
	void DrawEmptyState(Gdiplus::Graphics& g);
	static void DrawInfoIcon(Gdiplus::Graphics& g, int x, int y, Gdiplus::Color clr);
	static void DrawPlugIcon(Gdiplus::Graphics& g, const CRect& rc, Gdiplus::Color clr);

	
	bool SelectedInfo(amdplugin::InstalledPluginInfo& out) const;

	
	void ImportLocalPlugin();

	
	void RunSelectedTaskPlugin();

	
	void OpenSelectedPluginDir();

	
	void ReloadList();
	
	int  SelectedRow() const;
	
	CString SelectedName() const;

	DECLARE_MESSAGE_MAP()
};
