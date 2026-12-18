#pragma once
class iAmdEdt_PageView;

class CAmdEdt_Caret {
public:
	CAmdEdt_Caret();
	~CAmdEdt_Caret();


	void Show(iAmdEdt_PageView* pPageView, const PDSDK_FloatPoint& ptTop, const PDSDK_FloatPoint& ptBottom);
	void Hide();
	void Draw(HDC hDC);
	void Update();
	
	void Reset();
protected:
BOOL m_bShow;
	iAmdEdt_PageView* m_pPageView;
	PDSDK_FloatPoint m_ptTop;
	PDSDK_FloatPoint m_ptBottom;
};