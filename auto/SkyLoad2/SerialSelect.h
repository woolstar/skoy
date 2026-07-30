//---------------------------------------------------------------------------

#ifndef SerialSelectH
#define SerialSelectH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TPortSelectForm : public TForm
{
__published:	// IDE-managed Components
	TRadioGroup *RadioGroup1;
	TButton *btOK;
	void __fastcall btOKClick(TObject *Sender);
private:	// User declarations
public:		// User declarations
void __fastcall Setup(void);
	__fastcall TPortSelectForm(TComponent* Owner);
};

//---------------------------------------------------------------------------
extern unsigned int SerialPortNumber;
extern PACKAGE TPortSelectForm *PortSelectForm;
//---------------------------------------------------------------------------
#endif
