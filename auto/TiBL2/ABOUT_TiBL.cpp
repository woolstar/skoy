//---------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop
#include "TiBL.h"
USEFORM("TiBL2\TiBL.cpp", frmTiBL2);
//USEFORM("TiBL2\TiBL.cpp", frmTiBL2Slave);
//USEFORM("TiBL2\TiBL.cpp", frmTiBL2Master);
//class __declspec(delphiclass, package) TfrmTiBL2Slave; extern __declspec(package) TfrmTiBL2Slave *frmTiBL2Slave;;
//class __declspec(delphiclass, package) TfrmTiBL2Master; extern __declspec(package) TfrmTiBL2Master *frmTiBL2Master;;

#include "About_TiBL.h"
//--------------------------------------------------------------------- 
#pragma resource "*.dfm"
TAboutBox_TiBL *AboutBox_TiBL;
//--------------------------------------------------------------------- 
__fastcall TAboutBox_TiBL::TAboutBox_TiBL(TComponent* AOwner)
	: TForm(AOwner)
{
		Application->CreateForm(__classid(TfrmTiBL2), &frmTiBL2Slave);
		Application->CreateForm(__classid(TfrmTiBL2), &frmTiBL2Master);

}
//--------------------------------------------------------------------- 
