#pragma once







class iAmdEdt_Progress
{
public:
	
	virtual int IsCancel() = 0;

	
	virtual void SetRange(float min, float max) = 0;

	
	virtual void SetCurPos(float pos) = 0;
};
