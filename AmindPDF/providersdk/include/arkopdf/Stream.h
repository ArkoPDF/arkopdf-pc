#pragma once






class iAmdAiStream
{
public:
	virtual ~iAmdAiStream() {}

	
	virtual void OnDelta(LPCTSTR pszText) = 0;

	
	virtual BOOL IsCancelled() { return FALSE; }

	
	virtual void OnReset() {}
};
