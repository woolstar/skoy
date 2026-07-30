//---------------------------------------------------------------------------

#ifndef SkyStream_TestReportingH
#define SkyStream_TestReportingH

#include "Measurements.h"
#include "TestSuite.h"
#include "ABOUT_SkyStreamTest.h"

// #define DBLog(parameter) Log_Measurement(parameter, __LINE__, __FILE__)

class TSkyStream3_7_Reporting
{
public:
	 TResults *Results;
	 TTestSuite *TestSuite;

	 //ctor
	 TSkyStream3_7_Reporting(TTestSuite *Suite);

	 TDateTime TimeNow;

	 String DataDirectoryPath;
	 TDateTime WeekBeginning_Date;
	 String FolderName;

	 String DataFileName;
	 String LogFileName;

	 bool initialized;

//methods
	void Initialize();
	void Log(String &Text);
	void Log();

	void DBLog_Text(String Text);
#define DBLog(parameter) Log_Measurement(parameter, __LINE__, __FILE__)
	void Log_Measurement(TMeasurement &param, int line_num, char *file_name);

};

//---------------------------------------------------------------------------
#endif
