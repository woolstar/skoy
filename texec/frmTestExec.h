//---------------------------------------------------------------------------

#ifndef frmTestExecH
#define frmTestExecH
#include <Classes.hpp>
#include <Controls.hpp>
#include <ExtCtrls.hpp>
#include <Grids.hpp>
#include <StdCtrls.hpp>
#include "TestExecutive.h"
#include "cgrid.h"
#include "StringColorGrid.h"
#include <Menus.hpp>
//template <class TestSuiteType> class TTestExecutive;
class TTestExecutive;
//---------------------------------------------------------------------------
class TfrmTestExecutive : public TForm
{
	__published:	// IDE-managed Components
	TLabel *lblTestList;
	TButton *btnRun;
	TButton *btnAbort;
	TButton *btnBootLoad;
	TButton *btnClearStatus;
	TMemo *memoStatus;
	TShape *shpExecStatus;
	TLabel *lblExecStatus;
	TStringColorGrid *strgrdTestList;
	TLabel *lblUser;
	TLabel *lblDUTSN;
	TLabel *Label5;
	TLabel *Label6;
	TMainMenu *MainMenu1;
	TMenuItem *About1;
	TMenuItem *Exit;
	TMenuItem *Edit2;
	TMenuItem *Help1;
	TMenuItem *Control1;
	TMenuItem *SetAllTeststoRun1;
	TMenuItem *SetAllTeststoSkip1;
	TMenuItem *InvertSkipRunStatus1;
	TMenuItem *AllowSkiponDoubleClick1;
	TMenuItem *SingleStepTestSteps1;
	TMenuItem *N1;
	TMenuItem *N2;
	TLabel *Label3;
	TLabel *Label2;
	TMenuItem *N3;
	TButton *btnPrintForm;
	TLabel *lblStatus;
	TButton *btnPrintValues;
	void __fastcall btnRunClick(TObject *Sender);
	void __fastcall btnBootLoaderClick(TObject *Sender);
	void __fastcall btnAbortClick(TObject *Sender);
	void __fastcall btnClearStatusClick(TObject *Sender);
	void __fastcall btnPrintFormClick(TObject *Sender);
	void __fastcall About1Click(TObject *Sender);
	void __fastcall strgrdTestListDblClick(TObject *Sender);
	void __fastcall InvertSkipRunStatus1Click(TObject *Sender);
	void __fastcall SetAllTeststoRun1Click(TObject *Sender);
	void __fastcall SetAllTeststoSkip1Click(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall AllowSkiponDoubleClick1Click(TObject *Sender);
	void __fastcall SingleStepTestSteps1Click(TObject *Sender);
	void __fastcall ExitClick(TObject *Sender);
	void __fastcall btnPrintValuesClick(TObject *Sender);

private:	// User declarations
public:		// User declarations
	__fastcall TfrmTestExecutive(TComponent* Owner);
	TTestExecutive *TestExecutive;


};
//---------------------------------------------------------------------------
extern PACKAGE TfrmTestExecutive *frmTestExecutive;
//---------------------------------------------------------------------------
#endif
