// Borland functions and constants that are not found in
//  win32 functions.
#include "stdafx.h"
#include "stdio.h"
#include <time.h>
#include "SIPCmds.h"
#include "SIP.h"
#include "CMD.h"
#include "SIPComm.h"

//CSerialPort		&SerialPort = *(new CSerialPort);  // ccc
unsigned int SerialPortNum;
unsigned int BaudRate;

FILE*			stdprn;// = fopen("LPT1", "wb");
bool CharReceived;
unsigned char RxChar;
unsigned int RxErrors,ErrorCode,ErrorRoutine;
bool SerialOK;

CSerialPort *SIP_SerialPort; // ccc

///////////////////////////////////////////////////////////////////////////////
// Goto to this position on the screen
void gotoxy(int x, int y)  { 
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD coords; 
    coords.X = x-1; 
    coords.Y = y-1; 

    SetConsoleCursorPosition (hConsole, coords);   // set cursor position 

	CONSOLE_CURSOR_INFO	cInfo;
	GetConsoleCursorInfo(hConsole, &cInfo);
	cInfo.bVisible = y == 25 ? TRUE : FALSE;
	SetConsoleCursorInfo(hConsole, &cInfo);
} 

///////////////////////////////////////////////////////////////////////////////
// Clear the screen
void clrscr(void) {
    COORD coordScreen = { 0, 0 };
    DWORD cCharsWritten;
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    DWORD dwConSize;
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    GetConsoleScreenBufferInfo(hConsole, &csbi);
    dwConSize = csbi.dwSize.X * csbi.dwSize.Y;
   
    FillConsoleOutputCharacter(hConsole, TEXT(' '), dwConSize, coordScreen, &cCharsWritten);
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    FillConsoleOutputAttribute(hConsole, csbi.wAttributes, dwConSize, coordScreen, &cCharsWritten);
    SetConsoleCursorPosition(hConsole, coordScreen);

	gotoxy(1,25);
	textcolor(YELLOW); textbackground(WHITE);
	mprintf("Command: ");
	gotoxy(1,1);

}

///////////////////////////////////////////////////////////////////////////////
// Set the text color for the next text displayed on the screen.
void textcolor(WORD wColor)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;

    GetConsoleScreenBufferInfo(hConsole, &csbi);
    // Old borland method had two separate commands 
	//  One for text and one for background
	// Visual C++ only has one command for both.  I perform 
	//  the following calculations so that the exisiting 
	//  code does not have to change.
	// Get rid of foregroundcolor (text) and leave background color
	wColor = (csbi.wAttributes & 0xF0) | wColor;
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), wColor);
}

///////////////////////////////////////////////////////////////////////////////
// Set the backgound color for the next text displayed on the screen
void textbackground(WORD wColor)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;

    GetConsoleScreenBufferInfo(hConsole, &csbi);
    // Old borland method had two separate commands 
	//  One for text and one for background
	// Visual C++ only has one command for both.  I perform 
	//  the following calculations so that the exisiting 
	//  code does not have to change.
	// Get rid of background color and leave foreground color (text)
    wColor = (csbi.wAttributes & 0x0F) | wColor*16;
    SetConsoleTextAttribute(hConsole , wColor);
}

///////////////////////////////////////////////////////////////////////////////
// Clear to end of line and re-position
void ClearEOL(unsigned int x, unsigned int y) {
unsigned int len,i;
len=81-x;
gotoxy(x,y);
for(i=0;i<len;i++)
	/*putch(' ')*/;
gotoxy(x,y);
}
///////////////////////////////////////////////////////////////////////////////
// Set the text color for the next text displayed on the screen.
bool InitSerial(int port,int baud) {
// Store Global Variables
	SerialPortNum=port;
	BaudRate=baud;

	if(!SIP_SerialPort->Open(port, baud)) {
		clrscr();
		textcolor(YELLOW); textbackground(RED);
		mprintf("\n\n!!! Serial Port %u Is Not Available !!!",port);
		mprintf("\n!!!    Close Other Comm Programs    !!!",port);
		mprintf("\n!!!    Or Chose Another Comm Port   !!!\n",port);
		mprintf("\n!!!    With the 'port n' Command    !!!\n",port);
		mprintf("\n!!!    -Hit Any Key to Continue-    !!!\n",port);
		textcolor(YELLOW); textbackground(BLUE);
		WaitKey(false); // Wait for Key
		return false;
		}
			
    // Set up the input and output queue sizes 
	SIP_SerialPort->Setup( SBUFSIZ, SBUFSIZ );
	SIP_SerialPort->ClearWriteBuffer();
	SIP_SerialPort->ClearReadBuffer();
	
	// Check any changes to this function with the help files.
	//  There are issues with its behavior in Windows 95/98/Me
    // Handle control break - you can turn this off with SetConsoleCtrlHandler(NULL, FALSE);
    //SetConsoleCtrlHandler((PHANDLER_ROUTINE)ctrl_c_handler, TRUE);
   textcolor(YELLOW); textbackground(GREEN);
   mprintf("\n              Serial Port %u initialized at %u kBaud                         ",port,baud);
   textcolor(YELLOW); textbackground(BLUE); 
   return true;
}

///////////////////////////////////////////////////////////////////////////////
// Close/Stop serial port communications
void closeserial()
{
	SIP_SerialPort->ClearWriteBuffer();
	SIP_SerialPort->ClearReadBuffer();
	SIP_SerialPort->Flush();
	SIP_SerialPort->Close();
}

///////////////////////////////////////////////////////////////////////////////
void Delay_Tick(unsigned int N)
// Delay n ticks.
{
DWORD Start = GetTickCount();

// Stop if this has taken too long
	while(1) {
	if( GetTickCount() - Start > N )
		break;
		}
   return;
}

///////////////////////////////////////////////////////////////////////////////
// Get rid of remaining chars - and wait a while..
void ClearRx(void) {
	char c;
	int i;
	if(!SerialOK)return;
	SIP_SerialPort->ClearReadBuffer();
	SIP_SerialPort->Flush();
	RxErrors=0;
	for(i=0;i<10;i++) {
		while((SIP_SerialPort->BytesWaiting()) > 0)	{
			SIP_SerialPort->Read(&c, 1);
			}
		Sleep(1);
		}
}

///////////////////////////////////////////////////////////////////////////////
// SendCommand & Wait till done
bool SendCommandWait(unsigned int SIPCommand) {
	if(!SerialOK)return false;
	SIPCommandReceived=0; // This will be filled with RxCommand if a SIP packet is received
unsigned int i;
// Wait Loop
	for(i=0;i<RetryCount;i++) { // 10 retries
		SIPSend(SIPCommand);
		SIP_Receive(RetryWait); // This has delay included. Param is rx retry count
		if(SIPCommandReceived==SIPCommand) {
			return true;
			}
		else if(SIPCommandReceived) {
			//CommError("Rx Diff SIP Cmd");
				//SIPCommand,SIPCommandReceived);
			return false;
			}
		} // for i
	CommError("Timeout:0x%04",SIPCommand);
	return false;
}

///////////////////////////////////////////////////////////////////////////////
// SendCommand & Wait till done
bool SendCommandWait(unsigned int SIPCommand, unsigned int Arg1) {
	if(!SerialOK)return false;
	SIPCommandReceived=0; // This will be filled with RxCommand if a SIP packet is received
unsigned int i;
// Wait Loop
	for(i=0;i<RetryCount;i++) { // 10 retries
		TxLoadMasterHeader(SIPCommand);
		TxLoadInt(Arg1);
		SIPTransmit();
		SIP_Receive(RetryWait); // This has delay included. Param is rx retry count
		if(SIPCommandReceived==SIPCommand) { 
			return true;
			}
		else if(SIPCommandReceived) {
			//CommError("Rx Diff SIP Cmd");
			return false;
			}
		} // for i
	CommError("Timeout:0x%04",SIPCommand);
	return false;
}

///////////////////////////////////////////////////////////////////////////////
// SendCommand & Wait till done
bool SendCommandWait(unsigned int SIPCommand, unsigned int Arg1,unsigned int Arg2) {
	if(!SerialOK)return false;
	ErrorRoutine=7; // For Error Decode
	SIPCommandReceived=0; // This will be filled with RxCommand if a SIP packet is received
unsigned int i;
// Wait Loop
	for(i=0;i<RetryCount;i++) { // 10 retries
		TxLoadMasterHeader(SIPCommand);
		TxLoadInt(Arg1);
		TxLoadInt(Arg2);
		SIPTransmit();
		SIP_Receive(RetryWait); // This has delay included. Param is rx retry count
		if(SIPCommandReceived==SIPCommand) { 
			return true;
			}
		else if(SIPCommandReceived) {
			//CommError("Rx Diff SIP Cmd");
			return false;
			}
		} // for i
	CommError("Timeout:0x%04",SIPCommand);
	return false;
}
///////////////////////////////////////////////////////////////////////////////
// SendCommand & Wait till done
bool SendCommandWaitLP(unsigned int SIPCommand, unsigned long ArgL) {
	if(!SerialOK)return false;
	ErrorRoutine=7; // For Error Decode
	SIPCommandReceived=0; // This will be filled with RxCommand if a SIP packet is received
unsigned int i;
// Wait Loop
	for(i=0;i<RetryCount;i++) { // 10 retries
		TxLoadMasterHeader(SIPCommand);
		TxLoadInt((unsigned short)(ArgL&0xffff));
		TxLoadInt((unsigned short)(ArgL>>16));
		SIPTransmit();
		SIP_Receive(RetryWait); // This has delay included. Param is rx retry count
		if(SIPCommandReceived==SIPCommand) { 
			return true;
			}
		else if(SIPCommandReceived) {
			//CommError("Rx Diff SIP Cmd");
			return false;
			}
		} // for i
	CommError("Timeout:0x%04",SIPCommand);
	return false;
}

///////////////////////////////////////////////////////////////////////////////
// SendCommand & Wait till done
bool SendCommandWait(unsigned int SIPCommand, unsigned int Arg1,unsigned int Arg2,unsigned int Arg3) {
	if(!SerialOK)return false;
	ErrorRoutine=7; // For Error Decode
	SIPCommandReceived=0; // This will be filled with RxCommand if a SIP packet is received
unsigned int i;
// Wait Loop
	for(i=0;i<RetryCount;i++) { // 10 retries
		TxLoadMasterHeader(SIPCommand);
		TxLoadInt(Arg1);
		TxLoadInt(Arg2);
		TxLoadInt(Arg3);
		SIPTransmit();
		SIP_Receive(RetryWait); // This has delay included. Param is rx retry count
		if(SIPCommandReceived==SIPCommand) { 
			return true;
			}
		else if(SIPCommandReceived) {
			//CommError("Rx Diff SIP Cmd"); xxx
			return false;
			}
		} // for i
	CommError("Timeout:0x%04",SIPCommand);
	return false;
}

///////////////////////////////////////////////////////////////////////////////
// Get Boot Loader Status
bool GetBLStatus(void) {
	if(!SerialOK)return false;
	ErrorRoutine=6; // For Error Decode
	SIPCommandReceived=0; // This will be filled with RxCommand if a SIP packet is received
	SIPSend(ccGET_BL_STATUS,0); // param is not 0xbbbb - which would hold in boot loader
	SIP_Receive(RetryWait); // This has delay included. Param is retry count
	if(SIPCommandReceived==ccGET_BL_STATUS) {
		return true;
		}
	else if(SIPCommandReceived) {
		ErrorCode=15; mprintf("\nReceived Non-Status SIP Packet!\n");
		}
	return false;
}

///////////////////////////////////////////////////////////////////////////////
// Get Boot Loader Status
void GetBLStatusWait(void) {
int i;
if(!SerialOK)return;
// Wait Loop
	for(i=0;i<320;i++) { // 320 gives four lines of dots
		if(GetBLStatus()) {
			return;
			}
		if(i==0)
			mprintf("Waiting for a Response..");
		mprintf("."); // Activity Indication
		} // for i
	ErrorCode=16; mprintf("\nDevice Detect Failed - Check Serial Connection - Repower!\n");
}
///////////////////////////////////////////////////////////////////////////////
void PrintBootStatus(unsigned int Retry) {
	if(!SerialOK)return;
	if(!Retry)
		mprintf("\rStatus:        ");
	else
		mprintf("\rStatus(Retry %u): ",Retry);

	if(BLRunning) {
		textcolor(YELLOW); textbackground(RED);
		mprintf("Boot Loader Rev %.3f Running in Target",(0.001*Target_BL_Version));
		}
	else {
		textcolor(YELLOW); textbackground(GREEN);
		mprintf("Application Running in Target");
		if(InverterRun)
			mprintf(" - Inverter Running");
		else
			mprintf(" - Inverter Stopped");
		}
	textcolor(YELLOW); textbackground(BLUE);
}



///////////////////////////////////////////////////////////////////////////////
void SIPTxWait(int atimes) {
	int i;
	if(!SerialOK) return;
	for (i= atimes; (i --) ; ) {
		Sleep(1);
		while(SIP_SerialPort->TxBytesWaiting()) {
			Sleep(1);
		}
	}
	Sleep(1);
}


///////////////////////////////////////////////////////////////////////////////
// Show Send Packet
void ShowHex(unsigned char* Buf, unsigned short Len,unsigned short Line,unsigned short Lines) {
unsigned int i;
if(!SIP_ShowHex)
	return;
#define CH_PER_LINE 35
for(i=0;i<Lines;i++)
	ClearEOL(1,Line+i);
for(i=0;i<Len;i++) {
	if(i%CH_PER_LINE==0) {
		gotoxy(1,Line);
		Line++;
		if(i)
			mprintf("+%04u: ",i);
		else
			mprintf("Len%02u: ",Len);
		}
	mprintf("%02x",Buf[i]);
	} // for i
}
///////////////////////////////////////////////////////////////////////////////
// Send Manuf Data & Wait till done

#include "daytime.h"

bool SendManufData(struct Manuf_Data *Manufacturer) {
//	 if(!SerialOK)return false;
	 ErrorRoutine=7; // For Error Decode
	 SIPCommandReceived=0; // This will be filled with RxCommand if a SIP packet is received
unsigned int i;
struct Manuf_Data MD;

time_t ComputerTime = LongTime();
MD.TimeStamp=ComputerTime;
Manufacturer->TimeStamp = MD.TimeStamp; //also set the Manufacturer struct coming into our function here...
MD.ProductCode=Manufacturer->ProductCode;
MD.WeekYear=Manufacturer->WeekYear;
MD.Sequential=Manufacturer->Sequential;
MD.PlantCode=Manufacturer->PlantCode;
MD.CRC=calccrc16((unsigned char *)&MD,sizeof(MD)-2); // don’t include the CRC val
Manufacturer->CRC = MD.CRC; //also set the Manufacturer struct coming into our function here...
// Wait Loop
	 for(i=0;i<10;i++) { // 10 retries
		  TxLoadMasterHeader(ccSET_MFR_DATA);
		  TxLoadInt(sizeof(MD));
		  TxLoadLong(MD.TimeStamp);
		  TxLoadInt(MD.PlantCode);
		  TxLoadInt(MD.ProductCode);
		  TxLoadInt(MD.WeekYear);
		  TxLoadInt(MD.Sequential);
		  TxLoadInt(MD.CRC);
		  SIPTransmit();
		  SIP_Receive(RetryWait); // This has delay included. Param is rx retry count
		  if(SIPCommandReceived==ccSET_MFR_DATA) {
			   return true;
			   }
		  else if(SIPCommandReceived) {
			   return false;
			   }
		  } // for i
	 CommError("Timeout:0x%04",ccSET_MFR_DATA);
	 return false;
}

void Read_Manuf_Data(struct ReRead_Manuf_Data *RMD) {

	unsigned int CheckCRC;

	 SendCommandWait(ccGET_MFR_DATA);
	 RMD->Length=RxGetInt();
	 RMD->TimeStamp=RxGetLong();
	 RMD->PlantCode=RxGetInt();
	 RMD->ProductCode=RxGetInt();
	 RMD->WeekYear=RxGetInt();
	 RMD->Sequential=RxGetInt();
	 RMD->CRC=RxGetInt();

}

