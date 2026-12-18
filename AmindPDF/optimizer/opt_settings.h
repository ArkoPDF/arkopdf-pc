#pragma once

#include "../PDSDK/include/ipdf_optimizer.h"



namespace optui {

enum {
	OPT_PRESET_CUSTOM = -1,		
	OPT_PRESET_MAX = 0,			
	OPT_PRESET_STD,				
	OPT_PRESET_HIGH,			
	OPT_PRESET_LOSSLESS,		
	OPT_PRESET_COUNT
};

enum {
	OPT_CAT_IMAGE = 0,			
	OPT_CAT_FONTS,				
	OPT_CAT_DISCARD,			
	OPT_CAT_USERDATA,			
	OPT_CAT_CLEANUP,			
	OPT_CAT_COUNT
};


enum OptDestructiveBit {
	OPT_DESTROY_BOOKMARKS	= 1 << 0,
	OPT_DESTROY_FORMFIELDS	= 1 << 1,
	OPT_DESTROY_METADATA	= 1 << 2,
	OPT_DESTROY_ATTACHMENTS	= 1 << 3,
	OPT_DESTROY_PRIVATEDATA	= 1 << 4,
	OPT_DESTROY_FLATTEN_FIELDS = 1 << 5,
	OPT_DESTROY_FLATTEN_ANNOTS = 1 << 6
};

struct OptSettings
{
	int		preset;				

	
	BOOL	colorJpeg;			
	BOOL	monoCCITT;			
	int		quality;			
	int		dpi;				
	int		dpiAbove;			
	BOOL	mustReduceSize;		

	
	BOOL	unembedFonts;

	
	BOOL	flattenFields;
	BOOL	flattenAnnots;
	BOOL	discardThumbs;
	BOOL	discardBookmarks;
	BOOL	discardJS;
	BOOL	discardPrint;

	
	BOOL	discardMeta;
	BOOL	discardFormFields;
	BOOL	discardAttach;
	BOOL	discardPrivate;
	BOOL	discardXref;

	
	BOOL	flateStreams;
	BOOL	lzwToFlate;
	BOOL	invalidObjs;
	BOOL	invalidBookmarks;
	BOOL	invalidLinks;
	BOOL	invalidDests;

	OptSettings();

	
	void ApplyPreset(int nPreset);
	
	void MarkCustom() { preset = OPT_PRESET_CUSTOM; }

	
	int CategoryCount(int nCat) const;
	
	void SetCategory(int nCat, BOOL bOn);

	
	UINT DestructiveMask() const;
	BOOL HasDestructive() const { return DestructiveMask() != 0; }

	
	void ToPDSDK(PDSDK_OptimizeOptions* pOpt) const;

	BOOL operator==(const OptSettings& o) const;
	BOOL operator!=(const OptSettings& o) const { return !(*this == o); }
};


UINT PresetNameId(int nPreset);
UINT PresetSubId(int nPreset);


UINT CategoryNameId(int nCat);
UINT CategorySubId(int nCat);

int  CategoryIconId(int nCat);


int CollectDestructiveTextIds(UINT mask, UINT ids[8]);

} 
