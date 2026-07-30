//---------------------------------------------------------------------------


#pragma hdrstop

#include "TestSuite.h"


//---------------------------------------------------------------------------

#pragma package(smart_init)
/*TTestSuite::TTestSuite()//TTestExecutive &Executive)
{


}
*/
//this is in TTestSuite instead of Measurements.cpp as this will be native to a test step
void TTestSuite::Make_Measurement(TMeasurement &param, int line_num, char *file_name)
{
     //this callback functionality allows multiple 'Execute Verb' functions
     //to be written per one single class, thus for example,
	 //VLINE can Execute both a measure voltage and measure frequency by setting the OnMeasure
     //if OnMeasure is not set, then the default ExecuteVerb will execute (pure and abstract, thus
     //must be written into each inherited class)

     if(Simulate)
     {
	  param.Results->Text = "Simulate: ";
	  param.Results->Status = TResults::ePass;
	  return;
     }

     if(param.OnMeasure == NULL)
     {
	  param.ExecuteVerb(); //&param);
	}
	else
	{
	  param.OnMeasure();
     }

	 if(param.Results->Status != TResults::eError && param.Results->Text != "")
		param.Results->Text.printf("Measurement: %s :::: Line %d: File: %s",
							  param.Results->Text,
							  line_num,
							  ExtractFileName(file_name)
							  );

}




