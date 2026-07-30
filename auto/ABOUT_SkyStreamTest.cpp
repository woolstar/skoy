//---------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "ABOUT_SkyStreamTest.h"
#include "frmTestExec.h"

//---------------------------------------------------------------------
#pragma resource "*.dfm"
TAboutBox_SkystreamTest *AboutBox_SkystreamTest;
//---------------------------------------------------------------------
__fastcall TAboutBox_SkystreamTest::TAboutBox_SkystreamTest(TComponent* AOwner)
	: TForm(AOwner)
{
	Version->Caption = "Version " VERSION;
	VersionL = atof(VERSION);
}
//---------------------------------------------------------------------

 
