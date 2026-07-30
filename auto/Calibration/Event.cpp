// Event.cpp - Event Printing Routines
#include "stdafx.h"
#include <stdio.h>
//#include <conio.h>
#include <time.h>
#include "EVCode.h"
#include "SIPComm.h"
#include "Event.h"
#include "OPState.h"
#include "DayTime.h"
#define gotoxy
#define textcolor
#define textbackground
#define ClearEOL
#define clrscr()

////////////////////////////////////////////////////////////////////////////////
void Pad(unsigned char *S,short N) {
// trunc & fill S to N chars
short i,L;
L=(short)strlen((const char*)S);
if(L<N)
	for(i=L;i<N;i++) // note zero base
		S[i]=' ';
S[N]=0; // end and truncate
}

////////////////////////////////////////////////////////////////////////////////
void DumpEventList(unsigned short *Event,unsigned short DataLength) {
unsigned char	i;
unsigned char *S;
unsigned short Records,Offset;
unsigned short EventCount,BufferSize,CurrentMilliSeconds,FirstRecord;
unsigned long CurrentSeconds;
tTime Time;
unsigned short Code, MilliSeconds,Val1,Val2,Val3,Val4,EventNum;;
char Buf[200];

//	clrscr();
	textcolor(YELLOW); textbackground(BLUE);
//	gotoxy(1,1);
// event count..
#define RECORD_LENGTH 8
Records=(DataLength-7)/(2*RECORD_LENGTH);
EventCount=Event[0];
BufferSize=Event[1];
CurrentSeconds=Event[3]; CurrentSeconds=(CurrentSeconds<<16)+Event[2];
CurrentMilliSeconds=Event[4];
FirstRecord=Event[5];
//cprintf("Dlen=%u  Recs=%u  EvCnt=%u  Buf %u  Current Time = %s.%03u\r\n",
//	DataLength,Records,EventCount,BufferSize,eTimeString(CurrentSeconds),CurrentMilliSeconds);

	textcolor(YELLOW); textbackground(GREEN);
	gotoxy(1,1);
	cprintf("Event Code   Date        Time       Val1  Val2  Val3   Description       ");
	textcolor(YELLOW); textbackground(BLUE);
	for(i=0; i<Records; i++) {
		Offset=RECORD_LENGTH*i+6;
		Time=Event[Offset+1]; Time=(Time<<16)+Event[Offset+0];
		MilliSeconds=Event[Offset+2];
		Code=Event[Offset+3];
		Val1=Event[Offset+4];
		Val2=Event[Offset+5];
		Val3=Event[Offset+6];
		Val4=Event[Offset+7]; //dup rec #
		EventNum=EventCount-FirstRecord+i;
		gotoxy(1,EventNum+2);
		if((Code!=0) && (Code!=65535)) {
//			gotoxy(1,EventNum+2);
//			cprintf("                                                                               ");
			S=EventString(Code,Val1,Val2,Val3,Val4);
			Pad(S,25);
			sprintf(Buf,"%5u %4u %s.%03u %6d %6d %6d %s",
				FirstRecord-i,Code,DayTimeString(Time), MilliSeconds,Val1,Val2,Val3,S);
			mprintf(Buf);
			}
//		else {
//			sprintf(Buf,"%5u %4u",FirstRecord-i,Code);
//			mprintf(Buf);
//			}
	} // end for()
} // end routine
///////////////////////////////////////////////////////////////////////////////

#define btest(w,b)	((w&(1<<b))!=0)
///////////////////////////////////////////////////////////////////////////////
char* SystemStatusString(unsigned short st) {
static char s[100];
strcpy(s,"");
if (btest(st, ST_TX_LEN))			strcat(s,"TXLEN ");
if (btest(st, ST_TRAP))			strcat(s,"TRAP ");

if (btest(st, ST_DRIVE_OFF))	strcat(s,"DRV_OFF ");
if (btest(st, ST_SLAVE_SHUT))	strcat(s,"SLAVE_SHUT ");
if (btest(st, ST_THSW_SHUT))	strcat(s,"THSW_SHUT ");

if (btest(st, ST_RUN))			strcat(s,"RUN ");
if (btest(st, ST_DISABLED))		strcat(s,"DISABLE ");
if (btest(st, ST_WAITING))		strcat(s,"WAITING ");
if (btest(st, ST_ADDR_FLAG))	strcat(s,"ADDRFLG ");

if (btest(st, ST_HITEMP))		strcat(s,"HI_TEMP ");
if (btest(st, ST_BACKOFF))		strcat(s,"PWR_REDUCT ");
if (btest(st, ST_SETPOINT_MAGIC)) strcat(s,"SETP_ERR ");
if (btest(st, ST_SETPOINT_CRC)) strcat(s,"SETP_CRC ");
return(s);
}

///////////////////////////////////////////////////////////////////////////////
char* GridStatusString(unsigned int st){
static char s[100];
s[0]=0; // clear the string
if (btest(st, LST_L1V_HIGH)) strcat(s,"L1V_HI ");
if (btest(st, LST_L1V_LOW)) strcat(s,"L1V_LO ");
if (btest(st, LST_L2V_HIGH)) strcat(s,"L2V_HI ");
if (btest(st, LST_L2V_LOW)) strcat(s,"L2V_LO ");
if (btest(st, LST_L3V_HIGH)) strcat(s,"L3V_HI ");
if (btest(st, LST_L3V_LOW)) strcat(s,"L3V_LO ");
if (btest(st, LST_PHASE_ERROR)) strcat(s,"PHASE_ERR ");
if (btest(st, LST_FREQ_HIGH)) strcat(s,"FREQ_HI ");
if (btest(st, LST_FREQ_LOW)) strcat(s,"FREQ_LO ");
if (btest(st, LST_DPLL_UNLOCK)) strcat(s,"UNLOCK ");
if (btest(st, LST_VAI)) strcat(s,"ISLAND ");
if (btest(st, LST_RES_COMP_HIGH)) strcat(s,"ResCompHi ");
return(s);
}

///////////////////////////////////////////////////////////////////////////////
unsigned char* EventString(short Code,short Val1,short Val2,short Val3,short Val4) {
static char Line[200];

strcpy(Line,"");

// Print an Event Code
	switch (Code) {
	case 0: 	sprintf(Line,"--"); break;
///////////////
// Shutdowns
// Hardware Shutdowns
	case EV_VDC_HI_INT:	sprintf(Line,"VDC_HI_INT"); break;
	case EV_VDC_LO_INT:	sprintf(Line,"VDC_LO_INT"); break;
	case EV_IOUT_POS:	sprintf(Line,"IOUT_POS"); break;
	case EV_IOUT_NEG:	sprintf(Line,"IOUT_NEG"); break;
	case EV_VAC_PEAK:	sprintf(Line,"VAC_PEAK"); break;
	case EV_DRV_FAULT:	sprintf(Line,"DRV_FAULT"); break;
	case EV_TURBINE_OVERSPEED:	sprintf(Line,"TURB-OVERSPD"); break;
	case EV_RES_COMP_HI:	sprintf(Line,"RES_COMP_HI"); break;

// Status-Based Shutdowns
	case EV_SYSSTATUS:	sprintf(Line,"SYSSTATUS");
		strcat(Line,SystemStatusString(Val1));
		break;
	case EV_GRID_VOLTAGE:	sprintf(Line,"GRIDVOLTAGE");
		strcat(Line,GridStatusString(Val1));
		break;
	case EV_GRID_FREQ:	sprintf(Line,"GRIDFREQ");
		strcat(Line,GridStatusString(Val1));
		break;

// Slave Shutdowns
	case EV_SLAVE_IOUT_ERROR:	sprintf(Line,"SLAVE_IOUT_ERR."); break;
	case EV_SLAVE_THS_ERROR:	sprintf(Line,"SLAVE_THS_ERR"); break;

// System
	case EV_POWER_UP:
		if(Val1==1) // Watchdog Did it
			sprintf(Line,"Watchdog Reset");
		else
			sprintf(Line,"POWER_UP");
		break;
	case EV_TRAP_ERROR:	sprintf(Line,"TRAP_ERROR"); break;
	case EV_FLASH_ERROR:	sprintf(Line,"FLASH_ERROR"); break;

// Boot
	case EV_BOOT_LOAD:	sprintf(Line,"BOOT_LOAD"); break;
	case EV_BOOT_HW_TYPE:	sprintf(Line,"BOOT_HW_TYPE"); break;
	case EV_BOOT_OLDVER:	sprintf(Line,"BOOT_OLDVER"); break;
	case EV_BOOT_NEWVER:	sprintf(Line,"BOOT_NEWVER"); break;

// Control
	case EV_ENABLE:	if(Val1) sprintf(Line,"ENABLE");
					else sprintf(Line,"DISABLE"); break;
	case EV_QUIET:	if(Val1) sprintf(Line,"QUIET");
					else sprintf(Line,"UNQUIET"); break;

// Events
	case EV_LOST_EVENT_RECORD:	sprintf(Line,"LOST_EVENT_RECORD"); break;
	case EV_EVENT_POINTERS_RESET:	sprintf(Line,"EVENT_POINTERS_RESET"); break;
	case EV_TEST_EVENT:	sprintf(Line,"TEST EVENT"); break;

///////////////////////////////////////////////////////////////////////////////
// Software Test (900)
// Note!!! Any events >= 900 are shown as test events

		default:
			if(Code>899)
				sprintf(Line,"TEST-%02u",Code-900);
			else
				sprintf(Line,"Unknown Code");
			break;

		}; // end switch

	return((unsigned char*)Line);
} // end routine


