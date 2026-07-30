//---------------------------------------------------------------------------


#ifndef TestSuiteH
#define TestSuiteH
#include "Measurements.h"
#include "frmTestExec.h"



//defines for TTestSuite below to aid language flow in test steps inheriting TTestSuite
#define CLEANUP   _cleanup
#define CLEANUP_IF_ERROR   if(ExecutiveObj->ExecutiveState == TResults::eAbort && this->CurrentTestStep->Critical == false) goto CLEANUP;if(Results.Status == TResults::eError) goto CLEANUP;
#define CLEANUP_IF_FAIL    if(Results.Status == TResults::eFail || (ExecutiveObj->ExecutiveState == TResults::eAbort && this->CurrentTestStep->Critical == false)) goto CLEANUP;
//#define CLEANUP_IF_NOT    AppendStatusText(Results); if(Results.Status != TResults::ePass || (ExecutiveObj->ExecutiveState == TResults::eAbort && this->CurrentTestStep->Critical == false)){Results.Text.printf("FAILED: TestCondition '%s' ", Results.Text); Log(); goto CLEANUP;}{Results.Text.printf("PASSED: TestCondition '%s' ", Results.Text); Log();}
#define CLEANUP_IF_NOT     if(ExecutiveObj->ExecutiveState == TResults::eAbort && this->CurrentTestStep->Critical == false){goto CLEANUP;}if(Results.Status != TResults::ePass){Results.Text.printf("FAILED: TestCondition '%s' ", Results.Text); Log(); goto CLEANUP;}{Results.Text.printf("PASSED: TestCondition '%s' ", Results.Text); Log();}

#define RETURN_IF_ERROR   if(Results.Status == TResults::eError) return; if(ExecutiveObj->ExecutiveState == TResults::eAbort && this->CurrentTestStep->Critical == false){return;}
#define RETURN_IF_FAIL    if(Results.Status == TResults::eFail) return; if(ExecutiveObj->ExecutiveState == TResults::eAbort && this->CurrentTestStep->Critical == false){return;}
#define RETURN_IF_NOT     if(ExecutiveObj->ExecutiveState == TResults::eAbort && this->CurrentTestStep->Critical == false){return;}if(Results.Status != TResults::ePass){Results.Text.printf("FAILED: TestCondition '%s' ", Results.Text); Log(); return;}{Results.Text.printf("PASSED: TestCondition '%s' ", Results.Text); Log();}

#define IS 	Results.LineNumber = __LINE__; Results.FileName = __FILE__; Results =
#define DOES 	Results.LineNumber = __LINE__; Results.FileName = __FILE__; Results.LowLimit=NULL; Results.HighLimit = NULL; Results =

#define RETURN_PASS {(Results).Status = TResults::ePass; return;}
#define RETURN_FAIL {(Results).Status = TResults::eFail; (Results).LineNumber = __LINE__; (Results).FileName = __FILE__; return;}
#define RETURN_ERROR {(Results).Status = TResults::eError; (Results).LineNumber = __LINE__; (Results).FileName = __FILE__; return;}

#define RESULTS_PRINTF 	Results.Text.printf

//This is the prototype for any Test Step type of function
#define TEST_STEP void __stdcall

#define REGISTER_TEST_STEP(Test_Step_Name,Test_Step_Pointer,Critical,Dependency,Skip)     \
		Steps->Add ((void *) (new TTestStep ((#Test_Step_Pointer),(Test_Step_Name),(&Test_Step_Pointer),(Critical),(Dependency),(Skip),(&Results))));

//Used for the Macro made table of test steps
class TTestStep //definitions for array of test steps
{
public:
     typedef TEST_STEP (__closure *tTestStep) ();   //prototype and typedef for a Test Step function call

	 //dtor
	 ~TTestStep(){ delete Results;}
     //ctor
     TTestStep(char *sTest_Step_Pointer,     //name of the function call (created from macro)
	       char *sTest_Step_Name,
	       tTestStep pTest_Step_Pointer,    //pointer to function call
		  bool bCritical,
		  char *sDependency,
		  bool bSkip,
		  TResults *pResults)
	  {
		  FunctionCallName = sTest_Step_Pointer;
		  TestStepName = sTest_Step_Name;
		  TestStepCall = (tTestStep ) pTest_Step_Pointer;
		  Critical = bCritical;
		  Dependency = sDependency;
		   Skip = bSkip;
		   Results = pResults;
	  };

	 TResults StepResults;
	 char *FunctionCallName;
	char *TestStepName;
	//note this has to be done run-time due to the this ptr...thus array created in ctor..
	tTestStep TestStepCall;
	bool Critical;
	char *Dependency;
	bool Skip;


	//the follow are not in the parameters for the
	//TEST_STEP macro below but are hidden for now and for internal use only
	TResults *Results;
	int _index; //our test step number, in order, from REGISTER_TEST_STEP(...)

	String Parameters;

};

class TTestExecutive;

//this is in TTestSuite instead of Measurements.cpp as this will be native to a test step
#define Measure(parameter) Make_Measurement(parameter, __LINE__, __FILE__); if(!Simulate)Log(); if(Results.Status != TResults::ePass){ return;}
#define SIMULATION(param) if(Simulate == true) {Log_Measurement(param, __LINE__, __FILE__);} else {;}
class TTestSuite
{
public:
	//Ctor  (constructor)
	TTestSuite()  { Steps = new TList; Simulate = false; Results.Suite = this; Results.Status = TResults::ePass; OnGatherUserAndDUTInfo = NULL; OnInitializeExecutive = NULL;}

	TResults Results;   //encapsulated results structure... everything uses it to pass information

	//executive assigned items
//	void (__closure *AppendStatus) (TResults &Results);  //Assigned from TTestExecutive upon a RegisterTestSuite(...)
	void (__closure *AppendStatusText) (String &Text);  //Assigned from TTestExecutive upon a RegisterTestSuite(...)

	//Event Callbacks
	void (__closure *OnInitializeExecutive) (); //called when program is first initialized
	void (__closure *OnGatherUserAndDUTInfo)(); //called when test is run to gather user and DUT information

	TTestExecutive *ExecutiveObj;
	TThread *ExecutiveThreadObj;
	TfrmTestExecutive *ExecutiveOwner;

	//test step information
	TList  *Steps;      //TList of test steps from each REGISTER_TEST_STEP(...)
     bool Simulate; 		//encapsulated simulate flag to activate SIMULATION(...) macro (should also deal with device driver Simulation)
	TTestStep *CurrentTestStep;   //stuffed by the test executive (could be NULL);


     //Generic Test Step Helpers and Executive Helpers
     void SubStep(int step_num, String Title) {Results.CurrentSubStep = step_num; Results.CurrentSubStepTitle = Title;};

     //this is in TTestSuite instead of Measurements.cpp as this will be native to a test step
     virtual void Make_Measurement(TMeasurement &param, int line_num, char *file_name);    // TMeasurement line_num and file_name come from the macro for debugging of test steps
     virtual void Log_Measurement(TMeasurement &param, int line_num, char *file_name) = 0;

     //pure functions that must be written to handle how to log data in the derived TestSuite class
     virtual void Log() = 0;  //usually works with our TResults internal intance; called by test executive too
     virtual void Log(String Text) = 0; //logs text directly (can call Log after setting Results Text)

	 virtual const String & LogName() = 0 ;
	 virtual const String & DataFileName() = 0 ;

     //test information
     String UserName;
	 String SerialNumber;

	 String Name;

	 virtual void InitReporting() = 0; //initialize reporting before running first test step...  must be written

	 void TestWait(int msec, char *user_message) { String S; S.printf("Delaying by %0.3lf second%s... %s Please wait...", user_message, msec/1000.0, msec == 1000 ? "": "s"); Log(S); Sleep(msec);}
	 void TestWait(int msec) { String S; S.printf("Delaying by %0.3lf second%s... Please wait...", msec/1000.0, msec == 1000 ? "": "s"); Log(S); Sleep(msec);}


};

//---------------------------------------------------------------------------
#endif
