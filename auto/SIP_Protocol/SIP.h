///////////////////////////////////////////////////////////////////////////////
// SIP.h

// Response Error Codes
#define prGOOD_RESPONSE 0x80
#define prBAD_RESPONSE  0xC0

// Receive Error Codes
#define peNO_ERROR			0
#define pePACKET_OVERRUN	1
#define peBINARY_IN_TEXT	2
#define peBUFFER_OVERFLOW	3
#define peTIMEOUT			4
#define peBAD_SYNC_VALUE	5
#define peBAD_SYNC_CODE		6
#define peDUP_SYNC_CODE		7
#define peBAD_CRC			8
#define peTX_OVERRUN		9
#define peWAITING		10
#define peAPP_ERROR 11

// Response Codes
#define prUNKNOWN_COMMAND 1
#define prBAD_PARAMETER 2
#define prBAD_ADDRESS 3
#define prDATA_OVERWRITTEN 4 // eg lost from circular buffer
#define prINSUFFICIENT_ACCESS 5
#define prBAD_PASSWORD 6
#define prDOWNTOWER_BUSY 7 // still waiting for last response
#define prDOWNTOWER_TIMEOUT 8 // Downtower did not get a response from it's client
#define prDOWNTOWER_UNKNOWN_COMMAND 9

#define prUPTOWER_BUSY 10 // still waiting for last response
#define prUPTOWER_TIMEOUT 11 // Uptower did not get a response from Inverter
#define prUPTOWER_UNKNOWN_COMMAND 12
#define prUPTOWER_INV_CRC 13
#define prUPTOWER_INV_BAD_PACKET 14

#define prREPEATER_BUSY 15 // still waiting for last response
#define prREPEATER_TIMEOUT 16 // Repeater did not get a response from it's client
#define prREPEATER_UNKNOWN_COMMAND 17

#define prBOOT_LOADER_UNKNOWN_COMMAND 99

// Protocol	Character Definitions
#define	SOH	0x01  // Data Link Escape
#define	STX	0x02  // Start of Text
#define	ETX	0x03  // End of	Text
#define	DLE	0x10  // Data Link Escape

////// Prototypes //////
unsigned int SIPGetInt(unsigned int Index);
unsigned long SIPGetLong(unsigned int Index);
unsigned short calccrc16(unsigned char *ch,unsigned int num_bytes);
void InitPageCRC16(void);
void AppendPageCRC16(unsigned char c);
unsigned short ResultPageCRC16(void);
void TestPageCRC16(void);

char RxGetChar(void);
signed short RxGetInt(void);
signed long RxGetLong(void);

void InitImageCRC16(void);
void AppendImageCRC16(unsigned char c);
unsigned short ResultImageCRC16(void);

void Send_Segment(bool Mode);
void Init_SIP_Tx(void);
void ProcessRxPacket(unsigned int RxLen);
void ParseRxPacket(void);
void SIP_Receive(unsigned int Retries);
void InitSIP(void);

void Init_SIP_Tx(void);
void TxLoadMasterHeader(unsigned short	Command);
void TxLoadChar(unsigned char c);
void TxLoadInt(signed short u);
void TxLoadLong(signed long L);
void TxLoadStruct(char *	Sptr,unsigned short N);
void SIPTransmit(void);
void SIPSend(unsigned short Cmd);
void SIPSend(unsigned short Cmd, unsigned short Arg1);
void SIPSend(unsigned short Cmd, unsigned short Arg1,unsigned short Arg2);
void SIPSend(unsigned short Cmd, unsigned short Arg1, unsigned short Arg2, unsigned short Arg3);
void SIPSend(unsigned short Cmd, unsigned short Arg1, unsigned short Arg2,
			 unsigned short Arg3, unsigned short Arg4, unsigned long Arg5);
void SIPSendStruct(unsigned short Cmd,char * SPtr,char Slength);
unsigned char SIPGetChar(unsigned int Index);
struct ProtocolStats{
	unsigned short	Rx1Packets,Rx1Errors,Tx1Packets,Tx1Errors,P1ErrorCode;};
extern  struct ProtocolStats Pstats;
extern  unsigned char RxSync;
extern  unsigned char TxSync;			//Add JDF 6/28/2008
extern  unsigned char LastTxSync;
extern unsigned int SIPCommandReceived;
extern bool TxActive;
extern unsigned int RxIndex;
extern unsigned long SlaveAddress;
extern bool SIP_ShowHex;
void ShowHex(unsigned char* Head,unsigned char* Buf, unsigned int Len);

// These in SIP_Parse.cpp
void ShowResponse(const char* Str);
void ShowResponse(const char* Str,unsigned int Val);
void OpenLogFile(void);

// BL Vars
extern  bool AppRunning;
extern  bool BLRunning;
extern  bool InverterRun;
extern  bool SyncCheck;

// SIP Transmit Vars
extern unsigned int DeviceType;
extern unsigned int SecurityKey;

// SIP Recieve
extern unsigned char *Rx1DataC;
extern unsigned short *Rx1DataI;
extern unsigned long RxAddress;
extern unsigned int RxCommand;
extern unsigned int RxLen;
extern unsigned short RxDeviceType;

void CommError(char *S);
void CommError(char *S, unsigned int X);

// SIP Parse
extern bool BadAccessFlag;
extern unsigned int BLCode,Target_BL_Version;

#define SKYSTREAM_DT 10