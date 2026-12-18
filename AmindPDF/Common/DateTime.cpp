#include "pch.h"
#include "DateTime.h"





int _gAfxGetTimeZoneInSeconds(char tzhour, BYTE tzminute)
{
	return (int)tzhour * 3600 + (int)tzminute * (tzhour >= 0 ? 60 : -60);
}

BOOL _gAfxIsLeapYear(SHORT year)
{
	return ((year % 400 == 0) || ((year % 4 == 0) && (year % 100 != 0)));
}

WORD _gAfxGetYearDays(SHORT year)
{
	return (_gAfxIsLeapYear(year) == TRUE ? 366 : 365);
}

BYTE _gAfxGetMonthDays(SHORT year, BYTE month)
{
	BYTE	mDays;
	switch (month)
	{
	case 1:
	case 3:
	case 5:
	case 7:
	case 8:
	case 10:
	case 12:
		mDays = 31;
		break;

	case 4:
	case 6:
	case 9:
	case 11:
		mDays = 30;
		break;

	case 2:
		if (_gAfxIsLeapYear(year) == TRUE)
			mDays = 29;
		else
			mDays = 28;
		break;

	default:
		mDays = 0;
		break;
	}

	return mDays;
}

CAmdEdt_DateTime::CAmdEdt_DateTime()
{
	ResetDateTime();
}

CAmdEdt_DateTime::CAmdEdt_DateTime(const CStringA& dtStr)
{
	ResetDateTime();

	FromPDFDateTimeString(dtStr);
}

CAmdEdt_DateTime::CAmdEdt_DateTime(const CAmdEdt_DateTime& datetime)
{
	operator = (datetime);
}

CAmdEdt_DateTime::CAmdEdt_DateTime(const SYSTEMTIME& st)
{
	operator = (st) ;
}


void CAmdEdt_DateTime::ResetDateTime()
{
	_tzset();

	time_t	curTime;
	time(&curTime);
	struct tm* newtime;
	
	newtime = localtime(&curTime);

	dt.year = newtime->tm_year + 1900;
	dt.month = newtime->tm_mon + 1;
	dt.day = newtime->tm_mday;
	dt.hour = newtime->tm_hour;
	dt.minute = newtime->tm_min;
	dt.second = newtime->tm_sec;
	dt.tzHour = _timezone / 3600 * -1;
	dt.tzMinute = (abs(_timezone) % 3600) / 60;
}

CAmdEdt_DateTime& CAmdEdt_DateTime::operator = (const CAmdEdt_DateTime& datetime)
{
	memcpy(&dt, &datetime.dt, sizeof(FX_DATETIME));
	return *this;
}

CAmdEdt_DateTime& CAmdEdt_DateTime::operator = (const SYSTEMTIME& st)
{
	_tzset();

	dt.year = (SHORT)st.wYear;
	dt.month = (BYTE)st.wMonth;
	dt.day = (BYTE)st.wDay;
	dt.hour = (BYTE)st.wHour;
	dt.minute = (BYTE)st.wMinute;
	dt.second = (BYTE)st.wSecond;
	dt.tzHour = _timezone / 3600 * -1;
	dt.tzMinute = (abs(_timezone) % 3600) / 60;
	return *this;
}

BOOL CAmdEdt_DateTime::operator == (CAmdEdt_DateTime& datetime)
{
	return (memcmp(&dt, &datetime.dt, sizeof(FX_DATETIME)) == 0);
}

BOOL CAmdEdt_DateTime::operator != (CAmdEdt_DateTime& datetime)
{
	return (memcmp(&dt, &datetime.dt, sizeof(FX_DATETIME)) != 0);
}

BOOL CAmdEdt_DateTime::operator > (CAmdEdt_DateTime& datetime)
{
	CAmdEdt_DateTime dt1 = ToGMT();
	CAmdEdt_DateTime dt2 = datetime.ToGMT();
	int d1 = (((int)dt1.dt.year) << 16) | (((int)dt1.dt.month) << 8) | (int)dt1.dt.day;
	int d2 = (((int)dt1.dt.hour) << 16) | (((int)dt1.dt.minute) << 8) | (int)dt1.dt.second;
	int d3 = (((int)dt2.dt.year) << 16) | (((int)dt2.dt.month) << 8) | (int)dt2.dt.day;
	int d4 = (((int)dt2.dt.hour) << 16) | (((int)dt2.dt.minute) << 8) | (int)dt2.dt.second;

	if (d1 > d3) return TRUE;
	if (d1 == d3 && d2 > d4) return TRUE;
	return FALSE;
}

BOOL CAmdEdt_DateTime::operator >= (CAmdEdt_DateTime& datetime)
{
	CAmdEdt_DateTime dt1 = ToGMT();
	CAmdEdt_DateTime dt2 = datetime.ToGMT();
	int d1 = (((int)dt1.dt.year) << 16) | (((int)dt1.dt.month) << 8) | (int)dt1.dt.day;
	int d2 = (((int)dt1.dt.hour) << 16) | (((int)dt1.dt.minute) << 8) | (int)dt1.dt.second;
	int d3 = (((int)dt2.dt.year) << 16) | (((int)dt2.dt.month) << 8) | (int)dt2.dt.day;
	int d4 = (((int)dt2.dt.hour) << 16) | (((int)dt2.dt.minute) << 8) | (int)dt2.dt.second;

	if (d1 > d3) return TRUE;
	if (d1 == d3 && d2 >= d4) return TRUE;

	return FALSE;
}

BOOL CAmdEdt_DateTime::operator < (CAmdEdt_DateTime& datetime)
{
	CAmdEdt_DateTime dt1 = ToGMT();
	CAmdEdt_DateTime dt2 = datetime.ToGMT();
	int d1 = (((int)dt1.dt.year) << 16) | (((int)dt1.dt.month) << 8) | (int)dt1.dt.day;
	int d2 = (((int)dt1.dt.hour) << 16) | (((int)dt1.dt.minute) << 8) | (int)dt1.dt.second;
	int d3 = (((int)dt2.dt.year) << 16) | (((int)dt2.dt.month) << 8) | (int)dt2.dt.day;
	int d4 = (((int)dt2.dt.hour) << 16) | (((int)dt2.dt.minute) << 8) | (int)dt2.dt.second;

	if (d1 < d3) return TRUE;
	if (d1 == d3 && d2 < d4) return TRUE;
	return FALSE;
}

BOOL CAmdEdt_DateTime::operator <= (CAmdEdt_DateTime& datetime)
{
	CAmdEdt_DateTime dt1 = ToGMT();
	CAmdEdt_DateTime dt2 = datetime.ToGMT();
	int d1 = (((int)dt1.dt.year) << 16) | (((int)dt1.dt.month) << 8) | (int)dt1.dt.day;
	int d2 = (((int)dt1.dt.hour) << 16) | (((int)dt1.dt.minute) << 8) | (int)dt1.dt.second;
	int d3 = (((int)dt2.dt.year) << 16) | (((int)dt2.dt.month) << 8) | (int)dt2.dt.day;
	int d4 = (((int)dt2.dt.hour) << 16) | (((int)dt2.dt.minute) << 8) | (int)dt2.dt.second;

	if (d1 <= d3) return TRUE;
	if (d1 == d3 && d2 <= d4) return TRUE;
	return FALSE;
}

CAmdEdt_DateTime::operator time_t()
{
	struct tm newtime;

	newtime.tm_year = dt.year - 1900;
	newtime.tm_mon = dt.month - 1;
	newtime.tm_mday = dt.day;
	newtime.tm_hour = dt.hour;
	newtime.tm_min = dt.minute;
	newtime.tm_sec = dt.second;

	return mktime(&newtime);
}

CAmdEdt_DateTime& CAmdEdt_DateTime::FromPDFDateTimeString(const CStringA& dtStr)
{
	int strLength = dtStr.GetLength();
	if (strLength > 0)
	{
		int i = 0;
		int j, k;
		char ch;
		while (i < strLength)
		{
			ch = dtStr[i];
			if (ch >= '0' && ch <= '9') break;
			i ++;
		}
		if (i >= strLength) return *this;

		j = 0;
		k = 0;
		while (i < strLength && j < 4)
		{
			ch = dtStr[i];
			k = k * 10 + ch - '0';
			j ++;
			if (ch < '0' || ch > '9') break;
			i ++;
		}
		dt.year = (SHORT)k;
		if (i >= strLength || j < 4) return *this;

		j = 0;
		k = 0;
		while (i < strLength && j < 2)
		{
			ch = dtStr[i];

			if(ch < '0' || ch > '9') 
			{
				i ++;
				continue;
			} 

			k = k * 10 + ch - '0';
			j ++;
		
			i ++;
		}
		dt.month = (BYTE)k;
		if (i >= strLength || j < 2) return *this;

		j = 0;
		k = 0;
		while (i < strLength && j < 2)
		{
			ch = dtStr[i];
			if(ch < '0' || ch > '9') 
			{
				i ++;
				continue;
			} 
			k = k * 10 + ch - '0';
			j ++;
			
			i ++;
		}
		dt.day = (BYTE)k;
		if (i >= strLength || j < 2) return *this;

		j = 0;
		k = 0;
		while (i < strLength && j < 2)
		{
			ch = dtStr[i];
			if(ch < '0' || ch > '9') 
			{
				i ++;
				continue;
			} 
			k = k * 10 + ch - '0';
			j ++;
		
			i ++;
		}
		dt.hour = (BYTE)k;
		if (i >= strLength || j < 2) return *this;

		j = 0;
		k = 0;
		while (i < strLength && j < 2)
		{
			ch = dtStr[i];
			if(ch < '0' || ch > '9') 
			{
				i ++;
				continue;
			} 
			k = k * 10 + ch - '0';
			j ++;
		
			i ++;
		}
		dt.minute = (BYTE)k;
		if (i >= strLength || j < 2) return *this;

		j = 0;
		k = 0;
		while (i < strLength && j < 2)
		{
			ch = dtStr[i];
			if(ch < '0' || ch > '9') 
			{
				i ++;
				continue;
			} 
			k = k * 10 + ch - '0';
			j ++;
		
			i ++;
		}
		dt.second = (BYTE)k;
		if (i >= strLength || j < 2) return *this;

		ch = dtStr[i ++];
		if (ch != '-' && ch != '+') return *this;
		if (ch == '-')
			dt.tzHour = -1;
		else
			dt.tzHour = 1;
		j = 0;
		k = 0;
		while (i < strLength && j < 2)
		{
			ch = dtStr[i];
			k = k * 10 + ch - '0';
			j ++;
			if (ch < '0' || ch > '9') break;
			i ++;
		}
		dt.tzHour *= (char)k;
		if (i >= strLength || j < 2) return *this;

		ch = dtStr[i ++];
		if (ch != '\'') return *this;
		j = 0;
		k = 0;
		while (i < strLength && j < 2)
		{
			ch = dtStr[i];
			k = k * 10 + ch - '0';
			j ++;
			if (ch < '0' || ch > '9') break;
			i ++;
		}
		dt.tzMinute = (BYTE)k;
		if (i >= strLength || j < 2) return *this;
	}

	return  *this;
}

CStringA CAmdEdt_DateTime::ToCommonDateTimeString()
{
	CStringA str1;
	str1.Format("%04d-%02d-%02d %02d:%02d:%02d ", dt.year, dt.month, dt.day, dt.hour, dt.minute, dt.second);
	if (dt.tzHour < 0)
		str1 += "-";
	else
		str1 += "+";
	CStringA str2;
	str2.Format("%02d:%02d", abs(dt.tzHour), dt.tzMinute);
	return str1 + str2;
}

CStringA CAmdEdt_DateTime::ToPDFDateTimeString()
{
	CStringA dtStr;
	char tempStr[32];
	sprintf(tempStr, "D:%04d%02d%02d%02d%02d%02d", dt.year, dt.month, dt.day, dt.hour, dt.minute, dt.second);
	dtStr = CStringA(tempStr);
	if (dt.tzHour < 0)
		dtStr += CStringA("-");
	else
		dtStr += CStringA("+");
	sprintf(tempStr, "%02d'%02d'", abs(dt.tzHour), dt.tzMinute);
	dtStr += CStringA(tempStr);
	return dtStr;
}

void CAmdEdt_DateTime::ToSystemTime(SYSTEMTIME& st)
{
	CAmdEdt_DateTime dt = *this;
	time_t t = (time_t)dt;
	struct tm* pTime = localtime(&t);
	if(pTime){ 
		st.wYear = (WORD)pTime->tm_year + 1900;
		st.wMonth = (WORD)pTime->tm_mon + 1;
		st.wDay = (WORD)pTime->tm_mday;
		st.wDayOfWeek = (WORD)pTime->tm_wday;
		st.wHour = (WORD)pTime->tm_hour;
		st.wMinute = (WORD)pTime->tm_min;
		st.wSecond = (WORD)pTime->tm_sec;
		st.wMilliseconds = 0;
	}
}

CAmdEdt_DateTime CAmdEdt_DateTime::ToGMT()
{
	CAmdEdt_DateTime dt = *this;
	dt.AddSeconds(-_gAfxGetTimeZoneInSeconds(dt.dt.tzHour, dt.dt.tzMinute));
	dt.dt.tzHour = 0;
	dt.dt.tzMinute = 0;
	return dt;
}

CAmdEdt_DateTime	CAmdEdt_DateTime::ToLocalTime()
{
	CAmdEdt_DateTime dt = ToGMT();

	TIME_ZONE_INFORMATION timeZone;
	GetTimeZoneInformation(&timeZone);
	int nZone = -(timeZone.Bias/60);
	int nSecond = nZone * 3600;
	dt.AddSeconds(nSecond);
	return dt;
}

CAmdEdt_DateTime& CAmdEdt_DateTime::AddDays(short days)
{
	if (days == 0) return *this;

	SHORT	y = dt.year, yy;
	BYTE		m = dt.month;
	BYTE		d = dt.day;
	int			mdays, ydays, ldays;

	ldays = days;
	if (ldays > 0)
	{
		yy = y;
		if (((WORD)m * 100 + d) > 300) yy ++;
		ydays = _gAfxGetYearDays(yy);
		while (ldays >= ydays)
		{
			y ++;
			ldays -= ydays;
			yy ++;
			mdays = _gAfxGetMonthDays(y, m);
			if (d > mdays)
			{
				m ++;
				d -= mdays;
			}
			ydays = _gAfxGetYearDays(yy);
		}
		mdays = _gAfxGetMonthDays(y, m) - d + 1;
		while (ldays >= mdays)
		{
			ldays -= mdays;
			m ++;
			d = 1;
			mdays = _gAfxGetMonthDays(y, m);
		}
		d += ldays;
	}
	else
	{
		ldays *= -1;
		yy = y;
		if (((WORD)m * 100 + d) < 300) yy --;
		ydays = _gAfxGetYearDays(yy);
		while (ldays >= ydays)
		{
			y --;
			ldays -= ydays;
			yy --;
			mdays = _gAfxGetMonthDays(y, m);
			if (d > mdays)
			{
				m ++;
				d -= mdays;
			}
			ydays = _gAfxGetYearDays(yy);
		}
		while (ldays >= d)
		{
			ldays -= d;
			m --;
			mdays = _gAfxGetMonthDays(y, m);
			d = mdays;
		}
		d -= ldays;
	}

	dt.year = y;
	dt.month = m;
	dt.day = d;

	return *this;
}

CAmdEdt_DateTime& CAmdEdt_DateTime::AddSeconds(int seconds)
{
	if (seconds == 0) return *this;

	int	n;
	int	days;

	n = dt.hour * 3600 + dt.minute * 60 + dt.second + seconds;
	if (n < 0)
	{
		days = (n - 86399) / 86400;
		n -= days * 86400;
	}
	else
	{
		days = n / 86400;
		n %= 86400;
	}
	dt.hour = (BYTE)(n / 3600);
	dt.hour %= 24;
	n %= 3600;
	dt.minute = (BYTE)(n / 60);
	dt.second = (BYTE)(n % 60);
	if (days != 0) AddDays(days);

	return *this;
}


CString gGetTimeString(SYSTEMTIME time) {
	CString swTime;

	
	SYSTEMTIME TmpTime;
	WCHAR StrDate[128] = { 0 };
	WCHAR strTime[128] = { 0 };
	WCHAR strTmpDate[128] = { 0 };
	WCHAR strTmpTime[128] = { 0 };
	
	TmpTime.wDay = time.wDay;
	TmpTime.wYear = time.wYear;
	TmpTime.wMonth = time.wMonth;
	TmpTime.wHour = time.wHour;
	TmpTime.wMinute = time.wMinute;
	TmpTime.wSecond = time.wSecond;
	TmpTime.wMilliseconds = time.wMilliseconds;
	TmpTime.wDayOfWeek = time.wDayOfWeek;

	GetLocaleInfo(LOCALE_USER_DEFAULT, LOCALE_SSHORTDATE, StrDate, sizeof(StrDate) / sizeof(WCHAR));
	GetLocaleInfo(LOCALE_USER_DEFAULT, LOCALE_STIMEFORMAT, strTime, sizeof(strTime) / sizeof(WCHAR));
	GetTimeFormat(LOCALE_USER_DEFAULT, LOCALE_USE_CP_ACP, &TmpTime, strTime, strTmpTime, sizeof(strTmpTime) / sizeof(WCHAR));
	GetDateFormat(LOCALE_USER_DEFAULT, NULL, &TmpTime, StrDate, strTmpDate, sizeof(strTmpDate) / sizeof(WCHAR));
	swTime = strTmpDate;
	swTime += L" ";
	swTime += strTmpTime;
	return swTime;
}
CString gGetTimeString(CAmdEdt_DateTime dt, BOOL bShowZone, BOOL bOnlyDate)
{
	SYSTEMTIME st;
	dt.ToSystemTime(st);
	SYSTEMTIME fst;
	fst.wYear = st.wYear;
	fst.wMonth = st.wMonth;
	fst.wDay = st.wDay;
	fst.wDayOfWeek = st.wDayOfWeek;
	fst.wHour = st.wHour;
	fst.wMinute = st.wMinute;
	fst.wSecond = st.wSecond;
	fst.wMilliseconds = st.wMilliseconds;
	CString sDt = gGetTimeString(fst);

	if (bOnlyDate)
	{
		int nSpace = sDt.Find(' ');
		if (nSpace > 0)
		{
			CString sTemp = sDt.Left(nSpace);
			sDt = sTemp;
		}
	}
	else if (bShowZone)
	{
		if (dt.dt.tzHour < 0)
			sDt += L" -";
		else
			sDt += L" +";
		CString zn;
		zn.Format(L"%02d:%02d", abs(dt.dt.tzHour), dt.dt.tzMinute);
		sDt += zn;
	}
	return sDt;
}


















