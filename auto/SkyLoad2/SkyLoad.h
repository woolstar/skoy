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
//---------------------------------------------------------------------------
class TfrmSkyLoad2 : public TForm
{
__published:	// IDE-managed Components
	TMainMenu *MainMenu1;
	TMenuItem *Configure1;
	TMenuItem *Help1;
	TMenuItem *HTUse1;
	TMemo *Memo;
	TMenuItem *Port1;
	TMenuItem *SelectSerial1;
	TMenuItem *N2;
	TMenuItem *SWWPUSB1;
	TOpenDialog *OpenDialog1;
	TPanel *Panel1;
	TShape *Shape1;
	TButton *btUpload;
	TMenuItem *mBrief;
	TMenuItem *mBeep;
	TMenuItem *File1;
	TMenuItem *N1;
	TMenuItem *Quit1;
	TMenuItem *About2;
	TMenuItem *ChooseOutFile;
	TMenuItem *N3;
	TMenuItem *SetRxDelay1;
	TMenuItem *TL2321;
	TLabel *lbTime;
	TMenuItem *ShowHex1;
	TMenuItem *SyncCheck1;
	TEdit *teProgress;
	TLabel *lbPageCount;
	void __fastcall HTUse1Click(TObject *Sender);
	void __fastcall Quit1Click(TObject *Sender);
	void __fastcall About2Click(TObject *Sender);
	void __fastcall btUploadClick(TObject *Sender);
	void __fastcall mBriefClick(TObject *Sender);
	void __fastcall mBeepClick(TObject *Sender);
	void __fastcall ChooseMASTERHexClick(TObject *Sender);
	void __fastcall SelectSerial1Click(TObject *Sender);
	void __fastcall FormMouseUp(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y);
	void __fastcall FormResize(TObject *Sender);
	void __fastcall SetRxDelay1Click(TObject *Sender);
	void __fastcall Button1Click(TObject *Sender);
	void __fastcall ShowHex1Click(TObject *Sender);
	void __fastcall SyncCheck1Click(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
private:	// User declarations
public:		// User declarations
	__fastcall TfrmSkyLoad2(TComponent* Owner);
	void __fastcall SetCaption(void);
	String ErrorString;
// This is a function that defines mprintf to write to a memo.
// It has variadic arguments ...
void mprintf(char *format, ...);
void SetProgressBar(double Fraction,TColor Color);
	int UseComNumber;
	bool Success;
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmSkyLoad2 *frmSkyLoad2;
//---------------------------------------------------------------------------

#endif
