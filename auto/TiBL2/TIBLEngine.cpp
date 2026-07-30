///////////////////////////////////////////////////////////////
// TI Serial Boot Loader (TIBL) Engine
// (c) R. Wills, Intergrid, Inc. 2006
// Based on original TI code
///////////////////////////////////////////////////////////////
// Version History
// 1.00, 6/10/2006 Tesla's 150th Birthday - First Version
// 2.00, 10/23/2006 Borland Version

///////////////////////////////////////////////////////////////
//#include "Comm.h"
#include "stdio.h"
#include "Version.h"
#include "TiBL.h"
#include "SerialPort.h"
#include "SysUtils.hpp"
#include "Algos.h"
#include "TiBLEngine.h"


///////////////////////////////////////////////////////////////////////////////
// Parameter that may need to be changed in testing
#define BAUD_SYNCH_WAIT_TIME	2000

#define CLALGO_FNAME	"clr24_x1.hex"
#define ERALGO_FNAME	"era24_x1.hex"
#define PRALGO_FNAME	"prg24_x1.hex"
#define KERNEL_FNAME	"krnl24xx.hex"		// MOD 8/12/1999
#define ACKNOWLEDGE 0
#define BLOCK_LENGTH 200
#define ACK_WAIT_TIME 30	// S
#define ECHO_WAIT_TIME 5000	// times the echo checking loop
#define BAUD_DETECT_TIME 50	// 50*10mS
#define BAUD_DETECT_CHAR 0x0D	// Char used for baud detect
#define BAUD_DETECT_ECHO 0xAA // Echo char for baud rate detect
#define BAUD_DETECT_ECHO_WAIT_T 2	// mS
#define RIGHT_ECHO 15 // Number of continuous and correct echoing needed for baud detect


//constructor
TTiBLEngine::TTiBLEngine() : TThread(true)
{
//	this->Priority = tpHigher;
	this->FreeOnTerminate = false;
}

#include "About_TiBL.h"

void  __fastcall TTiBLEngine::SyncDoBootLoad() //call do boot load from main VCL
{




	GetFileName(); //calls the get filename callback to set our FileName

	OurTiBLForm->Engine = this;
	OurTiBLForm->Show();

}

void __fastcall TTiBLEngine::Execute()
{

	while(1)
	{
		if(Execute_DoBootLoad == true)
		{
			Execute_DoBootLoad = false;
			//ReturnValue is the thread ReturnValue inherited from TThread
			Synchronize(&SyncDoBootLoad); //ReturnValue = DoBootLoad(FileName.c_str(),UseComPort,100); // filename,port,RxDelay
			ReturnValue = (int) DoTI_BootLoad(FileName,RxDelay); // filename,RxDelay
			OurTiBLForm->Close();
			Execute_DoBootLoad = false; //kill other false starts
			return;
		}
		Sleep(100);
	}


}

///////////////////////////////////////////////////////////////////////////////
// Set the text color for the next text displayed on the screen.
void TTiBLEngine::InitSerial(int baud) {
	// Set up the input and output queue sizes
	TiBL_Engine_SerialPort->SetBaud(baud);
	TiBL_Engine_SerialPort->Setup( SBUFSIZ, SBUFSIZ );
	TiBL_Engine_SerialPort->ClearWriteBuffer();
	TiBL_Engine_SerialPort->ClearReadBuffer();

	TiBL_mprintf("Serial Port %u initialized at %u Baud",TiBL_Engine_SerialPort->GetPortNumber(),baud);
}

///////////////////////////////////////////////////////////////////////////////
// Get rid of remaining chars - and wait a while..
void TTiBLEngine::ClearRx(void) {
	char c;
	TiBL_Engine_SerialPort->ClearReadBuffer();
	TiBL_Engine_SerialPort->Flush();
	while(TiBL_Engine_SerialPort->BytesWaiting() > 0)  {
		Sleep(1);
		TiBL_Engine_SerialPort->Read(&c, 1);
	}
//	RxErrors=0;
}

////////////////////////////////////////////////////////////////////////////////
int TTiBLEngine::DoTI_BootLoad(String fname,int RxDelay) {
//char fname[100];
//char Title[50],AlgFname[200];;
char c;
unsigned int TotalBlocks,BlockCount;

//   FILE *fptr_clalgo, *fptr_eralgo, *fptr_pralgo; //, *fptr_btl;
//   FILE *fptr_kernel;
	unsigned int i, j;
	int s;
	char * cp;

   unsigned int entry = 0;
   unsigned int length = 0;
   unsigned int address = 0;
   int page = 0;
   unsigned int block_address = 0;
// Clear Error Return Vars
   Abort_TI_BootLoader=false;
   TIBL_ErrorString="";
   TIBL_StepString="Init";

   unsigned int k = 0;		// Number of whole blocks in a section
   unsigned int r = 0;		// Remainder
// Reset Progress Indicators
	OurTiBLForm->SetProgress1(0.0,clFuchsia);
	OurTiBLForm->SetProgress2(0.0,clFuchsia);

// Heading
	TiBL_mprintf("===================================================");
	TiBL_mprintf("TI Boot Loader    %s    %s           (C)Southwest Windpower 2006",
		__DATE__,__TIME__);
	TiBL_mprintf("===================================================");

// Close already possibly open files if running again
//this will wreak havoc with other threads of this TiBL instantiation	_fcloseall();
	ErrorCode=0;

	fname = AppPath + "\\" + fname;     //tmp for now...

// Open user code file
	if( (fptr_usr = fopen(fname.c_str(), "rt")) == NULL)   {
	TiBL_mprintf("Can't open user code file.");
	  ErrorCode=2; goto Fail;
   }
   TiBL_mprintf("Upload File [%s] Opened OK",fname);
/*
// Open clear algo file
	char AlgFname[200];
	strcpy(AlgFname,CLALGO_FNAME);
	if( (fptr_clalgo = fopen(AlgFname, "rt")) == NULL)   {
	TiBL_mprintf("Can't open clear algorithm file.");
      ErrorCode=3; goto Fail;
   }

// Open erase algo file
	strcpy(AlgFname,ERALGO_FNAME);
	if( (fptr_eralgo = fopen(AlgFname, "rt")) == NULL)   {
   	TiBL_mprintf("Can't open erase algorithm file.");
      ErrorCode=4; goto Fail;
   }

// Open programming algo file
	strcpy(AlgFname,PRALGO_FNAME);
	if( (fptr_pralgo = fopen(AlgFname, "rt")) == NULL)  {
   	TiBL_mprintf("Can't open prog algorithm file.");
      ErrorCode=5; goto Fail;
   }

// Open kernel file
	strcpy(AlgFname,KERNEL_FNAME);
	if( (fptr_kernel = fopen(AlgFname, "rt")) == NULL)   {
   	TiBL_mprintf("Can't open kernel file.");
	  ErrorCode=13; goto Fail;
   }
 */
////////////////////////////////////////////////////////////////////////////////
// Initialize serial port
	TIBL_StepString="Open Serial Port";
	InitSerial(38400);
	if(CheckForError()) goto Fail;

// Send <CR=0x0d>s till target sends back 0xaa
	TiBL_mprintf("Baud Synch:");
	TIBL_StepString="Baud";
	SynchBaud();
	if(CheckForError()) goto Fail;
	ClearRx();

////////////////////////////////////////////////////////////////////////////////
	TiBL_mprintf("");
	TiBL_mprintf("Initializing Kernel .. ");
	TIBL_StepString="Initializing Kernel";

// Transmit kernel.
	algo_tx_array(Kernel);
//	algo_tx(fptr_kernel);
	wait_ack(); // Wait for acknowledge
	if(CheckForError()) goto Fail;

	TiBL_mprintf("\rInitializing Kernel .. OK");
	OurTiBLForm->SetProgress2(0.1,clFuchsia);

///////////////////////////////////////////////////////////////////////////////
	TiBL_mprintf("Clearing ..");
	TIBL_StepString="Clearing";
// Read from file and transmit clear algorithm.
	algo_tx_array(ClearAlgo);
//	algo_tx(fptr_clalgo);

	wait_ack(); // Wait for acknowledge
	if(CheckForError()) goto Fail;
	TiBL_mprintf("\rClearing .. OK");
	OurTiBLForm->SetProgress2(0.2,clFuchsia);

///////////////////////////////////////////////////////////////////////////////
// Transmit erase algorithm.
	TiBL_mprintf("Erasing ..");
	TIBL_StepString="Erase";
	algo_tx_array(EraseAlgo);
//	algo_tx(fptr_eralgo);
	wait_ack(); // Wait for acknowledge
	if(CheckForError()) goto Fail;
	TiBL_mprintf("\rErasing .. OK");
	OurTiBLForm->SetProgress2(0.3,clFuchsia);

///////////////////////////////////////////////////////////////////////////////
// Transmit programming algorithm.
	TiBL_mprintf("Load Programm Algorithm ..");
	TIBL_StepString="ProgramAlgorithm";
	algo_tx_array(ProgAlgo);
//	algo_tx(fptr_pralgo);
	if(CheckForError()) goto Fail;
	TiBL_mprintf("\rLoad Program Algorithm .. OK");
	OurTiBLForm->SetProgress2(0.4,clFuchsia);

///////////////////////////////////////////////////////////////////////////////
// Start processing and transmitting user code
// get number of Blocks
//	TiBL_mprintf("");
//	TiBL_mprintf("Scan HEX file for Block Count ..");
	TIBL_StepString="BlockCount";
	TotalBlocks=GetSectionCount();
	BlockCount=0;

///////////////////////////////////////////////////////////////////////////////
// Transmit sections, starting at 0
	s = 0;
// Read header of file
	TiBL_mprintf("");
	TiBL_mprintf("Programming %02u Blocks",TotalBlocks);
	TiBL_mprintf("===============");

	TIBL_StepString="Program";
	read_header(fptr_usr, &entry, &length, &address, &page);
	if(CheckForError()) goto Fail;

	//TiBL_mprintf("Section %i: Entry=0x%04x Len=0x%u Addr=0x%04x",s, entry, length, address, page);

	for( ; ; ) {	// Loop on sections
// Calculate # blocks, remainder and initial block address
	 k = length/BLOCK_LENGTH;
      r = length-k*BLOCK_LENGTH;
	  TiBL_mprintf(""); // separate sections
	  //TiBL_mprintf("Blocks=%i  Remainder=%i", k,r);

      block_address = address;

	  for(j=0; j<k; j++)	{ // Loop on whole blocks
		BlockCount++;
		TiBL_mprintf("Block %02u: Section %u / %02u Addr=0x%04x",BlockCount, s+1, j+1,block_address);

// Inform target there is more unless this is the very first block
		if(j>0 || s>0)        {
			byte_tx(1, 0);
			if(CheckForError()) goto Fail;
		}	// if not first block

		block_tx(fptr_usr, BLOCK_LENGTH-1, block_address);
		if(CheckForError()) goto Fail;

		wait_ack(); // Wait for acknowledge
		if(CheckForError()) goto Fail;

		block_address += BLOCK_LENGTH;	// Update block address
// Update Progress Bar
		OurTiBLForm->SetProgress2(0.5+(((double)BlockCount+1)/(2*TotalBlocks)),clYellow);
		}	// Loop on blocks

// Transmit remainder
		if(r > 0)     {
		BlockCount++;
		TiBL_mprintf("Block %02u: Section %u / %02u Addr=0x%04x",BlockCount, s+1, j+1,block_address);

// Inform target there is more if this is not the very 1st block
			if(s>0 || k>0)  {
				byte_tx(1, 0);
				if(CheckForError()) goto Fail;
			}

			block_tx(fptr_usr, r-1, block_address);
			if(CheckForError()) goto Fail;

// Wait for acknowledge
			wait_ack(); // Wait for acknowledge
			if(CheckForError()) goto Fail;
// Update Progress Bar
	  OurTiBLForm->SetProgress2(0.5+(((double)BlockCount+1)/(2*TotalBlocks)),clYellow);
	  }	// if remainder is > 0

// Start processing next section
	s++;

// Read header of next section
	read_headers(fptr_usr, &length, &address, &page);
	if(length == 0) break;  // V. R. Dun
	if(CheckForError()) goto Fail;
	//TiBL_mprintf("Section %i: Entry=0x%04x Len=0x%u Addr=0x%04x",s, entry, length, address, page);
	}	// Loop on sections

	fclose(fptr_usr);


// Inform target there is no more
	byte_tx(0, 0);
	if(CheckForError()) goto Fail;

   /////////////// Show Results ///////////////////
	TiBL_mprintf("");
	TiBL_mprintf("TI BOOT LOAD SUCCESSFUL - Code File %s loaded OK!",ExtractFileName(fname));
	TiBL_Engine_SerialPort->SetBaud(19200);
	return true;

Fail:
	TiBL_mprintf("");
	TIBL_ErrorString=TIBL_ErrorString+" [Step: "+TIBL_StepString+"]";
	TiBL_mprintf("TI BOOT LOAD FAILED -- %s",TIBL_ErrorString.c_str());
	TiBL_Engine_SerialPort->SetBaud(19200);
	return false;
}   // End of Do_TI_BootLoad

///////////////////////////////////////////////////////////////////////////////
void TTiBLEngine::algo_tx_array(const unsigned int* Array) {
// Read from Array and transmit clear, erase or prog algo.
// The format of a section of data is as follows:
// ENTRY
// LENGTH
// ADDRESS
// PAGE
// DATA
// DATA
// ...
// ...
// ...
// There are LENGTH of data.

// The format of the section of data transmitted is as follows:
// ADDRESS
// LENGTH
// PAGE
// DATA
// DATA
// ...
// ...
// ...
// Number of DATA read from file and transimitted is LENGTH+1.
	int i;

 //  unsigned int entry=Array[0];
   unsigned int length=Array[1];
   unsigned int address=Array[2];
//   int page=Array[3];

// Transmit whole algorithm
	block_tx_array(&Array[4], length-1, address);
}


///////////////////////////////////////////////////////////////////////////////
void TTiBLEngine::read_convert(FILE *fptr, char *char_str, int *hex_dig, int *byte) {
// Reads an ascii word of hex number, converts each hex digit,
// and calculates the low and high bytes of the word.
	int i;

// Read in word
	if(fgets(char_str, 32, fptr) == NULL) {
	TIBL_ErrorString="Error reading file. Reading word.";
	return;
   }

//	TiBL_mprintf("Character string read in:"); puts(char_str);

// Convert the hex digits
	for(i=0; i<4; i++)
   {
   	if(char_str[i] > 0x60) hex_dig[i] = char_str[i]-0x57;
   	else if(char_str[i] > 0x40)hex_dig[i] = char_str[i]-0x37;
	  else hex_dig[i] = char_str[i]-0x30;
   }
   byte[0] = hex_dig[2]*16 + hex_dig[3];
   byte[1] = hex_dig[0]*16 + hex_dig[1];

   return;
}

///////////////////////////////////////////////////////////////////////////////
void TTiBLEngine::transmit(char byte) {
// Transmit a byte and confirm echo
	char c;
	int i;

   ClearRx();
   TiBL_Engine_SerialPort->Write(byte);
   for(i=0 ;i<ECHO_WAIT_TIME ;i++)	{	// Wait for ECHO_WAIT_TIME milliseconds
		Sleep(1); // wait a few time slices
	if(TiBL_Engine_SerialPort->BytesWaiting() > 0) {
      	TiBL_Engine_SerialPort->Read(&c,1);
//         	TiBL_mprintf("Number received:"); TiBL_mprintf(" %X", echo);
			if( c != byte)
				TIBL_ErrorString="Echo Did Not Match";
				return; // Echo doesn't match.
      }
   }
	TIBL_ErrorString="Time out waiting for echo";
}

///////////////////////////////////////////////////////////////////////////////
void TTiBLEngine::wait_ack() {
// Wait for acknowledgement.
	unsigned int i,j;
	char acknowledge;

    for(i=0;i<200 ;i++)	{	// Wait for 20 seconds.
		for(j=0;j<100 ;j++)	{	// Wait for 100 ms
		Sleep(1);
		if(CheckForError()) return;  // this handles abort button
		if(TiBL_Engine_SerialPort->BytesWaiting() > 0) {
			TiBL_Engine_SerialPort->Read(&acknowledge,1);
//         	TiBL_mprintf("Number received:"); TiBL_mprintf(" %X", acknowledge);
			if( acknowledge != ACKNOWLEDGE)
				TIBL_ErrorString="Bad Ack Char";  // Acknowledge doesn't match.
			return;
			}
		}
   }
   TIBL_ErrorString="Timeout Waiting for Acknowledge";	// Time out waiting for echo.
}

///////////////////////////////////////////////////////////////////////////////
void TTiBLEngine::read_header(FILE *fptr, unsigned int *entry, unsigned int *length, unsigned int *address, int *page) {
// Read from file and convert file header information
// The header of a file is as follows:
// ENTRY
// LENGTH
// ADDRESS
// PAGE
// DATA
// DATA
// ...
// ...
// ...
// There are LENGTH of DATA.
   char char_string[32];
   int hex_digit[4];
   int byte[2];

// Read in ENTRY
	read_convert(fptr, char_string, hex_digit, byte);
   *entry = byte[1]*256+byte[0];

// Read in LENTH
	read_convert(fptr, char_string, hex_digit, byte);
   *length = byte[1]*256+byte[0];

// Read in ADDRESS
	read_convert(fptr, char_string, hex_digit, byte);
   *address = byte[1]*256+byte[0];

// Read in PAGE
	read_convert(fptr, char_string, hex_digit, byte);
   *page = byte[1]*256+byte[0];
   return;
}
///////////////////////////////////////////////////////////////////////////////
void TTiBLEngine::read_headers(FILE *fptr, unsigned int *length, unsigned int *address, int *page)
// Read from file and convert section header information
// The format of a section of data is as follows:
// LENGTH
// ADDRESS
// PAGE
// DATA
// DATA
// ...
// ...
// ...
// There are LENGTH of DATA.
//
{
   char char_string[32];
   int hex_digit[4];
   int byte[2];

// Read in LENGTH
	read_convert(fptr, char_string, hex_digit, byte);
  *length = byte[1]*256+byte[0];
   if(*length == 0) {
//	TIBL_ErrorString="End of user code reached. Reading length.";
	  return;	// End of user code reached.
   }

// Read in ADDRESS
	read_convert(fptr, char_string, hex_digit, byte);
   *address = byte[1]*256+byte[0];

// Read in PAGE
	read_convert(fptr, char_string, hex_digit, byte);
   *page = byte[1]*256+byte[0];
}
///////////////////////////////////////////////////////////////////////////////
void TTiBLEngine::block_tx(FILE *fptr, unsigned int length_less_one, unsigned int address) {
// Read from file and transmit a block of data
// The format of the block of data transmitted is as follows:
// ADDRESS
// LENGTH
// PAGE
// DATA
// DATA
// ...
// ...
// ...
// Number of DATA read from the file and transimitted is length_less_one+1.
   unsigned int i, j;
   char char_string[32];
   int hex_digit[4];
   int byte[2];


// Transmit ADDRESS
	transmit(address&0xff);
	transmit((address&0xff00)>>8);

// Transmit length
	transmit(length_less_one&0xff);
	transmit((length_less_one&0xff00)>>8);

// Read and transmit data
//	TiBL_mprintf("Len=%u",length_less_one);
	for(j=0; j<=length_less_one; j++) {
		OurTiBLForm->SetProgress1((double)j/(double)length_less_one,clLime);
		read_convert(fptr, char_string, hex_digit, byte);
		if(CheckForError())return;

	transmit(byte[0]);
	transmit(byte[1]);
   } // for j
   return;	// Success
}


///////////////////////////////////////////////////////////////////////////////
void TTiBLEngine::byte_tx(int byte0, int byte1)  {
// Transmit two bytes, byte0 and byte1
	transmit(byte0);
	transmit(byte1);
}

///////////////////////////////////////////////////////////////////////////////
// Send <CR=0x0d>s till target sends back 0xaa
void TTiBLEngine::SynchBaud(void) {
int i;
char c;
	ClearRx();
	TiBL_mprintf("Sending <return>s for Baud Search");
// Baud Rate Determination Loop ///////////////////
	for(i=0;i<BAUD_SYNCH_WAIT_TIME;i++) { // 2000 nom
		if(CheckForError()) {
		return;
		}
		OurTiBLForm->SetProgress1((double)i/BAUD_SYNCH_WAIT_TIME,clYellow);
		c=0x0D;
		TiBL_Engine_SerialPort->Write(&c, 1);
		Sleep(20); // wait a few time slices
		if (TiBL_Engine_SerialPort->BytesWaiting() > 0)	{ 
			TiBL_Engine_SerialPort->Read(&c, 1);
			if((c&0xff)==0xAA) {
				TiBL_mprintf("Baud Rate Set OK");
				ClearRx();
				return;
				}
			} // end if BytesWaiting
		} // for
	TIBL_ErrorString="-- Baud Rate Detect Failed - Check Boot Jumper, Serial Connection - Repower!";
}
////////////////////////////////////////////////////////////////////////////////
// Get Code Section Count   (not working yet)
unsigned int TTiBLEngine::GetSectionCount(void) {
int	s = 0;
unsigned int Count=0;
unsigned int entry = 0;
unsigned int length = 0;
unsigned int address = 0;
int page = 0;
unsigned int i,j,k,r;
char char_string[32];

// Read header of file
	read_header(fptr_usr, &entry, &length, &address, &page);
////////////////////////////////////////////////////////////////////////////////
	for( ; ; ) {	// Loop on sections
// Calculate # blocks, remainder and initial block address
	  k = length/BLOCK_LENGTH;
	  r = length-k*BLOCK_LENGTH;

	  for(j=0; j<k; j++)	{ // Loop on whole blocks
		Count++;
		//TiBL_mprintf("cBlock %02i", j);
			for(i=0; i<=BLOCK_LENGTH-1; i++) {
				if(fgets(char_string, 32, fptr_usr) == NULL) {
					TIBL_ErrorString="Error reading Hex File";
					return 0;
				}
			}
		}	// Loop on blocks
		if(r>0) {
				Count++;
				//TiBL_mprintf("cRemainder");
				for(i=0; i<=r-1; i++) {
				if(fgets(char_string, 32, fptr_usr) == NULL) {
					TIBL_ErrorString="Error reading Hex File";
					return 0;
				}
			}
		}	// if remainder is > 0

// Start processing next section
		s++;

// Read header of next section
	read_headers(fptr_usr, &length, &address, &page);
	if(length == 0) break;
	}	// Loop on sections

// Reposition file at beginning
	fseek(fptr_usr,0,SEEK_SET);

  return Count;
}

////////////////////////////////////////////////////////////////////////////////
void TTiBLEngine::PrintCommError(char*,int i) {
switch(i) {
	  case -1:
		TIBL_ErrorString="[%s] Timed out waiting for echo. Transmitting address.";
		 break;
	  case -2:
		TIBL_ErrorString="[%s] Reading RS232 failed. Transmitting address.";
		 break;
	  case -3:
		TIBL_ErrorString="[%s] Echo received didn't match. Transmitting address Low.";
		 break;
	  }
}
////////////////////////////////////////////////////////////////////////////////
void TTiBLEngine::AbortTI_BootLoad(void) {
	Abort_TI_BootLoader=true;
}

///////////////////////////////////////////////////////////////////////////////
bool TTiBLEngine::CheckForError(void) {
	if(Abort_TI_BootLoader)
		TIBL_ErrorString="Operator Abort";
	if(TIBL_ErrorString!="")
		return true;
	else
    	return false;
}
////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void TTiBLEngine::block_tx_array(const unsigned int* Array, unsigned int length_less_one, unsigned int address) {
// Read from file and transmit a block of data
// The format of the block of data transmitted is as follows:
// ADDRESS
// LENGTH
// PAGE
// DATA
// DATA
// ...
// ...
// ...
// Number of DATA read from the file and transimitted is length_less_one+1.
   unsigned int j;
   int byte[2];


// Transmit ADDRESS
	transmit(address&0xff);
	transmit((address&0xff00)>>8);

// Transmit length
	transmit(length_less_one&0xff);
	transmit((length_less_one&0xff00)>>8);

// Read and transmit data
//	TiBL_mprintf("Len=%u",length_less_one);
	for(j=0; j<=length_less_one; j++) {
		OurTiBLForm->SetProgress1((double)j/(double)length_less_one,clLime);
		if(CheckForError())return;
		byte[0]=Array[j]&0xFF;
		byte[1]=(Array[j]>>8)&0xFF;
		transmit(byte[0]);
		transmit(byte[1]);
   } // for j
   return;	// Success
}
/*   Not Used Anymore
///////////////////////////////////////////////////////////////////////////////
void algo_tx(FILE *fptr) {
// Read from file and transmit clear, erase or prog algo.
// The format of a section of data is as follows:
// ENTRY
// LENGTH
// ADDRESS
// PAGE
// DATA
// DATA
// ...
// ...
// ...
// There are LENGTH of data.

// The format of the section of data transmitted is as follows:
// ADDRESS
// LENGTH
// PAGE
// DATA
// DATA
// ...
// ...
// ...
// Number of DATA read from file and transimitted is LENGTH+1.
	int i;

   unsigned int entry;
   unsigned int length;
	unsigned int address;
   int page;

// Read header
	read_header(fptr, &entry, &length, &address, &page);

   if(length == 0)
	TIBL_ErrorString="Length of utility code is zero. Reading header.";

	if(CheckForError()) goto Error_Return;

//   TiBL_mprintf("Header information: ");
//   TiBL_mprintf("%x, %x, %x, %x", entry, length, address, page);
//   TiBL_mprintf("Type any key to continue.");
//   getc(stdin);


// Transmit whole algorithm
	block_tx(fptr, length-1, address);
Error_Return:
   fclose(fptr);	// Close kernel file.

}
*/

