//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "About_TiBL.h"
#include "SysUtils.hpp"
#include "TiBLEngine.h"
#include "SerialPort.h"
#include "SetRxDelay.h"
#include <IniFiles.hpp>
#include "TiBL_Master.h"
#define TiBL_VERSION "V2.0"

#include <cstdarg>
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"

TfrmTiBL2_Master *frmTiBL2Master;
//TAboutBox_TiBL *AboutBox_TiBL;
//extern TIniFiles *ini;

//---------------------------------------------------------------------------
__fastcall TfrmTiBL2_Master::TfrmTiBL2_Master(TComponent* Owner): TForm(Owner)
{
String S;
	Master_FileName="Appl.hex";
	Slave_FileName="Appl.hex";
	SetProgress1(0.0,clYellow);
	SetProgress2(0.0,clLime);
	S=GetCurrentDir()+"\\TiBL.INI";
	IniFile= new TIniFile(S);
// Get INI values
	SerialPortNumber=IniFile->ReadInteger("COMM","Port",1);
	RxDelay=IniFile->ReadInteger("COMM","RxDelay",100);
	Master_FileName=IniFile->ReadString("MASTER","HexFile","Master.Hex");
	Slave_FileName=IniFile->ReadString("SLAVE","HexFile","Slave.Hex");
	S=IniFile->ReadString("LAYOUT","Size","NORMAL");
	if(S.UpperCase()=="BRIEF")
		BriefClick(this);
	else
		NormalClick(this);
	this->Left=IniFile->ReadInteger("LAYOUT","Left",100);
	this->Top==IniFile->ReadInteger("LAYOUT","Top",100);
//	mprintf("Window at [%u,%u]",Form1->Left,Form1->Top);
	SetCaption(); // Show file names in Form Caption

}
//---------------------------------------------------------------------------
void __fastcall TfrmTiBL2_Master::About1Click(TObject *Sender)
{
AboutBox_TiBL->Show();
}

//---------------------------------------------------------------------------
void __fastcall TfrmTiBL2_Master::SetCaption(void)
{
// Show file names in Form Caption
	this->Caption="TiBL "+String(TiBL_VERSION)
		+"  - MASTER = " +ExtractFileName(Master_FileName)
		+"  - SLAVE = " +ExtractFileName(Slave_FileName)
		+"  - PORT = " +String(SerialPortNumber);
}


//---------------------------------------------------------------------------
void __fastcall TfrmTiBL2_Master::Quit1Click(TObject *Sender)
{
	IniFile->WriteInteger("LAYOUT","Left",this->Left);
	IniFile->WriteInteger("LAYOUT","Top",this->Top);
	exit(0);
}

//---------------------------------------------------------------------------
void __fastcall TfrmTiBL2_Master::About2Click(TObject *Sender)
{
 AboutBox_TiBL->Show();
}
//---------------------------------------------------------------------------

void __fastcall TfrmTiBL2_Master::ChooseMASTERHexClick(TObject *Sender)
{
if(OpenDialog1->Execute()) {
	Master_FileName=OpenDialog1->FileName;
	SetCaption(); // Show file names in Form Caption
	IniFile->WriteString("MASTER","HexFile",Master_FileName);
	}
}
//---------------------------------------------------------------------------
void __fastcall TfrmTiBL2_Master::ChooseSLAVEHexClick(TObject *Sender)
{
 if(OpenDialog1->Execute()) {
	Slave_FileName=OpenDialog1->FileName;
	SetCaption(); // Show file names in Form Caption
	IniFile->WriteString("SLAVE","HexFile",Slave_FileName);
	}

}
//---------------------------------------------------------------------------
void TfrmTiBL2_Master::mprintf(char *format, ...) {
 String TextOut;

 va_list va;
 va_start(va, format);
 TextOut.vprintf(format, va);
 va_end();
 if(format[0]=='\r')
	this->Memo->Lines->Strings[this->Memo->Lines->Count-1]=TextOut.Delete(1,1);
 else
	this->Memo->Lines->Append(TextOut);
  Application->ProcessMessages();
}

//---------------------------------------------------------------------------
void TfrmTiBL2_Master::SetProgress1(double Fraction,TColor Color) {
int W,PW;
 PW=this->Panel1->Width-2;
 W=int(PW*Fraction);
 if(W>PW)
	W=PW;
 this->Shape1->Width=W;
 this->Shape1->Brush->Color = Color;
 this->Refresh();
 Application->ProcessMessages();
}

//---------------------------------------------------------------------------
void TfrmTiBL2_Master::SetProgress2(double Fraction,TColor Color) {
int W,PW;
 PW=this->Panel1->Width-2;
 W=int(PW*Fraction);
 if(W>PW)
	W=PW;
 this->Shape2->Width=W;
 this->Shape2->Brush->Color = Color;
 this->Refresh();
 Application->ProcessMessages();
}

//---------------------------------------------------------------------------
void __fastcall TfrmTiBL2_Master::btProgram_MasterClick(TObject *Sender)
{

if(btProgram_Master->Caption.AnsiCompare("PROGRAM MASTER")) {
	btProgram_Master->Caption="ABORT";
	btProgram_Slave->Enabled=false;
	this->Memo->Lines->Clear();
	mprintf("PROGRAMMING MASTER");
	Success = Engine->DoTI_BootLoad(Master_FileName.c_str(),RxDelay); // filename,port,RxDelay
	btProgram_Master->Caption="PROGRAM MASTER";
	btProgram_Slave->Enabled=true;
}
else if(btProgram_Master->Caption=="ABORT") {
	Engine->AbortTI_BootLoad();
	btProgram_Master->Caption="PROGRAM MASTER";
	btProgram_Slave->Enabled=true;
}
}
//---------------------------------------------------------------------------

void __fastcall TfrmTiBL2_Master::btProgram_SlaveClick(TObject *Sender)
{
if(btProgram_Slave->Caption=="PROGRAM SLAVE") {
	btProgram_Slave->Caption="ABORT";
	btProgram_Master->Enabled=false;
	this->Memo->Lines->Clear();
	mprintf("PROGRAMMING SLAVE");
	Success = Engine->DoTI_BootLoad(Slave_FileName.c_str(),RxDelay); // filename,port,RxDelay
	btProgram_Slave->Caption="PROGRAM SLAVE";
	btProgram_Master->Enabled=true;
}
else if(btProgram_Slave->Caption=="ABORT") {
	Engine->AbortTI_BootLoad();
	btProgram_Slave->Caption="PROGRAM SLAVE";
	btProgram_Master->Enabled=true;
}

}
//---------------------------------------------------------------------------
void __fastcall TfrmTiBL2_Master::BriefClick(TObject *Sender)
{
Memo->Visible=false;
Height=131;
IniFile->WriteString("LAYOUT","Size","BRIEF");
}
//---------------------------------------------------------------------------
void __fastcall TfrmTiBL2_Master::NormalClick(TObject *Sender)
{
Memo->Visible=true;
Height=530;
IniFile->WriteString("LAYOUT","Size","NORMAL");
}
//---------------------------------------------------------------------------


void __fastcall TfrmTiBL2_Master::SelectSerial1Click(TObject *Sender)
{
#if 0
// Setup Radio Group Display of Ports
PortSelectForm->Setup();
// Choose Port
PortSelectForm->Show();
// Save selected port to IniFile
IniFile->WriteInteger("COMM","Port",SerialPortNumber);
SetCaption(); // Show file names in Form Caption
#endif
}
//---------------------------------------------------------------------------

void __fastcall TfrmTiBL2_Master::FormMouseUp(TObject *Sender, TMouseButton Button,
	  TShiftState Shift, int X, int Y)
{
 // Save Position (not size)
	IniFile->WriteInteger("LAYOUT","Left",this->Left);
	IniFile->WriteInteger("LAYOUT","Top",this->Top);

}
//---------------------------------------------------------------------------

void __fastcall TfrmTiBL2_Master::FormResize(TObject *Sender)
{
 // Save Position (not size)
	IniFile->WriteInteger("LAYOUT","Left",this->Left);
	IniFile->WriteInteger("LAYOUT","Top",this->Top);

}
//---------------------------------------------------------------------------

void __fastcall TfrmTiBL2_Master::SetRxDelay1Click(TObject *Sender)
{
//RxDelayForm->Show();
}
//---------------------------------------------------------------------------

void __fastcall TfrmTiBL2_Master::FormShow(TObject *Sender)
{
	static int LastLeft = 0;
	static int LastTop = 0;
	static int LastWidth = 0;

	if(Sender == NULL)
	{
		LastLeft = 0;
		LastTop = 0;
		LastWidth = 0;
        return;
	}

	if(LastWidth == 0)
	{
		LastWidth = Width;
		LastTop = Top;
		LastLeft = Left;
	}
	else
	{
		Top = LastTop;
		Left = LastLeft + LastWidth;

	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmTiBL2_Master::FormClose(TObject *Sender, TCloseAction &Action)
{
	FormShow(NULL);
}
//---------------------------------------------------------------------------


