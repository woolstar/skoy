///////////////////////////////////////////////////////////////
// SkyStream SIP Comm Program (iComm)
// (C) R. Wills, Intergrid LLC. 2006
// (C) Southwest Windpower Inc. 2006
///////////////////////////////////////////////////////////////
// Version History
// 1.00, 7/10/2006 Tesla's 150th Birthday - First Version
// 1.10, 7/29/2006 Ported to Console App - much handier
// 2.00  7/31/2006 - see Version.h from now on..
///////////////////////////////////////////////////////////////
#include "stdafx.h"
#include "SIPComm.h"
#include<stdio.h>
//#include <conio.h>
#include "SIP.h"
#include "SIPCmds.h"
#include "Report.h"
#include "CMD.h"
#include "Calib.h"
#include "DayTime.h"
#include "IniFile.h"
#include "FileName.h"
#include "Access.h"
#include "CalVersion.h"

extern FILE* stdprn;
using namespace std;
char ApplDir[100],LogID[100],LogDefault[100];
tTime ComputerTime;

///////////////////////////////////////////////////////////////////////////////
void PrintHeading(void) {
	clrscr();
	textcolor(YELLOW); textbackground(BLUE);
mprintf("===============================================================================");
	mprintf("\nSkyStream Comm Program (iComm)  %s -- %s  %s      (c)SWWP 2006",
		CAL_VERSION,__DATE__,__TIME__);
	mprintf("\nSet iComm Parameters in iComm.ini                                              ");
	mprintf("\n===============================================================================");
	textcolor(YELLOW); textbackground(BLACK);
}

//TODO: commenting out large chunk of code for now... dcm
#if 0
///////////////////////////////////////////////////////////////////////////////
void UpdateComputerTime(void) {
struct tm *newtime;
char am_pm[] = "AM";
__time64_t long_time;
	_time64( &long_time );  // Get the Time
	newtime = _localtime64( &long_time );
	ComputerTime=(unsigned long)time(NULL);
	ComputerTime-=_timezone; // this is gmt
	if(_daylight)ComputerTime+=3600;
}

///////////////////////////////////////////////////////////////////////////////
int _tmain(int argc, TCHAR* argv[], TCHAR* envp[]) {
unsigned int port;	// port number
unsigned int baud;	// baud rate
unsigned char Title[50];
char JustName[50];
unsigned int i;
struct dtm ts;

	// initialize MFC and print and error on failure
//	if (!AfxWinInit(::GetModuleHandle(NULL), NULL, ::GetCommandLine(), 0)) {
//		_tprintf(_T("Fatal Error: MFC initialization failed\n"));
//		return(99);
//		}
	strcpy((char*)Title,"iComm V"); strcat((char*)Title,CAL_VERSION);
	SetConsoleTitle((char*)Title);
	stdprn = fopen("LPT1", "wb");
// Heading
	PrintHeading();
// Set Application Directory & Open IniFile
	FileGetPath(ApplDir,argv[0]);
	strcat(ApplDir,"\\");

// Initialize Serial Port
	port = GetIniLong("Comm","Port",1);		// default is port 1
	baud = GetIniLong("Comm","Baud",19200); // default is 19.2K
	SerialOK=InitSerial(port,baud);
	sprintf((char*)Title,"iComm V%s -- Port %u",CAL_VERSION,port);
	SetConsoleTitle((char*)Title);

// Initialize SIP
	InitSIP();
	SlaveAddress = GetIniLong("SIP","Address",1);
	DeviceType = GetIniLong("SIP","DeviceType",1);
	SIPNetwork = GetIniLong("SIP","Network",1);
	RetryWait = GetIniLong("SIP","RxWait",500); // Additional Wait if Rx times out, ms, before resend
// Call Localtime to set timezone and daylight, get local time
	UpdateComputerTime();
// Get Log Parameters from initfile
	LogPeriod = GetIniLong("LOG","PERIOD",60); // default is 60 seconds
	if(GetIniBool("LOG","ENABLED",0)) { // default is disabled
		Logging=true;
		GetIniString(LogID,"LOG","ID","Sky");
		TimeToStruct(ComputerTime,&ts);
		sprintf(LogDefault,"%s%02u%02u%02u.csv",LogID,ts.mon,ts.day,ts.year);
		GetIniString(JustName,"LOG","FILENAME",LogDefault);
		strcpy(LogFileName,ApplDir);
		strcat(LogFileName,JustName);

		if(argc<2) // don't log if there's a special command line param
			OpenLogFile();
		}
	else
		Logging=false;
	if(LogPeriod<1)LogPeriod=1;

mprintf("\n===============================================================================");
// Initialize other stuff
	CMDInit();
	AccessInit();
	Calib_Init();
// Show whether it's an App or Boot Loader
	mprintf("\n");
RetryBL:
	GetBLStatusWait();
	PrintBootStatus(Retry++);
	if(BLRunning) {
		Sleep(500);
		goto RetryBL;
		}
	mprintf("\n");
/*
// Set Owner Access so we can set Clock
	Sleep(250);
	SendCommandWait(ccGET_SECURITY_CHALLENGE,Access_OWNER);
	RequestedAccess=Access_OWNER;
	Sleep(250);
// Set inverter clock
	SendCommandWaitLP(ccSET_DATE_TIME,ComputerTime);
	Sleep(250);
*/
// Special Commands
	if((argc>1) && (strcmpi(argv[1],"SPLOAD")==0))
		SetpointLoad();
	else
		Sleep(1200); // allow page to display
	ReportHeader();
///////////////////////////////////////////////////////////////////////////////
	while(1) {
// Clear Rx Buffer
		ClearRx();
// Normal Status Poll (Get OPState)
		if(OnLine)
			SendCommandWait(ccGET_MAIN_STATUS);

// Error Timer
		if(ErrorTimer) {
			ErrorTimer--;
			if(ErrorTimer==0)
				ClearEOL(40,24);
			}
// Clear Rx Buffer
		ClearRx();
// Wait Loop
		for(i=0;i<PollPeriod;i++) {
			Sleep(1);
// Commands Proc
		ProcessCMDChar();
		}
	DataLog(); // Check if we should copy an Opstate to the log file.
	}
}
#endif



