#pragma once
#include "../watermarksettinDlg.h"
class CAmdEdt_HFPrevView : public CWatermarkPreview 
{
public:
	CAmdEdt_HFPrevView(IPDF_PageDesigner* pDesigner);
	virtual ~CAmdEdt_HFPrevView();

protected:
	afx_msg void OnPaint();
	afx_msg void OnDestroy();
	
	DECLARE_MESSAGE_MAP()
};