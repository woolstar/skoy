// Comm.h - Console & Comm Functions
#include "windows.h"
#undef textcolor(param) /*param*/
#undef textbackground(param) /*param*/

#ifndef COMM_H
#define COMM_H

///////////Function Definitions/////////////
void ReadSerial(unsigned int TimeOut,unsigned int Delay);
bool InitSerial(int port, int baud);
extern bool SerialOK;
void closeserial();
void ClearRx(void);
bool GetBLStatus(void);
void GetBLStatusWait(void);
void PrintBootStatus(unsigned int Retry);
bool SendCommandWait(unsigned int SIPCommand);
bool SendCommandWait(unsigned int SIPCommand, unsigned int Arg1);
bool SendCommandWait(unsigned int SIPCommand, unsigned int Arg1,unsigned int Arg2);
bool SendCommandWait(unsigned int SIPCommand, unsigned int Arg1,unsigned int Arg2,unsigned int Arg3);
bool SendCommandWaitLP(unsigned int SIPCommand, unsigned long ArgL);
void SIPTxWait(void);

void gotoxy(int x, int y);
void clrscr(void);
void textcolor(WORD wColor);
void textbackground(WORD wColor);
void ClearEOL(unsigned int x, unsigned int y);

void ShowHex(unsigned char* Buf, unsigned short Len,unsigned short Line,unsigned short Lines);
extern bool SIP_ShowHex;
extern unsigned int SerialPortNum;
extern unsigned int BaudRate;
extern bool Listen, SyncEnable, ReportEnable;


///////////Extern Vars/////////////
extern bool CharReceived;
extern unsigned char RxChar;
extern unsigned int RxErrors;

void clrscr(void);
void textcolor(WORD wColor);
void textbackground(WORD wColor);
#define WHITE   FOREGROUND_RED|FOREGROUND_GREEN|FOREGROUND_BLUE
#define RED     FOREGROUND_RED
#define BLUE    FOREGROUND_BLUE
#define GREEN   FOREGROUND_GREEN
#define YELLOW  FOREGROUND_RED|FOREGROUND_GREEN|FOREGROUND_INTENSITY
#define MAGENTA FOREGROUND_RED|FOREGROUND_BLUE
#define CYAN	FOREGROUND_BLUE|FOREGROUND_GREEN
#define BLACK   0

// The sent struct to set MFR Data is 6 items
	struct Manuf_Data {
		unsigned long  TimeStamp; // (4 byte – see below)
		unsigned short	PlantCode;
		unsigned short  ProductCode;
		unsigned short  WeekYear;
		unsigned short  Sequential;
		unsigned short CRC;
	};

// The returned struct for reading MFR data is 7 items
	struct ReRead_Manuf_Data {
		unsigned int	Length;
		unsigned long  	TimeStamp; // (4 byte – see below)
		unsigned short	PlantCode;
		unsigned short  ProductCode;
		unsigned short  WeekYear;
		unsigned short  Sequential;
		unsigned short 	CRC;
	};
bool SendManufData(struct Manuf_Data *Manufacturer);
void Read_Manuf_Data(struct ReRead_Manuf_Data *RMD);
#endif 

