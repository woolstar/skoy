//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "SerialSelect.h"
#include "serialport.h"
#include <IniFiles.hpp>
#include "SkyLoad.h"

unsigned int SerialPortNumber;
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TPortSelectForm *PortSelectForm;
TSerialPortList *SerialPortList;
extern TIniFile *IniFile;

//---------------------------------------------------------------------------
__fastcall TPortSelectForm::TPortSelectForm(TComponent* Owner)
	: TForm(Owner)
{

}
//---------------------------------------------------------------------------
void __fastcall TPortSelectForm::Setup(void)
{
 // Get list of available serial ports
 SerialPortList=new TSerialPortList;
 String S;
 unsigned int PortNum;

 // Set form and radio group height
 RadioGroup1->Height= 40+(30*SerialPortList->Count);
 PortSelectForm->Height=RadioGroup1->Height+70;
 if(PortSelectForm->Height>400)
	 PortSelectForm->Height=400; // let it scroll
// Populate Radio Group
  RadioGroup1->Items->Clear();
  for (int i=0; i < SerialPortList->Count ; i++)
  {
	PortNum=*(unsigned int*)SerialPortList->Items[i];
	S.printf("COM%d", PortNum);
	RadioGroup1->Items->Add(S);
	if(PortNum==SerialPortNumber)
		RadioGroup1->ItemIndex=i; // set button on current chosen port
  }

}

void __fastcall TPortSelectForm::btOKClick(TObject *Sender)
{
int Index=RadioGroup1->ItemIndex;
SerialPortNumber=*(int*)SerialPortList->Items[Index];
delete SerialPortList;
Close();
// Save selected port to IniFile
IniFile->WriteInteger("COMM","Port",SerialPortNumber);
Form1->SetCaption(); // Show file names in Form Caption

}
//---------------------------------------------------------------------------

