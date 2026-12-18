#pragma once
#include "../watermarksettinDlg.h"
class CAmdEdt_BatesPrevView : public CWatermarkPreview
{
public:
	CAmdEdt_BatesPrevView(IPDF_PageDesigner* pDesigner);
	virtual ~CAmdEdt_BatesPrevView();

protected:
	afx_msg void OnPaint();
	afx_msg void OnDestroy();
	
	DECLARE_MESSAGE_MAP()
};