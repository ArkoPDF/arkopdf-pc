#pragma once

#include <afxwin.h>
#include <map>

struct IPDF_DIBitmap;
struct IPDF_WindowsDevice;























namespace aipanel
{

class IconSet
{
public:
	static IconSet& Get();

	




	IPDF_DIBitmap* Get(int nPage, int nSize);

	








	IPDF_DIBitmap* GetFrom(UINT nSheet, int nPage, int nSize);

	
	static void Draw(IPDF_WindowsDevice* pWinDC, IPDF_DIBitmap* pBmp, int x, int y);

	void Clear();

private:
	IconSet() {}
	~IconSet();
	IconSet(const IconSet&);
	IconSet& operator=(const IconSet&);

	
	std::map<int, IPDF_DIBitmap*> m_cache;
};

} 
