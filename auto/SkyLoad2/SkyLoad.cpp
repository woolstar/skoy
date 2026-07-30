//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "About_SkyLoad2.h"
#include "SysUtils.hpp"
#include "SerialPort.h"
//#include "SerialSelect.h"
#include "SetRxDelay.h"
#include "HowToUse.h"
#include <IniFiles.hpp>
#include "SkyLoad.h"
#include "FlashLoad.h"
#include "Flash4Load.h"
#include "SIPComm.h"
#include "SIP.h"
#include "SkyLoad_Version.h"

#define	BOOT	4

#if (4==BOOT)
#define		FLASHV	Flash4Load

#else
#define		FLASHV	FlashLoad
#endif

#include <cstdarg>
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmSkyLoad2 *frmSkyLoad2;
String Load_FileName;
String SMemo;  // This is used by mprintf ...
extern TIniFile *IniFile;
unsigned int RxDelay;
TFlashLoad *FlashLoad = NULL ;
TFlash4Load	*Flash4Load = NULL ;
void CRCTest(void);
extern CSerialPort *SerialPort;

//unsigned int SerialPortNumber;
bool SyncCheck=true;
//ini file stuff
extern TIniFile *ini;

//---------------------------------------------------------------------------
__fastcall TfrmSkyLoad2::TfrmSkyLoad2(TComponent* Owner): TForm(Owner)
{
String S;

#if	(BOOT==4)
	Flash4Load= new TFlash4Load ;
#else
 // Instantiate a Flash Loader
	FlashLoad=new TFlashLoad;
#endif

 // Set progress bars back to zero
	SetProgressBar(0.0,clYellow);
// Get INI values
	S=GetCurrentDir()+"\\SkyLoad.Ini";
	IniFile= ::ini; //new TIniFile(S);
//	SerialPortNumber=IniFile->ReadInteger("SKYLOAD","Port",1);
	RxDelay=IniFile->ReadInteger("SKYLOAD","RxDelay",100);
	Load_FileName=IniFile->ReadString("SKYLOAD","FileName","Appl.Out");
	mBrief->Checked=IniFile->ReadBool("SKYLOAD","Brief",false);

	SIP_ShowHex=IniFile->ReadBool("SKYLOAD","ShowHex",false);
	ShowHex1->Checked=SIP_ShowHex;

	SyncCheck=IniFile->ReadBool("SKYLOAD","SyncCheck",true);
	SyncCheck1->Checked=SyncCheck;
#define BRIEF_HEIGHT 145
#define NORMAL_HEIGHT 602

	if(mBrief->Checked)   {
		Memo->Visible=false;
		Height=BRIEF_HEIGHT;
		}
	else {
		Memo->Visible=true;
		Height=NORMAL_HEIGHT;
		}
	mBeep->Checked=IniFile->ReadBool("SKYLOAD","Beep",true);
	Left=IniFile->ReadInteger("SKYLOAD","Left",100);
	Top==IniFile->ReadInteger("SKYLOAD","Top",100);
//	mprintf("Window at [%u,%u]",Form1->Left,Form1->Top);
	SetCaption(); // Show file name & port in Form Caption
}
//---------------------------------------------------------------------------
void __fastcall TfrmSkyLoad2::HTUse1Click(TObject *Sender)
{
HowToUseForm->Show();
}

//---------------------------------------------------------------------------
void __fastcall TfrmSkyLoad2::SetCaption(void)
{
// Show file names in Form Caption
	Caption="SkyLoad "+String(SKYLOAD_VERSION)
		+"  - LOADFILE = " +ExtractFileName(Load_FileName)
		+"  - PORT = " +String(SerialPort->GetPortNumber());
}


//---------------------------------------------------------------------------
void __fastcall TfrmSkyLoad2::Quit1Click(TObject *Sender)
{
	IniFile->WriteInteger("SKYLOAD","Left",Left);
	IniFile->WriteInteger("SKYLOAD","Top",Top);
//	exit(0);
	FLASHV->Abort();
	FLASHV->ErrorCodeString="Upload Cancelled by Operator";
	frmSkyLoad2->Close();
	return;
}

//---------------------------------------------------------------------------
void __fastcall TfrmSkyLoad2::About2Click(TObject *Sender)
{
 AboutBox_SkyLoad2->Show();
}
//---------------------------------------------------------------------------

void __fastcall TfrmSkyLoad2::ChooseMASTERHexClick(TObject *Sender)
{
if(OpenDialog1->Execute()) {
	Load_FileName=OpenDialog1->FileName;
	SetCaption(); // Show file names in Form Caption
	IniFile->WriteString("SKYLOAD","FileName",Load_FileName);
	}
}
//---------------------------------------------------------------------------
void TfrmSkyLoad2::mprintf(char *format, ...) {
 String TextOut;

 va_list va;
 va_start(va, format);
 TextOut.vprintf(format, va);
 va_end();
 if(format[0]=='\r')
	Memo->Lines->Strings[Memo->Lines->Count-1]=TextOut.Delete(1,1);
 else
	Memo->Lines->Append(TextOut);

//  Application->ProcessMessages();
}
#define BAR_LENGTH 450
//---------------------------------------------------------------------------
void TfrmSkyLoad2::SetProgressBar(double Fraction,TColor Color) {
int W;
String S;
TDateTime Interval;
 W=int(BAR_LENGTH*Fraction);
 if(W>BAR_LENGTH)
	W=BAR_LENGTH;
 Shape1->Width=W;
 Shape1->Brush->Color = Color;
 teProgress->Text=FLASHV->Progress;
 if(Fraction==0.0)
	S="Progress";
 else {
	Interval=Time()-FLASHV->StartTime;
	S=Interval.FormatString("nn:ss");
 }
 lbTime->Caption=S;
 Refresh();
 Application->ProcessMessages();
}

//---------------------------------------------------------------------------
void __fastcall TfrmSkyLoad2::btUploadClick(TObject *Sender)
{
if(btUpload->Caption=="UPLOAD SOFTWARE") {
	btUpload->Caption="ABORT";
	Memo->Lines->Clear();
	lbPageCount->Caption="";
// Do Upload
	Sleep(100);
	this->Show();
	SetCaption(); // Show file name & port in Form Caption
	FLASHV->Upload(Load_FileName.c_str(),SerialPort->GetPortNumber()); // filename,port
	mprintf("upload process returned") ;
	if(FLASHV->ErrorCodeString!="") { // There was an error
		SetProgressBar(1.0,clRed);
		mprintf("");
		mprintf("==================================================================");
		mprintf("ERROR in Routine %s:  %s while %s",
			FLASHV->ErrorRoutine.c_str(),
			FLASHV->ErrorCodeString.c_str(),
			FLASHV->Progress.c_str());
		mprintf("==================================================================");
		if(mBeep->Checked) {
			Beep(); Sleep(500); Beep(); Sleep(500); Beep(); // "Error" beeps
		}
	}
	else {
	SetProgressBar(1.0,clLime);
		if(mBeep->Checked) {
			Beep();  // "OK" Beep
		}
	}
	btUpload->Caption="UPLOAD SOFTWARE";
}
// We aborted - now reset button caption
else if(btUpload->Caption=="ABORT") {
	FLASHV->Abort();
	btUpload->Caption="UPLOAD SOFTWARE";
}

if(FLASHV->ErrorCodeString!="")
	teProgress->Text=FLASHV->ErrorCodeString;
else
	teProgress->Text="UPLOAD SUCCESSFUL";
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
void __fastcall TfrmSkyLoad2::mBriefClick(TObject *Sender)
{
if(mBrief->Checked) {
	mBrief->Checked=false;
	Memo->Visible=true;
	Height=NORMAL_HEIGHT;
}
else {
	mBrief->Checked=true;
	Memo->Visible=false;
	Height=BRIEF_HEIGHT;
}
IniFile->WriteBool("SKYLOAD","Brief",mBrief->Checked);
}
//---------------------------------------------------------------------------
void __fastcall TfrmSkyLoad2::mBeepClick(TObject *Sender)
{
if(mBeep->Checked) {
	mBeep->Checked=false;
}
else
	mBeep->Checked=true;
IniFile->WriteBool("SKYLOAD","Beep",mBeep->Checked);
}
//---------------------------------------------------------------------------


void __fastcall TfrmSkyLoad2::SelectSerial1Click(TObject *Sender)
{
#if 0
// Setup Radio Group Display of Ports
PortSelectForm->Setup();
// Choose Port
PortSelectForm->Show();
#endif
}
//---------------------------------------------------------------------------

void __fastcall TfrmSkyLoad2::FormMouseUp(TObject *Sender, TMouseButton Button,
      TShiftState Shift, int X, int Y)
{
 // Save Position (not size)
	IniFile->WriteInteger("SKYLOAD","Left",Left);
	IniFile->WriteInteger("SKYLOAD","Top",Top);

}
//---------------------------------------------------------------------------

void __fastcall TfrmSkyLoad2::FormResize(TObject *Sender)
{
 // Save Position (not size)
	IniFile->WriteInteger("SKYLOAD","Left",Left);
	IniFile->WriteInteger("SKYLOAD","Top",Top);

}
//---------------------------------------------------------------------------

void __fastcall TfrmSkyLoad2::SetRxDelay1Click(TObject *Sender)
{
//RxDelayForm->Show();
}
//---------------------------------------------------------------------------


void __fastcall TfrmSkyLoad2::Button1Click(TObject *Sender)
{
CRCTest();
}
//---------------------------------------------------------------------------

void __fastcall TfrmSkyLoad2::ShowHex1Click(TObject *Sender)
{
	SIP_ShowHex=!SIP_ShowHex;
	ShowHex1->Checked=SIP_ShowHex;
	IniFile->WriteBool("SKYLOAD","ShowHex",SIP_ShowHex);
}
//---------------------------------------------------------------------------

void __fastcall TfrmSkyLoad2::SyncCheck1Click(TObject *Sender)
{
	SyncCheck=!SyncCheck;
	SyncCheck1->Checked=SyncCheck;
	IniFile->WriteBool("SKYLOAD","SyncCheck",SyncCheck);

}
//---------------------------------------------------------------------------
void __fastcall TfrmSkyLoad2::FormClose(TObject *Sender, TCloseAction &Action)
{
	FLASHV->Abort();
	FLASHV->ErrorCodeString="Upload Cancelled by Operator";

}
//---------------------------------------------------------------------------

