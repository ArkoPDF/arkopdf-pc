#include "pch.h"
#include "tool_editobj.h"

CAmdEdt_EditObjectTool::CAmdEdt_EditObjectTool() {}
CAmdEdt_EditObjectTool::~CAmdEdt_EditObjectTool() {}

void CAmdEdt_EditObjectTool::Init(iAmdEdt_App* pApp) {}
void CAmdEdt_EditObjectTool::Destroy() {}
const char* CAmdEdt_EditObjectTool::GetName() {
	return TNAME_EDITOBJ;
}


void CAmdEdt_EditObjectTool::OnActivate(int bPersistent) {}
void CAmdEdt_EditObjectTool::OnDeactivate() {}


int CAmdEdt_EditObjectTool::OnLButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) { return FALSE; }
int CAmdEdt_EditObjectTool::OnLButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) { return FALSE; }
int CAmdEdt_EditObjectTool::OnLButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) { return FALSE; }
int CAmdEdt_EditObjectTool::OnMouseMove(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) { return FALSE; }
int CAmdEdt_EditObjectTool::OnRButtonDown(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) { return FALSE; }
int CAmdEdt_EditObjectTool::OnRButtonUp(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) { return FALSE; }
int CAmdEdt_EditObjectTool::OnRButtonDblClk(iAmdEdt_PageView* pPageView, UINT nFlags, const CPoint& point) { return FALSE; }
int CAmdEdt_EditObjectTool::OnMouseWheel(iAmdEdt_PageView* pPageView, UINT nFlags, short zDelta, const CPoint& point) { return FALSE; }

int CAmdEdt_EditObjectTool::OnDraw(iAmdEdt_PageView* pPageView, HDC hDC) { return FALSE; }

int CAmdEdt_EditObjectTool::OnKeyDown(UINT nKeyCode, UINT nFlags) { return FALSE; }
int CAmdEdt_EditObjectTool::OnKeyUp(UINT nKeyCode, UINT nFlags) { return FALSE; }
int CAmdEdt_EditObjectTool::OnChar(UINT nKeyCode, UINT nFlags) { return FALSE; }

int CAmdEdt_EditObjectTool::IsProcessing() { return FALSE; }

int CAmdEdt_EditObjectTool::DoCopy() { return FALSE; }
int CAmdEdt_EditObjectTool::DoCut() { return FALSE; }
int CAmdEdt_EditObjectTool::DoReplace() { return FALSE; }
int CAmdEdt_EditObjectTool::DoDelete() { return FALSE; }
int CAmdEdt_EditObjectTool::DoPaste() { return FALSE; }