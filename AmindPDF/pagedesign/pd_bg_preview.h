#pragma once
#include "../watermarksettinDlg.h"
class CAmdEdt_BackgroundPrevView : public CWatermarkPreview
{
public:
	CAmdEdt_BackgroundPrevView(IPDF_PageDesigner* pDesigner);
	~CAmdEdt_BackgroundPrevView();

protected:
	
	afx_msg void OnPaint();
	afx_msg void OnDestroy();
	
	DECLARE_MESSAGE_MAP()
};