//----------------------------------------------------------------------------
#ifndef ABOUT_SkyStreamTestH
#define ABOUT_SkyStreamTestH
//----------------------------------------------------------------------------
#include <vcl\System.hpp>
#include <vcl\Windows.hpp>
#include <vcl\SysUtils.hpp>
#include <vcl\Classes.hpp>
#include <vcl\Graphics.hpp>
#include <vcl\Forms.hpp>
#include <vcl\Controls.hpp>
#include <vcl\StdCtrls.hpp>
#include <vcl\Buttons.hpp>
#include <vcl\ExtCtrls.hpp>

#define VERSION "2.3.8"

//----------------------------------------------------------------------------
class TAboutBox_SkystreamTest : public TForm
{
__published:
	TPanel *Panel1;
	TImage *ProgramIcon;
	TLabel *ProductName;
	TLabel *Version;
	TLabel *Copyright;
	TLabel *Comments;
	TButton *OKButton;
private:
public:
	virtual __fastcall TAboutBox_SkystreamTest(TComponent* AOwner);
	double VersionL;
	
	
};
//----------------------------------------------------------------------------
extern PACKAGE TAboutBox_SkystreamTest *AboutBox_SkystreamTest;
//----------------------------------------------------------------------------
#endif    
