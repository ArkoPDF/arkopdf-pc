#pragma once




















inline CRect PlacePaneNearSelection(const CRect& rcSel, const CPoint& pt,
                                    const CSize& szWin, const CRect& rcClient,
                                    int nInset)
{
	const int GAP = 8;    
	const int MARGIN = 8; 
	const int nShadow = nInset > 0 ? nInset : 0;

	const int cx = szWin.cx - 2 * nShadow;
	const int cy = szWin.cy - 2 * nShadow;
	if (cx <= 0 || cy <= 0) {
		
		return CRect(rcSel.left, rcSel.top,
			rcSel.left + szWin.cx, rcSel.top + szWin.cy);
	}

	const int nTopLimit = rcClient.top + MARGIN;
	const int nBottomLimit = rcClient.bottom - MARGIN;
	const int nLeftLimit = rcClient.left + MARGIN;
	const int nRightLimit = rcClient.right - MARGIN;

	
	const BOOL bPreferBelow = (pt.y - rcSel.top) > (rcSel.bottom - pt.y);
	const int nBelow = rcSel.bottom + GAP;
	const int nAbove = rcSel.top - GAP - cy;

	int top = bPreferBelow ? nBelow : nAbove;
	BOOL bAboveBelow = (top >= nTopLimit && top + cy <= nBottomLimit);
	if (!bAboveBelow) {
		const int nOther = bPreferBelow ? nAbove : nBelow;
		if (nOther >= nTopLimit && nOther + cy <= nBottomLimit) {
			top = nOther;
			bAboveBelow = TRUE;
		}
	}

	int left = 0;
	if (bAboveBelow) {
		
		
		
		const int xMid = (rcSel.Width() < 2 * cx)
			? rcSel.CenterPoint().x : pt.x;
		left = xMid - cx / 2;
		if (left < nLeftLimit)
			left = nLeftLimit;
		if (left + cx > nRightLimit)
			left = nRightLimit - cx;
	}
	else {
		
		top = pt.y - cy / 2;
		if (top < nTopLimit)
			top = nTopLimit;
		if (top + cy > nBottomLimit)
			top = nBottomLimit - cy;

		if (rcSel.right + GAP + cx <= nRightLimit) {
			left = rcSel.right + GAP;
		}
		else if (rcSel.left - GAP - cx >= nLeftLimit) {
			left = rcSel.left - GAP - cx;
		}
		else {
			
			left = pt.x - cx / 2;
			if (left < nLeftLimit)
				left = nLeftLimit;
			if (left + cx > nRightLimit)
				left = nRightLimit - cx;
		}
	}

	return CRect(left - nShadow, top - nShadow,
		left - nShadow + szWin.cx, top - nShadow + szWin.cy);
}
