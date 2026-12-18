#pragma once

#include <windows.h>
#include "../PDSDK/include/ipdf_annots.h"

class IPDF_DIBitmap;


struct CAmdMediaInfo
{
	CAmdMediaInfo()
		: bOk(FALSE)
		, bAudio(FALSE)
		, nWidth(0)
		, nHeight(0)
		, nVideoCodec(0)
		, nRotation(0)
		, fDuration(0.0)
	{
	}
	BOOL	bOk;			
	BOOL	bAudio;			
	int		nWidth;			
	int		nHeight;		
	UINT32	nVideoCodec;	
	int		nRotation;		
	double	fDuration;		
};


CString AmdMediaCodecName(UINT32 nFourCC);
BOOL AmdMediaCodecIsH264(UINT32 nFourCC);
BOOL AmdMediaCodecIsHevc(UINT32 nFourCC);




BOOL AmdMediaProbeAndPoster(const wchar_t* pszPath, BOOL bWantPoster,
                            int nMaxPosterWidth, CAmdMediaInfo& info,
                            IPDF_DIBitmap** ppPoster);




BOOL AmdMediaExtractToTemp(ANNNOT_HANDLER annot_handler, const char* pszExt,
                           BOOL bAudio, CString& csOutPath);


void AmdMediaDeleteTempFile(const CString& csPath);
