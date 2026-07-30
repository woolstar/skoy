//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
#include "frmTestExec.h"
#include "DUTBarCode.h"
#include "UserInfo.h"
#include "SkyStreamTextComm.h"
#include "TestExecutive.h"
#include "SkyStream_TestSteps.h"
#include "ABOUT_SkyStreamTest.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "cgrid"
#pragma link "StringColorGrid"
#pragma resource "*.dfm"
TfrmTestExecutive *frmTestExecutive;
#include "TiBL.h"

//---------------------------------------------------------------------------
__fastcall TfrmTestExecutive::TfrmTestExecutive(TComponent* Owner)
     : TForm(Owner)
{
String Msg;

//	 TestExecutive = new TTestExecutive<Skystream3_7_Test>(frmTestExecutive);
	 TestExecutive = new TTestExecutive(frmTestExecutive);
	 TestExecutive->RegisterTestSuite(new Skystream3_7_Test());
	 //if we have an OnInitialize callback set in the TestSuite, run it...
	 btnRun->Enabled = false;
	 btnClearStatus->Enabled = false;
	 btnPrintForm->Enabled = false;
	 this->Show();
	 if(TestExecutive->TestSuite->OnInitializeExecutive != NULL)
	 {
		 Msg="Running 'OnInitialize' Executive Routine due to Executive Initializing";
		 TestExecutive->TestSuite->AppendStatusText(Msg);   //log it in the executive window
		//we must set to ePass here as this is not under the normal test steps and items in this call below may not like the default of eReady
		 TestExecutive->TestSuite->Results.Status = TResults::ePass;

		 TestExecutive->TestSuite->OnInitializeExecutive();
		 TestExecutive->TestSuite->Log();
	 }

	 TestExecutive->Resume();
	 this->Caption = TestExecutive->TestSuite->Name+ " - Version " VERSION;
	 btnRun->Enabled = true;
	 btnClearStatus->Enabled = true;
	 btnPrintForm->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmTestExecutive::btnRunClick(TObject *Sender)
{

	 btnRun->Enabled = false;
	 btnClearStatus->Enabled = false;
	 btnPrintForm->Enabled = false;
	if(TestExecutive->TestSuite->OnGatherUserAndDUTInfo != NULL)
		TestExecutive->TestSuite->OnGatherUserAndDUTInfo();

	if ((frmDUTSerial->SerialNumber == "Cancel") || (frmUserInfo->UserName == "Cancel")){
		btnRun->Enabled = true;
		btnClearStatus->Enabled = true;
		btnPrintForm->Enabled = true;
		return;
	}
	lblDUTSN->Caption = frmDUTSerial->SerialNumber;
	TestExecutive->TestSuite->SerialNumber = frmDUTSerial->SerialNumber;

	lblUser->Caption = frmUserInfo->UserName;
	TestExecutive->TestSuite->UserName = frmUserInfo->UserName;

	TestExecutive->StartTest = true; //Run_Test_Steps();
}
//---------------------------------------------------------------------------

void __fastcall TfrmTestExecutive::btnBootLoaderClick(TObject *Sender)
{
	int answer;
	answer = Application->MessageBox("Are you sure you want to run the Boot Loaders?", "Download?", MB_YESNO);
	if (answer == IDNO) {
		return;
	}
 //	TEST_STEP Skystream3_7_Test::BootLoaders


}
//---------------------------------------------------------------------------

void __fastcall TfrmTestExecutive::btnClearStatusClick(TObject *Sender)
{
//	if (lblExecStatus->Caption != "RUNNING") {
	if(TestExecutive->ExecutiveState != TResults::eRunning) {
		memoStatus->Lines->Clear();
		TestExecutive->ExecutiveState = TResults::eIdle;
		TestExecutive->RegisterTestSuite(TestExecutive->TestSuite);
		TestExecutive->UpdateForm();
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmTestExecutive::btnPrintFormClick(TObject *Sender)
{
	if(TestExecutive->ExecutiveState != TResults::eRunning) {
//	if (lblExecStatus->Caption != "RUNNING") {
//	TPrinter* newPrinter;
// Assign new printer object separate from default Printer() function
//	newPrinter = new TPrinter;
//	newPrinter->Orientation = poLandscape;

	Printer()->Orientation = poLandscape;
	//Printer()->MarginLeft = 0.5;
	this->Print();
	}
}
//---------------------------------------------------------------------------



void __fastcall TfrmTestExecutive::btnAbortClick(TObject *Sender)
{
//	btnRun->Enabled = true;
//	btnClearStatus->Enabled = true;
	if(TestExecutive->ExecutiveState == TResults::eRunning)
	{
	  TestExecutive->ExecutiveState = TResults::eAbort;
	  TestExecutive->TestSuite->Log("  ****     USER ABORTING TEST     **** ");
	  TestExecutive->UpdateForm();
	}//otherwise, we may crash...
}
//---------------------------------------------------------------------------

void __fastcall TfrmTestExecutive::About1Click(TObject *Sender)
{
	AboutBox_SkystreamTest->ShowModal();
}
//---------------------------------------------------------------------------


void __fastcall TfrmTestExecutive::strgrdTestListDblClick(TObject *Sender)
{

	if(AllowSkiponDoubleClick1->Checked == false) return;

	if(TestExecutive->ExecutiveState == TResults::eIdle)
	{
		if(strgrdTestList->Col == 1)
		{
			int index;
			TTestStep *step;
			index = strgrdTestList->Row - 1;
			step = (TTestStep *)TestExecutive->TestSuite->Steps->Items[index];
			step->Skip = !step->Skip;
		TestExecutive->RegisterTestSuite(TestExecutive->TestSuite);
		}
   }
}
//---------------------------------------------------------------------------

void __fastcall TfrmTestExecutive::InvertSkipRunStatus1Click(TObject *Sender)
{

	int index;
	TTestStep *step;
	int ubound;

	if(AllowSkiponDoubleClick1->Checked == false) return;

	ubound = TestExecutive->TestSuite->Steps->Count;

	for(index = 0; index < ubound; index ++)
	{
		step = (TTestStep *)TestExecutive->TestSuite->Steps->Items[index];
		step->Skip = !step->Skip;
	}

	TestExecutive->RegisterTestSuite(TestExecutive->TestSuite);

}
//---------------------------------------------------------------------------

void __fastcall TfrmTestExecutive::SetAllTeststoRun1Click(TObject *Sender)
{
	int index;
	TTestStep *step;
	int ubound;

	if(AllowSkiponDoubleClick1->Checked == false) return;

	ubound = TestExecutive->TestSuite->Steps->Count;

	for(index = 0; index < ubound; index ++)
	{
		step = (TTestStep *)TestExecutive->TestSuite->Steps->Items[index];
		step->Skip = false;
	}

	TestExecutive->RegisterTestSuite(TestExecutive->TestSuite);
}
//---------------------------------------------------------------------------

void __fastcall TfrmTestExecutive::SetAllTeststoSkip1Click(TObject *Sender)
{
	int index;
	TTestStep *step;
	int ubound;

	if(AllowSkiponDoubleClick1->Checked == false) return;

	ubound = TestExecutive->TestSuite->Steps->Count;

	for(index = 0; index < ubound; index ++)
	{
		step = (TTestStep *)TestExecutive->TestSuite->Steps->Items[index];
		step->Skip = true;
	}

	TestExecutive->RegisterTestSuite(TestExecutive->TestSuite);
}
//---------------------------------------------------------------------------

void __fastcall TfrmTestExecutive::FormClose(TObject *Sender, TCloseAction &Action)
{    int answer;

	answer = Application->MessageBox("Are you sure you wish to Quit?", "Quit?", MB_YESNO);
	if (answer == IDNO) {
		Action = caNone;
		return;
	}
	if(TestExecutive->Suspended == true)
	{
		Application->MessageBox("Please wait for the auto running Executive OnInitialize routine to finish", "Auto running in progress...", MB_OK);
		Action = caNone;

		return;
	}

	btnAbortClick(this);
	TestExecutive->Terminate();
	TestExecutive->WaitFor();
	delete TestExecutive;

	exit(0);
}
//---------------------------------------------------------------------------

void __fastcall TfrmTestExecutive::AllowSkiponDoubleClick1Click(TObject *Sender)
{
	AllowSkiponDoubleClick1->Checked = !AllowSkiponDoubleClick1->Checked;
}
//---------------------------------------------------------------------------

void __fastcall TfrmTestExecutive::SingleStepTestSteps1Click(TObject *Sender)
{
	SingleStepTestSteps1->Checked = !SingleStepTestSteps1->Checked;

}
//---------------------------------------------------------------------------

void __fastcall TfrmTestExecutive::ExitClick(TObject *Sender)
{    int answer;

	answer = Application->MessageBox("Are you sure you wish to Quit?", "Quit?", MB_YESNO);
	if (answer == IDNO) {
		Action = caNone;
		return;
	}
	if(TestExecutive->Suspended == true)
	{
		Application->MessageBox("Please wait for the auto running Executive OnInitialize routine to finish", "Auto running in progress...", MB_OK);
		Action = caNone;

		return;
	}

	btnAbortClick(this);
	TestExecutive->Terminate();
	TestExecutive->WaitFor();
	delete TestExecutive;

	exit(0);
}
//---------------------------------------------------------------------------


void __fastcall TfrmTestExecutive::btnPrintValuesClick(TObject *Sender)
{
	String	fileName ;
	char str[256] ;
	const char * p ;

	if(TestExecutive->ExecutiveState == TResults::eRunning)
		return ;

	fileName= TestExecutive-> TestSuite-> DataFileName() ;
	p= fileName.c_str() ;
	if (! * p) {
		MessageBox(NULL, "No data file to print", "Print Values", MB_OK | MB_ICONERROR ) ;
		return ;
	}

	ShellExecute(NULL, "print", p, NULL, NULL, 0) ;
}
//---------------------------------------------------------------------------

