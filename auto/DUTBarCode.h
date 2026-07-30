//---------------------------------------------------------------------------

#ifndef DUTBarCodeH
#define DUTBarCodeH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <Mask.hpp>
//---------------------------------------------------------------------------
class TfrmDUTSerial : public TForm
{
__published:	// IDE-managed Components
	TLabel *Label2;
	TButton *btnCancel;
	TMaskEdit *medtSerialNumber;
	TButton *btnOK;
	void __fastcall btnCancelClick(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall medtSerialNumberChange(TObject *Sender);
	void __fastcall btnOKClick(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TfrmDUTSerial(TComponent* Owner);
	bool Cancel;
	String SerialNumber;
	String DUTSN_ProductCode;
	String DUTSN_WorkWeek;
	String DUTSN_Year;
	String DUTSN_SequenceNumber;

};
//---------------------------------------------------------------------------
extern PACKAGE TfrmDUTSerial *frmDUTSerial;
//---------------------------------------------------------------------------
#endif
