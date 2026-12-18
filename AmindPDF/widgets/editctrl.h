#pragma once

using namespace Gdiplus;
class CAmdEdt_EditEx : public CWnd
{
public:
	enum Align
	{
		AlignLeft = 0,
		AlignCenter = 1,
		AlignRight = 2
	};
	CAmdEdt_EditEx(BOOL bDownUpBtns);
	virtual ~CAmdEdt_EditEx();
	void SetSuffix(const CString& cs) { m_csSuffix = cs; }
	CString GetText();
	int GetInt();
	void SetInt(int n);
	float GetFloat();
	void SetFloat(float f);
	void SetRange(int nMin, int nMax) { m_nMin = nMin; m_nMax = nMax; }
	void SetText(const CString& cs);
	void SetEnable(BOOL bEnable);
	void LoadColorsFromSkinMgr();
	void SetCtlID(UINT id) { m_uCtlID = id; }
	void SetParentBgClr(Color clr) { m_clrParentBg = clr; }

	void SetNumberMode(BOOL b, BOOL bFloat = FALSE) { m_bNumber = b; m_bFloat = bFloat; }
	void SetPasswordMode(BOOL b) { m_bPassworder = b; }
	void SetTextAlign(Align e) { m_eAlign = e; }
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMouseHover(WPARAM wParam, LPARAM lParam);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	DECLARE_MESSAGE_MAP()
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	CString m_csText;
	CString m_csSuffix;
	int m_nMin;
	int m_nMax;
	UINT m_uCtlID;
	BOOL m_bNumber;
	BOOL m_bFloat;
	BOOL m_bPassworder;
	BOOL m_bDownUpBtns;
	BOOL m_bMouseEnter;
	CRect m_rcUpBtn;
	CRect m_rcDownBtn;
	int m_iBtnHov;
	int m_iBtnPressed;
	BOOL m_bShowCaret;
	BOOL m_bFocuse;
	BOOL m_bEnable;
	Color m_clrBorderN;
	Color m_clrBorderHov;
	Color m_clrBorderSel;
	Color m_clrBorderCold;
	Color m_clrBg;
	Color m_clrBgCold;
	Color m_clrBgSelection;
	Color m_clrText;
	Color m_clrTextCold;
	Color m_clrParentBg;
	float m_fFontSize;
	CString m_csFont;
	
	Align m_eAlign;
	int m_iCurCaret;
	int m_iSelEnd;
	CPoint m_ptLBtnDown;
	CTypedPtrArray<CPtrArray, CRect*> m_lsCharPos;
	
	BOOL GetBtn(CPoint point, CRect& rc);
	void SendTextChangNotifyMsg();
	CRect _GetEditBox();
	CString GetRenderText();


	void _BuildCarets();
	void _FreeCarets();
	int _GetCarets(CPoint point);
	BOOL _GetCaretPos(int iCaret, CPoint& pt1, CPoint& pt2);
	int _GetPreviousCaret();
	int _GetNextCaret();
	int _GetCurCaret() { return m_iCurCaret; }
	CRect _GetCurSelRect();
	void _DrawEdit(Gdiplus::Graphics& g);
	void _DrawBtns(Gdiplus::Graphics& g, IPDF_WindowsDevice* pWinDC);
	void _StartDrawEditCaret();
	void _DrawEditCaret(Gdiplus::Graphics& g);
	void _EndDrawEditCaret();
	void _ReplaceEditText(UINT nChar);
	void _InsertEditText(UINT nChar);
	void _BackSpaceEditText();
	void _DeleteEditText();


public:
	enum {
		CBS_OVER = 0x00000001,
		CBS_FOCUS = 0x00000002,
		CBS_SELECTED = 0x00000004,
		CBS_TRACKING = 0x00000008
	};
	UINT m_uStatus;
};