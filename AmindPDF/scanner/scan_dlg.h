#pragma once

#include <vector>
#include <memory>
#include <gdiplus.h>

#include "../resource.h"
#include "../dlg_widgets.h"
#include "scan_types.h"
#include "scan_session.h"

class CAmindPDFDoc;
class iAmdEdt_Document;



class CScannerDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CScannerDlg)

public:
	enum { IDD = IDD_SCANNER };

	explicit CScannerDlg(CWnd* pParent = NULL);
	virtual ~CScannerDlg();

protected:
	enum UiState
	{
		UI_SETTINGS = 0,
		UI_SCANNING,
		UI_MORE,
		UI_BUILDING,
		UI_DONE,
		UI_ERROR
	};

	enum ComboId
	{
		CMB_NONE = 0,
		CMB_DEVICE,
		CMB_SOURCE,
		CMB_COLOR,
		CMB_DPI,
		CMB_PAPER,
		CMB_QUALITY
	};

	enum HitKind
	{
		HIT_NONE = 0,
		HIT_CLOSE,
		HIT_REFRESH,
		HIT_COMBO,
		HIT_CHECK_DRIVERUI,
		HIT_CHECK_DUPLEX,
		HIT_CHECK_MORE,
		HIT_CHECK_KEEP,
		HIT_OUT_NEW,
		HIT_OUT_APPEND,
		HIT_CANCEL,
		HIT_SCAN,
		HIT_CANCEL_SCAN,
		HIT_MORE_FINISH,
		HIT_MORE_CONTINUE,
		HIT_BUILD_CANCEL,
		HIT_DONE_LATER,
		HIT_DONE_SAVE,
		HIT_ERR_CLOSE,
		HIT_ERR_RETRY,
		HIT_POPUP_BG,
		HIT_POPUP_ITEM,
		HIT_TITLE,
		HIT_SCROLLBAR
	};

	struct HitItem
	{
		CRect	rc;
		int		kind;
		int		a1;
		int		a2;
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
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg LRESULT OnScanEvent(WPARAM wParam, LPARAM lParam);
	afx_msg void OnCustomSizeChanged();

	DECLARE_MESSAGE_MAP()

private:
	
	int	S(int nPx) const;
	CRect R(int l, int t, int r, int b) const;
	Gdiplus::RectF ToRcF(const CRect& rc) const;

	
	UiState m_state;
	scan::Settings m_settings;
	scan::DeviceCaps m_caps;
	std::vector<scan::Page> m_pages;

	bool m_bDetecting;
	bool m_bProbing;
	bool m_bProbeTimedOut;
	bool m_bDetectSlow;
	DWORD m_detectStart;
	bool m_bHasDetected;
	bool m_bScanningDone;
	int m_currentPage;
	DWORD m_scanStart;
	DWORD m_scanElapsed;
	std::vector<scan::Page> m_lastPages;

	int m_outputMode;		
	bool m_bAppendAllowed;
	CString m_appendDocName;
	int m_appendOldCount;
	iAmdEdt_Document* m_pAppendDoc;
	iAmdEdt_Document* m_pNewDoc;

	int m_buildPercent;
	int m_buildStage;
	bool m_buildHasBw;
	bool m_bBuildCancelByUser;
	DWORD m_buildStart;

	int m_donePages;
	long long m_doneBytes;
	DWORD m_doneElapsed;

	int m_errorCode;
	bool m_errorDuringBuild;
	bool m_bCancelToMore;
	bool m_bMoreKeep;

	CString m_tempDir;
	std::shared_ptr<scan::UiNotifier> m_notify;
	std::shared_ptr<scan::DetectTask> m_detect;
	std::shared_ptr<scan::ScanSession> m_scan;
	std::shared_ptr<scan::BuildTask> m_build;

	CString m_toast;
	DWORD m_toastUntil;

	
	int m_comboOpen;
	CRect m_rcComboAnchor;
	std::vector<CString> m_comboItems;
	std::vector<int> m_comboValues;
	int m_comboSel;

	
	CRect m_rcClient;
	CRect m_rcHeader;
	CRect m_rcBody;
	CRect m_rcFooter;
	CRect m_rcClose;
	CRect m_rcTitle;
	CRect m_rcScannerSec;
	CRect m_rcInputSec;
	CRect m_rcOutputSec;
	CRect m_rcDeviceRow;
	CRect m_rcDeviceCombo;
	CRect m_rcRefresh;
	CRect m_rcStatusLine;
	CRect m_rcCheckDriver;
	CRect m_rcDriverNote;
	CRect m_rcEmpty;
	CRect m_rcWarnNote;
	CRect m_rcDetectingNote;
	CRect m_rcSourceRow;
	CRect m_rcSourceCombo;
	CRect m_rcDuplexRow;
	CRect m_rcCheckDuplex;
	CRect m_rcColorRow;
	CRect m_rcColorCombo;
	CRect m_rcDpiRow;
	CRect m_rcDpiCombo;
	CRect m_rcPaperRow;
	CRect m_rcPaperCombo;
	CRect m_rcCustomRow;
	CRect m_rcQualityRow;
	CRect m_rcQualityCombo;
	CRect m_rcContinuousRow;
	CRect m_rcCheckContinuous;
	CRect m_rcCustomW;
	CRect m_rcCustomH;
	CRect m_rcCardNew;
	CRect m_rcCardAppend;
	CRect m_rcAppendChip;
	CRect m_rcBtnCancel;
	CRect m_rcBtnScan;
	CRect m_rcBtnMain1;
	CRect m_rcBtnMain2;
	CRect m_rcPageList;
	int m_nContentH;
	int m_nScroll;
	int m_nScrollMax;
	bool m_bScrollDrag;
	int m_nScrollDragY;
	CPoint m_ptLastMouse;

	std::vector<HitItem> m_hits;
	int m_nHoverHit;
	int m_nPressedHit;
	bool m_bDraggingTitle;

	float m_fScale;
	HBRUSH m_hBgBrush;

	CAmdEdt_Edit m_edtCustomW;
	CAmdEdt_Edit m_edtCustomH;

	
	CString Str(UINT nId) const;
	CString ColorName(int mode) const;
	CString SourceName(int source) const;
	CString PaperName(int paper) const;
	CString QualityName(int quality) const;
	CString StatusLine() const;
	CString PageInfo(const scan::Page& page) const;
	CString AppendReason() const;
	long long PagesBytes() const;

	
	void LoadSettings();
	void SaveSettings();
	void ResetSettingsForNextBatch();
	void InitAppendTarget();
	void StartDetect();
	void ResizeForState();
	void SetState(UiState state);

	
	int ScannerSectionHeight() const;
	int InputSectionHeight() const;
	int OutputSectionHeight() const;
	int MeasureSettingsContent() const;
	void Relayout();
	void UpdateEditControls();
	void AddHit(const CRect& rc, int kind, int a1 = 0, int a2 = 0);
	int HitTest(const CPoint& pt) const;
	bool IsHovered(const CRect& rc) const;

	void PaintAll(Gdiplus::Graphics& g, const CRect& rcClient);
	void DrawSettings(Gdiplus::Graphics& g);
	void DrawScanning(Gdiplus::Graphics& g);
	void DrawMore(Gdiplus::Graphics& g);
	void DrawBuilding(Gdiplus::Graphics& g);
	void DrawDone(Gdiplus::Graphics& g);
	void DrawError(Gdiplus::Graphics& g);
	void DrawHeader(Gdiplus::Graphics& g, const CString& title, bool danger);
	void DrawFooter(Gdiplus::Graphics& g);
	void DrawSectionCard(Gdiplus::Graphics& g, const CRect& rc);
	void DrawSectionHead(Gdiplus::Graphics& g, const CRect& rc, int icon,
		const CString& title, const CString& right);
	void DrawRowSeparator(Gdiplus::Graphics& g, const CRect& rcRow);
	void DrawRowLabel(Gdiplus::Graphics& g, const CRect& rcRow, const CString& label);
	void DrawCombo(Gdiplus::Graphics& g, const CRect& rc, const CString& text,
		bool enabled, bool hover);
	void DrawButton(Gdiplus::Graphics& g, const CRect& rc, const CString& text,
		bool primary, bool compact, bool enabled, int iconId = -1, bool hover = false);
	void DrawCheckLine(Gdiplus::Graphics& g, const CRect& rc, const CString& text,
		bool on, bool enabled);
	void DrawNote(Gdiplus::Graphics& g, const CRect& rc, const CString& text,
		bool warn, int iconId);
	void DrawPopup(Gdiplus::Graphics& g);
	void DrawToast(Gdiplus::Graphics& g);

	
	void OpenCombo(int id, const CRect& anchor);
	void CloseCombo();
	void SelectComboItem(int index);
	bool ComboData(int id, std::vector<CString>& items, std::vector<int>& values, int& sel) const;
	bool DeviceControlsEnabled() const;
	bool ScanEnabled() const;
	void ActivateHit(int nIndex);
	void StartScan(bool keepPages);
	void StartBuild();
	void CancelBuild();
	void CloseDialog();
	void NormalizeSettingsToCaps();
	void ShowToast(const CString& text);

	CString BuildStageText() const;
	CString BuildStageTextForMerge() const;
	CString BuildPercentText() const;
	CString ErrorTitle() const;
	CString ErrorLead() const;
	CString DoneTitle() const;
	CString DoneLead() const;
	CString DoneDocLine() const;
	CString DoneDocSizeLine() const;
	CString DoneNote() const;

	void PrepareTempDir();
	void CleanupTemp();
	void CleanupOldTemp();
};
