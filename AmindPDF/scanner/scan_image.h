#pragma once

#include <vector>



namespace scan {

bool EnsureGdiplus();




bool EncodePageFromDib(const std::vector<BYTE>& dib, const CString& outPath,
	int targetColor, int quality, int dpi, bool& bwOut, CString& err);

bool PatchJfifDensity(const CString& path, int dpi);

} 
