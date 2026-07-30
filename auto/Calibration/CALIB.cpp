/////////////////////////////////////////////////////////////// ////////////////
// module Calib.C - Calibration Routines
//
////////////////////////////////////////////////////////////////////////////////
// Modification History
//
//		V1.0	RHW
//
////////////////////////////////////////////////////////////////////////////////
/**********************************************************/
/* Compiler Options & Library Files                       */
/**********************************************************/

/**********************************************************/
/* External Declarations                                  */
/**********************************************************/
#include "stdafx.h"
#define __CALIB__

#include "Setpoint.h"
#include "calib.h"

#include "SIP.h"
#include "SIPCmds.h"
#include "SIPComm.h"
#include "DayTime.h"
#include "Report.h"
#include "Version.h"
#include "OpState.h"
#include "Access.h"
#include "CMD.h"

//#include "..\mmsw\access.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//#include <conio.h>
#include <dos.h>
#include <fcntl.h>
#include <io.h>
#include <float.h>
#include <math.h>
#include <sys\stat.h>
#include <time.h>
bool CalTimeout;
double MaxDeviation;
#define RXCOUNT 500 // number of loops for reading response from inverter
unsigned int OldAccessLevel=0;
extern unsigned char *Rx1DataC;
extern unsigned short *Rx1DataI;
extern unsigned char *Rx1DataPtr;
#define textcolor
#define textbackground

///////////////////////////////////////////////////////////////////////////////
void Calib_Init(void) {
calGetEEProm=0;
calStatus=0;
CalTimeout=false;
}

///////////////////////////////////////////////////////////////////////////////
void CalibHelp(void) {
char i;
textcolor(YELLOW); textbackground(GREEN);
mprintf("Calibration Help\n");
textbackground(BLUE);
mprintf("usage: cal <ID> <Observed Value>\n");
mprintf("ID is case insensitive.  Controller ID codes are:\n");
textbackground(GREEN);
mprintf("    ID   SP-Addr   Source   Index    Min     Max   Description\n");
textbackground(BLUE);

for(i=0;i<CALLEN;i++)
	{
	if(Cal[i].Source==structOP)
		mprintf("%6s     %2u        OP    %5u %7.0f %7.0f   %s\n",
			Cal[i].ID,Cal[i].SPAddress, Cal[i].DIndex,Cal[i].Min,Cal[i].Max,Cal[i].Description);
	else
		mprintf("%6s     %2u        CS    %5u %7.0f %7.0f   %s\n",
			Cal[i].ID,Cal[i].SPAddress, Cal[i].DIndex,Cal[i].Min,Cal[i].Max,Cal[i].Description);
	}
}

///////////////////////////////////////////////////////////////////////////////
double CalMin(char *IDString) {
char i;
// Match the ID
  for(i=0;i<CALLEN;i++)
	{
	 if(strcmpi(IDString,Cal[i].ID) == 0) // not case sensitive
		{
		return(Cal[i].Min);
		}
	}
	return(0);  // ID not found
}

///////////////////////////////////////////////////////////////////////////////
double CalMax(char *IDString) {
char i;
// Match the ID
  for(i=0;i<CALLEN;i++)
	{
	 if(strcmpi(IDString,Cal[i].ID) == 0)  // not case sensitive
		{
		return(Cal[i].Max);
		}
	}
	return(0);  // ID not found
}

///////////////////////////////////////////////////////////////////////////////
signed int Get_Data(int CalIndex)
// do MM command to get data from inverter
{
bool GoodResult;
unsigned short Index;
// set up transmit..
	 Index=Cal[CalIndex].DIndex; // EEPROM Address
	 switch(Cal[CalIndex].Source) {
		case structOP: 		GoodResult=SendCommandWait(ccGET_OP_INT,Index,1); break;
		case structCS: 		GoodResult=SendCommandWait(ccGET_CS_INT,Index,1); break;
		}

	if(GoodResult) {
		CalTimeout=false;
		return(Rx1DataI[2]); // First two returned ints are parameters
		}
	else {
		mprintf("Problem in get data\n");
		CalTimeout=true;
		return(0);
		}
 }

////////////////////////////////////////////////////////////////////////////////aaa
bool Setup_Access(int Level){
	mprintf("\nSetting Access level %d", Level);
	if(RequestedAccess!=Level)
		OldAccessLevel=RequestedAccess;
	if(SendCommandWait(ccGET_SECURITY_CHALLENGE,Level)) {
		RequestedAccess=Level;
		mprintf(" - Granted");
		return true;
		}
	return false;
}

////////////////////////////////////////////////////////////////////////////////aaa
bool Setup_Access(void){
	mprintf("\nSetting Calibration Access");
	if(RequestedAccess!=Access_CALIB)
		OldAccessLevel=RequestedAccess;
	if(SendCommandWait(ccGET_SECURITY_CHALLENGE,Access_CALIB)) {
		RequestedAccess=Access_CALIB;
		mprintf(" - Granted");
		CalTimeout=false;
		if(SendCommandWait(ccSET_SETPOINT_VALUE,sptFACT,0,0))
			mprintf(" - CRC Disabled\n");
		else
			return false;

		return true;
		}
	else {
		CalTimeout=true;
		mprintf(" - Access: bad response\n");
		return false;
		}
}
////////////////////////////////////////////////////////////////////////////////
void Restore_Access(void)
{
#define accessFACTORY 5
	mprintf("\nResetting Access .. ");
	
	if(SendCommandWait(ccCALC_SETPOINT_CRC)) 
		mprintf(" - CRC written");
	if(SendCommandWait(ccGET_SECURITY_CHALLENGE,OldAccessLevel)) {
		mprintf(" - Done\n");
		return;
		}
	else {
		CalTimeout=true;
		//mprintf(" - Access: bad response\n");
		return;
		}
}

////////////////////////////////////////////////////////////////////////////////
short Read_EEPROM_Val(unsigned int Addr) {
	if(SendCommandWait(ccGET_SETPOINT_VALUE,sptCALIB,Addr)) {
		if(Rx1DataI[1]==Addr) {
			return(Rx1DataI[2]);
			}
		}
CalTimeout=true;
	return(0);
}

////////////////////////////////////////////////////////////////////////////////
void Write_EEPROM_Val(unsigned int Addr,short/*unsigned int*/ Value) {
	if(SendCommandWait(ccSET_SETPOINT_VALUE,sptCALIB,Addr,Value)) {
		if(Rx1DataI[1]==Addr)
			return;
		}
	CalTimeout=true;
	return;
}

int  ReadInverterData(int DataIndex) {
////////////////////////////////////////////////////////////////////////////////
// get current data value
	// do it > three times to check for consistency
	// Error if >10% difference
#define NDATA 5
int DataValue[NDATA];
long AverageDV;
int jj;
double Deviation;

 AverageDV=0;
 MaxDeviation=0.0;
//	mprintf("Reading: ");
  for(jj=0;jj<NDATA;jj++)
	{
	DataValue[jj]=(signed int)Get_Data(DataIndex);
	Sleep(100);
	if(CalTimeout)
		return(0);
	AverageDV+=DataValue[jj];
//	mprintf("   %d = %d",jj+1,DataValue[jj]);
	}
//	mprintf("\n");

	AverageDV/=NDATA;
	if(AverageDV==0)
		return(0); // error
//	mprintf("Average  Data Value = %d",AverageDV);

	for(jj=0;jj<NDATA;jj++)
		{
		Deviation=abs(DataValue[jj]-AverageDV)*100.0/AverageDV;
		if(Deviation>MaxDeviation)
			MaxDeviation=Deviation;
		}
//		mprintf("     Max Deviation = %5.1f\n\n",MaxDeviation);
		return(AverageDV);
}
void Calibrate(char *ID,char *ValueString){}

////////////////////////////////////////////////////////////////////////////////
bool DoCalibrate(char *ID,char *ValueString) {
// Syntax cal Vina where Vina is the SP to be cal-ed
int i;
//int Deviation;
short OldCalValue, NewCalValue;
double DataValue,ObservedValue;
//float Variation;
double Ratio;
//int CalResult;
char Response[20];
CalTimeout=false;

textcolor(YELLOW);  textbackground(GREEN);
mprintf("SKYSTREAM CALIBRATION\n");
textcolor(YELLOW); textbackground(BLUE);
mprintf("\n");
// Match the ID
  for(i=0;i<CALLEN;i++)
	{
	 if(strcmpi(ID,Cal[i].ID) == 0)
		{
		mprintf("Calibrating.. %s -- %s\n",Cal[i].ID,Cal[i].Description);
		goto Access;
		}
	}
// Unknown ID
textcolor(RED); textbackground(WHITE);
	mprintf("  Unknown ID %s\n",ID);
	return false;

Access:
// Gain Access
textcolor(YELLOW); textbackground(BLUE);
	if(!Setup_Access())
		return false;

// current value
	DataValue=(signed int)ReadInverterData(i);
	DataValue/=Cal[i].Scale;
	if(CalTimeout) {
			mprintf("Comm Timeout - no response from Inverter (Inv Data)\n");
			goto BADreturn;
			}

	mprintf("\nThe inverter value for %s is %.2f %s (+/-%.2f%%)\n", Cal[i].ID,DataValue,Cal[i].Unit,MaxDeviation);

	if(DataValue==0)  {
		OldCalValue=Read_EEPROM_Val(Cal[i].SPAddress);
		if(OldCalValue==0) {
			mprintf("The existing cal value is equal to zero:\n");
			mprintf("Change it manually (with a 'pc %u val' command)\n\n",Cal[i].SPAddress);
			goto BADreturn;
			}
		else {
			mprintf("Inverter Measured Value was zero\n");
			mprintf("Please change the operating conditions and try again\n\n");
			goto BADreturn;
			}
		}
// Get Old Cal Value
	OldCalValue=Read_EEPROM_Val(Cal[i].SPAddress);
	if(CalTimeout) {
		mprintf("Comm Timeout - no response from Inverter (Setpoint Read)\n");
		goto BADreturn;
		}

////////////////////////////////////////////////////////////////////////////////
// Normal Cal

// Observed Value
	ObservedValue=atof(ValueString);
	mprintf("\nObserved value = %.2f %s\n",ObservedValue,Cal[i].Unit);

	if(DataValue<Cal[i].Min)  {
		mprintf("Inverter Measurement too low: %d < meas=%d < %d\n",
								CalMin(ID),ObservedValue,CalMax(ID));
		mprintf("Please change the operating conditions and try again\n\n");
		goto BADreturn;
		}

	if((DataValue>0) && (ObservedValue>Cal[i].Max)) {
		mprintf("Inverter measured value too high: %d < meas=%d < %d\n",
								CalMin(ID),ObservedValue,CalMax(ID));
		mprintf("Please change the operating conditions and try again\n\n");
		goto BADreturn;
		}

// Check that the values are similar (20%)
	Ratio=ObservedValue/DataValue;

	if(Ratio<0.0) {
		mprintf("Observed Value must be same SIGN as inverter value\n");
			goto BADreturn;
			}

	if((Ratio>1.2) || (Ratio<0.8)) {
		mprintf("Observed value differs by more than 20%% from inverter value (%4.2f%%)\n",Ratio*100.0);
		mprintf(" - type OK to continue, NO to stop: ");
		scanf("%s",Response);
		if(strcmpi(Response,"OK"))
			goto BADreturn;
		}
// Calc and load new cal value
	NewCalValue=int(((2.0*OldCalValue*ObservedValue)+1)/(2.0*DataValue));  // scale with round up
// End of Normal Cal Processing
////////////////////////////////////////////////////////////////////////////////
// Get old cal value
	mprintf("\nChanging Setpoint Cal[%u] (%s)  = %s\n",Cal[i].SPAddress,Cal[i].ID,Cal[i].Description);

	mprintf("        Old Cal Value = %d\n",OldCalValue);
// Calc and load new cal value
	mprintf(" *****  New Cal Value = %d\n",NewCalValue);
	if(NewCalValue==0){
		mprintf("New Cal Value computed as zero - not changed!\n");
		goto BADreturn;
		}
	Write_EEPROM_Val(Cal[i].SPAddress,NewCalValue);
	if(CalTimeout) {
	mprintf("Comm Timeout - no response from Inverter (Setpoint Write)\n");
	goto BADreturn;
	}
// read value again to check..
//mprintf("Waiting to read new value..\n");
Sleep(500);
	DataValue=(signed int)ReadInverterData(i);
	DataValue/=Cal[i].Scale;
		if(CalTimeout) {
			mprintf("Comm Timeout - no response from Inverter (Setpoint Re-read)\n");
			goto BADreturn;
			}
	mprintf("The Inverter re-measured  %s at %.2f %s (+/-%.2f%%)\n", Cal[i].ID,DataValue,Cal[i].Unit,MaxDeviation);

// Check that the values are similar (20%)
	Ratio=ObservedValue/DataValue;
	if((Ratio>1.05) || (Ratio<0.95)) {
		mprintf("New inverter value differs by more than 5%% from observed value (%4.2f%%)\n",Ratio*100.0);
		mprintf("Calibration was done, but is not accurate\n",Cal[i].ID);
		mprintf("\n\n!!! PLEASE RE-CALIBRATE %s !!!\n\n",Cal[i].ID);
		return false;
		}
	else
		mprintf("New to Observed Ratio = %5.2f %%\n",Ratio*100.0);
// All Done..
textcolor(GREEN);  textbackground(WHITE);
	mprintf("\n*** %s WAS CALIBRATED OK ***\n",Cal[i].ID);
	mprintf("\nDon't forget to 'spcrc' and write New Setpoints with a 'perm' command! \n\n",Cal[i].ID);
textcolor(YELLOW);  textbackground(BLUE);
	return true;

BADreturn:
textcolor(RED); textbackground(WHITE);
	mprintf("\n     %s WAS ***NOT*** CALIBRATED     \n\n",Cal[i].ID);
textcolor(YELLOW); textbackground(BLUE);
	return false;

}

///////////////////////////////////////////////////////////////////////////////
void CalCheck(char *ID,char *ValueString) {
// Syntax cal Vina where Vina is the SP to be cal-ed
int i;
double DataValue,ObservedValue/*,Variation*/,Ratio;
CalTimeout=false;
textcolor(YELLOW); textbackground(BLUE);
	clrscr();
textcolor(YELLOW); textbackground(GREEN);
mprintf("Checking calibration for %s\n",ID);
textcolor(YELLOW); textbackground(BLUE);
mprintf("");
	Reporting=0;

// Match the ID
  for(i=0;i<CALLEN;i++)
	{
	 if(strcmpi(ID,Cal[i].ID) == 0)
		{
 		goto Access;
		}
	}
// Unknown ID
	mprintf("Unknown ID %s\n",ID);
	return;

Access:
// Gain Access
	Setup_Access();

// Observed Value
	ObservedValue=atof(ValueString);
	mprintf("\nObserved value = %6.1f %s\n",ObservedValue,Cal[i].Unit);

// current value
	DataValue=(signed int)ReadInverterData(i);
	DataValue/=10.0;
	if(CalTimeout) {
			mprintf("Comm Timeout - no response from Inverter (Inverter Data)\n");
			goto BADreturn;
			}

	mprintf("The Inverter value for %s is %.2f %s (+/-%.2f%%)\n", Cal[i].ID,DataValue,Cal[i].Unit,MaxDeviation);

	if(DataValue==0)  {
		mprintf("Inverter Measured Value was zero\n");
		mprintf("Please change the operating conditions and try again\n\n");
		goto BADreturn;
		}

// Check that the values are similar (20%)
	Ratio=ObservedValue/DataValue;

	if(Ratio<0.0) {
		mprintf("Observed Value must be same SIGN as inverter value\n");
			goto BADreturn;
			}
	Ratio=(Ratio*100.0)-100.0;
	if((Ratio<3.0) && (Ratio>-3.0)) {
		textcolor(YELLOW); textbackground(GREEN);
		mprintf("\nCalibration Accuracy is OK (%.1f%%)\n",Ratio);
		}
	else {
		textcolor(YELLOW); textbackground(RED);
		mprintf("\nCalibration Accuracy is BAD (%.1f%%)\n",Ratio);
		mprintf("The Limit is 2%% - Please RECALIBRATE!!!\n",Ratio);
		}
textcolor(YELLOW); textbackground(BLUE);
mprintf("");
	return;

BADreturn:
	return;
}


