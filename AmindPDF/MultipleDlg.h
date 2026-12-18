#pragma once

#include <afxtempl.h>   

#include "AmdEdtLoginDlg.h"
#include "dlg_widgets.h"
class CMutiDlg_FileListWnd;
class CMultiDlgListItem;
#define MSG_ENUMFILE_FINISH WM_USER + 100

#define TIMER_NEXT_FILE 0
#define TIMER_QUERY_PROG 1

#define		PRG_SEG_UPLOAD			20
#define		PRG_SEG_CONV_SUCCESS	80
#define		PRG_SEG_CONV_DWONLOADED	100

#define		TYPE_BATCH_CONV		1
#define		TYPE_BATCH_CREAT	2
#define		TYPE_BATCH_OCR		3
#define		TYPE_BATCH_BG		4
#define		TYPE_BATCH_WM		5
#define		TYPE_BATCH_HF		6
#define		TYPE_BATCH_BATES	7
#define		TYPE_BATCH_COMBIN	8
#define		TYPE_BATCH_SPLIT	9
#define		TYPE_BATCH_COMPRESS	10
#define		TYPE_BATCH_DOUBLELAYER	11
class CConvProg;



class CMultiplDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CMultiplDlg)

public:
	CMultiplDlg(CWnd* pParent = nullptr);   
	virtual ~CMultiplDlg();

	void SetPageDesigner(IPDF_PageDesigner* pDesigner) { m_pDesigner = pDesigner; }
	int GetCurPos() { return m_nCurPos; }
	float GetOneFilePercentPos();
	void SetOpenedFile(CString cs) { m_csOpenedFile = cs; }
	BOOL NeedOpenDestFile() { return m_bNeedOpenFile; }
	CString GetOpenDestFile() { return m_csTarget; }
	
	BOOL ShouldOpenResults() const { return m_bOpenResultsAfterClose; }
	const CStringArray& GetOpenResults() const { return m_arrOpenResultsAfterClose; }
	
	
	enum { IDD = IDD_MUTIPLE};
	
	CString m_csOp;
	CString m_csDestExt;
	int m_nBatchType;
	int m_nCurPos;

	CString m_csTitle;
	CString m_csOpTitle;
	CString m_csConvMessage;
	CString m_csMaxWhat;
	CString m_csOpenedFile;

	
	void SetAutoInfo(const CStringArray& arrSrc, const CString& csTargetFolder,
		BOOL bAllIntoOne, BOOL bDestPathSameAsSrc, const CString& csSrcType) {
		m_bAuto = TRUE;
		m_csSrc.Append(arrSrc);
		m_csTarget = csTargetFolder; m_bAllIntoOne = bAllIntoOne; m_bDestPathSameAsSrc = bDestPathSameAsSrc;
		m_csSrcType = csSrcType;
	}
	void EnumFile();
protected:
	BOOL m_bNeedOpenFile;
	CTypedPtrArray<CPtrArray, IPDF_DIBitmap*> m_lsIcons;
	CWinThread* m_pEnumFolderThread;
	CAmdEdt_LoginButton m_btnOK;
	CAmdEdt_LoginButton m_btnCancel;
	CAmdEdt_CheckBtn m_chckSameFolder;
	CAmdEdt_ComboBox m_cmbFormat;
	CAmdEdt_ComboBox m_cmbOcrLang;
	CStatic m_areaOcrLang;
	CStatic m_staticOcrLang;
	CStringArray m_arrOcrLangTags;
	CArray<BOOL, BOOL> m_arrOcrLangInstalled;
	int m_nOcrLangSel = 0;              
	BOOL m_bOcrFillingCombos = FALSE;
	BOOL m_bOcrLangInstalling = FALSE;
	BOOL m_bOcrLangInstallCanceled = FALSE;
	CWinThread* m_pOcrLangThread = nullptr;
	CString m_csOcrLangInstallTag;
	CString m_csOcrLangInstallName;
	CString m_csDlLang;
	CString m_csDlRange;
	CAmdEdt_Edit m_edtMax;
	CAmdEdt_ImgBtn m_btnAddFile;

	CAmdEdt_Edit m_edtFolder;
	CAmdEdt_ImgBtn m_btnBrowse;
	CAmdEdt_RotateProgress m_prg;


	CMutiDlg_FileListWnd* m_pWndList;


	CFont m_fontOperation;
	CFont m_fontDesc;
	CFont m_fontCurProg;

	CPoint m_ptLBtnDown;
	HBRUSH m_hBg;
	CRect m_rcCloseBtn;
	BOOL m_bClickCloseBtn;
	BOOL m_bHoverCloseBtn;

	int m_nTitleHeight;
	int m_nFrameWidth;
	BOOL m_bNCHovering;
	BOOL m_bNCTracking;
	BOOL m_bNcLBtnDown;
	CRgn m_Rgn;

	CRect m_rcAddFileBtn;
	CRect m_rcAddFileDropBtn;
	int m_iHoveringBtn;

	BOOL m_bFinished;
	CRect m_rcOpenOutputBtn;
	BOOL m_bInOpenOutputBtn;

	
	CFont m_fontTitleBar;
	CString m_csCurTitle;
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMsgEnumFileFinish(WPARAM wParam, LPARAM lParam);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	DECLARE_MESSAGE_MAP()

public:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	afx_msg void OnNcPaint();
	afx_msg void OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp);
	afx_msg LRESULT OnNcHitTest(CPoint point);
	afx_msg BOOL OnNcActivate(BOOL bActive);
	afx_msg void OnNcLButtonDblClk(UINT nHitTest, CPoint point);
	afx_msg void OnNcLButtonDown(UINT nHitTest, CPoint point);
	afx_msg void OnNcLButtonUp(UINT nHitTest, CPoint point);
	afx_msg void OnNcRButtonUp(UINT nHitTest, CPoint point);
	afx_msg void OnNcRButtonDown(UINT nHitTest, CPoint point);
	afx_msg void OnNcMouseMove(UINT nHitTest, CPoint point);
	afx_msg void OnNcMouseHover(UINT nFlags, CPoint point);
	afx_msg void OnNcMouseLeave();
	afx_msg BOOL OnNcCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnBnClickedAddFiles();
	afx_msg void OnBnClickedOpenFolder();
	afx_msg void OnBnClickedBrowse();
	afx_msg LRESULT OnSelchangeCombo(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnOcrLangPicked(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnOcrLangInstallDone(WPARAM wParam, LPARAM lParam);

	afx_msg void OnBnClickedCheckSamePath();
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	void InitTitleBar();
	void InitFormatCombo();
	void DrawEditBound(CDC* pDC, CAmdEdt_Edit& edt, CAmdEdt_ImgBtn& btn);
	void OnNextFile();
	void InvalidateItem(int iItem);
	
	CUIntArray m_arrResults;
	int m_iCurFile;

	CStringA m_csTaskID;
	CStringA m_csDownloadUrl;
	CWinThread* m_pConvThread;
	BOOL m_bExitThread;
	BOOL m_bCancelling;
	BOOL m_bConvErrShown;
	float m_fVirPos;
	CConvProg* m_pConvProg;
	CStringArray m_arrCreateSrc;
	CStringArray m_arrCreateDest;
	CStringArray m_arrCreateTitle;

	CMapStringToString m_mapPwd;


	IPDF_DIBitmap* m_pBmpNoFile;
	IPDF_DIBitmap* m_pBmpAddBtn;
	IPDF_DIBitmap* m_pBmpOpen;
	CStringArray m_arrDestFolder;
	CStringArray m_arrDestFileName;
	CString m_csOpenOutput;
	IPDF_PageDesigner* m_pDesigner;
	BOOL m_bCreateIntoOne;
	BOOL m_bOCREdit;
	int m_nSplitType;
	int m_nPageDesignMode;
	int m_nCmprsMode;

	
	BOOL m_bAuto;
	CStringArray m_csSrc;
	BOOL m_bAllIntoOne;
	BOOL m_bDestPathSameAsSrc;
	CString m_csTarget;
	BOOL m_bOpenResultsAfterClose;
	CStringArray m_arrOpenResultsAfterClose;
	CString m_csSrcType;
	
	void AddFolder();
public:
	
	BOOL IsExitRequested() const { return m_bExitThread; }
	
	BOOL IsOcrLangInstallCanceled() const { return m_bOcrLangInstallCanceled; }
	void DoPDFtoOther();
	void DoLocalOcrOne(LPCWSTR csFile, CMultiDlgListItem* pItem);
	void BuildOcrLanguageUi();
	void FillOcrLangCombo(const CString& csSelectTag);
	void StartOcrLangInstall(int nItem);
	void RunOcrLangInstall();
	void BuildDoubleLayerUi();
	void DoDoubleLayer();
	void DoDoubleLayerOne(const CString& csFile, CMultiDlgListItem* pItem);
	void DoDoubleLayerMerge();
	bool RunDoubleLayerFile(const CString& csSrc, const CString& csDst, CString& csErr);
	
	void DrawOcrSideCard(Gdiplus::Graphics& g);
	void DrawOcrStatCard(Gdiplus::Graphics& g);

	void DoOperat_OnePDF2Other(LPCWSTR csFile, void* pThis, int iFile);
	void DoCreatePDF();
	void DoOfdtoPDF(LPCWSTR csFile);
	void DoPDFtoImg(LPCWSTR csFile, LPCWSTR lpszDestFolder, int nPngOrJpg);

	void DoPageDesign();
	void DoPageDesign_OnePDF(LPCWSTR csFile);
	void DownloadFile();
	BOOL DownloadConvFile(LPCTSTR pszJobId, LPCTSTR pszSrvFileName);



	void DoCombine();
	void DoSplit();
	void DoOperat_SplitOne(LPCWSTR csFile);
	void DoCompress();
	void DoOperat_CompressOne(LPCWSTR csFile);

	void DoOperat_AddBg(LPCWSTR csFile, void* pThis);
	void DoOperat_UpdateBg(LPCWSTR csFile, void* pThis);
	void DoOperat_RemoveBg(LPCWSTR csFile, void* pThis);
	void DoOperat_AddWm(LPCWSTR csFile, void* pThis);
	void DoOperat_UpdateWm(LPCWSTR csFile, void* pThis);
	void DoOperat_RemoveWm(LPCWSTR csFile, void* pThis);
	void DoOperat_AddHf(LPCWSTR csFile, void* pThis);
	void DoOperat_UpdateHf(LPCWSTR csFile, void* pThis);
	void DoOperat_RemoveHf(LPCWSTR csFile, void* pThis);
	void DoOperat_AddBates(LPCWSTR csFile, void* pThis);
	void DoOperat_UpdateBates(LPCWSTR csFile, void* pThis);
	void DoOperat_RemoveBates(LPCWSTR csFile, void* pThis);
	void FinishOpeation();
	void PostConvErro();
	void PostConvProgress(int nPos);
	void PostOneFileProgress(float fPos);
	void OnFileConvState(int nState);
};

