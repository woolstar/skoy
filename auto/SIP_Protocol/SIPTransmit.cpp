////////////////////////////////////////////////////////////////////////////////
// SIPTransmit.cpp - SIP Transmit Routines
////////////////////////////////////////////////////////////////////////////////
#include "CRC.h"
#include "stdio.h"
//#include <time.h>
#include "SIPComm.h"
#include "SIP.h"
#include "SIPComm.h"
#include "SkyLoad.h"
#include "SerialPort.h"
#include "Access.h"

bool IamMaster=true;
bool TxActive=false;

struct ProtocolStats Pstats;
#define TX_BUF_LENGTH 256
unsigned char TxBuf[TX_BUF_LENGTH];
unsigned char *TxDataPtr;
unsigned long SlaveAddress;
unsigned int SecurityKey=0;
unsigned char LastTxSync=15;
unsigned char TxSync=15;
extern bool SIP_ShowHex;
//dcm added for back compat with Calib.cpp and its SIP
unsigned int SIPNetwork;
unsigned int DeviceType;
extern CSerialPort *SIP_SerialPort;

void Init_SIP_Tx(void) {
	TxActive=false;
//	LastTxSync=TxSync=15;
	SecurityKey=0;
	//Tx1Char	= 0;
	//Tx1Index = 0;
}

void	TxLoadMasterHeader(unsigned short	Command) {
////////////////////////////////////////////////////////////////////////////////
// Load	a Master Header
unsigned long TLong;

// Start of	Packet
	TxBuf[0] =	DLE;
	if(IamMaster) 	 //	slave to master
		TxBuf[1] =	SOH;	// a M-S request
	else
		TxBuf[1] =	STX;	// a S-M response
// Address
	TxDataPtr=TxBuf+2;
	TLong=(SlaveAddress&0xFFFFFF) | (SKYSTREAM_DT<<24);
	TxLoadLong(TLong);
// Sync
	if(IamMaster) { 	 //	 master to slave
//			TxSync=0; // test
			*TxDataPtr++=TxSync;
			LastTxSync=TxSync;
			//printf("\nTx: %x - Rx: %u",TxSync,RxIndex);
			TxSync++;
			if(TxSync > 63) // sync now takes up 6 bits
				TxSync=0;
			}
	else
		*TxDataPtr++=RxSync&0x0f;  // slave to master - high nibble is zero
//	printf("\nTxx: 0x%02x\n",LastTxSync);
// Command
	TxLoadInt(Command);
// Security
	SecurityKey=GetSecurityKey(LastTxSync);
	TxLoadInt(SecurityKey);
// Leave pointer aimed at data location
}


void	TxLoadChar(unsigned char c) {
////////////////////////////////////////////////////////////////////////////////
// Load	a Char
	// TxDataPtr is	already	defined	as (unsigned char	*)
	*TxDataPtr=c;  TxDataPtr++;
}
void	TxLoadInt(signed short u) {
////////////////////////////////////////////////////////////////////////////////
// Load	a Char
		*TxDataPtr=u&0xff;  TxDataPtr++;
		*TxDataPtr=(u>>8)&0xff;  TxDataPtr++;
}

void	TxLoadLong(signed long L) {
////////////////////////////////////////////////////////////////////////////////
// Load	a Long
		*TxDataPtr=L&0xff;  TxDataPtr++;
		*TxDataPtr=(L>>8)&0xff;  	TxDataPtr++;
		*TxDataPtr=(L>>16)&0xff;  	TxDataPtr++;
		*TxDataPtr=(L>>24)&0xff;  	TxDataPtr++;
}

void	TxLoadStruct(char *	Sptr,unsigned short N) {
////////////////////////////////////////////////////////////////////////////////
// Load	multiple chars
	// TxDataPtr is	already	defined	as (unsigned char	*)
unsigned short u;
	for	(u=0;u<N;u++)
		*TxDataPtr++=*Sptr++;
}

///////////////////////////////////////////////////////////////////////////////
// Show Send Packet
// ToDo - Hex needs work - add a menu item
void ShowHex(unsigned char* Head,unsigned char* Buf, unsigned int Len) {
unsigned int i;
char OutBuf[250],HexBuf[10];
#define CH_PER_LINE 35
for(i=0;i<Len;i++) {
	if(i%CH_PER_LINE==0) {
		if(i) {
			frmSkyLoad2->mprintf(OutBuf);
			sprintf(OutBuf,"+%05u: ",i);
			}
		else
			sprintf(OutBuf,"%s%03u: ",Head,Len);  // e.g., "Tx="
		}
	sprintf(HexBuf,"%02x",Buf[i]);
	strcat(OutBuf,HexBuf);
	} // for i
	frmSkyLoad2->mprintf(OutBuf);
}

void	SIPTransmit(void) {
////////////////////////////////////////////////////////////////////////////////
// Add trailer and send..
// Calc	& store	the	CRC
unsigned char StuffedTxBuf[TX_BUF_LENGTH+100];
unsigned int i,j;
unsigned short CRC;

CRC = calccrc16(&TxBuf[2],(unsigned char)(TxDataPtr-TxBuf-2));
TxLoadInt(CRC);
//TxDataPtr+=2;
TxLoadChar(DLE);
TxLoadChar(ETX);
	unsigned int TxLen=(unsigned int)(TxDataPtr-TxBuf);
// DLE Stuff
	j=1;
	StuffedTxBuf[0]=TxBuf[0];
	for(i=1;i<TxLen-2;i++) {
		StuffedTxBuf[j]=TxBuf[i]; j++;
		if(TxBuf[i]==DLE) {
			StuffedTxBuf[j]=DLE;
			j++;
			}
		}
	StuffedTxBuf[j++]=TxBuf[TxLen-2]; // end DLE
	StuffedTxBuf[j]=TxBuf[TxLen-1]; // end ETX
	TxLen=j+1;
 //	if(SIP_ShowHex)
 //			ShowHex("Tx=",StuffedTxBuf,TxLen);
   SIP_SerialPort->Write(StuffedTxBuf, TxLen);
}

void	SIPSend(unsigned short Cmd)	{
////////////////////////////////////////////////////////////////////////////////
// Composite send for an array of chars
	TxLoadMasterHeader(Cmd);
	SIPTransmit();
}

void	SIPSend(unsigned short Cmd, unsigned short Arg1)	{
////////////////////////////////////////////////////////////////////////////////
// Composite send for an array of chars
	TxLoadMasterHeader(Cmd);
	TxLoadInt(Arg1);
	SIPTransmit();
}

void SIPSend(unsigned short Cmd, unsigned short Arg1, unsigned short Arg2)	{
////////////////////////////////////////////////////////////////////////////////
// Composite send for an array of chars
	TxLoadMasterHeader(Cmd);
	TxLoadInt(Arg1);
	TxLoadInt(Arg2);
	SIPTransmit();
}

void SIPSend(unsigned short Cmd, unsigned short Arg1, unsigned short Arg2, unsigned short Arg3)	{
////////////////////////////////////////////////////////////////////////////////
// Composite send for an array of chars
	TxLoadMasterHeader(Cmd);
	TxLoadInt(Arg1);
	TxLoadInt(Arg2);
	TxLoadInt(Arg3);
	SIPTransmit();
}

void SIPSend(unsigned short Cmd, unsigned short Arg1, unsigned short Arg2,
			 unsigned short Arg3, unsigned short Arg4, unsigned long Arg5)	{
////////////////////////////////////////////////////////////////////////////////
// Composite send for an array of chars
	TxLoadMasterHeader(Cmd);
	TxLoadInt(Arg1);
	TxLoadInt(Arg2);
	TxLoadInt(Arg3);
	TxLoadInt(Arg4);
	TxLoadLong(Arg5);
	SIPTransmit();
}

void SIPSendStruct(unsigned short Cmd,char * SPtr,char Slength) {
////////////////////////////////////////////////////////////////////////////////
// Composite send for an array of chars
	TxLoadMasterHeader(Cmd);
	TxLoadStruct(SPtr,Slength);
	SIPTransmit();
}


