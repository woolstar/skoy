///////////////////////////////////////////////////////////////////////////////
// Receive.cpp
///////////////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include <time.h>
#include "SIP.h"
#include "SIPCmds.h"
#include "SIPComm.h"
#include "OpState.h"
#include "Report.h"
#include "CMD.h"
#include "SerialPort.h"
#include "Access.h"
/*
SIP32 Packet Structure

Master to Slave:
DLE|SOH|A4|A3|A2|A1|SYNC|C2|C1|S2|S1|DATA..
..|CRC1|CRC2|DLE|ETX

Slave to Master:
DLE|STX|A4|A3|A2|A1|SYNC|C2|C1|S2|S1|DATA..
..|CRC2|CRC1|DLE|ETX

Note Second Byte:
SOH	master to slave
STX	slave to master

Where:
DLE = 0x10	Data Link Escape
SOH = 0x01	Start of Header, Master to Slave Flag
STX = 0x02	Start of Transmission, Slave to Master Flag
A1-A4		Address of Slave: A1 is low byte
SYNC			Packet ID counter
C1,C2		Inverter command: C1 is low byte
S1,S2		Security Header:  S1 is low byte
DATA			Variable length data
CRC1			LSB of 16BIT CRC
CRC2			MSB of 16BIT CRC
DLE = 0x10	Data Link Escape
ETX = 0x03	End of Transmission, all packets

Notes:

 - Outgoing packets must be “DLE-STUFFED”.
- Any DLE byte occurring in address, sync, command, security, data or CRC
	must be escaped with another DLE in the transmitted stream
- The incoming data stream must then be UNSTUFFED
- DLE-STUFFING allows unambiguous detection of start and end of packet

- The CRC starts on A4 and finishes on last byte of Data
- The CRC is calculated on the UNSTUFFED packet (No Added DLEs)

*/
bool HalfDuplex=0;
bool RxEscapeFlag;
bool WaitingForStart;

char ErrBuf[80];
#define RxBuf_SIZE 256
unsigned char RxBuf[RxBuf_SIZE]; // stuffed
unsigned char Rx_data[RxBuf_SIZE]; // unstuffed
unsigned int RxIndex;
unsigned char RxSync;
unsigned char LastRxSync;
unsigned int SIPCommandReceived;

unsigned int RawRxLen;
unsigned int RxLen;
unsigned int RxCommand;

unsigned int SIP_Rx_ErrorCode;

unsigned char *Rx1DataC;
unsigned short *Rx1DataI;
unsigned char *Rx1DataPtr;
unsigned int ErrorTimer;

struct opstate_t 	OP;
unsigned long RxAddress,LastRxAddress;
unsigned short RxDeviceType;

void ReportHeader(void){};

extern CSerialPort *SIP_SerialPort;

///////////////////////////////////////////////////////////////////////////////
// Resets state	machine	to accept new packets
void Init_Packet_State(void) {
	RxEscapeFlag=false;
	WaitingForStart=true;
	RxIndex = 0;
}

///////////////////////////////////////////////////////////////////////////////
// Comm Error Print Routines
void CommError(char *S) {
	if(SIP_Rx_ErrorCode)
		return;
	gotoxy(65,24);
	textcolor(YELLOW); textbackground(MAGENTA);
	mprintf("%s",S);
	textcolor(YELLOW); textbackground(BLUE);
	ErrorTimer=10;
	Pstats.Rx1Errors++;
}

// This one takes a format string and int value
void CommError(char *S, unsigned int X) {
	if(SIP_Rx_ErrorCode)
		return;
	gotoxy(65,24);
	textcolor(YELLOW); textbackground(MAGENTA);
//	mprintf("ComErr: ");
	mprintf((char*)S,X);
	textcolor(YELLOW); textbackground(BLUE);
	ErrorTimer=10;
	Pstats.Rx1Errors++;
}
///////////////////////////////////////////////////////////////////////////////
void	InitSIP(void) {
Init_Packet_State();
Init_SIP_Tx();
// Counters
Pstats.Rx1Packets=0;
Pstats.Rx1Errors=0;
Pstats.Tx1Packets=0;
Pstats.Tx1Errors=0;
Pstats.P1ErrorCode=peNO_ERROR;

RxEscapeFlag=false;
RxIndex = 0;
LastRxSync=7;

Rx1DataC=&RxBuf[11];
Rx1DataI=(unsigned short *)&RxBuf[11];
// Rx1DataL=(unsigned long *)&RxBuf[11]; // this does not work as L is not (long) word aligned

SlaveAddress=0; // xxx need a way of setting this for RF addressing (-A on cmd line?)
RxAddress=0;
LastRxAddress=-22;

///////////////////  From original CMD.cpp CMDInit() /////////////
	InCount=0;
	OnLine=true;
	EndCommand=false;
	SIP_ShowHex=false;
	Listen=false;
	SyncEnable=true;
	ReportEnable=true;
	Reporting=true;
	SPReporting=true;
	ListenAddr=0; // listen filters
	ListenType=0;
	PollPeriod=150; // Status Poll
	RetryWait=500; // Additional Wait if Rx times out, ms, before resend
	Retry=0;
	RetryCount=10;
	CharReceived=false;
	SerialOK = true;  //dcm assumed here as it breaks too much stuff otherwise...
	AccessInit();
//	LoadedTime=0; // 0 means un-inited
//	LastLogTime=0; // if zero, log first one immediately
//	CheckKeyboard=true;
//	TraceStartParam=0;
///////////////////////////////////////////////////////

}

///////////////////////////////////////////////////////////////////////////////
// Check for packets on Serial Port
void SIP_Receive(unsigned int Retries) {
unsigned int i;
unsigned char RxChar;

if(!SerialOK)return;

for(i=0;i<Retries;i++)  {
 Sleep(1); // give up a time slice
// ProcessCMDChar(); // Check for keyboard input
 while(SIP_SerialPort->BytesWaiting() > 0)	{
	SIP_SerialPort->Read(&RxChar, 1);
//	mprintf("-%02x",RxChar);
	if (TxActive&&HalfDuplex) {  // if	the	transmitter	is active, we are getting our own chars
		return;
		}

//		mprintf("E%u-Rx: %c 0x%x %3d\n",RxEscapeFlag,RxChar,RxChar,RxChar);

///////////////////////////////////////////////////////////////////////////////
// Packet Identifier - don't store characters till we see packet start
// 					 - don't process characters	till we	see	packet end
///////////////////////////////////////////////////////////////////////////////	{
	if(WaitingForStart) {

// Look	for	escapes
		if (RxChar	== DLE)	{
			RxEscapeFlag = true;	// set escape flag if DLE is encountered
			continue;		// no need to continue here...
			}

///////////////////////////////////////////////////////////////////////////////
// check for start of packet
		if(RxEscapeFlag) { // must be escaped..
			RxEscapeFlag	= false;
			if(RxChar==STX) {	 //	slave to master
				WaitingForStart=false;
				RxIndex=0;
				RxBuf[RxIndex++]=DLE;
				RxBuf[RxIndex++]=STX;
				continue;
				}  
			} // if ESC
		}	// end WaitingForStart
///////////////////////////////////////////////////////////////////////////////
		else  {	// Not waiting
// De-stuff	escapes
	 if	(RxChar ==	DLE) {
		RxEscapeFlag = !RxEscapeFlag;	// set escape flag if DLE is encountered - allow for double	ESC_CHAR
		if(RxEscapeFlag)
			continue;		// discard one of the double escapes
		}
// look	for	end	of packet
		if(RxEscapeFlag // must be escaped..
			&& (RxChar==ETX) )	{ // the end of	packet token
			RxBuf[RxIndex++]=DLE;
			RxBuf[RxIndex++]=ETX;
			ProcessRxPacket(RxIndex);
			Init_Packet_State();
			return;
			}

///////////////////////////////////////////////////////////////////////////////
// We are receiving packet - store info
		if (RxIndex >=	(RxBuf_SIZE)) {	// Buffer overflow
			Init_Packet_State();
			CommError("RxBuf Overflow");
			Pstats.P1ErrorCode=peBUFFER_OVERFLOW;
			}
		else {
 //			mprintf("STORE %u 0X%2X\n",RxIndex,RxChar);
			RxBuf[RxIndex++] = RxChar;		// Store info
			}
	} // end else / not waiting
///////////////////////////////////////////////////////////////////////////////
	//Sleep(0);
	}		// End - bytes waiting
  } // end for i
  Init_Packet_State();
  Pstats.Rx1Errors++;
  Pstats.P1ErrorCode=peTIMEOUT;
}

///////////////////////////////////////////////////////////////////////////////
void ProcessRxPacket(unsigned int InRxLen) {              

unsigned int i,j;
bool stuffed;
unsigned long Tlong;

	textcolor(GREEN); textbackground(WHITE);
	ShowHex(RxBuf, InRxLen,20,5);
	textcolor(YELLOW); textbackground(BLUE);
	SIP_Rx_ErrorCode=0;

if( (RxBuf[0]!=DLE) || (RxBuf[1]!=STX) ) {
	CommError("Bad DLE/STX");
	return;
	}

if( (RxBuf[InRxLen-2]!=DLE) || (RxBuf[InRxLen-1]!=ETX) ) {
	CommError("Bad DLE/ETX");
	return;
	}

// Destuff DLEs
	j=0;
	for(i=2;i<InRxLen;i++) {
		stuffed=(RxBuf[i]==0x10) && (RxBuf[i-1]==0x10);
		if(!stuffed) {
			Rx_data[j++]=RxBuf[i]; // copy to global data array, clipping off DLE/STX
			}
		}
	RxLen=j; // Global unstuffed length including end of packet
    
	if (RxLen < 9 ) { // message must be at least 13 bytes
		CommError("PacLen<13");
		return;
		}
// Scan thru packet checking every little thing..
		Tlong=SIPGetLong(0);
		RxDeviceType=(unsigned short)((unsigned long)Tlong>>24); // Extract Device Type
		RxAddress=Tlong&0x00FFFFFF;		// Mask Address down to 24 bit
		if(RxAddress!=LastRxAddress) {
			ReportHeader(); // show new address
			LastRxAddress=RxAddress;
			}
	if ((SlaveAddress!=0) && // DSP (transmitted) address of zero skips address checking
			(RxAddress!=SlaveAddress)) {// or rx != requested
		sprintf((char*)&ErrBuf,"BadAddr R=%u T=%u",RxAddress,SlaveAddress);
		CommError(ErrBuf);
		return;
		}

	RxSync=Rx_data[4];
	if (SyncEnable&&((RxSync&0x3f) != (LastTxSync&0x3f)) ) {// bad sync
		sprintf((char*)&ErrBuf,"SyncErr T-%02x R-%02x",LastTxSync,RxSync);
		CommError(ErrBuf);
		return;
		}

    RxCommand = SIPGetInt(5);

/* This handled in SIP_Parsed
if((RxSync&0xc0)==0xc0) { // A problem at the other end..
		SIP_Rx_ErrorCode=SIPGetInt(5)&0xff;
			switch(SIP_Rx_ErrorCode) {
				case prUNKNOWN_COMMAND:		CommError("Rx: Unknown Command 0x%04x",RxCommand); break;
				case prBAD_PARAMETER:		CommError("Rx: Bad Parameter"); break;
				case prBAD_ADDRESS:			CommError("Rx: Bad Address"); break;
				case prDATA_OVERWRITTEN:	CommError("Rx: Data Overwritten"); break;
				case prINSUFFICIENT_ACCESS:	CommError("Rx: Insufficient Access"); break;
				case prBAD_PASSWORD:		CommError("Rx: Bad Password"); break;
				default:					CommError("Rx: Unknown Problem Code - %u",SIP_Rx_ErrorCode); break;
			}
		}
 */       
    SecurityKey = SIPGetInt(7);
           
	if (calccrc16(Rx_data, RxLen-2) != 0)  {   // CRC check
		CommError("Rx CRC");
		return;
		}
	Rx1DataPtr=&Rx_data[9]; // RxBuf[11]	is the start of	data - for external routines to get data from..

	ParseRxPacket();
}

////////////////////////////////////////////////////////////////////////////////
// Rx Utility Routines - can't use simple casts as word boundaries may not line up!!
////////////////////////////////////////////////////////////////////////////////
// These three routines auto-increment
char RxGetChar(void) {
	return(*Rx1DataPtr++);
}

signed short RxGetInt(void) {
	unsigned short c1,c2;
	c1=(unsigned char)RxGetChar();
	c2=(unsigned char)RxGetChar();
	return(c1+(c2*256));
}

signed long RxGetLong(void) {
unsigned long L;
unsigned short i1,i2;
	i1=RxGetInt();
	i2=RxGetInt();
	L=i1;
	L|=((unsigned long)i2)<<16; 
	return(L);
}

///////////////////////////////////////////////////////////////////////////////
// These two are absolute
unsigned int SIPGetInt(unsigned int Index) {
	return(Rx_data[Index]+(Rx_data[Index+1]<<8));
}

///////////////////////////////////////////////////////////////////////////////
unsigned long SIPGetLong(unsigned int Index) {
unsigned long Lret,Lacc;
	Lret=Rx_data[Index]&0xff;
	Lacc=(unsigned long)Rx_data[Index+1]<<8; Lret|=Lacc;
	Lacc=(unsigned long)Rx_data[Index+2]<<16; Lret|=Lacc;
	Lacc=(unsigned long)Rx_data[Index+3]<<24; Lret|=Lacc;
	return(Lret);
}