//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "UserInfo.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmUserInfo *frmUserInfo;
//---------------------------------------------------------------------------
__fastcall TfrmUserInfo::TfrmUserInfo(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TfrmUserInfo::btnOKClick(TObject *Sender)
{
	Cancel = false;
	UserName = edtUserName->Text;
	this->Close();	
}
//---------------------------------------------------------------------------

void __fastcall TfrmUserInfo::btnCancelClick(TObject *Sender)
{
	Cancel = true;
	UserName = "Cancel";
	this->Close();
}
//---------------------------------------------------------------------------

