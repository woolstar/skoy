//---------------------------------------------------------------------------

//#include "TestExecutive.h"
#include "Skyload.h"
#ifndef TestStepsH
#define TestStepsH
#include "TestSuite.h"
#include "MyInstruments.h"
#include "Measurements.h"
#include "inifiles.hpp"
#include <stdio.h>
#include "SkyStream_TestReporting.h"
#include "TiBL_Test.h"
#include "frmCalibration.h"


//---------------------------------------------------------------------------
class Skystream3_7_Test : public TTestSuite
{
public:
	//ctor (constructor for the class)
	 Skystream3_7_Test();
	 //dtor
	 ~Skystream3_7_Test();

	 //this is set as the callback for the executive initializing (upon running the programme)
	 void ExecutiveInitialize();
	 void GetDUTAndUserInfo();

	 void Log_Measurement(TMeasurement &param, int line_num, char *file_name) {Reporting->Log_Measurement(param,line_num,file_name);}    // TMeasurement line_num and file_name come from the macro for debugging of test steps

	 //required functions from TTestSuite on how to log our own data
	 void Log(String Text){Reporting->Log(Text);} //initiated by Executive
	 void Log(){Reporting->Log();} //initiated by This class for logging
	 void LogPrintf(char *format, ...)
	{
		String TextStdOut;

		va_list va;
		va_start(va, format);
		TextStdOut.vprintf(format, va);
		va_end();
		Log(TextStdOut);
	}

	 void InitReporting();

	 const String & LogName() { return Reporting-> LogFileName ; }
	 const String & DataFileName() { return Reporting-> DataFileName ; }

//devices...
	THP34970A *HP34970A;
	 TSkyStreamTextComm *SkystreamMaster;
	TSkyStreamTextComm *SkystreamSlave;


//Test steps...
	 TEST_STEP InitializeInstruments ();
	 TEST_STEP DCPowerSupply         ();
	 TEST_STEP PowerSupplyCheck      ();
	 TEST_STEP BootLoaders           ();
	 TEST_STEP SkyBootLoader		   ();
	 TEST_STEP GateDrive             ();
	 TEST_STEP UploadSetpoints	   ();
	 TEST_STEP Calibrations		   ();
	 TEST_STEP SetMFGData		   ();
	 TEST_STEP Startup               ();
	 TEST_STEP GridTest              ();
	 TEST_STEP FinalSkyBootLoader    ();
	 TEST_STEP BurninSetpoints	   ();
	 TEST_STEP EndTest               ();

//Parameters to measure for the test
	 TSkyStreamNumber SkystreamMasterNumber;
	 TSkyStreamString SkystreamMasterString;

	 TSkyStreamTestFixtureParameter VCC;
	 TSkyStreamTestFixtureParameter VCC3;
	 TSkyStreamTestFixtureParameter VNEG;
	 TSkyStreamTestFixtureParameter VPOS;
	 TSkyStreamTestFixtureParameter VANEG;
	 TSkyStreamTestFixtureParameter VAPOS;
	 TSkyStreamTestFixtureParameter VREF;
	 TSkyStreamTestFixtureParameter SVREF;
	 TSkyStreamTestFixtureParameter VREFH;
	 TSkyStreamTestFixtureParameter VDRV;
	 TSkyStreamTestFixtureParameter V_Q8G;
	 TSkyStreamTestFixtureParameter V_Q9G;
	 TSkyStreamTestFixtureParameter G2;
	 TSkyStreamTestFixtureParameter G3;
	 TSkyStreamTestFixtureParameter G4;
	 TSkyStreamTestFixtureParameter G5;
	 TSkyStreamTestFixtureParameter VDCL;
	 TSkyStreamTestFixtureParameter VPS;
	 TSkyStreamTestFixtureParameter V_COMM;
	 TSkyStreamTestFixtureParameter V_DC_SUP;
	 TSkyStreamTestFixtureParameter V_RECT;
	 TSkyStreamTestFixtureParameter I_DC_SUP;
	 TSkyStreamTestFixtureParameter V_LINE1;
	 TSkyStreamTestFixtureParameter V_LINE2;
	 TSkyStreamTestFixtureParameter VLINE_LINE; //JDF Added for new calibration
	 TSkyStreamTestFixtureParameter RB1;
	 TSkyStreamTestFixtureParameter RB2;
	 TSkyStreamTestFixtureParameter RB3;


	 TSkyStreamTestFixtureBitController SUB_MUX0;
	 TSkyStreamTestFixtureBitController SUB_MUX1;
	 TSkyStreamTestFixtureBitController SUB_MUX2;
	 TSkyStreamTestFixtureBitController SUB_MUX3;
	 TSkyStreamTestFixtureBitController SUB_MUX4;
	 TSkyStreamTestFixtureBitController SUB_MUX5;
	 TSkyStreamTestFixtureBitController CT_ENA;
	 TSkyStreamTestFixtureBitController VMUX_ENA;
	 TSkyStreamTestFixtureBitController DC_ENA;
	 TSkyStreamTestFixtureBitController ALT_DC;
	 TSkyStreamTestFixtureBitController GRID_ENA;
	 TSkyStreamTestFixtureBitController BOOT;
	 TSkyStreamTestFixtureBitController RESET;

	 //logging information
	 TSkyStream3_7_Reporting *Reporting;


	 //Bootloader
	 void init_SkyStreamMaster(); //this function exists for re-init serial port after a boot load changes the baud
	 void init_SkyStreamSlave();  //this function exists for re-init serial port after a boot load changes the baud

	 TTiBL_Test TiBL_Master;
	 TTiBL_Test TiBL_Slave;

	 //final save of setpoints at end of test
	 String SetPointSaveFileName;

};



#endif
