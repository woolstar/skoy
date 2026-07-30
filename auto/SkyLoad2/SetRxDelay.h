//---------------------------------------------------------------------------

#ifndef SetRxDelayH
#define SetRxDelayH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <Mask.hpp>
//---------------------------------------------------------------------------
class TRxDelayForm : public TForm
{
__published:	// IDE-managed Components
	TLabel *Label1;
	TLabel *Label2;
	TButton *Button1;
	TMaskEdit *mbxRxDelay;
	void __fastcall Button1Click(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TRxDelayForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TRxDelayForm *RxDelayForm;
//---------------------------------------------------------------------------
#endif
