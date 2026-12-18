#pragma once

#include "../Resource.h"
#include "../redact/redact_ui.h"
#include "../dlg_widgets.h"
#include "../AmdEdtLoginDlg.h"
#include "sign_crypto.h"

#include <afxwin.h>
#include <vector>

class IPDF_Document;
class IPDF_Page;


class CSigStatusIconCtrl : public CStatic
{
public:
	CSigStatusIconCtrl();
	void SetStatus(DigSigStatus status);
protected:
	afx_msg void OnPaint();
	DECLARE_MESSAGE_MAP()
	DigSigStatus m_status;
};

class CSigAppearanceCtrl : public CStatic
{
public:
	CSigAppearanceCtrl();
	void SetData(const DigitalCertItem* cert, const CString& reason, const CString& location,
		const CString& date, const SigAppearanceOptions& opt);
	void Clear();

protected:
	afx_msg void OnPaint();
	DECLARE_MESSAGE_MAP()

	BOOL m_bHas;
	DigitalCertItem m_cert;
	CString m_reason;
	CString m_location;
	CString m_date;
	SigAppearanceOptions m_opt;
};

class CSignatureSignDlg : public CRedactUiDlg
{
public:
	enum { IDD = IDD_SIG_SIGN };
	
	CSignatureSignDlg(IPDF_Document* doc, IPDF_Page* page, const PDSDK_FloatRect& rect,
		int mode, const wchar_t* source_path, CWnd* parent = NULL);

	BOOL m_bSigned;
	CString m_signedPath;

protected:
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual void OnOK();
	afx_msg void OnCertChanged();
	afx_msg void OnReasonChanged();
	afx_msg void OnLocationChanged();
	afx_msg void OnCertInfo();
	afx_msg void OnNewCert();
	afx_msg void OnEditStyle();
	afx_msg void OnStyleChanged();
	afx_msg LRESULT OnComboSelChange(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

	void UpdatePreview();
	void ReloadCerts(const CString& selectThumb);
	int SelectedCert();
	CString CurrentReason();
	CString CurrentLocation();
	int CurrentMdp();

	IPDF_Document* m_pDoc;
	IPDF_Page* m_pPage;
	PDSDK_FloatRect m_rect;
	int m_nMode;
	CString m_csSourcePath;
	CDigitalCertStore m_store;
	SigAppearanceOptions m_appearance;

	CAmdEdt_ComboBox m_cert;
	CAmdEdt_ComboBox m_reason;
	CAmdEdt_ComboBox m_perm;
	CAmdEdt_ComboBox m_style;
	CAmdEdt_Edit m_location;
	CAmdEdt_CheckBtn m_lock;
	CSigAppearanceCtrl m_preview;
	CAmdEdt_LoginButton m_ok;
	CAmdEdt_LoginButton m_cancel;
	CAmdEdt_LoginButton m_certInfo;
	CAmdEdt_LoginButton m_newCert;
	CAmdEdt_LoginButton m_editStyle;
	BOOL m_bInitDone;
};

class CSignatureStatusDlg : public CRedactUiDlg
{
public:
	enum { IDD = IDD_SIG_STATUS };
	CSignatureStatusDlg(const DigitalSignatureItem& item, CDigitalCertStore* store, CWnd* parent = NULL);
protected:
	virtual BOOL OnInitDialog();
	afx_msg void OnProps();
	DECLARE_MESSAGE_MAP()
	DigitalSignatureItem m_item;
	CDigitalCertStore* m_pStore;
	CSigStatusIconCtrl m_icon;
	CAmdEdt_LoginButton m_props;
	CAmdEdt_LoginButton m_close;
};

class CSignaturePropsDlg : public CRedactUiDlg
{
public:
	enum { IDD = IDD_SIG_PROPS };
	CSignaturePropsDlg(const DigitalSignatureItem& item, CDigitalCertStore* store, CWnd* parent = NULL);
protected:
	virtual BOOL OnInitDialog();
	afx_msg void OnShowCert();
	DECLARE_MESSAGE_MAP()
	DigitalSignatureItem m_item;
	CDigitalCertStore* m_pStore;
	CSigStatusIconCtrl m_icon;
	CAmdEdt_LoginButton m_showCert;
	CAmdEdt_LoginButton m_close;
};

class CSignatureIdsDlg : public CRedactUiDlg
{
public:
	enum { IDD = IDD_SIG_IDS };
	CSignatureIdsDlg(CDigitalCertStore* store, CWnd* parent = NULL);
protected:
	virtual BOOL OnInitDialog();
	afx_msg void OnSelChanged();
	afx_msg void OnViewCert();
	afx_msg void OnNewCert();
	afx_msg void OnImport();
	DECLARE_MESSAGE_MAP()
	void UpdateDetail();
	CDigitalCertStore* m_pStore;
	CListBox m_list;
	CAmdEdt_LoginButton m_viewCert;
	CAmdEdt_LoginButton m_newCert;
	CAmdEdt_LoginButton m_import;
	CAmdEdt_LoginButton m_close;
};

class CSignaturePrefsDlg : public CRedactUiDlg
{
public:
	enum { IDD = IDD_SIG_PREFS };
	CSignaturePrefsDlg(CWnd* parent = NULL);
protected:
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	DECLARE_MESSAGE_MAP()
	CAmdEdt_CheckBtn m_verify;
	CAmdEdt_CheckBtn m_instant;
	CAmdEdt_CheckBtn m_save;
	CAmdEdt_LoginButton m_ok;
	CAmdEdt_LoginButton m_cancel;
};

class CSignatureOpenNoticeDlg : public CRedactUiDlg
{
public:
	enum { IDD = IDD_SIG_NOTICE };
	CSignatureOpenNoticeDlg(const std::vector<DigitalSignatureItem>& items, CWnd* parent = NULL);
protected:
	virtual BOOL OnInitDialog();
	afx_msg void OnPanel();
	DECLARE_MESSAGE_MAP()
	std::vector<DigitalSignatureItem> m_items;
	CSigStatusIconCtrl m_icon;
	CAmdEdt_LoginButton m_panel;
	CAmdEdt_LoginButton m_close;
};

class CSignatureEditWarnDlg : public CRedactUiDlg
{
public:
	enum { IDD = IDD_SIG_EDITWARN };
	CSignatureEditWarnDlg(CWnd* parent = NULL);
protected:
	virtual BOOL OnInitDialog();
	afx_msg void OnContinue();
	DECLARE_MESSAGE_MAP()
	CAmdEdt_LoginButton m_continue;
	CAmdEdt_LoginButton m_cancel;
};

int ShowSignedEditWarning(CWnd* parent = NULL);

class CSignatureNewCertDlg : public CRedactUiDlg
{
public:
	enum { IDD = IDD_SIG_NEWCERT };
	CSignatureNewCertDlg(CWnd* parent = NULL);
	CString m_thumb;
protected:
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	DECLARE_MESSAGE_MAP()
	CAmdEdt_Edit m_name;
	CAmdEdt_Edit m_email;
	CAmdEdt_Edit m_org;
	CAmdEdt_Edit m_dept;
	CAmdEdt_ComboBox m_country;
	CAmdEdt_Edit m_days;
	CAmdEdt_LoginButton m_ok;
	CAmdEdt_LoginButton m_cancel;
};

class CSignatureStyleDlg : public CRedactUiDlg
{
public:
	enum { IDD = IDD_SIG_STYLE };
	CSignatureStyleDlg(const SigAppearanceOptions& opt, const DigitalCertItem* cert,
		const CString& reason, const CString& location, CWnd* parent = NULL);
	SigAppearanceOptions m_opt;
protected:
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnChanged();
	afx_msg void OnBrowseGraphic();
	afx_msg void OnOpacityUp();
	afx_msg void OnOpacityDown();
	void AdjustOpacity(int delta);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg LRESULT OnComboSelChange(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
	void UpdatePreview();
	void ReloadCerts(const CString& selectThumb);
	void UpdateBrowseEnabled();
	const DigitalCertItem* m_pCert;
	CString m_reason;
	CString m_location;
	CAmdEdt_ComboBox m_graphic;
	CAmdEdt_Edit m_graphicText;
	CAmdEdt_Edit m_opacity;
	CAmdEdt_Slider m_opacitySlider;
	CAmdEdt_ImgBtn m_opacityUp;
	CAmdEdt_ImgBtn m_opacityDown;
	CAmdEdt_CheckBtn m_name, m_date, m_reasonChk, m_locationChk, m_labels, m_dn, m_logo;
	CAmdEdt_LoginButton m_browse;
	CAmdEdt_LoginButton m_ok;
	CAmdEdt_LoginButton m_cancel;
	CSigAppearanceCtrl m_preview;
};
