//---------------------------------------------------------------------------

#ifndef UserInfoH
#define UserInfoH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
//---------------------------------------------------------------------------
class TfrmUserInfo : public TForm
{
__published:	// IDE-managed Components
	TEdit *edtUserName;
	TLabel *Label1;
	TButton *btnOK;
	TButton *btnCancel;
	void __fastcall btnOKClick(TObject *Sender);
	void __fastcall btnCancelClick(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TfrmUserInfo(TComponent* Owner);
	String UserName;
	bool Cancel;
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmUserInfo *frmUserInfo;
//---------------------------------------------------------------------------
#endif
