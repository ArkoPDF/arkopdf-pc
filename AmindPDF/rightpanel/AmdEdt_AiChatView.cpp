#include "pch.h"
#include "arkopdf/Text.h"
#include "arkopdf/Log.h"
#include "arkopdf/Errors.h"
#include "arkopdf/Provider.h"
#include "AmdEdt_AiChatView.h"
#include "../AmindPDF.h"    
#include "../Amd_Language.h"
#include "../Translator.h"   
#include "../dlg_widgets.h"  
#include "../AuthCpp/CTokenStore.h"   
#include "../resource.h"    
#include "aipanel/AiPanelTheme.h"   
#include "aipanel/AiPlaceholderEdit.h"  
#include "aipanel/AiIconSet.h"      
#include "../SkinMgr/SkinMgr.h"
#include "../MainFrm.h"        
#include "../AmindPDFView.h"   
#include "../pdfview.h"
#include "../rightpanel.h"
#include "../AmindPDFDoc.h"    


static std::string U8c(const CString& cs)
{
	const CStringA a = AmdWToUtf8(cs);
	return std::string((LPCSTR)a, (size_t)a.GetLength());
}


static CString JsonStrW(const Json::Value& v, const char* pszKey)
{
	if (!v.isObject()) return CString();
	const Json::Value& x = v[pszKey];
	if (x.isString()) return AmdUtf8ToW(CStringA(x.asString().c_str()));
	return CString();
}


static const int kLangRowH = 26;



static CString LangTag(int iLang)
{
	LPCSTR psz = _LoadLanBCP47(iLang);
	return (psz != NULL) ? CString(psz) : CString();
}

static CString _AiText(UINT nId)
{
	return CAmdEdt_LanguageMgr::LoadString("AmindPDF", nId);
}

BEGIN_MESSAGE_MAP(CAmdEdt_AiChatView, CView)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_SHOWWINDOW()
	ON_WM_TIMER()
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
	ON_WM_MOUSEWHEEL()
	
	
	
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_AI_DONE, OnAiDone)
	ON_MESSAGE(WM_AI_UPLOADING, OnAiUploading)
	ON_MESSAGE(WM_AI_HISTORY, OnAiHistory)
	ON_MESSAGE(WM_AI_RENDER, OnAiRender)
	ON_MESSAGE(WM_AI_DELTA, OnAiDelta)
	ON_MESSAGE(WM_AMD_THEME_CHANGED, OnThemeChanged)
	



	
	ON_EN_CHANGE(CAmdEdt_AiChatView::kIdSource, OnEnSourceChange)
END_MESSAGE_MAP()

CAmdEdt_AiChatView::CAmdEdt_AiChatView()
	: m_pAmdEdtDoc(NULL)
	, m_nInputHeight(88)
	, m_nHeaderH(48)
	, m_bCloseHover(FALSE)
	, m_bBtnHover(FALSE)
	, m_bStopRequested(FALSE)
	, m_nStatusTextId(0)
	, m_nSpinPhase(0)
	, m_bSpinTimer(FALSE)
	, m_nMode(MODE_CHAT)
	, m_iLangTo(LANGUAGE_NAME_ENGLISH)
	, m_bHistoryLoading(FALSE)
	, m_pThreadHistory(NULL)
	, m_bBusy(FALSE)
	, m_pThread(NULL)
	, m_nSessionDocStamp(0)
	, m_nJobKind(0)
	, m_nJobMode(MODE_CHAT)
	, m_bJobOk(FALSE)
	, m_nJobErrCode(AmdApiOk)
	, m_dwJobStart(0)
	, m_bStreaming(FALSE)
	, m_lStreamCancel(0)
	, m_nHistoryGen(0)
	, m_nHistMsgsGen(0)
	, m_bRevealTimer(FALSE)
	, m_bNoticeIsWelcome(FALSE)
	, m_nNoticeMode(-1)
	, m_bLangChipHover(FALSE)
	, m_ptLangDown(0, 0)
	, m_nSourceH(180)
	, m_nSrcHover(kSrcHoverNone)
	, m_bForceDocSummary(FALSE)
	, m_clrBrEditBg(CLR_INVALID)
	, m_clrBrEditBgDis(CLR_INVALID)
{
	m_rcBtnClose.SetRectEmpty();
}

CAmdEdt_AiChatView::~CAmdEdt_AiChatView()
{
}

int CAmdEdt_AiChatView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1) {
		return -1;
	}

	CRect rcEmpty(0, 0, 0, 0);

	
	
	
	static const UINT kModeNameIds[MODE_COUNT] = {
		IDS_AI_MODE_CHAT, IDS_AI_MODE_CHAT_PDF, IDS_AI_MODE_SUMMARY, IDS_AI_MODE_MINDMAP
	};
	{
		CString csLabels[MODE_COUNT];
		for (int i = 0; i < MODE_COUNT; ++i) {
			csLabels[i] = _AiText(kModeNameIds[i]);
		}
		if (!m_segBar.Create(this, kIdSeg)) {
			return -1;
		}
		m_segBar.SetHost(this);
		m_segBar.SetLabels(csLabels, MODE_COUNT);
		m_segBar.SetCurrent((int)m_nMode);
	}

	
	
	
	if (!m_transcript.Create(this, 0)) {
		return -1;
	}
	m_transcript.SetHost(this);
	
	if (!m_wndMind.Create(WS_CHILD | WS_HSCROLL | WS_VSCROLL, rcEmpty, this, 0)) {
		return -1;
	}

	
	
	
	if (!m_edtInput.Create(
			WS_CHILD | WS_VISIBLE | WS_TABSTOP |
			ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN,
			rcEmpty, this, kIdInput)) {
		return -1;
	}

	




	if (!m_edtSource.Create(
			WS_CHILD | WS_TABSTOP | ES_MULTILINE | ES_AUTOVSCROLL | WS_VSCROLL,
			rcEmpty, this, kIdSource)) {
		return -1;
	}
	






	
	CFont* pFont = theApp.GetDlgFont();
	if (pFont != NULL) {
		











		LOGFONT lf;
		if (pFont->GetLogFont(&lf)) {
			const int nAbs = (lf.lfHeight < 0) ? -lf.lfHeight : lf.lfHeight;
			lf.lfHeight = -(nAbs + kEdtLineExtraPx);   
			if (m_fontEdtMulti.CreateFontIndirect(&lf)) {
				m_edtInput.SetFont(&m_fontEdtMulti);
				m_edtSource.SetFont(&m_fontEdtMulti);
			}
			





			lf.lfHeight = -(nAbs - kEdtHintSmallerPx);
			m_fontEdtHint.CreateFontIndirect(&lf);
		} else {
			
			m_edtInput.SetFont(pFont);
			m_edtSource.SetFont(pFont);
		}
	}

	






	m_edtSource.SetPlaceholder(_AiText(IDS_AI_SUM_PH), &m_fontEdtHint, &m_fontEdtMulti);

	
	
	
	ShowWelcome();

	
	








	{
		LANGID id = CAmdEdt_LanguageMgr::GetCurrrentLanguage();
		m_iLangTo = (id == 0) ? LANGUAGE_NAME_ENGLISH : (int)id;
	}
	{
		




		{
			CStringArray arrNames; std::vector<int> arrIds;
			BuildLangList(arrNames, arrIds);
			
			
			BOOL bFound = FALSE;
			for (size_t i = 0; i < arrIds.size(); ++i) {
				if (arrIds[i] == m_iLangTo) { bFound = TRUE; break; }
			}
			if (!bFound && !arrIds.empty()) {
				m_iLangTo = arrIds[0];
			}
		}
	}

	
	LoadChatHistory();

	SetMode(m_nMode);
	return 0;
}

void CAmdEdt_AiChatView::OnDestroy()
{
	
	
	
	if (m_bSpinTimer) {
		KillTimer(kIdSpinTimer);
		m_bSpinTimer = FALSE;
	}
	FlushPendingReveal(TRUE);   
	if (m_pThread != NULL) {
		



		m_lStreamCancel = 1;
		::WaitForSingleObject(m_pThread->m_hThread, 30000);
		m_pThread = NULL;
	}
	



	if (GetSafeHwnd() != NULL) {
		MSG msg;
		while (::PeekMessage(&msg, GetSafeHwnd(), WM_AI_DELTA, WM_AI_DELTA, PM_REMOVE)) {
			delete (CString*)msg.lParam;
		}
	}
	CView::OnDestroy();
}

void CAmdEdt_AiChatView::OnInitialUpdate()
{
	CView::OnInitialUpdate();
	ShowWelcome();
}

void CAmdEdt_AiChatView::AppendAsk(const CString& csAsk)
{
	
	if (m_nMode == MODE_MINDMAP) {
		return;
	}
	AmdAiTurnView t;
	t.csAsk = csAsk;
	t.bPending = TRUE;
	m_arrTurns[m_nMode].Add(t);
	RenderTranscript();
}

void CAmdEdt_AiChatView::SetLastAnswer(int nMode, const CString& csAnswer,
                                        const CArray<int, int>* pPages)
{
	







	if (nMode < 0 || nMode >= MODE_COUNT || nMode == MODE_MINDMAP) {
		return;
	}
	const int n = m_arrTurns[nMode].GetSize();
	if (n <= 0) {
		return;
	}
	m_arrTurns[nMode][n - 1].csAnswer = csAnswer;
	m_arrTurns[nMode][n - 1].bPending = FALSE;
	
	if (pPages != NULL) {
		
		std::vector<int>& v = m_arrTurns[nMode][n - 1].arrPages;
		v.clear();
		for (int k = 0; k < pPages->GetSize(); ++k) {
			v.push_back(pPages->GetAt(k));
		}
	}
	RenderTranscript();
}


static int ModeOfKind(const CString& csKind)
{
	if (csKind == _T("chat"))     return CAmdEdt_AiChatView::MODE_CHAT_PDF;
	if (csKind == _T("summary"))  return CAmdEdt_AiChatView::MODE_SUMMARY;
	if (csKind == _T("mindmap"))  return CAmdEdt_AiChatView::MODE_MINDMAP;
	return -1;
}


static CString AskLabelOfKind(const CString& csKind)
{
	if (csKind == _T("summary")) return CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AI_SUMMARY_GO);
	if (csKind == _T("mindmap")) return CAmdEdt_LanguageMgr::LoadString("AmindPDF", IDS_AI_MINDMAP_GO);
	return CString();
}








CString CAmdEdt_AiChatView::ChatHistoryPath()
{
	const CString csToken = CTokenStore::FilePath();
	if (csToken.IsEmpty()) {
		return CString();
	}
	const int nSlash = csToken.ReverseFind(_T('\\'));
	if (nSlash < 0) {
		return CString();
	}
	const CString csDir = csToken.Left(nSlash + 1);

	










	CString csTok, csEmail, csUserId;
	CTokenStore::Load(csTok, csEmail, csUserId);
	if (csUserId.IsEmpty()) {
		return csDir + _T("ai-chat.json");
	}
	return csDir + _T("ai-chat-") + csUserId + _T(".json");
}




















void CAmdEdt_AiChatView::OnAccountChanged()
{
	CString csTok, csEmail, csUserId;
	CTokenStore::Load(csTok, csEmail, csUserId);

	
	if (csUserId.IsEmpty() || csUserId == m_csAccountId) {
		AmdLogApi(csUserId.IsEmpty()
			? _T("ui: 收到登录广播，但会话文件里没有账号 id —— 不动面板（老格式？）")
			: _T("ui: 收到登录广播，还是同一个人 —— 不动面板"));
		return;
	}
	{
		CString cs;
		cs.Format(_T("ui: **换账号了** %s → %s —— 面板整体重置"),
		          m_csAccountId.IsEmpty() ? _T("(unknown)") : (LPCTSTR)m_csAccountId,
		          (LPCTSTR)csUserId);
		AmdLogApi(cs);
	}
	m_csAccountId = csUserId;

	m_csSessionId.Empty();
	m_csSessionDocPath.Empty();
	m_nSessionDocStamp = 0;
	m_csStaleSessionId.Empty();
	m_csHistoryDoc.Empty();
	m_csPdfChatReadyDoc.Empty();   
	m_arrHistMsgs.RemoveAll();
	m_arrHistory.RemoveAll();
	for (int i = 0; i < MODE_COUNT; ++i) {
		m_arrTurns[i].RemoveAll();
	}
	




	ClearNotice();
	m_nHistoryGen++;              
	m_bHistoryLoading = FALSE;
	m_pThreadHistory = NULL;

	LoadChatHistory();            
	RenderTranscript();
	if (m_nMode != MODE_CHAT) {
		RequestHistory();         
	}
}

void CAmdEdt_AiChatView::SaveChatHistory()
{
	





	const int n = m_arrTurns[MODE_CHAT].GetSize();
	if (n <= 0) {
		return;   
	}
	const CString csPath = ChatHistoryPath();
	if (csPath.IsEmpty()) {
		return;
	}

	Json::Value root(Json::objectValue);
	Json::Value arr(Json::arrayValue);
	const int nFrom = (n > 50) ? (n - 50) : 0;   
	for (int i = nFrom; i < n; ++i) {
		const AmdAiTurnView& t = m_arrTurns[MODE_CHAT][i];
		if (t.bPending || t.csAnswer.IsEmpty()) {
			continue;   
		}
		Json::Value o(Json::objectValue);
		o["ask"] = U8c(t.csAsk);
		o["answer"] = U8c(t.csAnswer);
		arr.append(o);
	}
	root["turns"] = arr;

	Json::FastWriter wt;
	const CStringA aBody(wt.write(root).c_str());
	try {
		CFile f;
		if (f.Open(csPath, CFile::modeCreate | CFile::modeWrite | CFile::shareExclusive)) {
			f.Write(aBody.GetString(), (UINT)aBody.GetLength());
			f.Close();
		}
	}
	catch (CFileException* e) { e->Delete(); }
}

void CAmdEdt_AiChatView::LoadChatHistory()
{
	const CString csPath = ChatHistoryPath();
	if (csPath.IsEmpty()) {
		return;
	}
	CStringA aBody;
	try {
		CFile f;
		if (!f.Open(csPath, CFile::modeRead | CFile::shareDenyNone)) {
			return;
		}
		const ULONGLONG ull = f.GetLength();
		
		if (ull == 0 || ull > 512 * 1024) {
			f.Close();
			return;
		}
		LPSTR p = aBody.GetBuffer((int)ull);
		f.Read(p, (UINT)ull);
		aBody.ReleaseBuffer((int)ull);
		f.Close();
	}
	catch (CFileException* e) { e->Delete(); return; }

	Json::Reader rd;
	Json::Value root;
	if (!rd.parse((LPCSTR)aBody, root) || !root.isObject()) {
		return;   
	}
	const Json::Value& arr = root["turns"];
	if (!arr.isArray()) {
		return;
	}
	const int nFrom = (arr.size() > 50) ? (int)(arr.size() - 50) : 0;
	for (Json::ArrayIndex i = (Json::ArrayIndex)nFrom; i < arr.size(); ++i) {
		if (!arr[i].isObject()) continue;
		AmdAiTurnView t;
		t.csAsk = JsonStrW(arr[i], "ask");
		t.csAnswer = JsonStrW(arr[i], "answer");
		t.bPending = FALSE;
		if (t.csAsk.IsEmpty() && t.csAnswer.IsEmpty()) continue;
		m_arrTurns[MODE_CHAT].Add(t);
	}
	
	for (int i = 0; i < m_arrTurns[MODE_CHAT].GetSize(); ++i) {
		AmdAiTurn u;
		u.csRole = _T("user");
		u.csContent = m_arrTurns[MODE_CHAT][i].csAsk;
		m_arrHistory.Add(u);
		AmdAiTurn a;
		a.csRole = _T("assistant");
		a.csContent = m_arrTurns[MODE_CHAT][i].csAnswer;
		m_arrHistory.Add(a);
	}
	while (m_arrHistory.GetSize() > 20) {
		m_arrHistory.RemoveAt(0);
	}
}










void CAmdEdt_AiChatView::RequestHistory()
{
	if (m_bHistoryLoading) {
		return;
	}
	CAmindPDFDoc* pDoc = ResolveCurDoc();
	if (pDoc == NULL) {
		return;
	}
	const CString csPath = pDoc->GetPath();
	








	{
		CString cs;
		cs.Format(_T("ui: 拉历史？现在=%s 上次拉的=%s 拉取中=%d"),
		          (LPCTSTR)csPath, (LPCTSTR)m_csHistoryDoc, m_bHistoryLoading ? 1 : 0);
		AmdLogApi(cs);
	}
	if (csPath.IsEmpty() || csPath == m_csHistoryDoc) {
		return;
	}

	
	
	for (int i = MODE_CHAT_PDF; i < MODE_COUNT; ++i) {
		m_arrTurns[i].RemoveAll();
	}
	











	m_csHistoryDoc = csPath;
	m_bHistoryLoading = TRUE;
	RenderTranscript();
	







	if (!m_bBusy) {
		SetStatus(IDS_AI_LOADING_HISTORY);
	}
	m_pThreadHistory = ::AfxBeginThread(_HistoryThreadProc, this);
}

UINT CAmdEdt_AiChatView::_HistoryThreadProc(LPVOID param)
{
	CAmdEdt_AiChatView* pView = (CAmdEdt_AiChatView*)param;
	pView->LoadHistoryJob();
	pView->PostMessage(WM_AI_HISTORY);
	return 0L;
}

void CAmdEdt_AiChatView::LoadHistoryJob()
{
	AmdLogApi(_T("thread: 开始拉历史（不建会话）"));
	



	const int nGen = m_nHistoryGen;
	m_arrHistMsgs.RemoveAll();

	CAmindPDFDoc* pDoc = ResolveCurDoc();
	if (pDoc == NULL) {
		return;
	}
	const CString csPath = pDoc->GetPath();
	CFileStatus st;
	__int64 nSize = 0;
	__int64 nStamp = 0;
	if (CFile::GetStatus(csPath, st)) {
		nSize = (__int64)st.m_size;
		nStamp = (__int64)st.m_mtime.GetTime();
	}

	IAiService* pAi = (theApp.GetProvider() != NULL) ? theApp.GetProvider()->Ai() : NULL;
	if (pAi == NULL) { return; }
	CArray<AmdAiSession, AmdAiSession&> arr;
	CString csErr;
	if (!pAi->ListSessions(arr, csErr, NULL)) {
		return;   
	}

	const CString csName = AmdFileNameOf(csPath);
	int nBest = -1;
	







	{
		CString cs;
		cs.Format(_T("ui: 会话候选 %d 个："), arr.GetSize());
		for (int i = 0; i < arr.GetSize(); ++i) {
			CString one;
			one.Format(_T("[%s %I64d %s] "), (LPCTSTR)arr[i].csDocName,
			           arr[i].nDocSize, (LPCTSTR)arr[i].csId);
			cs += one;
		}
		AmdLogApi(cs);
	}
	for (int i = 0; i < arr.GetSize(); ++i) {
		if (arr[i].csDocName != csName || arr[i].nDocSize != nSize) {
			continue;
		}
		if (nBest < 0 || arr[i].csUpdatedAt > arr[nBest].csUpdatedAt) {
			nBest = i;
		}
	}
	if (nBest < 0) {
		AmdLogApi(_T("thread: 这份文档没有会话（也就没有历史）"));
		return;
	}

	if (nGen != m_nHistoryGen) {
		AmdLogApi(_T("thread: 路上换过账号 —— 这份历史（连同会话 id）作废"));
		return;
	}
	m_csSessionId = arr[nBest].csId;
	m_csSessionDocPath = csPath;
	m_nSessionDocStamp = nStamp;
	


















	m_csPdfChatReadyDoc = csPath;
	pAi->GetSession(m_csSessionId, m_arrHistMsgs, csErr, NULL);
	m_nHistMsgsGen = nGen;   
	{
		CString cs;
		cs.Format(_T("thread: 拉到 %d 条历史消息"), m_arrHistMsgs.GetSize());
		AmdLogApi(cs);
	}
}

void CAmdEdt_AiChatView::ApplyHistory()
{
	



	AmdAiTurnView pending;
	BOOL bHasPending = FALSE;
	



	if (m_bBusy && m_nMode != MODE_CHAT) {
		CArray<AmdAiTurnView, AmdAiTurnView&>& cur = m_arrTurns[m_nMode];
		const int n = cur.GetSize();
		if (n > 0 && cur[n - 1].bPending) {
			pending = cur[n - 1];
			bHasPending = TRUE;
		}
	}

	












	for (int i = 0; i < MODE_COUNT; ++i) {
		if (i == MODE_CHAT) {
			continue;
		}
		m_arrTurns[i].RemoveAll();
	}

	for (int i = 0; i < m_arrHistMsgs.GetSize(); ++i) {
		const AmdAiMsg& m = m_arrHistMsgs[i];
		const int nMode = ModeOfKind(m.csKind);
		if (nMode < 0) {
			continue;
		}
		CArray<AmdAiTurnView, AmdAiTurnView&>& arr = m_arrTurns[nMode];
		if (m.csRole == _T("user")) {
			AmdAiTurnView t;
			t.csAsk = AskLabelOfKind(m.csKind);
			if (t.csAsk.IsEmpty()) {
				t.csAsk = m.csContent;   
			}
			arr.Add(t);
		}
		else if (m.csRole == _T("assistant") && arr.GetSize() > 0) {
			const int nLast = arr.GetSize() - 1;
			arr[nLast].csAnswer = m.csContent;
			arr[nLast].bPending = FALSE;
			
			arr[nLast].arrPages = m.arrPages;
		}
	}

	if (bHasPending) {
		m_arrTurns[m_nMode].Add(pending);
	}
	








	{
		int nChat = 0, nSum = 0, nMm = 0, nOther = 0;
		for (int i = 0; i < m_arrHistMsgs.GetSize(); ++i) {
			const CString& csKind = m_arrHistMsgs[i].csKind;
			if (csKind == _T("chat"))         ++nChat;
			else if (csKind == _T("summary")) ++nSum;
			else if (csKind == _T("mindmap")) ++nMm;
			else                              ++nOther;
		}
		CString cs;
		cs.Format(_T("ui: 历史 %d 条 kind 分布 chat=%d summary=%d mindmap=%d 其它=%d")
		          _T(" ⇒ 轮次 聊天=%d 与PDF对话=%d 总结=%d"),
		          m_arrHistMsgs.GetSize(), nChat, nSum, nMm, nOther,
		          m_arrTurns[MODE_CHAT].GetSize(), m_arrTurns[MODE_CHAT_PDF].GetSize(),
		          m_arrTurns[MODE_SUMMARY].GetSize());
		AmdLogApi(cs);
	}
	RenderTranscript();
}







LRESULT CAmdEdt_AiChatView::OnAiRender(WPARAM, LPARAM)
{
	RenderTranscript();
	




	if (!m_bHistoryLoading && m_nStatusTextId == IDS_AI_LOADING_HISTORY) {
		SetStatus(0);
	}
	return 0;
}

LRESULT CAmdEdt_AiChatView::OnAiHistory(WPARAM, LPARAM)
{
	m_bHistoryLoading = FALSE;
	m_pThreadHistory = NULL;
	



	if (m_nStatusTextId == IDS_AI_LOADING_HISTORY) {
		SetStatus(0);
	}
	













	if (m_nHistMsgsGen != m_nHistoryGen) {
		AmdLogApi(_T("ui: 这份历史已经过期（换过账号）—— 丢弃，但仍重画一次空状态"));
		RenderTranscript();
		return 0;
	}
	AmdLogApi(_T("ui: OnAiHistory 进入（按服务端消息重建记录）"));
	ApplyHistory();
	return 0;
}









void CAmdEdt_AiChatView::RenderTranscript()
{
	const DWORD dwT0 = ::GetTickCount();
	RenderTranscriptCore();
	const DWORD dwMs = ::GetTickCount() - dwT0;
	if (dwMs >= 30) {
		CString cs;
		cs.Format(_T("ui: RenderTranscript 慢 mode=%d 轮次=%d 耗时=%u ms"),
		          m_nMode,
		          (m_nMode == MODE_MINDMAP) ? 0 : m_arrTurns[m_nMode].GetSize(),
		          (unsigned)dwMs);
		AmdLogApi(cs);
	}
}

void CAmdEdt_AiChatView::RenderTranscriptCore()
{
	if (m_nMode == MODE_MINDMAP) {
		return;
	}
	const CArray<AmdAiTurnView, AmdAiTurnView&>& arr = m_arrTurns[m_nMode];

	





	if (m_transcript.GetSafeHwnd()) {
		if (arr.GetSize() <= 0) {
			m_transcript.SetTurns(m_nMode, std::vector<aipanel::TurnText>());
			









			






			{
				CString cs;
				cs.Format(_T("ui: 页签是空的 mode=%d 拉历史中=%d 就绪文档=%s"),
				          m_nMode, m_bHistoryLoading ? 1 : 0,
				          (LPCTSTR)AmdFileNameOf(m_csPdfChatReadyDoc));
				AmdLogApi(cs);
			}
			if (m_bHistoryLoading) {
				ClearNotice();
			} else {
				ShowWelcome();   
			}
			return;
		}
		






		if (m_bNoticeIsWelcome) {
			ClearNotice();
		}
		std::vector<aipanel::TurnText> turns;
		turns.reserve((size_t)arr.GetSize());
		for (int i = 0; i < arr.GetSize(); ++i) {
			aipanel::TurnText t;
			t.ask = arr[i].csAsk;
			t.answer = arr[i].csAnswer;
			t.pending = arr[i].bPending;
			t.cut = arr[i].bCut;
			t.failed = arr[i].bFailed;
			t.pages = arr[i].arrPages;
			turns.push_back(t);
		}
		m_transcript.SetTurns(m_nMode, turns);
		
		m_transcript.ScrollToBottom();
	}
}

void CAmdEdt_AiChatView::ShowWelcome()
{
	








	aipanel::Notice n;
	static const UINT kModeNameIds[MODE_COUNT] = {
		IDS_AI_MODE_CHAT, IDS_AI_MODE_CHAT_PDF, IDS_AI_MODE_SUMMARY, IDS_AI_MODE_MINDMAP
	};
	static const UINT kModeBlurbIds[MODE_COUNT] = {
		IDS_AI_WELCOME_CHAT, IDS_AI_WELCOME_PDF, IDS_AI_WELCOME_SUMMARY, IDS_AI_WELCOME_MINDMAP
	};
	n.title = _AiText(kModeNameIds[m_nMode]);
	n.body = _AiText(kModeBlurbIds[m_nMode]);

	if (m_nMode == MODE_CHAT_PDF) {
		CAmindPDFDoc* pDoc = ResolveCurDoc();
		if (pDoc == NULL) {
			
			n.kind = aipanel::Notice::Kind::Warn;
			n.title = _AiText(IDS_AI_NOTICE_NODOC_TITLE);
			n.body = _AiText(IDS_AI_NEED_DOC);
			aipanel::Notice::Action a;
			a.label = _AiText(IDS_AI_NOTICE_OPEN_DOC);
			a.id = kNoticeOpenDoc;
			a.primary = TRUE;
			n.actions.push_back(a);
			ShowNotice(n, TRUE);
			return;
		}
		








		const CString csDocPath = pDoc->GetPath();
		if (!csDocPath.IsEmpty() && csDocPath != m_csPdfChatReadyDoc) {
			n.kind = aipanel::Notice::Kind::Start;
			n.title = _AiText(IDS_AI_START_TITLE);
			n.docName = AmdFileNameOf(csDocPath);
			n.docMeta = PdfDocMetaLine(*pDoc, csDocPath);
			n.body = _AiText(IDS_AI_START_BODY);
			aipanel::Notice::Action a;
			a.label = _AiText(IDS_AI_START_GO);
			a.id = kNoticeStart;
			a.primary = TRUE;
			a.wide = TRUE;
			n.actions.push_back(a);
			ShowNotice(n, TRUE);
			return;
		}
	}
	







	n.muted = TRUE;
	ShowNotice(n, TRUE);
}







CString CAmdEdt_AiChatView::PdfDocMetaLine(CAmindPDFDoc& doc, const CString& csDocPath)
{
	CString csSize;
	{
		CFileStatus st;
		if (CFile::GetStatus(csDocPath, st) && st.m_size > 0) {
			const double fMb = (double)st.m_size / (1024.0 * 1024.0);
			if (fMb >= 1.0) {
				csSize.Format(_T("%.1f MB"), fMb);
			} else {
				csSize.Format(_T("%.0f KB"), (double)st.m_size / 1024.0);
			}
		}
	}
	CString csMeta(_T("PDF"));
	if (!csSize.IsEmpty()) {
		csMeta += _T(" · ");
		csMeta += csSize;
	}
	const int nPages = doc.GetPageCount();
	if (nPages > 0) {
		CString cs;
		cs.Format(_T(" · %d %s"), nPages, (LPCTSTR)_AiText(IDS_AI_PAGES));
		csMeta += cs;
	}
	return csMeta;
}

void CAmdEdt_AiChatView::StartPdfChat()
{
	if (m_bBusy) {
		return;   
	}
	CAmindPDFDoc* pDoc = ResolveCurDoc();
	
	const CString csPath = (pDoc != NULL) ? CString(pDoc->GetPath()) : CString();
	if (pDoc == NULL || csPath.IsEmpty()) {
		ShowWelcome();   
		return;
	}
	m_csDocPath = csPath;
	m_nJobKind = kJOB_ENSURE;
	m_nJobMode = m_nMode;   
	m_csJobInput.Empty();
	m_nJobErrCode = AmdApiOk;
	m_csJobErr.Empty();
	m_bJobOk = FALSE;
	m_lStreamCancel = 0;
	m_bStreaming = FALSE;   

	




	SetStatus(IDS_AI_UPLOADING);
	SetBusy(TRUE);
	m_pThread = ::AfxBeginThread(_ThreadProc, this);
}








void CAmdEdt_AiChatView::OnSegmentClick(int nIndex)
{
	switch (nIndex) {
	case aipanel::SegmentedBar::ITEM_CHAT:    SetMode(MODE_CHAT); break;
	case aipanel::SegmentedBar::ITEM_PDFCHAT: SetMode(MODE_CHAT_PDF); break;
	case aipanel::SegmentedBar::ITEM_SUMMARY: SetMode(MODE_SUMMARY); break;
	





	case aipanel::SegmentedBar::ITEM_MINDMAP:
		SetMode(MODE_MINDMAP);
		AutoStartMindMap();
		break;
	default: break;
	}
}























void CAmdEdt_AiChatView::AutoStartMindMap()
{
	if (m_nJobKind == 3) {
		return;
	}
	if (m_nMode != MODE_MINDMAP || m_bBusy) {
		return;
	}
	if (!m_wndMind.GetSafeHwnd() || m_wndMind.HasTree()) {
		return;
	}
	CAmindPDFDoc* pDoc = ResolveCurDoc();
	if (pDoc == NULL) {
		return;
	}
	{
		
		
		CString cs;
		cs.Format(_T("ui: 自动开始导图 文档=%s"), (LPCTSTR)pDoc->GetPath());
		AmdLogApi(cs);
	}
	TriggerSend();
}








void CAmdEdt_AiChatView::OnTranscriptRegenerate(int nTurn)
{
	if (m_bBusy) {
		return;   
	}
	if (m_nMode == MODE_MINDMAP) {
		return;
	}
	const CArray<AmdAiTurnView, AmdAiTurnView&>& arr = m_arrTurns[m_nMode];
	if (nTurn < 0 || nTurn >= arr.GetSize()) {
		return;
	}
	
	if (m_nMode == MODE_CHAT || m_nMode == MODE_CHAT_PDF) {
		if (m_edtInput.GetSafeHwnd()) {
			m_edtInput.SetWindowText(arr[nTurn].csAsk);
		}
	}
	OnSend();
}







void CAmdEdt_AiChatView::OnTranscriptJumpToPage(int nPage)
{
	if (nPage <= 0) {
		return;
	}
	CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
	if (pFrm == NULL || pFrm->GetCurActiveAmdView() == NULL) {
		return;
	}
	CAmdEdt_PDFView* pView = pFrm->GetCurActiveAmdView()->GetPDFView();
	if (pView == NULL) {
		return;
	}
	pView->GotoPage(nPage - 1);
}

void CAmdEdt_AiChatView::SummarizeDocument()
{
	SetMode(MODE_SUMMARY);
	
	m_bForceDocSummary = TRUE;
	TriggerSend();
}

void CAmdEdt_AiChatView::AskDocument(const CString& question)
{
	SetMode(MODE_CHAT_PDF);
	m_bForceDocSummary = FALSE;
	if (!question.IsEmpty()) {
		m_edtInput.SetWindowText(question);
		TriggerSend();
	}
}

void CAmdEdt_AiChatView::SetMode(int nMode)
{
	if (nMode < 0 || nMode >= MODE_COUNT) {
		return;
	}
	const int nPrevMode = m_nMode;   
	m_nMode = nMode;
	




	{
		CString cs;
		cs.Format(_T("ui: 切页签 %d → %d"), nPrevMode, nMode);
		AmdLogApi(cs);
	}

	




	if (m_nNoticeMode != nMode) {
		ClearNotice();
	}

	
	const BOOL bMind = (nMode == MODE_MINDMAP);

	if (m_transcript.GetSafeHwnd()) {
		m_transcript.ShowWindow(bMind ? SW_HIDE : SW_SHOW);
	}
	if (m_wndMind.GetSafeHwnd()) {
		m_wndMind.ShowWindow(bMind ? SW_SHOW : SW_HIDE);
		








		if (bMind) {
			






			m_wndMind.SetPlaceholder(_AiText(IDS_AI_THINKING));
			m_wndMind.Invalidate(TRUE);
		}
	}
	
	SyncSpinTimer();

	







	
	
	const BOOL bNeedInput = (nMode == MODE_CHAT || nMode == MODE_CHAT_PDF);
	if (m_edtInput.GetSafeHwnd()) {
		m_edtInput.ShowWindow(bNeedInput ? SW_SHOW : SW_HIDE);
	}
	









	if (!bNeedInput) {
		m_rcInputBox.SetRectEmpty();
	}
	
	const BOOL bNeedSource = (nMode == MODE_SUMMARY);
	if (m_edtSource.GetSafeHwnd()) {
		m_edtSource.ShowWindow(bNeedSource ? SW_SHOW : SW_HIDE);
	}
	if (nMode != MODE_SUMMARY) {
		
		m_rcSrcPane.SetRectEmpty();
		m_rcSrcBar.SetRectEmpty();
		m_rcSrcBtnDoc.SetRectEmpty();
		m_rcSrcBtnClear.SetRectEmpty();
		m_rcDivider.SetRectEmpty();
		m_rcChevron.SetRectEmpty();
	}
	





	









	if (nMode == MODE_SUMMARY && nPrevMode != MODE_SUMMARY) {
		m_arrTurns[MODE_SUMMARY].RemoveAll();
		ClearNotice();
	}

	









	
	if (!m_bBusy && nMode != MODE_SUMMARY) {
		SetStatus(IDS_AI_LOADING_HISTORY);
	}
	







	RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN);
	if (!PostMessage(WM_AI_RENDER)) {
		RenderTranscript();   
	}

	
	
	
	if (nMode == MODE_CHAT_PDF || nMode == MODE_MINDMAP) {
		RequestHistory();
	}

	LayoutChildren();

	







	SyncBusyUi();

	
	if (m_segBar.GetSafeHwnd()) {
		m_segBar.SetCurrent(nMode);
	}
	






	CRect rcClient;
	GetClientRect(&rcClient);
	CRect rcHeader(rcClient.left, rcClient.top, rcClient.right, rcClient.top + m_nHeaderH + 6);
	InvalidateRect(&rcHeader, TRUE);
}






void CAmdEdt_AiChatView::ShowMarkdown(const CString& csMd)
{
	
	
	
	ShowNotice(aipanel::NoticeFromText(csMd), FALSE);
}

void CAmdEdt_AiChatView::ShowNotice(const aipanel::Notice& notice, BOOL bWelcome)
{
	






	{
		CString cs;
		cs.Format(_T("ui: 说明卡 mode=%d welcome=%d kind=%d 标题=%s 正文=%d 字"),
		          m_nMode, bWelcome, (int)notice.kind,
		          (LPCTSTR)notice.title, notice.body.GetLength());
		AmdLogApi(cs);
	}
	m_bNoticeIsWelcome = bWelcome;
	m_nNoticeMode = m_nMode;
	if (m_transcript.GetSafeHwnd()) {
		m_transcript.SetNotice(notice);
	}
}

void CAmdEdt_AiChatView::ClearNotice()
{
	m_bNoticeIsWelcome = FALSE;
	m_nNoticeMode = -1;
	if (m_transcript.GetSafeHwnd()) {
		m_transcript.SetNotice(aipanel::Notice());
	}
}











void CAmdEdt_AiChatView::ShowErrorNotice(int nErrCode, const CString& csServerMsg)
{
	aipanel::Notice n;
	n.kind = aipanel::Notice::Kind::Warn;

	const CString csDetail = csServerMsg.IsEmpty()
		? AmdAiErrText(nErrCode, NULL) : csServerMsg;

	switch (nErrCode) {
	case AmdApiErrQuota: {
		n.title = _AiText(IDS_AI_NOTICE_QUOTA_TITLE);
		n.body = csDetail.IsEmpty() ? _AiText(IDS_ERR_AI_QUOTA) : csDetail;
		aipanel::Notice::Action a1, a2;
		
		
		a1.label = _AiText(IDS_AI_NOTICE_BUY);  a1.id = kNoticeBuy;  a1.primary = TRUE;
		a2.label = _AiText(IDS_AI_NOTICE_OK);   a2.id = kNoticeOk;   a2.primary = FALSE;
		n.actions.push_back(a1);
		n.actions.push_back(a2);
		break;
	}
	case AmdApiErrSessionStale:
		
		n.title = _AiText(IDS_AI_NOTICE_STALE_TITLE);
		n.body = _AiText(IDS_AI_NOTICE_STALE_BODY);
		{
			aipanel::Notice::Action a;
			a.label = _AiText(IDS_AI_NOTICE_REPROCESS);
			a.id = kNoticeReprocess;
			a.primary = TRUE;
			n.actions.push_back(a);
		}
		break;
	case AmdApiErrTimeout:
	case AmdApiErrServiceDown:
	case AmdApiErrNetwork:
		n.title = _AiText(IDS_AI_NOTICE_TIMEOUT_TITLE);
		n.body = csDetail;
		{
			aipanel::Notice::Action a;
			a.label = _AiText(IDS_AI_NOTICE_RETRY);
			a.id = kNoticeRetry;
			a.primary = TRUE;
			n.actions.push_back(a);
		}
		break;
	default:
		
		n.kind = aipanel::Notice::Kind::Warn;
		n.body = csDetail.IsEmpty() ? _AiText(IDS_ERR_GENERIC) : csDetail;
		break;
	}
	ShowNotice(n, FALSE);
}

void CAmdEdt_AiChatView::OnTranscriptNoticeAction(int nActionId)
{
	switch (nActionId) {
	case kNoticeOk:
		ClearNotice();
		break;
	case kNoticeBuy: {
		




		CString csUrl;
		CAmdEdt_LicenseMgr* pMgr = theApp.GetLicenseMgr();
		if (pMgr != NULL) {
			csUrl = pMgr->BuildPurchaseUrl(L"", (LPCTSTR)pMgr->GetUser());
		}
		if (!csUrl.IsEmpty()) {
			if (csUrl.Find(_T('#')) < 0) {
				csUrl += _T("#credits");
			}
			ShellExecuteW(NULL, L"open", csUrl, NULL, NULL, SW_SHOW);
		}
		break;
	}
	case kNoticeOpenDoc: {
		CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
		if (pFrm != NULL) {
			pFrm->SendMessage(WM_COMMAND, ID_FILE_OPEN);
		}
		break;
	}
	case kNoticeStart:
		StartPdfChat();
		break;
	case kNoticeRetry:
	case kNoticeReprocess: {
		






		if (nActionId == kNoticeReprocess) {
			if (!m_csSessionId.IsEmpty()) {
				m_csStaleSessionId = m_csSessionId;
			}
			m_csSessionId.Empty();
			m_csSessionDocPath.Empty();
			m_nSessionDocStamp = 0;
		}
		ClearNotice();
		OnSend();
		break;
	}
	default:
		break;
	}
}

void CAmdEdt_AiChatView::ShowMindMap(const CString& csRoot,
                                     const CAiMindMapCanvas::Node* pNodes, int nCount)
{
	if (m_wndMind.GetSafeHwnd()) {
		




		CString csBase = m_csDocPath;
		int nSlash = csBase.ReverseFind(_T('\\'));
		if (nSlash < 0) {
			nSlash = csBase.ReverseFind(_T('/'));
		}
		if (nSlash >= 0) {
			csBase = csBase.Mid(nSlash + 1);
		}
		const int nDot = csBase.ReverseFind(_T('.'));
		if (nDot > 0) {
			csBase = csBase.Left(nDot);
		}
		if (!csBase.IsEmpty()) {
			m_wndMind.SetExportBaseName(csBase + _T("-mindmap"));
		}
		m_wndMind.SetTree(csRoot, pNodes, nCount);
	}
	
	SyncSpinTimer();
}





CAmindPDFDoc* CAmdEdt_AiChatView::ResolveCurDoc()
{
	if (m_pAmdEdtDoc != NULL) {
		return m_pAmdEdtDoc;
	}
	
	
	CMainFrame* pMFrm = (CMainFrame*)AfxGetMainWnd();
	if (pMFrm == NULL || pMFrm->GetCurActiveAmdView() == NULL) {
		return NULL;
	}
	CAmdEdt_PDFView* pView = pMFrm->GetCurActiveAmdView()->GetPDFView();
	if (pView == NULL) {
		return NULL;
	}
	return pView->GetAmdEdtDoc();
}

void CAmdEdt_AiChatView::SetBusy(BOOL bBusy)
{
	m_bBusy = bBusy;
	




	SyncBusyUi();
}

void CAmdEdt_AiChatView::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CView::OnShowWindow(bShow, nStatus);
	












	if (bShow) {
		m_rcInputBox.SetRectEmpty();
		m_rcBtnSend.SetRectEmpty();
		m_rcStatusBand.SetRectEmpty();
		m_rcSrcPane.SetRectEmpty();
		m_rcSrcBar.SetRectEmpty();
		m_rcSrcBtnDoc.SetRectEmpty();
		m_rcSrcBtnClear.SetRectEmpty();
		m_rcDivider.SetRectEmpty();
	}
}

void CAmdEdt_AiChatView::OnSend()
{
	





	if (m_bBusy) {
		








		if (!CurTabBusy()) {
			return;
		}
		if (m_bStreaming && !m_bStopRequested) {
			m_lStreamCancel = 1;
			m_bStopRequested = TRUE;   
			SetStatus(IDS_AI_STOPPING);
			Invalidate(FALSE);
		}
		return;
	}

	CString csInput;
	m_edtInput.GetWindowText(csInput);
	csInput.Trim();

	int nKind = 0;
	switch (m_nMode) {
	case MODE_CHAT:     nKind = 0; break;
	case MODE_CHAT_PDF: nKind = 1; break;
	case MODE_SUMMARY:  nKind = 2; break;
	case MODE_MINDMAP:  nKind = 3; break;
	default: return;
	}

	if (nKind == 0 || nKind == 1) {
		if (csInput.IsEmpty()) {
			return;   
		}
	}
	else if (nKind == 2) {
		










		
		const CString csSrc = GetSourceText();
		if (m_bForceDocSummary) {
			
			
			
			csInput = _T("Summarize this document.");
		} else {
			if (csSrc.IsEmpty()) {
				return;   
			}
			nKind = 0;          
			












			csInput = _T("Summarize the following text. Write the summary in ")
			        + LangNameOf(m_iLangTo) + _T(".\n\n") + csSrc;
		}
	}
	else {
		
		csInput = _T("Draw a mind map of this document.");
	}

	m_csDocPath.Empty();
	if (nKind != 0) {
		CAmindPDFDoc* pDoc = ResolveCurDoc();
		if (pDoc == NULL) {
			
			aipanel::Notice n;
			n.kind = aipanel::Notice::Kind::Warn;
			n.title = _AiText(IDS_AI_NOTICE_NODOC_TITLE);
			n.body = _AiText(IDS_AI_NEED_DOC);
			aipanel::Notice::Action a;
			a.label = _AiText(IDS_AI_NOTICE_OPEN_DOC);
			a.id = kNoticeOpenDoc;
			a.primary = TRUE;
			n.actions.push_back(a);
			ShowNotice(n, FALSE);
			return;
		}
		
		
		m_csDocPath = pDoc->GetPath();
		if (m_csDocPath.IsEmpty()) {
			ShowMarkdown(_AiText(IDS_AI_NEED_SAVED_DOC));
			return;
		}
	}
	
	ClearNotice();

	m_nJobKind = nKind;
	
	m_nJobMode = m_nMode;
	m_csJobInput = csInput;
	m_nJobErrCode = AmdApiOk;
	m_lStreamCancel = 0;
	




	m_bStreaming = TRUE;
	
	m_edtInput.SetWindowText(_T(""));
	m_bJobOk = FALSE;
	m_csJobErr.Empty();

	




	





	SetStatus(IDS_AI_THINKING);
	








	





	AppendAsk((m_nMode == MODE_SUMMARY) ? CString() : csInput);

	{
		CString cs;
		cs.Format(_T("ui: OnSend mode=%d kind=%d 文档=%s"),
		          m_nMode, nKind, (LPCTSTR)m_csDocPath);
		AmdLogApi(cs);
	}
	SetBusy(TRUE);
	
	
	m_dwJobStart = ::GetTickCount();
	








	if (m_nMode == MODE_MINDMAP && m_wndMind.GetSafeHwnd()) {
		m_wndMind.SetPlaceholder(_AiText(IDS_AI_THINKING));
	}
	m_pThread = ::AfxBeginThread(_ThreadProc, this);
	AmdLogApi(m_pThread != NULL ? _T("ui: 线程已启动") : _T("ui: AfxBeginThread 返回 NULL！"));
}

UINT CAmdEdt_AiChatView::_ThreadProc(LPVOID param)
{
	CAmdEdt_AiChatView* pView = (CAmdEdt_AiChatView*)param;
	AmdLogApi(_T("thread: RunJob 开始"));
	pView->RunJob();
	{
		CString cs;
		cs.Format(_T("thread: RunJob 结束 ok=%d kind=%d sess=%s err=%s；准备 PostMessage"),
		          pView->m_bJobOk, pView->m_nJobKind,
		          (LPCTSTR)pView->m_csSessionId, (LPCTSTR)pView->m_csJobErr);
		AmdLogApi(cs);
	}
	const BOOL bPosted = pView->PostMessage(WM_AI_DONE);
	AmdLogApi(bPosted ? _T("thread: PostMessage(WM_AI_DONE) 成功") : _T("thread: PostMessage 失败！"));
	return 0L;
}


static DWORD _AmdTick()
{
	return ::GetTickCount();
}

BOOL CAmdEdt_AiChatView::EnsureSession(const CString& csDocPath,
                                       CString& csErrOut, int* pnErrOut)
{
	CFileStatus st;
	__int64 nSize = 0;
	__int64 nStamp = 0;
	if (CFile::GetStatus(csDocPath, st)) {
		nSize = (__int64)st.m_size;
		nStamp = (__int64)st.m_mtime.GetTime();
	}

	




	{
		CString cs;
		cs.Format(_T("trace: EnsureSession 文档=%s 大小=%I64d"),
		          (LPCTSTR)AmdFileNameOf(csDocPath), nSize);
		AmdLogApi(cs);
	}

	
	if (!m_csSessionId.IsEmpty()
		&& m_csSessionDocPath == csDocPath
		&& m_nSessionDocStamp == nStamp) {
		AmdLogApi(_T("trace: 命中进程内缓存 —— 不查服务端"));
		return TRUE;
	}

	IAiService* pAi = (theApp.GetProvider() != NULL) ? theApp.GetProvider()->Ai() : NULL;
	if (pAi == NULL) { return FALSE; }

	









	{
		CArray<AmdAiSession, AmdAiSession&> arr;
		CString csErr;
		int nErr = AmdApiOk;
		const DWORD dwList = _AmdTick();
		const BOOL bListed = pAi->ListSessions(arr, csErr, &nErr);
		{
			CString cs;
			cs.Format(_T("trace: ListSessions ok=%d 会话数=%d 用时 %.1fs"),
			          bListed, arr.GetSize(), (::GetTickCount() - dwList) / 1000.0);
			AmdLogApi(cs);
		}
		if (bListed) {
			const CString csName = AmdFileNameOf(csDocPath);
			int nBest = -1;
			for (int i = 0; i < arr.GetSize(); ++i) {
				
				if (!m_csStaleSessionId.IsEmpty() && arr[i].csId == m_csStaleSessionId) {
					continue;
				}
				if (arr[i].csDocName != csName || arr[i].nDocSize != nSize) {
					continue;
				}
				if (nBest < 0 || arr[i].csUpdatedAt > arr[nBest].csUpdatedAt) {
					nBest = i;
				}
			}
			if (nBest >= 0) {
				{
					CString cs;
					cs.Format(_T("trace: 命中**服务端**会话 %s —— 不重传"),
					          (LPCTSTR)arr[nBest].csId);
					AmdLogApi(cs);
				}
				m_csSessionId = arr[nBest].csId;
				m_csSessionDocPath = csDocPath;
				m_nSessionDocStamp = nStamp;
				




				if (m_csHistoryDoc != csDocPath) {
					m_csHistoryDoc = csDocPath;
					CArray<AmdAiMsg, AmdAiMsg&> arrMsgs;
					CString csHistErr;
					if (pAi->GetSession(m_csSessionId, arrMsgs, csHistErr, NULL) && arrMsgs.GetSize() > 0) {
						m_arrHistMsgs.Copy(arrMsgs);
						
						
						
						m_nHistMsgsGen = m_nHistoryGen;
						if (GetSafeHwnd()) {
							PostMessage(WM_AI_HISTORY);
						}
					}
				}
				return TRUE;
			}
		}
		
	}

	
	
	if (GetSafeHwnd()) {
		PostMessage(WM_AI_UPLOADING);
	}
	AmdLogApi(_T("trace: 没有可用会话 → 开始上传（大文件这一步最慢，之后还要服务端建索引）"));

	int nPages = 0;
	CString csId;
	const DWORD dwUp = _AmdTick();
	const BOOL bCreated = pAi->CreateSession(csDocPath, NULL, csId, &nPages, csErrOut, pnErrOut, NULL);
	{
		CString cs;
		cs.Format(_T("trace: CreateSession ok=%d 页数=%d id=%s 用时 %.1fs"),
		          bCreated, nPages, (LPCTSTR)csId, (::GetTickCount() - dwUp) / 1000.0);
		AmdLogApi(cs);
	}
	if (!bCreated) {
		return FALSE;
	}
	m_csSessionId = csId;
	m_csSessionDocPath = csDocPath;
	m_nSessionDocStamp = nStamp;
	return TRUE;
}

namespace {







class CAmdAiStreamSink : public iAmdAiStream
{
public:
	explicit CAmdAiStreamSink(CAmdEdt_AiChatView* pView) : m_pView(pView) {}

	virtual void OnDelta(LPCTSTR pszText)
	{
		if (pszText != NULL && *pszText != _T('\0')) {
			m_pView->PostDelta(CString(pszText));
		}
	}
	virtual BOOL IsCancelled() { return m_pView->IsStreamCancelRequested(); }
	
	virtual void OnReset() { m_pView->ResetLastAnswer(); }

private:
	CAmdEdt_AiChatView* m_pView;
};

} 

void CAmdEdt_AiChatView::PostDelta(const CString& csText)
{
	if (csText.IsEmpty() || GetSafeHwnd() == NULL) {
		return;
	}
	CString* p = new CString(csText);
	if (!PostMessage(WM_AI_DELTA, 0, (LPARAM)p)) {
		delete p;   
	}
}

void CAmdEdt_AiChatView::ResetLastAnswer()
{
	if (m_nMode == MODE_MINDMAP) {
		return;   
	}
	const int n = m_arrTurns[m_nMode].GetSize();
	if (n <= 0) {
		return;
	}
	



	FlushPendingReveal(TRUE);
	m_arrTurns[m_nMode][n - 1].csAnswer.Empty();
	RenderTranscript();
}

void CAmdEdt_AiChatView::AppendStreamDelta(const CString& csDelta)
{
	
	if (!m_bStreaming || m_nMode == MODE_MINDMAP) {
		return;
	}
	const int n = m_arrTurns[m_nMode].GetSize();
	if (n <= 0) {
		return;
	}
	



	m_csPendingReveal += csDelta;
	if (!m_bRevealTimer) {
		m_bRevealTimer = (SetTimer(kIdRevealTimer, kRevealTickMs, NULL) != 0);
	}
}















void CAmdEdt_AiChatView::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == kIdSpinTimer) {
		
		m_nSpinPhase = (m_nSpinPhase + 30) % 360;
		






		if (m_wndMind.GetSafeHwnd() && !m_wndMind.HasTree()) {
			m_wndMind.SetSpinPhase(m_nSpinPhase);
		}
		InvalidateRect(NULL, FALSE);
		return;
	}
	if (nIDEvent != kIdRevealTimer) {
		CView::OnTimer(nIDEvent);
		return;
	}

	const int nPending = m_csPendingReveal.GetLength();
	const int n = (m_nMode == MODE_MINDMAP) ? 0 : m_arrTurns[m_nMode].GetSize();
	if (nPending <= 0 || n <= 0) {
		
		m_csPendingReveal.Empty();
		KillTimer(kIdRevealTimer);
		m_bRevealTimer = FALSE;
		return;
	}

	int nTake = nPending / 15;
	if (nTake < 1) nTake = 1;
	if (nTake > 6) nTake = 6;
	if (nTake > nPending) nTake = nPending;

	m_arrTurns[m_nMode][n - 1].csAnswer += m_csPendingReveal.Left(nTake);
	m_csPendingReveal.Delete(0, nTake);
	RenderTranscript();
}

void CAmdEdt_AiChatView::FlushPendingReveal(BOOL bDiscard)
{
	if (m_bRevealTimer) {
		KillTimer(kIdRevealTimer);
		m_bRevealTimer = FALSE;
	}
	if (m_csPendingReveal.IsEmpty()) {
		return;
	}
	if (!bDiscard && m_nMode != MODE_MINDMAP) {
		const int n = m_arrTurns[m_nMode].GetSize();
		if (n > 0) {
			m_arrTurns[m_nMode][n - 1].csAnswer += m_csPendingReveal;
		}
	}
	m_csPendingReveal.Empty();
}

LRESULT CAmdEdt_AiChatView::OnAiDelta(WPARAM, LPARAM lParam)
{
	CString csAdd;
	const CString* p = (const CString*)lParam;
	if (p != NULL) {
		csAdd += *p;
		delete (CString*)lParam;
	}

	





	if (GetSafeHwnd() != NULL) {
		MSG msg;
		while (::PeekMessage(&msg, GetSafeHwnd(), WM_AI_DELTA, WM_AI_DELTA, PM_REMOVE)) {
			const CString* q = (const CString*)msg.lParam;
			if (q != NULL) {
				csAdd += *q;
				delete (CString*)msg.lParam;
			}
		}
	}
	if (!csAdd.IsEmpty()) {
		AppendStreamDelta(csAdd);
	}
	return 0;
}

void CAmdEdt_AiChatView::RunJob()
{
	m_bJobOk = FALSE;
	m_csJobErr.Empty();
	m_reply.Reset();

	IAiService* pAi = (theApp.GetProvider() != NULL) ? theApp.GetProvider()->Ai() : NULL;
	if (pAi == NULL || !pAi->IsConfigured()) {
		m_csJobErr = _AiText(IDS_AI_NEED_LOGIN);
		return;
	}

	int nErr = AmdApiOk;
	{
		CString cs;
		cs.Format(_T("trace: RunJob kind=%d 文档=%s 输入=%d 字"),
		          m_nJobKind, (LPCTSTR)m_csDocPath, m_csJobInput.GetLength());
		AmdLogApi(cs);
	}

	



	if (m_nJobKind == kJOB_ENSURE) {
		m_bJobOk = EnsureSession(m_csDocPath, m_csJobErr, &nErr);
		m_nJobErrCode = nErr;
		return;
	}

	
	if (m_nJobKind == 0) {
		







		CAmdAiStreamSink sink(this);
		



		const CArray<AmdAiTurn, AmdAiTurn&>* pHist =
			(m_nMode == MODE_SUMMARY) ? NULL : &m_arrHistory;
		m_bJobOk = pAi->ChatStream(m_csJobInput, pHist, &sink,
		                          m_reply.csContent, m_csJobErr, &nErr, LangTag(m_iLangTo));
		m_nJobErrCode = nErr;
		return;
	}

	if (!EnsureSession(m_csDocPath, m_csJobErr, &nErr)) {
		






		m_nJobErrCode = nErr;
		return;
	}

	LPCTSTR pszKind = (m_nJobKind == 1) ? _T("chat")
	                : (m_nJobKind == 2) ? _T("summary")
	                : _T("mindmap");
	{
		CString cs;
		cs.Format(_T("trace: 开始 workspace 发消息 kind=%s session=%s"),
		          pszKind, (LPCTSTR)m_csSessionId);
		AmdLogApi(cs);
	}
	




	m_bStreaming = TRUE;
	const DWORD dwMsg = _AmdTick();
	CAmdAiStreamSink sink(this);
	m_bJobOk = pAi->PostMessageStream(m_csSessionId, pszKind, m_csJobInput, &sink,
	                                 m_reply, m_csJobErr, &nErr, LangTag(m_iLangTo));
	
	m_nJobErrCode = nErr;
	{
		CString cs;
		cs.Format(_T("trace: 发消息返回 ok=%d 错误码=%d 用时 %.1fs 回答 %d 字"),
		          m_bJobOk, nErr, (::GetTickCount() - dwMsg) / 1000.0,
		          m_reply.csContent.GetLength());
		AmdLogApi(cs);
	}

	






	if (!m_bJobOk && nErr == AmdApiErrSessionStale) {
		CString csIgnored;
		pAi->RemoveSession(m_csSessionId, csIgnored, NULL);
		m_csStaleSessionId = m_csSessionId;   
		m_csSessionId.Empty();
		m_csSessionDocPath.Empty();
		m_nSessionDocStamp = 0;
		m_csJobErr.Empty();
		if (EnsureSession(m_csDocPath, m_csJobErr, &nErr)) {
			m_bJobOk = pAi->PostMessageStream(m_csSessionId, pszKind, m_csJobInput, &sink,
			                                 m_reply, m_csJobErr, &nErr, LangTag(m_iLangTo));
		}
		
		m_nJobErrCode = nErr;
	}
}

LRESULT CAmdEdt_AiChatView::OnAiUploading(WPARAM, LPARAM)
{
	
	SetStatus(IDS_AI_UPLOADING);
	return 0;
}

LRESULT CAmdEdt_AiChatView::OnAiDone(WPARAM, LPARAM)
{
	AmdLogApi(_T("ui: OnAiDone 进入"));
	m_pThread = NULL;
	HandleJobDone();
	






	AutoStartMindMap();
	return 0;
}







void CAmdEdt_AiChatView::HandleJobDone()
{
	
	SetStatus(0);
	




	m_dwJobStart = 0;
	





	m_bStopRequested = FALSE;
	



	FlushPendingReveal(FALSE);
	
	m_bStreaming = FALSE;
	SetBusy(FALSE);
	
	SetMode(m_nMode);

	







	if (m_nJobKind == kJOB_ENSURE) {
		if (m_bJobOk) {
			m_csPdfChatReadyDoc = m_csDocPath;
			RenderTranscript();
			if (m_edtInput.GetSafeHwnd() && m_edtInput.IsWindowVisible()) {
				m_edtInput.SetFocus();
			}
		} else {
			ShowErrorNotice(m_nJobErrCode, m_csJobErr);
		}
		return;
	}

	








	if (!m_bJobOk && m_nJobErrCode == AmdApiErrInterrupted) {
		







		
		SetLastAnswer(m_nJobMode, m_reply.csContent);   
		const int n = (m_nJobMode == MODE_MINDMAP) ? 0 : m_arrTurns[m_nJobMode].GetSize();
		if (n > 0) {
			m_arrTurns[m_nJobMode][n - 1].bCut = TRUE;
			RenderTranscript();
		}
		return;
	}

	if (!m_bJobOk) {
		
		
		
		
		if ((m_nJobKind == 0 || m_nJobKind == 1) && m_nJobMode == m_nMode
		    && m_edtInput.GetSafeHwnd()) {
			m_edtInput.SetWindowText(m_csJobInput);
		}
		












		if (m_nJobMode == m_nMode && m_nJobMode != MODE_MINDMAP) {
			const int n = m_arrTurns[m_nJobMode].GetSize();
			if (n > 0) {
				m_arrTurns[m_nJobMode][n - 1].bPending = FALSE;
				m_arrTurns[m_nJobMode][n - 1].bFailed = TRUE;
				m_arrTurns[m_nJobMode][n - 1].csAnswer.Empty();
			}
			RenderTranscript();
			ShowErrorNotice(m_nJobErrCode, m_csJobErr);
		} else {
			AfxMessageBox(m_csJobErr.IsEmpty() ? _AiText(IDS_ERR_GENERIC) : m_csJobErr,
			              MB_ICONINFORMATION);
		}
		return;
	}

	
	if (m_nJobKind == 3) {
		const int n = m_reply.arrNodes.GetSize();
		if (n > 0) {
			std::vector<CAiMindMapCanvas::Node> nodes((size_t)n);
			for (int i = 0; i < n; ++i) {
				const AmdAiMindNode& s = m_reply.arrNodes[i];
				nodes[i].csId = s.csId;
				nodes[i].csLabel = s.csLabel;
				nodes[i].csParent = s.csParent;
			}
			ShowMindMap(m_reply.csRoot, &nodes[0], n);
		}
		else {
			










			{
				CString cs;
				cs.Format(_T("ui: 导图结果里没有节点 —— 退回正文（%d 字）"),
				          m_reply.csContent.GetLength());
				AmdLogApi(cs);
			}
			ShowMarkdown(m_reply.csContent);
			



			AfxMessageBox(_AiText(IDS_ERR_GENERIC), MB_ICONINFORMATION);
		}
		return;
	}

	SetLastAnswer(m_nJobMode, m_reply.csContent, &m_reply.arrSrcPages);

	



	if (m_nJobKind != 0 && !m_csDocPath.IsEmpty()) {
		m_csPdfChatReadyDoc = m_csDocPath;
	}

	
	
	
	
	
	if (m_nJobKind == 0 && m_nJobMode == MODE_CHAT) {
		AmdAiTurn u;
		u.csRole = _T("user");
		u.csContent = m_csJobInput;
		m_arrHistory.Add(u);

		AmdAiTurn a;
		a.csRole = _T("assistant");
		a.csContent = m_reply.csContent;
		m_arrHistory.Add(a);

		while (m_arrHistory.GetSize() > 20) {
			m_arrHistory.RemoveAt(0);
		}
		SaveChatHistory();
	}
	return;
}





BOOL CAmdEdt_AiChatView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	
	
	if (m_nMode == MODE_MINDMAP && m_wndMind.GetSafeHwnd()) {
		return m_wndMind.HandleWheel(nFlags, zDelta);
	}
	





	if (m_transcript.GetSafeHwnd() && m_transcript.IsWindowVisible()) {
		CRect rcTrans;
		m_transcript.GetWindowRect(&rcTrans);
		if (rcTrans.PtInRect(pt)) {   
			m_transcript.SendMessage(WM_MOUSEWHEEL, MAKEWPARAM(nFlags, zDelta),
			                         MAKELPARAM(pt.x, pt.y));
			return TRUE;
		}
	}
	return CView::OnMouseWheel(nFlags, zDelta, pt);
}

BOOL CAmdEdt_AiChatView::PreTranslateMessage(MSG* pMsg)
{
	
	
	
	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN
		&& m_edtInput.GetSafeHwnd() != NULL
		&& pMsg->hwnd == m_edtInput.GetSafeHwnd()) {
		if (::GetKeyState(VK_SHIFT) & 0x8000) {
			return CView::PreTranslateMessage(pMsg);   
		}
		OnSend();
		return TRUE;
	}
	










	if (pMsg->message == WM_KEYDOWN && (::GetKeyState(VK_CONTROL) & 0x8000)) {
		const HWND hFocus = ::GetFocus();
		CEdit* pEdt = NULL;
		if (hFocus != NULL && hFocus == m_edtSource.GetSafeHwnd()) {
			pEdt = &m_edtSource;
		} else if (hFocus != NULL && hFocus == m_edtInput.GetSafeHwnd()) {
			pEdt = &m_edtInput;
		}
		if (pEdt != NULL) {
			switch (pMsg->wParam) {
			case 'V': pEdt->SendMessage(WM_PASTE);          return TRUE;
			case 'C': pEdt->SendMessage(WM_COPY);           return TRUE;
			case 'X': pEdt->SendMessage(WM_CUT);            return TRUE;
			case 'Z': pEdt->SendMessage(WM_UNDO);           return TRUE;
			case 'A': pEdt->SendMessage(EM_SETSEL, 0, -1);  return TRUE;
			default: break;
			}
		}
	}
	return CView::PreTranslateMessage(pMsg);
}

BOOL CAmdEdt_AiChatView::OnEraseBkgnd(CDC* pDC)
{
	CRect rc;
	GetClientRect(&rc);
	pDC->FillSolidRect(rc, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
	return TRUE;
}

void CAmdEdt_AiChatView::OnDraw(CDC* pDC)
{
	





	if (pDC == NULL) {
		return;
	}
	CRect rcClient;
	GetClientRect(&rcClient);
	if (rcClient.IsRectEmpty()) {
		return;
	}

	












	CDC dcMem;
	CBitmap bmpMem;
	CDC* pDraw = pDC;
	if (dcMem.CreateCompatibleDC(pDC)
	    && bmpMem.CreateCompatibleBitmap(pDC, rcClient.Width(), rcClient.Height())) {
		dcMem.SelectObject(&bmpMem);
		dcMem.FillSolidRect(rcClient, CSkinMgr::Get()->m_clrDlgBg.ToCOLORREF());
		pDraw = &dcMem;
	}

	static const UINT kModeNameIds[MODE_COUNT] = {
		IDS_AI_MODE_CHAT, IDS_AI_MODE_CHAT_PDF, IDS_AI_MODE_SUMMARY, IDS_AI_MODE_MINDMAP
	};

	
	
	const int nTextRight = m_rcLangChip.IsRectEmpty() ? (rcClient.right - 12)
	                                                  : (m_rcLangChip.left - 8);
	CRect rcText(rcClient.left + 12, rcClient.top, nTextRight, rcClient.top + m_nHeaderH);
	if (rcText.right > rcText.left) {   
		const aipanel::Theme& th = aipanel::Theme::Get();
		Gdiplus::Graphics g(pDraw->GetSafeHdc());
		g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);

		




		CSkinMgr::FilleRect(g, CRect(rcClient.left, rcClient.top + m_nHeaderH - 1,
		                             rcClient.right, rcClient.top + m_nHeaderH),
		                    th.Sep(), FALSE);

		Gdiplus::RectF rf((Gdiplus::REAL)rcText.left, (Gdiplus::REAL)rcText.top,
		                  (Gdiplus::REAL)rcText.Width(), (Gdiplus::REAL)rcText.Height());
		CSkinMgr::DrawText(g, _AiText(kModeNameIds[m_nMode]), rf, FALSE, TRUE, TRUE,
		                   th.Text(), th.FontFamily(), th.EmTitle(), Gdiplus::FontStyleBold);

		DrawLangChip(pDraw);      
		DrawCloseBtn(pDraw);      

		DrawStatus(pDraw);
		DrawComposer(pDraw);
		DrawSummaryPane(pDraw);   
	}

	if (pDraw == &dcMem) {
		
		pDC->BitBlt(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(),
		            &dcMem, rcClient.left, rcClient.top, SRCCOPY);
	}
}





BOOL CAmdEdt_AiChatView::StatusBelongsToCurTab() const
{
	





	return (!m_bBusy || CurTabBusy()) ? TRUE : FALSE;
}

BOOL CAmdEdt_AiChatView::CurTabBusy() const
{
	return (m_bBusy && m_nJobMode == m_nMode) ? TRUE : FALSE;
}

void CAmdEdt_AiChatView::SyncBusyUi()
{
	





	if (m_edtInput.GetSafeHwnd()) {
		m_edtInput.EnableWindow(!CurTabBusy());
	}
	





	if (m_segBar.GetSafeHwnd()) {
		m_segBar.EnableWindow(!CurTabBusy() || m_nMode == MODE_MINDMAP);
		m_segBar.Invalidate(FALSE);
	}
	
	Invalidate(FALSE);
}

void CAmdEdt_AiChatView::SetStatus(UINT nTextId)
{
	if (m_nStatusTextId == nTextId) {
		return;
	}
	m_nStatusTextId = nTextId;

	SyncSpinTimer();
	LayoutChildren();     
	Invalidate(FALSE);
}

void CAmdEdt_AiChatView::SyncSpinTimer()
{
	








	const BOOL bCanvasWaiting =
	    (m_nMode == MODE_MINDMAP && m_wndMind.GetSafeHwnd() && !m_wndMind.HasTree())
	        ? TRUE : FALSE;
	




	const BOOL bStatusHere = (m_nStatusTextId != 0 && StatusBelongsToCurTab()) ? TRUE : FALSE;
	const BOOL bNeed = (bStatusHere || bCanvasWaiting) ? TRUE : FALSE;
	if (bNeed && !m_bSpinTimer) {
		m_bSpinTimer = (SetTimer(kIdSpinTimer, kSpinTickMs, NULL) != 0);
	} else if (!bNeed && m_bSpinTimer) {
		KillTimer(kIdSpinTimer);
		m_bSpinTimer = FALSE;
	}
}

CAmdEdt_AiChatView::SendBtnLooks CAmdEdt_AiChatView::SendLooks() const
{
	






	const BOOL bBusy = CurTabBusy();
	
	if (bBusy && m_bStreaming) {
		return SEND_PILL;
	}
	





	if (m_bBusy) {
		return SEND_DISABLED;
	}
	
	
	
	if (m_nMode == MODE_MINDMAP) {
		return SEND_PILL;
	}
	return SEND_CIRCLE;
}

CString CAmdEdt_AiChatView::SendBtnText() const
{
	const SendBtnLooks looks = SendLooks();
	if (looks == SEND_CIRCLE || looks == SEND_DISABLED) {
		return CString();   
	}
	
	if (CurTabBusy() && m_bStreaming) {
		return _AiText(m_bStopRequested ? IDS_AI_STOPPING : IDS_AI_STOP);
	}
	if (m_nMode == MODE_MINDMAP) {
		return _AiText(IDS_AI_MINDMAP_GO);
	}
	
	return _AiText(IDS_AI_SEND);
}

void CAmdEdt_AiChatView::DrawComposer(CDC* pDC)
{
	if (pDC == NULL || m_rcInputBox.IsRectEmpty()) {
		return;
	}
	













	if (m_nMode == MODE_SUMMARY || m_nMode == MODE_MINDMAP) {
		return;
	}
	const aipanel::Theme& th = aipanel::Theme::Get();
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);

	
	CRect rcBox = m_rcInputBox;
	rcBox.right += 1;
	rcBox.bottom += 1;
	




	CSkinMgr::FilleRect(g, CRect(rcBox.left, rcBox.top, rcBox.right, rcBox.bottom + 1),
	                    th.DlgBg(), FALSE);
	












	const BOOL bInputDisabled =
	    (m_edtInput.GetSafeHwnd() != NULL && !m_edtInput.IsWindowEnabled()) ? TRUE : FALSE;
	CSkinMgr::DrawRoundRect(g, rcBox, 12.0f, 1,
	                        bInputDisabled ? th.CardBorder() : th.FieldBorder(),
	                        TRUE,
	                        bInputDisabled ? th.DisabledSurface() : th.Surface());

	DrawSendButton(g);
}




void CAmdEdt_AiChatView::DrawSendButton(Gdiplus::Graphics& g)
{
	const aipanel::Theme& th = aipanel::Theme::Get();
	const SendBtnLooks looks = SendLooks();
	const CString csText = SendBtnText();
	CRect rcBtn = m_rcBtnSend;
	if (looks != SEND_CIRCLE) {
		
		int nW = 24;
		if (!csText.IsEmpty()) {
			int tw = 0, thh = 0;
			CSkinMgr::MeasureText(g, csText, th.FontFamily(), th.EmBody(),
			                      Gdiplus::FontStyleRegular, tw, thh);
			nW += tw;
		}
		rcBtn.left = rcBtn.right - nW;
		m_rcBtnSend = rcBtn;   
	}
	if (looks == SEND_DISABLED) {
		g.FillEllipse(&Gdiplus::SolidBrush(th.Sep()), rcBtn.left, rcBtn.top, rcBtn.Width(), rcBtn.Height());
		return;
	}

	





	const Gdiplus::Color clrFill = m_bBtnHover ? th.AccentHover() : th.Accent();
	const float fRadius = (float)rcBtn.Height() / 2.0f;
	CSkinMgr::DrawRoundRect(g, rcBtn, fRadius, 1, clrFill, TRUE, clrFill);

	if (looks == SEND_CIRCLE) {
		
		const Gdiplus::REAL cx = (Gdiplus::REAL)(rcBtn.left + rcBtn.Width() / 2);
		const Gdiplus::REAL cy = (Gdiplus::REAL)(rcBtn.top + rcBtn.Height() / 2);
		Gdiplus::PointF pts[3];
		pts[0].X = cx - 4; pts[0].Y = cy - 5;
		pts[1].X = cx + 5; pts[1].Y = cy;
		pts[2].X = cx - 4; pts[2].Y = cy + 5;
		Gdiplus::GraphicsPath path;
		path.AddPolygon(pts, 3);
		Gdiplus::SolidBrush br(Gdiplus::Color(255, 255, 255, 255));
		g.FillPath(&br, &path);
		return;
	}

	Gdiplus::RectF rf((Gdiplus::REAL)rcBtn.left, (Gdiplus::REAL)rcBtn.top,
	                  (Gdiplus::REAL)rcBtn.Width(), (Gdiplus::REAL)rcBtn.Height());
	CSkinMgr::DrawText(g, csText, rf, TRUE, TRUE, TRUE,
	                   Gdiplus::Color(255, 255, 255, 255), th.FontFamily(), th.EmBody(),
	                   Gdiplus::FontStyleRegular);
}











CString CAmdEdt_AiChatView::GetSourceText() const
{
	
	return m_edtSource.GetRealText();
}


void CAmdEdt_AiChatView::ClearSourceBox()
{
	
	m_edtSource.Clear();
}



void CAmdEdt_AiChatView::OnEnSourceChange()
{
	UpdateSourceScrollBar();
}

void CAmdEdt_AiChatView::UpdateSourceScrollBar()
{
	HWND h = m_edtSource.GetSafeHwnd();
	if (h == NULL) {
		return;
	}
	







	const int nLines = m_edtSource.GetLineCount();   

	CRect rcEdt;
	m_edtSource.GetClientRect(&rcEdt);

	int nLineH = 0;
	{
		CClientDC dc(&m_edtSource);
		CFont* pFont = m_edtSource.GetFont();
		CFont* pOld = (pFont != NULL) ? dc.SelectObject(pFont) : NULL;
		TEXTMETRIC tm;
		::GetTextMetrics(dc.GetSafeHdc(), &tm);
		nLineH = tm.tmHeight + tm.tmExternalLeading;
		if (pOld != NULL) {
			dc.SelectObject(pOld);
		}
	}
	if (nLineH <= 0) {
		nLineH = 16;
	}
	
	const int nVisible = (rcEdt.Height() - 4) / nLineH;
	const BOOL bNeed = (nVisible > 0) && (nLines > nVisible);
	::ShowScrollBar(h, SB_VERT, bNeed);
}

void CAmdEdt_AiChatView::DrawSummaryPane(CDC* pDC)
{
	




	if (pDC == NULL || (m_rcSrcPane.IsRectEmpty() && m_rcDivider.IsRectEmpty())) {
		return;
	}
	const aipanel::Theme& th = aipanel::Theme::Get();
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);

	
	{
		CRect rcAll = m_rcSrcPane;
		if (rcAll.IsRectEmpty() && !m_rcDivider.IsRectEmpty()) {
			rcAll = m_rcDivider;
		}
		rcAll.bottom = max(rcAll.bottom, m_rcDivider.bottom);
		CSkinMgr::FilleRect(g, rcAll, th.DlgBg(), FALSE);
	}

	const BOOL bPaneShown = !m_rcSrcPane.IsRectEmpty();
	if (bPaneShown) {
	
	CRect rcBox = m_rcSrcPane;
	rcBox.right += 1;
	rcBox.bottom += 1;
	CSkinMgr::DrawRoundRect(g, rcBox, 10.0f, 1, th.FieldBorder(), TRUE, th.Surface());
	}

	
	
	if (bPaneShown && !m_rcSrcBar.IsRectEmpty()) {
		CSkinMgr::FilleRect(g, CRect(m_rcSrcPane.left + 1, m_rcSrcBar.bottom + 1,
		                             m_rcSrcPane.right, m_rcSrcBar.bottom + 2),
		                    th.Sep(), FALSE);
	}

	
	if (bPaneShown) {
	



	int nLblW = 0, nLblH = 0;
	const int nLblLeft = m_rcSrcBar.left + 2;
	CSkinMgr::MeasureText(g, _AiText(IDS_AI_SUM_SRC), th.FontFamily(), th.EmBody(),
	                      Gdiplus::FontStyleRegular, nLblW, nLblH);
	Gdiplus::RectF rfLbl((Gdiplus::REAL)nLblLeft, (Gdiplus::REAL)m_rcSrcBar.top,
	                     (Gdiplus::REAL)(nLblW + 4), (Gdiplus::REAL)m_rcSrcBar.Height());
	CSkinMgr::DrawText(g, _AiText(IDS_AI_SUM_SRC), rfLbl, FALSE, TRUE, TRUE,
	                   th.TextMuted(), th.FontFamily(), th.EmBody(), Gdiplus::FontStyleRegular);
	





	}
	
	if (bPaneShown) {
	struct { const CRect* rc; UINT idText; int hover; } aBtn[2] = {
		{ &m_rcSrcBtnClear, IDS_AI_SUM_CLEAR, kSrcHoverClear },
		{ &m_rcSrcBtnDoc,   IDS_AI_SUM_DOC,   kSrcHoverDoc },
	};
	for (int i = 0; i < 2; ++i) {
		CRect rc = *aBtn[i].rc;
		if (rc.IsRectEmpty()) continue;
		





		const BOOL bHov = (m_nSrcHover == aBtn[i].hover);
		{
			CRect rcH = rc;
			rcH.InflateRect(3, 2);
			rcH.right += 1;
			rcH.bottom += 1;
			CSkinMgr::DrawRoundRect(g, rcH, 6.0f, 1,
			                        bHov ? th.CardBorder() : th.Sep(), TRUE,
			                        bHov ? th.AccentWeak() : th.Neutral());
		}
		









		{
			const int nIx = rc.left + 7;
			const int nIy = rc.top + (rc.Height() - kSumBtnIcon) / 2;
			if (aBtn[i].idText == IDS_AI_SUM_DOC) {
				IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
				if (pWinDC != NULL) {
					pWinDC->Attach(pDC->GetSafeHdc());
					aipanel::IconSet::Draw(
					    pWinDC,
					    aipanel::IconSet::Get().Get(ICON_AI_MENU_SUMMARIZE, kSumBtnIcon),
					    nIx, nIy);
					pWinDC->Release();
				}
			} else {
				Gdiplus::RectF rfIcon((Gdiplus::REAL)nIx, (Gdiplus::REAL)rc.top,
				                      (Gdiplus::REAL)kSumBtnIcon, (Gdiplus::REAL)rc.Height());
				CSkinMgr::DrawText(g, _T("×"), rfIcon, TRUE, FALSE, TRUE,
				                   th.Text(), th.FontFamily(), th.EmBody(),
				                   Gdiplus::FontStyleRegular);
			}
		}

		






		Gdiplus::RectF rf((Gdiplus::REAL)(rc.left + 7 + kSumBtnIcon + kSumBtnIconGap),
		                  (Gdiplus::REAL)rc.top,
		                  (Gdiplus::REAL)(rc.Width() - 7 - kSumBtnIcon - kSumBtnIconGap),
		                  (Gdiplus::REAL)rc.Height());
		CSkinMgr::DrawText(g, _AiText(aBtn[i].idText), rf, FALSE, FALSE, TRUE,
		                   th.Text(),
		                   th.FontFamily(), th.EmBody(), Gdiplus::FontStyleRegular);
	}
	}

	







	{
		CRect rcLine = m_rcDivider;
		const int nCy = (rcLine.top + rcLine.bottom) / 2;
		CSkinMgr::FilleRect(g, CRect(rcLine.left + 2, nCy, m_rcChevron.left - 8, nCy + 1),
		                    th.CardBorder(), FALSE);
		CSkinMgr::FilleRect(g, CRect(m_rcChevron.right + 8, nCy, rcLine.right - 2, nCy + 1),
		                    th.CardBorder(), FALSE);
		{
			CRect rcD = m_rcChevron;
			rcD.right += 1;
			rcD.bottom += 1;
			CSkinMgr::DrawRoundRect(g, rcD, (float)rcD.Height() / 2.0f, 1,
			                        th.CardBorder(), TRUE, th.Surface());
		}
		
		const int cx = (m_rcChevron.left + m_rcChevron.right) / 2;
		const int cy = (m_rcChevron.top + m_rcChevron.bottom) / 2;
		const int d = 3;
		const int dy = 2;   
		Gdiplus::Pen pen(th.TextMuted(), 1.4f);
		g.DrawLine(&pen, (Gdiplus::REAL)(cx - d), (Gdiplus::REAL)(cy - dy),
		           (Gdiplus::REAL)cx, (Gdiplus::REAL)(cy + dy));
		g.DrawLine(&pen, (Gdiplus::REAL)cx, (Gdiplus::REAL)(cy + dy),
		           (Gdiplus::REAL)(cx + d), (Gdiplus::REAL)(cy - dy));
	}

	
	if (bPaneShown) {
		DrawSendButton(g);
	}

	







}

void CAmdEdt_AiChatView::DrawStatus(CDC* pDC)
{
	








	if (pDC == NULL || m_nStatusTextId == 0 || !StatusBelongsToCurTab()) {
		return;
	}
	const aipanel::Theme& th = aipanel::Theme::Get();
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);

	






	CRect rcBar = m_rcStatusBand;
	if (rcBar.IsRectEmpty() || rcBar.top < 0) {
		return;
	}

	








	CSkinMgr::FilleRect(g, CRect(rcBar.left, rcBar.top, rcBar.right, rcBar.bottom),
	                    th.DlgBg(), FALSE);

	
	const int nR = 7;
	CRect rcSpin(rcBar.left + 2, rcBar.top + (rcBar.Height() - nR * 2) / 2,
	             rcBar.left + 2 + nR * 2, rcBar.top + (rcBar.Height() - nR * 2) / 2 + nR * 2);
	Gdiplus::Pen pen(th.Accent(), 1.8f);
	g.DrawArc(&pen, (Gdiplus::REAL)rcSpin.left, (Gdiplus::REAL)rcSpin.top,
	          (Gdiplus::REAL)rcSpin.Width(), (Gdiplus::REAL)rcSpin.Height(),
	          (Gdiplus::REAL)m_nSpinPhase, 90.0f);

	Gdiplus::RectF rf((Gdiplus::REAL)(rcSpin.right + 6), (Gdiplus::REAL)rcBar.top,
	                  (Gdiplus::REAL)(rcBar.right - rcSpin.right - 6), (Gdiplus::REAL)rcBar.Height());
	








	CString csStatus = _AiText(m_nStatusTextId);
	if (m_bBusy && m_dwJobStart != 0) {
		csStatus.AppendFormat(_T("  %us"),
		                      (unsigned)((::GetTickCount() - m_dwJobStart) / 1000));
	}
	CSkinMgr::DrawText(g, csStatus, rf, FALSE, TRUE, TRUE,
	                   th.TextMuted(), th.FontFamily(), th.EmSmall(), Gdiplus::FontStyleRegular);
}





void CAmdEdt_AiChatView::OnLButtonDown(UINT nFlags, CPoint point)
{
	
	if (!m_rcBtnSend.IsRectEmpty() && m_rcBtnSend.PtInRect(point)) {
		m_bBtnHover = TRUE;
		InvalidateRect(m_rcBtnSend, FALSE);
	}
	if (!m_rcLangChip.IsRectEmpty() && m_rcLangChip.PtInRect(point)) {
		m_ptLangDown = point;   
	}
	CView::OnLButtonDown(nFlags, point);
}

void CAmdEdt_AiChatView::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (!m_rcBtnClose.IsRectEmpty() && m_rcBtnClose.PtInRect(point)) {
		ClosePanel();
		return;
	}
	if (!m_rcLangChip.IsRectEmpty() && m_rcLangChip.PtInRect(point)
	    && m_rcLangChip.PtInRect(m_ptLangDown)) {
		ShowLangDrop();     
	}
	else if (!m_rcBtnSend.IsRectEmpty() && m_rcBtnSend.PtInRect(point)) {
		OnSend();   
	}
	else if (!m_rcSrcBtnDoc.IsRectEmpty() && m_rcSrcBtnDoc.PtInRect(point)) {
		







		m_bForceDocSummary = TRUE;
		OnSend();
		m_bForceDocSummary = FALSE;
	}
	else if (!m_rcSrcBtnClear.IsRectEmpty() && m_rcSrcBtnClear.PtInRect(point)) {
		
		ClearSourceBox();
		m_arrTurns[MODE_SUMMARY].RemoveAll();
		ClearNotice();
		RenderTranscript();
		Invalidate(FALSE);
	}
	CView::OnLButtonUp(nFlags, point);
}

void CAmdEdt_AiChatView::OnMouseMove(UINT nFlags, CPoint point)
{
	const BOOL bHover = (!m_rcBtnSend.IsRectEmpty() && m_rcBtnSend.PtInRect(point));
	if (bHover != m_bBtnHover) {
		m_bBtnHover = (bHover != FALSE);
		InvalidateRect(m_rcBtnSend, FALSE);
	}
	
	{
		const BOOL bHov = (!m_rcBtnClose.IsRectEmpty() && m_rcBtnClose.PtInRect(point));
		if (bHov != m_bCloseHover) {
			m_bCloseHover = bHov;
			InvalidateRect(m_rcBtnClose, FALSE);
		}
	}
	
	{
		const BOOL bHov = (!m_rcLangChip.IsRectEmpty() && m_rcLangChip.PtInRect(point));
		if (bHov != m_bLangChipHover) {
			m_bLangChipHover = bHov;
			InvalidateRect(m_rcLangChip, FALSE);
		}
	}
	
	{
		const int nOld = m_nSrcHover;
		int nNew = kSrcHoverNone;
		if (!m_rcSrcBtnDoc.IsRectEmpty() && m_rcSrcBtnDoc.PtInRect(point))         nNew = kSrcHoverDoc;
		else if (!m_rcSrcBtnClear.IsRectEmpty() && m_rcSrcBtnClear.PtInRect(point)) nNew = kSrcHoverClear;
		else if (!m_rcBtnSend.IsRectEmpty() && m_rcBtnSend.PtInRect(point))         nNew = kSrcHoverSend;
		if (nNew != nOld) {
			m_nSrcHover = nNew;
			






			if (!m_rcSrcBtnDoc.IsRectEmpty()) {
				CRect r = m_rcSrcBtnDoc;
				r.InflateRect(4, 3);   
				InvalidateRect(r, FALSE);
			}
			if (!m_rcSrcBtnClear.IsRectEmpty()) {
				CRect r = m_rcSrcBtnClear;
				r.InflateRect(4, 3);
				InvalidateRect(r, FALSE);
			}
		}
	}
	TRACKMOUSEEVENT tme;
	tme.cbSize = sizeof(TRACKMOUSEEVENT);
	tme.dwFlags = TME_LEAVE;
	tme.hwndTrack = m_hWnd;
	tme.dwHoverTime = 0;
	::TrackMouseEvent(&tme);
	CView::OnMouseMove(nFlags, point);
}

LRESULT CAmdEdt_AiChatView::OnMouseLeave(WPARAM, LPARAM)
{
	if (m_bCloseHover) {
		m_bCloseHover = FALSE;
		InvalidateRect(m_rcBtnClose, FALSE);
	}
	if (m_bBtnHover) {
		m_bBtnHover = FALSE;
		InvalidateRect(m_rcBtnSend, FALSE);
	}
	return 0;
}







void CAmdEdt_AiChatView::BuildLangList(CStringArray& arrNames, std::vector<int>& arrIds)
{
	arrNames.RemoveAll();
	arrIds.clear();
	const int nLans = _CountLangs();
	for (int i = 0; i < nLans; ++i) {
		int iLanID = 0;
		UINT uTitleID = 0;
		if (!_GetLang(i, iLanID, uTitleID) || iLanID == 0) {
			continue;
		}
		if (_LoadLanBCP47(iLanID) == NULL) {
			continue;   
		}
		arrNames.Add(CAmdEdt_LanguageMgr::LoadString("AmindPDF", uTitleID));
		arrIds.push_back(iLanID);
	}
}

CString CAmdEdt_AiChatView::LangNameOf(int iLanId)
{
	CStringArray arrNames;
	std::vector<int> arrIds;
	BuildLangList(arrNames, arrIds);
	for (size_t i = 0; i < arrIds.size(); ++i) {
		if (arrIds[i] == iLanId && (int)i < arrNames.GetSize()) {
			return arrNames.GetAt((int)i);
		}
	}
	
	return (arrNames.GetSize() > 0) ? arrNames.GetAt(0) : CString();
}





void CAmdEdt_AiChatView::ShowLangDrop()
{
	if (m_rcLangChip.IsRectEmpty()) {
		return;
	}
	CStringArray arrNames;
	std::vector<int> arrIds;
	BuildLangList(arrNames, arrIds);
	if (arrNames.GetSize() <= 0) {
		return;
	}

	CAmdEdt_DropWnd dropwnd(this);
	dropwnd.m_bShowDropWndTop = FALSE;          
	CRect rcWin = m_rcLangChip;
	ClientToScreen(&rcWin);                     
	dropwnd.m_ptShow.x = rcWin.left;
	dropwnd.m_ptShow.y = rcWin.bottom + 2;
	dropwnd.SetMinWidth(rcWin.Width());
	dropwnd.SetBgClr(CSkinMgr::Get()->m_clrDlgBg);
	dropwnd.SetItemHeight(32);

	for (int i = 0; i < arrNames.GetSize(); ++i) {
		CAmdEdt_DropItem* p = dropwnd.AddItem(arrNames.GetAt(i));
		if (p == NULL) {
			continue;
		}
		p->SetColors(CSkinMgr::Get()->m_clrDlgCmbItemN,
		             CSkinMgr::Get()->m_clrDlgCmbItemHov,
		             CSkinMgr::Get()->m_clrDlgCmbItemSel);
		p->SetItemData(arrIds[i]);
		p->SetTextColors(CSkinMgr::Get()->m_clrDlgCmbItemTextN,
		                 CSkinMgr::Get()->m_clrDlgCmbItemTextCold,
		                 CSkinMgr::Get()->m_clrDlgCmbItemTextHov,
		                 CSkinMgr::Get()->m_clrDlgCmbItemTextSel);
		
		if (arrIds[i] == m_iLangTo) {
			dropwnd.SetSelItem(i);
		}
	}

	if (IDOK == dropwnd.DoModal()) {
		CAmdEdt_DropItem* pSel = dropwnd.GeSelItem();
		if (pSel != NULL) {
			const int iLan = pSel->GetItemData();
			if (iLan != m_iLangTo) {
				m_iLangTo = iLan;
				LayoutChildren();     
				InvalidateRect(m_rcLangChip, FALSE);
			}
		}
	}
}


void CAmdEdt_AiChatView::DrawLangChip(CDC* pDC)
{
	if (pDC == NULL || m_rcLangChip.IsRectEmpty()) {
		return;
	}
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);
	const aipanel::Theme& th = aipanel::Theme::Get();
	CRect rc = m_rcLangChip;
	CRect rcDraw = rc;
	rcDraw.right += 1;
	rcDraw.bottom += 1;
	
	CSkinMgr::DrawRoundRect(g, rcDraw, (float)rc.Height() / 2.0f, 1,
	                        m_bLangChipHover ? th.CardBorder() : th.Sep(), TRUE, th.Surface());

	





	const int nIcon = 14;
	{
		const int nIx = rc.left + 9;
		const int nIy = rc.top + (rc.Height() - nIcon) / 2;
		IPDF_WindowsDevice* pWinDC = PDSDK_CreateWindowsDevice();
		if (pWinDC != NULL) {
			pWinDC->Attach(pDC->GetSafeHdc());
			aipanel::IconSet::Draw(pWinDC,
			                       aipanel::IconSet::Get().Get(ICON_AI_MENU_GLOBE, nIcon),
			                       nIx, nIy);
			pWinDC->Release();
		}
	}

	
	const int nCaretW = 9;
	const int cx = rc.right - 12 - nCaretW / 2;
	const int cy = (rc.top + rc.bottom) / 2;
	{
		Gdiplus::PointF pts[3];
		pts[0].X = (Gdiplus::REAL)(cx - 3); pts[0].Y = (Gdiplus::REAL)(cy - 1);
		pts[1].X = (Gdiplus::REAL)(cx + 3); pts[1].Y = (Gdiplus::REAL)(cy - 1);
		pts[2].X = (Gdiplus::REAL)cx;       pts[2].Y = (Gdiplus::REAL)(cy + 2);
		Gdiplus::GraphicsPath path;
		path.AddPolygon(pts, 3);
		Gdiplus::SolidBrush br(m_bLangChipHover ? th.TextMuted() : th.TextFaint());
		g.FillPath(&br, &path);
	}

	
	const int nTextLeft = rc.left + 9 + 14 + 6;
	Gdiplus::RectF rf((Gdiplus::REAL)nTextLeft, (Gdiplus::REAL)rc.top,
	                  (Gdiplus::REAL)(rc.right - 12 - nCaretW - 6 - nTextLeft),
	                  (Gdiplus::REAL)rc.Height());
	CSkinMgr::DrawText(g, LangNameOf(m_iLangTo), rf, FALSE, TRUE, TRUE,
	                   m_bLangChipHover ? th.Text() : th.TextMuted(),
	                   th.FontFamily(), th.EmSmall(), Gdiplus::FontStyleRegular);
}

HBRUSH CAmdEdt_AiChatView::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	









	if ((nCtlColor == CTLCOLOR_EDIT || nCtlColor == CTLCOLOR_STATIC)
	    && pWnd != NULL && pDC != NULL) {
		const HWND h = pWnd->GetSafeHwnd();
		if (h == m_edtInput.GetSafeHwnd() || h == m_edtSource.GetSafeHwnd()) {
			const aipanel::Theme& th = aipanel::Theme::Get();
			
			
			const BOOL bHint =
			    (h == m_edtSource.GetSafeHwnd() && m_edtSource.IsShowingPlaceholder());
			
			const BOOL bDisabled = pWnd->IsWindowEnabled() ? FALSE : TRUE;
			const Gdiplus::Color clrBg =
			    bDisabled ? th.DisabledSurface() : th.Surface();
			






			pDC->SetTextColor(
			    (bDisabled ? th.TextHintOn(clrBg)
			               : (bHint ? th.TextHintOn(clrBg) : th.Text())).ToCOLORREF());
			pDC->SetBkColor(clrBg.ToCOLORREF());
			const COLORREF clrBrush = clrBg.ToCOLORREF();
			if (bDisabled) {
				if (m_brEditBgDis.GetSafeHandle() == NULL || m_clrBrEditBgDis != clrBrush) {
					if (m_brEditBgDis.GetSafeHandle()) {
						m_brEditBgDis.DeleteObject();
					}
					m_brEditBgDis.CreateSolidBrush(clrBrush);
					m_clrBrEditBgDis = clrBrush;
				}
				return (HBRUSH)m_brEditBgDis.GetSafeHandle();
			}
			if (m_brEditBg.GetSafeHandle() == NULL || m_clrBrEditBg != clrBrush) {
				if (m_brEditBg.GetSafeHandle()) {
					m_brEditBg.DeleteObject();
				}
				m_brEditBg.CreateSolidBrush(clrBrush);
				m_clrBrEditBg = clrBrush;
			}
			return (HBRUSH)m_brEditBg.GetSafeHandle();
		}
	}
	return CView::OnCtlColor(pDC, pWnd, nCtlColor);
}

LRESULT CAmdEdt_AiChatView::OnThemeChanged(WPARAM , LPARAM )
{
	
	
	aipanel::Theme::Get().Refresh();
	m_transcript.RefreshTheme();
	Invalidate(FALSE);
	return 0;
}

void CAmdEdt_AiChatView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);
	LayoutChildren();
}

void CAmdEdt_AiChatView::DrawCloseBtn(CDC* pDC)
{
	if (m_rcBtnClose.IsRectEmpty() || NULL == pDC) return;
	Gdiplus::Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
	g_DrawDlgCloseButton(g, m_rcBtnClose, m_bCloseHover);
}

void CAmdEdt_AiChatView::ClosePanel()
{
	CAmdEdt_RightPanelView* pRight = DYNAMIC_DOWNCAST(CAmdEdt_RightPanelView, GetParent());
	if (pRight != NULL && pRight->m_pPDFView != NULL) {
		pRight->m_pPDFView->ShowRightPanel(FALSE, TYPE_RIGHT_PANE_AI, NULL, NULL);
	}
}

void CAmdEdt_AiChatView::LayoutChildren()
{
	CRect rcClient;
	GetClientRect(&rcClient);
	if (rcClient.IsRectEmpty()) {
		return;
	}

	const int nGap = 12;   

	








	
	{
		const int nH = 28;   
		
		int nTextW = 0, nTmp = 0;
		CDC* pDC = GetDC();
		if (pDC != NULL) {
			Gdiplus::Graphics gg(pDC->GetSafeHdc());
			CSkinMgr::MeasureText(gg, LangNameOf(m_iLangTo), aipanel::Theme::Get().FontFamily(),
			                      aipanel::Theme::Get().EmSmall(), Gdiplus::FontStyleRegular,
			                      nTextW, nTmp);
			ReleaseDC(pDC);
		}
		
		
		const int nCloseGap = 8;
		m_rcBtnClose.SetRect(rcClient.right - 36, rcClient.top + 10,
		                     rcClient.right - 10, rcClient.top + 36);
		if (m_rcBtnClose.left < rcClient.left + nGap + 80) {
			m_rcBtnClose.SetRectEmpty();
		}

		
		const int nW = 9 + 14 + 6 + nTextW + 6 + 10 + 12;
		const int nChipRight = m_rcBtnClose.IsRectEmpty()
		    ? (rcClient.right - nGap)
		    : (m_rcBtnClose.left - nCloseGap);
		CRect rcLang(nChipRight - nW, rcClient.top + (m_nHeaderH - nH) / 2,
		             nChipRight, rcClient.top + (m_nHeaderH - nH) / 2 + nH);
		if (rcLang.left > rcClient.left + nGap + 40) {
			m_rcLangChip = rcLang;
		} else {
			m_rcLangChip.SetRectEmpty();   
		}
	}

	













	const int nSegH = m_segBar.CalcHeight(rcClient.Width());

	
	const BOOL bMind = (m_nMode == MODE_MINDMAP);
	



	const BOOL bSum = (m_nMode == MODE_SUMMARY);
	const int nBoxH = (bMind || bSum) ? 0 : m_nInputHeight;
	const int nBoxBottom = rcClient.bottom - nGap;
	m_rcInputBox.SetRect(rcClient.left + nGap, nBoxBottom - nBoxH,
	                     rcClient.right - nGap, nBoxBottom);
	if (bSum) {
		m_rcInputBox.SetRectEmpty();   
	}

	
	







	const BOOL bBandCoveredByCanvas =
	    (m_nMode == MODE_MINDMAP && m_nStatusTextId == IDS_AI_THINKING);
	




	const int nStatusH = (m_nStatusTextId != 0 && !bBandCoveredByCanvas
	                      && StatusBelongsToCurTab()) ? 20 : 0;

	







	const int nComposerTop = nBoxBottom - m_nInputHeight;
	



	const int nSegGap = 8;
	






	











	const int kMindmapSendBtnH = 30;   
	const int nSegTop = bMind
	    ? (rcClient.bottom - nGap - kMindmapSendBtnH - nSegGap - nSegH)
	    : (nComposerTop - nStatusH - nSegGap - nSegH);

	







	m_rcStatusBand.SetRectEmpty();
	if (nStatusH > 0) {
		m_rcStatusBand.SetRect(rcClient.left + nGap, nSegTop - nStatusH,
		                       rcClient.right - nGap, nSegTop);
	}
	const BOOL bSegFits = (nSegTop > rcClient.top + m_nHeaderH);
	



	const int nSegPlaceTop = bSegFits ? nSegTop : (rcClient.top + m_nHeaderH);
	if (m_segBar.GetSafeHwnd()) {
		







		m_segBar.MoveWindow(rcClient.left + nGap, nSegPlaceTop,
		                    rcClient.Width() - nGap * 2, nSegH);
	}
	
	








	const int nBottom = bSegFits
	    ? (nSegTop - nStatusH - nGap)
	    : (rcClient.top + m_nHeaderH);

	
	int nContentTop = rcClient.top + m_nHeaderH;
	
	int nContentBottom = nBottom;
	if (bSum) {
		










		const int nCardPad = 10;

		
		m_rcSrcPane.SetRect(rcClient.left + nGap, nContentTop, rcClient.right - nGap,
		                    nContentTop + m_nSourceH);

		






		const int nBarH = 34;
		m_rcSrcBar.SetRect(m_rcSrcPane.left + nCardPad, m_rcSrcPane.top + 4,
		                   m_rcSrcPane.right - nCardPad, m_rcSrcPane.top + 4 + nBarH);
		{
			const aipanel::Theme& thBar = aipanel::Theme::Get();
			const int nTxtH = 18;
			




			const int nIconW = kSumBtnIcon + kSumBtnIconGap;
			const int nCy = m_rcSrcBar.top + (nBarH - nTxtH) / 2;
			int rx = m_rcSrcBar.right;
			
			CDC* pDC = GetDC();
			if (pDC != NULL) {
				Gdiplus::Graphics gg(pDC->GetSafeHdc());
				int wClear = 0, hTmp = 0, wDoc = 0;
				
				CSkinMgr::MeasureText(gg, _AiText(IDS_AI_SUM_CLEAR), thBar.FontFamily(),
				                      thBar.EmBody(), Gdiplus::FontStyleRegular, wClear, hTmp);
				CSkinMgr::MeasureText(gg, _AiText(IDS_AI_SUM_DOC), thBar.FontFamily(),
				                      thBar.EmBody(), Gdiplus::FontStyleRegular, wDoc, hTmp);
				
				
				m_rcSrcBtnClear.SetRect(rx - nIconW - wClear - 14, nCy, rx, nCy + nTxtH);
				
				
				rx -= (nIconW + wClear + 14 + 12);
				m_rcSrcBtnDoc.SetRect(rx - nIconW - wDoc - 14, nCy, rx, nCy + nTxtH);
				ReleaseDC(pDC);
			}
		}

		
		const int nFootH = 34;   
		const int nFootTop = m_rcSrcPane.bottom - 6 - nFootH;
		CRect rcEdt(m_rcSrcPane.left + nCardPad, m_rcSrcBar.bottom + 4,
		            m_rcSrcPane.right - nCardPad, nFootTop);
		if (rcEdt.bottom < rcEdt.top) {
			rcEdt.bottom = rcEdt.top;
		}
		if (m_edtSource.GetSafeHwnd()) {
			m_edtSource.MoveWindow(rcEdt);
		}
		UpdateSourceScrollBar();   

		
		m_rcBtnSend.SetRect(m_rcSrcPane.right - nCardPad - 32, nFootTop + 1,
		                    m_rcSrcPane.right - nCardPad, nFootTop + 1 + 32);

		
		const int nDivH = 22;
		const int nDivTop = m_rcSrcPane.bottom + 6;
		m_rcDivider.SetRect(m_rcSrcPane.left, nDivTop, m_rcSrcPane.right, nDivTop + nDivH);
		const int nCh = 22;
		m_rcChevron.SetRect((m_rcDivider.left + m_rcDivider.right) / 2 - nCh / 2,
		                    (m_rcDivider.top + m_rcDivider.bottom) / 2 - nCh / 2,
		                    (m_rcDivider.left + m_rcDivider.right) / 2 + nCh / 2,
		                    (m_rcDivider.top + m_rcDivider.bottom) / 2 + nCh / 2);

		
		nContentTop = m_rcDivider.bottom;

		











		const int nResH = nBottom - nContentTop;
		if (nResH > 0 && m_transcript.GetSafeHwnd()) {
			m_transcript.MoveWindow(rcClient.left, nContentTop, rcClient.Width(), nResH);
		}
		if (m_wndMind.GetSafeHwnd()) {
			m_wndMind.ShowWindow(SW_HIDE);
		}
		if (m_edtInput.GetSafeHwnd()) {
			m_edtInput.ShowWindow(SW_HIDE);
		}
		return;
	}
	const int nContentH = nContentBottom - nContentTop;
	if (nContentH > 0) {
		if (m_transcript.GetSafeHwnd()) {
			m_transcript.MoveWindow(rcClient.left, nContentTop, rcClient.Width(), nContentH);
		}
		if (m_wndMind.GetSafeHwnd()) {
			m_wndMind.MoveWindow(rcClient.left, nContentTop, rcClient.Width(), nContentH);
		}
	}

	
	const int nPad = 8;
	const int nBtnH = 30;
	if (bMind) {
		
		const int nW = 96;
		m_rcBtnSend.SetRect(rcClient.right - nGap - nW, rcClient.bottom - nGap - nBtnH,
		                    rcClient.right - nGap, rcClient.bottom - nGap);
		m_rcInputBox.SetRectEmpty();
		return;
	}
	m_rcBtnSend.SetRect(m_rcInputBox.right - nPad - nBtnH, m_rcInputBox.bottom - nPad - nBtnH,
	                    m_rcInputBox.right - nPad, m_rcInputBox.bottom - nPad);
	

	if (m_edtInput.GetSafeHwnd()) {
		CRect rcEdt(m_rcInputBox.left + nPad, m_rcInputBox.top + nPad,
		            m_rcInputBox.right - nPad, m_rcInputBox.bottom - nPad - nBtnH - 4);
		if (rcEdt.bottom < rcEdt.top) {
			rcEdt.bottom = rcEdt.top;
		}
		m_edtInput.MoveWindow(rcEdt);
	}

	










	RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
}