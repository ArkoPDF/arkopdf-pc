#pragma once
#include "ipdf_base.h"

#ifndef PDSDKEXPORT
#define PDSDKEXPORT
#endif

class IPDF_Document;


#define PDSDK_IMG_COMPRESS_RETAIN		0	
#define PDSDK_IMG_COMPRESS_JPEG			1	
#define PDSDK_IMG_COMPRESS_CCITT3		2	
#define PDSDK_IMG_COMPRESS_CCITT4		3	

#define PDSDK_IMG_COMPRESS_JBIG2		4
#define PDSDK_IMG_COMPRESS_JPEG2000		5







typedef struct _PDSDK_ImageOptimizeParam {
	int		compressionType;		
	int		monoCompressionType;	
	int		quality;				
	int		downsampleDPI;			
	int		downsampleAbove;		
	int		bMustReduceSize;		
} PDSDK_ImageOptimizeParam;


typedef struct _PDSDK_OptimizeOptions {
	PDSDK_ImageOptimizeParam	image;

	
	int		bFlateStreams;			
	int		bLZWToFlate;			

	
	int		bRemoveInvalidObjs;		

	
	int		bUnembedFonts;			

	
	int		bDiscardJavaScript;		
	int		bDiscardPageThumbnails;	
	int		bDiscardPrintSettings;	
	int		bDiscardBookmarks;		
	int		bDiscardFileAttachments;
	int		bDiscardPrivateData;	
	int		bDiscardMetadata;		
	int		bDiscardFormFields;		
	int		bDiscardExternalCrossRefs;	

	
	int		bFlattenFormFields;		
	int		bFlattenAnnotations;	

	
	int		bRemoveInvalidBookmarks;		
	int		bRemoveInvalidLinks;			
	int		bRemoveUnreferencedNamedDests;	

	
	int		bMRC;					
	int		bPDFA;					
} PDSDK_OptimizeOptions;


typedef struct _PDSDK_OptimizeAudit {
	long long	imageSaving;		
	long long	streamSaving;		
	long long	invalidObjSaving;	
	long long	fontSaving;			
	long long	discardSaving;		
	long long	flattenSaving;		
	long long	totalSaving;		
} PDSDK_OptimizeAudit;





typedef struct _PDSDK_OptimizeProgress {
	void*	pUserData;
	int		(*OnProgress)(void* pUserData, int percent, int* pCancel);
} PDSDK_OptimizeProgress;





class IPDF_Optimizer {
public:
	virtual void Release() = 0;

	



	virtual int Audit(IPDF_Document* doc, const PDSDK_OptimizeOptions* options,
					  PDSDK_OptimizeAudit* out, const PDSDK_OptimizeProgress* progress) = 0;

	



	virtual int Optimize(IPDF_Document* doc, const PDSDK_OptimizeOptions* options,
						 PDSDK_OptimizeAudit* out, const PDSDK_OptimizeProgress* progress) = 0;
};


extern "C" PDSDKEXPORT IPDF_Optimizer* PDSDK_NewOptimizer();
