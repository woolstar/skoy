// Reports.c  - Put Data up on the Screen
#include "stdafx.h"
#include <stdio.h>
//#include <conio.h>
#include <time.h>
#include "Report.h"
#include "SIPComm.h"
#include "OpState.h"
#include "SlaveOpState.h"
#include "DayTime.h"
#include "Event.h"
#include "Sip.h"
#include "CMD.h"
#include "Access.h"
#include "Version.h"
#define gotoxy
#define textcolor
#define textbackground
#define ClearEOL
#define clrscr()


extern struct opstate_t 	OP;

unsigned int LastTurbineStatus,LastGridStatus,LastSystemStatus,LastSlaveStatus;

#define HEADER_TEXT_COLOR YELLOW
#define ANNUNCIATOR textcolor(BLACK);textbackground(WHITE);gotoxy(73,25);
#define NORMAL	{textcolor(YELLOW); textbackground(WHITE);}
#define WHITEBG	{textcolor(YELLOW); textbackground(BLUE);}
#define TYB	{textcolor(YELLOW); textbackground(BLUE);}
#define TYG	{textcolor(YELLOW); textbackground(WHITE);}
#define TYR	{textcolor(YELLOW); textbackground(RED);}
#define TYM	{textcolor(YELLOW); textbackground(MAGENTA);}
#define TGM	{textcolor(WHITE); textbackground(MAGENTA);}
#define TBY	{textcolor(BLACK); textbackground(YELLOW);}
#define TWG	{textcolor(WHITE); textbackground(WHITE);}
#define TWR	{textcolor(WHITE); textbackground(RED);}

// Generic bit set/clear/test macros
#define bset(w,b)		w|=(1<<b)
#define bclr(w,b)		w&=(~(1<<b))
#define btest(w,b)	((w&(1<<b))!=0)
#define nbtest(w,b)	((w&(1<<b))==0)

void GoHome(void) {
 gotoxy(CMD_XPOS+InCount,25);
	textcolor(YELLOW); textbackground(BLUE);
}

void Clear_Screen(void) {
	textcolor(YELLOW); textbackground(BLUE);
	clrscr();
	gotoxy(1,1);
}
#pragma message I am compiling
///////////////////////////////////////////////////////////////////////////////
void PrintSystemStatus(unsigned short st) {
textcolor(YELLOW);
if (btest(st, ST_TX_LEN))			{textbackground(RED); mprintf("TXLEN ");}
if (btest(st, ST_TRAP)) {textbackground(RED); mprintf("TRAP "); }

if (btest(st, ST_DRIVE_OFF))	{textbackground(RED); mprintf("DRV_OFF "); }
if (btest(st, ST_SLAVE_SHUT))	{textbackground(RED); mprintf("SLAVE_SHUT "); }
if (btest(st, ST_THSW_SHUT))	{textbackground(RED); mprintf("THSW_SHUT "); }

if (btest(st, ST_RUN))			{textbackground(WHITE); mprintf("RUN ");}
if (btest(st, ST_DISABLED))		{textbackground(RED); mprintf("DISABLE "); }
if (btest(st, ST_WAITING))		{textbackground(MAGENTA); mprintf("WAITING "); }
if (btest(st, ST_ADDR_FLAG)) {textbackground(GREEN); mprintf("ADDR_FLAG "); }

if (btest(st, ST_HITEMP))		{textbackground(RED); mprintf("HI_TEMP "); }
if (btest(st, ST_BACKOFF))		{textbackground(RED); mprintf("PWR_REDUCT "); }
if (btest(st, ST_SETPOINT_MAGIC)) {textbackground(RED); mprintf("SETP_ERR "); }
if (btest(st, ST_SETPOINT_CRC)) {textbackground(RED); mprintf("SETP_CRC "); }
textcolor(YELLOW); textbackground(BLUE);
}

///////////////////////////////////////////////////////////////////////////////
void PrintSlaveStatus(unsigned short st) {
textcolor(YELLOW);
if (btest(st, S_ST_IOUT_ERROR))	{textbackground(RED); mprintf("IOUT_ERROR ");}
if (btest(st, S_ST_THS_ERROR))	{textbackground(RED); mprintf("THS_ERROR ");}
if (btest(st, S_ST_NO_COMM))	{textbackground(RED); mprintf("NO SLAVE COMM ");}

textcolor(YELLOW); textbackground(BLUE);
}
///////////////////////////////////////////////////////////////////////////////
void PrintTurbineStatus(unsigned short Status) {
textcolor(YELLOW);
if (btest(Status, TS_QUIET))		{textbackground(MAGENTA); mprintf("QUIET "); }

if (btest(Status, TS_LOWSPEED))	{textbackground(RED); mprintf("LO_SPEED "); }
if (btest(Status, TS_BRAKING))		{textbackground(RED); mprintf("BRAKE "); }
if (btest(Status, TS_OVERSPEED))	{textbackground(RED); mprintf("OVERSPEED "); }
if (btest(Status, TS_NOSTALL))		{textbackground(RED); mprintf("NO_STALL_CON "); }

if (btest(Status, TS_TSR_INCR))		{textbackground(GREEN); mprintf("INCR "); }
if (btest(Status, TS_RAMP))		{textbackground(RED); mprintf("RAMP "); }
if (btest(Status, TS_POWER_HIGH))		{textbackground(MAGENTA); mprintf("PHIGH "); }
if (btest(Status, TS_TSR_LIMIT))		{textbackground(MAGENTA); mprintf("TSRLIM "); }
textcolor(YELLOW); textbackground(BLUE);
}

///////////////////////////////////////////////////////////////////////////////
void PrintGridStatus(unsigned int st){
char s[100];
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
if (btest(st, LST_RELAY_OPEN)) strcat(s,"RELAY_OPEN ");
if (btest(st, LST_VAI)) strcat(s,"ISLAND ");
if (btest(st, LST_RES_COMP_HIGH)) strcat(s,"ResCompHi ");

textcolor(YELLOW); textbackground(RED);
mprintf(s);
textcolor(YELLOW); textbackground(BLUE);
}

void PrintACRelay(short Line,short RelayState) {
// print a relay state string at the end of Line
gotoxy(75,Line);
if(RelayState) {
 	TYG; mprintf("Closed"); TYB;
	}
else {
	TYR; mprintf(" Open "); TYB;
	}
}
///////////////////////////////////////////////////////////////////////////////
void ReportHeader(void) {
double iCommVersion=2.0;
Clear_Screen();
	gotoxy(1,1);
	if(RxAddress==0xFFFFBB) {// Boot Loader Address
		textcolor(BLUE); textbackground(YELLOW);  
		mprintf("iCOMM - SKYSTREAM INVERTER MONITOR - CONNECTED TO   ***BOOT LOADER***           ");
		}
	else {
		textcolor(YELLOW); textbackground(MAGENTA);
		mprintf("iCOMM - SKYSTREAM INVERTER MONITOR - CONNECTED TO S/N %04u-%04u - ACCESS %s",(unsigned int)(RxAddress/10000L),			(unsigned int)(RxAddress%10000L),AccessString(OP.Access));
		}
// dividing lines
	textcolor(BLUE); textbackground(WHITE);
	gotoxy(1,2);
	mprintf("TURBINE                                                                         ");
	gotoxy(1,6);
	mprintf("INVERTER                                                                        ");
	gotoxy(1,9);
	mprintf("GRID                                                                            ");
	gotoxy(1,12);
	mprintf("SYSTEM                                                                          ");
	gotoxy(1,17);
	mprintf("EVENT                                                                           ");
	gotoxy(1,25);
	textcolor(YELLOW); textbackground(WHITE);
	mprintf("Command: ");
	LastTurbineStatus=LastGridStatus=LastSystemStatus=LastSlaveStatus=0;

GoHome();
}

///////////////////////////////////////////////////////////////////////////////
void ClearLineY(unsigned int y, char *S) {
gotoxy(1,y);
mprintf("%s",S);
gotoxy(1,y);

}

void Annunce(void) {
static short cycler;
if(!Reporting)
	return;
switch(cycler++) {
	case 0: ANNUNCIATOR mprintf("COMM*--"); break;
	case 1: ANNUNCIATOR mprintf("COMM-*-"); break;
	case 2: ANNUNCIATOR mprintf("COMM--*"); cycler=0; break;
	}
textcolor(YELLOW); textbackground(BLUE);

}

///////////////////////////////////////////////////////////////////////////////
void	Inverter_Report(void) {
char Buf[500];
#define START 2
#define X_STATUS 25

Annunce();

textcolor(YELLOW); textbackground(BLUE);
// TURBINE
ClearLineY(3,"RPM       VfromRPM      V RampStart      ");
mprintf("RPM %4.0f  VfromRPM %5.0fV Est Windspeed %5.0f m/s  ConTSR %5.2f  TSRLim %5.2f",
	1.0*OP.AltRPM,1.0*OP.VfrRPM,1.0*OP.WindSpeed, 0.01*OP.TargetTSR, 0.01*OP.TSRLimit);

ClearLineY(4,"Boost PW=     Limit =     Vin       V Vlink       V");
mprintf("Boost PW= %3.0f Limit = %3.0f Vin %6.1fV Vlink %6.1fV",1.0*OP.Bpw, 1.0*OP.LimBpw,
	0.1*OP.Vin, 0.1*OP.Vdcl);

if(LastTurbineStatus!=OP.TurbineStatus) {
	ClearEOL(1,5);
	LastTurbineStatus=OP.TurbineStatus;
	}
else
	gotoxy(1,5);
mprintf("Status: 0x%04X ",OP.TurbineStatus); PrintTurbineStatus(OP.TurbineStatus);

// INVERTER
gotoxy(68,6);
textcolor(YELLOW);
if (btest(OP.SysStatus, ST_RUN))
	textbackground(GREEN);
else
	textbackground(WHITE);
mprintf(" Pout      W ");
gotoxy(68,6);
mprintf(" Pout %5.0fW ", 1.0*OP.Pout);
textbackground(BLUE);

ClearLineY(7,"Pnom      W        Preq      W  ");
mprintf("Pnom %5.0fW        Preq %5.0fW  ",1.0*OP.Pmax, 1.0*OP.Preq);

ClearLineY(8,"Iout:       A      AMP=                Hz");
mprintf("Iout: %6.1fA      AMP=%5.0f      %5.2fHz",
0.01*OP.Iout, 1.0*OP.InvAmp, 0.01*OP.InvFreq);

// GRID
ClearLineY(10,"Grid: L1=     V L2=     V Rise=     V       Hz");
mprintf("Grid: L1=%5.1fV L2=%5.1fV Rise=%5.1fV  %5.2fHz Res=%5.3f Ohm",
	(0.1*OP.Vline1), (0.1*OP.Vline2), (0.1*OP.Vrise), (0.01*OP.LineFreq), (0.01*OP.CalcRline));

if(LastGridStatus!=OP.GridStatus) {
	ClearEOL(1,11);
	LastGridStatus=OP.GridStatus;
	}
else
	gotoxy(1,11);
mprintf("Status: 0x%04X ",OP.GridStatus); PrintGridStatus(OP.GridStatus);

//SYSTEM
//textcolor(YELLOW); textbackground(BLUE);
ClearLineY(13,"SWVers:    .      ThsM     C ThsS     C Thx     C");
mprintf("SWVers: %3u.%5.3f ThsM %4.1fC ThsS %4.1fC Thx %4.1fC",
	OP.SoftwareRev/1000,0.01*(OP.SoftwareRev%1000),0.1*OP.ThsMaster,0.1*OP.ThsSlave,0.1*OP.Thx);

ClearLineY(14,"Time                    Timer         Energy           kWH");
mprintf("Time %s  Timer %5u   Energy %9.3f kWH",
	   DayTimeString(OP.Time),OP.Timer,0.001*OP.AccWh);

if(LastSystemStatus!=OP.SysStatus) {
	ClearEOL(1,15);
	LastSystemStatus=OP.SysStatus;
	}
else
	gotoxy(1,15);
mprintf("System: 0x%04X ",OP.SysStatus); PrintSystemStatus(OP.SysStatus);

if(LastSlaveStatus!=OP.SlaveStatus) {
	ClearEOL(1,16);
	LastSlaveStatus=OP.SlaveStatus;
	}
else
	gotoxy(1,16);
mprintf("Slave:  0x%04X ",OP.SlaveStatus); PrintSlaveStatus(OP.SlaveStatus);

// Events
ClearLineY(18,"Events: Count       Status       Code      --                          ");
mprintf("Events: Count %5.0f Status %5.0f Code %4.0f -- ",
1.0*OP.EventCount, 1.0*OP.EventStatus, 1.0*OP.LastEventCode);
strcpy(Buf,(const char*)EventString(OP.LastEventCode,OP.EventStatus,0,0,0));
mprintf("%s",Buf);
//////////////////

GoHome();
}


/*////////////////////////////////////////////////////////////////////////////////
void Timer_Report(void)
{
//extern struct Timers_t		Timers;
	textcolor(YELLOW); textbackground(WHITE);
	gotoxy(1,1);
	mprintf("Timer Report:         %s  ",eTimeString(Timers.Time));

	textcolor(YELLOW); textbackground(BLUE);
	mprintf("\r\n\n");

	 mprintf("MilliSeconds           %10u\r\n",Timers.MilliSeconds);
	 mprintf("Seconds                %10lu\r\n",Timers.Time);
	 mprintf("FlashTimer             %10u\r\n",Timers.FlashTimer);
	 mprintf("Aux                		%10d\r\n",Timers.Aux);
	 mprintf("DCDC              		%10d\r\n",Timers.DCDC);
	 mprintf("LowBattery             %10u\r\n",Timers.LowBattery);

	GoHome();
}
*/

////////////////////////////////////////////////////////////////////////////////
void Hardware_Report(void)
{
//extern struct Timers_t		Timers;
	textcolor(YELLOW); textbackground(WHITE);
	gotoxy(1,1);
	mprintf("Hardware Report:");

	textcolor(YELLOW); textbackground(BLUE);
	mprintf("\r\n\n");

	 mprintf("ACTRA           0x%04X\r\n",Rx1DataI[0]);
	 mprintf("ACTRB           0x%04X\r\n",Rx1DataI[1]);
	 mprintf("CMPR1            %5u\r\n",Rx1DataI[2]);
	 mprintf("CMPR2            %5u\r\n",Rx1DataI[3]);
	 mprintf("CMPR3            %5u\r\n",Rx1DataI[4]);
	 mprintf("CMPR4            %5u\r\n",Rx1DataI[5]);
	 mprintf("CMPR5            %5u\r\n",Rx1DataI[6]);
	 mprintf("CMPR6            %5u\r\n",Rx1DataI[7]);
	 mprintf("COMCONA           0x%04X\r\n",Rx1DataI[8]);
	 mprintf("COMCONB           0x%04X\r\n",Rx1DataI[9]);
	 mprintf("\r\n");

	 mprintf("OP is %3u words long\r\n",sizeof(OP));
//	 mprintf("CS is %3u words long\r\n",sizeof(CS));

	GoHome();
}
////////////////////////////////////////////////////////////////////////////////
void Debug_Report(void) {
short i;
static char x;
	textcolor(YELLOW); textbackground(WHITE);
	gotoxy(1,1);
	mprintf("Debug Report: %3u\r\n\n",x++);

	textcolor(YELLOW); textbackground(BLUE);
	mprintf("INT:\r\n\n");
	 for(i=0;i<6;i++)
		mprintf("%u - 0x%04X  %5uu  %5ds\r\n",i,Rx1DataI[i],Rx1DataI[i],Rx1DataI[i]);
	 mprintf("\r\nLONG:\r\n\n");

//	 for(i=0;i<4;i++)
//		mprintf("%u - 0x%08lX  %10luu  %10lds\r\n",i,Rx1DataL[i+3],Rx1DataL[i+3],Rx1DataL[i+3]);

	GoHome();
}





