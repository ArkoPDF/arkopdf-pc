#include "pch.h"
#include "../AmindPDF.h"
#include "arkopdf/Provider.h"
#include "FileDateMgr.h"
#include "../online/online.h"
#include "../ExternalModule/json/include/json/json.h"
#include "../Amd_Register.h"
#include "../toolpane/filelistBtn.h"
BOOL CAmdEdt_RecntFileListMgr::IsRecordExist(const CString& csFile, int& iRec)
{
	int n = CountRecord();
	for (int i = 0; i < n; i++) {
		CString cs;
		BOOL bStick = FALSE;
		GetRecord(i, cs, bStick);
		if (0 == csFile.Compare(cs)) {
			iRec = i;
			return TRUE;
		}
	}
	return FALSE;
}
void CAmdEdt_RecntFileListMgr::AddRecord(const CString& csFile, BOOL bStick)
{
	int iRec = -1;
	if (IsRecordExist(csFile, iRec)) {
		
		if (iRec > 0) {
			MoveTop(iRec);
		}
		
		return;
	}
	int n = CountRecord();
	CAmdEdt_RegisterMgr Reg;
	CString csSeg = L"RecentFiles";
	csSeg += L"\\";
	CString csID;
	csID.Format(L"%d", n + 1);
	csSeg += csID;
	Reg.WriteProfileString(csSeg, L"File", csFile);
	Reg.WriteProfileInt(csSeg, L"Stick", bStick);
	
	MoveTop(n);

}
void CAmdEdt_RecntFileListMgr::GetRecord(int i, CString& csFile, BOOL& bStick)
{
	CString csID;
	csID.Format(L"%d", i + 1);
	CString csSeg = L"RecentFiles";
	csSeg += L"\\";
	csSeg += csID;
	CAmdEdt_RegisterMgr Reg;
	bStick = Reg.GetProfileInt(csSeg, L"Stick", 1);
	csFile = Reg.GetProfileString(csSeg, L"File", NULL);
}
int CAmdEdt_RecntFileListMgr::CountRecord()
{
	CAmdEdt_RegisterMgr Reg;
	CString csSeg = L"RecentFiles";
	return Reg.GetKeyCounts(csSeg);
}
void CAmdEdt_RecntFileListMgr::DeleteRecord(const CString& csFile)
{
	int n = CountRecord();
	for (int j = 0; j < n; j++) {
		CString cs;
		BOOL bStick = FALSE;
		GetRecord(j, cs, bStick);
		if (0 == csFile.Compare(cs)) {
			DeleteRecord(j);
			return;
		}
	}
}
void CAmdEdt_RecntFileListMgr::DeleteRecord(int i) {
	int n = CountRecord();
	for (int j = i+1; j < n; j++) {
		MoveUp(j);
	}
	CString csID;
	csID.Format(L"%d", n);
	CString csSeg = L"RecentFiles";
	csSeg += L"\\";
	csSeg += csID;
	CAmdEdt_RegisterMgr Reg;
	Reg.RemoveSection(csSeg);
}
void CAmdEdt_RecntFileListMgr::MoveUp(int iRecord) {
	if (iRecord <= 0) {
		return;
	}
	CString csFile1;
	BOOL bStick1 = FALSE;
	GetRecord(iRecord, csFile1, bStick1);

	CString csFile2;
	BOOL bStick2 = FALSE;
	GetRecord(iRecord-1, csFile2, bStick2);

	ResetRecord(iRecord - 1, csFile1, bStick1);
	ResetRecord(iRecord, csFile2, bStick2);

}

void CAmdEdt_RecntFileListMgr::MoveDown(int iRecord)
{
	int n = CountRecord();
	if (iRecord > n) {
		return;
	}

	CString csFile1;
	BOOL bStick1 = FALSE;
	GetRecord(iRecord, csFile1, bStick1);

	CString csFile2;
	BOOL bStick2 = FALSE;
	GetRecord(iRecord + 1, csFile2, bStick2);

	ResetRecord(iRecord + 1, csFile1, bStick1);
	ResetRecord(iRecord, csFile2, bStick2);
}

void CAmdEdt_RecntFileListMgr::MoveTop(int iRecord)
{
	if (iRecord <= 0) {
		return;
	}
	for (int i = iRecord; i > 0; i--) {
		MoveUp(i);
	}
}
void CAmdEdt_RecntFileListMgr::ResetRecord(int i, const CString& csFile, BOOL bStick)
{
	CString csID;
	csID.Format(L"%d", i + 1);
	CString csSeg = L"RecentFiles";
	csSeg += L"\\";
	csSeg += csID;
	CAmdEdt_RegisterMgr Reg;
	Reg.WriteProfileString(csSeg, L"File", csFile);
	Reg.WriteProfileInt(csSeg, L"Stick", bStick);
}
void CAmdEdt_RecntFileListMgr::ResetRecord(const CString& csOldFile, const CString& csFile, BOOL bStick)
{
	int n = CountRecord();
	for (int i = 0; i < n; i++) {
		CString cs;
		BOOL b;
		GetRecord(i, cs, b);
		if (0 == cs.Compare(csOldFile)) {
			if (bStick == -1) {
				bStick = b;
			}
			ResetRecord(i, csFile, bStick);
			return;
		}
	}
}
void CAmdEdt_RecntFileListMgr::SetStick(int i, BOOL bStick)
{
	CString csID;
	csID.Format(L"%d", i + 1);
	CString csSeg = L"RecentFiles";
	csSeg += L"\\";
	csSeg += csID;
	CAmdEdt_RegisterMgr Reg;
	Reg.WriteProfileInt(csSeg, L"Stick", bStick);
}
void CAmdEdt_RecntFileListMgr::ClearAll()
{
	CString csSeg = L"RecentFiles";
	CAmdEdt_RegisterMgr Reg;
	Reg.RemoveSection(csSeg);
}


int CAmdEdt_StarFileMgr::CountStarredFiles()
{
	CAmdEdt_RegisterMgr Reg;
	CString csSeg = L"StarFile";
	return Reg.GetKeyCounts(csSeg);
}
void CAmdEdt_StarFileMgr::GetRecord(int i, CString& csFile, CString& csSrvFID, CString& csModDate, CString& csSize)
{
	CString csID;
	csID.Format(L"%d", i + 1);
	CString csSeg = L"StarFile";
	csSeg += L"\\";
	csSeg += csID;
	CAmdEdt_RegisterMgr Reg;
	csFile = Reg.GetProfileString(csSeg, L"File", NULL);
	csSrvFID = Reg.GetProfileString(csSeg, L"FID", NULL);
	csModDate = Reg.GetProfileString(csSeg, L"modDate", NULL);
	csSize = Reg.GetProfileString(csSeg, L"size", NULL);
}
void CAmdEdt_StarFileMgr::AddRecord(const CString& csFile, const CString& csSrvFID, const CString& csModDate, const CString& csSize)
{
	int n = CountStarredFiles();
	CAmdEdt_RegisterMgr Reg;
	CString csSeg = L"StarFile";
	csSeg += L"\\";
	CString csID;
	csID.Format(L"%d", n + 1);
	csSeg += csID;
	Reg.WriteProfileString(csSeg, L"File", csFile);
	if (!csSrvFID.IsEmpty()) {
		Reg.WriteProfileString(csSeg, L"FID", csSrvFID);
	}
	if (!csModDate.IsEmpty()) {
		Reg.WriteProfileString(csSeg, L"modDate", csModDate);
	}
	if (!csSize.IsEmpty()) {
		Reg.WriteProfileString(csSeg, L"size", csSize);
	}

	
	MoveTop(n);
}
void CAmdEdt_StarFileMgr::DeleteRecord(const CString& csFile)
{
	CString csSeg = L"StarFile";
	csSeg += L"\\";
	int iFind = -1;
	int n = CountStarredFiles();
	for (int i = 0; i < n; i++) {
		CString csFind;
		CString csID;
		CString csDate, csSize;
		GetRecord(i, csFind, csID, csDate, csSize);
		if (0 == csFind.Compare(csFile)) {
			iFind = i;
			break;
		}
	}
	if (iFind >= 0) {
		for (int i = iFind + 1; i < n; i++) {
			CString csFile1; CString csFile2;
			CString csSrvID1; CString csSrvID2;
			CString csDate1; CString csDate2;
			CString csSize1; CString csSize2;
			
			GetRecord(i, csFile2, csSrvID2, csDate2, csSize2);
			ResetRecord(i - 1, csFile2, csSrvID2, csDate2, csSize2);



























		}
		CString csID;
		csID.Format(L"%d", n);
		CString csS = csSeg;
		csS += csID;
		CAmdEdt_RegisterMgr Reg;
		Reg.RemoveSection(csS);
	}	
}
void CAmdEdt_StarFileMgr::DeleteRecordByFileID(const CString& csFileID)
{
	CString csSeg = L"StarFile";
	csSeg += L"\\";
	int iFind = -1;
	int n = CountStarredFiles();
	for (int i = 0; i < n; i++) {
		CString csFind;
		CString csFindID;
		CString csDate, csSize;
		GetRecord(i, csFind, csFindID, csDate, csSize);
		if (0 == csFindID.Compare(csFileID)) {
			iFind = i;
			break;
		}
	}
	if (iFind >= 0) {
		for (int i = iFind + 1; i < n; i++) {
			CString csFile1; CString csFile2;
			CString csSrvID1; CString csSrvID2;
			CString csDate1; CString csDate2;
			CString csSize1; CString csSize2;
			
			GetRecord(i, csFile2, csSrvID2, csDate2, csSize2);
			ResetRecord(i - 1, csFile2, csSrvID2, csDate2, csSize2);
			



























		}
		CString csID;
		csID.Format(L"%d", n);
		CString csS = csSeg;
		csS += csID;
		CAmdEdt_RegisterMgr Reg;
		Reg.RemoveSection(csS);
	}
}
BOOL CAmdEdt_StarFileMgr::IsStarred(const CString& csFile)
{
	CString csSeg = L"StarFile";
	csSeg += L"\\";

	int n = CountStarredFiles();
	for (int i = 0; i < n; i++) {
		CString csFind; CString csID, csDate, csSize;
		GetRecord(i, csFind, csID, csDate, csSize);
		if (0 == csFind.Compare(csFile)) {
			return TRUE;
		}
	}
	return FALSE;
}
BOOL CAmdEdt_StarFileMgr::IsStarredCloudFile(const CString& csFileID)
{
	CString csSeg = L"StarFile";
	csSeg += L"\\";

	int n = CountStarredFiles();
	for (int i = 0; i < n; i++) {
		CString csFind; CString csFindID, csDate, csSize;
		GetRecord(i, csFind, csFindID, csDate, csSize);
		if (0 == csFindID.Compare(csFileID)) {
			return TRUE;
		}
	}
	return FALSE;
}
void CAmdEdt_StarFileMgr::MoveUp(int iRecord)
{
	if (iRecord <= 0) {
		return;
	}
	CString csFile1;
	CString csID1;
	CString csDate1;
	CString csSize1;
	GetRecord(iRecord, csFile1, csID1, csDate1, csSize1);

	CString csFile2;
	CString csID2;
	CString csDate2;
	CString csSize2;
	GetRecord(iRecord - 1, csFile2, csID2, csDate2, csSize2);

	ResetRecord(iRecord - 1, csFile1, csID1, csDate1, csSize1);
	ResetRecord(iRecord, csFile2, csID2, csDate2, csSize2);
}
void CAmdEdt_StarFileMgr::MoveDown(int iRecord)
{
	int n = CountStarredFiles();
	if (iRecord > n) {
		return;
	}

	CString csFile1;
	CString csID1;
	CString csDate1;
	CString csSize1;
	GetRecord(iRecord, csFile1, csID1, csDate1, csSize1);

	CString csFile2;
	CString csID2;
	CString csDate2;
	CString csSize2;
	GetRecord(iRecord + 1, csFile2, csID2, csDate2, csSize2);

	ResetRecord(iRecord + 1, csFile1, csID1, csDate1, csSize1);
	ResetRecord(iRecord, csFile2, csID2, csDate2, csSize2);
}
void CAmdEdt_StarFileMgr::MoveTop(int iRecord)
{
	if (iRecord <= 0) {
		return;
	}
	for (int i = iRecord; i > 0; i--) {
		MoveUp(i);
	}
}
void CAmdEdt_StarFileMgr::ResetRecord(int i, const CString& csFile, const CString& csSrvID, const CString& csModDate, const CString& csSize)
{
	CString csID;
	csID.Format(L"%d", i + 1);
	CString csSeg = L"StarFile";
	csSeg += L"\\";
	csSeg += csID;
	CAmdEdt_RegisterMgr Reg;
	Reg.WriteProfileString(csSeg, L"File", csFile);
	if (!csSrvID.IsEmpty()) {
		Reg.WriteProfileString(csSeg, L"FID", csSrvID);
	}
	else {
		Reg.RemoveEntry(csSeg, L"FID");
	}
	if (!csModDate.IsEmpty()) {
		Reg.WriteProfileString(csSeg, L"modDate", csModDate);
	}
	else {
		Reg.RemoveEntry(csSeg, L"modDate");
	}
	if (!csSize.IsEmpty()) {
		Reg.WriteProfileString(csSeg, L"size", csSize);
	}
	else {
		Reg.RemoveEntry(csSeg, L"size");
	}

}
void CAmdEdt_StarFileMgr::ResetRecord(const CString& csOldFile, const CString& csFile, const CString& csSrvID, const CString& csModDate, const CString& csSize)
{
	int n = CountStarredFiles();
	for (int i = 0; i < n; i++) {
		CString cs;
		CString csID;
		CString csDate;
		CString csSize;
		GetRecord(i, cs, csID, csDate, csSize);
		if (!csID.IsEmpty() && !csSrvID.IsEmpty()) {
			if (0 == csID.Compare(csSrvID)) {
				ResetRecord(i, csFile, csSrvID, csDate, csSize);
				return;
			}
		}
		else {
			if (0 == cs.Compare(csOldFile)) {
				ResetRecord(i, csFile, csSrvID, csDate, csSize);
				return;
			}
		}
		
	}
}

void CAmdEdt_StarFileMgr::ClearAll()
{
	CString csSeg = L"StarFile";
	CAmdEdt_RegisterMgr Reg;
	Reg.RemoveSection(csSeg);
}


CTime _TimeStrToCTime(const CString& csTime)
{
	int nPos = csTime.Find(L' ');
	if ( nPos <= 0) {
		return CTime();
	}
	CString csYmd = csTime.Left(nPos);
	int nSep = csYmd.ReverseFind(L'-');
	int nDay = _wtoi(csYmd.Right(csYmd.GetLength() - nSep - 1));
	csYmd = csYmd.Left(nSep);
	nSep = csYmd.ReverseFind(L'-');
	int nM = _wtoi(csYmd.Right(csYmd.GetLength() - nSep - 1));
	csYmd = csYmd.Left(nSep);
	int nY = _wtoi(csYmd);
	
	CString csHms = csTime.Right(csTime.GetLength() - nPos - 1);
	int nSep2 = csHms.ReverseFind(L':');
	int nS = _wtoi(csHms.Right(csHms.GetLength() - nSep2 - 1));
	csHms = csHms.Left(nSep2);
	nSep2 = csHms.ReverseFind(L':');
	int nMi = _wtoi(csHms.Right(csHms.GetLength() - nSep2 - 1));
	csHms = csHms.Left(nSep2);
	int nH = _wtoi(csHms);

	
	return CTime(nY, nM, nDay, nH, nMi, nS);
}
CAmdEdt_CloudFileMgr::~CAmdEdt_CloudFileMgr() {
	int nItems = m_arrCloudFiles.GetSize();
	for (int i = 0; i < nItems; i++) {
		_SrvFileItem* p = m_arrCloudFiles[i];
		if (p) {
			delete p;
		}
	}
	m_arrCloudFiles.RemoveAll();
}
BOOL CAmdEdt_CloudFileMgr::IsCloudFile(CString& csFile)
{
	CString csSeg = L"CloudFile";
	csSeg += L"\\";

	int n = CountRecord();
	for (int i = 0; i < n; i++) {
		CString csFind;
		CString csKey;
		GetRecord(i, csFind, csKey);
		if (0 == csFind.Compare(csFile)) {
			return TRUE;
		}
	}
	return FALSE;
}

static CString _FormatCloudSize(__int64 nSize)
{
	CString cs;
	if (nSize >= 1024LL * 1024LL) {
		cs.Format(L"%.2f MB", (double)nSize / (1024.0 * 1024.0));
	}
	else if (nSize >= 1024LL) {
		cs.Format(L"%.2f KB", (double)nSize / 1024.0);
	}
	else {
		cs = L"1 KB";
	}
	return cs;
}

static ICloudService* _CloudService()
{
	IArkoProvider* pProvider = theApp.GetProvider();
	return (pProvider != NULL) ? pProvider->Cloud() : NULL;
}

int CAmdEdt_CloudFileMgr::GetFileListFromSrv(const CStringA& bsToken)
{
	UNREFERENCED_PARAMETER(bsToken);

	const int nOld = m_arrCloudFiles.GetSize();
	for (int i = 0; i < nOld; i++) {
		_SrvFileItem* pItem = m_arrCloudFiles[i];
		if (pItem) {
			delete pItem;
		}
	}
	m_arrCloudFiles.RemoveAll();
	m_csErro.Empty();

	ICloudService* pCloud = _CloudService();
	if (pCloud == NULL) {
		return 0;
	}

	CArray<ArkCloudNode, ArkCloudNode&> arrNodes;
	CString csErr;
	int nErr = AmdApiOk;
	if (!pCloud->ListAll(arrNodes, csErr, &nErr)) {
		m_csErro = csErr;
		return 0;
	}

	for (int i = 0; i < arrNodes.GetSize(); i++) {
		const ArkCloudNode& node = arrNodes[i];
		_SrvFileItem* pItem = new _SrvFileItem;
		pItem->m_csObjKey = node.csId;
		pItem->m_csSrvFID = node.csId;
		pItem->m_csSrvFile = node.csName;
		pItem->m_csSrvMD5 = node.csSha256;
		pItem->m_csSrvDate = node.csUpdatedAt;
		pItem->m_csFileSize = _FormatCloudSize(node.nSizeBytes);
		pItem->m_csLocalPath = L"";
		pItem->m_nChanged = CLOUD_FILE_CHANGED_UNCHANG;
		m_arrCloudFiles.Add(pItem);
	}
	return m_arrCloudFiles.GetSize();
}

BOOL CAmdEdt_CloudFileMgr::UpdateFile(const CString& csFile, const CString& csTitle,
	const CString& csSrvFID, iAmdEdt_Progress* pProgress)
{
	m_csErro.Empty();
	ICloudService* pCloud = _CloudService();
	if (pCloud == NULL) {
		return FALSE;
	}

	ArkCloudNode node;
	CString csErr;
	int nErr = AmdApiOk;
	if (!pCloud->Update(csFile, csSrvFID, node, pProgress, csErr, &nErr)) {
		m_csErro = csErr;
		return FALSE;
	}

	for (int i = 0; i < m_arrCloudFiles.GetSize(); i++) {
		_SrvFileItem* pItem = m_arrCloudFiles[i];
		if (pItem && pItem->m_csSrvFID == csSrvFID) {
			pItem->m_csSrvMD5 = node.csSha256;
			pItem->m_csSrvDate = node.csUpdatedAt;
			pItem->m_csFileSize = _FormatCloudSize(node.nSizeBytes);
			if (!csTitle.IsEmpty()) {
				pItem->m_csSrvFile = csTitle;
			}
			break;
		}
	}
	return TRUE;
}

BOOL CAmdEdt_CloudFileMgr::IsCloudFileExist(const CString& csTitle)
{
	UNREFERENCED_PARAMETER(csTitle);
	return FALSE;
}

BOOL CAmdEdt_CloudFileMgr::DeleteFile(const CString& csSrvFID)
{
	m_csErro.Empty();
	ICloudService* pCloud = _CloudService();
	if (pCloud == NULL) {
		return FALSE;
	}

	CString csErr;
	int nErr = AmdApiOk;
	if (!pCloud->Delete(csSrvFID, FALSE, csErr, &nErr)) {
		m_csErro = csErr;
		return FALSE;
	}

	for (int i = 0; i < m_arrCloudFiles.GetSize(); i++) {
		_SrvFileItem* pItem = m_arrCloudFiles[i];
		if (pItem && pItem->m_csSrvFID == csSrvFID) {
			m_arrCloudFiles.RemoveAt(i);
			delete pItem;
			break;
		}
	}
	DeleteRecordByFID(csSrvFID);
	return TRUE;
}

BOOL CAmdEdt_CloudFileMgr::UploadFile(const CString& csFile, const CString& csTitle,
	CString& csObjKey, iAmdEdt_Progress* pProgress)
{
	m_csErro.Empty();
	ICloudService* pCloud = _CloudService();
	if (pCloud == NULL) {
		return FALSE;
	}

	ArkCloudNode node;
	CString csErr;
	int nErr = AmdApiOk;
	if (!pCloud->Upload(csFile, csTitle, NULL, node, pProgress, csErr, &nErr)) {
		m_csErro = csErr;
		return FALSE;
	}

	csObjKey = node.csId;
	_SrvFileItem* pItem = new _SrvFileItem;
	pItem->m_csLocalPath = csFile;
	pItem->m_nChanged = CLOUD_FILE_CHANGED_UNCHANG;
	pItem->m_csSrvMD5 = node.csSha256;
	pItem->m_csSrvFile = node.csName;
	pItem->m_csObjKey = node.csId;
	pItem->m_csSrvFID = node.csId;
	pItem->m_csSrvDate = node.csUpdatedAt;
	pItem->m_csFileSize = _FormatCloudSize(node.nSizeBytes);
	m_arrCloudFiles.InsertAt(0, pItem);
	AddRecord(csFile, node.csId);
	return TRUE;
}

BOOL CAmdEdt_CloudFileMgr::DownloadFile(const CString& csDest, const CString& csSrvFID,
	iAmdEdt_Progress* pProgress)
{
	m_csErro.Empty();
	if (csSrvFID.IsEmpty()) {
		return FALSE;
	}
	ICloudService* pCloud = _CloudService();
	if (pCloud == NULL) {
		return FALSE;
	}

	CString csErr;
	int nErr = AmdApiOk;
	if (!pCloud->Download(csSrvFID, csDest, pProgress, csErr, &nErr)) {
		m_csErro = csErr;
		return FALSE;
	}
	AddRecord(csDest, csSrvFID);
	return TRUE;
}

static int _IsFileChanged(const CString& csSrvMD5, const CString& csLocalFile) {
	CString csMD5;
	CFile f;
	if (f.Open(csLocalFile, CFile::modeRead)) {
		int nLen = f.GetLength();
		BYTE* pBuf = new BYTE[nLen];
		f.Read(pBuf, nLen);
		unsigned char dig[16];
		PDSDK_MD5(pBuf, nLen, dig);
		
		for (int i = 0; i < 16; i++) {
			CString m;
			m.Format(L"%.2x", dig[i]);
			csMD5 += m;
		}
		f.Close();
		delete[] pBuf;
	}
	if (0 != csMD5.CompareNoCase(csSrvMD5)) {
		
	}

	return CLOUD_FILE_CHANGED_UNCHANG;
}
void CAmdEdt_CloudFileMgr::MapLocal()
{
	int nMappedFiles = CountRecord();
	for (int i = 0; i < nMappedFiles; i++) {
		CString csFile; CString csSrvKey;
		GetRecord(i, csFile, csSrvKey);
		if (!csFile.IsEmpty() && !csSrvKey.IsEmpty()) {
			int nItems = m_arrCloudFiles.GetSize();
			for (int j = 0; j < nItems; j++) {
				_SrvFileItem* p = m_arrCloudFiles[j];
				if (p) {
					if (0 == p->m_csObjKey.Compare(csSrvKey)) {
						p->m_csLocalPath = csFile;
						p->m_nChanged = _IsFileChanged(p->m_csSrvMD5, csFile);
						break;
					}
				}
			}
		}
	}
	
}
CString CAmdEdt_CloudFileMgr::GetFileName(int iFile)
{
	int nFiles = m_arrCloudFiles.GetSize();
	if (iFile >= 0 && iFile < nFiles) {
		return m_arrCloudFiles[iFile]->m_csSrvFile;
	}
	return L"";
}
CString CAmdEdt_CloudFileMgr::GetSrvKey(int iFile)
{
	int nFiles = m_arrCloudFiles.GetSize();
	if (iFile >= 0 && iFile < nFiles) {
		return m_arrCloudFiles[iFile]->m_csObjKey;
	}
	return L"";
}
CString CAmdEdt_CloudFileMgr::GetFileMD5(int iFile)
{
	int nFiles = m_arrCloudFiles.GetSize();
	if (iFile >= 0 && iFile < nFiles) {
		return m_arrCloudFiles[iFile]->m_csSrvMD5;
	}
	return L"";
}
CString CAmdEdt_CloudFileMgr::GetLastModifyDate(int iFile)
{
	int nFiles = m_arrCloudFiles.GetSize();
	if (iFile >= 0 && iFile < nFiles) {
		return m_arrCloudFiles[iFile]->m_csSrvDate;
	}
	return L"";
}
CString CAmdEdt_CloudFileMgr::GetLocalMapping(int iFile)
{
	int nFiles = m_arrCloudFiles.GetSize();
	if (iFile >= 0 && iFile < nFiles) {
		return m_arrCloudFiles[iFile]->m_csLocalPath;
	}
	return L"";
}
CString CAmdEdt_CloudFileMgr::GetFileSize(int iFile)
{
	int nFiles = m_arrCloudFiles.GetSize();
	if (iFile >= 0 && iFile < nFiles) {
		return m_arrCloudFiles[iFile]->m_csFileSize;
	}
	return L"";
}

CString CAmdEdt_CloudFileMgr::GetFileID(int iFile)
{
	int nFiles = m_arrCloudFiles.GetSize();
	if (iFile >= 0 && iFile < nFiles) {
		return m_arrCloudFiles[iFile]->m_csSrvFID;
	}
	return L"";
}
CString CAmdEdt_CloudFileMgr::GetFileByID(const CString& csID)
{
	CString csFind;
	int nRecords = CountRecord();
	for (int i = 0; i < nRecords; i++) {
		CString csFile, csKey;
		GetRecord(i, csFile, csKey);
		if (0 == csKey.Compare(csID)) {
			csFind = csFile;
			break;
		}
	}
	return csFind;
}
BOOL CAmdEdt_CloudFileMgr::IsMappedWithLocal(const CString& csID)
{
	CString csFile = GetFileByID(csID);
	if (csFile.IsEmpty()) {
		return FALSE;
	}
	int n = CountRecord();
	for (int i = 0; i < n; i++) {
		CString cs, csID;
		GetRecord(i, cs, csID);
		if (0 == cs.Compare(csFile)) {
			return TRUE;
		}
	}
	return FALSE;
}
int CAmdEdt_CloudFileMgr::IsChanged(int iFile)
{
	int nFiles = m_arrCloudFiles.GetSize();
	if (iFile >= 0 && iFile < nFiles) {
		return m_arrCloudFiles[iFile]->m_nChanged;
	}
	return CLOUD_FILE_CHANGED_UNCHANG;
}


int CAmdEdt_CloudFileMgr::CountRecord()
{
	CAmdEdt_RegisterMgr Reg;
	CString csSeg = L"CloudFile";
	return Reg.GetKeyCounts(csSeg);
}
void CAmdEdt_CloudFileMgr::SetRecord(int i, const CString& csFile, const CString& csID)
{
	CString csRID;
	csRID.Format(L"%d", i+1);
	CString csSeg = L"CloudFile";
	csSeg += L"\\";
	csSeg += csRID;
	CAmdEdt_RegisterMgr Reg;
	Reg.WriteProfileString(csSeg, L"File", csFile);
	Reg.WriteProfileString(csSeg, L"FID", csID);
}
void CAmdEdt_CloudFileMgr::GetRecord(int i, CString& csFile, CString& csID)
{
	CString csRID;
	csRID.Format(L"%d", i + 1);
	CString csSeg = L"CloudFile";
	csSeg += L"\\";
	csSeg += csRID;
	CAmdEdt_RegisterMgr Reg;
	csFile = Reg.GetProfileString(csSeg, L"File", L"");
	csID = Reg.GetProfileString(csSeg, L"FID", L"");
}
void CAmdEdt_CloudFileMgr::AddRecord(const CString& csFile, const CString& csID)
{
	int n = CountRecord();
	for (int i = 0; i < n; i++) {
		CString csFile2; CString csID2;
		GetRecord(i, csFile2, csID2);
		if (0 == csID2.Compare(csID)) {
			SetRecord(i, csFile, csID);
			return;
		}
	}
	
	CString csRID;
	csRID.Format(L"%d", n + 1);
	CString csSeg = L"CloudFile";
	csSeg += L"\\";
	csSeg += csRID;
	CAmdEdt_RegisterMgr Reg;
	Reg.WriteProfileString(csSeg, L"File", csFile);
	Reg.WriteProfileString(csSeg, L"FID", csID);
}

void CAmdEdt_CloudFileMgr::DeleteRecord(const CString& csLocalFile)
{
	CString csSeg = L"CloudFile";
	csSeg += L"\\";
	int n = CountRecord();
	for (int i = 0; i < n; i++) {
		CString csFile; CString csKey;
		GetRecord(i, csFile, csKey);
		if (0 == csLocalFile.Compare(csFile)) {

			for (int j = i + 1; j < n; j++) {
				CString csFile1; CString csKey1;
				CString csKey2; CString csFile2;
				GetRecord(j - 1, csFile1, csKey1);
				GetRecord(j, csFile2, csKey2);
				CString csID1;
				csID1.Format(L"%d", j);
				CString csS = csSeg;
				csS += csID1;
				CAmdEdt_RegisterMgr Reg;
				Reg.WriteProfileString(csS, L"File", csFile2);
				Reg.WriteProfileString(csS, L"SrvKey", csKey2);
			}
			CString csID;
			csID.Format(L"%d", n);
			CString csS = csSeg;
			csS += csID;
			CAmdEdt_RegisterMgr Reg;
			Reg.RemoveSection(csSeg);

		}
	}
}
void CAmdEdt_CloudFileMgr::DeleteRecordByFID(const CString& csFID)
{
	CString csSeg = L"CloudFile";
	csSeg += L"\\";
	int n = CountRecord();
	for (int i = 0; i < n; i++) {
		CString csFile; CString csKey;
		GetRecord(i, csFile, csKey);
		if (0 == csFID.Compare(csKey)) {

			for (int j = i + 1; j < n; j++) {
				CString csFile1; CString csKey1;
				CString csKey2; CString csFile2;
				GetRecord(j - 1, csFile1, csKey1);
				GetRecord(j, csFile2, csKey2);
				CString csID1;
				csID1.Format(L"%d", j);
				CString csS = csSeg;
				csS += csID1;
				CAmdEdt_RegisterMgr Reg;
				Reg.WriteProfileString(csS, L"File", csFile2);
				Reg.WriteProfileString(csS, L"SrvKey", csKey2);
			}
			CString csID;
			csID.Format(L"%d", n);
			CString csS = csSeg;
			csS += csID;
			CAmdEdt_RegisterMgr Reg;
			Reg.RemoveSection(csSeg);

		}
	}
}



BOOL CAmdEdt_FileClasicMgr::IsClassicExist(const CString& csClassic)
{
	int nC = CountClassic();
	for (int i = 0; i < nC; i++) {
		CString cs = GetClassic(i);
		if (0 == cs.Compare(csClassic)) {
			return TRUE;
		}
	}
	return FALSE;
}
void CAmdEdt_FileClasicMgr::NewClassic(const CString& csClassic)
{
	CString csSeg = L"ClassicMgr";
	csSeg += L"\\";
	csSeg += csClassic;
	CAmdEdt_RegisterMgr Reg;
	Reg.CreateKey(csSeg);
}
void CAmdEdt_FileClasicMgr::AddClassicDescribe(const CString& csClassic, const CString& csDesc)
{
	CString csSeg = L"ClassicMgr";
	csSeg += L"\\";
	csSeg += csClassic;
	CAmdEdt_RegisterMgr Reg;
	Reg.WriteProfileString(csSeg, L"Desc", csDesc);
}
CString CAmdEdt_FileClasicMgr::GetClassicDescribe(const CString& csClassic)
{
	CString csSeg = L"ClassicMgr";
	csSeg += L"\\";
	csSeg += csClassic;
	CAmdEdt_RegisterMgr Reg;
	return Reg.GetProfileString(csSeg, L"Desc", L"");
}
void CAmdEdt_FileClasicMgr::UpdateClassicDescribe(const CString& csClassic, const CString& csDesc)
{
	AddClassicDescribe(csClassic, csDesc);
}
int CAmdEdt_FileClasicMgr::CountClassic()
{
	CString csSeg = L"ClassicMgr";
	CAmdEdt_RegisterMgr Reg;
	return Reg.GetKeyCounts(csSeg);
}
CString CAmdEdt_FileClasicMgr::GetClassic(int iC)
{
	CString csSeg = L"ClassicMgr";
	CAmdEdt_RegisterMgr Reg;
	CString csClassic = Reg.GetKeyName(csSeg, iC);
	return csClassic;
}
void CAmdEdt_FileClasicMgr::DeleteClassic(const CString& csClassic)
{
	CString csSeg = L"ClassicMgr";
	csSeg += L"\\";
	csSeg += csClassic;
	CAmdEdt_RegisterMgr Reg;
	Reg.RemoveSection(csSeg);
}

void CAmdEdt_FileClasicMgr::AddFile(const CString& csClassic, const CString& csFile)
{
	int nFiles = CountFile(csClassic);
	CString csSeg = L"ClassicMgr";
	csSeg += L"\\";
	csSeg += csClassic;
	CString csID;
	csID.Format(L"%d", nFiles + 1);
	csSeg += L"\\";
	csSeg += csID;
	CAmdEdt_RegisterMgr Reg;
	Reg.WriteProfileString(csSeg, L"File", csFile);
}
void CAmdEdt_FileClasicMgr::DeleteFile(const CString& csClassic, const CString& csFile)
{
	int iFind = -1;
	int nFiles = CountFile(csClassic);
	for (int i = 0; i < nFiles; i++) {
		CString cs = GetFile(csClassic, i);
		if (0 == cs.Compare(csFile)) {
			iFind = i;
			break;
		}
	}
	if (iFind == -1) {
		return;
	}
	for (int i = iFind+1; i < nFiles; i++) {
		CString csFile1 = GetFile(csClassic, i-1);
		CString csFile2 = GetFile(csClassic, i);
		CString csSeg = L"ClassicMgr";
		csSeg += L"\\";
		csSeg += csClassic;
		CString csID;
		csID.Format(L"%d", i);
		csSeg += L"\\";
		csSeg += csID;
		CAmdEdt_RegisterMgr Reg;
		Reg.WriteProfileString(csSeg, L"File", csFile2);
	}
	CString csSeg = L"ClassicMgr";
	csSeg += L"\\";
	csSeg += csClassic;
	CString csID;
	csID.Format(L"%d", nFiles);
	csSeg += L"\\";
	csSeg += csID;
	CAmdEdt_RegisterMgr Reg;
	Reg.RemoveSection(csSeg);
}
int CAmdEdt_FileClasicMgr::CountFile(const CString& csClassic)
{
	CString csSeg = L"ClassicMgr";
	csSeg += L"\\";
	csSeg += csClassic;
	CAmdEdt_RegisterMgr Reg;
	return Reg.GetKeyCounts(csSeg);
}
CString CAmdEdt_FileClasicMgr::GetFile(const CString& csClassic, int iFile)
{
	CString csSeg = L"ClassicMgr";
	csSeg += L"\\";
	csSeg += csClassic;
	CString csID;
	csID.Format(L"%d", iFile+1);
	csSeg += L"\\";
	csSeg += csID;
	CAmdEdt_RegisterMgr Reg;
	CString csFile = Reg.GetProfileString(csSeg, L"File", L"");
	return csFile;
}