// stdafx.cpp : source file that includes just the standard includes
// GCComm.pch will be the pre-compiled header
// stdafx.obj will contain the pre-compiled type information

#include "stdafx.h"
#include "frmTestExec.h"
// and not in this file

void mprintf(char *format, ...) {
	String TextStdOut;

	va_list va;
	va_start(va, format);
	TextStdOut.vprintf(format, va);
	va_end();
	//if(frmCalibrate)
	//	frmCalibrate->Memo1->Lines->Append(TextStdOut);
	frmTestExecutive->TestExecutive->TestSuite->Log(TextStdOut);
}

