// TiBLEngine.h

#include "TiBL.h"

#ifndef TIBLENGINE_H
#define TIBLENGINE_H
#include "SerialPort.h"
#include <stdio.h>
class TfrmTiBL2;

class TTiBLEngine : public TThread
{
public:
//	int ReturnValue; //make this public and not protected as in TTHread
	
protected: //internals
	FILE* stdprn;   //not used here in bootloader?
	FILE *fptr_usr;
	void SynchBaud(void);
	unsigned int GetSectionCount(void);

	void delay_second();
	void delay_millisecond();
	char fname[80];

	unsigned int RxDelay;
	bool OpenSerial(int Port, DWORD baud);
	void InitSerial(int baud);
	void ClearRx(void);
	void PrintHeading(void);
	int Array_block_tx(unsigned short * AlgCode,unsigned int lengthm1, unsigned int address);
	int Array_algo_tx(unsigned short * AlgCode);
	unsigned int ErrorCode,ErrorRoutine;

public: //variables
	CSerialPort		*TiBL_Engine_SerialPort;
 //	int UseComPort;  //com port to use with the existing instantiation of Device Driver SerialPort
	bool Execute_DoBootLoad; //starts thread execution of DoBootLoad
	String FileName; //filename of hex file for DoBootLoad... set by the Form after filename dialog

	TfrmTiBL2 *OurTiBLForm;
	//constructor
	TTiBLEngine();
	//destructor
//	virtual void __fastcall BeforeDestruction();

	void  (__closure *GetFileName) ();

public:  //main methods
	virtual void __fastcall Execute();
//	int DoBootLoad(char *fname,int Port,int RxDelay);

	void __fastcall SyncDoBootLoad(); //call do boot load from main VCL
	void __fastcall SyncFormCreate(); //call Form Create from main VCL

public: //duplicates are here if any...
	void byte_tx(int byte0, int byte1);
	void read_header(FILE *fptr, unsigned int *entry, unsigned int *length, unsigned int *address, int *page);
	void read_headers(FILE *fptr, unsigned int *length, unsigned int *address, int *page);
	void block_tx(FILE *fptr, unsigned int length_less_one, unsigned int address);
	void algo_tx(FILE *fptr);
	void read_convert(FILE *fptr, char *char_str, int *hex_dig, int *byte);
	void transmit(char byte);
	void wait_ack(void);
	void PrintCommError(char*,int i);


	int DoTI_BootLoad(String fname,int RxDelay);
	void AbortTI_BootLoad(void);
	//extern String TIBL_ErrorString;
	void algo_tx_array(const unsigned int* Array);
	void block_tx_array(const unsigned int* Array, unsigned int length_less_one, unsigned int address);


	//FILE *fptr_usr;
	//void SynchBaud(void);
	//unsigned int GetSectionCount(void);
	bool CheckForError(void);
	String TIBL_StepString;
	String TIBL_ErrorString;
	bool Abort_TI_BootLoader;
	//int ErrorCode;

	String AppPath;

};
//////////////////////////////////////////
#endif


