#pragma once











class iAmdEdt_PageView;

struct iAmdEdt_SurfaceRect
{
	int left;
	int top;
	int right;
	int bottom;
};

class iAmdEdt_SurfaceEvent
{
public:
	virtual ~iAmdEdt_SurfaceEvent() {}

	
	virtual void OnActiveViewChanged(iAmdEdt_PageView* ) {}

	
	
	virtual void OnSelectionChanged(iAmdEdt_PageView* ,
	                                const iAmdEdt_SurfaceRect* ,
	                                int ) {}

	
	virtual void OnViewChanged(iAmdEdt_PageView* ) {}
};


#define AMDSURFACE_F_NOACTIVATE  0x01
#define AMDSURFACE_F_CLICKAWAY   0x02
#define AMDSURFACE_F_TOPMOST     0x04
