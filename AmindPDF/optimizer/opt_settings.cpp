#include "pch.h"
#include "opt_settings.h"
#include "../resource.h"
#include "opt_icons.h"

namespace optui {



struct PresetRow
{
	BOOL colorJpeg;
	BOOL monoCCITT;
	int  quality;
	int  dpi;
	int  dpiAbove;
};

static const PresetRow s_presets[OPT_PRESET_COUNT] =
{
	 { TRUE,  TRUE,  30, 150, 200 },
	 { TRUE,  TRUE,  60, 200, 225 },
	 { TRUE,  TRUE,  85, 300, 300 },
	 { FALSE, FALSE, 60,   0,   0 },
};

OptSettings::OptSettings()
{
	preset = OPT_PRESET_STD;

	colorJpeg = TRUE;
	monoCCITT = TRUE;
	quality = 60;
	dpi = 200;
	dpiAbove = 225;
	mustReduceSize = TRUE;

	unembedFonts = TRUE;

	flattenFields = FALSE;
	flattenAnnots = FALSE;
	discardThumbs = TRUE;
	discardBookmarks = FALSE;
	discardJS = FALSE;
	discardPrint = FALSE;

	discardMeta = FALSE;
	discardFormFields = FALSE;
	discardAttach = FALSE;
	discardPrivate = FALSE;
	discardXref = FALSE;

	flateStreams = TRUE;
	lzwToFlate = TRUE;
	invalidObjs = TRUE;
	invalidBookmarks = TRUE;
	invalidLinks = FALSE;
	invalidDests = FALSE;
}

void OptSettings::ApplyPreset(int nPreset)
{
	if (nPreset < 0 || nPreset >= OPT_PRESET_COUNT)
		nPreset = OPT_PRESET_STD;

	const PresetRow& p = s_presets[nPreset];
	preset = nPreset;
	colorJpeg = p.colorJpeg;
	monoCCITT = p.monoCCITT;
	quality = p.quality;
	dpi = p.dpi;
	dpiAbove = p.dpiAbove;
	
	mustReduceSize = (nPreset != OPT_PRESET_LOSSLESS);
}

int OptSettings::CategoryCount(int nCat) const
{
	switch (nCat)
	{
	case OPT_CAT_IMAGE:
	{
		int nActive = (colorJpeg ? 1 : 0) + (monoCCITT ? 1 : 0) + (dpi > 0 ? 1 : 0);
		
		if (nActive <= 0) return 0;
		return nActive + (mustReduceSize ? 1 : 0);
	}
	case OPT_CAT_FONTS:
		return unembedFonts ? 1 : 0;
	case OPT_CAT_DISCARD:
		return (flattenFields ? 1 : 0) + (flattenAnnots ? 1 : 0) + (discardThumbs ? 1 : 0)
			+ (discardBookmarks ? 1 : 0) + (discardJS ? 1 : 0) + (discardPrint ? 1 : 0);
	case OPT_CAT_USERDATA:
		return (discardMeta ? 1 : 0) + (discardFormFields ? 1 : 0) + (discardAttach ? 1 : 0)
			+ (discardPrivate ? 1 : 0) + (discardXref ? 1 : 0);
	case OPT_CAT_CLEANUP:
		return (flateStreams ? 1 : 0) + (lzwToFlate ? 1 : 0) + (invalidObjs ? 1 : 0)
			+ (invalidBookmarks ? 1 : 0) + (invalidLinks ? 1 : 0) + (invalidDests ? 1 : 0);
	}
	return 0;
}

void OptSettings::SetCategory(int nCat, BOOL bOn)
{
	switch (nCat)
	{
	case OPT_CAT_IMAGE:
		if (bOn)
		{
			
			ApplyPreset(preset >= 0 ? preset : OPT_PRESET_STD);
			return;
		}
		colorJpeg = FALSE;
		monoCCITT = FALSE;
		dpi = 0;
		mustReduceSize = FALSE;
		break;
	case OPT_CAT_FONTS:
		unembedFonts = bOn;
		break;
	case OPT_CAT_DISCARD:
		flattenFields = flattenAnnots = bOn;
		discardThumbs = discardBookmarks = discardJS = discardPrint = bOn;
		break;
	case OPT_CAT_USERDATA:
		discardMeta = discardFormFields = discardAttach = discardPrivate = discardXref = bOn;
		break;
	case OPT_CAT_CLEANUP:
		flateStreams = lzwToFlate = invalidObjs = bOn;
		invalidBookmarks = invalidLinks = invalidDests = bOn;
		break;
	default:
		return;
	}
	MarkCustom();
}

UINT OptSettings::DestructiveMask() const
{
	UINT n = 0;
	if (discardBookmarks)	n |= OPT_DESTROY_BOOKMARKS;
	if (discardFormFields)	n |= OPT_DESTROY_FORMFIELDS;
	if (discardMeta)		n |= OPT_DESTROY_METADATA;
	if (discardAttach)		n |= OPT_DESTROY_ATTACHMENTS;
	if (discardPrivate)		n |= OPT_DESTROY_PRIVATEDATA;
	if (flattenFields)		n |= OPT_DESTROY_FLATTEN_FIELDS;
	if (flattenAnnots)		n |= OPT_DESTROY_FLATTEN_ANNOTS;
	return n;
}

void OptSettings::ToPDSDK(PDSDK_OptimizeOptions* pOpt) const
{
	if (NULL == pOpt) return;
	memset(pOpt, 0, sizeof(*pOpt));

	pOpt->image.compressionType = colorJpeg ? PDSDK_IMG_COMPRESS_JPEG : PDSDK_IMG_COMPRESS_RETAIN;
	pOpt->image.monoCompressionType = monoCCITT ? PDSDK_IMG_COMPRESS_CCITT4 : PDSDK_IMG_COMPRESS_RETAIN;
	pOpt->image.quality = quality;
	pOpt->image.downsampleDPI = dpi;
	pOpt->image.downsampleAbove = dpiAbove;
	pOpt->image.bMustReduceSize = mustReduceSize ? 1 : 0;

	pOpt->bFlateStreams = flateStreams ? 1 : 0;
	pOpt->bLZWToFlate = lzwToFlate ? 1 : 0;
	pOpt->bRemoveInvalidObjs = invalidObjs ? 1 : 0;
	pOpt->bUnembedFonts = unembedFonts ? 1 : 0;

	pOpt->bDiscardJavaScript = discardJS ? 1 : 0;
	pOpt->bDiscardPageThumbnails = discardThumbs ? 1 : 0;
	pOpt->bDiscardPrintSettings = discardPrint ? 1 : 0;
	pOpt->bDiscardBookmarks = discardBookmarks ? 1 : 0;
	pOpt->bDiscardFileAttachments = discardAttach ? 1 : 0;
	pOpt->bDiscardPrivateData = discardPrivate ? 1 : 0;
	pOpt->bDiscardMetadata = discardMeta ? 1 : 0;
	pOpt->bDiscardFormFields = discardFormFields ? 1 : 0;
	pOpt->bDiscardExternalCrossRefs = discardXref ? 1 : 0;

	pOpt->bFlattenFormFields = flattenFields ? 1 : 0;
	pOpt->bFlattenAnnotations = flattenAnnots ? 1 : 0;

	pOpt->bRemoveInvalidBookmarks = invalidBookmarks ? 1 : 0;
	pOpt->bRemoveInvalidLinks = invalidLinks ? 1 : 0;
	pOpt->bRemoveUnreferencedNamedDests = invalidDests ? 1 : 0;

	
	pOpt->bMRC = 0;
	pOpt->bPDFA = 0;
}

BOOL OptSettings::operator==(const OptSettings& o) const
{
	return preset == o.preset
		&& colorJpeg == o.colorJpeg && monoCCITT == o.monoCCITT
		&& quality == o.quality && dpi == o.dpi && dpiAbove == o.dpiAbove
		&& mustReduceSize == o.mustReduceSize
		&& unembedFonts == o.unembedFonts
		&& flattenFields == o.flattenFields && flattenAnnots == o.flattenAnnots
		&& discardThumbs == o.discardThumbs && discardBookmarks == o.discardBookmarks
		&& discardJS == o.discardJS && discardPrint == o.discardPrint
		&& discardMeta == o.discardMeta && discardFormFields == o.discardFormFields
		&& discardAttach == o.discardAttach && discardPrivate == o.discardPrivate
		&& discardXref == o.discardXref
		&& flateStreams == o.flateStreams && lzwToFlate == o.lzwToFlate
		&& invalidObjs == o.invalidObjs && invalidBookmarks == o.invalidBookmarks
		&& invalidLinks == o.invalidLinks && invalidDests == o.invalidDests;
}

UINT PresetNameId(int nPreset)
{
	switch (nPreset)
	{
	case OPT_PRESET_MAX:		return IDS_OPT_PRESET_NAME_MAX;
	case OPT_PRESET_STD:		return IDS_OPT_PRESET_NAME_STD;
	case OPT_PRESET_HIGH:		return IDS_OPT_PRESET_NAME_HIGH;
	case OPT_PRESET_LOSSLESS:	return IDS_OPT_PRESET_NAME_LOSSLESS;
	}
	return IDS_OPT_PRESET_NAME_STD;
}

UINT PresetSubId(int nPreset)
{
	switch (nPreset)
	{
	case OPT_PRESET_MAX:		return IDS_OPT_PRESET_SUB_MAX;
	case OPT_PRESET_STD:		return IDS_OPT_PRESET_SUB_STD;
	case OPT_PRESET_HIGH:		return IDS_OPT_PRESET_SUB_HIGH;
	case OPT_PRESET_LOSSLESS:	return IDS_OPT_PRESET_SUB_LOSSLESS;
	}
	return IDS_OPT_PRESET_SUB_STD;
}

UINT CategoryNameId(int nCat)
{
	switch (nCat)
	{
	case OPT_CAT_IMAGE:		return IDS_OPT_CAT_IMAGE;
	case OPT_CAT_FONTS:		return IDS_OPT_CAT_FONTS;
	case OPT_CAT_DISCARD:	return IDS_OPT_CAT_DISCARD;
	case OPT_CAT_USERDATA:	return IDS_OPT_CAT_USERDATA;
	case OPT_CAT_CLEANUP:	return IDS_OPT_CAT_CLEANUP;
	}
	return IDS_OPT_CAT_IMAGE;
}

UINT CategorySubId(int nCat)
{
	switch (nCat)
	{
	case OPT_CAT_IMAGE:		return IDS_OPT_CAT_IMAGE_SUB;
	case OPT_CAT_FONTS:		return IDS_OPT_CAT_FONTS_SUB;
	case OPT_CAT_DISCARD:	return IDS_OPT_CAT_DISCARD_SUB;
	case OPT_CAT_USERDATA:	return IDS_OPT_CAT_USERDATA_SUB;
	case OPT_CAT_CLEANUP:	return IDS_OPT_CAT_CLEANUP_SUB;
	}
	return IDS_OPT_CAT_IMAGE_SUB;
}

int CategoryIconId(int nCat)
{
	switch (nCat)
	{
	case OPT_CAT_IMAGE:		return OPT_ICON_IMAGE;
	case OPT_CAT_FONTS:		return OPT_ICON_FONT;
	case OPT_CAT_DISCARD:	return OPT_ICON_LAYERS;
	case OPT_CAT_USERDATA:	return OPT_ICON_USERDATA;
	case OPT_CAT_CLEANUP:	return OPT_ICON_BROOM;
	}
	return OPT_ICON_IMAGE;
}

int CollectDestructiveTextIds(UINT mask, UINT ids[8])
{
	static const struct { UINT bit; UINT id; } s_map[] =
	{
		{ OPT_DESTROY_BOOKMARKS,		IDS_OPT_DESTROY_BOOKMARKS },
		{ OPT_DESTROY_FORMFIELDS,		IDS_OPT_DESTROY_FORMFIELDS },
		{ OPT_DESTROY_METADATA,			IDS_OPT_DESTROY_METADATA },
		{ OPT_DESTROY_ATTACHMENTS,		IDS_OPT_DESTROY_ATTACHMENTS },
		{ OPT_DESTROY_PRIVATEDATA,		IDS_OPT_DESTROY_PRIVATEDATA },
		{ OPT_DESTROY_FLATTEN_FIELDS,	IDS_OPT_DESTROY_FLATTEN_FIELDS },
		{ OPT_DESTROY_FLATTEN_ANNOTS,	IDS_OPT_DESTROY_FLATTEN_ANNOTS },
	};
	int n = 0;
	for (int i = 0; i < (int)(sizeof(s_map) / sizeof(s_map[0])) && n < 8; i++)
	{
		if (mask & s_map[i].bit)
			ids[n++] = s_map[i].id;
	}
	return n;
}

} 
