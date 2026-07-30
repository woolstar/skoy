//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
USERES("TestExecutive_debug.res");
USEUNIT("TestExecutive.cpp");
USEFORM("frmTestExec.cpp", frmTestExecutive);
//---------------------------------------------------------------------------
WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
        try
        {
                 Application->Initialize();
                 Application->CreateForm(__classid(TfrmTestExecutive), &frmTestExecutive);
                 Application->Run();
        }
        catch (Exception &exception)
        {
                 Application->ShowException(&exception);
        }
        return 0;
}
//---------------------------------------------------------------------------
