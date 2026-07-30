//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "SetRxDelay.h"
#include <IniFiles.hpp>
extern unsigned int RxDelay;
extern TIniFile *IniFile;

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TRxDelayForm *RxDelayForm;
//---------------------------------------------------------------------------
__fastcall TRxDelayForm::TRxDelayForm(TComponent* Owner)
	: TForm(Owner)
{
mbxRxDelay->Text=String(RxDelay);
}
//---------------------------------------------------------------------------
void __fastcall TRxDelayForm::Button1Click(TObject *Sender)
{
RxDelay=mbxRxDelay->Text.Trim().ToInt();
IniFile->WriteInteger("SKYLOAD","RxDelay",RxDelay);
Close();
}
//---------------------------------------------------------------------------
