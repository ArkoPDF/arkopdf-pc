#pragma once

#include <vector>

#include "../resource.h"
#include "../dlg_widgets.h"
#include "opt_settings.h"
#include "opt_engine.h"



class CPDFOptimizeDlg : public CDialogEx, public optui::IOptSink
{
	DECLARE_DYNAMIC(CPDFOptimizeDlg)

public:
	enum { IDD = IDD_PDFOPTIMIZER };

	CPDFOptimizeDlg(const CString& csSrcPath, const CStringA& aPwd, CWnd* pParent = NULL);
	virtual ~CPDFOptimizeDlg();

	BOOL IsCompressSuccessed() const { return m_bSuccess; }

protected:
	
	virtual void OnProgress(int nPercent);
	virtual bool IsCancelled();

	
	enum UiState { UI_SETTINGS = 0, UI_PROGRESS, UI_RESULT };
	enum Overlay { OV_NONE = 0, OV_AUDIT, OV_CONFIRM };

	enum HitKind
	{
		HIT_NONE = 0,
		HIT_CLOSE,
		HIT_PRESET,
		HIT_NAV_CHECK,
		HIT_NAV_SELECT,
		HIT_BUTTON,
		HIT_CHECK,
		HIT_COMBO,
		HIT_SLIDER,
		HIT_POPUP_ITEM,
		HIT_POPUP_BG,
		HIT_ACK,
		HIT_TITLE
	};

	struct HitItem
	{
		CRect rc;
		int   nKind;
		int   nArg1;
		int   nArg2;
	};

	struct DlgMessage
	{
		enum { MSG_PROGRESS = WM_APP + 120, MSG_AUDIT_DONE, MSG_RUN_DONE };
	};

	
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL DestroyWindow();
	virtual void OnCancel();
	virtual void OnOK();
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg LRESULT OnMsgProgress(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMsgAuditDone(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMsgRunDone(WPARAM wParam, LPARAM lParam);
	afx_msg void OnEditAboveChanged();
	DECLARE_MESSAGE_MAP()

	
	void   Layout();
	void   PaintAll(Gdiplus::Graphics& g, const CRect& rcClient);
	void   DrawHeader(Gdiplus::Graphics& g);
	void   DrawPresets(Gdiplus::Graphics& g);
	void   DrawNav(Gdiplus::Graphics& g);
	void   DrawDetail(Gdiplus::Graphics& g);
	void   DrawAuditStrip(Gdiplus::Graphics& g);
	void   DrawFooter(Gdiplus::Graphics& g);
	void   DrawOverlay(Gdiplus::Graphics& g);
	void   DrawAuditOverlay(Gdiplus::Graphics& g, const CRect& rcPanel);
	void   DrawConfirmOverlay(Gdiplus::Graphics& g, const CRect& rcPanel);
	void   DrawProgress(Gdiplus::Graphics& g);
	void   DrawResult(Gdiplus::Graphics& g);
	void   DrawPopup(Gdiplus::Graphics& g);

	
	int    S(int nPx) const;					
	CRect  R(int l, int t, int r, int b) const;
	void   AddHit(const CRect& rc, int nKind, int a1 = 0, int a2 = 0);
	int    HitTest(CPoint pt) const;
	void   ActivateHit(int nHitIndex);
	void   UpdateSliderFromPoint(CPoint pt);
	void   OpenPopup(int nTarget);
	void   ClosePopup();
	void   UpdateEditPosition();
	void   DrawButton(Gdiplus::Graphics& g, const CRect& rc, const CString& csText,
		bool bPrimary, bool bDanger, bool bGhost, bool bEnabled, bool bHover);
	
	void   DrawCheckRow(Gdiplus::Graphics& g, const CRect& rcRow, int nCheckId,
		const CString& csTitle, const CString& csSub, bool bChecked, bool bEnabled,
		bool bAddHit = true);

	
	void   ApplySettingsToUi();
	void   InvalidateAnalysis(const CString& csWhy = CString());
	void   StartAudit();
	void   StartRun();
	void   FinishRun(int nStatus);
	void   RecalcLayoutMetrics();
	void   SyncEditAbove();
	CString BuildDestPath() const;
	CString Str(UINT nId) const;
	void   SetSelectedPreset(int nPreset);
	void   ToggleCheck(int nField);
	bool   GetCheck(int nField) const;
	static UINT AFX_CDECL WorkerProc(LPVOID pParam);

	
	CString		m_csSrc;
	CString		m_csSrcName;
	CStringA	m_aPwd;
	optui::OptSettings	m_settings;
	optui::OptSettings	m_defaults;
	optui::OptDocInfo	m_docInfo;

	int			m_nCat;
	UiState		m_uiState;
	Overlay		m_overlay;
	BOOL		m_bSuccess;

	
	BOOL		m_bAuditing;
	BOOL		m_bAudited;
	PDSDK_OptimizeAudit	m_audit;

	
	volatile LONG	m_bCancelRequested;
	volatile LONG	m_nProgressPosted;
	int			m_nPercent;
	int			m_nStage;
	CWinThread*	m_pWorker;
	BOOL		m_bWorkerAudit;
	int			m_nRunStatus;
	long long	m_nSizeBefore;
	long long	m_nSizeAfter;
	CString		m_csDest;
	CString		m_csError;

	
	BOOL		m_bConfirmAck;

	
	BOOL		m_bPopupOpen;
	int			m_nPopupTarget;		
	CRect		m_rcPopupAnchor;
	std::vector<CString> m_popupItems;

	
	int			m_nScroll;
	int			m_nScrollMax;
	int			m_nHoverHit;
	int			m_nPressedHit;
	BOOL		m_bDraggingSlider;
	BOOL		m_bDraggingTitle;
	CPoint		m_ptDragStart;
	BOOL		m_bHoverClose;

	
	float		m_fScale;
	CRect		m_rcClient;
	CRect		m_rcHeader;
	CRect		m_rcPresets;
	CRect		m_rcMain;
	CRect		m_rcNav;
	CRect		m_rcDetail;
	CRect		m_rcAudit;
	CRect		m_rcFooter;
	CRect		m_rcClose;
	CRect		m_rcTitle;
	CRect		m_rcPanel;			
	CRect		m_rcDetailClip;
	CRect		m_rcQualityTrack;	
	CRect		m_rcComboColor;		
	CRect		m_rcComboMono;
	CRect		m_rcComboDpi;
	std::vector<HitItem> m_hits;

	
	CAmdEdt_Edit m_edtAbove;
	CString		 m_csAboveOld;
	BOOL		 m_bSyncingEdit;
	HBRUSH		 m_hBgBrush;
};
