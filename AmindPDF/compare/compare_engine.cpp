#include "pch.h"
#include "compare_engine.h"

#include <algorithm>
#include <cmath>
#include <cwctype>
#include <map>

namespace compare {
namespace {

struct RawChar {
	wchar_t ch = 0;      
	wchar_t key = 0;     
	float ox = 0.f;
	float oy = 0.f;
	float l = 0.f;
	float t = 0.f;
	float r = 0.f;
	float b = 0.f;
	float fs = 0.f;
	bool matched = false;
	int matchedWith = -1;   

	float CenterY() const { return (t + b) * 0.5f; }
	float Width() const { return r - l; }
	float Height() const { return t - b; }
};

bool IsWhitespace(wchar_t c)
{
	return c == L' ' || c == L'\t' || c == L'\r' || c == L'\n' ||
		c == 0x00A0 || c == 0x3000 || std::iswspace((wint_t)c) != 0;
}

bool IsPunctuation(wchar_t c)
{
	if (c < 128) {
		if (c == L' ' || c == L'\t' || c == L'\r' || c == L'\n') return false;
		return (c >= 33 && c <= 47) || (c >= 58 && c <= 64) ||
			(c >= 91 && c <= 96) || (c >= 123 && c <= 126);
	}
	if (c >= 0x2000 && c <= 0x206F) return true;   
	if (c >= 0x3000 && c <= 0x303F) return true;   
	if (c >= 0xFF01 && c <= 0xFF65) return true;   
	return false;
}


bool ExtractPageChars(IPDF_Document* doc, int pageIndex, const CompareOptions& opt,
	std::vector<RawChar>* out)
{
	IPDF_Page* page = doc->GetPage(pageIndex);
	if (!page) return false;
	if (!page->IsParsed()) page->ParseContent();
	const float pageH = page->GetHeight();

	IPDF_PageText* text = page->GetPageText();
	if (text) {
		text->ParseText();
		const int n = text->CountChars();
		out->reserve(out->size() + (size_t)n);
		for (int i = 0; i < n; ++i) {
			PDSDK_CharInfo info;
			memset(&info, 0, sizeof(info));
			text->GetCharInfo(i, &info);
			if (info.unicode == 0) continue;

			
			if (opt.ignoreHeaderFooter && pageH > 0.f) {
				const float cy = (info.box_top + info.box_bottom) * 0.5f;
				if (cy > pageH * (1.f - opt.headerRatio)) continue;
				if (cy < pageH * opt.footerRatio) continue;
			}

			wchar_t key = info.unicode;
			if (IsWhitespace(key)) {
				if (opt.ignoreWhitespace) continue;   
			}
			else if (opt.ignorePunctuation && IsPunctuation(key)) {
				continue;
			}
			if (opt.ignoreCase) key = (wchar_t)std::towlower((wint_t)key);

			RawChar rc;
			rc.ch = info.unicode;
			rc.key = key;
			rc.ox = info.origin_x;
			rc.oy = info.origin_y;
			rc.l = info.box_left;
			rc.t = info.box_top;
			rc.r = info.box_right;
			rc.b = info.box_bottom;
			rc.fs = info.font_size;
			if (rc.t < rc.b) std::swap(rc.t, rc.b);
			if (rc.r < rc.l) std::swap(rc.r, rc.l);
			out->push_back(rc);
		}
		text->Release();
	}
	page->Release();
	return true;
}


void MatchFriends(std::vector<RawChar>& olds, std::vector<RawChar>& news,
	const CompareOptions& opt)
{
	std::map<wchar_t, std::vector<size_t>> buckets;
	for (size_t i = 0; i < news.size(); ++i) {
		buckets[news[i].key].push_back(i);
	}

	for (RawChar& oc : olds) {
		auto it = buckets.find(oc.key);
		if (it == buckets.end()) continue;
		size_t best = (size_t)-1;
		float bestDist = FLT_MAX;
		for (size_t idx : it->second) {
			RawChar& nc = news[idx];
			if (nc.matched) continue;
			if (std::fabs(nc.ox - oc.ox) > opt.posTolerance) continue;
			if (std::fabs(nc.oy - oc.oy) > opt.posTolerance) continue;
			if (std::fabs(nc.Width() - oc.Width()) > opt.sizeTolerance) continue;
			if (std::fabs(nc.Height() - oc.Height()) > opt.sizeTolerance) continue;
			const float dist = std::fabs(nc.ox - oc.ox) + std::fabs(nc.oy - oc.oy);
			if (dist < bestDist) {
				bestDist = dist;
				best = idx;
			}
		}
		if (best != (size_t)-1) {
			oc.matched = true;
			news[best].matched = true;
			news[best].matchedWith = (int)(&oc - &olds[0]);
		}
	}
}


void BuildRevision(const std::vector<RawChar>& olds, const std::vector<RawChar>& news,
	PageRevision* out)
{
	const int nOld = (int)olds.size();
	const int nNew = (int)news.size();

	
	
	
	auto readingOrder = [](const std::vector<RawChar>& v) {
		std::vector<int> idx(v.size());
		for (int i = 0; i < (int)v.size(); ++i) idx[i] = i;
		std::sort(idx.begin(), idx.end(), [&](int a, int b) {
			return v[a].oy > v[b].oy;
		});
		std::vector<int> out;
		out.reserve(idx.size());
		size_t i = 0;
		while (i < idx.size()) {
			const float rowCy = v[idx[i]].oy;
			const float tol = (std::max)(0.6f, v[idx[i]].fs * 0.5f);
			size_t j = i;
			std::vector<int> row;
			while (j < idx.size() && std::fabs(v[idx[j]].oy - rowCy) <= tol) {
				row.push_back(idx[j]);
				++j;
			}
			std::sort(row.begin(), row.end(), [&](int a, int b) { return v[a].ox < v[b].ox; });
			out.insert(out.end(), row.begin(), row.end());
			i = j;
		}
		return out;
	};

	std::vector<int> newOrder = readingOrder(news);

	std::vector<std::vector<int>> insAfter((size_t)nOld);
	std::vector<int> insFirst;
	int lastOld = -1;
	for (int idx : newOrder) {
		const RawChar& c = news[idx];
		if (c.matchedWith >= 0) { lastOld = c.matchedWith; continue; }
		if (lastOld >= 0) insAfter[lastOld].push_back(idx);
		else insFirst.push_back(idx);
	}

	auto push = [&](int ni, float y, float fs) {
		RevChar rc;
		rc.ch = news[ni].ch;
		rc.y = y;
		rc.fs = fs > 0.f ? fs : news[ni].fs;
		rc.state = 2;
		out->chars.push_back(rc);
	};

	for (int ni : insFirst) {
		push(ni, nOld > 0 ? olds[0].oy : news[ni].oy, nOld > 0 ? olds[0].fs : news[ni].fs);
	}

	std::vector<int> oldOrder = readingOrder(olds);
	
	std::vector<std::vector<int>> insAt((size_t)nOld);
	for (int p = 0; p < (int)oldOrder.size(); ++p) {
		const int oi = oldOrder[p];
		if (insAfter[oi].empty()) continue;
		int q = p;
		while (q + 1 < (int)oldOrder.size() && !olds[oldOrder[q + 1]].matched) ++q;
		insAt[oldOrder[q]] = insAfter[oi];
	}

	for (int oi : oldOrder) {
		RevChar rc;
		rc.ch = olds[oi].ch;
		rc.y = olds[oi].oy;
		rc.fs = olds[oi].fs;
		rc.state = olds[oi].matched ? 0 : 1;
		out->chars.push_back(rc);
		for (int ni : insAt[oi]) push(ni, olds[oi].oy, olds[oi].fs);
	}
}


std::vector<DiffRegion> BuildRegions(std::vector<const RawChar*>& chars,
	int pageIndex, DiffType type)
{
	std::vector<DiffRegion> regions;
	if (chars.empty()) return regions;

	std::sort(chars.begin(), chars.end(), [](const RawChar* a, const RawChar* b) {
		if (a->CenterY() != b->CenterY()) return a->CenterY() > b->CenterY();
		return a->l < b->l;
	});

	size_t i = 0;
	while (i < chars.size()) {
		const float rowCy = chars[i]->CenterY();
		const float rowTol = (std::max)(1.0f, chars[i]->fs * 0.5f);

		std::vector<const RawChar*> line;
		while (i < chars.size() && std::fabs(chars[i]->CenterY() - rowCy) <= rowTol) {
			line.push_back(chars[i]);
			++i;
		}
		std::sort(line.begin(), line.end(),
			[](const RawChar* a, const RawChar* b) { return a->l < b->l; });

		size_t j = 0;
		while (j < line.size()) {
			const RawChar* first = line[j];
			DiffRegion rg;
			rg.pageIndex = pageIndex;
			rg.type = type;
			rg.left = first->l;
			rg.right = first->r;
			rg.top = first->t;
			rg.bottom = first->b;
			rg.text.assign(1, first->ch);
			const float fs = first->fs > 0.f ? first->fs : 10.f;
			float prevRight = first->r;
			++j;

			while (j < line.size()) {
				const RawChar* c = line[j];
				const float gap = c->l - prevRight;
				if (gap > (std::max)(1.5f, fs * 0.6f)) break;
				if (gap > fs * 0.3f) rg.text.push_back(L' ');   
				rg.left = (std::min)(rg.left, c->l);
				rg.right = (std::max)(rg.right, c->r);
				rg.top = (std::max)(rg.top, c->t);
				rg.bottom = (std::min)(rg.bottom, c->b);
				rg.text.push_back(c->ch);
				prevRight = c->r;
				++j;
			}
			if (rg.right < rg.left) std::swap(rg.left, rg.right);
			if (rg.top < rg.bottom) std::swap(rg.top, rg.bottom);
			regions.push_back(rg);
		}
	}
	return regions;
}


void PairModified(std::vector<DiffRegion>& regions)
{
	std::vector<int> dels, adds;
	for (int i = 0; i < (int)regions.size(); ++i) {
		if (regions[i].type == DIFF_DELETED) dels.push_back(i);
		else if (regions[i].type == DIFF_ADDED) adds.push_back(i);
	}
	if (dels.empty() || adds.empty()) return;

	struct Cand {
		int del;
		int add;
		float dist;
	};
	std::vector<Cand> cands;
	for (int d : dels) {
		const DiffRegion& rd = regions[d];
		for (int a : adds) {
			const DiffRegion& ra = regions[a];
			const float overlap = (std::min)(rd.top, ra.top) - (std::max)(rd.bottom, ra.bottom);
			const float minH = (std::min)(rd.Height(), ra.Height());
			if (minH <= 0.f || overlap < minH * 0.5f) continue;   

			const float gap = (std::max)(rd.left, ra.left) - (std::min)(rd.right, ra.right);
			const float maxGap = (std::max)(12.f, (std::max)(rd.Height(), ra.Height()) * 2.f);
			if (gap > maxGap) continue;                            

			const float dist = std::fabs((rd.left + rd.right) - (ra.left + ra.right)) * 0.5f;
			cands.push_back({ d, a, dist });
		}
	}
	std::sort(cands.begin(), cands.end(),
		[](const Cand& x, const Cand& y) { return x.dist < y.dist; });

	std::vector<bool> usedD(regions.size(), false);
	std::vector<bool> usedA(regions.size(), false);
	for (const Cand& c : cands) {
		if (usedD[c.del] || usedA[c.add]) continue;
		usedD[c.del] = true;
		usedA[c.add] = true;

		DiffRegion& rd = regions[c.del];
		const DiffRegion& ra = regions[c.add];
		DiffRegion rm;
		rm.pageIndex = rd.pageIndex;
		rm.type = DIFF_MODIFIED;
		rm.left = (std::min)(rd.left, ra.left);
		rm.right = (std::max)(rd.right, ra.right);
		rm.top = (std::max)(rd.top, ra.top);
		rm.bottom = (std::min)(rd.bottom, ra.bottom);
		rm.text = rd.text + L" → " + ra.text;
		rd = rm;
	}

	std::vector<DiffRegion> out;
	out.reserve(regions.size());
	for (int i = 0; i < (int)regions.size(); ++i) {
		if (usedA[i]) continue;
		out.push_back(regions[i]);
	}
	regions.swap(out);
}

CompareError MapOpenError(int rc, bool old)
{
	switch (rc) {
	case PDF_OPEN_ERROR_FILE:
		return old ? CMP_ERR_OLD_MISSING : CMP_ERR_NEW_MISSING;
	case PDF_OPEN_ERROR_FORMAT:
		return old ? CMP_ERR_OLD_FORMAT : CMP_ERR_NEW_FORMAT;
	case PDF_OPEN_ERROR_PASSWORD:
		return old ? CMP_ERR_OLD_PASSWORD : CMP_ERR_NEW_PASSWORD;
	default:
		return old ? CMP_ERR_OLD_OTHER : CMP_ERR_NEW_OTHER;
	}
}

bool CompareOrder(const DiffRegion& a, const DiffRegion& b)
{
	if (a.CenterY() != b.CenterY()) return a.CenterY() > b.CenterY();
	return a.left < b.left;
}

} 

CompareError CCompareEngine::Compare(const std::wstring& oldPath,
	const std::wstring& newPath, const CompareOptions& opt)
{
	m_pageDiffs.clear();
	if (oldPath.empty() || newPath.empty()) return CMP_ERR_INPUT;

	IPDF_Document* oldDoc = PDSDK_NewDocument();
	IPDF_Document* newDoc = PDSDK_NewDocument();
	CompareError result = CMP_OK;
	do {
		if (!oldDoc || !newDoc) {
			result = CMP_ERR_OLD_OTHER;
			break;
		}
		int rc = oldDoc->Open(oldPath.c_str());
		if (rc != PDF_OPEN_ERROR_SUCCESS) {
			result = MapOpenError(rc, true);
			break;
		}
		rc = newDoc->Open(newPath.c_str());
		if (rc != PDF_OPEN_ERROR_SUCCESS) {
			result = MapOpenError(rc, false);
			break;
		}

		const int nOld = oldDoc->GetPageCount();
		const int nNew = newDoc->GetPageCount();
		const int nPages = (std::max)(nOld, nNew);
		m_pageDiffs.reserve((size_t)nPages);

		for (int i = 0; i < nPages; ++i) {
			PageDiff pd;
			pd.pageIndex = i;

			std::vector<RawChar> olds, news;
			if (i < nOld) ExtractPageChars(oldDoc, i, opt, &olds);
			if (i < nNew) ExtractPageChars(newDoc, i, opt, &news);
			MatchFriends(olds, news, opt);

			PageRevision rev;
			BuildRevision(olds, news, &rev);
			m_revisions.push_back(rev);


			std::vector<const RawChar*> del, add;
			for (const RawChar& c : olds) if (!c.matched) del.push_back(&c);
			for (const RawChar& c : news) if (!c.matched) add.push_back(&c);

			pd.regions = BuildRegions(del, i, DIFF_DELETED);
			std::vector<DiffRegion> addRegions = BuildRegions(add, i, DIFF_ADDED);
			pd.regions.insert(pd.regions.end(), addRegions.begin(), addRegions.end());
			PairModified(pd.regions);
			std::sort(pd.regions.begin(), pd.regions.end(), CompareOrder);

			for (const DiffRegion& r : pd.regions) {
				if (r.type == DIFF_DELETED) ++pd.deleted;
				else if (r.type == DIFF_ADDED) ++pd.added;
				else ++pd.modified;
			}
			m_pageDiffs.push_back(pd);
		}
	} while (false);

	if (oldDoc) PDSDK_ReleaseDocument(oldDoc);
	if (newDoc) PDSDK_ReleaseDocument(newDoc);
	return result;
}

bool ExtractPageText(IPDF_Document* doc, int pageIndex, std::wstring* out)
{
	if (!doc || !out) return false;
	out->clear();

	IPDF_Page* page = doc->GetPage(pageIndex);
	if (!page) return false;
	if (!page->IsParsed()) page->ParseContent();

	IPDF_PageText* text = page->GetPageText();
	if (!text) {
		page->Release();
		return false;
	}
	text->ParseText();
	const int n = text->CountChars();

	struct Ch {
		wchar_t ch;
		float cy;
		float l;
		float r;
		float fs;
	};
	std::vector<Ch> chars;
	chars.reserve((size_t)n);
	for (int i = 0; i < n; ++i) {
		PDSDK_CharInfo info;
		memset(&info, 0, sizeof(info));
		text->GetCharInfo(i, &info);
		if (info.unicode == 0) continue;
		Ch c;
		c.ch = info.unicode;
		c.cy = (info.box_top + info.box_bottom) * 0.5f;
		c.l = (std::min)(info.box_left, info.box_right);
		c.r = (std::max)(info.box_left, info.box_right);
		c.fs = info.font_size;
		chars.push_back(c);
	}
	text->Release();
	page->Release();

	std::sort(chars.begin(), chars.end(), [](const Ch& a, const Ch& b) {
		if (a.cy != b.cy) return a.cy > b.cy;
		return a.l < b.l;
	});

	size_t i = 0;
	while (i < chars.size()) {
		const float rowCy = chars[i].cy;
		const float rowTol = (std::max)(1.0f, chars[i].fs * 0.5f);
		size_t j = i;
		while (j < chars.size() && std::fabs(chars[j].cy - rowCy) <= rowTol) ++j;

		std::vector<Ch> line(chars.begin() + i, chars.begin() + j);
		std::sort(line.begin(), line.end(), [](const Ch& a, const Ch& b) { return a.l < b.l; });
		float prevRight = -1e9f;
		for (size_t k = 0; k < line.size(); ++k) {
			const Ch& c = line[k];
			if (k > 0 && c.l - prevRight > (std::max)(1.0f, c.fs * 0.3f)) out->push_back(L' ');
			out->push_back(c.ch);
			prevRight = c.r;
		}
		out->push_back(L'\n');
		i = j;
	}
	return true;
}

CompareStats CCompareEngine::GetStats() const
{
	CompareStats st;
	st.pageCount = (int)m_pageDiffs.size();
	for (const PageDiff& pd : m_pageDiffs) {
		st.deleted += pd.deleted;
		st.added += pd.added;
		st.modified += pd.modified;
	}
	return st;
}

} 
