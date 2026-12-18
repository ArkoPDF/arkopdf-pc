#include "pch.h"
#include "media_util.h"

#include <vector>

#include "../PDSDK/include/ipdf_base.h"

#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <mferror.h>

#pragma comment(lib, "mfplat.lib")
#pragma comment(lib, "mfreadwrite.lib")
#pragma comment(lib, "mfuuid.lib")
#pragma comment(lib, "ole32.lib")


static volatile LONG g_lMediaUtilMfRef = 0;

static void _MediaUtilMFAddRef()
{
	if (1 == InterlockedIncrement(&g_lMediaUtilMfRef)) {
		MFStartup(MF_VERSION, MFSTARTUP_NOSOCKET);
	}
}

static void _MediaUtilMFRelease()
{
	if (0 == InterlockedDecrement(&g_lMediaUtilMfRef)) {
		MFShutdown();
	}
}



static IPDF_DIBitmap* _CreateFrameBitmap(const BYTE* pData, DWORD cbData,
                                         int nSrcStride, int w, int h,
                                         int nMaxWidth)
{
	if (NULL == pData || w <= 0 || h <= 0) {
		return NULL;
	}
	const int nAbsStride = nSrcStride < 0 ? -nSrcStride : nSrcStride;
	const int nRowBytes = w * 4;
	if (nAbsStride < nRowBytes || (DWORD)(nAbsStride * h) > cbData) {
		
		return NULL;
	}

	IPDF_DIBitmap* pBmp = PDSDK_NewDIBitmap(DIB_RGB32, w, h);
	if (NULL == pBmp) {
		return NULL;
	}
	unsigned char* pDstBase = pBmp->GetPixels();
	const unsigned int nDstPitch = pBmp->GetPitch();
	for (int y = 0; y < h; y++) {
		const BYTE* pRow = nSrcStride >= 0
			? pData + (size_t)y * nSrcStride
			: pData + (size_t)(h - 1 - y) * nAbsStride;
		unsigned char* pDst = pDstBase + (size_t)y * nDstPitch;
		memcpy(pDst, pRow, nRowBytes);
		
		for (int x = 3; x < nRowBytes; x += 4) {
			pDst[x] = 0xFF;
		}
	}

	if (nMaxWidth > 0 && w > nMaxWidth) {
		int nNewH = (int)((LONGLONG)h * nMaxWidth / w);
		if (nNewH < 1) {
			nNewH = 1;
		}
		pBmp->StretchTo(nMaxWidth, nNewH);
	}
	return pBmp;
}


static IPDF_DIBitmap* _RotateBitmap(IPDF_DIBitmap* pSrc, int nRotation)
{
	if (NULL == pSrc) {
		return NULL;
	}
	const int w = pSrc->GetWidth();
	const int h = pSrc->GetHeight();
	if (w <= 0 || h <= 0) {
		return NULL;
	}
	const bool bSwap = (90 == nRotation || 270 == nRotation);
	const int nDstW = bSwap ? h : w;
	const int nDstH = bSwap ? w : h;

	IPDF_DIBitmap* pDst = PDSDK_NewDIBitmap(DIB_RGB32, nDstW, nDstH);
	if (NULL == pDst) {
		return NULL;
	}
	const BYTE* pSrcPix = pSrc->GetPixels();
	const unsigned int nSrcPitch = pSrc->GetPitch();
	BYTE* pDstPix = pDst->GetPixels();
	const unsigned int nDstPitch = pDst->GetPitch();
	if (NULL == pSrcPix || NULL == pDstPix) {
		pDst->Release();
		return NULL;
	}

	for (int y = 0; y < nDstH; y++) {
		BYTE* pDstRow = pDstPix + (size_t)y * nDstPitch;
		for (int x = 0; x < nDstW; x++) {
			int sx = x;
			int sy = y;
			switch (nRotation) {
			case 90:	sx = y;			sy = h - 1 - x;	break;	
			case 180:	sx = w - 1 - x;	sy = h - 1 - y;	break;
			case 270:	sx = w - 1 - y;	sy = x;			break;	
			default:	break;
			}
			memcpy(pDstRow + (size_t)x * 4,
			       pSrcPix + (size_t)sy * nSrcPitch + (size_t)sx * 4, 4);
		}
	}
	return pDst;
}

BOOL AmdMediaProbeAndPoster(const wchar_t* pszPath, BOOL bWantPoster,
                            int nMaxPosterWidth, CAmdMediaInfo& info,
                            IPDF_DIBitmap** ppPoster)
{
	info = CAmdMediaInfo();
	if (NULL != ppPoster) {
		*ppPoster = NULL;
	}
	if (NULL == pszPath || 0 == pszPath[0]) {
		return FALSE;
	}

	HRESULT hrCo = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
	_MediaUtilMFAddRef();

	IMFSourceReader* pReader = NULL;
	IMFMediaType* pType = NULL;
	IMFMediaType* pCurType = NULL;
	IMFSample* pSample = NULL;
	IMFMediaBuffer* pBuffer = NULL;
	BOOL bOk = FALSE;
	HRESULT hrReader = E_FAIL;
	HRESULT hrType = E_FAIL;

	
	
	
	
	IMFAttributes* pReaderAttrs = NULL;
	if (SUCCEEDED(MFCreateAttributes(&pReaderAttrs, 1)) && NULL != pReaderAttrs) {
		pReaderAttrs->SetUINT32(MF_SOURCE_READER_ENABLE_VIDEO_PROCESSING, TRUE);
	}

	do {
		hrReader = MFCreateSourceReaderFromURL(pszPath, pReaderAttrs, &pReader);
		if (FAILED(hrReader)) {
			break;
		}

		
		PROPVARIANT varDuration;
		PropVariantInit(&varDuration);
		if (SUCCEEDED(pReader->GetPresentationAttribute(MF_SOURCE_READER_MEDIASOURCE,
		                                                MF_PD_DURATION, &varDuration))) {
			info.fDuration = (double)varDuration.uhVal.QuadPart / 10000000.0;
		}
		PropVariantClear(&varDuration);

		
		
		
		
		pReader->SetStreamSelection(MF_SOURCE_READER_ALL_STREAMS, FALSE);
		HRESULT hrSel = pReader->SetStreamSelection(MF_SOURCE_READER_FIRST_VIDEO_STREAM, TRUE);
		HRESULT hrNative = hrSel;
		if (SUCCEEDED(hrSel)) {
			hrNative = pReader->GetCurrentMediaType(MF_SOURCE_READER_FIRST_VIDEO_STREAM, &pCurType);
		}
		if (FAILED(hrSel) || FAILED(hrNative) || NULL == pCurType) {
			
			info.bAudio = TRUE;
			info.bOk = TRUE;
			bOk = TRUE;
			break;
		}

		
		{
			UINT32 nW = 0, nH = 0;
			if (SUCCEEDED(MFGetAttributeSize(pCurType, MF_MT_FRAME_SIZE, &nW, &nH))) {
				info.nWidth = (int)nW;
				info.nHeight = (int)nH;
			}
			GUID subtype;
			if (SUCCEEDED(pCurType->GetGUID(MF_MT_SUBTYPE, &subtype))) {
				info.nVideoCodec = subtype.Data1;
			}
			UINT32 nRotation = 0;
			if (SUCCEEDED(pCurType->GetUINT32(MF_MT_VIDEO_ROTATION, &nRotation))) {
				info.nRotation = (int)nRotation;
			}
		}
		info.bAudio = FALSE;
		info.bOk = TRUE;
		bOk = TRUE;

		if (!bWantPoster || NULL == ppPoster || info.nWidth <= 0 || info.nHeight <= 0) {
			break;
		}

		
		
		if (SUCCEEDED(MFCreateMediaType(&pType))) {
			pType->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
			pType->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_RGB32);
		}
		hrType = NULL == pType ? E_OUTOFMEMORY
			: pReader->SetCurrentMediaType(MF_SOURCE_READER_FIRST_VIDEO_STREAM, NULL, pType);
		if (FAILED(hrType)) {
			break;	
		}
		if (SUCCEEDED(pReader->GetCurrentMediaType(MF_SOURCE_READER_FIRST_VIDEO_STREAM,
		                                           &pCurType)) && NULL != pCurType) {
			UINT32 nW = 0, nH = 0;
			if (SUCCEEDED(MFGetAttributeSize(pCurType, MF_MT_FRAME_SIZE, &nW, &nH))) {
				info.nWidth = (int)nW;
				info.nHeight = (int)nH;
			}
		}

		
		for (int i = 0; i < 50; i++) {
			DWORD dwStream = 0, dwFlags = 0;
			LONGLONG llTs = 0;
			if (FAILED(pReader->ReadSample(MF_SOURCE_READER_FIRST_VIDEO_STREAM, 0,
			                               &dwStream, &dwFlags, &llTs, &pSample))) {
				break;
			}
			if (dwFlags & MF_SOURCE_READERF_ENDOFSTREAM) {
				pSample = NULL;
				break;
			}
			if (NULL != pSample) {
				break;
			}
		}
		if (NULL == pSample) {
			break;
		}
		if (FAILED(pSample->ConvertToContiguousBuffer(&pBuffer)) || NULL == pBuffer) {
			break;
		}

		BYTE* pData = NULL;
		DWORD cbData = 0;
		if (FAILED(pBuffer->Lock(&pData, NULL, &cbData)) || NULL == pData) {
			break;
		}

		
		int nStride = info.nWidth * 4;
		if (NULL != pCurType) {
			UINT32 uStride = 0;
			if (SUCCEEDED(pCurType->GetUINT32(MF_MT_DEFAULT_STRIDE, &uStride))) {
				nStride = (int)uStride;
			}
		}
		IPDF_DIBitmap* pPoster = _CreateFrameBitmap(pData, cbData, nStride,
		                                            info.nWidth, info.nHeight,
		                                            nMaxPosterWidth);
		pBuffer->Unlock();

		
		
		if (90 == info.nRotation || 270 == info.nRotation) {
			const int nTmp = info.nWidth;
			info.nWidth = info.nHeight;
			info.nHeight = nTmp;
		}
		if (NULL != pPoster && (90 == info.nRotation || 180 == info.nRotation
		                        || 270 == info.nRotation)) {
			IPDF_DIBitmap* pRotated = _RotateBitmap(pPoster, info.nRotation);
			if (NULL != pRotated) {
				pPoster->Release();
				pPoster = pRotated;
			}
		}
		if (NULL != pPoster) {
			*ppPoster = pPoster;
		}
		break;
	} while (0);

	if (NULL != pBuffer) {
		pBuffer->Release();
	}
	if (NULL != pSample) {
		pSample->Release();
	}
	if (NULL != pCurType) {
		pCurType->Release();
	}
	if (NULL != pType) {
		pType->Release();
	}
	if (NULL != pReader) {
		pReader->Release();
	}
	if (NULL != pReaderAttrs) {
		pReaderAttrs->Release();
	}

	_MediaUtilMFRelease();
	if (SUCCEEDED(hrCo)) {
		CoUninitialize();
	}

	
#ifdef _DEBUG
	{
		wchar_t szTmp[MAX_PATH] = {0};
		GetTempPathW(MAX_PATH, szTmp);
		wcscat_s(szTmp, L"arkomedia.log");
		FILE* fp = _wfopen(szTmp, L"a");
		if (NULL != fp) {
			fprintf(fp, "probe path=%ls hrReader=0x%08X hrType=0x%08X ok=%d audio=%d w=%d h=%d dur=%.2f poster=%p\n",
			        pszPath, (unsigned)hrReader, (unsigned)hrType, (int)info.bOk, (int)info.bAudio,
			        info.nWidth, info.nHeight, info.fDuration,
			        NULL != ppPoster ? (void*)*ppPoster : NULL);
			fclose(fp);
		}
	}
#endif
	return bOk;
}





static UINT32 _FCC(char a, char b, char c, char d)
{
	return (UINT32)(BYTE)a | ((UINT32)(BYTE)b << 8)
		| ((UINT32)(BYTE)c << 16) | ((UINT32)(BYTE)d << 24);
}

BOOL AmdMediaCodecIsH264(UINT32 nFourCC)
{
	return nFourCC == _FCC('H', '2', '6', '4');
}

BOOL AmdMediaCodecIsHevc(UINT32 nFourCC)
{
	return nFourCC == _FCC('H', 'E', 'V', 'C') || nFourCC == _FCC('H', 'E', 'V', 'S');
}

CString AmdMediaCodecName(UINT32 nFourCC)
{
	if (0 == nFourCC) {
		return CString();
	}
	if (AmdMediaCodecIsH264(nFourCC)) {
		return L"H.264 / AVC";
	}
	if (AmdMediaCodecIsHevc(nFourCC)) {
		return L"HEVC / H.265";
	}
	if (nFourCC == _FCC('M', 'P', '4', 'V') || nFourCC == _FCC('M', '4', 'S', '2')
		|| nFourCC == _FCC('m', 'p', '4', 'v')) {
		return L"MPEG-4 Visual";
	}
	if (nFourCC == _FCC('V', 'P', '9', '0')) {
		return L"VP9";
	}
	if (nFourCC == _FCC('A', 'V', '0', '1')) {
		return L"AV1";
	}
	if (nFourCC == _FCC('W', 'M', 'V', '3') || nFourCC == _FCC('W', 'V', 'C', '1')) {
		return L"WMV";
	}
	
	wchar_t wsz[5] = {0};
	for (int i = 0; i < 4; i++) {
		wchar_t c = (wchar_t)((nFourCC >> (i * 8)) & 0xFF);
		wsz[i] = (c >= 32 && c < 127) ? c : L'?';
	}
	return CString(wsz);
}





static unsigned long long _MediaHash(const unsigned char* pData, size_t nLen)
{
	
	unsigned long long h = 1469598103934665603ULL;
	for (size_t i = 0; i < nLen; i++) {
		h ^= (unsigned long long)pData[i];
		h *= 1099511628211ULL;
	}
	return h;
}

void AmdMediaDeleteTempFile(const CString& csPath)
{
	if (csPath.IsEmpty()) {
		return;
	}
	::DeleteFileW(csPath);

	
	int nPos = csPath.ReverseFind(L'\\');
	if (nPos > 0) {
		CString csDir = csPath.Left(nPos);
		int nSlash = csDir.ReverseFind(L'\\');
		CString csLeaf = (nSlash >= 0) ? csDir.Mid(nSlash + 1) : csDir;
		if (0 == csLeaf.Left(6).CompareNoCase(L"trans_")) {
			::RemoveDirectoryW(csDir);
		}
	}
}

BOOL AmdMediaExtractToTemp(ANNNOT_HANDLER annot_handler,
                           const char* pszExt, BOOL bAudio,
                           CString& csOutPath)
{
	csOutPath.Empty();
	if (NULL == annot_handler) {
		return FALSE;
	}

	long long nSize = PDSDK_GetRichMediaData(annot_handler, NULL, 0);
	if (nSize <= 0) {
		return FALSE;
	}
	
	if (nSize > 512LL * 1024 * 1024) {
		return FALSE;
	}
	std::vector<unsigned char> buf((size_t)nSize);
	long long nRead = PDSDK_GetRichMediaData(annot_handler, buf.data(), nSize);
	if (nRead != nSize) {
		return FALSE;
	}

	char szExt[16] = {0};
	if (NULL != pszExt && pszExt[0]) {
		strncpy_s(szExt, sizeof(szExt), pszExt, _TRUNCATE);
	}
	else {
		strncpy_s(szExt, sizeof(szExt), bAudio ? "m4a" : "mp4", _TRUNCATE);
	}

	wchar_t szTemp[MAX_PATH] = {0};
	if (0 == ::GetTempPathW(MAX_PATH, szTemp)) {
		return FALSE;
	}
	CString csDir(szTemp);
	csDir += L"ArkoPDF";
	::CreateDirectoryW(csDir, NULL);

	unsigned long long h = _MediaHash(buf.data(), buf.size());
	CString csPath;
	csPath.Format(L"%s\\media_%016llx.%S", (LPCWSTR)csDir, h, szExt);

	
	WIN32_FILE_ATTRIBUTE_DATA fad;
	if (::GetFileAttributesExW(csPath, GetFileExInfoStandard, &fad)) {
		LARGE_INTEGER li;
		li.LowPart = fad.nFileSizeLow;
		li.HighPart = (LONG)fad.nFileSizeHigh;
		if (li.QuadPart == nSize) {
			csOutPath = csPath;
			return TRUE;
		}
	}

	try {
		CFile file(csPath,
		           CFile::modeCreate | CFile::modeWrite | CFile::shareDenyWrite);
		file.Write(buf.data(), (UINT)buf.size());
		file.Close();
	}
	catch (CFileException* e) {
		e->Delete();
		::DeleteFileW(csPath);
		return FALSE;
	}

	csOutPath = csPath;
	return TRUE;
}
