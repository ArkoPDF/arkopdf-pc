#pragma once
class iAmdEdt_App;

class iAmdEdt_Module
{
public:
	virtual const char* GetName() = 0;
	virtual void Init(iAmdEdt_App* app) = 0;
	virtual void Exit() = 0;
	
	virtual void Execute(int cmdId) = 0;
	virtual void LoadTools() = 0;
};