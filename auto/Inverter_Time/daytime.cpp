// Daytime.c
// Daytime.c
// simple versions of unix time routines
// by Rob Wills with help from the Web
// first version, June 15, 2003 for the SWWP project (TI DSP)
#include <vcl.h>
#pragma hdrstop
#include "daytime.h"

const int mdays[] =
		{ 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
const int DaysPerMonth[] =
		{ 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

///////////////////////////////////////////////////////////////////////////////
// Time in seconds since 1/1/1970 to time structure
// Translation from ALGOL in Collected Algorithms of CACM.
// Algorithm 199, Author: Robert G. Tantzen
// See also: Zeller's Congruence - an algorithm devised
// by Julius Christian Johannes Zeller
// to calculate the day of the week for any calendar date.

void TimeToStruct(unsigned long jsecs, struct dtm * ts) {
	unsigned long s, j, d, m, y;
	unsigned int hr,min,sec,yr,mon,day;

	j = jsecs / 86400L + 719469L;  // extract day: 86400 seconds per day, 719469~2000 years
	s = jsecs % 86400L;

	sec  = s % 60;                  // calc time
	min = ((s / 60) % 60);
	hr = s / 3600;
//	ts->wday = (j + 2) % 7;
// Julian date converter. Takes a julian date (the number of days since
// some distant epoch or other), and fills ts.
	y = (4L * j - 1L) / 146097L;
	j = 4L * j - 1L - 146097L * y;
	d = j / 4L;
	j = (4L * d + 3L) / 1461L;
	d = 4L * d + 3L - 1461L * j;
	d = (d + 4L) / 4L;
	m = (5L * d - 3L) / 153L;
	d = 5L * d - 3 - 153L * m;
	d = (d + 5L) / 5L;
	y = 100L * y + j;
	if (m < 10)
		m += 2;
	else {
		m -= 10;
		++y;
		}
	yr=y-2000;
	mon=m+1;
	day=d;
	
// load structure
	ts->sec  = sec;
	ts->min  = min;
	ts->hour = hr;
	ts->day  = day;
	ts->mon  = mon;
	ts->year = yr;
}


//////////////////////////////////////////////////////////////////////////////
// convert time structure into seconds from 1/1/1970
// note year is y-2000, mon is 1-12, day is 1-31.
time_t StructToTime(struct dtm *ts) {
	unsigned long res;
	unsigned char year,mon,mday,hour,min,sec;
	unsigned int zyear;
// unload the char structure
	year=ts->year;
	mon=ts->mon-1;
	if(mon>11)
		return(0);
	mday=ts->day;
	hour=ts->hour;
	min=ts->min;
	sec=ts->sec;

// calc year base 1900
	zyear = year - 70 + 100;
// add years plus(y+1)/4 days for leap years
	res = SECONDS_PER_YEAR*zyear+ SECONDS_PER_DAY*((zyear+1L)/4L);
	res += SECONDS_PER_DAY*mdays[mon];
// If it's a leap-year, and after feb, add another day
	if ((mon>1) && (((zyear+2)%4)==0)) // the "+2" is due to -70 above. Leap Years are div by 4.
		res += SECONDS_PER_DAY;
	res += SECONDS_PER_DAY*(mday-1);
	res += SECONDS_PER_HOUR*hour;
	res += SECONDS_PER_MINUTE*min;
	res += sec;
	return res;
}

////////////////////////////////////////////////
char* TimeString(time_t Time) {
static char str[30];
struct dtm d;

	TimeToStruct(Time, &d);
	sprintf(str,"%2u-%02u-%02u %2u:%02u:%02u",d.mon,d.day,d.year,d.hour,d.min,d.sec);
	return str;
}

////////////////////////////////////////////////
// return local integer time now compatible with inverter
time_t LongTime(void) {

// The old way of doing it; works on Borland, but using TDateTime is safer
/*	tzset(); // Load _timezone from environment var
	tmx = time(NULL);  // get current time
struct tm *tblock;
	tblock = localtime(&tmx); // convert to struct
	tmx-=_timezone; // Convert to Local Time
	if(tblock->tm_isdst)
		tmx+=3600;
*/
TDateTime DTM;
__int64 Xlong;
time_t tmx;

   DTM=Now();
   Xlong=(double)DTM*SECONDS_PER_DAY;
   Xlong-=LONG_EPOCH; // difference in Epochs (in seconds).
   tmx=Xlong;
   return tmx;
}

////////////////////////////////////////////////
// return local integer time compatible with inverter from TDateTime Var
time_t TDateTimetoTime_T(TDateTime DTM) {
__int64 Xlong;
time_t tmx;
   Xlong=(double)DTM*SECONDS_PER_DAY;
   Xlong-=LONG_EPOCH; // difference in Epochs (in seconds).
   tmx=Xlong;
   return tmx;
}

////////////////////////////////////////////////
// return TDateTime Var from integer time
TDateTime Time_TtoTDateTime(time_t tmx) {
__int64 Xlong;
TDateTime DTM;
   Xlong=tmx+LONG_EPOCH;
   DTM=((double)Xlong)/SECONDS_PER_DAY;
   return DTM;
}

///////////////////////////////////////////////////////////////////////

//backwards compatible stuff from original daytime.cpp/h
///////////////////////////////////////////////////////////////////////////////
// Daytime.cpp
///////////////////////////////////////////////////////////////////////////////
// simple versions of unix time routines
// by Rob Wills with help from the Web (and the original Algol routines)
// first version, June 15, 2003 for the SWWP project (TI DSP)
// See also: Zeller's Congruence - an algorithm devised
// by Julius Christian Johannes Zeller
// to calculate the day of the week for any calendar date.

bool DayTimeDecodeError;


///////////////////////////////////////////////////////////////////////////////
void ZeroTS(struct dtm * ts) {
// load structure
	ts->sec  = 0;
	ts->min  = 0;
	ts->hour = 0;
	ts->day  = 1; // days start at 1
	ts->mon  = 1; // and months too
	ts->year = 0;
}

///////////////////////////////////////////////////////////////////////////////
unsigned char DOW(tTime jsecs) {
// Returns day of week - Sunday=1.
	unsigned long j;
	unsigned char DayofWeek;

	j = (jsecs / SECONDS_PER_DAY) + 719469L;  // extract day: 86400 seconds per day, 719469~2000 years
	DayofWeek = (unsigned char)(j + 3) % 7;
	return(DayofWeek);
}

///////////////////////////////////////////////////////////////////////////////
unsigned char DOY(unsigned char year, unsigned char month, unsigned char day) {
// Returns day of year - Jan 1 = 1, given ymd. Year must be in y2k=0 format.
	unsigned int DayofYear;

	DayofYear = day + mdays[month-1];
	// allow for leap year
	if (month > 1 && ((year) % 4 == 0 && ((year) % 100 != 0 || (year) % 400 == 0))) {
		DayofYear++;
		}
	return(DayofYear);
}

////////////////////////////////////////////////
char* DayTimeString(tTime Time) {
static char str[30];
struct dtm d;

	TimeToStruct(Time, &d);
	sprintf(str,"%2u-%02u-%02u %2u:%02u:%02u",d.mon,d.day,d.year,d.hour,d.min,d.sec);
	return str;
}


////////////////////////////////////////////////////////////////////////////////
char* TimeString(tTime ctm) {
static char str[30];
struct dtm d;

	TimeToStruct(ctm, &d);
	sprintf(str,"%2u:%02u:%02u",d.hour,d.min,d.sec);
	return str;
}

////////////////////////////////////////////////////////////////////////////////
char* DayString(tTime ctm) {
static char str[30];
struct dtm d;
	TimeToStruct(ctm, &d);
	sprintf(str,"%2u-%02u-%02u",d.mon,d.day,d.year);
return(str);
}

////////////////////////////////////////////////////////////////////////////////
bool BadNumber(char* S) {
unsigned int l,i;
	l=(unsigned int)strlen(S);
	if((l==0) || (l>2)) // length error
		return false;
	for(i=0;i<strlen(S);i++)
		if((S[i]<'0') || (S[i]>'9') )
			return true;
	return false;
}

////////////////////////////////////////////////////////////////////////////////
// Decode a date string. Format is loose - one or two chars OK per field
tTime DecodeDate(char* str) {
char *pm,*pd,*py;
tTime T;
unsigned int DPM;
struct dtm ts;
	ZeroTS(&ts);
	DayTimeDecodeError=false;
	pm=strtok((char*)str,"-");
	pd=strtok(NULL,"-");
	py=strtok(NULL,"-");
// Month
	if(pm==NULL)goto Error; // no : at all
	if(BadNumber(pm)) goto Error; // bad number
	ts.mon=atoi(pm);
	if(ts.mon==0)goto Error; // bad number - mon=1-12
// Calc DPM
	DPM=DaysPerMonth[ts.mon];
	if((ts.mon==2)&&((ts.year%4)==0))DPM++;
// Day
	if(pd!=NULL) {
		if(BadNumber(pd)) goto Error; // bad number
		ts.day=atoi(pd);
		if( (ts.day==0) || (ts.day>DPM) )goto Error; // bad number - day=1-31
		}
// Year
	if(py!=NULL) {
		if(BadNumber(py)) goto Error; // bad number
		ts.year=atoi(py);
		}
// Calc and return
	T=StructToTime(&ts);
//	gotoxy(1,22); mprintf("%s",DayTimeString(T));
	return(T);
// Error Return
Error:
	DayTimeDecodeError=true;
	return(0);
}

////////////////////////////////////////////////////////////////////////////////
// Decode a time string. Format is loose - one or two chars OK per field
tTime DecodeTime(char* str) {
char *ph,*pm,*ps;
tTime T;
struct dtm ts;
	ZeroTS(&ts);
	DayTimeDecodeError=false;
	ph=strtok(str,":");
	pm=strtok(NULL,":");
	ps=strtok(NULL,":");
// Hour
	if(ph==NULL)goto Error; // no : at all
	if(BadNumber(ph)) goto Error; // bad number
	ts.hour=atoi(ph);
	if(ts.hour>23)goto Error; // max is 23
// Minute
	if(pm!=NULL) {
		if(BadNumber(pm)) goto Error; // bad number
		ts.min=atoi(pm);
	if(ts.min>59)goto Error; // max is 59
		}
// Second
	if(ps!=NULL) {
		if(BadNumber(ps)) goto Error; // bad number
		ts.sec=atoi(ps);
		if(ts.sec>59)goto Error; // max is 59
		}
// Calc and return
	T=StructToTime(&ts);
//	gotoxy(1,22); mprintf("%s",DayTimeString(T));
	return(T);
// Error Return
Error:
	DayTimeDecodeError=true;
	return(0);
}


