#pragma once
#include "resource.h"
#include "dlg_widgets.h"
#include "AmdEdtLoginDlg.h"

#define PER_PRINT_LOW			0x0001				
#define PER_PRINT_HIGHT			0x0002				
#define PER_PAGES_INSERT_DELET_ROTATE	0x0004		
#define PER_PAGES_EXTRACT		0x0008				
#define PER_MODIFY_FILLFORM_SIGN		0x0010		
#define PER_MODIFY_COMMENT_FILLFORM_SIGN	0x0020	
#define PER_CONTENT_COPY		0x0040				
#define PER_CONTENT_ACCESS		0x0080		

enum ENCRYPT_FLG { ENCRYPT_ALL = 0, ENCRYPT_NOMETA, ENCRYPT_ATTACHMENT_ONLY };

class CPasswordProtectionDlg;



class COpenPwdDlg : public CDialogEx
{
	DECLARE_DYNAMIC(COpenPwdDlg)

public:
	COpenPwdDlg(CWnd* pParent = nullptr);   
	virtual ~COpenPwdDlg();

	void SetFonts(CFont* pFontItem, CFont* pFontOpt, CFont* pFontNote) {
		m_pFontItem = pFontItem; m_pFontOpt = pFontOpt; m_pFontNote = pFontNote;
	}
	

	enum { IDD = IDD_PWDPROTECTIOIN_PWD};
	virtual BOOL DestroyWindow();
	void ShowNormal(BOOL bNotifyExpand);
	void Init(const CString& csPwd, int nCipher, ENCRYPT_FLG flag) 
	{
		m_csOpenPwd = csPwd; m_csConfirm = csPwd; m_nCipher = nCipher; m_eEncryptFlag = flag;
	}
	BOOL GetData(CString& csPwd, int& nCipher, ENCRYPT_FLG& flag);
	void GetPwdLabel(CString& csPwdLabel, CString& csConLabel) {
		m_csPwdLabel = csPwdLabel; m_csConLabel = csConLabel;
	}
	
protected:
	void DrawEditBound(CDC* pDC, CAmdEdt_Edit& edt, CAmdEdt_ImgBtn& btn);
	void OnClickeMask1();
	void OnClickeMask2();
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	
	afx_msg LRESULT OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	DECLARE_MESSAGE_MAP()

	HBRUSH m_hBg;
	CRect m_rcOpt;
BOOL m_bMin;
	int m_nMinH;
	int m_nMaxH;
	BOOL m_bClickMaskBtn;
	BOOL m_bClickMaskBtn2;

	CFont* m_pFontItem;
	CFont* m_pFontOpt;
	CFont* m_pFontNote;


	CAmdEdt_Edit m_edtPwd;
	CAmdEdt_Edit m_edtConfirm;
	CAmdEdt_ImgBtn m_btnMaskPwd;
	CAmdEdt_ImgBtn m_btnMaskConfirm;
	CAmdEdt_ComboBox m_cmbAlg;
	CAmdEdt_CheckBtn m_btnMetaData;

	CImgBtn m_btnMask;
	CImgBtn m_btnMask2;
	CImgBtn m_btnShowMoreOpt;

	IPDF_DIBitmap* m_pBmpMaskN;
	IPDF_DIBitmap* m_pBmpMaskHov;
	IPDF_DIBitmap* m_pBmpMaskSel;
	IPDF_DIBitmap* m_pBmpMaskSelHov;

	IPDF_DIBitmap* m_pBmpOptShow;
	IPDF_DIBitmap* m_pBmpOptHide;

	CString m_csPwdLabel;
	CString m_csConLabel;

	
	CString m_csOpenPwd;
	CString m_csConfirm;
	int		m_nCipher;
	int		m_nKeyBytes;
	ENCRYPT_FLG	m_eEncryptFlag;
};

class CPermPwdDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CPermPwdDlg)

public:
	CPermPwdDlg(CWnd* pParent = nullptr);   
	virtual ~CPermPwdDlg();

	void SetFonts(CFont* pFontItem, CFont* pFontOpt, CFont* pFontNote) {
		m_pFontItem = pFontItem; m_pFontOpt = pFontOpt; m_pFontNote = pFontNote;
	}
	

	enum { IDD = IDD_PWDPROTECTIOIN_PERM};
	
	virtual BOOL DestroyWindow();
	void ShowNormal(BOOL bNotifyExpand);

	void Init(const CString& csPwd, int nCipher, int nPerm, ENCRYPT_FLG flag)
	{
		m_csPermPwd = csPwd; m_csConfirm = csPwd; m_nCipher = nCipher; m_nPermission = nPerm;
		m_eEncryptFlag = flag;
	}
	BOOL GetData(CString& csPwd, int& nCipher, ENCRYPT_FLG& flag);
	DWORD GetPerm();
	void GetPwdLabel(CString& csPwdLabel, CString& csConLabel) {
		m_csPwdLabel = csPwdLabel; m_csConLabel = csConLabel;
	}
protected:
	void DrawEditBound(CDC* pDC, CAmdEdt_Edit& edt, CAmdEdt_ImgBtn& btn);
	void OnClickeMask1();
	void OnClickeMask2();
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	
	afx_msg LRESULT OnUserMsgComboSelChange(WPARAM wParam, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
	HBRUSH m_hBg;
	CRect m_rcOpt;
	BOOL m_bMin;
	int m_nMinH;
	int m_nMaxH;
	BOOL m_bClickMaskBtn;
	BOOL m_bClickMaskBtn2;
	CFont* m_pFontItem;
	CFont* m_pFontOpt;
	CFont* m_pFontNote;

	CAmdEdt_Edit m_edtPwd;
	CAmdEdt_Edit m_edtConfirm;
	CAmdEdt_ImgBtn m_btnMaskConfirm;
	CAmdEdt_ImgBtn m_btnMaskPwd;
	CAmdEdt_ComboBox m_cmbPrintAllow;
	CAmdEdt_ComboBox m_cmbModifyAllow;
	CAmdEdt_ComboBox m_cmbAlg;
	CAmdEdt_CheckBtn m_btnCopy;
	CAmdEdt_CheckBtn m_btnAccess;
	CAmdEdt_CheckBtn m_btnMetaData;

	CImgBtn m_btnMask;
	CImgBtn m_btnMask2;
	CImgBtn m_btnShowMoreOpt;

	IPDF_DIBitmap* m_pBmpMaskN;
	IPDF_DIBitmap* m_pBmpMaskHov;
	IPDF_DIBitmap* m_pBmpMaskSel;
	IPDF_DIBitmap* m_pBmpMaskSelHov;

	IPDF_DIBitmap* m_pBmpOptShow;
	IPDF_DIBitmap* m_pBmpOptHide;

	CString m_csPwdLabel;
	CString m_csConLabel;

	

	
	CString m_csPermPwd;
	CString m_csConfirm;
	int		m_nCipher;
	int		m_nKeyBytes;
	ENCRYPT_FLG	m_eEncryptFlag;
	DWORD m_nPermission;
};

class CPasswordProtectionDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CPasswordProtectionDlg)

public:
	CPasswordProtectionDlg(BOOL bSetPermMode, CWnd* pParent = nullptr);   
	virtual ~CPasswordProtectionDlg();
	void Init(IPDF_Document* pPDDoc);
	void SetCurSelBtn(int iSel);
	void Expand(int dy);
	CRect GetTitleRect();
	BOOL	m_bDocOpen;
	BOOL	m_bDocRestriction;
	
	BOOL	m_bPolicy;
	int		m_nCipher;
	ENCRYPT_FLG m_eEncryptFlag;
	
	BOOL	m_bUserPwdChanged;
	BOOL m_bOwnerPwdChanged;
	CString m_csUserPwd;
	CString m_csOwnerPwd;

	BOOL m_bIsOwner;
	IPDF_Document* m_pPDDoc;
	BOOL m_bSetPermMode;
	

	DWORD				m_nPermission;
	int m_nKeyBytes;



	CRect m_rcOpenPwdBtn;
	CRect m_rcPermBtn;
	int m_iBtnHov;
	int m_nCurSel;
	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;


	CFont m_fontItemTitle;
	CFont m_fontSubItem;
	CFont m_fontOpt;
	CFont m_fontNote;
	CRgn m_Rgn;

	COpenPwdDlg* m_pOpenPwdDlg;
	CPermPwdDlg* m_pPermPwdDlg;
	HBRUSH m_hBg;
	BOOL m_bInited;


	enum { IDD = IDD_PWDPROTECTION2 };

	virtual int DoModal();
protected:
	void InitSubDlgShow();
	void ShowSubDlg();
	void DrawProtectionModeBtns(Gdiplus::Graphics& g, IPDF_WindowsDevice* pWinDC);
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();
	
	

	virtual void OnOK();
	virtual void OnCancel();
	
	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);

	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);

	afx_msg void OnStnClickedStaticOpenPwd();
	afx_msg void OnStnClickedStaticPermPwd();
	DECLARE_MESSAGE_MAP()



private:
	void					EnableOK();
	CRect m_rcCloseBtn;
	BOOL m_bClickCloseBtn;
	BOOL m_bHoverCloseBtn;

};























class CPDFPT_DlgPassword : public CDialogEx
{
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0; }
	
public:
	CPDFPT_DlgPassword(CWnd* pParent = NULL);   
	void Init(CString csPath, CString csFileName, CString csTip1, CString csTip2);

	void OnClickeMask1();
	BOOL m_bPermDlg;
	BOOL m_bShowMaskDlg;
	
		
	enum { IDD = IDD_PASSWORD };
	CString	m_csPassword;
	



	
	
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	
	virtual BOOL DestroyWindow();
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);

protected:
	CString m_csTitle;
	CString  m_csFileName;
	CString m_csFilePath;
	CString m_csTip1;
	CString m_csTip2;
	
	CAmdEdt_Edit m_edtPwd;
	CImgBtn m_btnMask;
	CAmdEdt_ImgBtn m_btnMaskPwd;
	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;

	
	IPDF_DIBitmap* m_pBmpIcon;
	BOOL m_bClickMaskBtn;





	CRect m_rcTitleBar;
	CRect m_rcCloseBtn;
	BOOL m_bClickCloseBtn;
	BOOL m_bHoverCloseBtn;
	BOOL m_bInValidPwd;
	CRect m_rcEditBound;

	HBRUSH m_hBg;
	
	
	void DrawEditBound(CDC* pDC, CAmdEdt_Edit& edt, CAmdEdt_ImgBtn& btn);
	
	virtual BOOL OnInitDialog();
	
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnBnClickedOk();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);

};



class CAmdEdt_PwdExistDlg : public CDialogEx
{
	virtual ULONG GetGestureStatus(CPoint ptTouch) { return 0; }
	
public:
	CAmdEdt_PwdExistDlg(CWnd* pParent = NULL);   
	
	
		
	enum { IDD = IDD_EXISTSECURITY_PROMPT};
	CString	m_csPassword;
	



	
	
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
	
	virtual BOOL DestroyWindow();
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	
protected:
	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;
	IPDF_DIBitmap* m_pBmpIcon;
	CRect m_rcCloseBtn;
	BOOL m_bClickCloseBtn;
	BOOL m_bHoverCloseBtn;
	CString m_csTitle;
	CRect m_rcTitleBar;
	HBRUSH m_hBg;
	
	
	virtual BOOL OnInitDialog();
	
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnBnClickedOk();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
};