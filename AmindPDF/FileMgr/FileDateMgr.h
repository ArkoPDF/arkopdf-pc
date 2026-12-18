#pragma once
class iAmdEdt_Progress;

class CAmdEdt_RecntFileListMgr
{
public:
	CAmdEdt_RecntFileListMgr(){}
	~CAmdEdt_RecntFileListMgr(){}
	BOOL IsRecordExist(const CString& csFile, int& iRec);
	void AddRecord(const CString& csFile, BOOL bStick);
	void GetRecord(int i, CString& csFile, BOOL& bStick);
	int CountRecord();
	void DeleteRecord(int i);
	void DeleteRecord(const CString& csFile);
	void MoveUp(int iRecord);
	void MoveDown(int iRecord);
	void MoveTop(int iRecord);
	void ResetRecord(int i, const CString& csFile, BOOL bStick);
	void ResetRecord(const CString& csOldFile, const CString& csFile, BOOL bStick=-1);
	void SetStick(int i, BOOL bStick);
	void ClearAll();
};

class CAmdEdt_StarFileMgr
{
public:
	CAmdEdt_StarFileMgr() {}
	~CAmdEdt_StarFileMgr() {}
	int CountStarredFiles();
	void GetRecord(int i, CString& csFile, CString& csSrvFID, CString& csModDate, CString& csSize);
	void AddRecord(const CString& csFile, const CString& csSrvFID, const CString& csModDate, const CString& csSize);
	void DeleteRecord(const CString& csFile);
	void DeleteRecordByFileID(const CString& csFileID);
	BOOL IsStarred(const CString& csFile);
	BOOL IsStarredCloudFile(const CString& csFileID);

	void MoveUp(int iRecord);
	void MoveDown(int iRecord);
	void MoveTop(int iRecord);
	void ResetRecord(int i, const CString& csFile, const CString& csSrvID, const CString& csModDate, const CString& csSize);
	void ResetRecord(const CString& csOldFile, const CString& csFile, const CString& csSrvID, const CString& csModDate, const CString& csSize);
	void ClearAll();
};


#define CLOUD_FILE_CHANGED_UNCHANG				0
#define CLOUD_FILE_CHANGED_IN_CLOUD				1
#define CLOUD_FILE_CHANGED_IN_LOCAL				2

struct _SrvFileItem
{
	CString m_csObjKey;
	CString m_csSrvFile;
	CString m_csSrvMD5;
	CString m_csSrvDate;
	CString m_csSrvFID;
	CString m_csFileSize;
	
	CString m_csLocalPath; 
	int m_nChanged; 
};
CTime _TimeStrToCTime(const CString& csTime);

class CAmdEdt_CloudFileMgr
{
public:
	CAmdEdt_CloudFileMgr() {}
	~CAmdEdt_CloudFileMgr();

	BOOL IsCloudFile(CString& csFile);
	int GetFileListFromSrv(const CStringA& bsToken);
	int CountFile() { return m_arrCloudFiles.GetSize(); }
	void MapLocal();
	CString GetFileName(int iFile);
	CString GetSrvKey(int iFile);
	CString GetFileMD5(int iFile);
	CString GetLastModifyDate(int iFile);
	CString GetLocalMapping(int iFile);
	CString GetFileSize(int iFile);
	CString GetFileID(int iFile);
	CString GetFileByID(const CString& csID);
	BOOL IsMappedWithLocal(const CString& csID);

	int IsChanged(int iFile);
	BOOL UpdateFile(const CString& csFile, const CString& csTitle, const CString& csSrvFID, iAmdEdt_Progress* pProgress);
	BOOL UploadFile(const CString& csFile, const CString& csTitle, CString& csObjKey, iAmdEdt_Progress* pProgress);
	BOOL DownloadFile(const CString& csDest, const CString& csSrvFID, iAmdEdt_Progress* pProgress);
	BOOL IsCloudFileExist(const CString& csTitle);
	BOOL DeleteFile(const CString& csSrvFID);
	
	int CountRecord();
	void GetRecord(int i, CString& csFile, CString& csID);
	void SetRecord(int i, const CString& csFile, const CString& csID);
	void AddRecord(const CString& csFile, const CString& csID);
	void DeleteRecord(const CString& csLocalFile);
	void DeleteRecordByFID(const CString& csFID);

	CString m_csErro;
protected:
	CTypedPtrArray<CPtrArray, _SrvFileItem*> m_arrCloudFiles;
};

class CAmdEdt_FileClasicMgr
{
public:
	CAmdEdt_FileClasicMgr() {}
	~CAmdEdt_FileClasicMgr() {}

	BOOL IsClassicExist(const CString& csClassic);
	void NewClassic(const CString& csClassic);
	void AddClassicDescribe(const CString& csClassic, const CString& csDesc);
	CString GetClassicDescribe(const CString& csClassic);
	void UpdateClassicDescribe(const CString& csClassic, const CString& csDesc);
	int CountClassic();
	CString GetClassic(int iC);
	void DeleteClassic(const CString& csClassic);
	

	void AddFile(const CString& csClassic, const CString& csFile);
	void DeleteFile(const CString& csClassic, const CString& csFile);
	int CountFile(const CString& csClassic);
	CString GetFile(const CString& csClassic, int iFile);
	
};