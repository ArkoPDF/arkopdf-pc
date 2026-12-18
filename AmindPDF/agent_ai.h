#pragma once
struct _CmdItem;
class CAmdEdt_AiAgent
{
public:
	CAmdEdt_AiAgent();
	~CAmdEdt_AiAgent();

	BOOL DoJob(_CmdItem* pCmdItem);

	
	void SetResultMsg(const CString& cs) { m_csResultMsg = cs; }
	CString GetResultMsg() const { return m_csResultMsg; }

public:
	BOOL DoGotoPage(_CmdItem* pCmdItem);
	BOOL DoSearch(_CmdItem* pCmdItem);
	BOOL DoAdvSearch(_CmdItem* pCmdItem);
	BOOL DoReplace(_CmdItem* pCmdItem);
	BOOL DoEdit(_CmdItem* pCmdItem);
	BOOL DoBlankPage(_CmdItem* pCmdItem);
	BOOL DoConvert(_CmdItem* pCmdItem);
	BOOL DoDelPage(_CmdItem* pCmdItem);
	BOOL DoExtractPage(_CmdItem* pCmdItem);
	BOOL DoMovePage(_CmdItem* pCmdItem);
	BOOL DoRotatePage(_CmdItem* pCmdItem);
	BOOL DoInsertPage(_CmdItem* pCmdItem);
	BOOL DoRepalcePage(_CmdItem* pCmdItem);
	BOOL DoAddBackground(_CmdItem* pCmdItem);
	BOOL DoUpdateBackground(_CmdItem* pCmdItem);
	BOOL DoRemoveBackground(_CmdItem* pCmdItem);
	BOOL DoAddWatermark(_CmdItem* pCmdItem);
	BOOL DoUpdateWatermark(_CmdItem* pCmdItem);
	BOOL DoRemoveWatermark(_CmdItem* pCmdItem);
	BOOL DoAddHF(_CmdItem* pCmdItem);
	BOOL DoUpdateHF(_CmdItem* pCmdItem);
	BOOL DoRemoveHF(_CmdItem* pCmdItem);
	BOOL DoAddBates(_CmdItem* pCmdItem);
	BOOL DoRemoveBates(_CmdItem* pCmdItem);
	BOOL DoAddPwd(_CmdItem* pCmdItem);
	BOOL DoModifyPwd(_CmdItem* pCmdItem);
	BOOL DoRemovePwd(_CmdItem* pCmdItem);
	BOOL DoSetPerm(_CmdItem* pCmdItem);
	BOOL DoRemovePerm(_CmdItem* pCmdItem);
	BOOL DoRedact(_CmdItem* pCmdItem);
	BOOL DoSave(_CmdItem* pCmdItem);
	BOOL DoSaveAs(_CmdItem* pCmdItem);
	BOOL DoSplit(_CmdItem* pCmdItem);
	BOOL DoCombin(_CmdItem* pCmdItem);
	BOOL DoExportImg(_CmdItem* pCmdItem);
	BOOL DoRemoveImg(_CmdItem* pCmdItem);
	BOOL DoTranslatePDF(_CmdItem* pCmdItem);
	BOOL DoSummarizePDF(_CmdItem* pCmdItem);
	BOOL DoMindmapPDF(_CmdItem* pCmdItem);
	BOOL DoChatPDF(_CmdItem* pCmdItem);
	BOOL DoOCRPDF(_CmdItem* pCmdItem);
	BOOL DoDoubleLayerPDF(_CmdItem* pCmdItem);
	BOOL DoCompressPDF(_CmdItem* pCmdItem);
	BOOL DoComparePDF(_CmdItem* pCmdItem);
	BOOL DoSignPDF(_CmdItem* pCmdItem);
	BOOL DoDigitalSignPDF(_CmdItem* pCmdItem);
	BOOL DoAddStamp(_CmdItem* pCmdItem);

protected:
	CString m_csResultMsg;
};