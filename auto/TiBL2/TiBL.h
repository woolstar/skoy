//---------------------------------------------------------------------------

#ifndef TiBLH
#define TiBLH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ComCtrls.hpp>
#include <Menus.hpp>
#include <Dialogs.hpp>
#include <ExtCtrls.hpp>
#include <ActnCtrls.hpp>
#include <ActnList.hpp>
#include <ActnMan.hpp>
#include <ActnMenus.hpp>
#include <ToolWin.hpp>
#include <XPStyleActnCtrls.hpp>
#include "IniFiles.hpp"

class TTiBLEngine;
//---------------------------------------------------------------------------
class TfrmTiBL2 : public TForm
{
__published:	// IDE-managed Components
	TMemo *Memo;
	TOpenDialog *OpenDialog1;
	TPanel *Panel1;
	TShape *Shape1;
	TButton *btProgram_Master;
	TShape *Shape2;
	TButton *btProgram_Slave;
	void __fastcall About1Click(TObject *Sender);
	void __fastcall Quit1Click(TObject *Sender);
	void __fastcall About2Click(TObject *Sender);
	void __fastcall btProgram_MasterClick(TObject *Sender);
	void __fastcall btProgram_SlaveClick(TObject *Sender);
	void __fastcall BriefClick(TObject *Sender);
	void __fastcall NormalClick(TObject *Sender);
	void __fastcall ChooseMASTERHexClick(TObject *Sender);
	void __fastcall ChooseSLAVEHexClick(TObject *Sender);
	void __fastcall SelectSerial1Click(TObject *Sender);
	void __fastcall FormMouseUp(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y);
	void __fastcall FormResize(TObject *Sender);
	void __fastcall SetRxDelay1Click(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
private:	// User declarations
public:		// User declarations
	__fastcall TfrmTiBL2(TComponent* Owner);
	void __fastcall SetCaption(void);
	void SetProgress1(double Fraction,TColor Color);
	void SetProgress2(double Fraction,TColor Color);

// This is a function that defines mprintf to write to a memo.
// It has variadic arguments ...
#define TiBL_mprintf OurTiBLForm->mprintf 
	void mprintf(char *format, ...);

	String Master_FileName,Slave_FileName;
	String SMemo;  // This is used by mprintf ...
	TIniFile *IniFile;
	unsigned int RxDelay;

	String FileName;
	TTiBLEngine *Engine;

	int SerialPortNumber;
	bool Success;


};
//---------------------------------------------------------------------------
extern PACKAGE TfrmTiBL2 *frmTiBL2Slave;
extern PACKAGE TfrmTiBL2 *frmTiBL2Master;
//---------------------------------------------------------------------------

#endif
