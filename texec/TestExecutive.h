//---------------------------------------------------------------------------


#include "frmTestExec.h"
//#include "TestSuite.h"
#ifndef TestExecutiveH
#define TestExecutiveH
//---------------------------------------------------------------------------
#include <Classes.hpp>

class TfrmTestExecutive;
class TTestSuite;
//class TTestStep;
#include "TestSuite.h"
class TTestStep;
//---------------------------------------------------------------------------
//template <class TestSuiteType>

class TTestExecutive : public TThread
{
private:
protected:

     enum EDependStatus {eDependNotRun = -1,  eDependOK,  eDependForwardLooking, eDependNotFound} ;

     void __fastcall Execute();
     TfrmTestExecutive *Owner;
     EDependStatus  __fastcall CheckDependency(TTestStep *CurrentTest);
     void __fastcall UpdateForm(TTestStep *CurrentTest);
     void __fastcall RedrawForm();
//	 void  AppendStatus(TResults &Results);
//	 void  RecordRawData(String &Text);
	 
public:

     String DataFileName;
     String LogFileName;
     String FolderName;
     bool StartTest;

     TTestExecutive(TfrmTestExecutive *AOwner);
	void __fastcall BeforeDestruction();
	void  Run_Test_Steps();
     void __fastcall UpdateForm();
     void  AppendStatusString(String &Text);
     //TestSuiteType *Suite;

     void RegisterTestSuite(TTestSuite *OurTest);
//	TestSuiteType *TestSuite;
     TTestSuite *TestSuite;
	 TResults::EStatus ExecutiveState;
	 void syncDo_SkyLoad();
	 void  __fastcall CallSkyLoadForm();



protected:

};


//---------------------------------------------------------------------------

#endif
