//---------------------------------------------------------------------------


#include <vcl.h>
#pragma hdrstop
#include "TestExecutive.h"
#include "TestSuite.h"
#include "About.h"

#include "inifiles.hpp"
#include <stdio.h>
//---------------------------------------------------------------------------

#pragma package(smart_init)

//---------------------------------------------------------------------------

//   Important: Methods and properties of objects in VCL can only be
//   used in a method called using Synchronize, for example:
//
//      Synchronize(UpdateCaption);
//
//   where UpdateCaption could look like:
//
//      void __fastcall Unit2::UpdateCaption()
//      {
//        Form1->Caption = "Updated in a thread";
//      }
//---------------------------------------------------------------------------

#include "SkyLoad.h"

enum EStatusColor {
     eColorIdle = 		clGray,
     eColorReady = 		clWhite,
     eColorRunning = 	clYellow,
	eColorSkipped = 	clAqua,
     eColorError = 		clWebDarkOrange,
     eColorAborted = 	clPurple,
     eColorPass = 		clLime,
     eColorFail = 		clRed
};

static  const char *sStatus[] = {"Idle", "Ready", "Running...", "Skipped", "Pass", "Fail", "Error", "Aborted"};
static  const EStatusColor colorStatus[] = {eColorIdle, eColorReady, eColorRunning, eColorSkipped, eColorPass, eColorFail, eColorError, eColorAborted};


void  __fastcall TTestExecutive::CallSkyLoadForm()
{
     frmSkyLoad2->btUploadClick(NULL);
}
void TTestExecutive::syncDo_SkyLoad()
{
     Synchronize(&CallSkyLoadForm);
}
void __fastcall TTestExecutive::BeforeDestruction()
{

	TThread::BeforeDestruction();
	delete TestSuite;
}
TTestExecutive::TTestExecutive(TfrmTestExecutive *AOwner)
	: TThread(true)
{

	Owner = (TfrmTestExecutive *)AOwner;
     ExecutiveState = TResults::eIdle;

     Owner->strgrdTestList->Cells[0][0] = "Step";
     Owner->strgrdTestList->Cells[1][0] = "Run";
     Owner->strgrdTestList->Cells[2][0] = "Test Step";
     Owner->strgrdTestList->Cells[3][0] = "Status";
     UpdateForm();

}

void TTestExecutive::RegisterTestSuite(TTestSuite *OurTest)
{

     TTestStep *test;
     int ubound;
     int step_index;

     TestSuite = OurTest;

	//set TestSuite Function call "callbacks" and pointers
     TestSuite->AppendStatusText =  AppendStatusString;
//	 TestSuite->AppendStatus 	 =  AppendStatus;
     TestSuite->ExecutiveThreadObj = (TThread *) this;
     TestSuite->ExecutiveObj = this;
     TestSuite->ExecutiveOwner = Owner;

     ubound = TestSuite->Steps->Count;

     for(step_index = 0; step_index < ubound; step_index++)
     {
	  TTestStep *test;
	  test = (TTestStep *) TestSuite->Steps->Items[step_index];
	  test->_index = step_index + 1;
	  test->StepResults.Suite = OurTest;

	  if(Owner->strgrdTestList->RowCount <= (step_index + 1))
	  {
	       Owner->strgrdTestList->RowCount = step_index + 2;
	  }

	  Owner->strgrdTestList->Cells[0][step_index+1] = String(step_index + 1);
	  Owner->strgrdTestList->Cells[1][step_index+1] = test->Skip ? "Skip" : "Run";
	  Owner->strgrdTestList->Cells[2][step_index+1] = test->TestStepName;
	  Owner->strgrdTestList->Cells[3][step_index+1] = sStatus[test->Results->Status = TResults::eReady];
	  Owner->strgrdTestList->CellBGColor[3][step_index+1] = Owner->strgrdTestList->Color;
	  Owner->strgrdTestList->CellBGColor[1][step_index+1] = (TColor)(test->Skip ? eColorSkipped : eColorReady);
	}


}
//---------------------------------------------------------------------------
void __fastcall TTestExecutive::Execute()
{
	//---- Place thread code here ----

	while(!Terminated)
	{
	  if(StartTest == true && ExecutiveState == TResults::eIdle)
	  {
		  StartTest = false;
		  ExecutiveState = TResults::eRunning;
		  if(ExecutiveState == TResults::eRunning && StartTest == false)
		  {
		    RegisterTestSuite(TestSuite); //will initialize TStringColorGrid
		    Run_Test_Steps();
		  }
	  }
	  Sleep(100);
     }
}



void TTestExecutive::AppendStatusString(String &Text)
{
     Owner->memoStatus->Lines->Append(Text);
}


//---------------------------------------------------------------------------
void TTestExecutive::Run_Test_Steps()
{

     TTestStep *test;
     EDependStatus depend_status; //dependency status

     int index = 0;
     int ubound;
     int step_index;
     String MessageText;


	Owner->memoStatus->Lines->Append("=========================================");
	TestSuite->InitReporting();
	TestSuite->Results.Status = TResults::eRunning;

     UpdateForm();

     //iterate through each test step defined in the macros list

	ubound = TestSuite->Steps->Count;

     for(step_index = 0; step_index < ubound; step_index++)
     {

	  test = (TTestStep *) TestSuite->Steps->Items[step_index];
	  TestSuite->CurrentTestStep = test;
	  TestSuite->Results.CurrentSubStep = 0;
	  TestSuite->Results.CurrentSubStepTitle = "";

	  if(Owner->SingleStepTestSteps1->Checked == true
	     && ExecutiveState == TResults::eRunning
	     && test->Skip == false)
	  {
	       String NextTest;
	       NextTest.printf("Click OK to Step into the next Test Step: \"%s\"", test->TestStepName);
	       Application->MessageBox(NextTest.c_str(),"Single Step Test Steps Mode", MB_OK);
	  }

	  index++;
	  test->_index = index;
	  if(!test->Skip || test->Critical)
	  {
		  if((ExecutiveState != TResults::eAbort) || test->Critical)
		  {
		    depend_status = CheckDependency(test);

		    switch(depend_status)
		    {
		    case eDependNotRun: //not run due to dependency
		    {
			 test->StepResults.Text.cat_printf("\"%s\" using function call \'%s\' not run due to dependency '%s' not running",
							test->TestStepName,
							test->FunctionCallName,
							test->Dependency);
			 test->StepResults.Status = TResults::eError;
			 ExecutiveState = TResults::eAbort;
			 TestSuite->Results = test->StepResults;

		    }
		    break;

		    case eDependOK:
		    {

			 test->StepResults.Status = TResults::eRunning;
			 test->StepResults.Text = "";

			 TestSuite->Results = test->StepResults;
			 if(TestSuite->Results.Text != "")
				TestSuite->Log();

			 TestSuite->Results.Text.printf("RUNNING STEP: %s ",test->TestStepName);
			 if(TestSuite->Results.Text != "")
				TestSuite->Log();

			 test->StepResults.Text = "";
			 test->StepResults.Status = TResults::eRunning;
			 UpdateForm(test);

			 test->StepResults.Status = TResults::ePass;  //assume the best
			 TestSuite->Results = test->StepResults;

			 // to be overwritten if something happens in the test step
			 test->StepResults.Text.printf("%s Passed...", test->TestStepName);
			 (test->TestStepCall)();   //call the test step function by pointer

		    }
		    break;

		    case eDependForwardLooking:
		    {
			 test->StepResults.Text.cat_printf("%s not run due to forward looking dependency '%s'",test->TestStepName, test->Dependency);
			 test->StepResults.Status = TResults::eError;
			 TestSuite->Results = test->StepResults;
			 ExecutiveState = TResults::eAbort;
		    }
		    break;

		    case eDependNotFound:
		    {
			 test->StepResults.Text.cat_printf("%s not run due to dependency '%s' not being found",test->TestStepName, test->Dependency);
			 test->StepResults.Status = TResults::eError;
			 TestSuite->Results = test->StepResults;
			 ExecutiveState = TResults::eAbort;
		    }
		    break;

		    } // end switch case of dependency
		  }
		  else  //executive aborting
		  {
		    TestSuite->Results.Text.cat_printf("%s not run due to Executive Aborting", test->TestStepName);
		    TestSuite->Results.Status = TResults::eAbort;
		    test->StepResults = TestSuite->Results;

		  }  // end of if Test Executive state (aborting or otherwise)


	  } // end of skip test or critical test

	  test->StepResults = TestSuite->Results;
	  //TestSuite->Log(test->StepResults.Text);
	  if(TestSuite->Results.Text != "")
		TestSuite->Log();
	  UpdateForm(test);

	  if(test->Skip)
	  {
		  test->StepResults.Status = TResults::eSkip;
		  test->StepResults.Text.cat_printf("SKIPPED STEP: %s ...", test->TestStepName);
		  TestSuite->Results = test->StepResults;
		  TestSuite->Log(test->StepResults.Text);
		  UpdateForm(test);
	  }
	  else
	  {
		  //Results from the test step are passed back via
		  //TestSuite's single instance and single Results instance

		  if(test->StepResults.Status != TResults::ePass)
		  {
		    ExecutiveState = TResults::eAbort;
		  }




		  if(TestSuite->Results.Status == TResults::ePass)
		  {
		    test->StepResults.Text.printf("PASSED STEP: %s", test->TestStepName);
		    TestSuite->Results = test->StepResults;
//		   TestSuite->Log(test->StepResults.Text);
	       }
	       else
	       {
		    test->StepResults.Text.printf("%s STEP: %s", TestSuite->Results.Status == TResults::eAbort ? "ABORTING" : "FAILED", test->TestStepName);
		    TestSuite->Results = test->StepResults;
//		TestSuite->Log(test->StepResults.Text);
	       }

		  if(test->StepResults.Text != "")
			  TestSuite->Log(test->StepResults.Text);

	       UpdateForm(test);
	  }

     } // end of for each test step loop

     //determing final status
	if(ExecutiveState != TResults::eRunning)
	{
	  TestSuite->Results.Text = "FINAL STATUS: FAILED";
	  TestSuite->Log();
	  ExecutiveState = TResults::eFail;
	  TestSuite->Results.Status = TResults::eFail;
	  Beep();Sleep(500);Beep();Sleep(500);
	}
	else
	{
	  TestSuite->Results.Text = "FINAL STATUS: PASSED";
	  TestSuite->Log();
	  ExecutiveState = TResults::ePass;
	  TestSuite->Results.Status = TResults::ePass;
	}

	Beep();
	UpdateForm(NULL); //changes selected test step to row 0  (no selection)

	ExecutiveState = TResults::eIdle;

	frmTestExecutive->btnRun->Enabled = true;
	frmTestExecutive->btnClearStatus->Enabled = true;
	frmTestExecutive->btnPrintForm->Enabled = true;
}

void __fastcall TTestExecutive::RedrawForm()
{
	Owner->strgrdTestList->Visible = true;
}

void __fastcall TTestExecutive::UpdateForm()
{
     switch(ExecutiveState)
     {
     case TResults::eIdle:
	  Owner->shpExecStatus->Brush->Color =   (TColor) eColorIdle;
	  Owner->lblExecStatus->Caption = "IDLE";
	  break;
     case TResults::eRunning:
	  Owner->shpExecStatus->Brush->Color =   (TColor) eColorRunning;
	  Owner->lblExecStatus->Caption = "RUNNING";
	  break;
     case TResults::eAbort:
	  Owner->shpExecStatus->Brush->Color =   (TColor) eColorAborted;
	  Owner->lblExecStatus->Caption = "ABORTING";
	  break;
     case TResults::ePass:
	  Owner->shpExecStatus->Brush->Color =   (TColor) eColorPass;
	  Owner->lblExecStatus->Caption = "PASS";
	  break;
     case TResults::eFail:
	  Owner->shpExecStatus->Brush->Color =   (TColor) eColorFail;
	  Owner->lblExecStatus->Caption = "FAIL";
	  break;
     case TResults::eError:
	  Owner->shpExecStatus->Brush->Color =   (TColor) eColorError;
	  Owner->lblExecStatus->Caption = "ERROR";
	  break;
     }
     //Synchronize(RedrawForm);
     RedrawForm();
}

void __fastcall TTestExecutive::UpdateForm(TTestStep *CurrentTest)
{
     TGridRect Sel;
     int Row;
     if(CurrentTest == NULL)
     {
	  Row = 0;
     }
     else
	  Row = CurrentTest->_index;

     Sel.Top = Row;
     Sel.Left = 0;
     Sel.Bottom = Row;
     Sel.Right = 3;

     Owner->strgrdTestList->Selection = Sel;
     if(CurrentTest != NULL)
     {
	  Owner->strgrdTestList->Cells[3][CurrentTest->_index] = sStatus[CurrentTest->Results->Status];
	  Owner->strgrdTestList->CellBGColor[3][CurrentTest->_index] = (TColor)colorStatus[CurrentTest->Results->Status];

     }
     UpdateForm();

}

TTestExecutive::EDependStatus __fastcall TTestExecutive::CheckDependency(TTestStep *CurrentTest)
{

     TTestStep *test;

     //compare for "None" as a Dependency using AnsiCompareText which is case-insensitive
     if(!AnsiCompareText(CurrentTest->Dependency, "None"))  //like !strcmp but case insensitive
     {
	  return  eDependOK;
     }
     int ubound;
     int step_index;
     ubound = TestSuite->Steps->Count;


     //iterate
     for(step_index = 0; step_index < CurrentTest->_index && step_index < ubound; step_index++)
     {
	  test = (TTestStep *) TestSuite->Steps->Items[step_index];
	  //a previous test's name that was previously run matches Current test dependency name
	  if(!AnsiCompareText(test->TestStepName,CurrentTest->Dependency))
	  {
	       //if the previous test was successful, then this dependency is OK...
	       if(test->StepResults.Status == TResults::ePass)
		    return eDependOK;
	       else
		    return eDependNotRun;
	  }
     }


     for(step_index = CurrentTest->_index; step_index < ubound; step_index++)
     {
	  test = (TTestStep *) TestSuite->Steps->Items[step_index];

	  if(!AnsiCompareText(test->TestStepName,CurrentTest->Dependency))
	       return eDependForwardLooking;

     }

     return eDependNotFound;

}
