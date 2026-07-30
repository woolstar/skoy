//---------------------------------------------------------------------------

#ifndef SetRxDelayH
#define SetRxDelayH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include "TiBL.h"
//---------------------------------------------------------------------------
class TRxDelayForm : public TForm
{
__published:	// IDE-managed Components
	TEdit *bxRxDelay;
	TLabel *Label1;
	TLabel *Label2;
	TButton *Button1;
	void __fastcall Button1Click(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TRxDelayForm(TComponent* Owner);
	TfrmTiBL2 *OurTiBLForm;
};
//---------------------------------------------------------------------------
extern PACKAGE TRxDelayForm *RxDelayForm;
//---------------------------------------------------------------------------
#endif
