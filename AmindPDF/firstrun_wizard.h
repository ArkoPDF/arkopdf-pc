#pragma once





















#define WM_AMD_FIRSTRUN_CHECK   (WM_APP + 0x51)

namespace amdfirstrun
{
	
	BOOL IsDone();

	
	void ApplySavedLayout();

	



	void ShowIfNeeded(CWnd* pOwner);

	
	void MarkDone();
}
