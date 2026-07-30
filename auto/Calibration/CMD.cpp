///////////////////////////////////////////////////////////////////////////////
// CMD.C - Command Processor
///////////////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include <stdio.h>
//#include <conio.h>
#include <time.h>
#include "SIP.h"
#include "SIPCmds.h"
#include "SIPComm.h"
#include "Calib.h"
#include "DayTime.h"
#include "Report.h"
#include "OpState.h"
#include "Access.h"
#include "CMD.h"
#include "CalVersion.h"
//bool BadAccessFlag;
//ShowResponse(const char *);


#define CMD_XPOS 10
char CMDLine[255];
char DLFile[100];
char PrevCmdStr[255];
char LoadResponse[200];
char CSResponse[200];

FILE *Flog;
FILE *FHexlog;
unsigned int InCount;
bool Logging;
bool OnLine;
bool EndCommand;
bool SIP_ShowHex, Listen, SyncEnable, ReportEnable;
bool Reporting, SPReporting;
unsigned int ListenAddr, ListenType; // filters
unsigned int PollPeriod,RetryWait,RetryWaitSave;
unsigned int Retry,RetryCount;
unsigned int LogPeriod,TraceStartParam;
bool CheckKeyboard;
char LogFileName[200];
tTime LoadedTime; // Static value for repeated D & T loads
extern tTime ComputerTime;
void UpdateComputerTime(void);
void Do_Download(char* Fname);
void Do_Upload(char* Fname);
int GetTableNumber(char c);
int GetLevelNumber(char c);
extern char ApplDir[100];
unsigned char SPCodeLetter(unsigned int Table);
int CSNumFromName(char* Name);
extern struct opstate_t 	OP;
char RespStr[255];

///////////////////////////////////////////////////////////////////////////////
// Comm Variable Initialization
void CMDInit(void)  { 
	InCount=0;
	OnLine=true;
	EndCommand=false;
	SIP_ShowHex=false;
	Listen=false;
	SyncEnable=true;
	ReportEnable=true;
	Reporting=true;
	SPReporting=true;
	ListenAddr=0; // listen filters
	ListenType=0;
	PollPeriod=150; // Status Poll
	//RetryWait=500; // Additional Wait if Rx times out, ms, before resend
	Retry=0;
	RetryCount=10;
	CharReceived=false;
	LoadedTime=0; // 0 means un-inited
//	LastLogTime=0; // if zero, log first one immediately
	CheckKeyboard=true;
	TraceStartParam=0;
}

///////////////////////////////////////////////////////////////////////////////
bool CheckSure(char * Head,char * Question) {
#if 0
char Buf[100];
char c;
	strcpy(Buf,Question);
	strcat(Buf,Head);
	strcat(Buf," [y or n]");
	ShowResponse(Buf);
#endif
#pragma message always returning true for CheckSure... dcm

//dcm:
	return true;

#if 0
	while(!kbhit());
	c=getch();
	if((c=='y') || (c=='Y'))
		return true;
	else
		return false;
#endif
}

///////////////////////////////////////////////////////////////////////////////
// Command Character Processor
void ProcessCMDChar() {
unsigned char c;
unsigned int i;

#pragma message ProcessCMDChar will always return... dcm
//dcm:

return;
#if 0
	if((!kbhit()) || (!CheckKeyboard) )
		return;
	c=getch();
// Check for Exit - this interferes with hex cmd etc.
//	if((c=='x')||(c=='X')) {
//	ExitRoutine();
//	}

// Check for and end of line
	if ((c == '\n') || (c == '\r')) {
		CMDLine[InCount] = 0; // Terminate the String
		if(InCount)
			DoCommand();
		}
	else if ((c == 8)) { // Backspace
		if (InCount > 0) {
			gotoxy(CMD_XPOS+InCount-1,25); putchar(' ');
			//gotoxy(CMD_XPOS+InCount,25);
			InCount--;
			}
		}
	else if ((c == 27)) { // Escape
		gotoxy(CMD_XPOS,25);
		for(i=0;i<InCount;i++)
			putchar(' ');
		gotoxy(CMD_XPOS,25);
		InCount=0;
		}
// Echo the Char
	else {
			gotoxy(CMD_XPOS+InCount,25); putchar(c);
			CMDLine[InCount++]=c;
		}
#endif
}

////////////////////////////////////////////////////////////////////////////////
void ClearCommand(void) {
gotoxy(CMD_XPOS,25);
InCount=0;
mprintf("                                                            ");
gotoxy(CMD_XPOS,25);
}

////////////////////////////////////////////////////////////////////////////////
// Keyboard Command  Handler
void DoCommand(void) {
unsigned int Index,Table,Level,SerHi,SerLo;
unsigned short TraceRecords,TraceLen;
unsigned short Estart,Estop;
unsigned short NEvents,LastEvent,EventBufLen,i,TableLen,Val;
char CBuffer[100];
char IDString[50];
char Ch2ID[5];
char *ID,*Value1,*Value2,*Value3; //,*,*Value4,*Value5;
int	NumValue1, NumValue2,NumValue3; //, ,NumValue4,NumValue5;
char	GoodValue1, GoodValue2,GoodValue3; //, ,GoodValue4,GoodValue5;
float FValue;

// Receive for a while to clear past char
	SIP_Receive(10);
/// Get Current Time for General Use
//struct tm *newtime;
tTime ComputerTime;
//char am_pm[] = "AM";
//__time64_t long_time;
//_time64( &long_time );
//	newtime = _localtime64( &long_time ); // Call Localtime to set timezone and daylight
DoItAgain:
	ComputerTime=(unsigned long)time(NULL);
	ComputerTime-=_timezone; // this is gmt
	if(_daylight)
		ComputerTime+=3600;
// Check our routines:
	struct dtm dt,LastDT;
/*	TimeToStruct(ComputerTime,&dt);
	TestTime=StructToTime(&dt);
	if(ComputerTime!=TestTime) {
		gotoxy(40,23);
		mprintf("Time Error: C=%s, DT=%s",DayTimeString(ComputerTime),DayTimeString(TestTime));
		}*/
// Parse the input line
	if (CMDLine[0]==0) // strlen==0
		goto CmdEnd;
	ID=strtok((char*)CMDLine, " ");
	if (ID == NULL)
		goto CmdEnd;

	strcpy(IDString,ID);
	Value1=strtok(NULL, " ");
	Value2=strtok(NULL, " ");
	Value3=strtok(NULL, " ");
	//Value4=strtok(NULL, " ");
	//Value5=strtok(NULL, " ");
	//mprintf("ID= %s, Values=%s %s %s\n",ID,Value1,Value2,Value3);

// Decode numeric args
	NumValue1 = 0;
	NumValue2 = 0;
	NumValue3 = 0;
	//NumValue4 = 0;
	//NumValue5 = 0;

// Init Good value
	GoodValue1 = 0;
	GoodValue2 = 0;
	GoodValue3 = 0;
	//GoodValue4 = 0;
	//GoodValue5 = 0;

	if (Value1 != NULL) {
		if ((Value1[0] == '0') && (Value1[1] == 'x')) {
			GoodValue1 = sscanf(Value1+2, "%x", &NumValue1);
			}
		else {
			GoodValue1 = sscanf(Value1, "%d", &NumValue1);
			}
		}
	if (Value2 != NULL) {
		if ((Value2[0] == '0') && (Value2[1] == 'x')) {
			GoodValue2 = sscanf(Value2+2, "%x", &NumValue2);
			}
		else {
			GoodValue2 = sscanf(Value2, "%d", &NumValue2);
			}
			}
if (Value3 != NULL) {
		if ((Value3[0] == '0') && (Value3[1] == 'x')) {
			GoodValue3 = sscanf(Value3+2, "%x", &NumValue3);
			}
		else {
			GoodValue3 = sscanf(Value3, "%d", &NumValue3);
			}
		}
 /*		if (Value4 != NULL) {
		if ((Value4[0] == '0') && (Value4[1] == 'x')) {
			GoodValue4 = sscanf(Value4+2, "%x", &NumValue4);
			}
		else {
			GoodValue4 = sscanf(Value4, "%d", &NumValue4);
			}
		}
	if (Value5 != NULL) {
		if ((Value5[0] == '0') && (Value5[1] == 'x')) {
			GoodValue5 = sscanf(Value5+2, "%x", &NumValue5);
			}
		else {
			GoodValue5 = sscanf(Value5, "%d", &NumValue5);
			}
		}
		*/
	//mprintf("NumValue1=%d good=%d\n", NumValue1, GoodValue1);

#define OK 1
//////////////////////////////////////////////////////////////////////////////
// Multiple Letter Commands
// iComm Control
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Handle Setpoint Access, Get and Put commands; Second letter is Table.
	if(strlen(ID)==2) { // only 2 char commands work here
		strcpy(Ch2ID,ID);
		strupr(Ch2ID);
///////////////////////////
		if(Ch2ID[0]=='G') {
			Table=GetTableNumber(Ch2ID[1]);
			if(Table==-1) {
				ShowResponse("\nInvalid SP Table - must be one of OITGCFPSXM");
				goto CmdEnd;
				}
			if(GoodValue1)
 				SendCommandWait(ccGET_SETPOINT_VALUE,Table,NumValue1);
			else
				ShowResponse("Missing arg: G[T] <address>");
				goto CmdEnd;
			} // end of 'G'
///////////////////////////
		else if(Ch2ID[0]=='S') { // show setpoint table
			Table=GetTableNumber(Ch2ID[1]);
			if(Table==-1) {
				ShowResponse("\nInvalid SP Table - must be one of OITGCFPSXM");
				goto CmdEnd;
				}
			SendCommandWait(ccGET_SETPOINT_TABLE,Table); // returns table#, len & array
			if((RxSync&0xc0)!=prGOOD_RESPONSE)
				goto CmdEnd;
			i=RxGetInt(); // Discard first param = Table Number
			TableLen=RxGetInt();
			if(TableLen>100)
				TableLen=100;
			clrscr();
			ReportHeader();
			gotoxy(1,19);
			textcolor(YELLOW); textbackground(GREEN);
			mprintf("%c=  ",SPCodeLetter(Table));
			for(i=0;i<TableLen;i++) {
				Val=(unsigned short)RxGetInt();
				mprintf("%u,",Val);
				if( ((i%10)==9) && (i<(TableLen-1)) )
					mprintf("\n%02u: ",i+1);
				}
			textcolor(YELLOW); textbackground(BLUE);
			Sleep(50);
				goto CmdEnd;
			} // end of 'S'
///////////////////////////
		else if (Ch2ID[0]=='P') {	// SP write
			Table=GetTableNumber(Ch2ID[1]);
			if(Table==-1) {
				ShowResponse("\nInvalid SP Table - must be one of oitgcfpsxm");
				goto CmdEnd;
				}
			if(GoodValue2)
 				SendCommandWait(ccSET_SETPOINT_VALUE,Table,NumValue1,NumValue2);
			else
				ShowResponse("Missing arg(s): Put <address> <data>");
				goto CmdEnd;
			} // end of 'P'

		else if (Ch2ID[0]=='A') {	// Access
			Level=GetLevelNumber(Ch2ID[1]);
			if(Level==-1) {
				ShowResponse("Invalid Access Level - must be one of aoitgcf");
				goto CmdEnd;
				}
 			SendCommandWait(ccGET_SECURITY_CHALLENGE,Level);
			RequestedAccess=Level;
			goto CmdEnd;
			} // end of 'A'
		} // end of if 2 character
//#define ccSET_ACCESS_LEVEL						0X7001

///////////////////////////////////////////////////////////////////////////////
//unsigned short Key;
// Test
/*	if (strcmpi(ID, "key") == 0) {
		SecurityChallenge=0x12345678;
		RequestedAccess=NumValue1;
		Rx1Sync=NumValue2;
		Key=OldGetSecurityKey();
		sprintf("Key=0x04x",iKey);
		ShowResponse(RespStr);
		goto CmdEnd;
		}
*/	
// Access - other commands

	if (strcmpi(ID, "access") == 0) {
		SendCommandWait(ccGET_ACCESS_LEVEL);
		goto CmdEnd;
		}

	if (strcmpi(ID, "fact") == 0) {
		bool OnLineSave;
		OnLineSave=OnLine;
		OnLine=false;
		Sleep(250);
		SendCommandWait(ccGET_SECURITY_CHALLENGE,Access_FACTORY);
		RequestedAccess=Access_FACTORY;
		Sleep(250);
		OnLine=OnLineSave;
		goto CmdEnd;
		}

	if (strcmpi(ID, "accdel") == 0) {
		SendCommandWait(ccGET_SECURITY_CHALLENGE_DELAY,0);
		goto CmdEnd;
		}

	if (strcmpi(ID, "ownerpw") == 0) {
		if(GoodValue1)
			SendCommandWait(ccSET_OWNER_PASSWORD,NumValue1);
		else
			ShowResponse("Missing arg: ownerpw <password>\n");
		goto CmdEnd;
		}

	if (strcmpi(ID, "beta") == 0) {
		AccessPassword=PW_BETA;
		ShowResponse("Beta password set");
		goto CmdEnd;
		}

	if (strcmpi(ID, "production") == 0) {
		//AccessPassword=PW_PRODUCTION;
		ShowResponse("Production password set(disabled)");
		goto CmdEnd;
		}

///////////////////////////////////////////////////////////////////////////////
	if (strcmpi(ID, "offline") == 0) {
		OnLine=false;
		clrscr();
		ReportHeader();
		ShowResponse("OffLine..");
		goto CmdEnd;
		}

	if (strcmpi(ID, "online") == 0) {
		OnLine=true;
		ShowResponse("OnLine..");
		goto CmdEnd;
		}

	if (strcmpi(ID, "poll") == 0) {
		if(GoodValue1) {
			PollPeriod=NumValue1;
			ShowResponse("Poll Time Set");
			}
		else ShowResponse("poll ms = ",PollPeriod);
		goto CmdEnd;
		}

	if (strcmpi(ID, "rxwait") == 0) {
		if(GoodValue1) {
			RetryWait=NumValue1;
			ShowResponse("rxWait Set");
			}
		else ShowResponse("rxwait = ", RetryWait);
		goto CmdEnd;
		}

	if (strcmpi(ID, "retry") == 0) {
		if(GoodValue1) {
			RetryCount=NumValue1;
			ShowResponse("Retry Set");
			}
		else ShowResponse("Retry = ",RetryCount);
		goto CmdEnd;
		}

	if (strcmpi(ID, "sync") == 0) {
		SyncEnable=true;
		ShowResponse("Sync Checking ON");
		goto CmdEnd;
		}

	if ((strcmpi(ID, "unsync") == 0)||(strcmpi(ID, "nosync") == 0)) {
		SyncEnable=false;
		ShowResponse("Sync Checking OFF");
		goto CmdEnd;
		}

	if (strcmpi(ID, "report") == 0) {
		ReportEnable=true;
		ShowResponse("Reporting ON");
		goto CmdEnd;
		}

	if ( (strcmpi(ID, "unreport") == 0) || (strcmpi(ID, "noreport") == 0)) {
		ReportEnable=false;
		ShowResponse("Reporting OFF");
		goto CmdEnd;
		}

	if (strcmpi(ID, "pass") == 0) { // arg1 must be 999 for this to work
			ShowResponse("Please use <af 6> access command..");
		goto CmdEnd;
		}

	if (strcmpi(ID, "unpass") == 0) {
			ShowResponse("Please use <aa 0> access command..");
		goto CmdEnd;
		}
// zzzz
//////////////////////////////////////////////////////////////////////////////
// Inverter Control
	if( (strcmpi(ID, "enable") == 0) || (strcmpi(ID, "run") == 0) ) {
		SendCommandWait(ccMAIN_ON_OFF,1);
		goto CmdEnd;
		}

	if( (strcmpi(ID, "disable") == 0)||(strcmpi(ID, "stop") == 0) ) {
		SendCommandWait(ccMAIN_ON_OFF,0);
		goto CmdEnd;
		}
// Stall Control
	if (strcmpi(ID, "stall") == 0) {
		SendCommandWait(ccSTALL_ON_OFF,~ccSTALL_ON_OFF,0);
		goto CmdEnd;
		}

	if (strcmpi(ID, "nostall") == 0) {
		if(CheckSure(" -- Are You Sure??","Disable Stall-NOT ON A TURBINE"))
			SendCommandWait(ccSTALL_ON_OFF,~ccSTALL_ON_OFF,1);
		goto CmdEnd;
		}
// Control Override
	if (strcmpi(ID, "tsr") == 0) { // Set TSR (Tip Speed Ratio)
		if(sscanf(Value1, "%f", &FValue)==1) SendCommandWait(ccSET_TSR,int(FValue*100));
		else ShowResponse("usage: tsr <val> (units are TSR decimal e.g. 3.50)");
		goto CmdEnd;
		}

	if (strcmpi(ID, "power") == 0) { // Set Inverter Power for Burnin
		if(GoodValue1) SendCommandWait(ccSET_POWER,NumValue1);
		else ShowResponse("usage: power <val> (units are Watts)");
		goto CmdEnd;
		}

	if (strcmpi(ID, "rpm") == 0) { // Set RPM for Debug
		if(GoodValue1) SendCommandWait(ccSET_RPM,NumValue1);
		else ShowResponse("usage: rpm <val>");
		goto CmdEnd;
		}

////////////////////////////////////////////////////////////////////////////////////////////////	
	if (strcmpi(ID, "hex") == 0) {
		SIP_ShowHex=true;
		goto CmdEnd;
		}
	if (strcmpi(ID, "unhex") == 0) {
		SIP_ShowHex=false;
		clrscr();
		ReportHeader();
		Inverter_Report();
		goto CmdEnd;
		}

////////////////////////////////////////////////////////////////////////////////////////////////

	if (strcmpi(ID, "flag") == 0) { // Net Trace
		SendCommandWait(ccADDRESS_FLAG_SET,NumValue1);
		goto CmdEnd;
		}

	if (strcmpi(ID, "nt") == 0) { // Net Trace
		SendCommandWait(ccNET_TRACE);
		goto CmdEnd;
		}

	if (strcmpi(ID, "np") == 0) { // Net Probe
		if(GoodValue1)
			SendCommandWait(ccNET_PROBE,NumValue1);
		else
			ShowResponse("usage: np <hops>");
		goto CmdEnd;
		}

	if (strcmpi(ID, "rss") == 0) { // Rx Signal Strength
		SendCommandWait(ccGET_RF_SIGNAL_STRENGTH);
		goto CmdEnd;
		}

	if (strcmpi(ID, "repeater") == 0) { // Repeater Enable
		if(GoodValue1)
			SendCommandWait(ccREPEATER_ENABLE,NumValue1);
		else
			ShowResponse("usage: rep [0 or 1]");
		goto CmdEnd;
		}

///////////////////////////////////////////////////////////////////////////////
	if (strcmpi(ID, "log") == 0) {   // Open Test Data log
		if(Value1 != NULL) {
			strcpy(LogFileName,ApplDir);
			strcat (LogFileName,Value1);
			OpenLogFile();
			}
		else {
			ShowResponse("-Bad Filename-");
			}
			goto CmdEnd;
			}

	if (strcmpi(ID, "logclose") == 0) {   // Close Test Data Log
		if(Logging) {
			ShowResponse("Test Log Closed - Logging Ended");
			Logging=0;
			}
		goto CmdEnd;
		}

	if (strcmpi(ID, "logperiod") == 0) {
		if(GoodValue1) 
			LogPeriod=NumValue1;
		if(LogPeriod<1)LogPeriod=1;
		ShowResponse("LogPeriod = ",LogPeriod);
		goto CmdEnd;
		}

////////////////////////////////////////////////////////////////////////////////
		if (strcmpi(ID, "quiet") == 0) {  // quiet time
			SendCommandWait(ccQUIET_ON_OFF,1);
			goto CmdEnd;
			}

		if( (strcmpi(ID, "unquiet")==0) || (strcmpi(ID, "loud")==0) ) {  // end quiet time
			SendCommandWait(ccQUIET_ON_OFF,0);
			goto CmdEnd;
			}
///////////////////////////////////////////////////////////////////////////////
		if (strcmpi(ID, "start") == 0) {
				SendCommandWait(ccRESET_GRID_TIMER);
			goto CmdEnd;
			}

///////////////////////////////////////////////////////////////////////////////
		if (strcmpi(ID, "strace") == 0) {
			TraceStartParam=0;
			if(GoodValue1) {
				SendCommandWait(ccSTART_TRACE,NumValue1);
				TraceStartParam=NumValue1;
				}
			else
				SendCommandWait(ccSTART_TRACE,0);
			goto CmdEnd;
			}

///////////////////////////////////////////////////////////////////////////////
		if (strcmpi(ID, "trace") == 0) {
FILE *F;
char Fname[200];
char HLine[200];
int j;
// Open Header File
			strcpy(HLine,"");
			strcpy(Fname,ApplDir);
			strcat(Fname,"Header.csv");
			F=fopen(Fname,"rt");
			if((F!=NULL)&&(!feof(F))) {
				fgets(HLine,190,F); // read  header line
				}
			else {
				ShowResponse("Could not open Header.csv");
				Sleep(500);
				}
			if(F!=NULL)
				fclose(F);
// Open Trace Output File - locate it in the appl dir
			sprintf(Fname,"%sTrace%u.csv",ApplDir,TraceStartParam);
			F=fopen(Fname,"wt");
			if(F==NULL) {
				ShowResponse("Could not open Trace.csv");
				goto CmdEnd;
				}
// Copy Header to output
			if(strlen(HLine))
				fprintf(F,"%s",HLine);
				
// Get array sizes
			SendCommandWait(ccGET_TRACE,-1); // returns Nrecords and RecLen
			if((RxSync&0xc0)!=prGOOD_RESPONSE)  // access problem?
				goto CmdEnd;
			if(Rx1DataI[0]!=0xffff) {
				ShowResponse("Get Trace Len Problem..",Rx1DataI[0]);
				goto CmdEnd;
				}
			TraceRecords=Rx1DataI[1]; if(TraceRecords>256)TraceRecords=256;
			TraceLen=Rx1DataI[2]; if(TraceLen>25)TraceLen=25;
			sprintf(HLine,"%u Records X %u Long",TraceRecords,TraceLen);
			ShowResponse(HLine);
			Sleep(750);

// Get Data
			for(i=0;i<TraceRecords;i++) {
				SendCommandWait(ccGET_TRACE,i); // returns Nrecords and RecLen
				if(i!=Rx1DataI[0]) {
					ShowResponse("RecNum Mismatch: ",Rx1DataI[0]);
					goto CmdEnd;
					}
					ShowResponse("Record: ",i);
					fprintf(F,"%u",i);	
					for(j=0;j<TraceLen;j++)
						fprintf(F,",%d",(short)Rx1DataI[j+1]);	
					fprintf(F,"\n");	
				} // for i
			fclose(F);
			ShowResponse("Trace saved to Trace.csv");
			goto CmdEnd;
			}

///////////////////////////////////////////////////////////////////////////////
		if (strcmpi(ID, "cmd") == 0) {
				SendCommandWait(NumValue1,NumValue2,NumValue3);
			goto CmdEnd;
			}

///////////////////////////////////////////////////////////////////////////////
		if (strcmpi(ID, "serial") == 0) {
				unsigned long SN;
			if(GoodValue2) 
				SN=(NumValue1*10000)+NumValue2;
			else if(GoodValue1)
				SN=(NumValue1);

			if(SN>16777215L) {
				ShowResponse("Max SN = 1677-7215");
				goto CmdEnd;
				}
			SerHi=SN>>16;
			SerLo=SN&0xFFFF;
			SendCommandWait(ccSET_SERIAL_NUMBER,SerLo,SerHi);
			goto CmdEnd;
			}

///////////////////////////////////////////////////////////////////////////////
// Setpoint Upload/Download from CSV file
		if (strcmpi(ID, "upload") == 0) {  // eeprom upload
			if(Value1 != NULL) {
				Do_Upload(Value1);
			}
			goto CmdEnd;
			}

		if (strcmpi(ID, "download") == 0) {
			if(Value1 != NULL) {
				Do_Download(Value1);
				ShowResponse(LoadResponse);
				}
			goto CmdEnd;
			}

		if (strcmpi(ID, "verify") == 0) {
			if(Value1 != NULL) {
				//Do_Verify(Value1);
				//Pause();
				}
			goto CmdEnd;
			}
// Added ResetKey command, to reset the Site Key  (JDF, 06/29/2008)
		if (strcmpi(ID, "resetkey") == 0) {
				SlaveAddress = 0xFFFFFF;	    // Like SetAddr
				TxSync = 0x0A;
				SendCommandWait(ccRESET_KEY, 0x5BFE, 0x5678, 0x1234);
			goto CmdEnd;
			}
///////////////////////////////////////////////////////////////////////////////
		if (strcmpi(ID, "port") == 0) {
			if(GoodValue1)
				  SerialOK=InitSerial(NumValue1,BaudRate);
			else
				ShowResponse("Port = ",SerialPortNum);
			EndCommand=true;
			goto CmdEnd;
			}
///////////////////////////////////////////////////////////////////////////////
		if (strcmpi(ID, "baud") == 0) {
			if(GoodValue1) {
				SerialOK=InitSerial(SerialPortNum,NumValue1); // Global BaudRate is set by routine
				}
			else
				ShowResponse("Baud = ",BaudRate);
			EndCommand=true;
			goto CmdEnd;
			}

///////////////////////////////////////////////////////////////////////////////
		if (strcmpi(ID, "ibaud") == 0) {
			if( (GoodValue1) &&
				( (NumValue1>0)&& (NumValue1<7)) ) {
					SendCommandWait(ccSET_BAUD,7-NumValue1);				}
			else
				ShowResponse("Usage: ibaud <n> 1=2k4,2=4k8,3=9k6,4=19k2,5=38k4,6=76k8 (Set Inverter Baudrate)");
			goto CmdEnd;
			}

///////////////////////////////////////////////////////////////////////////////
// Memory & CS Read Functions
		if (strcmpi(ID, "mem") == 0) {   // Get Mem Value(s)
		if(GoodValue2)SendCommandWait(ccMEMORY_READ_STRUCT,NumValue1,NumValue2);	
		else ShowResponse("Usage: mem <addr><len>");
		goto CmdEnd;
		}

		if (strcmpi(ID, "cs") == 0) {   // Get CS Value
		strcpy(CSResponse,"");
		if(GoodValue2)
			SendCommandWait(ccGET_CS_INT,NumValue1,NumValue2);
		else if(GoodValue1)
			SendCommandWait(ccGET_CS_INT,NumValue1,1);
		else
			ShowResponse("Usage: cs <addr> [n]");
		goto CmdEnd;
		}

		if (strcmpi(ID, "op") == 0) {   // Get CS Value
		strcpy(CSResponse,"");
		if(GoodValue2)
			SendCommandWait(ccGET_OP_INT,NumValue1,NumValue2);
		else if(GoodValue1)
			SendCommandWait(ccGET_OP_INT,NumValue1,1);
		else
			ShowResponse("Usage: op <addr> [n]");
		goto CmdEnd;
		}

		if (strcmpi(ID, "slop") == 0) {   // Get CS Value
		strcpy(CSResponse,"");
		if(GoodValue2)
			SendCommandWait(ccGET_SLOP_INT,NumValue1,NumValue2);
		else if(GoodValue1)
			SendCommandWait(ccGET_SLOP_INT,NumValue1,1);
		else
			ShowResponse("Usage: slop <addr> [n]");
		goto CmdEnd;
		}
///////////////////
		if (strcmpi(ID, "csn") == 0) {   // Get CS Value
		strcpy(CSResponse,"");
			if(Value1!=NULL) {
				NumValue1=CSNumFromName(Value1);
				if(NumValue1==-1) {
					ShowResponse(CSResponse); // a global
					goto CmdEnd;
					}
				}
			else {
				ShowResponse("Usage: csn <name> [n]");
				goto CmdEnd;
				}
		if(GoodValue2)
			SendCommandWait(ccGET_CS_INT,NumValue1,NumValue2);
		else
			SendCommandWait(ccGET_CS_INT,NumValue1,1);
		goto CmdEnd;
		}

		if (strcmpi(ID, "csl") == 0) {   // Get CS Value
		strcpy(CSResponse,"");
		if(GoodValue1)SendCommandWait(ccGET_CS_LONG,NumValue1);
		else ShowResponse("Usage: csl <addr>");
		goto CmdEnd;
		}

		if (strcmpi(ID, "slopl") == 0) {   // Get CS Value
		strcpy(CSResponse,"");
		if(GoodValue1)SendCommandWait(ccGET_SLOP_LONG,NumValue1);
		else ShowResponse("Usage: csl <addr>");
		goto CmdEnd;
		}

		if (strcmpi(ID, "cslen") == 0) {   // Get Mem Value(s)
		SendCommandWait(ccGET_CS_LEN);
		goto CmdEnd;
		}
 
		if (strcmpi(ID, "oplen") == 0) {   // Get Mem Value(s)
		SendCommandWait(ccGET_OP_LEN);
		goto CmdEnd;
		}
 
		if (strcmpi(ID, "sloplen") == 0) {   // Get Mem Value(s)
		SendCommandWait(ccGET_SLOP_LEN);
		goto CmdEnd;
		}
 
		if (strcmpi(ID, "csc") == 0) {   // Get Mem Value from name - continuous display
		strcpy(CSResponse,"");
				if(NumValue2>10)
					NumValue2=10;
				while (NoCharHit()) {
					if(GoodValue2)
						SendCommandWait(ccGET_CS_INT,NumValue1,NumValue2);
					else if(GoodValue1)
						SendCommandWait(ccGET_CS_INT,NumValue1,1);
				  Sleep(PollPeriod);
				  }
				Reporting=false;
				EndCommand=true;
		goto CmdEnd;
		}
 ///////////////////////////////////////////////////////////////////////////////
// Inverter Address & Device Type
		if (strcmpi(ID, "addr") == 0) {   // set inverter address
			if(GoodValue1) {
				SlaveAddress=NumValue1; // xxx need to cope with Long here
				}
			else ShowResponse("Slave Address = ",SlaveAddress);
			goto CmdEnd;
			}

		if (strcmpi(ID, "dt") == 0) {   // set inverter DeviceType
			if(GoodValue1) {
				DeviceType=NumValue1;
				}
			else ShowResponse("DeviceType = ",DeviceType);
			goto CmdEnd;
			}

		if (strcmpi(ID, "srt") == 0) {   // Set Remote TimeOut
			if(GoodValue1)
				SendCommandWait(ccSET_REMOTE_TIMEOUT);
			else ShowResponse("usage: srt n");
			goto CmdEnd;
			}

		if (strcmpi(ID, "grt") == 0) {   // Set Remote TimeOut
				SendCommandWait(ccGET_REMOTE_TIMEOUT);
			goto CmdEnd;
			}

		if (strcmpi(ID, "cal") == 0) {  // Calibration Routine
		// Syntax cal Vina 120.5 where Vina is the SP to be cal-ed, and 1205 is the observed reading.
			clrscr();
			Reporting=false;
			SPReporting=false;
			if(Value1 == NULL) {
				 CalibHelp();
				 WaitKey(true); // Wait for Key, swallow char
				 EndCommand=true;
				 goto CmdEnd;
				}

			if(Value2 != NULL)
				Calibrate(Value1,Value2);
			else
				ShowResponse("usage: cal <id> <value>");
			WaitKey(true); // Wait for Key
			EndCommand=true;
			goto CmdEnd;
			}
////////////////////////////////////////////////////////////////////////////////
		if (strcmpi(ID, "ck") == 0) {  // Calibration Check Routine
		// Syntax ck Vin 120.5 where Vina is the SP to be cal-ed, and 1205 is the observed reading.
			clrscr();
			SPReporting=false;
			if(Value1 == NULL) {
				 CalibHelp();
				 WaitKey(true); // Wait for Key
				 EndCommand=true;
				 goto CmdEnd;
				}
			
			if(Value2 != NULL )
						CalCheck(Value1,Value2);
					else ShowResponse("usage: ck <id> <value>");
			WaitKey(true); // Wait for Key
			EndCommand=true;
			goto CmdEnd;
			}


////////////////////////////////////////////////////////////////////////////////
		if( (strcmpi(ID, "clr") == 0) // clear screen
			 || (strcmpi(ID, "screen") == 0)
			 || (strcmpi(ID, "scr") == 0)
			 || (strcmpi(ID, "disp") == 0)
			 || (strcmpi(ID, "show") == 0) ) {
			clrscr();
			ReportHeader();
			Inverter_Report();
			goto CmdEnd;
			}

		if (strcmpi(ID, "spcrc") == 0) {	// test command
			SendCommandWait(ccCALC_SETPOINT_CRC);
			goto CmdEnd;
			} 

///////////////////////////////////////////////////////////////////////////////
// Events
		if (strcmpi(ID, "ge") == 0) {	// Get event ###
			SendCommandWait(ccGET_EVENT_LOG_RECORD_N,NumValue1);
			goto CmdEnd;
			}


///////////////////////////////////////////////////////////////////////////////
// Make Events
		if (strcmpi(ID, "me") == 0) {	// Get event ###
			SendCommandWait(ccMAKE_TEST_EVENT,NumValue1);
			goto CmdEnd;
			}

////////////////////////////////////////////////////////////////////////////////
		if (strcmpi(ID, "de") == 0) {	// Dump Event Log to File
				clrscr();
				mprintf("\r\nDUMP EVENTS");
				Reporting=false;
// get pointers
				if(!SendCommandWait(ccGET_EVENT_LOG_POINTERS)) {
					ShowResponse("==Timeout on get event pointers==");
					goto CmdEnd;
					}
				NEvents=Rx1DataI[0];
				LastEvent=Rx1DataI[1];
				EventBufLen=Rx1DataI[5];
				sprintf(RespStr,"Events=%u Lastevent=%u BufLen=%u",NEvents,LastEvent,EventBufLen);
				mprintf(RespStr);
// work out limits
		if(GoodValue2) { // we have two params
			Estart=NumValue1;
			Estop=NumValue2;
			}
		else { // dump last 100
			Estart=LastEvent-100;
			if(Estart<1)Estart=1;
			Estop=LastEvent;
			}
		sprintf(RespStr,"Dumping from %u to %u\r\n",Estart,Estop);
		mprintf(RespStr);
/// dump to file zzz
//		DumpEvents(Estart,Estop,NEvents);
		EndCommand=true;
		goto CmdEnd;
		}
////////////////////////////////////////////////////////////////////////////////
		if (strcmpi(ID, "clearevent") == 0) {	// clear evt ptrs - needs PW=SWWP
			if(strcmpi(Value1,"SWWP")==0) {
				SendCommandWait(ccSET_EVENT_POINTERS,0,~0);
				}
			else
				ShowResponse("-BAD PASSWORD-");
			goto CmdEnd;
			}

/*			if (strcmpi(ID, "hw") == 0) {	// get hardware regs
				clrscr();
				while (!kbhit()) {
					TxLoadMasterHeader(ccGET_HARDWARE_REGS);
					TxSend();
					delay(150);
					Hardware_Report();
				  }
				getch();
				Reporting=false; // tell the report to redraw it's header
			goto CmdEnd;
			}
*/
///////////////////////////////////////////////////////////////////////////////
// Get Status (used when OffLine)
		if (strcmpi(ID, "status") == 0) {	// Get event ###
			SendCommandWait(ccGET_MAIN_STATUS);
			goto CmdEnd;
			}

		///////////////////////////////////////////////////////////////////////////////
// Get Status (used when OffLine)
		if (strcmpi(ID, "save15") == 0) {	// Get event ###
			SendCommandWait(ccSAVE_15MIN_DATA);
			goto CmdEnd;
			}

///////////////////////////////////////////////////////////////////////////////
// Setpoint Stuff
		if( (strcmpi(ID, "permanent") == 0)||(strcmpi(ID, "perm") == 0))  {	// copy ram setpoints to flash
				if(CheckSure(" -- Are You Sure??","Permanent SP"))
					SendCommandWait(ccWRITE_SETPOINTS_TO_NVM,~ccWRITE_SETPOINTS_TO_NVM);
				goto CmdEnd;
				}

		if ((strcmpi(ID, "nvmread") == 0)||(strcmpi(ID, "spload") == 0)) {	// load ram setpoints from flash
				if(CheckSure(" -- Are You Sure??","Re-Read SPs from Flash"))
					SendCommandWait(ccREAD_SETPOINTS_FROM_NVM,~ccREAD_SETPOINTS_FROM_NVM);
				goto CmdEnd;
				}

		if ((strcmpi(ID, "nvmdef") == 0)||(strcmpi(ID, "spdef") == 0)) {	// load ram setpoints from flash
				if(CheckSure(" -- Are You Sure??","Load Default Setpoints"))
					SendCommandWait(ccWRITE_DEFAULT_SETPOINTS,~ccWRITE_DEFAULT_SETPOINTS);
				goto CmdEnd;
				}

			if (strcmpi(ID, "tflash") == 0) {	// load ram setpoints from flash
				RetryWaitSave=RetryWait;
				RetryWait=1000;
				ShowResponse("Wait..");
				SendCommandWait(ccTEST_FLASH);
				RetryWait=RetryWaitSave;
				goto CmdEnd;
				}
////////////////////////////////////////////////////////////////////////////////
		if (strcmpi(ID, "stime") == 0) {	// Set Inverter to computer Time or params
			if(LoadedTime==0) // not set by a prev cmd
				LoadedTime=ComputerTime; // init it to computer time
			if(Value2!=NULL)  // we have both date and time
				ComputerTime=DecodeDate(Value1)+DecodeTime(Value2); // date must be first
			else if(Value1!=NULL) { // we have date OR time
				TimeToStruct(LoadedTime,&LastDT);
				
				if(strchr(Value1,'-')!=NULL) {// Date - leave time alone
					LoadedTime=DecodeDate(Value1);
					TimeToStruct(LoadedTime,&dt);
					dt.hour=LastDT.hour;
					dt.min=LastDT.min;
					dt.sec=LastDT.sec;
					LoadedTime=StructToTime(&dt);
					}
				else if(strchr(Value1,':')!=NULL) {// Time - leave Date alone
					LoadedTime=DecodeTime(Value1);
					TimeToStruct(LoadedTime,&dt);
					dt.year=LastDT.year;
					dt.mon=LastDT.mon;
					dt.day=LastDT.day;
					LoadedTime=StructToTime(&dt);
					}
				else goto STimeErr; // does not contain - or :
				} // end GoodValue1
			else LoadedTime=ComputerTime;
			if(DayTimeDecodeError) {
STimeErr:		ShowResponse("usage: stime [m-d-y] [h:m:s]");
				goto CmdEnd;
				}
			else {
 				SendCommandWaitLP(ccSET_DATE_TIME,LoadedTime);
				}
			goto CmdEnd;
			}

////////////////////////////////////////////////////////////////////////////////
		if (strcmpi(ID, "gtime") == 0) {	// Get Inverter Time
				SendCommandWait(ccGET_DATE_TIME);
			goto CmdEnd;
			}

///////////////////////////////////////////////////////////////////////////////
		if (strcmpi(ID, "pcv") == 0) {	// power curve
//				Reporting=false;
				clrscr();
				SendCommandWait(ccGET_POWER_CURVE);
				WaitKey(true); // Wait for Key
				clrscr();
				EndCommand=true;
				}

		////////////////////////////////////////////////////////////////////////////////
		if (strcmpi(ID, "clearpc") == 0) {	// clear power curve
				if(CheckSure(" -- Are You Sure??","Clear Power Curve"))
					SendCommandWait(ccCLEAR_POWER_CURVE);
			goto CmdEnd;
			}

////////////////////////////////////////////////////////////////////////////////
		if (strcmpi(ID, "clearkwh") == 0) {	// clear kWh
				if(CheckSure(" -- Are You Sure??","Clear Non-Volatile kWh Count???"))
					SendCommandWait(ccCLEAR_KWH);
			goto CmdEnd;
			}

////////////////////////////////////////////////////////////////////////////////
		if (strcmpi(ID, "help") == 0) {	// Get Inverter Time
				ShowHelp();
			goto CmdEnd;
			}

///////////////////////////////////////////////////////////////////////////////
// Setpoint Stuff
		if( (strcmpi(ID, "exit") == 0)||(strcmpi(ID, "quit") == 0)
			|| (strcmpi(ID, "bye") == 0)|| (strcmpi(ID, "q") == 0))  {	// exit program
			ExitRoutine();
			}
//////////////////////////////////////////////////////////////////////////////
// Single Letter Commands
		if((strlen(ID)==1)||(ID[1]==' '))
		  switch(ID[0]) {

///////////////////////////////////////////////////////////////////////////////
			case '?':
			ShowHelp();
			goto CmdEnd;

///////////////////////////////////////////////////////////////////////////////
			case 'Z': // Repeat Prev Command
				strcpy(CMDLine,PrevCmdStr);
				goto DoItAgain;

///////////////////////////////////////////////////////////////////////////////
			case 'c':         // Comm Test
				clrscr();
				Reporting=false;
				Index=0;
				while (NoCharHit()) {
				  ShowResponse("CommTest..",Index);
 				  SendCommandWait(ccGET_SETPOINT_VALUE,Index);
// Wait for Response
				  Index++;
				  }
				EndCommand=true;
			goto CmdEnd;
///////////////////////////////////////////////////////////////////////////////
			case 'd':         // Day Data dddd
				//Reporting=false;
				clrscr();
				SendCommandWaitLP(ccGET_DAY_DATA,(ComputerTime)-NumValue1);
				WaitKey(true); // Wait for Key
				clrscr();
				EndCommand=true;
			goto CmdEnd;
///////////////////////////////////////////////////////////////////////////////
			case 'e':         // Error Code Dump
//				Reporting=false;
				CheckKeyboard=false;
				clrscr();
				Index=0;
				while (NoCharHit()) {
				  ShowResponse("Event..",Index);
				  SendCommandWait(ccGET_N_EVENT_LOG_RECORDS,4,4*Index);
				  Sleep(100);
// Wait for Response
				  Index++;
				  if(Index>4)
					  Index=0;
				  Sleep(PollPeriod);
				  }
				Reporting=false;
				EndCommand=true;
			goto CmdEnd;
///////////////////////////////////////////////////////////////////////////////
			case 'E':         // Event pointers
				SendCommandWait(ccGET_EVENT_LOG_POINTERS);
			goto CmdEnd;
///////////////////////////////////////////////////////////////////////////////
			case 'i':
			case 'I':
			if ((ID[1] == 'E') || (ID[1] == 'e'))
				SendCommandWait(ccMAIN_ON_OFF,1);
			else 
				SendCommandWait(ccMAIN_ON_OFF,0);
			goto CmdEnd;

///////////////////////////////////////////////////////////////////////////////
			case 'l':         // Datalog
				//Reporting=false;
				clrscr();
				SendCommandWaitLP(ccGET_DATA_LOG_RECORD_N,NumValue1); // (ComputerTime-arg1?)
				WaitKey(true); // Wait for Key
				clrscr();
				EndCommand=true;
			goto CmdEnd;
///////////////////////////////////////////////////////////////////////////////
			case 'L':         // Datalog Pointers
				clrscr();
				SendCommandWait(ccGET_DATA_LOG_POINTERS);
				WaitKey(true); // Wait for Key
				clrscr();
				EndCommand=true;
			goto CmdEnd;

///////////////////////////////////////////////////////////////////////////////
			case 'n':              // Get comm report
			 	SendCommandWait(ccGET_COMM_ERROR_COUNTERS);
			goto CmdEnd;
///////////////////////////////////////////////////////////////////////////////
	case 's':         // Status
	case 'S':         // Status
		SendCommandWait(ccGET_MAIN_STATUS);
	goto CmdEnd;
///////////////////////////////////////////////////////////////////////////////
	case 't':         // Timer reports
	goto CmdEnd;
///////////////////////////////////////////////////////////////////////////////
	case 'v':
	case 'V':         //  version info
		sprintf(CBuffer,"Version: iComm: %s, SkyStream: %u.%5.3f",
				CAL_VERSION,OP.SoftwareRev/1000,0.01*(OP.SoftwareRev%1000));
		ShowResponse(CBuffer);

	goto CmdEnd;

///////////////////////////////////////////////////////////////////////////////
	case 'x':			// Exit - does not happen here
	case 'X':			//      - done at the char process level
	goto CmdEnd;

	///////////////////////////////////////////////////////////////////////////////
	case 'y':         // manual inverter amp set
	goto CmdEnd;

///////////////////////////////////////////////////////////////////////////////
	default:
	break;
	}; // end of switch on first letter of command

// Unknown Command
	strcpy(CBuffer,"Unimplemented Command: ");
	strcat(CBuffer,IDString);
	ShowResponse(CBuffer);
// Save This command to PreviousCommandString
CmdEnd:
	if (strcmpi(ID, "Z") != 0) // Not "A"
			strcpy(PrevCmdStr,CMDLine);
// Header Redraw
	if(EndCommand) {
		EndCommand=false;
		Reporting=true;
		SPReporting=true;
		CheckKeyboard=true;
		clrscr();
		ReportHeader();
	}
	ClearCommand();
}

///////////////////////////////////////////////////////////////////////////////
void WaitKey(bool ClearChar) { // bool Clear Char

#pragma message WaitKey will always return... dcm
#if 0
	while(!kbhit());
	if(ClearChar)
		getch();
#endif
}

///////////////////////////////////////////////////////////////////////////////
bool NoCharHit(void) {
#pragma message NoCharHit will always return... dcm
#if 0
	if(kbhit()) {
		getch();
		return(false);
		}
	return(true);
#endif
	return true;
}

///////////////////////////////////////////////////////////////////////////////
void ExitRoutine(void) {
	closeserial();
	_fcloseall();
	exit(0);
}

///////////////////////////////////////////////////////////////////////////////
void ShowHelp(void) {
	Reporting=false;
	clrscr();
//////////////////
	textcolor(YELLOW);
	textbackground(GREEN);
	mprintf("iComm HELP .. Page 1.. Hit Any Key..\n");
	textbackground(BLUE);
	mprintf("clr,screen,scr,disp	Clear screen\n");
	mprintf("addr n or nnnn-nnnn	Set slave address\n");
	mprintf("baud n			Set local Baud\n");
	mprintf("ibaud n			Set inverter Baud\n");
	mprintf("port n			Set local Serial Port\n");
	mprintf("disable,id,stop		Disable Turbine\n");
	mprintf("enable,ie,run		Enable Turbine\n");		
	mprintf("pass <PW>		Setpoint Write Enable\n");
	mprintf("unpass			Remove Setpoint Write Enable\n");
	mprintf("quiet			Quiet mode (Power limits to SP58)\n");
	mprintf("unquiet,loud		End quiet mode\n");
	mprintf("ge	n		Get event N\n");
	mprintf("me n			Make N events\n");
	mprintf("spcrc			Calc & Set SP CRC\n");
	mprintf("permanent,perm,nvmwrite	Write ram setpoints to flash\n");
	mprintf("nvmread			Load ram setpoints from flash\n");
	mprintf("nvmdef			Load ram setpoints from Pgm Mem & write flash\n");
	mprintf("tflash			Test flash memory\n");
	mprintf("nt			Net Trace\n");
	mprintf("np	n		Net Proble to Hop N\n");
	mprintf("rss			Get Received Signal Strength\n");
	mprintf("repeater		Enable Repeater = 1=on, 0=off\n");

//////////////////
	WaitKey(true); // Wait for Key
	clrscr();
//////////////////
	textcolor(YELLOW);
	textbackground(GREEN);
	mprintf("iComm HELP .. Page 2.. Hit Any Key..\n");
	textbackground(BLUE);
	mprintf("stime			Set Inverter to Computer Time\n");
	mprintf("stime [m-d-y][h:m:s]	Set Inverter to Arg Time or Date\n");
	mprintf("gtime			Get Inverter Time\n");
	mprintf("quit,exit		Exit program\n");
	mprintf("help, ?			Show (this) help\n");
	mprintf("pcv			Show Power Curve\n");
	mprintf("clearpower		Clear Power Curve\n");
	mprintf("clearkwh		Clear kWh\n");
	mprintf("clearevent		Clear events - needs factory access\n");
	mprintf("online/offline		enable/disable status poll\n");
	mprintf("poll n			Set status polling to n ms\n");
	mprintf("rwait n			Delay after comm timeout/default=100\n");
	mprintf("hex/unhex		turn on/off SIP hex display\n");
	mprintf("sync/unsync		turn on/off Sync (Packet ID) checking\n");
	mprintf("report/noreport		Show/hide packet reports\n");
	mprintf("cmd	c a1 a2		Send Generic Command\n");
	mprintf("retry n			Set Retries to N\n");
	mprintf("rxwait n		Set Rx Timeout to N ms (default 500)\n");
	mprintf("serial HHHH LLLL	Set Serial Number to HHHH-LLLL\n");
	mprintf("ownerpw n		Set Owner Password to n\n");
	mprintf("upload	fname		SP Upload to file\n");
	mprintf("download fname		SP Download to file\n");
	mprintf("strace [n]		Start Trace at Angle n (default zero)\n");
	mprintf("trace		Download Trace Buffer. Prepends Header.csv\n");


//////////////////
	WaitKey(true); // Wait for Key
	clrscr();
//////////////////
	textcolor(YELLOW);
	textbackground(GREEN);
	mprintf("iComm HELP .. Page 3.. Hit Any Key..\n");
	textbackground(BLUE);
	mprintf("accdel n		Get Access Challenge with Delay (level n)\n");
	mprintf("log fn		Open OP Data log file fn (OPdata is recorded)\n");
	mprintf("logclose		close data log\n");
	mprintf("logperiod n		Set OP logperiod to n seconds\n");
	mprintf("rpm n		Force RPM to n\n");
	mprintf("power n		Force output power to n Watts\n");
	mprintf("tsr n		Force TSR to n/100\n");
	mprintf("nostall		Disable Stall Control (resets on power-up)\n");
	mprintf("stall		Enable Stall Control\n");
	mprintf("grt			Get Remote Timeout\n");
	mprintf("srt	n		Set Remote Timeout\n");
	mprintf("cs	n m		Show CS[n]..n+m\n");
	mprintf("csl	n m		Show CS[n]..n+m - long\n");
	mprintf("csn	name m		Show CS values given name\n");
	mprintf("csc	n m		Show CS[n]..n+m, continuous\n");
	mprintf("cslen		Show length of CS\n");
	mprintf("cal			Calibration Routine\n");
	mprintf("ck			Calibration Check Routine\n");
	
//////////////////
	WaitKey(true); // Wait for Key
	clrscr();
//////////////////
	textbackground(GREEN);
	mprintf("iComm HELP .. Page 4.. Hit Any Key..\n");
	mprintf("Single Letter Commands\n");
	textbackground(BLUE);
	mprintf("?			Show Help\n");
	mprintf("Z			Repeat Previous Command\n");
	mprintf("d [n]			Show DayData [days prior]\n");
	mprintf("e			Show Events\n");
	mprintf("E			Show Event Pointers\n");
	mprintf("gx A			Get SP Value at Address A, Tabx=OITGCFPSXM\n");
	mprintf("px A V			Put SP Value V to Address A, Tabx=OITGCFPSXM\n");
	mprintf("sx			Show table x on screen, Tabx=OITGCFPSXM\n");
	mprintf("ax n			Set Access Level to one of x=AOITGCF, n=password\n");
	mprintf("fact			same as ax 6\n");
	mprintf("Access Levels: Anyone,Owner,Installer,Tech,Grid,Calib,Fact\n");
	mprintf("Setpoint Tables: Owner-Fact + Power,Scale,Xoffset,MaxTSR\n");
	mprintf("\n");
	mprintf("c			Comm Test (Get SP with A incrementing)\n");
	mprintf("n			Show Comm Counters\n");
	mprintf("q<enter>		Quit Program\n");
//////////////////
	WaitKey(true); // Wait for Key
	clrscr();
//////////////////
	textbackground(GREEN);
	mprintf("iComm HELP .. Page 5\n");
	textbackground(BLUE);
	mprintf("Still TBDone..\n\n");
	mprintf("loghex f/hexclose	Open SIP Hex Data log file f/close log\n");
	mprintf("listen/unlisten		Stop status poll, show master and slave hex\n");
	mprintf("listenaddr a		Filter listen to address a/noparam=all\n");
	mprintf("listentype t		Filter listen to type t/noparam=all\n");
	mprintf("verify				SP Verify against file\n");
	mprintf("de	N M		Dump Event Log to File\n");
//////////////////
	WaitKey(true); // Wait for Key - leave char
	EndCommand=true;
	ReportHeader();

}
/* To Do
- check dataloging and day data
- datalog to files - find first, index (first, last) in file, dir=SkyStream/, file per day, / non-contig files - start search
 search-report. CRC on record! Check record command.
- DayData - check record command, CRC on data
*/

///////////////////////////////////////////////////////////////////////////////
void SetpointLoad(void) {
//SendCommandWaitLP(ccSET_DATE_TIME,ComputerTime);
#define DELAY_TIME 1000
clrscr();
textcolor(YELLOW); textbackground(GREEN);
gotoxy(1,1); mprintf("***Default Setpoint Load***");
textcolor(YELLOW); textbackground(BLUE);
gotoxy(1,6); mprintf("1 - Setting Factory Access");
SendCommandWait(ccSET_SETPOINT_VALUE,999,1); Sleep(DELAY_TIME);
gotoxy(1,8); mprintf("2 - Loading Default Setpoints");
SendCommandWait(ccWRITE_DEFAULT_SETPOINTS,~ccWRITE_DEFAULT_SETPOINTS); Sleep(DELAY_TIME);

gotoxy(1,10); mprintf("3 - Cals");
SendCommandWait(ccSET_SETPOINT_VALUE,6,4820); Sleep(DELAY_TIME);
SendCommandWait(ccSET_SETPOINT_VALUE,7,3675); Sleep(DELAY_TIME);

gotoxy(1,12); mprintf("4 - Setting Setpoint CRC");
SendCommandWait(ccCALC_SETPOINT_CRC); Sleep(DELAY_TIME);

gotoxy(1,14); mprintf("5 - Saving Setpoints");
SendCommandWait(ccWRITE_SETPOINTS_TO_NVM,~ccWRITE_SETPOINTS_TO_NVM); Sleep(DELAY_TIME);

gotoxy(1,16); mprintf("7 - Loading SP 9 = 0x13f (Temporary)");
SendCommandWait(ccSET_SETPOINT_VALUE,9,0x13f); Sleep(DELAY_TIME);
SendCommandWait(ccCALC_SETPOINT_CRC); Sleep(DELAY_TIME);

gotoxy(1,18); mprintf("7 - Test FLASH Memory");
RetryWaitSave=RetryWait; RetryWait=1000;
SendCommandWait(ccTEST_FLASH); Sleep(2*DELAY_TIME);
RetryWait=RetryWaitSave;
ShowResponse("\nDone - Hit Any Char to continue");
while (NoCharHit());
}

const char AccessCode[] = "AOITGCF";
const char SPCode[] = "OITGCFPSXM";
///////////////////////////////////////////////////////////////////////////////
unsigned char SPCodeLetter(unsigned int Table) {
// These correspond to: 
//   Owner, Installer, Tech, Grid, Calib, Factory / Power, Scale, XShift, Max

	return SPCode[Table];
}

///////////////////////////////////////////////////////////////////////////////
int GetTableNumber(char c) {
unsigned int i;
	for(i=0;i<10;i++) {
		if(c==SPCode[i])
			return i;
		}
	return -1;
}

///////////////////////////////////////////////////////////////////////////////
int GetLevelNumber(char c) {
unsigned int i;
	for(i=0;i<10;i++) {
		if(c==AccessCode[i])
			return i;
		}
	return -1;
}

///////////////////////////////////////////////////////////////////////////////
void Do_Download(char* Fname) {
FILE *F;
unsigned int Table,i,NTables,TableLen;
unsigned short Val;
char Resp[100];
// Get Table Count
	SendCommandWait(ccGET_SETPOINT_INFO);
	NTables=RxGetInt();
	if(NTables>10) {
		sprintf(LoadResponse,"Could not read Table Count",NTables);
		return;
		}
// Open Output File
	strcpy(DLFile,ApplDir);
	strcat(DLFile,Fname);

	F=fopen(DLFile,"wt");
	if(F==NULL) {
		sprintf(LoadResponse,"-File %s could not be opened",Fname);
		return;
		}
// Header
	fprintf(F,";Setpoint File Downloaded from Inverter SN %04u-%04u on %s",
		RxAddress/10000L,RxAddress%10000L,DayTimeString(ComputerTime));

	for(Table=0;Table<NTables;Table++) {
		SendCommandWait(ccGET_SETPOINT_TABLE,Table); // returns table#, len & array
		i=RxGetInt(); // Discard first param = Table Number
		TableLen=RxGetInt();
		if(TableLen>100)TableLen=100; // Protection
		fprintf(F,"\n%c,%u,",SPCodeLetter(Table),TableLen);
		for(i=0;i<TableLen;i++) {
			Val=(unsigned short)RxGetInt();
			fprintf(F,"%u,",Val);
			}
		Sleep(200);
		sprintf(Resp,"Downloading Table %c",SPCode[Table]);
		ShowResponse(Resp);
		}
	fprintf(F,"\n;-End of Downloaded File-");
	fclose(F);
	sprintf(LoadResponse,"%u Setpoint Tables written to file %s",NTables,DLFile);
	Sleep(300); // time to digest
}

///////////////////////////////////////////////////////////////////////////////
void Do_Upload(char* Fname) {
FILE *F;
char Line[1000],*cptr;
char Resp[100];
//unsigned int SPData[100];
unsigned int TableLen,SPVal;
int Table;
// Open Input File
	strcpy(DLFile,ApplDir);
	strcat(DLFile,Fname);

	F=fopen(DLFile,"rt");
	if(F==NULL) {
		mprintf("SP File %s could not be opened",Fname);
		return;
		}
// Read File
	while(!feof(F)) {
		BadAccessFlag=false;
		fgets(Line,900,F); // read line
		if(Line[0]==';') // comment
			continue;
// Get Table ID
		cptr=strtok(Line,",");
		Table=GetTableNumber(*cptr);
		if(Table==-1) {
			mprintf("\nUnknown Table ID: %c",cptr);
			continue;
			}
		TxLoadMasterHeader(ccSET_SETPOINT_TABLE);
		TxLoadInt(Table);
// Get Table Len and send it - can send part of a table if desired
		cptr=strtok(NULL,",");
		TableLen=atoi(cptr);
		TxLoadInt(TableLen);
// Get Data
		while( ((cptr=strtok(NULL,",")) != NULL) && (*cptr!='\n') ) { // not end of line or \n
			SPVal=atoi(cptr);
			TxLoadInt(SPVal);
			} 
// Send
		SIPTransmit();

		Sleep(300); // time to digest
		SIP_Receive(RetryWait);
// Check for access error
		if(BadAccessFlag)
			break;

		sprintf(Resp,"Table %s Uploaded",TableString(Table));
		ShowResponse(Resp);
		} //while not end of file
	fclose(F);
	sprintf(Resp,"\nSetpoint Upload from File %s Complete",Fname);
	ShowResponse(Resp);
}

///////////////////////////////////////////////////////////////////////////////
unsigned int CommaCount(char* Line) {
int i,Count;
Count=0;
for(i=0;i<100;i++) {
	if(Line[i]==',')
		Count++;
	if(Line[i]==0)
		break;
	}
	return Count;
}

///////////////////////////////////////////////////////////////////////////////
// Get CS number from name - parse Control.h
int CSNumFromName(char* Name) {
FILE *F;
char Line[100],*Token;
char TargetLine[100];
char Fname[200];
unsigned int Occurences, Address, Commas;
	strupr(Name);
// Open Input File - locate it in the appl dir
	strcpy(Fname,ApplDir);
	strcat(Fname,"Control.h");
	F=fopen(Fname,"rt");
	if(F==NULL) {
		strcpy(CSResponse,"CS File Control.h not found..");
		return -1;
		}
// First time thru file - find the name
	// Read File
	Occurences=0;
	Address=0;
	while(!feof(F)) {
		fgets(Line,900,F); // read line
		strupr(Line);
// Look for Name
		if(strstr(Line,Name)!=NULL) {
			Occurences++;
			if(Occurences==1)
				strcpy(TargetLine,Line); // save the first
			}
// Look for Storage ID
		if(Occurences==0) { // only accum up to first target 
		if(strstr(Line,"INT")!=NULL) {
			Commas=CommaCount(Line);
			Address+=Commas+1;
			}
		else if(strstr(Line,"LONG")!=NULL) {
			Commas=CommaCount(Line);
			Address+=(Commas+1)*2;
			}
		else if(strstr(Line,"STRUCT")!=NULL) {
			if(strstr(Line,"CONTROL_T")!=NULL)
				;
			else if(strstr(Line,"RELAY_T")!=NULL)
				;
			else if(strstr(Line,"DPLL_T")!=NULL)
				Address+=29;
			else if(strstr(Line,"PID_T")!=NULL)
				Address+=14;
			else {
				strcpy(CSResponse,"Unknown Struct in CS");
				return -1;
				}
			}
		} // End - Occurences=0
	} // While ! EOF
	fclose(F);
// Show Results
	if(Occurences) {
		Token=strtok(TargetLine," \t,;");
		if(strstr(Token,Name)!=NULL)  // first is a match
				goto Good;
		while(Token!=NULL) {
			Token=strtok(NULL," \t,;");
			if(strstr(Token,Name)!=NULL)
				goto Good;
			}
		}
	strcpy(CSResponse,"Name Not Found..");
	return -1; // bad
Good:
	sprintf(CSResponse,"Found %u: %s - ",Occurences,Token);
	return Address;
}