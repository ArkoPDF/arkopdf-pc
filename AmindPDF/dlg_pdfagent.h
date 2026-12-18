#pragma once

#include <vector>
#include <shellapi.h>

namespace Gdiplus { class Graphics; }

#include "WXLogingDlg.h"
#include "dlg_widgets.h"
#include "ExternalModule/json/include/json/json.h"
class CPDFAgent_TalkItem
{
public:
	enum Kind
	{
		KindUser,
		KindAssistant,
		KindStep,
		KindSuccess,
		KindWarning,
		KindError,
		KindLinkFile,
		KindLinkFolder,
		KindTyping,
	};

	CPDFAgent_TalkItem()
		: m_clrBg(RGB(255, 255, 255)), m_bShowLeft(FALSE),
		  m_kind(KindAssistant), m_nLinkAction(0),
		  m_bLayoutDirty(TRUE), m_nContentW(0), m_nContentH(0),
		  m_nBubbleW(0), m_nBubbleH(0)
	{
	}
	~CPDFAgent_TalkItem(){}

	void SetRect(CRect rc) { m_rect = rc; }
	void SetText(const CString& cs) { m_csText = cs; m_bLayoutDirty = TRUE; }
	CString GetText() const { return m_csText; }
	void SetBgClr(COLORREF clr) { m_clrBg = clr; }
	void DrawItem(CDC* pDC, int nOffsetY);
	void CalcSize(CDC* pDC, CRect rc, int& w, int & h);
	void SetLeft(BOOL bLeft) { m_bShowLeft = bLeft; }
	BOOL IsShowLeft() { return m_bShowLeft; }
	CRect GetRect() { return m_rect; }

	void SetKind(Kind kind) { m_kind = kind; m_bLayoutDirty = TRUE; }
	Kind GetKind() const { return m_kind; }

	void SetToolState(const CString& csTool, const CString& csState)
	{
		m_csTool = csTool;
		m_csState = csState;
		m_bLayoutDirty = TRUE;
	}
	CString GetTool() const { return m_csTool; }

	void SetBodyTitle(const CString& csTitle)
	{
		m_csTitle = csTitle;
		m_bLayoutDirty = TRUE;
	}

	
	void SetLinkAction(int nAction, const CString& csPath)
	{
		m_nLinkAction = nAction;
		m_csLinkPath = csPath;
		m_bLayoutDirty = TRUE;
	}
	int GetLinkAction() const { return m_nLinkAction; }
	CString GetLinkPath() const { return m_csLinkPath; }

protected:
	struct Run
	{
		CString text;
		bool bold;
		bool italic;
		bool code;
		bool link;
		CString href;
		float size;

		Run() : bold(false), italic(false), code(false), link(false), size(0) {}
	};

	struct Piece
	{
		CString text;
		bool bold;
		bool italic;
		bool code;
		bool link;
		CString href;
		int x;
		int w;
		float size;

		Piece() : bold(false), italic(false), code(false), link(false),
		          x(0), w(0), size(0) {}
	};

	struct Line
	{
		std::vector<Piece> pieces;
		int h;
		Line() : h(0) {}
	};

	void _ParseRuns();
	void _Layout(CDC* pDC, int nMaxWidth);
	int _MeasureRun(CDC* pDC, const Run& run, const CString& text);

	CRect m_rect;
	COLORREF m_clrBg;
	CString m_csText;
	BOOL m_bShowLeft;
	Kind m_kind;
	int m_nLinkAction;
	CString m_csLinkPath;
	CString m_csTool;
	CString m_csState;
	CString m_csTitle;

	std::vector<Run> m_runs;
	std::vector<Line> m_lines;
	bool m_bLayoutDirty;
	int m_nContentW;
	int m_nContentH;
	int m_nBubbleW;
	int m_nBubbleH;
};


class CPDFAgent_TalkList : public CWnd
{
public:
	CPDFAgent_TalkList() { m_nOffsetY = 0; m_nTotalHeight = 0; }
	~CPDFAgent_TalkList() {}
	
	void LayoutItems();
	void ScrollToBottom();
	void AddItem(const CString& csText, BOOL bShowLeft);
	void AddLinkItem(const CString& csText, int nAction, const CString& csPath);
	void AddStepItem(const CString& csTool, const CString& csSummary);
	void AddStatusItem(const CString& csTitle, const CString& csBody, bool bError);
	void AddErrorItem(const CString& csText);
	int GetListHeight();
	int GetItemCount() { return m_arrItems.GetSize(); }
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnDropFiles(HDROP hDrop);

	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	DECLARE_MESSAGE_MAP()
protected:
	CTypedPtrArray<CPtrArray, CPDFAgent_TalkItem*> m_arrItems;
	CFont m_fontText;
	int m_nOffsetY;
	int m_nTotalHeight;

};


#define WM_FINISH_SRV_CMD	WM_USER + 100
#define WM_AGENT_CONFIRM	WM_USER + 101
#define WM_AGENT_STEP		WM_USER + 102
#define WM_APP_AGENT_RESET_EDIT (WM_APP + 3)
#define WM_AGENT_PICK_FOLDER (WM_USER + 103)
#define WM_AGENT_ARTIFACT (WM_APP + 11)
class CAmindPDFDoc;

class CPDFAgentDlg : public CDialogEx
{
public:
	CPDFAgentDlg(CWnd* pParent = nullptr);   
	virtual ~CPDFAgentDlg();
	CRect m_rcShow;
	
	
	enum { IDD = IDD_PDFAGENT};
	
	CString GetCmdText();
	void ClearCmdText();

	
	void SetDocPages(int nPages) { m_nDocPages = nPages; Invalidate(); }
	void SetDocContext(const CString& csDocName);
	void SetDocContextFromDoc(CAmindPDFDoc* pDoc);
	
	
	CString GetPendingCmd() const { return m_csPendingCmd; }
	int GetPendingPages() const { return m_nPendingPages; }
	BOOL IsSourceConfirmed() const { return m_bSourceConfirmed; }
	CString GetPendingCwd() const { return m_csPendingCwd; }
	CString GetPendingOpenFile() const { return m_csPendingOpenFile; }
	CString GetPendingDesktop() const { return m_csPendingDesktop; }
	CString GetPendingDocuments() const { return m_csPendingDocuments; }
	const std::vector<CString>& GetPendingAttachments() const { return m_arrPendingAttachments; }
	const std::vector<CString>& GetPendingAttachmentLabels() const { return m_arrPendingAttachmentLabels; }
	
	void SetAgentError(const CString& csErr) { m_csAgentErr = csErr; }
	void SetAgentSummary(const CString& csSummary) { m_csAgentSummary = csSummary; }

	CAmdEdt_LoginEdit m_editCmd;

	CAmdEdt_ImgBtn m_btnOK;


	CRect m_rcClose;
	BOOL m_bInClose;
	HBRUSH m_hBgBrush;
	HBRUSH m_hEditBrush;
	bool m_bProcessing;
	bool m_bProcessDone;
	int m_nProcessAngle;
	int m_nDocPages;
	std::vector<CRect> m_arrSuggestionRects;
	std::vector<CString> m_arrSuggestionTexts;
	CString m_csDocContext;
	void ExtendDlg(int h);
	void ExtendList();
public:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual void OnOK();
	virtual void OnCancel();
	virtual void OnClose();
protected:
	void CalcTipWnd(int& w, int& h);
	
	void UpdateProgressRect(const CRect& rcListArea);
	virtual void DoDataExchange(CDataExchange* pDX);    
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	
	afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
	
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnDropFiles(HDROP hDrop);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnDestroy();
	afx_msg void OnEditChangeCmd();
	afx_msg LRESULT OnMsgFinishSrvCmd(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMsgAgentConfirm(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMsgAgentStep(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMsgAgentRunUi(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMsgAgentArtifact(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnResetAgentEdit(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnAgentPickFolder(WPARAM wParam, LPARAM lParam);
	afx_msg void OnEditCopy();
	afx_msg void OnEditPaste();
	afx_msg void OnEditCut();
	afx_msg LRESULT OnThemeChanged(WPARAM wParam, LPARAM lParam);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	DECLARE_MESSAGE_MAP()

	void StartParseCmd();
	void EndParseCmd();
	void EndParseAgent();
	CPDFAgent_TalkList* m_pItemList;
	int m_nCurListHeight;

	void RotateAIIcon();
	int m_nRotaeIconAngle;


	CWinThread* m_pSendThread;
	CString m_csAgentErr;
	CString m_csPendingCmd;   
	int m_nPendingPages;      
	BOOL m_bSourceConfirmed;
	CString m_csPendingCwd;
	CString m_csPendingOpenFile;
	CString m_csPendingDesktop;
	CString m_csPendingDocuments;
	CString m_csAgentSummary;
	std::vector<CString> m_arrArtifacts;

	
	
	std::vector<CString> m_arrAttachments;
	std::vector<CString> m_arrAttachmentLabels;
	std::vector<CString> m_arrPendingAttachments;
	std::vector<CString> m_arrPendingAttachmentLabels;
	CRect m_rcComposerBase;      
	CRect m_rcListBase;          
	CRect m_rcAttach;            
	std::vector<CRect> m_arrChipRects;
	std::vector<CRect> m_arrChipRemoveRects;
	std::vector<int> m_arrChipWidths;
	int m_nComposerExtraH;
	bool m_bDropEnabled;
	CToolTipCtrl m_tip;

	bool AddAttachment(const CString& csPath, bool bInsertToken);
	void AddAttachmentsFromHDROP(HDROP hDrop);
	void RemoveAttachment(size_t i);
	void ApplyComposerLayout();
	void PickAttachments();
	CString MakeAttachmentLabel(const CString& csBase);
	void InsertAttachmentTokens(const std::vector<CString>& labels);
	void RemoveAttachmentToken(const CString& csLabel);
	void ShowAttachmentAutocomplete();
	int ComputeAttachmentRows();
	void LayoutAttachmentChips();
	void RebuildTooltips();
	void DrawAttachmentChips(Gdiplus::Graphics& g, const CRect& rcBox,
	                         const CString& csFamily);

	IPDF_DIBitmap* m_pHandIcon;
	IPDF_DIBitmap* m_pAIIcon;
	IPDF_DIBitmap* m_pGoIcon;
	IPDF_DIBitmap* m_pGoIconCold;
	IPDF_DIBitmap* m_pClipIcon;   

	CRect m_rcProgTip;
	CString m_csProgTip;
};

struct _CmdItem {
	CStringA m_csCmdName;
	int m_iPage;
	CString m_csPageRange;
	BOOL m_bAllOpenedDoc;
	int m_nOddEven;
	CString m_csFindWhat;
	CString m_csReplace;
	CStringArray m_arrSrcPDF;
	CString m_csSavePath;
	
	float m_fZoomFactor;
	int m_nDisplayMode;
	int m_nZoomMode;
	int m_nCoverPage;
	
	CString m_csEditText;
	CString m_csFont;
	float m_nFontSize;
	COLORREF m_clrText;
	int m_nItalic;
	int m_nBold;
	int m_nAligin;
	int m_iEditTextStart;
	
	CString m_csWMText;
	CString m_csWMFile;
	CString m_csLayout;
	float m_fOpacity;
	float m_fScale;
	int  m_nTopOrBottom;
	
	int m_nSrcType;
	COLORREF m_clrBg;
	CString m_csBgFile;
	
	CString m_csTopLeft;
	CString m_csTopCenter;
	CString m_csTopRight;
	CString m_csHeaderLayout;
	CString m_csBottomLeft;
	CString m_csBottomCenter;
	CString m_csBottomRight;
	CString m_csFooterLayout;
	int m_nHeaderOrFooter;
	
	CString m_csPrefix;
	CString m_csSufix;
	CString m_csStartNumber;
	
	CString m_csQuestion;
	
	int m_nPosition;


	
	CString m_csPaper;
	float m_fPageWidth;
	float m_fPageHeight;
	int m_iInsertAt;

	
	BOOL m_bSameAsSrcFolder;
	CString m_csDest;

	

	
	
	BOOL m_bIntoOnePDF;
	
	
	int m_nRotaeAngle;
	
	CString m_csInsertFrom;
	CString m_csSrcPageRange;
	


	
	CString m_csSrcOpenPwd;
	CString m_csOpenPwd;
	CString m_csPerPwd;
	BOOL m_bComment;
	BOOL m_bCopyText;
	BOOL m_bInterForm;
	BOOL m_bExtactPages;
	BOOL m_bPrint;
	BOOL m_bEdit;
	
	CStringArray m_arrKeys;
	
	int m_nSplitMode;
	int m_nDestPageNum;
	float m_fDocSize;
	
	CString m_csCombinFileSrcType;

	
	
	

	
	CStringArray m_arrDestLan;

	
	


	_CmdItem()
	{
		m_iPage = -1;
		m_bAllOpenedDoc = FALSE; m_nOddEven = 0;
		m_fZoomFactor = 0.0f; m_nDisplayMode = 0;  m_nZoomMode = 0; m_nCoverPage = -1;
		m_nFontSize = -1.f; m_clrText = (DWORD)-1; m_nItalic = -1; m_nBold = -1; m_nAligin = 0; m_iEditTextStart = 0;
		m_fOpacity = -1.f; m_fScale = 1.f; m_nTopOrBottom = -1; m_nSrcType = 1; m_nHeaderOrFooter = 3;
		m_fPageWidth = 612.f; m_fPageHeight = 792.f; m_iInsertAt = 0; m_bSameAsSrcFolder = TRUE;
		m_bIntoOnePDF = FALSE; m_nRotaeAngle = -1;
		m_bComment = m_bCopyText = m_bInterForm = m_bExtactPages = m_bPrint = m_bEdit = FALSE;
		m_nSplitMode = 0; m_nDestPageNum = 1; m_fDocSize = 0.f;
		m_nPosition = -1;
	}

	CString m_csFormatCmd;
};

class CPDFAgentCmdParser
{
public:
	CPDFAgentCmdParser(){ m_bCloseAfterJob = FALSE; }
	~CPDFAgentCmdParser();
	BOOL Parse(const CStringA csJson);
	BOOL DoJob();

	CString m_csErroMsg;
	
	CString m_csResultMsg;
	
	
	BOOL m_bCloseAfterJob;

	CString GetFormatCmds();
	
	CString GetAllFormatCmds();
protected:
	CTypedPtrArray<CPtrArray, _CmdItem*> m_arrCmds;
public:
	BOOL ParseParm_Open(int iOp, Json::Value& op);
	BOOL ParseParm_Search(int iOp, Json::Value& op);
	BOOL ParseParm_AdvSearch(int iOp, Json::Value& op);
	BOOL ParseParm_Replace(int iOp, Json::Value& op);
	BOOL ParseParm_Edit(int iOp, Json::Value& op);
	BOOL ParseParm_AddBlankPage(int iOp, Json::Value& op);
	BOOL ParseParm_Convert(int iOp, Json::Value& op);
	BOOL ParseParm_DeletePages(int iOp, Json::Value& op);
	BOOL ParseParm_ExtactPages(int iOp, Json::Value& op);
	BOOL ParseParm_MovePages(int iOp, Json::Value& op);
	BOOL ParseParm_RotatePages(int iOp, Json::Value& op);
	BOOL ParseParm_InsertPages(int iOp, Json::Value& op);
	BOOL ParseParm_ReplacePages(int iOp, Json::Value& op);
	BOOL ParseParm_AddBackground(int iOp, Json::Value& op);
	BOOL ParseParm_ModifyBackground(int iOp, Json::Value& op);
	BOOL ParseParm_RemoveBackgound(int iOp, Json::Value& op);
	BOOL ParseParm_AddWatermark(int iOp, Json::Value& op);
	BOOL ParseParm_EditWatermark(int iOp, Json::Value& op);
	BOOL ParseParm_RemoveWatermark(int iOp, Json::Value& op);
	BOOL ParseParm_AddHeaderFooter(int iOp, Json::Value& op);
	BOOL ParseParm_ModifyHeaderFooter(int iOp, Json::Value& op);
	BOOL ParseParm_RemoveHeaderFooter(int iOp, Json::Value& op);
	BOOL ParseParm_AddBates(int iOp, Json::Value& op);
	BOOL ParseParm_RemoveBates(int iOp, Json::Value& op);
	BOOL ParseParm_AddPwd(int iOp, Json::Value& op);
	BOOL ParseParm_RemovePwd(int iOp, Json::Value& op);
	BOOL ParseParm_ModifyPwd(int iOp, Json::Value& op);
	BOOL ParseParm_SetPermission(int iOp, Json::Value& op);
	BOOL ParseParm_RemovePermisssion(int iOp, Json::Value& op);
	BOOL ParseParm_Redact(int iOp, Json::Value& op);
	BOOL ParseParm_Save(int iOp, Json::Value& op);
	BOOL ParseParm_SaveAs(int iOp, Json::Value& op);
	BOOL ParseParm_SplitPDF(int iOp, Json::Value& op);
	BOOL ParseParm_CombinPDF(int iOp, Json::Value& op);
	BOOL ParseParm_ExportImgs(int iOp, Json::Value& op);
	BOOL ParseParm_RemoveImgs(int iOp, Json::Value& op);
	BOOL ParseParm_TranslatePDF(int iOp, Json::Value& op);
	BOOL ParseParm_SummarizePDF(int iOp, Json::Value& op);
	BOOL ParseParm_MindmapPDF(int iOp, Json::Value& op);
	BOOL ParseParm_ChatPDF(int iOp, Json::Value& op);
	BOOL ParseParm_OCRPDF(int iOp, Json::Value& op);
	BOOL ParseParm_DoubleLayerPDF(int iOp, Json::Value& op);
	BOOL ParseParm_CompressPDF(int iOp, Json::Value& op);
	BOOL ParseParm_ComparePDF(int iOp, Json::Value& op);
	BOOL ParseParm_SignPDF(int iOp, Json::Value& op);
	BOOL ParseParm_DigitalSignPDF(int iOp, Json::Value& op);
	BOOL ParseParm_AddStamp(int iOp, Json::Value& op);
};
