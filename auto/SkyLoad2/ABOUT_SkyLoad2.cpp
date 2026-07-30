//---------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "About_SkyLoad2.h"
//--------------------------------------------------------------------- 
#pragma resource "*.dfm"
TAboutBox_SkyLoad2 *AboutBox_SkyLoad2;
//--------------------------------------------------------------------- 
__fastcall TAboutBox_SkyLoad2::TAboutBox_SkyLoad2(TComponent* AOwner)
	: TForm(AOwner)
{
}
//---------------------------------------------------------------------
void __fastcall TAboutBox_SkyLoad2::OKButtonClick(TObject *Sender)
{
Close();	
}
//---------------------------------------------------------------------------


