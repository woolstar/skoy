///////////////////////////////////////////////////////////////////////////////
// SIP_Parse.cpp
///////////////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include <time.h>
#include <stdio.h>
#include "SIP.h"
#include "SIPCmds.h"
#include "SIPComm.h"
#include "OpState.h"
#include "Report.h"
#include "Event.h"
#include "DayTime.h"
#include "CMD.h"
#include "Access.h"
#include "Version.h"
#define ClearEOL
#define textcolor
#define textbackground


#include "FlashLoad.h"
extern TFlashLoad *FlashLoad;

#include "Skyload.h"


FILE *Fpc;
bool BLRunning, AppRunning;
unsigned int BLCode,Target_BL_Version,Target_HW_Type,Target_SW_Rev,Target_File_TS;
unsigned int Target_FileCRC,Target_AppPages,Target_AppCRC,BootStatus;
bool InverterRun;
char OneStr[200];
extern char RespStr[255];
unsigned int LastAccess=0;
bool BadAccessFlag=false;
extern char CSResponse[200];
extern struct opstate_t OP;

void Inverter_Report(){}
void Annunce(){}
///////////////////////////////////////////////////////////////////////////////
// Show response to for SIP receive
void ShowResponse(const char* Str) {
ClearEOL(1,24);
textcolor(YELLOW); textbackground(GREEN);
mprintf("%s",Str);
textcolor(YELLOW); textbackground(BLUE);
}

void ShowResponse(const char* Str,unsigned int Val) {
ClearEOL(1,24);
textcolor(YELLOW); textbackground(GREEN);
mprintf("%s %u",Str,Val);
textcolor(YELLOW); textbackground(BLUE);
}
#define gotoxy
///////////////////////////////////////////////////////////////////////////////
// We have a packet - Process Command
void ParseRxPacket(void) {
unsigned int i,a,d,Table,Addr,Len;
unsigned long T;
unsigned int TargetType; //,HopCount;
unsigned long TargAddr;

if((RxSync&0xc0)!=prGOOD_RESPONSE) {
  Pstats.P1ErrorCode=peAPP_ERROR;

switch(Rx1DataC[0]) {
	case (prUNKNOWN_COMMAND):
		sprintf((char*)&RespStr,"Command opcode unknown (0x%04x)",RxCommand); break;
	case (prBAD_PARAMETER):
		strcpy((char*)&RespStr,"Bad parameter value");	break;
	case (prBAD_ADDRESS):
		strcpy((char*)&RespStr,"Bad parameter address");	break;
	case (prDATA_OVERWRITTEN):
		strcpy((char*)&RespStr,"Data Overwritten"); break;
	case (prINSUFFICIENT_ACCESS):
		strcpy((char*)&RespStr,"Insufficient Access"); 
		BadAccessFlag=true; break;
	case (prBAD_PASSWORD):
		strcpy((char*)&RespStr,"Bad password - please try again.."); break;
	case (prDOWNTOWER_BUSY):
		strcpy((char*)&RespStr,"Uptower Busy"); break;
	case (prDOWNTOWER_TIMEOUT):
		strcpy((char*)&RespStr,"Uptower Timeout"); break;
	case (prDOWNTOWER_UNKNOWN_COMMAND):
		strcpy((char*)&RespStr,"Uptower Unknown Command"); break;

	case (prUPTOWER_BUSY):
		strcpy((char*)&RespStr,"Uptower Busy"); break;
	case (prUPTOWER_TIMEOUT):
		strcpy((char*)&RespStr,"Uptower Timeout"); break;
	case (prUPTOWER_UNKNOWN_COMMAND):
		strcpy((char*)&RespStr,"Uptower Unknown Command"); break;
	case (prUPTOWER_INV_CRC):
		strcpy((char*)&RespStr,"Uptower CRC From Inv"); break;
	case (prUPTOWER_INV_BAD_PACKET):
		strcpy((char*)&RespStr,"Uptower Bad Packet From Inv"); break;

	case (prREPEATER_BUSY):
		strcpy((char*)&RespStr,"Repeater Busy"); break;
	case (prREPEATER_TIMEOUT):
		strcpy((char*)&RespStr,"Repeater Timeout"); break;
	case (prREPEATER_UNKNOWN_COMMAND):
		strcpy((char*)&RespStr,"Repeater Unknown Command"); break;
	case (prBOOT_LOADER_UNKNOWN_COMMAND):
		strcpy((char*)&RespStr,"Boot Loader - Unknown Command"); break;
	default:
		sprintf((char*)&RespStr,"Unknown response code(%u) Sync=%u",Rx1DataC[0],RxSync); break;
		} // end case
ShowResponse((char*)RespStr);
SIPCommandReceived=RxCommand; // so we don't retry..
Annunce();
return;
} // end bad response

	else switch (RxCommand) { //Parse out Rx message

/*		case(ccGET_BL_STATUS):
				BLCode=RxGetInt();
				if(BLCode==0x1234) { // Boot Loader
					BLRunning = true;
					InverterRun=0;
					}
				else if(BLCode==0x4321) // Application
					BLRunning = false;
				AppRunning=!BLRunning;

				Target_BL_Version = RxGetInt();
				Target_HW_Type = RxGetInt();
				Target_SW_Rev = RxGetInt();
				Target_File_TS = RxGetLong();
				Target_FileCRC = RxGetInt();
				Target_AppPages = RxGetInt();
				Target_AppCRC = RxGetInt();
				BootStatus = RxGetInt();

				if(AppRunning && (BootStatus!=0))
					InverterRun=true;
				else
					InverterRun=false;
			break;    
*/
		case ( ccGET_MAIN_STATUS ):
			memcpy(&OP,Rx1DataI,sizeof(OP));
			if(Reporting&&ReportEnable) 
				Inverter_Report();
			// show access level
			if(OP.Access!=LastAccess) {
				ReportHeader();
				LastAccess=OP.Access;
				}
		break;

/*	case (ccTEST_FLASH):
		if(Rx1DataI[0])
			sprintf((char*)&RespStr,"Flash Test Result --Fail-- 0x%04x",Rx1DataI[0]);
		else
			sprintf((char*)&RespStr,"Flash Test Result --Pass-- 0x%04x",Rx1DataI[0]);
		ShowResponse((char*)RespStr);
	break;
*/

// Comm error counters
	case (ccGET_COMM_ERROR_COUNTERS):
		sprintf((char*)&RespStr,"Comm Stats: Rx=%5u RxErr=%5u Tx=%5u TxErr=%5u ErrCode=%5u",Rx1DataI[0],Rx1DataI[1],Rx1DataI[2],Rx1DataI[3],Rx1DataI[4]);
		ShowResponse((char*)RespStr);
	break;
///////////////////////////////////////////////////////////////////////////////
// Events
	case (ccGET_N_EVENT_LOG_RECORDS):
		if(Reporting&&ReportEnable)
			DumpEventList((unsigned short *)Rx1DataI,RxLen);
	break;

///////////////////////////////////////////////////////////////////////////////
// Timers
/*	case (ccGET_SYSTEM_TIMERS):
		StrucPtr=(unsigned char*)&Timers;
		for(i=0;i<sizeof(Timers);i++)
			*StrucPtr++=*Rx1DataI++;
		break;*/

///////////////////////////////////////////////////////////////////////////////
// Data Logs
///////////////////////////////////////////////////////////////////////////////
	case (ccGET_DATA_LOG_RECORD_N):
		sprintf((char*)&RespStr,"Rx Datalog# %u ",RxGetInt());
		if(Reporting&&ReportEnable) {
	textcolor(YELLOW); textbackground(GREEN);
	gotoxy(1,1);
	mprintf("Datalog Pointers");  
	textcolor(YELLOW); textbackground(BLUE);
	gotoxy(1,3);
	for(i=0;i<54;i++) {
		mprintf("%07u ",RxGetInt());
		if((i%10)==9)
			mprintf("\n");
		}
	}
	ShowResponse((char*)RespStr);
	break;
///////////////////////////////////////////////////////////////////////////////
	case (ccGET_DATA_LOG_POINTERS):
unsigned int DLogNumber; // Last Record Number
unsigned int DLRecords; // Size of DB
unsigned int DLPeriod; // Period
unsigned int DL_RecLen;
unsigned int DL_Header_Len;
unsigned int DL_Averages;
unsigned int DL_MinMax;
unsigned int DL_Status;
// Get Data
	DLogNumber=RxGetInt();
	DLRecords=RxGetInt();
	DLPeriod=RxGetInt();
	DL_RecLen=RxGetInt();
	DL_Header_Len=RxGetInt();
	DL_Averages=RxGetInt();
	DL_MinMax=RxGetInt();
	DL_Status=RxGetInt();
// Print Report
		if(Reporting&&ReportEnable) {
	textcolor(YELLOW); textbackground(GREEN);
	gotoxy(1,1);
	mprintf("Datalog Pointers");  
	textcolor(YELLOW); textbackground(BLUE);
	gotoxy(1,3);
	mprintf("DLogNumber:     %u\n",DLogNumber);
	mprintf("DLRecords:      %u\n",DLRecords);
	mprintf("DLPeriod:       %u\n",DLPeriod);
	mprintf("DL_RecLen:      %u\n",DL_RecLen);
	mprintf("DL_Header_Len:  %u\n",DL_Header_Len);
	mprintf("DL_Averages:    %u\n",DL_Averages);
	mprintf("DL_MinMax:      %u\n",DL_MinMax);
	mprintf("DL_Status:      %u\n",DL_Status);
	}
	break;
///////////////////////////////////////////////////////////////////////////////
	case (ccGET_DAY_DATA):
#define DL_MINMAX 9
struct tDayData {
	unsigned long TimeStamp;
	unsigned long AccWh;
	unsigned long DayWh;
	unsigned long TurbineRunSecs;
	unsigned long GridGoodSecs;
	unsigned long RPM_Sum;
	unsigned long Samples;
	unsigned int MinVal[DL_MINMAX];
	unsigned int MaxVal[DL_MINMAX];
} DD;
// DDDD Read Data
		T=RxGetLong(); // Requested Time
		DD.TimeStamp=RxGetLong();
		DD.AccWh=RxGetLong();
		DD.DayWh=RxGetLong();
		DD.TurbineRunSecs=RxGetLong();
		DD.GridGoodSecs=RxGetLong();
		DD.RPM_Sum=RxGetLong();
		DD.Samples=RxGetLong();
		for(i=0;i<DL_MINMAX;i++)
			DD.MinVal[i]=RxGetInt();
		for(i=0;i<DL_MINMAX;i++)
			DD.MaxVal[i]=RxGetInt();
// Print Report
		if(Reporting&&ReportEnable) {
	textcolor(YELLOW); textbackground(GREEN);
	gotoxy(1,1);
	mprintf("DAY DATA SUMMARY FOR %s ",(unsigned char*)DayString(DD.TimeStamp));
	mprintf("(Requested %s) ",(unsigned char*)DayString(T));
  
	textcolor(YELLOW); textbackground(BLUE);
	gotoxy(1,2);
	mprintf("Cum kWh:     %.3f",(0.001*DD.AccWh));
	gotoxy(1,3);
	mprintf("Day kWh:     %.3f",(0.001*DD.DayWh));

	gotoxy(1,4);
	mprintf("Turbine Run: %s",(unsigned char*)TimeString(DD.TurbineRunSecs));
	gotoxy(1,5);
	mprintf("Grid Good:   %s",(unsigned char*)TimeString(DD.GridGoodSecs));
	gotoxy(1,6);
	mprintf("Average RPM  %.3f",(1.0*DD.RPM_Sum/DD.Samples));
	gotoxy(1,7);
	mprintf("Samples      %.3f",(1.0*DD.Samples));
	}
	ShowResponse("Day Data Received");
	break;

	case (ccCLEAR_KWH):
		ShowResponse("kWh Cleared");
	break;

///////////////////////////////
	case (ccGET_POWER_CURVE):
unsigned int PC_RPM_Start,PC_RPM_Step,PC_Size,i,j,Mask,V,RPM,Above;
unsigned int PC_Power[100]; // xxx use new when unmanaged

	PC_RPM_Start=RxGetInt();
	PC_RPM_Step=RxGetInt();
	PC_Size=RxGetInt();
// Heading
	if(Reporting&&ReportEnable) {
		textcolor(YELLOW); textbackground(GREEN);
	gotoxy(1,1);
	mprintf("Power Curve RPM Start=%.0f Step=%.0f Count=%.0f",1.0*PC_RPM_Start,1.0*PC_RPM_Step,1.0*PC_Size);
  
	textcolor(YELLOW); textbackground(BLUE);

// Read Data
	if(PC_Size>100)
		PC_Size=100;
	for(i=0;i<PC_Size;i++)
		PC_Power[i]=(unsigned int)RxGetInt();

// Show Data - Heading
	Mask=1000;
	for(j=0;j<3;j++) {
		gotoxy(10,3+j);
		Mask/=10;
		for(i=0;i<PC_Size;i++) {
			RPM=PC_RPM_Start+(PC_RPM_Step*i);
			Above=RPM/(Mask*10);
			V=(RPM%(Mask*10))/Mask;
			if(V || Above)mprintf("%u",V);
			else mprintf(" ");
			mprintf(" ");
			} // for i
		} // for j

// Show Data - Power
	Mask=100000;
	for(j=0;j<5;j++) {
		gotoxy(10,7+j);
		Mask/=10;
		for(i=0;i<PC_Size;i++) {
			Above=PC_Power[i]/(Mask*10);
			V=(PC_Power[i]%(Mask*10))/Mask;
			if(V || Above)mprintf("%u",V);
			else mprintf(" ");
			mprintf(" ");
			} // for i
		} // for j

	gotoxy(1,4); mprintf("RPM");
	gotoxy(1,10); mprintf("POWER");
	} // end if
// Save to File
	Fpc = fopen("PCurve.csv", "w");
	if (Fpc == NULL) {
		ShowResponse("Could not open PCurve file for writing");
		return;
		}
		fprintf(Fpc,"RPM,Power\n");
		for(i=0;i<PC_Size;i++) {
			RPM=PC_RPM_Start+(PC_RPM_Step*i);
			fprintf(Fpc,"%u,%u\n",RPM,PC_Power[i]);
			}
		fclose(Fpc);
		ShowResponse("Power Curve written to PCurve.csv");
	break;

	case (ccCLEAR_POWER_CURVE):
		ShowResponse("Power Curve Cleared");
	break;


///////////////////////////////////////////////////////////////////////////////
// Setpoints
	case (ccGET_SETPOINT_VALUE):
	case (ccSET_SETPOINT_VALUE):
	if(!SPReporting)
		break;
	Table = Rx1DataI[0];
	a = Rx1DataI[1];
	d = Rx1DataI[2];
	sprintf((char*)&RespStr,"%s SP %3d (0x%04X) = %5d (0x%04X)",
		TableString(Table), a, a, d, d);
	ShowResponse((char*)&RespStr);
	break;

	case (ccWRITE_SETPOINTS_TO_NVM):
		if(Rx1DataI[0])
			ShowResponse("Write to NVM confirmed");
		else
			ShowResponse("Write to NVM refused");
	break;

	case (ccREAD_SETPOINTS_FROM_NVM):
		if(Rx1DataI[0])
			ShowResponse("Read from NVM confirmed");
		else
			ShowResponse("Read from NVM refused");
	break;

	case (ccWRITE_DEFAULT_SETPOINTS):
		if(Rx1DataI[0])
			ShowResponse("Load defaults to NVM confirmed");
		else
			ShowResponse("Load defaults refused");
	break;
// On/Off
	case (ccMAIN_ON_OFF):
		if(Rx1DataI[0])
			ShowResponse("Turbine Enabled");
		else
			ShowResponse("Turbine Disabled");
	break;
// Quiet On/Off
	case (ccQUIET_ON_OFF):
		if(Rx1DataI[0])
			ShowResponse("Quiet Mode");
		else
			ShowResponse("End Quiet Mode");
	break;
	
// Inverter test
	case (ccTEST_DME):
	ShowResponse("Test DME confirm");
	break;

	case (ccTEST_ENA):
	ShowResponse("Test enable confirm");
	break;

	case (ccTEST_FAN):
	ShowResponse("Test fan confirm");
	break;

// Access
	case (ccGET_ACCESS_LEVEL):
	case (ccSET_ACCESS_LEVEL):
		sprintf((char*)&RespStr,"Current Access Level: Requested %u (%s) Granted %u (%s)" ,
		Rx1DataI[0],AccessString(Rx1DataI[0]),Rx1DataI[1],AccessString(Rx1DataI[1]));
		OP.Access=Rx1DataI[1]; // as get main status might be disabled
	// show access level
	if(OP.Access!=LastAccess) {
		ReportHeader();
		LastAccess=OP.Access;
		}
	ShowResponse((char*)&RespStr);
	break;

////#define ccGET_DATE_TIME							0X0300
////#define ccSET_DATE_TIME							0X0301
////#define ccGET_DATE_TIME_6_BYTE					0X0302
////#define ccSET_DATE_TIME_6_BYTE					0X0303
	case (ccSET_DATE_TIME):
		T=RxGetLong();
		sprintf((char*)&RespStr,"Set Time: %s",(unsigned char*)DayTimeString(T));
		ShowResponse((char*)&RespStr);
	break;
	case (ccGET_DATE_TIME):
		T=RxGetLong();
		sprintf((char*)&RespStr,"Get Time: %s",(unsigned char*)DayTimeString(T));
		ShowResponse((char*)&RespStr);
	break;
	case (ccMAKE_TEST_EVENT):
		sprintf((char*)&RespStr,"Made Events: %u",Rx1DataI[0]);
		ShowResponse((char*)&RespStr);
	break;

	case (ccSET_BAUD):
		sprintf((char*)&RespStr,"Inverter Baud = %u",1200<<(7-Rx1DataI[0]));
		ShowResponse((char*)&RespStr);
	break;

	case (ccGET_RF_SIGNAL_STRENGTH):
		sprintf((char*)&RespStr,"Signal Strength from: %04u-%04u = %u dB",RxAddress/10000L,
			RxAddress%10000L,Rx1DataI[0]);
		ShowResponse((char*)&RespStr);
	break;

	case (ccREPEATER_ENABLE):
		if(Rx1DataI[0])
			ShowResponse("Repeater Enabled");
		else
			ShowResponse("Repeater Disabled");
	break;

	case (ccGET_SERIAL_NUMBER): // Handled in CMD.c
		ShowResponse("Set Serial Number OK");
	break;

////////////////////////////////////////////////////////////////////////////////////////////////	
	case (ccADDRESS_FLAG_SET): // Handled in CMD.c
		ShowResponse("Flag Set Acknowledge");
	break;

	case (ccNET_TRACE): // Handled in CMD.c
		//HopCount=; // xxx move this to FIRST!! - Also put in RSSI
		ShowResponse("Net Trace: Please turn on HEX display for now..");
	break;

	case (ccNET_PROBE):
		TargAddr=SIPGetLong(13);
		TargetType=TargAddr>>24;
		TargAddr&=0xffffff; // lower 24
		sprintf((char*)&RespStr,"Net Probe: TargHopCnt=%u, ActualHopCnt=%u, Target Type=%u, Target Address=0x%04x, Status=0x%04x",
			SIPGetInt(9),SIPGetInt(11),TargetType,TargAddr,SIPGetLong(17));
		ShowResponse((char*)&RespStr);
	break;

////////////////////////////////////////////////////////////////////////////////////////////////	
	case (ccGET_EVENT_LOG_POINTERS):
		T=Rx1DataI[3]; T=(T<<16)+Rx1DataI[2];
		sprintf((char*)&RespStr,"Event Pointers: count=%u stored=%u Time=%s.%03u",Rx1DataI[0],Rx1DataI[1],TimeString(T),Rx1DataI[4]);
		ShowResponse((char*)&RespStr);
	break;

	case (ccGET_EVENT_LOG_RECORD_N):
		T=Rx1DataI[2]; T=(T<<16)+Rx1DataI[1];
		sprintf((char*)&RespStr,"Event:%u %s.%03u code=%u V1=%u V2=%u V3=%u",Rx1DataI[0],TimeString(T),Rx1DataI[3],Rx1DataI[4],Rx1DataI[5],Rx1DataI[6],Rx1DataI[7]);
		ShowResponse((char*)&RespStr);
	break;

	case (ccCALC_SETPOINT_CRC):
		sprintf((char*)&RespStr,"SPCRC OK - Remember to NVMWrite!");
		ShowResponse((char*)&RespStr);
	break;

	case (ccGET_SETPOINT_INFO): // handled in CMD
	case (ccGET_SETPOINT_TABLE):
	case (ccSET_SETPOINT_TABLE):
	case (ccSET_SERIAL_NUMBER):
	break;

	case (ccSET_TSR):
		sprintf((char*)&RespStr,"TSR = %4.2f",(0.01*Rx1DataI[0]));
		ShowResponse((char*)&RespStr);
	break;

	case (ccSET_POWER):
		ShowResponse("PowerSet = ",Rx1DataI[0]);
	break;

	case (ccSET_RPM):
		ShowResponse("RPM = ",Rx1DataI[0]);
	break;

	case (ccSTALL_ON_OFF):
		ShowResponse("Stall Command Acknowledged");
	break;

	case (ccSAVE_15MIN_DATA):
		ShowResponse("Save 15 Min Data Acknowledged");
	break;
	
	case (ccGET_SECURITY_CHALLENGE_DELAY):
	case (ccGET_SECURITY_CHALLENGE):
		i=RxGetInt(); // requested access back again
		AccessChallenge=(unsigned long)RxGetLong();
		sprintf((char*)&RespStr,"Access: Level=%u  Challenge=0x%08x",
			i,AccessChallenge);
		if(Reporting)
			ShowResponse((char*)&RespStr);
	break;

	case (ccMEMORY_READ_STRUCT):
		a=RxGetInt(); // address
		Len=RxGetInt(); // len
		sprintf((char*)&RespStr,"Mem@0x%04x=",a);
		for(i=0;i<Len;i++) {
			sprintf((char*)&OneStr,"%04x ",(unsigned short)RxGetInt());
			strcat((char*)RespStr,(char*)OneStr);
			}
		ShowResponse((char*)&RespStr);
	break;


	case (ccGET_OP_INT):
		Addr=RxGetInt();
		Len=RxGetInt();
		if(Len>10)
			Len=10;
		if(Len==1) {
			sprintf(RespStr,"%sOP %u (0x%04x) = %d (0x%04x)",
				CSResponse,Addr,Addr,(short)Rx1DataI[2],Rx1DataI[2]);
			}
		else {
			sprintf((char*)&RespStr,"%sOP%u= ",CSResponse,Addr);
			for(i=0;i<Len;i++) {
				if(SIP_ShowHex)
					sprintf((char*)&OneStr,"%04x ",(unsigned short)RxGetInt());
				else
					sprintf((char*)&OneStr,"%05d ",RxGetInt());
				strcat((char*)&RespStr,(char*)&OneStr);
				}
			}
		if(Reporting)
			ShowResponse((char*)&RespStr);
		Annunce();
	break;

	case (ccGET_SLOP_INT):
		Addr=RxGetInt();
		Len=RxGetInt();
		if(Len>10)
			Len=10;
		if(Len==1) {
			sprintf(RespStr,"%sSLOP %u (0x%04x) = %d (0x%04x)",
				CSResponse,Addr,Addr,(short)Rx1DataI[2],Rx1DataI[2]);
			}
		else {
			sprintf((char*)&RespStr,"%sSLOP%u= ",CSResponse,Addr);
			for(i=0;i<Len;i++) {
				if(SIP_ShowHex)
					sprintf((char*)&OneStr,"%04x ",(unsigned short)RxGetInt());
				else
					sprintf((char*)&OneStr,"%05d ",RxGetInt());
				strcat((char*)&RespStr,(char*)&OneStr);
				}
			}
		if(Reporting)
			ShowResponse((char*)&RespStr);
		Annunce();
	break;

	case (ccGET_CS_INT):
		Addr=RxGetInt();
		Len=RxGetInt();
		if(Len>10)
			Len=10;
		if(Len==1) {
			sprintf(RespStr,"%sCS %u (0x%04x) = %d (0x%04x)",
				CSResponse,Addr,Addr,Rx1DataI[2],(unsigned short)Rx1DataI[2]);
			}
		else {
			sprintf((char*)&RespStr,"%sCS%u= ",CSResponse,Addr);
			for(i=0;i<Len;i++) {
				if(SIP_ShowHex)
					sprintf((char*)&OneStr,"%04x ",(unsigned short)RxGetInt());
				else
					sprintf((char*)&OneStr,"%05d ",RxGetInt());
				strcat((char*)&RespStr,(char*)&OneStr);
				}
			}
		if(Reporting)
			ShowResponse((char*)&RespStr);
		Annunce();
	break;

	case (ccGET_OP_LONG):
		T=Rx1DataI[2]; T<<=16; T|=Rx1DataI[1];
		sprintf((char*)&RespStr,"OPL[%u (0x%04x)] = %d (0x%08x)",
			Rx1DataI[0],Rx1DataI[0],(long)T,T);
		if(Reporting)
			ShowResponse((char*)&RespStr);
	break;

	case (ccGET_SLOP_LONG):
		T=Rx1DataI[2]; T<<=16; T|=Rx1DataI[1];
		sprintf((char*)&RespStr,"SLOPL[%u (0x%04x)] = %d (0x%08x)",
			Rx1DataI[0],Rx1DataI[0],(long)T,T);
		if(Reporting)
			ShowResponse((char*)&RespStr);
	break;
	case (ccGET_CS_LONG):
		T=Rx1DataI[2]; T<<=16; T|=Rx1DataI[1];
		sprintf((char*)&RespStr,"CSL[%u (0x%04x)] = %u (0x%08x)",
			Rx1DataI[0],Rx1DataI[0],(long)T,T);
		if(Reporting)
			ShowResponse((char*)&RespStr);
	break;

	case (ccGET_CS_LEN):
		sprintf((char*)&RespStr,"CSLen = %u (0x%04x)",
			Rx1DataI[0],Rx1DataI[0]);
		ShowResponse((char*)&RespStr);
	break;

	case (ccGET_OP_LEN):
		sprintf((char*)&RespStr,"OPLen = %u (0x%04x)",
			Rx1DataI[0],Rx1DataI[0]);
		ShowResponse((char*)&RespStr);
	break;

	case (ccGET_SLOP_LEN):
		sprintf((char*)&RespStr,"SLOPLen = %u (0x%04x)",
			Rx1DataI[0],Rx1DataI[0]);
		ShowResponse((char*)&RespStr);
	break;

	case (ccGET_REMOTE_TIMEOUT):
	case (ccSET_REMOTE_TIMEOUT):
		sprintf((char*)&RespStr,"Timeout = %u ",Rx1DataI[0]);
		ShowResponse((char*)&RespStr);
	break;

	
	case (ccSTART_TRACE):
		ShowResponse("Start Trace Acknowledge");
	break;

	case (ccGET_TRACE): // responses handled in CMD
	break;
//////////////////////////////////////// Skyload Specific cases ////////////////////////////
	   case (ccBOOT_INIT):
			break;

	   case(ccBOOT_SAVE_SEGMENT):
        case(ccBOOT_SAVE_FILLED_SEGMENT):
			FlashLoad->TargetPagesFlashed = SIPGetInt(9);
			FlashLoad->TargetSegNum = SIPGetInt(11);
			FlashLoad->TargetSegStatus = SIPGetInt(13); // Status: 0=param error, 1=seg loaded, 2=page saved
			FlashLoad->TargetPageCRC = SIPGetInt(15);
			break;

        case(ccBOOT_LOAD_PROGRAM):
			 frmSkyLoad2->mprintf("\nRx: Boot_Load_Program");
            // if image is ok, DSP should start to program and no response will be sent            
            // send message to user
   			frmSkyLoad2->mprintf("\nLoad image command was not successful!" );                                  
        break;

		case(ccBOOT_GET_IMAGE_CRC):
			FlashLoad->Target_Image_CRC = SIPGetInt(9);
		break;

		case(ccGET_BL_STATUS):
				FlashLoad->BLCode=SIPGetInt(9);
				if(FlashLoad->BLCode==0x1234) { // Boot Loader
					FlashLoad->BLRunning = true;
					FlashLoad->InverterRun=0;
					}
				else if ((FlashLoad->BLCode==0x4321)||(FlashLoad->BLCode==17))  // Application      //JDF added or of 17
					FlashLoad->BLRunning = false;
				else {
					FlashLoad->ErrorCodeString.printf("\nBad BL Status Code");
					}
				FlashLoad->AppRunning=!FlashLoad->BLRunning;

				FlashLoad->Target_BL_Version = SIPGetInt(11);
				FlashLoad->Target_HW_Type = SIPGetInt(13);
				FlashLoad->Target_SW_Rev = SIPGetInt(15);
				FlashLoad->Target_File_TS = SIPGetLong(17);
				FlashLoad->Target_FileCRC = SIPGetInt(21);
				FlashLoad->Target_AppPages = SIPGetInt(23);
				FlashLoad->Target_AppCRC = SIPGetInt(25);
				FlashLoad->BootStatus = SIPGetInt(27);

				if(FlashLoad->AppRunning && (FlashLoad->BootStatus!=0))
					FlashLoad->InverterRun=true;
				else
					FlashLoad->InverterRun=false;
			break;    

		case ( ccBOOT_PCM_SHUTDOWN ):
			FlashLoad->AppStatus = SIPGetInt(9);
		break;

		case ( ccBOOT_RESET ):
			FlashLoad->AppStatus = SIPGetInt(9);
		break;
		case ( ccTEST_FLASH ):
			frmSkyLoad2->mprintf("\nFlashStatus=0x%04x",SIPGetInt(9));
		break;
/////////////////////////////  End of Skyload specific cases   /////////////////////////////////
	case ccGET_MFR_DATA:
	case ccSET_MFR_DATA:
	break;

	default:
		mprintf("SIP: Unrecognized Command 0x%04x",RxCommand);
	break;
    } // End RxCommand Switch
	SIPCommandReceived=RxCommand;
} // end of Parse Rx Packet

///////////////////////////////////////////////////////////////////////////////
// Check if OP time >= log time. If so, and Logging, write a line to file.
tTime LastLogTime; // this needs to be static
void DataLog(void) {
if(!Logging)
	return;

if( ((OP.Time>0)&&(LastLogTime==0)) // Program started and we have a good OP
   || ( (OP.Time>LastLogTime) && ((OP.Time%LogPeriod)==0) ) ) { // New Log Ready
	LastLogTime=OP.Time;

	gotoxy(79,25); // Annunciate
	mprintf("L");

	Flog = fopen(LogFileName, "a");
	if (Flog == NULL) {
		ShowResponse("-Could not open Log file-");
		return;
		}
	fprintf(Flog,"%u,",RxDeviceType);
	fprintf(Flog,"%u,",RxAddress);
	fprintf(Flog,"%s,",TimeString(OP.Time));
	fprintf(Flog,"%.03f,",0.001*OP.SoftwareRev);
	fprintf(Flog,"%.02f,",0.01*OP.OPVersion);
	fprintf(Flog,"%.1f,",0.1*OP.Vin);
	fprintf(Flog,"%.1f,",0.1*OP.Vdcl);		// LSB=0.1V
	fprintf(Flog,"%.1f,",0.1*OP.Vline1);
	fprintf(Flog,"%.1f,",0.1*OP.Vline2);
	fprintf(Flog,"%.1f,",0.1*OP.Vrise);	// LSB=0.1V	
	fprintf(Flog,"%.1f,",1.0*OP.VfrRPM);				// Min input voltage from RPM
	fprintf(Flog,"%.2f,",0.01*OP.Iout);				// LSB=0.01A RMS
	fprintf(Flog,"%.0f,",1.0*OP.Pout);				// LSB=1W
	fprintf(Flog,"%.0f,",1.0*OP.Preq);				// Requested power); LSB=1W
	fprintf(Flog,"%.0f,",1.0*OP.Pmax);				// Inverter nominal output power LSB=1W
	fprintf(Flog,"%.2f,",0.01*OP.LineFreq);
	fprintf(Flog,"%.2f,",0.01*OP.InvFreq);	// LSB=0.01Hz
	fprintf(Flog,"%.3f,",0.001*OP.CalcRline);	// milliohms->Ohms

	fprintf(Flog,"%.0f,",1.0*OP.AltRPM);				// LSB=1 RPM
	fprintf(Flog,"%.0f,",1.0*OP.WindSpeed);			// M/S
	fprintf(Flog,"%.2f,",0.01*OP.TargetTSR);			// TSR*100
	fprintf(Flog,"%.2f,",0.01*OP.TSRLimit);			// TSR Lim * 100

	fprintf(Flog,"%.0f,",1.0*OP.Bpw);
	fprintf(Flog,"%.0f,",1.0*OP.LimBpw);		// Boost pulsewidth and its limit
	fprintf(Flog,"%.0f,",1.0*OP.InvAmp);				// Inverter current amplitude
	fprintf(Flog,"%.1f,",0.1*OP.ThsMaster);
	fprintf(Flog,"%.1f,",0.1*OP.ThsSlave);			// Heatsink temps (master & slave) LSB=0.1C
	fprintf(Flog,"%.1f,",0.1*OP.Thx);				// Ext temp sensor LSB=0.1C	
	fprintf(Flog,"%.0f,",1.0*OP.EventCount);
	fprintf(Flog,"%.0f,",1.0*OP.LastEventCode);
	fprintf(Flog,"%.0f,",1.0*OP.EventStatus);	// TBD
	fprintf(Flog,"%04x,",OP.TurbineStatus);		// Bit Mapped
	fprintf(Flog,"%04x,",OP.GridStatus);			// Bit Mapped
	fprintf(Flog,"%04x,",OP.SysStatus);			// System ststus bits); see below
	fprintf(Flog,"%04x,",OP.SlaveStatus);			// System ststus bits); see below

	fprintf(Flog,"%u,",OP.Access);				// Access Level	
	fprintf(Flog,"%.0f,",1.0*OP.Timer);				// Wait time if disabled, sec
	fprintf(Flog,"%.3f,",0.001*OP.AccWh);
	fprintf(Flog,"\n");
	fclose(Flog);
   }
}

///////////////////////////////////////////////////////////////////////////////
void WriteLogHeader(void) {
	fprintf(Flog,"Dtype,Addr,Time,SoftwareRev,OPVersion,Vin,Vdcl,Vline1,Vline2,Vrise,");	
	fprintf(Flog,"VfrRpm,Iout,Pout,Preq,Pnom,LineFreq,InvFreq,LineRes,AltRpm,Windspeed,TSR,TSRLimit,");
	fprintf(Flog,"Bpw, LimBpw,InvAmp,ThsMaster,ThsSlave,Thx,Db1,Db2,");
	fprintf(Flog,"EventCount, LastEventCode, EventStatus,TurbineStatus,GridStatus,");
	fprintf(Flog,"SysStatus,SlaveStatus,Access,Timer,AccWh\n");

}

///////////////////////////////////////////////////////////////////////////////
void OpenLogFile(void) {
bool NewFile=false;
char buf[100];
	Flog=fopen(LogFileName, "r"); // see if file exists
	if (Flog == NULL)
		NewFile=true; // no
	else
		fclose(Flog);

	Flog = fopen(LogFileName, "a");
	if (Flog == NULL) {
		ShowResponse("-Could not open New Log file-");
		return;
		}
	if(NewFile) {
		WriteLogHeader();
		sprintf(buf,"Logging - New File %s",LogFileName);
		}
	else
		sprintf(buf,"Logging - Appending to %s",LogFileName);
	ShowResponse(buf);

	fclose(Flog);
	Logging=true;
}