//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "SetRxDelay.h"
#include <IniFiles.hpp>
//extern unsigned int RxDelay;
//extern TIniFile *IniFile;

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TRxDelayForm *RxDelayForm;
//---------------------------------------------------------------------------
__fastcall TRxDelayForm::TRxDelayForm(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TRxDelayForm::Button1Click(TObject *Sender)
{
OurTiBLForm->RxDelay=bxRxDelay->Text.ToInt();
OurTiBLForm->IniFile->WriteInteger("COMM","RxDelay",OurTiBLForm->RxDelay);
Close();
}
//---------------------------------------------------------------------------
void __fastcall TRxDelayForm::FormShow(TObject *Sender)
{
bxRxDelay->Text=String(OurTiBLForm->RxDelay);

}
//---------------------------------------------------------------------------

