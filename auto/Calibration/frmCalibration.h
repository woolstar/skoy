//---------------------------------------------------------------------------

#ifndef frmCalibrationH
#define frmCalibrationH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include "SkyStreamTextComm.h"
//---------------------------------------------------------------------------
class TfrmCalibrate : public TForm
{
__published:	// IDE-managed Components
	TMemo *Memo1;
	TEdit *edtCalID;
	TButton *Button1;
	TLabel *Label1;
	TEdit *edtMeasured;
	TLabel *Label2;
	void __fastcall Button1Click(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TfrmCalibrate(TComponent* Owner);

	__property TSkyStreamTextComm *Driver = {read = get_Driver, write = set_Driver};
	void set_Driver(TSkyStreamTextComm *DriverInstance);
	CSerialPort *get_Driver();
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmCalibrate *frmCalibrate;
//---------------------------------------------------------------------------
#endif
