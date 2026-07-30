//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "SerialSelect.h"
#include "serialport.h"
unsigned int SerialPortNumber;
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TPortSelectForm *PortSelectForm;
TSerialPortList *SerialPortList;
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
 int PortNum;

 // Set form and radio group height
 RadioGroup1->Height= 40+(30*SerialPortList->Count);
 PortSelectForm->Height=RadioGroup1->Height+70;
 if(PortSelectForm->Height>400)
	 PortSelectForm->Height=400; // let it scroll
// Populate Radio Group
  RadioGroup1->Items->Clear();
  for (int i=0; i < SerialPortList->Count ; i++)
  {
	PortNum=*(int*)SerialPortList->Items[i];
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
}
//---------------------------------------------------------------------------

