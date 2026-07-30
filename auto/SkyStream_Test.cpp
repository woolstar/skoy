///////////////////////////////////////////////////////////////////////////////
///\file SkyStream_Test.cpp
///
///\author -Rob Wills- 2006 & Modified by Jim Fraser 2008
///
///\brief Provides the main startup testing the SkyStream Inverter Board
///
///
///\b TODO:
///
///
/// Code compiles under Borland Developer Studio 2006 compiler.
///
/// Copyright (c) 2006-2008 SWWP    All Rights Reserved.
///////////////////////////////////////////////////////////////////////////////
///\mainpage
/// This is the Skystream 3.7 Power Inveter Test Rig Software.
/// This test rig uses an Aligent 34970A Data Acquisition Unit with two plugin modules:
///- Slot 100 is Top Slot: Agilent 34901A is a 20 Channel Multiplexer
///- Slot 200 is Middle Slot: Agilent 34907A is a Multifunction Module DIO/Totalizer/DAC
///- Slot 300 is Bottom Slot: Not Used
///
/// The Aligent 34970A is connected to a RS232 serial port (COM3) at at 9600 Baud, None, 8 bits, Flow None
//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
USEFORM("DUTBarCode.cpp", frmDUTSerial);
USEFORM("..\testexec\frmTestExec.cpp", frmTestExecutive);
USEFORM("..\testexec\UserInfo.cpp", frmUserInfo);
USEFORM("TiBL2\ABOUT_TiBL.cpp", AboutBox_TiBL);
USEFORM("SkyLoad2\ABOUT_SkyLoad2.cpp", AboutBox_SkyLoad2);
USEFORM("ABOUT_SkyStreamTest.cpp", AboutBox_SkystreamTest);
USEFORM("SkyLoad2\HowToUse.cpp", HowToUseForm);
USEFORM("SkyLoad2\SkyLoad.cpp", frmSkyLoad2);
USEFORM("TiBL2\TiBL.cpp", frmTiBL2);
//---------------------------------------------------------------------------
WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	try
	{
		Application->Initialize();
		Application->CreateForm(__classid(TfrmTestExecutive), &frmTestExecutive);
		Application->CreateForm(__classid(TfrmDUTSerial), &frmDUTSerial);
		Application->CreateForm(__classid(TfrmUserInfo), &frmUserInfo);
		Application->CreateForm(__classid(TAboutBox_SkystreamTest), &AboutBox_SkystreamTest);
		Application->CreateForm(__classid(TAboutBox_TiBL), &AboutBox_TiBL);
		Application->CreateForm(__classid(TfrmSkyLoad2), &frmSkyLoad2);
		Application->CreateForm(__classid(TAboutBox_SkyLoad2), &AboutBox_SkyLoad2);
		Application->CreateForm(__classid(THowToUseForm), &HowToUseForm);
		Application->Run();
	}
	catch (Exception &exception)
	{
		Application->ShowException(&exception);
	}
	return 0;
}
//---------------------------------------------------------------------------
