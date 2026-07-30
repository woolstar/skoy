//---------------------------------------------------------------------------

#ifndef HowToUseH
#define HowToUseH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ComCtrls.hpp>
//---------------------------------------------------------------------------
class THowToUseForm : public TForm
{
__published:	// IDE-managed Components
	TRichEdit *RichEdit1;
private:	// User declarations
public:		// User declarations
	__fastcall THowToUseForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE THowToUseForm *HowToUseForm;
//---------------------------------------------------------------------------
#endif
