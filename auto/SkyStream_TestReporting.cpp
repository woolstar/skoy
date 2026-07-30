//---------------------------------------------------------------------------


#pragma hdrstop

#include "SkyStream_TestReporting.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)
#include "DateUtils.hpp"
#include <stdio.h>

#define RETURN_PTR_ERROR {(Results)->Status = TResults::eError; return;}

TSkyStream3_7_Reporting::TSkyStream3_7_Reporting(TTestSuite *Suite)
{
	TestSuite = Suite;
	Results = &(TestSuite->Results);
	initialized = false;
}

void TSkyStream3_7_Reporting::Initialize()
{
	String MessageText;

	 if(!DirectoryExists(FolderName))
	  if(!ForceDirectories(FolderName))
	  {
		   Results->Text.printf("There was a problem creating directory %s", FolderName.c_str());
		   RETURN_PTR_ERROR;
	  }

	 if(FileExists(DataFileName))
	 {
	  Results->Text.printf("Data File already exists!: %s", DataFileName.c_str());
	  RETURN_PTR_ERROR;
	 }

	 if(FileExists(LogFileName))
	 {
	  Results->Text.printf("Log File already exists!: %s", LogFileName.c_str());
	  RETURN_PTR_ERROR;
	 }

	 {
	  FILE *fh;
	  String DataFileHeader = "Time Stamp,Test Step,Substep,Substep Title,Param Name,LowLimit,Value,HighLimit,Results";

	  if((fh = fopen(DataFileName.c_str(),"w"))<= 0)
	  {
		   Results->Text.printf("Cannot create File!: %s", DataFileName.c_str());
		   RETURN_PTR_ERROR;
	  }

	  if(fprintf(fh, "%s\n", DataFileHeader.c_str()) < DataFileHeader.Length())
	  {
		   Results->Text.printf("Cannot write enough bytes to Data File!: %s", DataFileName.c_str());
		   fclose(fh);
		   RETURN_PTR_ERROR;
	  }

	  fclose(fh);
	 }

	 //log our softrware version number, serial number, UserName etc.

	 MessageText.printf("%s,%s,%d,%s,%s,%s\n",
				   FormatDateTime("mm/dd/yyy hh:nn:ss.zzz", Now()),
				   "",//TestSuite->CurrentTestStep->TestStepName,
				   0, //Results->CurrentSubStep,
				   TestSuite->ExecutiveOwner->Caption,		//"", //Results->CurrentSubStepTitle,
				   "Application Version",
				   "");
	 DBLog_Text(MessageText );


	 MessageText.printf("%s,%s,%d,S%s,,%s\n",
				   FormatDateTime("mm/dd/yyy hh:nn:ss.zzz", Now()),
				   "",//TestSuite->CurrentTestStep->TestStepName,
				   0, //Results->CurrentSubStep,
				   TestSuite->SerialNumber,		//"", //Results->CurrentSubStepTitle,
				   "DUT Serial Number");
	 DBLog_Text(MessageText );

	 MessageText.printf("%s,%s,%d,%s,,%s\n",
				   FormatDateTime("mm/dd/yyy hh:nn:ss.zzz", Now()),
				   "",//TestSuite->CurrentTestStep->TestStepName,
				   0, //Results->CurrentSubStep,
				   TestSuite->UserName,			//"", //Results->CurrentSubStepTitle,
				   "User");
	 DBLog_Text(MessageText );

	 MessageText.printf("%s,%s,%d,%s,,%s\n",
				   FormatDateTime("mm/dd/yyy hh:nn:ss.zzz", Now()),
				   "",//TestSuite->CurrentTestStep->TestStepName,
				   0, //Results->CurrentSubStep,
				   getenv("COMPUTERNAME"),	    //"", //Results->CurrentSubStepTitle,
				   "Machine Name");
	 DBLog_Text(MessageText);

	 initialized = true;

	 //initial messages
	 MessageText.printf("SkyStream Inverter Testrig Software Version %s", VERSION);
	 Log(MessageText);

	 MessageText.printf("Starting Test for DUT S/N: %s User: %s: Machine Name: %s", TestSuite->SerialNumber, TestSuite->UserName, getenv("COMPUTERNAME"));
	 Log(MessageText);

	 MessageText.printf("Data Directory is: %s", FolderName.c_str());
	 Log(MessageText);

	 MessageText.printf("Data File is: %s", DataFileName.c_str());
	 Log(MessageText);

	 MessageText.printf("Log File is: %s", LogFileName.c_str());
	 Log(MessageText);
}

void TSkyStream3_7_Reporting::Log(String &Text)
{
	 int bytes = 0;
	 if(Text == "")
		return;

	 String OurText = Text; //copy the message in...
	 String OurFileName = "";

	 if(OurFileName != NULL)
		 OurFileName = ExtractFileName (Results->FileName);

	 if(Results->Status == TResults::eFail)
		OurText.printf("%s: Line %d: File %s", Text.c_str(), Results->LineNumber, OurFileName.c_str());

	 if(Results->Status == TResults::eError)
		OurText.printf("%s: Line %d: File %s", Text.c_str(), Results->LineNumber, OurFileName.c_str());

	 String output;
	 FILE *fh;

	 output = FormatDateTime("mm/dd/yyy hh:nn:ss.zzz", Now()) + ": ";

	 output +=  OurText;

	 TestSuite->AppendStatusText(output);   //log it in the executive window

	if(	initialized != true)
		return;

	 if((fh = fopen(LogFileName.c_str(),"a+")) <= 0)
	 {
	  Results->Text.printf("Cannot open Log File!: %s", LogFileName.c_str());
	  RETURN_PTR_ERROR;

	 }
	 bytes = fprintf(fh, "%s\n", output.c_str());
	 if(bytes < output.Length())
	 {
	  Results->Text.printf("Cannot write enough bytes (%i vs %i) to Log File!: %s", bytes, output.Length(), LogFileName.c_str());
//	  fclose(fh);
//	  RETURN_PTR_ERROR;
	 }
	 fclose(fh);
	 Results->Text = "";
}
void TSkyStream3_7_Reporting::Log()
{
	 Log(Results->Text);
}


void TSkyStream3_7_Reporting::DBLog_Text(String Text)
{
	 FILE *fh;

	if(initialized !=true)
		return;

	 if((fh = fopen(DataFileName.c_str(),"a+")) <= 0)
	 {
	  Results->Text.printf("Cannot open DBLog File!: %s", DataFileName.c_str());
	  RETURN_PTR_ERROR;
	 }
	 if(fprintf(fh, "%s", Text.c_str()) < Text.Length())
	 {
	  Results->Text.printf("Cannot write enough bytes to Data File!: %s", DataFileName.c_str());
	  fclose(fh);
	  RETURN_PTR_ERROR;
	 }

	 fclose(fh);

}

void TSkyStream3_7_Reporting::Log_Measurement(TMeasurement &param, int line_num, char *file_name)
{
	 String Data;

	 Data = param.LogData(); //call each parameter's self aware "on how to log my own data"

	 DBLog_Text(Data);
}



