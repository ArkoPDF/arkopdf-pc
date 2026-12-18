#include "pch.h"
#include "AiIconSet.h"

#include "../../SkinMgr/SkinMgr.h"
#include "../../resource.h"   

namespace aipanel
{

IconSet& IconSet::Get()
{
	static IconSet s_icons;
	return s_icons;
}

IconSet::~IconSet()
{
	Clear();
}

void IconSet::Clear()
{
	for (std::map<int, IPDF_DIBitmap*>::iterator it = m_cache.begin(); it != m_cache.end(); ++it) {
		if (it->second != NULL) {
			it->second->Release();   
		}
	}
	m_cache.clear();
}

IPDF_DIBitmap* IconSet::Get(int nPage, int nSize)
{
	return GetFrom(IDR_PDF_AI_MENU_ICONS, nPage, nSize);
}

IPDF_DIBitmap* IconSet::GetFrom(UINT nSheet, int nPage, int nSize)
{
	if (nSize <= 0) {
		return NULL;
	}
	



	const int nKey = (int)nSheet * 100000 + nPage * 1000 + nSize;
	std::map<int, IPDF_DIBitmap*>::iterator it = m_cache.find(nKey);
	if (it != m_cache.end()) {
		return it->second;
	}
	
	IPDF_DIBitmap* pBmp = CSkinMgr::Get()->LoadPDFPage(nSheet, nPage, nSize, nSize);
	m_cache[nKey] = pBmp;   
	return pBmp;
}

void IconSet::Draw(IPDF_WindowsDevice* pWinDC, IPDF_DIBitmap* pBmp, int x, int y)
{
	if (pWinDC == NULL || pBmp == NULL) {
		return;
	}
	pWinDC->SetDIBits(pBmp, x, y);
}

} 
