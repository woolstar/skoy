
// Daytime.h

#ifndef _DAYTIME_H_
#define _DAYTIME_H_

#define SECONDS_PER_MINUTE 60L
#define SECONDS_PER_HOUR 3600L
#define SECONDS_PER_DAY 86400L
#define SECONDS_PER_YEAR 31536000L
#define LONG_EPOCH 2209161600L

#include <Time.h>
#include <stdio.h>

struct dtm
{
	unsigned char year;
	unsigned char mon;
	unsigned char day;
	unsigned char hour;
	unsigned char min;
	unsigned char sec;
};

time_t StructToTime(struct dtm *ts);
void TimeToStruct(unsigned long jsecs, struct dtm * ts);
char* TimeString(time_t Time);
time_t LongTime(void);
time_t TDateTimetoTime_T(TDateTime DTM);
TDateTime Time_TtoTDateTime(time_t tmx);

//backwards compatible stuff for original daytime.cpp/h
typedef  unsigned long tTime;

char* DayTimeString(tTime Time);
char* DayString(tTime ctm);
//tTime StructToTime(struct dtm *ts);
void ZeroTS(struct dtm * ts);
unsigned char DOW(tTime jsecs);
unsigned char DOY(tTime year, unsigned char month, unsigned char day);

extern bool DayTimeDecodeError;
tTime DecodeDate(char* str);
tTime DecodeTime(char* str);

#endif


