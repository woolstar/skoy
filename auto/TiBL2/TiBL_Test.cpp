//---------------------------------------------------------------------------


#pragma hdrstop

#include "TiBL_Test.h"
#include "TiBLEngine.h"
#include "MyInstruments.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

TTiBL_Test::TTiBL_Test()
{

}

TTiBL_Test::~TTiBL_Test()
{

}


void TTiBL_Test::WaitForCompletion()
{
	int retval;

	OurForm = Engine->OurTiBLForm;

	retval = Engine->WaitFor();
//	retval = Engine->ReturnValue;
	
	if(retval == 0) // 0 == Failure
	{
		Results->Status = TResults::eFail;
		Results->Text = Engine->TIBL_ErrorString;

	}
	else
		Results->Status = TResults::ePass;

	delete Engine;

}


void TTiBL_Test::LoadBL()
{
	Engine = new TTiBLEngine;

	Tibl_SerialPort = ((TSkyStreamTextComm *)Device)->SerialPort;
	Engine->TiBL_Engine_SerialPort = Tibl_SerialPort;

	if(ProgramVerb == NULL)
	{
		Application->MessageBoxA("Program Verb was not set for any TiBL classes in the test steps (Use the PROGRAMS TiBL_xxx PROGRAMS TiBL_xxx.Master (or Slave))\nThe program will now exit.","Test Steps configuration issue", MB_OK);
		exit(1);
	}

	Engine->GetFileName = ProgramVerb;  //sets the Engine's Execute "which FileName" for master or slave
	Engine->Execute_DoBootLoad = true;
	Engine->Resume();
	//returns immediately as it calls threaded code

}
