#pragma once

class  CAmdEdt_DateTime
{
public:
	CAmdEdt_DateTime();
	CAmdEdt_DateTime(const CStringA& dtStr);
	CAmdEdt_DateTime(const CAmdEdt_DateTime& datetime);
	CAmdEdt_DateTime(const SYSTEMTIME& st);


	CAmdEdt_DateTime&	operator = (const CAmdEdt_DateTime& datetime);
	CAmdEdt_DateTime&	operator = (const SYSTEMTIME& st);
	BOOL				operator == (CAmdEdt_DateTime& datetime);
	BOOL				operator != (CAmdEdt_DateTime& datetime);
	BOOL				operator > (CAmdEdt_DateTime& datetime);
	BOOL				operator >= (CAmdEdt_DateTime& datetime);
	BOOL				operator < (CAmdEdt_DateTime& datetime);
	BOOL				operator <= (CAmdEdt_DateTime& datetime);

	operator time_t();

	CAmdEdt_DateTime&	FromPDFDateTimeString(const CStringA& dtStr);
	CStringA		ToCommonDateTimeString();
	CStringA		ToPDFDateTimeString();
	void				ToSystemTime(SYSTEMTIME& st);
	CAmdEdt_DateTime	ToGMT();
	CAmdEdt_DateTime	ToLocalTime();
	CAmdEdt_DateTime&	AddDays(short days);
	CAmdEdt_DateTime&	AddSeconds(int seconds);
	
	void				ResetDateTime();

	struct FX_DATETIME
	{
		SHORT	year;
		BYTE		month;
		BYTE		day;
		BYTE		hour;
		BYTE		minute;
		BYTE		second;
		CHAR		tzHour;
		BYTE		tzMinute;
	}dt;
};

CString gGetTimeString(SYSTEMTIME time);
CString gGetTimeString(CAmdEdt_DateTime dt, BOOL bShowZone = FALSE, BOOL bOnlyDate= FALSE);