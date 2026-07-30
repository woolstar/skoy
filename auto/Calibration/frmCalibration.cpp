//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "frmCalibration.h"
#include "calib.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmCalibrate *frmCalibrate;

#include "calib.h"
extern bool SerialOK;
#include "SIPcomm.h"
#include "cmd.h"


// Initialize SIP
extern unsigned long SlaveAddress;
extern unsigned int DeviceType;
extern unsigned int SIPNetwork;
extern	unsigned int RetryWait;
#include "sip.h"
#include "access.h"
#include "SerialPort.h"
CSerialPort *Sport;

//---------------------------------------------------------------------------
__fastcall TfrmCalibrate::TfrmCalibrate(TComponent* Owner)
	: TForm(Owner)
{

}
//---------------------------------------------------------------------------

void TfrmCalibrate::set_Driver(TSkyStreamTextComm *DriverInstance)
{
	Sport = DriverInstance->SerialPort;
// Initialize Serial Port
	SerialOK=Sport->IsOpen();

// Initialize SIP
	InitSIP();
	SlaveAddress = 0;
	DeviceType = 10; //skystream
	SIPNetwork = 1;
	RetryWait = 500; // Additional Wait if Rx times out, ms, before resend

// Initialize other stuff
	CMDInit();
	AccessInit();
	Calib_Init();

}

CSerialPort *TfrmCalibrate::get_Driver()
{
	 return Sport;

}

void __fastcall TfrmCalibrate::Button1Click(TObject *Sender)
{
	Calibrate(edtCalID->Text.c_str(), edtMeasured->Text.c_str());
	
}
//---------------------------------------------------------------------------

