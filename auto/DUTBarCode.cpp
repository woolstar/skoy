//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "DUTBarCode.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmDUTSerial *frmDUTSerial;
//---------------------------------------------------------------------------
__fastcall TfrmDUTSerial::TfrmDUTSerial(TComponent* Owner)
	: TForm(Owner)
{
		//for debug purposes when the ini file prevents pop ups for SN and user info...
//		SerialNumber = "987623071234";
		SerialNumber = "760137080000";
		DUTSN_ProductCode = SerialNumber.SubString(1,4);
		DUTSN_WorkWeek = SerialNumber.SubString(5,2);
		DUTSN_Year = SerialNumber.SubString(7,2);
		DUTSN_SequenceNumber = SerialNumber.SubString(9,4);

}
//---------------------------------------------------------------------------
void __fastcall TfrmDUTSerial::btnCancelClick(TObject *Sender)
{
	Cancel = true;
	SerialNumber = "Cancel";
	this->Close();
}
//---------------------------------------------------------------------------

void __fastcall TfrmDUTSerial::FormShow(TObject *Sender)
{
// 	medtSerialNumber->Text = "0000";
	medtSerialNumber->SetFocus();
	medtSerialNumber->SelStart = 0;
	medtSerialNumber->SelLength = 0;

}
//---------------------------------------------------------------------------

void __fastcall TfrmDUTSerial::medtSerialNumberChange(TObject *Sender)
{
//	String NormText = medtSerialNumber->Text.Trim();
//	if(	NormText.Length() >= 9)
//	{
//		Cancel = false;
//		SerialNumber = medtSerialNumber->Text;
//		this->Close();
//	}

}
//---------------------------------------------------------------------------


void __fastcall TfrmDUTSerial::btnOKClick(TObject *Sender)
{
	String NormText = medtSerialNumber->Text.Trim();
	if(	NormText.Length() >= 9)
	{
		Cancel = false;
		SerialNumber = medtSerialNumber->Text;
		DUTSN_ProductCode = SerialNumber.SubString(1,4);
		DUTSN_WorkWeek = SerialNumber.SubString(5,2);
		DUTSN_Year = SerialNumber.SubString(7,2);
		DUTSN_SequenceNumber = SerialNumber.SubString(9,4);
		this->Close();
	}

}
//---------------------------------------------------------------------------

