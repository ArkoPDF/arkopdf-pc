#pragma once





#include <string>
#include <vector>

class IPDF_Document;

namespace compare {

struct AiCompareResult;   

enum DiffType {
	DIFF_DELETED = 0,   
	DIFF_ADDED = 1,     
	DIFF_MODIFIED = 2   
};


struct DiffRegion {
	int pageIndex = 0;
	DiffType type = DIFF_DELETED;
	float left = 0.f;
	float top = 0.f;
	float right = 0.f;
	float bottom = 0.f;
	std::wstring text;   

	float Width() const { return right - left; }
	float Height() const { return top - bottom; }
	float CenterY() const { return (top + bottom) * 0.5f; }
};


struct RevChar {
	wchar_t ch = 0;
	float y = 0.f;
	float fs = 0.f;
	int state = 0;
};
struct PageRevision {
	std::vector<RevChar> chars;
};

struct PageDiff {
	int pageIndex = 0;
	int deleted = 0;
	int added = 0;
	int modified = 0;
	std::vector<DiffRegion> regions;   

	bool HasDiff() const { return deleted + added + modified > 0; }
	int Count() const { return deleted + added + modified; }
};


struct CompareOptions {
	bool ignoreCase = false;
	bool ignoreWhitespace = false;
	bool ignorePunctuation = false;
	bool ignoreHeaderFooter = true;   
	float headerRatio = 0.08f;        
	float footerRatio = 0.06f;        
	float posTolerance = 2.0f;        
	float sizeTolerance = 1.5f;       
};

struct CompareStats {
	int pageCount = 0;
	int deleted = 0;
	int added = 0;
	int modified = 0;
};


enum CompareError {
	CMP_OK = 0,
	CMP_ERR_INPUT = 1,          
	CMP_ERR_OLD_MISSING = 10,   
	CMP_ERR_OLD_FORMAT = 11,    
	CMP_ERR_OLD_PASSWORD = 12,  
	CMP_ERR_OLD_OTHER = 13,
	CMP_ERR_NEW_MISSING = 20,
	CMP_ERR_NEW_FORMAT = 21,
	CMP_ERR_NEW_PASSWORD = 22,
	CMP_ERR_NEW_OTHER = 23
};


bool ExtractPageText(IPDF_Document* doc, int pageIndex, std::wstring* out);

class CCompareEngine
{
public:
	
	
	CompareError Compare(const std::wstring& oldPath, const std::wstring& newPath,
		const CompareOptions& opt);

	const std::vector<PageDiff>& GetPageDiffs() const { return m_pageDiffs; }
	const std::vector<PageRevision>& GetRevisions() const { return m_revisions; }
	CompareStats GetStats() const;
	void Clear() { m_pageDiffs.clear(); m_revisions.clear(); }

private:
	std::vector<PageDiff> m_pageDiffs;
	std::vector<PageRevision> m_revisions;
};

} 
