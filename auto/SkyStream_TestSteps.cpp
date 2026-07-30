///////////////////////////////////////////////////////////////////////////////
///\file SkyStream_TestSteps.cpp Version 1.5.7
///
///\author -Rob Wills- 2006 & Modified by Jim Fraser 2008
///
///\brief Provides the detailed Test Steps for testing the SkyStream Inverter Board
///
///
/// TODO:
///
///
/// Code compiles under Borland Developer Studio 2006 compiler.
///
/// Copyright (c) 2006-2008 SWWP    All Rights Reserved.
///////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "SkyStream_TestSteps.h"
#include "DUTBarCode.h"
#include "SIPCmds.h"
//---------------------------------------------------------------------------

#pragma package(smart_init)

#include "HP34970A_Driver.h"
#include "SkyStreamTextComm.h"
#include "DateUtils.hpp"
#include "SerialPort.h"
#include "DUTBarCode.h"
#include "UserInfo.h"
#include "Sip.h"
#include "FlashLoad.h"
#include "Flash4Load.h"
#include "Access.h"
#include "daytime.h"
#include "SIPComm.h"  //includes manufacturer data structs and functions


CSerialPort		*SerialPort;
extern CSerialPort *SIP_SerialPort;
extern String Load_FileName; //Skyload for both tester skyload app and second release skyload app
//ini file stuff
TIniFile *ini;

bool CableVersion = false;              ///< Selects which version of tests to run

//---------------------------------------------------------------------------

#define CURRENT_MASTER_SW_VERSION_L 	111L //Updated by JDF, was 102L

#define CURRENT_SLAVE_SW_VERSION_L 		1003L

//this function exists for re-init serial port after a boot load changes the baud
void Skystream3_7_Test::init_SkyStreamMaster()
{
	bool status = true;
	int ComNumber = ini->ReadInteger("SkyStreamMaster", "COMPORT", 4);

//	SkystreamMaster->SerialPort->ComNumber = 4;
//     SkystreamMaster->SerialPort->Baud = 19200;
//     SkystreamMaster->SerialPort->Parity = CSerialPort::NoParity;
//     SkystreamMaster->SerialPort->StopBits = CSerialPort::OneStopBit;
//     SkystreamMaster->SerialPort->FlowControl = CSerialPort::NoFlowControl;
//     SkystreamMaster->SerialPort->DataBits = 8;

	if(!Simulate)
	  status = SkystreamMaster->SerialPort->Open(ComNumber,19200);

	if (!status) {
//	  Results.Status = TResults::eError;
	RESULTS_PRINTF("Failed to open  SkyStream Master COM port: %d", ComNumber);
	RETURN_ERROR;
	}
}

//this function exists for re-init serial port after a boot load changes the baud
void Skystream3_7_Test::init_SkyStreamSlave()
{
	bool status = true;
	int ComNumber = ini->ReadInteger("SkyStreamSlave", "COMPORT", 5);
//	SkystreamSlave->SerialPort->ComNumber =
//	SkystreamSlave->SerialPort->Baud = 19200;
//	SkystreamSlave->SerialPort->Parity = CSerialPort::NoParity;
//	SkystreamSlave->SerialPort->StopBits = CSerialPort::OneStopBit;
//	SkystreamSlave->SerialPort->FlowControl = CSerialPort::NoFlowControl;
//	SkystreamSlave->SerialPort->DataBits = 8;

	if(!Simulate)
	  status = SkystreamSlave->SerialPort->Open(ComNumber, 19200);

	if (!status) {
	  RESULTS_PRINTF("Failed to open  SkyStream Slave COM port: %d", ComNumber);
	  RETURN_ERROR;
	}

}

Skystream3_7_Test::Skystream3_7_Test()
{
	Simulate = false;
	this->Name = "SkyStream 3.7 Tester";

	//create a new reporting module...
	Reporting = new TSkyStream3_7_Reporting(this);

	//create all the objects that will be free'd in the final end test step...
	HP34970A = new THP34970A();
	SkystreamMaster = new TSkyStreamTextComm();
	SkystreamSlave = new TSkyStreamTextComm();

	//set up logging and ini parameters
	ini = new TIniFile( ChangeFileExt( Application->ExeName, ".INI" ) );

	// set the global serial port for the global apps (calibration, skybootload, SIP stuff etc. as compiled into global space for this test)
	::SerialPort = SkystreamMaster->SerialPort;
	::SIP_SerialPort = SkystreamMaster->SerialPort;

	//parameters to measure on the HP34970A (usually voltages, but can be frequency)
	//when starting a Parameter description chain like below, always start the chain off with PARAM(...)
	PARAM(VCC)	 USES_DRIVER_INSTANCE HP34970A;	VCC.SetRoutingInFixture(eVCC, eMUX_CONTROL1, eHP34970A_VM_VTYPE_DC);
	PARAM(VCC3)	 USES_DRIVER_INSTANCE HP34970A;	VCC3.SetRoutingInFixture(eVCC3, eMUX_CONTROL1, eHP34970A_VM_VTYPE_DC);
	PARAM(VNEG)	 USES_DRIVER_INSTANCE HP34970A;	VNEG.SetRoutingInFixture(eVNEG, eMUX_CONTROL1, eHP34970A_VM_VTYPE_DC);
	PARAM(VPOS)	 USES_DRIVER_INSTANCE HP34970A;	VPOS.SetRoutingInFixture(eVPOS, eMUX_CONTROL1, eHP34970A_VM_VTYPE_DC);
	PARAM(VANEG)	 USES_DRIVER_INSTANCE HP34970A;	VANEG.SetRoutingInFixture(eVANEG, eMUX_CONTROL1, eHP34970A_VM_VTYPE_DC);
	PARAM(VAPOS)	 USES_DRIVER_INSTANCE HP34970A;	VAPOS.SetRoutingInFixture(eVAPOS, eMUX_CONTROL1, eHP34970A_VM_VTYPE_DC);
	PARAM(VREF)	 USES_DRIVER_INSTANCE HP34970A;	VREF.SetRoutingInFixture(eVREF, eMUX_CONTROL1, eHP34970A_VM_VTYPE_DC);
	PARAM(SVREF)	 USES_DRIVER_INSTANCE HP34970A;	SVREF.SetRoutingInFixture(eSVREF, eMUX_CONTROL1, eHP34970A_VM_VTYPE_DC);
	PARAM(VREFH)	 USES_DRIVER_INSTANCE HP34970A;	VREFH.SetRoutingInFixture(eVREFH, eMUX_CONTROL1, eHP34970A_VM_VTYPE_DC);
	PARAM(VDRV)	 USES_DRIVER_INSTANCE HP34970A;	VDRV.SetRoutingInFixture(eVDRV, eMUX_CONTROL1, eHP34970A_VM_VTYPE_DC);
	PARAM(V_Q8G)	 USES_DRIVER_INSTANCE HP34970A;	V_Q8G.SetRoutingInFixture(eV_Q8G, eMUX_BOOST, eHP34970A_VM_VTYPE_DC);
	PARAM(V_Q9G)	 USES_DRIVER_INSTANCE HP34970A;	V_Q9G.SetRoutingInFixture(eV_Q9G, eMUX_BOOST, eHP34970A_VM_VTYPE_DC);
	PARAM(G2)	 	 USES_DRIVER_INSTANCE HP34970A;	G2.SetRoutingInFixture(eG2, eMUX_DC, eHP34970A_VM_VTYPE_DC);
	PARAM(G3)	 	 USES_DRIVER_INSTANCE HP34970A;	G3.SetRoutingInFixture(eG3, eMUX_DC, eHP34970A_VM_VTYPE_DC);
	PARAM(G4)	 	 USES_DRIVER_INSTANCE HP34970A;	G4.SetRoutingInFixture(eG4, eMUX_DC, eHP34970A_VM_VTYPE_DC);
	PARAM(G5)	 	 USES_DRIVER_INSTANCE HP34970A;	G5.SetRoutingInFixture(eG5, eMUX_DC, eHP34970A_VM_VTYPE_DC);
	PARAM(VDCL)	 USES_DRIVER_INSTANCE HP34970A;	VDCL.SetRoutingInFixture(eVDCL, eMUX_DC, eHP34970A_VM_VTYPE_DC);
	PARAM(VPS)	 USES_DRIVER_INSTANCE HP34970A;	VPS.SetRoutingInFixture(eVPS, eMUX_DC, eHP34970A_VM_VTYPE_DC);
	PARAM(V_COMM)	 USES_DRIVER_INSTANCE HP34970A;	V_COMM.SetRoutingInFixture(eNONE, eV_COMM, eHP34970A_VM_VTYPE_DC);
	PARAM(V_DC_SUP) USES_DRIVER_INSTANCE HP34970A;	V_DC_SUP.SetRoutingInFixture(eNONE, eV_DC_SUP, eHP34970A_VM_VTYPE_DC);
	PARAM(V_RECT)	 USES_DRIVER_INSTANCE HP34970A;	V_RECT.SetRoutingInFixture(eNONE, eV_RECT, eHP34970A_VM_VTYPE_DC);
	PARAM(I_DC_SUP) USES_DRIVER_INSTANCE HP34970A;	I_DC_SUP.SetRoutingInFixture(eNONE, eI_DC_SUP, eHP34970A_VM_VTYPE_DC);
	PARAM(V_LINE1)	 USES_DRIVER_INSTANCE HP34970A;	V_LINE1.SetRoutingInFixture(eNONE, eV_LINE1, eHP34970A_VM_VTYPE_AC);
	PARAM(V_LINE2)	 USES_DRIVER_INSTANCE HP34970A;	V_LINE2.SetRoutingInFixture(eNONE, eV_LINE2, eHP34970A_VM_VTYPE_AC);
	PARAM(RB1)	 USES_DRIVER_INSTANCE HP34970A;	RB1.SetRoutingInFixture(eRB1, eMUX_CONTROL1, eHP34970A_VM_VTYPE_DC);
	PARAM(RB2)	 USES_DRIVER_INSTANCE HP34970A;	RB2.SetRoutingInFixture(eRB2, eMUX_CONTROL1, eHP34970A_VM_VTYPE_DC);
	PARAM(RB3)	 USES_DRIVER_INSTANCE HP34970A;	RB3.SetRoutingInFixture(eRB3, eMUX_CONTROL1, eHP34970A_VM_VTYPE_DC);

	PARAM(SkystreamMasterNumber) USES_DRIVER_INSTANCE SkystreamMaster;
	PARAM(SkystreamMasterString) USES_DRIVER_INSTANCE SkystreamMaster;

	//bits on the DIO
	PARAM(SUB_MUX0) 	USES_DRIVER_INSTANCE HP34970A;	SUB_MUX0  	IS_ON_BYTE(0); 	SUB_MUX0 	IS_BIT(0); 	SUB_MUX0  	HAS_BIT_POLARITY ACTIVE_HIGH;
	PARAM(SUB_MUX1) 	USES_DRIVER_INSTANCE HP34970A;	SUB_MUX1   	IS_ON_BYTE(0); 	SUB_MUX1 	IS_BIT(1); 	SUB_MUX1  	HAS_BIT_POLARITY ACTIVE_HIGH;
	PARAM(SUB_MUX2) 	USES_DRIVER_INSTANCE HP34970A;	SUB_MUX2   	IS_ON_BYTE(0); 	SUB_MUX2 	IS_BIT(2); 	SUB_MUX2  	HAS_BIT_POLARITY ACTIVE_HIGH;
	PARAM(SUB_MUX3) 	USES_DRIVER_INSTANCE HP34970A;	SUB_MUX3   	IS_ON_BYTE(0); 	SUB_MUX3 	IS_BIT(3); 	SUB_MUX3  	HAS_BIT_POLARITY ACTIVE_HIGH;
	PARAM(SUB_MUX4) 	USES_DRIVER_INSTANCE HP34970A;	SUB_MUX4   	IS_ON_BYTE(0); 	SUB_MUX4 	IS_BIT(4); 	SUB_MUX4  	HAS_BIT_POLARITY ACTIVE_HIGH;
	PARAM(SUB_MUX5) 	USES_DRIVER_INSTANCE HP34970A;	SUB_MUX5   	IS_ON_BYTE(0); 	SUB_MUX5 	IS_BIT(5); 	SUB_MUX5  	HAS_BIT_POLARITY ACTIVE_HIGH;
	PARAM(CT_ENA) 		USES_DRIVER_INSTANCE HP34970A;	CT_ENA 	   	IS_ON_BYTE(0); 	CT_ENA 	IS_BIT(6); 	CT_ENA     	HAS_BIT_POLARITY ACTIVE_LOW;
	PARAM(VMUX_ENA) 	USES_DRIVER_INSTANCE HP34970A;	VMUX_ENA   	IS_ON_BYTE(0); 	VMUX_ENA 	IS_BIT(7); 	VMUX_ENA  	HAS_BIT_POLARITY ACTIVE_LOW;
	PARAM(DC_ENA) 		USES_DRIVER_INSTANCE HP34970A;	DC_ENA  	     IS_ON_BYTE(1); 	DC_ENA   	IS_BIT(0); 	DC_ENA 		HAS_BIT_POLARITY ACTIVE_LOW;
	PARAM(ALT_DC) 		USES_DRIVER_INSTANCE HP34970A;	ALT_DC 	   	IS_ON_BYTE(1); 	ALT_DC 	IS_BIT(1); 	ALT_DC     	HAS_BIT_POLARITY ACTIVE_LOW;
	PARAM(GRID_ENA) 	USES_DRIVER_INSTANCE HP34970A;	GRID_ENA   	IS_ON_BYTE(1); 	GRID_ENA 	IS_BIT(2); 	GRID_ENA  	HAS_BIT_POLARITY ACTIVE_LOW;
	PARAM(BOOT) 		USES_DRIVER_INSTANCE HP34970A;	BOOT    	     IS_ON_BYTE(1); 	BOOT     	IS_BIT(4); 	BOOT  		HAS_BIT_POLARITY ACTIVE_LOW;
	PARAM(RESET) 		USES_DRIVER_INSTANCE HP34970A;	RESET     	IS_ON_BYTE(1); 	RESET  	IS_BIT(5); 	RESET      	HAS_BIT_POLARITY ACTIVE_LOW;

	//TI Boot Loader

	PARAM(TiBL_Master)  USES_DRIVER_INSTANCE SkystreamMaster; TiBL_Master PROGRAMS TiBL_Master.Master;
	PARAM(TiBL_Slave)   USES_DRIVER_INSTANCE SkystreamSlave;  TiBL_Slave PROGRAMS TiBL_Slave.Slave;

	//set the event callback for executive initializing...
	OnInitializeExecutive = ExecutiveInitialize; // in this class
	if(ini->ReadBool("System","GatherSN",false))
		OnGatherUserAndDUTInfo = GetDUTAndUserInfo; //also a function in this class

	if(ini->ReadBool("System","CableVersion",false))
		CableVersion = True;

	for (int x=0; x <= ParamCount(); x++)
	{
//	    ShowMessage(ParamStr(x));
	    if (ParamStr(x).UpperCase() == "/CABLE") {
			CableVersion = True;
	    }
	    if (ParamStr(x).UpperCase() == "/POGO") {
			CableVersion = False;
	    }
	}

	//Register your test steps here...  For dependencies, use None for no dependency
	//Note that tests will run in order that they are registered...

//ex: REGISTER_TEST_STEP(Test_Step_Name, 		   Test_Step_Pointer,     bool Critical, String Dependency, 		bool Skip)  // no comma at the end of this macro
	REGISTER_TEST_STEP("Initialize Instruments", InitializeInstruments, true,  		 "None",                    false)

	REGISTER_TEST_STEP("DC Power Supply",        DCPowerSupply,         false, 		 "Initialize Instruments",  false)
	REGISTER_TEST_STEP("Power Supply Check",     PowerSupplyCheck,      false, 		 "Initialize Instruments",  false)

	REGISTER_TEST_STEP("TI Boot Loader",  BootLoaders,      false, 		 "None",      				false)
	REGISTER_TEST_STEP("Sky Boot Load",          SkyBootLoader,         false, 		 "None",      				false)
	if (!CableVersion) REGISTER_TEST_STEP("Gate Drive",             GateDrive,             false, 		 "None",      				false)
//	REGISTER_TEST_STEP("Gate Drive",             GateDrive,             false, 		 "None",      				false)
	REGISTER_TEST_STEP("Upload Setpoints",       UploadSetpoints,       false, 		 "None",      				false)
	REGISTER_TEST_STEP("Calibrations",           Calibrations,          false, 		 "None",      				false)
//	REGISTER_TEST_STEP("Set MFG Data",           SetMFGData,            false, 		 "None",      				true)
	REGISTER_TEST_STEP("Startup",                Startup,               false, 		 "None",      				false)
	REGISTER_TEST_STEP("Grid Test",              GridTest,              false, 		 "Power Supply Check",      	false)
//	REGISTER_TEST_STEP("Final Sky Boot Load",    FinalSkyBootLoader,    false, 		 "None",      				true)
	REGISTER_TEST_STEP("Upload Burn-In Setpoints", BurninSetpoints, 	   false,    	 	 "None",					false)

	REGISTER_TEST_STEP("End Test",               EndTest,               true,  		 "None",					false)
}

void Skystream3_7_Test::GetDUTAndUserInfo()
{
	 frmDUTSerial->ShowModal();
	 if(frmDUTSerial->Cancel)
	  return;

	 frmUserInfo->ShowModal();
	 if(frmUserInfo->Cancel)
	  return;
}

// pure abstract function that must be written to appease TTestSuite
// This is called by the test executive before running the first test step to set up reporting
void Skystream3_7_Test::InitReporting()
{
	TDateTime TimeNow;
	TDateTime WeekBeginning_Date;

	//calculate dates and times to make files and folders for data storage
	TimeNow = Now();

	//set up the reporting
	Reporting->DataDirectoryPath  =  ini->ReadString( "Paths", "DataDirectory", GetCurrentDir());
	WeekBeginning_Date = EncodeDateWeek(YearOf(TimeNow),
					 WeekOf(TimeNow),
					 DayMonday);
	Reporting->FolderName = Reporting->DataDirectoryPath + "\\" + ChangeFileExt(  ExtractFileName(Application->ExeName), "_" ) + FormatDateTime("yyyymmdd",WeekBeginning_Date);

	Reporting->DataFileName = Reporting->FolderName + "\\" + SerialNumber + FormatDateTime("yyyymmddhhmmss", TimeNow) + ".csv";
	Reporting->LogFileName = Reporting->FolderName + "\\" + SerialNumber + FormatDateTime("yyyymmddhhmmss", TimeNow) + ".txt";
	SetPointSaveFileName = Reporting->FolderName + "\\" + SerialNumber + FormatDateTime("yyyymmddhhmmss", TimeNow) + "_SetpointSave" + ".csv";

	Reporting->Initialize();
}

//this is set as the callback for the executive initializing (upon running the programme)
void Skystream3_7_Test::ExecutiveInitialize()
{
	InitializeInstruments();
}

//-----------------------------  Test Steps implementation ---------------------------
///\brief Initialize Instruments - the Aligent 34970A Data Acquisition Unit
///  This test section initializes the Aligent 34970A Data Acquisition Unit and
///  turn off all DIO outputs which turns off all power to the inverter board and opens the boot and reset jumpers.
///
TEST_STEP Skystream3_7_Test::InitializeInstruments()
{

	ViStatus status;
	String MessageText = "";

	if(CableVersion) frmTestExecutive->lblTestList->Caption = "List of Tests for Cable Version";
	if(!CableVersion) frmTestExecutive->lblTestList->Caption = "List of Tests for Pogo Pin Version";

	//setup the skystream drivers
	init_SkyStreamMaster(); RETURN_IF_ERROR;
	init_SkyStreamSlave();  RETURN_IF_ERROR;

	InitSIP();

	//setup the agilent driver
	int HP_ComNumber = ini->ReadInteger("HP34970A", "COMPORT", 3);
//	HP34970A->ComNumber = ini->ReadInteger("HP34970A", "COMPORT", 3);
//	HP34970A->DataBits = 8;
//	HP34970A->Parity = CSerialPort::NoParity;
//	HP34970A->Baud = 9600;
//	HP34970A->StopBits = CSerialPort::OneStopBit;
//	HP34970A->FlowControl = CSerialPort::NoFlowControl;

	if(!Simulate)
	{
	  HP34970A->HP_SerialPort->Open(HP_ComNumber, 9600);
	  HP34970A->HP_SerialPort->Flush();
	  status = HP34970A->Init();
	  if(status != VI_SUCCESS)
	  {
		  String Message;
		  HP34970A->ErrorMessage(status, Message);
		  RESULTS_PRINTF("Initialize routine failed for HP34970A on COM %d: %s: Please check power and connections.", HP_ComNumber, Message.c_str());
		  RETURN_ERROR;
	  }
	}


	//initialisation of the DIO bits...
	//note, all bits are normalised to ON and OFF
	//(Active Low bits are automatically normalised to ON = 0 and OFF = 1;
	//Likewise, for Active High bits, ON = 1 and OFF = 0)

	//Always use ON or OFF for these bits
	//as there is additional functionality in ON and OFF
	DC_ENA = OFF;
	CT_ENA = OFF;
	VMUX_ENA = OFF;
	ALT_DC = OFF;
	GRID_ENA = OFF;
	BOOT = OFF;
	RESET = OFF;

	//we've made it...

	RETURN_PASS;
}


TEST_STEP Skystream3_7_Test::DCPowerSupply()
{
	SubStep(1.1, "CHECK: Measured Input DC Supply when off");
	Log(Results.CurrentSubStepTitle);
	Measure(I_DC_SUP);
	IS I_DC_SUP WITHIN_RANGE(-0.02, 0.02); DBLog(I_DC_SUP); RETURN_IF_NOT;

	DC_ENA = ON;
	TestWait(3000);

	SubStep(1.2, "CHECK: Measured Input DC Supply when on");
	Log(Results.CurrentSubStepTitle);
	Measure(V_DC_SUP);
	IS V_DC_SUP WITHIN_RANGE(140, 185); DBLog(V_DC_SUP); RETURN_IF_NOT;    // JDF (Jan, 27,2008) Was 140, 175

	Measure(I_DC_SUP);
	IS I_DC_SUP WITHIN_RANGE(-0.02, 0.1); DBLog(I_DC_SUP); RETURN_IF_NOT;

	RETURN_PASS;
}

TEST_STEP Skystream3_7_Test::PowerSupplyCheck()
{

	CT_ENA = OFF;
	DC_ENA = ON;

	SubStep(2, "CHECK: Measured Inverter's Supplies when ON");
	Log(Results.CurrentSubStepTitle);
	Measure(VCC);
	IS VCC WITHIN_RANGE(4.5,	5.5); DBLog(VCC); RETURN_IF_NOT;

	Measure(VCC3);
	IS VCC3 WITHIN_RANGE(3.2, 3.4); DBLog(VCC3); RETURN_IF_NOT;

  if (CableVersion) {
	Measure(VREF);
	IS VREF WITHIN_RANGE(2.90, 3.10); DBLog(VREF); RETURN_IF_NOT;
  }

  if (!CableVersion) {
	Measure(VREF);
	IS VREF WITHIN_RANGE(2.95, 3.05); DBLog(VREF); RETURN_IF_NOT;

	Measure(VNEG);
	IS VNEG WITHIN_RANGE(-18, -13); DBLog(VNEG); RETURN_IF_NOT;	//FEH mod

	Measure(VPOS);
	IS VPOS WITHIN_RANGE(13, 18); DBLog(VPOS); RETURN_IF_NOT;	//FEH mod

	Measure(VANEG);
	IS VANEG WITHIN_RANGE(-5.5, -4.5); DBLog(VANEG); RETURN_IF_NOT;

	Measure(VAPOS);
	IS VAPOS WITHIN_RANGE(4.5, 5.5); DBLog(VAPOS); RETURN_IF_NOT;

	Measure(SVREF);
	IS SVREF WITHIN_RANGE(2.95, 3.05); DBLog(SVREF); RETURN_IF_NOT;

	Measure(VREFH);
	IS VREFH WITHIN_RANGE(0.120, 0.160); DBLog(VREFH); RETURN_IF_NOT;	//FEH mod

	Measure(VDRV);
	IS VDRV WITHIN_RANGE(13,	18); DBLog(VDRV); RETURN_IF_NOT;	//FEH mod
  }

	Measure(V_COMM);
	IS V_COMM WITHIN_RANGE(4.5, 6.1); DBLog(V_COMM); RETURN_IF_NOT;
	DC_ENA = OFF;
	RETURN_PASS;

}

extern 	String AppPath;
extern TFlashLoad *FlashLoad;
extern TFlashLoad *Flash4Load;
TEST_STEP Skystream3_7_Test::BootLoaders()
{
	String AppPath;

#if 0
	int answer;

	BOOT = OFF;
	RESET = OFF;
	DC_ENA = ON;
	TestWait(2000);
	SkystreamMasterString.Command = "\n";
	TestWait(2000);
	Fetch(SkystreamMasterString);

//	SubStep(4.1, "CHECK: Master DSP Software Version");
	SkystreamMasterNumber.Command = "OP 0\n";
	SkystreamMasterNumber.Units = "";
	SkystreamMasterNumber.Name = "Master Version (OP 0)";
	Fetch(SkystreamMasterNumber);

	if (SkystreamMasterNumber == CURRENT_MASTER_SW_VERSION_L) {
		answer = Application->MessageBox("Master DSP has Current Software Version, Are you sure you wish to download?", "Download?", MB_YESNO);
		if (answer == IDNO) {
			// return;
			//Return Success...
			RETURN_PASS;
		}
	}
#endif

	if (!CableVersion) {
	  DC_ENA = ON;
	  RESET = ON;
	  BOOT = ON;
	  TestWait(1000);
	  RESET = OFF;
//	  TestWait(1000);
	  TestWait(500);
	}
	else {
// Boot Jumper must be on (shorted) before power is applied, or the DSP must be reset to see the boot jumper
	  DC_ENA = OFF;
	  BOOT = ON;
	  TestWait(200);
//	  Application->MessageBox("Install Boot Jumper", "Boot Jumper", MB_OK);
	  DC_ENA = ON;
	  TestWait(1000);
	}

	AppPath = ini->ReadString("Paths","FirmwareUploadDirectory","C:\\SWWP\\Firmware Upload Files\\");
	TiBL_Master.AppPath = AppPath;
	TiBL_Slave.AppPath = AppPath;

	TiBL_Master.FileName = ini->ReadString("SkyStreamMaster","HEXFILE","");
	TiBL_Slave.FileName = ini->ReadString("SkyStreamSlave","HEXFILE","");

	Log("TiBL Upload file (Master): " + AppPath + "\\" + TiBL_Master.FileName);
	Log("TiBL Upload file (Slave): " + AppPath + "\\" + TiBL_Slave.FileName);

	//Run Boot Loader to Master; Wait for Success
	//Run Boot Loader to Slave; Wait for Success
	TiBL_Master.LoadBL();     //running threaded... returns immediately
	TiBL_Slave.LoadBL();      //running threaded... returns immediately

	TiBL_Slave.WaitForCompletion();   RETURN_IF_FAIL; RETURN_IF_ERROR;
	TiBL_Master.WaitForCompletion();  RETURN_IF_FAIL; RETURN_IF_ERROR;

	RESET = ON;
	TestWait(1000);
	RESET = OFF;
//	TestWait(1000);
	TestWait(500);

	DC_ENA = OFF;
//	TestWait(5000);
//	TestWait(1000);

	BOOT = OFF;
	RESET = OFF;
//	TestWait(1000);
	TestWait(500);

	//Return Success...
	RETURN_PASS;
}

#define	BOOTV	4

TEST_STEP Skystream3_7_Test::SkyBootLoader()
{
// Sky Boot Loader

	SkystreamMaster->SerialPort->SetBaud(19200);

	//set the global serial port that things like Cal and Skyload use
	::SerialPort = SkystreamMaster->SerialPort;

	AppPath = ini->ReadString("Paths","FirmwareUploadDirectory","C:\\SWWP\\Firmware Upload Files\\");
	::Load_FileName = AppPath + "\\" + ini->ReadString("SKYLOAD","FileName","sw101.x.out");
	Log("Test Station Upload for Skyload file: " + ::Load_FileName);

	DC_ENA = ON;
	ExecutiveObj->syncDo_SkyLoad();  //call the VCL form from the main thread

#if (4==BOOTV)
	if(Flash4Load && ( Flash4Load->ErrorCodeString != "")) RETURN_FAIL;
#else
	if(FlashLoad && ( FlashLoad->ErrorCodeString != "")) RETURN_FAIL;
#endif

	frmSkyLoad2->Close();

	RESET = ON;
	 TestWait(1000);
	RESET = OFF;
	TestWait(1000);
//	TestWait(500);

	BOOT=OFF;
	DC_ENA = OFF;
	TestWait(3000);

	DC_ENA = ON;
	TestWait(3000);

	SkystreamMasterString.Command = "\n";
	TestWait(2000);
	Fetch(SkystreamMasterString);

	DC_ENA = OFF;
	TestWait(1000);

	//Return Success...
	RETURN_PASS;
}


// bool Setup_Access(int Level);

TEST_STEP Skystream3_7_Test::GateDrive()
{
	RESET = OFF;
	BOOT = OFF;
	DC_ENA = ON;
//	TestWait(8000);
	TestWait(3000);

	SkystreamMasterString.Command = "\n";
	TestWait(2000);
	Fetch(SkystreamMasterString);

//	Setup_Access(Access_FACTORY);

	SubStep(4.1, "CHECK: Master DSP Software Version (OP 0)");
	Log(Results.CurrentSubStepTitle);
	SkystreamMasterNumber.Command = "OP 0\n";
	SkystreamMasterNumber.Units = "";
	SkystreamMasterNumber.Name = "Master Version (OP 0)";
	Fetch(SkystreamMasterNumber);
	DOES SkystreamMasterNumber == CURRENT_MASTER_SW_VERSION_L; DBLog(SkystreamMasterNumber); RETURN_IF_NOT;

	SubStep(4.2, "CHECK: Slave DSP Software Version");
	Log(Results.CurrentSubStepTitle);
	SkystreamMasterNumber.Command = "SOP 0\n";
	SkystreamMasterNumber.Units = "";
	SkystreamMasterNumber.Name = "Slave Version (SOP 0)";
	Fetch(SkystreamMasterNumber);
	DOES SkystreamMasterNumber == CURRENT_SLAVE_SW_VERSION_L; DBLog(SkystreamMasterNumber); RETURN_IF_NOT;

	//TODO:  implement SkystreamMaster.JustRunTheCommand() or somesuch as Fetch(Number) may not make sense here...

	SkystreamMasterString.Command = "PASS 666\n";
	Fetch(SkystreamMasterString);

	SkystreamMasterString.Command = "NVMDEF\n";    //TODO: This statement should be in its own test step...
	Fetch(SkystreamMasterString);

	SkystreamMasterString.Command = "SPCRC\n";
	Fetch(SkystreamMasterString);

	SkystreamMasterString.Command = "NVMWRITE\n";
	Fetch(SkystreamMasterString);

	SubStep(4.3, "CHECK: BTEST 0 Return Value");
	Log(Results.CurrentSubStepTitle);
	SkystreamMasterString.Command = "BTEST 0\n";
	Fetch(SkystreamMasterString);
	DOES SkystreamMasterString == "OK 0"; DBLog(SkystreamMasterString); RETURN_IF_NOT;

	//TODO: JDF, we have to send BTEST 0 "twice" for some reason...
	SubStep(4.4, "CHECK: 2nd BTEST 0 Return Value");
	Log(Results.CurrentSubStepTitle);
	SkystreamMasterString.Command = "BTEST 0\n";
	Fetch(SkystreamMasterString);
	DOES SkystreamMasterString == "OK 0"; DBLog(SkystreamMasterString); RETURN_IF_NOT;

	SkystreamMasterString.Command = "DME 1\n";
	Fetch(SkystreamMasterString);

	SkystreamMasterString.Command = "DRV 1\n";
	Fetch(SkystreamMasterString);

	SubStep(4.5, "CHECK: Gate Drive Voltages");
	Log(Results.CurrentSubStepTitle);
	Measure(V_Q8G);
	IS V_Q8G WITHIN_RANGE(-7, -1); DBLog(V_Q8G); RETURN_IF_NOT;   //changed from -2 to -1

	Measure(V_Q9G);
	IS V_Q9G WITHIN_RANGE(-7, -1); DBLog(V_Q9G); RETURN_IF_NOT;  //changed from -2 to -1

	Measure(G2);
	IS G2 WITHIN_RANGE(-7, -1); DBLog(G2); RETURN_IF_NOT;  //changed from -2 to -1

	Measure(G3);
	IS G3 WITHIN_RANGE(-7, 2); DBLog(G3); RETURN_IF_NOT;

	Measure(G4);
	IS G4 WITHIN_RANGE(-7, -1); DBLog(G4); RETURN_IF_NOT;  //changed from -2 to -1

	Measure(G5);
	IS G5 WITHIN_RANGE(-7, 2); DBLog(G5); RETURN_IF_NOT;

	SubStep(4.6, "CHECK: BTEST 2 Return Value");
	Log(Results.CurrentSubStepTitle);
	SkystreamMasterString.Command = "BTEST 2\n";
	Fetch(SkystreamMasterString);
	DOES SkystreamMasterString == "OK 2"; DBLog(SkystreamMasterString); RETURN_IF_NOT;

 //	SkystreamMasterString.Command = "BOOST 800\n";
 //	Fetch(SkystreamMasterString);

	//TODO: Ed, we have to send BTEST 2 "twice" for some reason...
	SubStep(4.7, "CHECK: 2nd BTEST 2 Return Value");
	Log(Results.CurrentSubStepTitle);
	SkystreamMasterString.Command = "BTEST 2\n";
	Fetch(SkystreamMasterString);
	DOES SkystreamMasterString == "OK 2"; DBLog(SkystreamMasterString); RETURN_IF_NOT;

	//TODO: Ed, these ranges need to be finalized
	SubStep(4.5, "CHECK: Gate Drive Voltages");
	Log(Results.CurrentSubStepTitle);
	Measure(VDRV);
	IS VDRV WITHIN_RANGE(10, 20); DBLog(VDRV); RETURN_IF_NOT; //range changed

	Measure(V_Q8G);
	IS V_Q8G WITHIN_RANGE(1, 8); DBLog(V_Q8G); RETURN_IF_NOT; //range changed

	Measure(V_Q9G);
	IS V_Q9G WITHIN_RANGE(1, 8); DBLog(V_Q9G); RETURN_IF_NOT; //range changed

	Measure(G2);
	IS G2 WITHIN_RANGE(2, 16); DBLog(G2); RETURN_IF_NOT; //range changed

	Measure(G3);
	IS G3 WITHIN_RANGE(2, 16); DBLog(G3); RETURN_IF_NOT; //range changed

	Measure(G4);
	IS G4 WITHIN_RANGE(2, 16); DBLog(G4); RETURN_IF_NOT; //range changed

	Measure(G5);
	IS G5 WITHIN_RANGE(2, 16); DBLog(G5); RETURN_IF_NOT; //range changed

	DC_ENA = OFF;
	TestWait(3000);
	RETURN_PASS;
}

//prototypes for iComm things
void Do_Download(char* Fname);
void Do_Upload(char* Fname);
bool Setup_Access(int Level);

TEST_STEP Skystream3_7_Test:: UploadSetpoints()
{
	String UploadFileName;

	::SerialPort->Close();
	init_SkyStreamMaster(); //port was closed from previous step

	DC_ENA = ON;
//	TestWait(8000);
	TestWait(1000);

	SkystreamMasterString.Command = "\n";
	TestWait(2000);
	Fetch(SkystreamMasterString);
	TestWait(2000);
	Fetch(SkystreamMasterString);

//	SkystreamMasterString.Command = "SETADDR\n";
//	Fetch(SkystreamMasterString);
//	SkystreamMasterString.Command = "RESETKEY\n";
//	Fetch(SkystreamMasterString);


	int arg1 = 0;
	SlaveAddress = 0xFFFFFF;	    // Like SetAddr
	arg1 = 0xFFFF & (2355 * TxSync);
	SendCommandWait(ccRESET_KEY, arg1, 0x5678, 0x1234);

	Setup_Access(Access_FACTORY);

	UploadFileName = ini->ReadString("Paths","SetpointFile","C:\\SWWP\\Setpoints\\SP30OCT2006.csv");
	Do_Upload(UploadFileName.c_str());

	SkystreamMasterString.Command = "PASS 666\n";
	Fetch(SkystreamMasterString);

	SkystreamMasterString.Command = "SPCRC\n";
	Fetch(SkystreamMasterString);

//	SkystreamMasterString.Command = "PERM\n";
//	Fetch(SkystreamMasterString);

	SkystreamMasterString.Command = "NVMWRITE\n";
	Fetch(SkystreamMasterString);

//
// JDF - Added getting version numbers in power supply testing using test power connector
//
#if 1
	char i;
	//clear out previous SIP binary stream and go back to text mode only...
	SkystreamMasterString.Command = "\n";
	TestWait(2000);
	Fetch(SkystreamMasterString);

	SubStep(2.1, "CHECK: Master Software Version (OP 0)");
	Log(Results.CurrentSubStepTitle);
	i = 0;
	do {       //JDF (8/21/2008) Added getting OP 0 of up to 5 times in power supply test
		i++;
		SkystreamMasterNumber.Command = "      ";
		SkystreamMasterNumber.double_value = 0;
		SkystreamMasterNumber.Command = "OP 0\n";
		SkystreamMasterNumber.Units = "";
		SkystreamMasterNumber.Name = "Master Version (OP 0)";
		Fetch(SkystreamMasterNumber);
	}while ((i<6) && (SkystreamMasterNumber.double_value != CURRENT_MASTER_SW_VERSION_L));
	DOES SkystreamMasterNumber == CURRENT_MASTER_SW_VERSION_L; DBLog(SkystreamMasterNumber); RETURN_IF_NOT;

	SubStep(2.2, "CHECK: Slave DSP Software Version");
	Log(Results.CurrentSubStepTitle);
	i = 0;
	do {       //JDF (8/31/2008) Added getting SOP 0 of up to 5 times in power supply test
		i++;
		SkystreamMasterNumber.Command = "      ";
		SkystreamMasterNumber.double_value = 0;
		SkystreamMasterNumber.Command = "SOP 0\n";
		SkystreamMasterNumber.Units = "";
		SkystreamMasterNumber.Name = "Slave Version (SOP 0)";
		Fetch(SkystreamMasterNumber);
	}while ((i<6) && (SkystreamMasterNumber.double_value != CURRENT_SLAVE_SW_VERSION_L));
	DOES SkystreamMasterNumber == CURRENT_SLAVE_SW_VERSION_L; DBLog(SkystreamMasterNumber); RETURN_IF_NOT;

#endif




//	::SerialPort->Close();

	DC_ENA = OFF;
	TestWait(3000);
	RETURN_PASS;
}

TEST_STEP Skystream3_7_Test:: Calibrations()
{

 // Start of Main Calibration Routines
	 //
	//	 ID		SP Addr 	Dind      Min   Max		Source		Units		Scale	Description
	//{"Vin",	csp_CAL_VIN,	6,		  0,	500.0,	structOP, 	"Volts DC",	10.0,	"DC Input Voltage"},
	//{"Vdcl", csp_CAL_VDCL,	7,		  0,	500.0,	structOP, 	"Volts DC",	10.0,	"DC Link  Voltage"},
	//{"Vll",	csp_CAL_VLINE,	1,		  0,	270.0,	structCS, 	"Volts AC",	10.0,	"Grid L-L Voltage"},
	//{"Vln",	csp_CAL_VNEUT,	2,		  0,	135.0,	structCS, 	"Volts AC",	10.0,	"Grid L-N Voltage"},
	//{"Iout", csp_CAL_IOUT,	12,		  0,	20.0,	structOP, 	"Amps  AC",	100.0,	"Inv. Output Current"}

	//create a new calibration form
	//frmCalibrate->Driver = SkystreamMaster;
	//	frmCalibrate->Show();

	CREATE_LOCAL_PARAM(TSkyStreamTestFixtureParameter, VLINE_LINE);

	VLINE_LINE.CalibrationKey  	= "Vll";
//	V_RECT.CalibrationKey 		= "Vin";
//	VDCL.CalibrationKey   		= "Vdcl";
	V_LINE1.CalibrationKey 		= "Vln";

//	ALT_DC=ON; 		// Connect DC to alt input
//	DC_ENA=ON;		// Apply DC to alternator inputs; wait 5 seconds to get past inrush.
//	TestWait(5000);	//

	DC_ENA = OFF;
	GRID_ENA = ON;
	TestWait(7000);

	Measure(V_LINE1);
//	IS V_LINE1 WITHIN_RANGE(100, 140); RETURN_IF_NOT;
	V_LINE1.Calibrate();  CLEANUP_IF_FAIL;

	Measure(V_LINE2);
//	IS V_LINE2 WITHIN_RANGE(100, 140); RETURN_IF_NOT;
	//calculate the Line to Line voltage and store it in VLINE_LINE
	VLINE_LINE = (V_LINE1 + V_LINE2);
	//Calibrate V Line to Line as VLINE_LINE now has the calculated value
	VLINE_LINE.Calibrate(); CLEANUP_IF_FAIL;

	//Setup_Access(Access_FACTORY);
	SkystreamMasterString.Command = "PASS 666\n";
	Fetch(SkystreamMasterString);

	SkystreamMasterString.Command = "SPCRC\n";
	Fetch(SkystreamMasterString);
	//Fetch(SkystreamMasterNumber);

	SkystreamMasterString.Command = "NVMWRITE\n";
	Fetch(SkystreamMasterString);

//	SkystreamMasterString.Command = "PERM\n";
//	Fetch(SkystreamMasterString);
//	Fetch(SkystreamMasterNumber);

//  	OP 8	ck against saved vac1						Check for +/- 2% accuracy
	SkystreamMasterNumber.Command = "OP 8\n";
	SkystreamMasterNumber.Units = "V";
	SkystreamMasterNumber.Name = "Vline1 (OP 8)";
	Fetch(SkystreamMasterNumber);
	IS SkystreamMasterNumber WITHIN_PLUS_MINUS_PERCENT(10.0) OF (V_LINE1*10); RETURN_IF_NOT;

//  	OP 9	ck against saved vac2						Check for +/- 2% accuracy
	SkystreamMasterNumber.Command = "OP 9\n";
	SkystreamMasterNumber.Name = "Vline2 (OP 9)";
	Fetch(SkystreamMasterNumber);
	IS SkystreamMasterNumber WITHIN_PLUS_MINUS_PERCENT(10.0) OF (V_LINE2*10); RETURN_IF_NOT;

CLEANUP: //clean up section
	//frmCalibrate->Close();
	SkystreamMasterNumber.Units = "";
	SkystreamMasterNumber.Name = "";
	GRID_ENA = OFF;
	DC_ENA = OFF;
	TestWait(5000);
// End of Main Calibration Routines - Part 1

#if 0 // Start of Additional Calibration Routines - Part 2
	Measure(V_RECT);  //TODO: Assuming V_RECT is the actual DC bus voltage to be cal'ed
//	V_RECT = 46.0;  //temporary for debug only... erase this line  // JDF Commented Out
	V_RECT.Calibrate();  CLEANUP_IF_FAIL;

	Measure(VDCL);
//	VDCL = 48.0;  //temporary for debug only... erase this line  // JDF Commented Out
	VDCL.Calibrate();  CLEANUP_IF_FAIL;
CLEANUP: //clean up section
	//frmCalibrate->Close();
#endif	// End of Additional Calibration Routines
}

TEST_STEP Skystream3_7_Test:: SetMFGData()
{

	unsigned int CheckCRC;
	struct Manuf_Data MD;
	struct ReRead_Manuf_Data RMD;

	//we cannot talk to inverter below if we are not energized; previous tests turn off inverter
	DC_ENA = ON;
	TestWait(5000);
	Setup_Access(Access_FACTORY);

	MD.ProductCode=frmDUTSerial->DUTSN_ProductCode.ToInt();


	String StrWeekYear;
	StrWeekYear = frmDUTSerial->DUTSN_WorkWeek +
				frmDUTSerial->DUTSN_Year;

	MD.WeekYear= StrWeekYear.ToInt();

	MD.Sequential=frmDUTSerial->DUTSN_SequenceNumber.ToInt();
	MD.PlantCode=ini->ReadInteger("System","PlantCode",1);


	if(!SendManufData(&MD))
		{
			RESULTS_PRINTF("Error sending MFG Data:  Check connections and power.");
			RETURN_ERROR;
		}

	 LogPrintf("MFG Data: Manufacturing Data Send");
	 LogPrintf("MFG Data: TimeStamp=%s",DayTimeString((tTime)MD.TimeStamp));
	 LogPrintf("MFG Data: Plant Code=%04u",MD.PlantCode);
	 LogPrintf("MFG Data: Product Code=%04u",MD.ProductCode);
	 LogPrintf("MFG Data: WeekYear=%04u",MD.WeekYear);
	 LogPrintf("MFG Data: Sequence Number=%04u",MD.Sequential);
	 LogPrintf("MFG Data: CRC (Rx,Calc)=%04u,%04u",MD.CRC,CheckCRC);


	Read_Manuf_Data(&RMD);
//	 CheckCRC=calccrc16((unsigned char *)&RMD,sizeof(RMD)-2); // don’t include the CRC val

	 LogPrintf("MFG Data: Manufacturing Data Re-Read");
	 LogPrintf("MFG Data: TimeStamp=%s",DayTimeString((tTime)RMD.TimeStamp));
	 LogPrintf("MFG Data: Plant Code=%04u",RMD.PlantCode);
	 LogPrintf("MFG Data: Product Code=%04u",RMD.ProductCode);
	 LogPrintf("MFG Data: WeekYear=%04u",RMD.WeekYear);
	 LogPrintf("MFG Data: Sequence Number=%04u",RMD.Sequential);
	 LogPrintf("MFG Data: CRC (Rx,Calc)=%04u,%04u",RMD.CRC,CheckCRC);

	 if(MD.TimeStamp != RMD.TimeStamp) 	{RESULTS_PRINTF("MFG Data: TimeStamp does not match"); RETURN_ERROR; }
	 if(MD.PlantCode != RMD.PlantCode) 	{RESULTS_PRINTF("MFG Data: PlantCode does not match"); RETURN_ERROR;  }
	 if(MD.ProductCode != RMD.ProductCode) 	{RESULTS_PRINTF("MFG Data: ProductCode does not match"); RETURN_ERROR; }
	 if(MD.WeekYear != RMD.WeekYear) 		{RESULTS_PRINTF("MFG Data: WeekYear does not match"); RETURN_ERROR;    }
	 if(MD.Sequential != RMD.Sequential) 	{RESULTS_PRINTF("MFG Data: Sequential does not match"); RETURN_ERROR;  }
	 if(MD.CRC != RMD.CRC) 			 	{RESULTS_PRINTF("MFG Data: CRC does not match"); RETURN_ERROR;         }

	 RETURN_PASS;
}

TEST_STEP Skystream3_7_Test:: Startup()
{
	char i;

	DC_ENA=ON
	ALT_DC=OFF; // Connect DC to J6

//	Setup_Access(Access_FACTORY);
	SkystreamMasterString.Command = "PASS 666\n";
	Fetch(SkystreamMasterString);

// Set Factory Setpoint 3 to 63 (0x3F) to prevent shorting of the Alternator Input
	SkystreamMasterString.Command = "PF 3 63\n";
	Fetch(SkystreamMasterString);

	SkystreamMasterString.Command = "SPCRC\n";
	Fetch(SkystreamMasterString);

//	SkystreamMasterString.Command = "PERM\n";
//	Fetch(SkystreamMasterString);
//	Fetch(SkystreamMasterNumber);

	SkystreamMasterString.Command = "NVMWRITE\n";
	Fetch(SkystreamMasterString);

	SubStep(7.0, "CHECK: Measured Supplies when Alternator Input is ON");
	Log(Results.CurrentSubStepTitle);
	ALT_DC=ON;// Apply DC to alternator inputs; wait 8 seconds to get past inrush.
//	TestWait(8000);
	for(i=0;i<8;i++) {
		Measure(I_DC_SUP);
		IS I_DC_SUP WITHIN_RANGE(-0.02, 0.2); DBLog(I_DC_SUP); CLEANUP_IF_NOT; //CLEANUP_IF_FAIL;
	} // for i

	Measure(V_DC_SUP);
	IS V_DC_SUP WITHIN_RANGE(140, 175); DBLog(V_DC_SUP); CLEANUP_IF_NOT;	// JDF was 140, 175

	Measure(I_DC_SUP);
	IS I_DC_SUP WITHIN_RANGE(-0.02, 0.1); DBLog(I_DC_SUP); CLEANUP_IF_NOT;

// Added check main logic power supplies when powered from alternator input
	SubStep(7.1, "CHECK: Measured Inverter's Supplies when powered from alternator input");
	Log(Results.CurrentSubStepTitle);
	Measure(VCC);
	IS VCC WITHIN_RANGE(4.5,	5.5); DBLog(VCC);
	if(Results.Status != TResults::ePass) {
		TestWait(1000) ;
		Measure(VCC);
		IS VCC WITHIN_RANGE(4.5, 5.5); DBLog(VCC);
	}
	RETURN_IF_NOT;

	Measure(VCC3);
	IS VCC3 WITHIN_RANGE(3.2, 3.4); DBLog(VCC3); RETURN_IF_NOT;

	Measure(V_COMM);
	IS V_COMM WITHIN_RANGE(4.5, 6); DBLog(V_COMM); RETURN_IF_NOT;

	//clear out previous SIP binary stream and go back to text mode only...
	SkystreamMasterString.Command = "\n";
	TestWait(2000);
	Fetch(SkystreamMasterString);

	SubStep(7.2, "CHECK: Master Software Version (OP 0)");
	Log(Results.CurrentSubStepTitle);
	i = 0;
	do {      					//JDF (8/21/2008) Added a retry of getting OP 0 of up to 5 times
		i++;
		SkystreamMasterNumber.Command = "      ";
		SkystreamMasterNumber.double_value = 0;
		SkystreamMasterNumber.Command = "OP 0\n";
		SkystreamMasterNumber.Units = "";
		SkystreamMasterNumber.Name = "Master Version (OP 0)";
		Fetch(SkystreamMasterNumber);
	}while ((i<6) && (SkystreamMasterNumber.double_value != CURRENT_MASTER_SW_VERSION_L));
	DOES SkystreamMasterNumber == CURRENT_MASTER_SW_VERSION_L; DBLog(SkystreamMasterNumber); RETURN_IF_NOT;

//			M	OP 6 (Vin)	ck against saved vdc +/- 5% accuracy
	SubStep(7.3, "CHECK: Vin from Master DSP (OP 6)");
	Log(Results.CurrentSubStepTitle);
	SkystreamMasterNumber.Command = "OP 6\n";
	SkystreamMasterNumber.Units = "V";
	SkystreamMasterNumber.Name = "Vin (OP 6)";
	Fetch(SkystreamMasterNumber);
	IS SkystreamMasterNumber WITHIN_PLUS_MINUS_PERCENT(5.0) OF (V_DC_SUP*10); DBLog(SkystreamMasterNumber); RETURN_IF_NOT;

//			M	OP 7 (Vdcl)	ck against saved vdc +/- 4% accuracy
	SubStep(7.4, "CHECK: Vdcl from Master DSP (OP 7)");
	Log(Results.CurrentSubStepTitle);
	SkystreamMasterNumber.Command = "OP 7\n";
	SkystreamMasterNumber.Name = "Vdcl (OP 7)";
	Fetch(SkystreamMasterNumber);
	IS SkystreamMasterNumber WITHIN_PLUS_MINUS_PERCENT(5.0) OF (V_DC_SUP*10); DBLog(SkystreamMasterNumber); RETURN_IF_NOT;

//			M	OP 26 (ThsM)	10 < temperature < 30						Check for reasonable temp
	SubStep(7.5, "CHECK: Heatsink Temperature ThsM from Master DSP (OP 26)");
	Log(Results.CurrentSubStepTitle);
	SkystreamMasterNumber.Command = "OP 26\n";
	SkystreamMasterNumber.Units = "C";
	SkystreamMasterNumber.Name = "ThsM (OP 26)";
	Fetch(SkystreamMasterNumber);
	IS SkystreamMasterNumber WITHIN_RANGE(100,350); DBLog(SkystreamMasterNumber); RETURN_IF_NOT;		//JDF (7/26) was WITHIN_RANGE(100,300) changed to WITHIN_RANGE(100,350)

//			M	OP 27 (ThsS)	10 < temperature < 30						Check for reasonable temp
	SubStep(7.6, "CHECK: Heatsink Temperature ThsS from Master DSP (OP 27)");
	Log(Results.CurrentSubStepTitle);
	SkystreamMasterNumber.Command = "OP 27\n";
	SkystreamMasterNumber.Units = "C";
	SkystreamMasterNumber.Name = "ThsS (OP 27)";
	Fetch(SkystreamMasterNumber);
	IS SkystreamMasterNumber WITHIN_RANGE(100,350); DBLog(SkystreamMasterNumber); RETURN_IF_NOT;		//JDF (7/26) was WITHIN_RANGE(100,300) changed to WITHIN_RANGE(100,350)

#if 0
//			M	OP 28	23 < temperature < 27						Ext temp should be 25.0C
	SubStep(7.7, "CHECK: Ext Temperature Thx from Master DSP (OP 28)");
	Log(Results.CurrentSubStepTitle);
	SkystreamMasterNumber.Command = "OP 28\n";
	SkystreamMasterNumber.Units = "C";
	SkystreamMasterNumber.Name = "Thx (OP 28)";
	Fetch(SkystreamMasterNumber);
	IS SkystreamMasterNumber WITHIN_RANGE(200,300); DBLog(SkystreamMasterNumber); RETURN_IF_NOT;
#endif

	// Output a sinewave with amplitude 3/4
	SkystreamMasterString.Command = "PASS 666\n";
	Fetch(SkystreamMasterString);

	SubStep(7.8, "CHECK: BTEST 3 returned OK 3");
	Log(Results.CurrentSubStepTitle);
	SkystreamMasterString.Command = "BTEST 3\n";
	Fetch(SkystreamMasterString);
	SkystreamMasterNumber.Units = "";
	SkystreamMasterNumber.Name = "BTEST 3";
	DOES SkystreamMasterString == "OK 3"; DBLog(SkystreamMasterString); RETURN_IF_NOT;

	// Disable DPLL
	SkystreamMasterString.Command = "SYNC 0\n";
	Fetch(SkystreamMasterString);

	SubStep(7.9, "CHECK: Measured Alternator Input Current");
	Log(Results.CurrentSubStepTitle);
	Measure(I_DC_SUP);
	IS I_DC_SUP WITHIN_RANGE(-0.02, 0.2); DBLog(I_DC_SUP); RETURN_IF_NOT;

	// Close grid relay on inverter; send power to 100+100 ohm load
	SkystreamMasterString.Command = "RG 700\n";
	Fetch(SkystreamMasterString);

	SubStep(7.10, "CHECK: Measured Alternator Input Current after RG 700");
	Log(Results.CurrentSubStepTitle);
	Measure(I_DC_SUP);
	IS I_DC_SUP WITHIN_RANGE(0, 1); DBLog(I_DC_SUP); RETURN_IF_NOT;

	SubStep(7.11, "CHECK: Measured V_Line1 Voltage after RG 700");
	Log(Results.CurrentSubStepTitle);
	Measure(V_LINE1);
	IS V_LINE1 WITHIN_RANGE(20, 50); DBLog(V_LINE1); RETURN_IF_NOT;		//JDF was 0, 100

	SubStep(7.12, "CHECK: Measured V_Line2 Voltage after RG 700");
	Log(Results.CurrentSubStepTitle);
	Measure(V_LINE2);
	IS V_LINE2 WITHIN_RANGE(20, 50); DBLog(V_LINE2); RETURN_IF_NOT;		//JDF was 0, 100

#if 0	// Nix frequency for now -- noise problems on Agilent
	//TODO: add Substep(xyz,"Measuring line frequency");

	//alternative constructor; here we set the default action to measure
	//frequency instead of the default voltage measurement
	TSkyStreamTestFixtureParameter F_LINE2(TSkyStreamTestFixtureParameter::eMeasureFrequency);
	PARAM(F_LINE2)	 USES_DRIVER_INSTANCE HP34970A;	F_LINE2.SetRoutingInFixture(eNONE, eV_LINE2, eHP34970A_VM_VTYPE_AC);

	Measure(F_LINE2);

	IS F_LINE2 WITHIN_RANGE(59.98,	60.02);  RETURN_IF_NOT;
#endif

//  M	OP 8	ck against saved vac1						Check for +/- 2% accuracy
	SubStep(7.14, "CHECK: Master DSP (OP 8) vs VLine1");
	Log(Results.CurrentSubStepTitle);
	SkystreamMasterNumber.Command = "OP 8\n";
	SkystreamMasterNumber.Units = "V";
	SkystreamMasterNumber.Name = "Vline1 (OP 8)";
	Fetch(SkystreamMasterNumber);
	IS SkystreamMasterNumber WITHIN_PLUS_MINUS_PERCENT(10.0) OF (V_LINE1*10); DBLog(SkystreamMasterNumber); RETURN_IF_NOT;

//  M	OP 9	ck against saved vac2						Check for +/- 2% accuracy
	SubStep(7.15, "CHECK: Master DSP (OP 9) vs VLine2");
	Log(Results.CurrentSubStepTitle);
	SkystreamMasterNumber.Command = "OP 9\n";
	SkystreamMasterNumber.Units = "V";
	SkystreamMasterNumber.Name = "Vline2 (OP 9)";
	Fetch(SkystreamMasterNumber);
	IS SkystreamMasterNumber WITHIN_PLUS_MINUS_PERCENT(10.0) OF (V_LINE2*10); DBLog(SkystreamMasterNumber); RETURN_IF_NOT;

#if 0 //Per Jorge Encinas and Derek Woolverton, SWWP is using another method to test this voltage on the current software revision
	 // so the test step using OP 12 has been removed
	 //
	//  M	OP 12 (Iout)	ck against (vac1+vac2)/200	   Check for +/- 2% accuracy: measured Iout should be current from avg Vline thru 100 ohms
	SubStep(7.16, "CHECK: Master DSP (OP 12) vs (VLine1 + VLine2)");
	Log(Results.CurrentSubStepTitle);
	SkystreamMasterNumber.Command = "OP 12\n";  //Iout is now OP 12 (I Think...)
	SkystreamMasterNumber.Units = "A";
	SkystreamMasterNumber.Name = "Iout (OP 12)";
	Fetch(SkystreamMasterNumber);
	IS SkystreamMasterNumber WITHIN_PLUS_MINUS_PERCENT(10.0) OF ((V_LINE1 + V_LINE2) / 4); DBLog(SkystreamMasterNumber); RETURN_IF_NOT;	//JDF - Modify from /2 to /4 to allow only 1 wire thru current sense
#endif

	// Set boost duty cycle to 25%
	SkystreamMasterString.Command = "BOOST 200\n";
	Fetch(SkystreamMasterString);

	// Re-measure DC current and output voltages
	SubStep(7.17, "CHECK: Measured Alternator Input Current");
	Log(Results.CurrentSubStepTitle);
	Measure(I_DC_SUP);
	IS I_DC_SUP WITHIN_RANGE(0, 1); DBLog(I_DC_SUP); RETURN_IF_NOT;

	SubStep(7.18, "CHECK: Measured V_Line1 Voltage");
	Log(Results.CurrentSubStepTitle);
	Measure(V_LINE1);
	IS V_LINE1 WITHIN_RANGE(0, 100); DBLog(V_LINE1); RETURN_IF_NOT;

	SubStep(7.19, "CHECK: Measured V_Line Voltage");
	Log(Results.CurrentSubStepTitle);
	Measure(V_LINE2);
	IS V_LINE2 WITHIN_RANGE(0, 100); DBLog(V_LINE2); RETURN_IF_NOT;

	// Turn off power stage
	SkystreamMasterNumber.Command = "EE 0\n";
	Fetch(SkystreamMasterString);

CLEANUP: //clean up section
	DC_ENA = OFF;
	ALT_DC=OFF;
	GRID_ENA = OFF;
	TestWait(6000); // Wait for caps to discharge
}

TEST_STEP Skystream3_7_Test:: GridTest()
{
	int i;

	GRID_ENA = ON;
//	TestWait(8000);
	TestWait(7000);

// Added check main logic power supplies when powered from AC grid input
	SubStep(7.1, "CHECK: Measured Inverter's Supplies when powered from alternator input");
	Log(Results.CurrentSubStepTitle);
	Measure(VCC);
	IS VCC WITHIN_RANGE(4.5,	5.5); DBLog(VCC); RETURN_IF_NOT;

	Measure(VCC3);
	IS VCC3 WITHIN_RANGE(3.2, 3.4); DBLog(VCC3); RETURN_IF_NOT;

	Measure(V_COMM);
	IS V_COMM WITHIN_RANGE(4.5, 6); DBLog(V_COMM); RETURN_IF_NOT;

	//clear out previous SIP binary stream and go back to text mode only...
	SkystreamMasterString.Command = "\n";
	TestWait(2000);
	Fetch(SkystreamMasterString);

	SubStep(8.1, "CHECK: Master Software Version (OP 0)");
	Log(Results.CurrentSubStepTitle);
	i = 0;
	do {      					//JDF (8/21/2008) Added a retry of getting OP 0 of up to 5 times
		i++;
		SkystreamMasterNumber.Command = "      ";
		SkystreamMasterNumber.double_value = 0;
		SkystreamMasterNumber.Command = "OP 0\n";
		SkystreamMasterNumber.Units = "";
		SkystreamMasterNumber.Name = "Master Version (OP 0)";
		Fetch(SkystreamMasterNumber);
	}while ((i<6) && (SkystreamMasterNumber.double_value != CURRENT_MASTER_SW_VERSION_L));
	DOES SkystreamMasterNumber == CURRENT_MASTER_SW_VERSION_L; DBLog(SkystreamMasterNumber); RETURN_IF_NOT;

	SkystreamMasterNumber.Command = "ENA\n";    // Clear 5 minute wait
	Fetch(SkystreamMasterString);

#if 1
	SubStep(8.2, "CHECK: RB1 Output are OFF");
	Log(Results.CurrentSubStepTitle);
	Measure(RB1);
	IS RB1 WITHIN_RANGE(-0.02, 0.5); DBLog(RB1); RETURN_IF_NOT;

	SubStep(8.3, "CHECK: RB2 Output are OFF");
	Log(Results.CurrentSubStepTitle);
	Measure(RB2);
	IS RB2 WITHIN_RANGE(-0.02, 0.5); DBLog(RB2); RETURN_IF_NOT;

	SubStep(8.4, "CHECK: RB3 Output are OFF");
	Log(Results.CurrentSubStepTitle);
	Measure(RB3);
	IS RB3 WITHIN_RANGE(-0.02, 0.5); DBLog(RB3); RETURN_IF_NOT;
#endif

	//clear out previous SIP binary stream and go back to text mode only...
	SkystreamMasterString.Command = "\n";
	TestWait(2000);
	Fetch(SkystreamMasterString);

	// Wait until DPLL locks
//	TestWait(15000);

	SubStep(8.5, "CHECK: Master Grid Status (OP 34)");
	Log(Results.CurrentSubStepTitle);
	char buffer[80];
	i = 0;
	while ((i <= 40) && (SkystreamMasterNumber.double_value != 4096)) {
		SkystreamMasterNumber.Command = "OP 34\n";    // GridStatus  //JDF was 33 for ver 1.02, now 34 for ver 1.11
		SkystreamMasterNumber.Units = "";
		SkystreamMasterNumber.Name = "GridStatus (OP 34)";
		Fetch(SkystreamMasterNumber);
//		frmTestExecutive->lblStatus->Caption.printf("GridStatus = %0.4lf\n waiting for 0x1000", SkystreamMasterNumber.double_value);
		sprintf(buffer, "GridStatus = 0x%4x\n  waiting for 0x1000", int(SkystreamMasterNumber.double_value));
		frmTestExecutive->lblStatus->Caption = buffer;
		Sleep(500);
	}

	SkystreamMasterNumber.Command = "OP 34\n";    // GridStatus  //JDF was 33 for ver 1.02, now 34 for ver 1.11
	SkystreamMasterNumber.Units = "";
	SkystreamMasterNumber.Name = "GridStatus (OP 34)";
	Fetch(SkystreamMasterNumber);
//	SkystreamMasterNumber.Units = "Hex";
	sprintf(buffer, "GridStatus = 0x%4x\n  waiting for 0x1000", int(SkystreamMasterNumber.double_value));
	frmTestExecutive->lblStatus->Caption = buffer;
	SkystreamMasterNumber.Units = "";
	SkystreamMasterNumber.Name = "GridStatus (OP 34)";
	DOES SkystreamMasterNumber == 0x1000; DBLog(SkystreamMasterNumber); RETURN_IF_NOT;
//	SkystreamMasterNumber.Units = "";
	frmTestExecutive->lblStatus->Caption = "";

#if 1
	SubStep(8.6, "CHECK: Slave Grid Status (SOP 11)");
	Log(Results.CurrentSubStepTitle);
	SkystreamMasterNumber.Command = "SOP 11\n";    // Slave GridStatus
	SkystreamMasterNumber.Units = "";
	SkystreamMasterNumber.Name = "GridStatus (SOP 11)";
	Fetch(SkystreamMasterNumber);
	DOES (SkystreamMasterNumber & 0x070F) == 0; DBLog(SkystreamMasterNumber); RETURN_IF_NOT;
#endif

#if 0
	// Brake relays should be energized by now
	SubStep(8.7, "CHECK: RB1 Output, Brake relays should be energized");
	Log(Results.CurrentSubStepTitle);
	Measure(RB1);
	IS RB1 WITHIN_RANGE(3, 8); DBLog(RB1); RETURN_IF_NOT;
	SubStep(8.8, "CHECK: RB2 Output, Brake relays should be energized");
	Log(Results.CurrentSubStepTitle);
	Measure(RB2);
	IS RB2 WITHIN_RANGE(3, 8); DBLog(RB2); RETURN_IF_NOT;
	SubStep(8.9, "CHECK: RB3 Output, Brake relays should be energized");
	Log(Results.CurrentSubStepTitle);
	Measure(RB3);
	IS RB3 WITHIN_RANGE(3, 8); DBLog(RB3); RETURN_IF_NOT;
#endif
	//TODO: Ed, the following VLine Range was 0,0 in the spreadsheet... please verify my guess below
	SubStep(8.10, "CHECK: Measured V_LINE1");
	Log(Results.CurrentSubStepTitle);
	Measure(V_LINE1);
	IS V_LINE1 WITHIN_RANGE(100, 140); DBLog(V_LINE1); RETURN_IF_NOT;

	SubStep(8.11, "CHECK: Measured V_LINE2");
	Log(Results.CurrentSubStepTitle);
	Measure(V_LINE2);
	IS V_LINE2 WITHIN_RANGE(100, 140); DBLog(V_LINE2); RETURN_IF_NOT;   // JDF - Fixed Limits

	SubStep(8.12, "CHECK: OP 8 vs measured V_LINE1");
	Log(Results.CurrentSubStepTitle);
	SkystreamMasterNumber.Command = "OP 8\n";    // Vline1
	SkystreamMasterNumber.Units = "V";
	SkystreamMasterNumber.Name = "Vline1 (OP 8)";
	Fetch(SkystreamMasterNumber);
	IS SkystreamMasterNumber WITHIN_PLUS_MINUS_PERCENT(10.0) OF (V_LINE1*10); DBLog(SkystreamMasterNumber); RETURN_IF_NOT;

	SubStep(8.13, "CHECK: SOP 3 vs measured V_LINE1 + V_LINE2");
	Log(Results.CurrentSubStepTitle);
	// Slave presently returns V line-line in SOP 3
	SkystreamMasterNumber.Command = "SOP 3\n";    // Slave Vline1-2
	SkystreamMasterNumber.Units = "V";
	SkystreamMasterNumber.Name = "Slave Vline1-2 (SOP 3)";
	Fetch(SkystreamMasterNumber);
	IS SkystreamMasterNumber WITHIN_PLUS_MINUS_PERCENT(10.0) OF ((V_LINE1+V_LINE2)*10); DBLog(SkystreamMasterNumber); RETURN_IF_NOT;

	SubStep(8.14, "CHECK: OP 9 vs measured V_LINE2");
	Log(Results.CurrentSubStepTitle);
	SkystreamMasterNumber.Command = "OP 9\n";    // Vline2
	SkystreamMasterNumber.Units = "V";
	SkystreamMasterNumber.Name = "Vline2 (OP 9)";
	Fetch(SkystreamMasterNumber);
	IS SkystreamMasterNumber WITHIN_PLUS_MINUS_PERCENT(10.0) OF (V_LINE2*10); DBLog(SkystreamMasterNumber); RETURN_IF_NOT;

	SubStep(8.15, "CHECK: SOP 4 vs measured V_LINE2");
	Log(Results.CurrentSubStepTitle);
	SkystreamMasterNumber.Command = "SOP 4\n";	// Slave Vline2
	SkystreamMasterNumber.Units = "V";
	SkystreamMasterNumber.Name = "Slave Vline2 (SOP 4)";
	Fetch(SkystreamMasterNumber);
	IS SkystreamMasterNumber WITHIN_PLUS_MINUS_PERCENT(10.0) OF (V_LINE2*10); DBLog(SkystreamMasterNumber); RETURN_IF_NOT;

	SubStep(8.16, "CHECK: OP 16 vs measured line frequency");
	Log(Results.CurrentSubStepTitle);
	SkystreamMasterNumber.Command = "OP 16\n";	// Line Freq
	SkystreamMasterNumber.Units = "Hz";
	SkystreamMasterNumber.Name = "LineFreq (OP 16)";
	Fetch(SkystreamMasterNumber);

	//alternative constructor; here we set the default action to measure
	//frequency instead of the default voltage measurement
	TSkyStreamTestFixtureParameter F_LINE1(TSkyStreamTestFixtureParameter::eMeasureFrequency);
	PARAM(F_LINE1)	 USES_DRIVER_INSTANCE HP34970A;	F_LINE1.SetRoutingInFixture(eNONE, eV_LINE1, eHP34970A_VM_VTYPE_AC);

	Measure(F_LINE1);
	IS F_LINE1 WITHIN_RANGE(59.9,	60.1); DBLog(F_LINE1);  RETURN_IF_NOT;
	IS SkystreamMasterNumber WITHIN_PLUS_MINUS_PERCENT(0.4) OF (F_LINE1*100); RETURN_IF_NOT;

	SubStep(8.17, "CHECK: SOP 7 vs measured line frequency");
	Log(Results.CurrentSubStepTitle);
	SkystreamMasterNumber.Command = "SOP 7\n";    // Slave LineFreq
	SkystreamMasterNumber.Units = "Hz";
	SkystreamMasterNumber.Name = "Slave LineFreq (OP 7)";
	Fetch(SkystreamMasterNumber);
	IS SkystreamMasterNumber WITHIN_PLUS_MINUS_PERCENT(0.4) OF (F_LINE1*100); DBLog(SkystreamMasterNumber); RETURN_IF_NOT;

	GRID_ENA = OFF;
//	TestWait(15000);
	TestWait(5000);
}

extern String Load_FileName;
TEST_STEP Skystream3_7_Test::FinalSkyBootLoader()
{
	DC_ENA = OFF;
	TestWait(5000);

	BOOT = OFF;
	RESET = OFF;
	TestWait(1000);

//	::SerialPort->Close();

	SkystreamMaster->SerialPort->SetBaud(19200);

	//set the global serial port that things like Cal and Skyload use
	::SerialPort = SkystreamMaster->SerialPort;

	AppPath = ini->ReadString("Paths","FirmwareUploadDirectory","C:\\SWWP\\Firmware Upload Files\\");
	::Load_FileName = AppPath + "\\" + ini->ReadString("SKYLOAD","SecondLoadFileName","sw101.x.out");
	Log("Upload for Skyload file: " + ::Load_FileName);
	DC_ENA = ON;
	ExecutiveObj->syncDo_SkyLoad();  //call the VCL form from the main thread
	if(FlashLoad->ErrorCodeString != "") RETURN_FAIL;

	frmSkyLoad2->Close();

	RESET = ON;
	 TestWait(1000);
	RESET = OFF;
	TestWait(1000);

	BOOT=OFF;
	DC_ENA = OFF;
	TestWait(3000);

	RETURN_PASS;
}

TEST_STEP Skystream3_7_Test::BurninSetpoints()
{
	//we cannot talk to inverter below if we are not energized; previous tests turn off inverter
	DC_ENA = ON;
	TestWait(5000);
//	Setup_Access(Access_FACTORY);
//	Do_Download(SetPointSaveFileName.c_str());   //save the setpoints

	String UploadFileName;

	::SerialPort->Close();
	init_SkyStreamMaster(); //port was closed from previous step

	DC_ENA = ON;
//	TestWait(8000);
	TestWait(1000);

	SkystreamMasterString.Command = "\n";
	TestWait(2000);
	Fetch(SkystreamMasterString);

//	SkystreamMasterString.Command = "SETADDR\n";
//	Fetch(SkystreamMasterString);
//	SkystreamMasterString.Command = "RESETKEY\n";
//	Fetch(SkystreamMasterString);

	int arg1 = 0;
	SlaveAddress = 0xFFFFFF;	    // Like SetAddr
	arg1 = 0xFFFF & (2355 * TxSync);
	SendCommandWait(ccRESET_KEY, arg1, 0x5678, 0x1234);

	Setup_Access(Access_FACTORY);

	UploadFileName = ini->ReadString("Paths","SetpointFile2","C:\\SWWP\\Setpoints\\burnin.csv");
	Do_Upload(UploadFileName.c_str());

	SkystreamMasterString.Command = "PASS 666\n";
	Fetch(SkystreamMasterString);

	SkystreamMasterString.Command = "SPCRC\n";
	Fetch(SkystreamMasterString);

//	SkystreamMasterString.Command = "PERM\n";
//	Fetch(SkystreamMasterString);

	SkystreamMasterString.Command = "NVMWRITE\n";
	Fetch(SkystreamMasterString);

//	::SerialPort->Close();

	DC_ENA = OFF;
	TestWait(3000);
	RETURN_PASS;
}

TEST_STEP Skystream3_7_Test::EndTest()
{
	 //Always use ON or OFF for these bits
	//as there is additional functionality in ON and OFF
	DC_ENA = OFF;
	CT_ENA = OFF;
	VMUX_ENA = OFF;
	ALT_DC = OFF;
	GRID_ENA = OFF;
	BOOT = OFF;
	RESET = OFF;

	 HP34970A->HP_SerialPort->Close();
	 SkystreamMaster->SerialPort->Close();
	 SkystreamSlave->SerialPort->Close();

	RETURN_PASS;
}

//final destructor
Skystream3_7_Test::~Skystream3_7_Test()
{
	delete ini;
	delete Reporting;
	delete HP34970A;
	delete SkystreamMaster;
	delete SkystreamSlave;

}

