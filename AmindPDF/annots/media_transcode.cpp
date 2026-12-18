#include "pch.h"
#include "media_transcode.h"

#include <cstdarg>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <mferror.h>

#pragma comment(lib, "mfplat.lib")
#pragma comment(lib, "mfreadwrite.lib")
#pragma comment(lib, "mfuuid.lib")
#pragma comment(lib, "ole32.lib")

#ifdef _DEBUG
static void _TLog(const char* pszFmt, ...)
{
	wchar_t szTmp[MAX_PATH] = {0};
	GetTempPathW(MAX_PATH, szTmp);
	wcscat_s(szTmp, L"arkomedia_player.log");
	FILE* fp = _wfopen(szTmp, L"a");
	if (NULL == fp) {
		return;
	}
	va_list args;
	va_start(args, pszFmt);
	vfprintf(fp, pszFmt, args);
	va_end(args);
	fclose(fp);
}
#else
#define _TLog(...)	((void)0)
#endif

#define TC_ERR_OPEN		L"Cannot open the source video (decoder may be missing)."
#define TC_ERR_ENCODER	L"No H.264 encoder is available on this system."
#define TC_ERR_WRITE	L"Failed to write the transcoded file."
#define TC_ERR_DECODE	L"Decode failed: this machine may lack the decoder (e.g. HEVC extension)."
#define TC_ERR_FINAL	L"Failed to finalize the transcoded file."

CString AmdTranscodeMakeTempPath(const CString& csSrcPath)
{
	wchar_t szTemp[MAX_PATH] = {0};
	GetTempPathW(MAX_PATH, szTemp);
	CString csRoot(szTemp);
	csRoot += L"ArkoPDF";
	::CreateDirectoryW(csRoot, NULL);

	
	
	CString csName = csSrcPath;
	int nPos = csName.ReverseFind(L'\\');
	int nPos2 = csName.ReverseFind(L'/');
	if (nPos2 > nPos) {
		nPos = nPos2;
	}
	if (nPos >= 0) {
		csName = csName.Mid(nPos + 1);
	}
	int nDot = csName.ReverseFind(L'.');
	CString csStem = (nDot > 0) ? csName.Left(nDot) : csName;
	if (csStem.IsEmpty()) {
		csStem = L"media";
	}

	static volatile LONG s_nSeq = 0;
	LONG nSeq = InterlockedIncrement(&s_nSeq);
	CString csDir;
	csDir.Format(L"%s\\trans_%llu_%ld", (LPCWSTR)csRoot,
	             (unsigned long long)::GetTickCount64(), nSeq);
	::CreateDirectoryW(csDir, NULL);
	CString csOut;
	csOut.Format(L"%s\\%s.mp4", (LPCWSTR)csDir, (LPCWSTR)csStem);
	return csOut;
}


static void _DeleteOutput(const CString& csPath)
{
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

static HRESULT _ReadMediaType(IMFSourceReader* pReader, DWORD dwStream, IMFMediaType** ppType)
{
	*ppType = NULL;
	HRESULT hr = pReader->GetCurrentMediaType(dwStream, ppType);
	if (FAILED(hr)) {
		return hr;
	}
	return S_OK;
}

static void _SetError(CAmdTranscodeJob* pJob, LPCWSTR pszError)
{
	if (pJob->csError.IsEmpty()) {
		pJob->csError = pszError;
	}
}


static BOOL _RunTranscode(CAmdTranscodeJob* pJob)
{
	BOOL bOk = FALSE;
	BOOL bHasAudio = FALSE;
	BOOL bCoInit = FALSE;
	BOOL bMFStarted = FALSE;
	IMFSourceReader* pReader = NULL;
	IMFSinkWriter* pWriter = NULL;
	IMFMediaType* pNativeVideo = NULL;
	IMFMediaType* pOutVideo = NULL;
	IMFMediaType* pInVideo = NULL;
	IMFMediaType* pNativeAudio = NULL;
	IMFMediaType* pOutAudio = NULL;
	IMFMediaType* pInAudio = NULL;
	IMFAttributes* pReaderAttrs = NULL;

	HRESULT hr = ::CoInitializeEx(NULL, COINIT_MULTITHREADED);
	bCoInit = SUCCEEDED(hr);
	if (FAILED(::MFStartup(MF_VERSION, MFSTARTUP_NOSOCKET))) {
		_SetError(pJob, TC_ERR_OPEN);
		goto cleanup;
	}
	bMFStarted = TRUE;

	
	
	if (SUCCEEDED(::MFCreateAttributes(&pReaderAttrs, 2))) {
		pReaderAttrs->SetUINT32(MF_SOURCE_READER_ENABLE_ADVANCED_VIDEO_PROCESSING, TRUE);
	}
	hr = ::MFCreateSourceReaderFromURL(pJob->csSrc, pReaderAttrs, &pReader);
	if (FAILED(hr)) {
		_SetError(pJob, TC_ERR_OPEN);
		goto cleanup;
	}
	pReader->SetStreamSelection(MF_SOURCE_READER_ALL_STREAMS, FALSE);
	if (FAILED(pReader->SetStreamSelection(MF_SOURCE_READER_FIRST_VIDEO_STREAM, TRUE))
		|| FAILED(_ReadMediaType(pReader, MF_SOURCE_READER_FIRST_VIDEO_STREAM, &pNativeVideo))
		|| NULL == pNativeVideo) {
		_SetError(pJob, TC_ERR_DECODE);
		goto cleanup;
	}

	
	UINT32 nSrcW = 0, nSrcH = 0;
	::MFGetAttributeSize(pNativeVideo, MF_MT_FRAME_SIZE, &nSrcW, &nSrcH);
	UINT32 nRotation = 0;
	pNativeVideo->GetUINT32(MF_MT_VIDEO_ROTATION, &nRotation);
	_TLog("tc src=%ux%u rot=%u\n", nSrcW, nSrcH, nRotation);
	UINT32 nFpsNum = 30, nFpsDen = 1;
	::MFGetAttributeRatio(pNativeVideo, MF_MT_FRAME_RATE, &nFpsNum, &nFpsDen);
	if (0 == nFpsNum || 0 == nFpsDen) {
		nFpsNum = 30;
		nFpsDen = 1;
	}
	{
		PROPVARIANT var;
		PropVariantInit(&var);
		if (SUCCEEDED(pReader->GetPresentationAttribute(MF_SOURCE_READER_MEDIASOURCE,
		                                                MF_PD_DURATION, &var))
			&& VT_UI8 == var.vt) {
			pJob->fDuration = (double)var.uhVal.QuadPart / 10000000.0;
		}
		PropVariantClear(&var);
	}
	if (nSrcW < 2 || nSrcH < 2) {
		_SetError(pJob, TC_ERR_OPEN);
		goto cleanup;
	}

	
	
	
	int nDispW = (int)nSrcW;
	int nDispH = (int)nSrcH;
	if (90 == (int)nRotation || 270 == (int)nRotation) {
		nDispW = (int)nSrcH;
		nDispH = (int)nSrcW;
	}
	double fScale = 1.0;
	if (nDispW > 1920) {
		fScale = 1920.0 / nDispW;
	}
	if (nDispH * fScale > 1080) {
		fScale = 1080.0 / nDispH;
	}
	int nOutW = (int)(nDispW * fScale + 0.5);
	int nOutH = (int)(nDispH * fScale + 0.5);
	nOutW &= ~1;
	nOutH &= ~1;
	if (nOutW < 16) nOutW = 16;
	if (nOutH < 16) nOutH = 16;

	
	
	
	
	IMFAttributes* pWriterAttrs = NULL;
	if (SUCCEEDED(::MFCreateAttributes(&pWriterAttrs, 1))) {
		pWriterAttrs->SetUINT32(MF_SINK_WRITER_DISABLE_THROTTLING, TRUE);
	}
	hr = ::MFCreateSinkWriterFromURL(pJob->csDst, NULL, pWriterAttrs, &pWriter);
	if (NULL != pWriterAttrs) {
		pWriterAttrs->Release();
	}
	if (FAILED(hr)) {
		_SetError(pJob, TC_ERR_ENCODER);
		goto cleanup;
	}

	
	if (FAILED(::MFCreateMediaType(&pOutVideo))) {
		goto cleanup;
	}
	pOutVideo->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
	pOutVideo->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_H264);
	pOutVideo->SetUINT32(MF_MT_INTERLACE_MODE, MFVideoInterlace_Progressive);
	::MFSetAttributeSize(pOutVideo, MF_MT_FRAME_SIZE, nOutW, nOutH);
	::MFSetAttributeRatio(pOutVideo, MF_MT_FRAME_RATE, nFpsNum, nFpsDen);
	::MFSetAttributeRatio(pOutVideo, MF_MT_PIXEL_ASPECT_RATIO, 1, 1);
	UINT32 nBitrate = (UINT32)(nOutW * nOutH * 4);
	if (nBitrate < 1500000) nBitrate = 1500000;
	if (nBitrate > 8000000) nBitrate = 8000000;
	pOutVideo->SetUINT32(MF_MT_AVG_BITRATE, nBitrate);

	DWORD dwVideoOut = 0;
	hr = pWriter->AddStream(pOutVideo, &dwVideoOut);
	if (FAILED(hr)) {
		_SetError(pJob, TC_ERR_ENCODER);
		goto cleanup;
	}

	
	if (FAILED(::MFCreateMediaType(&pInVideo))) {
		goto cleanup;
	}
	pInVideo->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
	pInVideo->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_NV12);
	pInVideo->SetUINT32(MF_MT_INTERLACE_MODE, MFVideoInterlace_Progressive);
	::MFSetAttributeSize(pInVideo, MF_MT_FRAME_SIZE, nOutW, nOutH);
	::MFSetAttributeRatio(pInVideo, MF_MT_FRAME_RATE, nFpsNum, nFpsDen);
	::MFSetAttributeRatio(pInVideo, MF_MT_PIXEL_ASPECT_RATIO, 1, 1);
	hr = pWriter->SetInputMediaType(dwVideoOut, pInVideo, NULL);
	if (FAILED(hr)) {
		_SetError(pJob, TC_ERR_ENCODER);
		goto cleanup;
	}

	
	
	{
		IMFMediaType* pReaderVideo = NULL;
		hr = ::MFCreateMediaType(&pReaderVideo);
		if (SUCCEEDED(hr)) {
			pReaderVideo->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
			pReaderVideo->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_NV12);
			pReaderVideo->SetUINT32(MF_MT_INTERLACE_MODE, MFVideoInterlace_Progressive);
			::MFSetAttributeSize(pReaderVideo, MF_MT_FRAME_SIZE, nOutW, nOutH);
			::MFSetAttributeRatio(pReaderVideo, MF_MT_FRAME_RATE, nFpsNum, nFpsDen);
			::MFSetAttributeRatio(pReaderVideo, MF_MT_PIXEL_ASPECT_RATIO, 1, 1);
			if (0 != nRotation) {
				pReaderVideo->SetUINT32(MF_MT_VIDEO_ROTATION, nRotation);
			}
			hr = pReader->SetCurrentMediaType(MF_SOURCE_READER_FIRST_VIDEO_STREAM,
			                                  NULL, pReaderVideo);
			if (FAILED(hr) && 0 != nRotation) {
				
				_TLog("tc reader rotated type failed hr=0x%08X, retry without\n", (unsigned)hr);
				pReaderVideo->DeleteItem(MF_MT_VIDEO_ROTATION);
				hr = pReader->SetCurrentMediaType(MF_SOURCE_READER_FIRST_VIDEO_STREAM,
				                                  NULL, pReaderVideo);
			}
			pReaderVideo->Release();
		}
		_TLog("tc reader set type hr=0x%08X out=%dx%d rot=%u\n",
		      (unsigned)hr, nOutW, nOutH, nRotation);
		if (FAILED(hr)) {
			_SetError(pJob, TC_ERR_DECODE);
			goto cleanup;
		}
	}

	
	DWORD dwAudioOut = 0;
	if (SUCCEEDED(pReader->SetStreamSelection(MF_SOURCE_READER_FIRST_AUDIO_STREAM, TRUE))
		&& SUCCEEDED(_ReadMediaType(pReader, MF_SOURCE_READER_FIRST_AUDIO_STREAM, &pNativeAudio))
		&& NULL != pNativeAudio) {
		UINT32 nRate = 0, nCh = 0;
		pNativeAudio->GetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND, &nRate);
		pNativeAudio->GetUINT32(MF_MT_AUDIO_NUM_CHANNELS, &nCh);
		if (0 == nRate) nRate = 48000;
		if (0 == nCh) nCh = 2;

		if (FAILED(::MFCreateMediaType(&pOutAudio))) {
			_SetError(pJob, TC_ERR_ENCODER);
			goto cleanup;
		}
		pOutAudio->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
		pOutAudio->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_AAC);
		pOutAudio->SetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE, 16);
		pOutAudio->SetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND, nRate);
		pOutAudio->SetUINT32(MF_MT_AUDIO_NUM_CHANNELS, nCh);
		pOutAudio->SetUINT32(MF_MT_AUDIO_AVG_BYTES_PER_SECOND, 16000);
		pOutAudio->SetUINT32(MF_MT_AAC_PAYLOAD_TYPE, 0);
		pOutAudio->SetUINT32(MF_MT_AAC_AUDIO_PROFILE_LEVEL_INDICATION, 0x29);

		if (FAILED(pWriter->AddStream(pOutAudio, &dwAudioOut))
			|| FAILED(::MFCreateMediaType(&pInAudio))) {
			_SetError(pJob, TC_ERR_ENCODER);
			goto cleanup;
		}
		pInAudio->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
		pInAudio->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_PCM);
		pInAudio->SetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE, 16);
		pInAudio->SetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND, nRate);
		pInAudio->SetUINT32(MF_MT_AUDIO_NUM_CHANNELS, nCh);
		pInAudio->SetUINT32(MF_MT_AUDIO_BLOCK_ALIGNMENT, nCh * 2);
		pInAudio->SetUINT32(MF_MT_AUDIO_AVG_BYTES_PER_SECOND, nRate * nCh * 2);

		if (FAILED(pWriter->SetInputMediaType(dwAudioOut, pInAudio, NULL))
			|| FAILED(pReader->SetCurrentMediaType(MF_SOURCE_READER_FIRST_AUDIO_STREAM,
			                                       NULL, pInAudio))) {
			_SetError(pJob, TC_ERR_ENCODER);
			goto cleanup;
		}
		bHasAudio = TRUE;
	}

	hr = pWriter->BeginWriting();
	if (FAILED(hr)) {
		_SetError(pJob, TC_ERR_WRITE);
		goto cleanup;
	}

	
	{
		BOOL bVideoEOS = FALSE;
		BOOL bAudioEOS = !bHasAudio;
		while (!bVideoEOS || !bAudioEOS) {
			if (0 != InterlockedCompareExchange(&pJob->lCancel, 1, 1)) {
				goto cleanup;	
			}
			if (!bVideoEOS) {
				DWORD dwFlags = 0;
				LONGLONG llTs = 0;
				IMFSample* pSample = NULL;
				hr = pReader->ReadSample(MF_SOURCE_READER_FIRST_VIDEO_STREAM, 0, NULL,
				                         &dwFlags, &llTs, &pSample);
				if (FAILED(hr)) {
					_SetError(pJob, TC_ERR_DECODE);
					goto cleanup;
				}
				if (dwFlags & MF_SOURCE_READERF_ENDOFSTREAM) {
					bVideoEOS = TRUE;
				}
				if (NULL != pSample) {
					hr = pWriter->WriteSample(dwVideoOut, pSample);
					pSample->Release();
					if (FAILED(hr)) {
						_TLog("tc WriteSample(video) hr=0x%08X\n", (unsigned)hr);
						_SetError(pJob, TC_ERR_WRITE);
						goto cleanup;
					}
					if (pJob->fDuration > 0.0) {
						LONG nProgress = (LONG)(llTs * 1000.0 / (pJob->fDuration * 10000000.0));
						if (nProgress < 0) nProgress = 0;
						if (nProgress > 990) nProgress = 990;
						InterlockedExchange(&pJob->lProgress, nProgress);
					}
				}
			}
			if (!bAudioEOS) {
				DWORD dwFlags = 0;
				LONGLONG llTs = 0;
				IMFSample* pSample = NULL;
				hr = pReader->ReadSample(MF_SOURCE_READER_FIRST_AUDIO_STREAM, 0, NULL,
				                         &dwFlags, &llTs, &pSample);
				if (FAILED(hr)) {
					_SetError(pJob, TC_ERR_DECODE);
					goto cleanup;
				}
				if (dwFlags & MF_SOURCE_READERF_ENDOFSTREAM) {
					bAudioEOS = TRUE;
				}
				if (NULL != pSample) {
					hr = pWriter->WriteSample(dwAudioOut, pSample);
					pSample->Release();
					if (FAILED(hr)) {
						_SetError(pJob, TC_ERR_WRITE);
						goto cleanup;
					}
				}
			}
		}
	}

	hr = pWriter->Finalize();
	if (FAILED(hr)) {
		_SetError(pJob, TC_ERR_FINAL);
		goto cleanup;
	}
	InterlockedExchange(&pJob->lProgress, 1000);
	bOk = TRUE;

cleanup:
	if (NULL != pInAudio) pInAudio->Release();
	if (NULL != pOutAudio) pOutAudio->Release();
	if (NULL != pNativeAudio) pNativeAudio->Release();
	if (NULL != pInVideo) pInVideo->Release();
	if (NULL != pOutVideo) pOutVideo->Release();
	if (NULL != pNativeVideo) pNativeVideo->Release();
	if (NULL != pWriter) pWriter->Release();
	if (NULL != pReader) pReader->Release();
	if (NULL != pReaderAttrs) pReaderAttrs->Release();
	if (bMFStarted) {
		::MFShutdown();
	}
	if (bCoInit) {
		::CoUninitialize();
	}
	if (!bOk) {
		_DeleteOutput(pJob->csDst);
	}
	return bOk;
}

UINT AFX_CDECL AmdTranscodeThreadProc(LPVOID pParam)
{
	CAmdTranscodeJob* pJob = (CAmdTranscodeJob*)pParam;
	if (NULL == pJob) {
		return 0;
	}
	BOOL bCancelled = (0 != InterlockedCompareExchange(&pJob->lCancel, 0, 0));
	if (bCancelled) {
		InterlockedExchange(&pJob->lState, 3);
		return 0;
	}
	BOOL bOk = _RunTranscode(pJob);
	bCancelled = (0 != InterlockedCompareExchange(&pJob->lCancel, 0, 0));
	if (bOk) {
		InterlockedExchange(&pJob->lState, 1);
	}
	else if (bCancelled) {
		InterlockedExchange(&pJob->lState, 3);
	}
	else {
		InterlockedExchange(&pJob->lState, 2);
	}
	return 0;
}
