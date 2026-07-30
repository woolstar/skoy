// FlashProg.cpp
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "FlashLoad.h"
#include "SIPComm.h"
#include "Coff.h"
#include "SIPCmds.h"
#include "SIP.h"
#include "SkyLoad.h"
#include "SerialPort.h"
#include <IniFiles.hpp>
#include "daytime.h"
#include "SkyLoad_Version.h"
extern FILE *CoffFile;
extern unsigned int RxDelay;
//char* TimeString(time_t Time);
extern CSerialPort *SerialPort;

extern TIniFile *IniFile;

void ShutdownInverter();
void StartTargetLoader();
void GetBLStatusWait(bool);
void PrintBootStatus();
extern TFlashLoad *FlashLoad;


///////////////////////////////////////////////////////////////////////////////
// Constructor
TFlashLoad::TFlashLoad(void) {

}
///////////////////////////////////////////////////////////////////////////////
// Cleanup after each run
void TFlashLoad::Cleanup(void) {
// SerialPort->Close();
// delete SerialPort;
 if(CoffFile!=NULL)
	fclose(CoffFile);
}
///////////////////////////////////////////////////////////////////////////////
// Constructor

////////////////////////////////////////////////////////////////////////////////
// The Programming Sequence for Uploading Code to the TI DSP
///////////////////////////////////////////////////////////////////////////////
void TFlashLoad::Upload(char *FName, unsigned int SerialPortNumber) {
unsigned int SegNum,i,Pages;
unsigned short LocalPageCRC;
unsigned int LocalImageCRC;

// Get Start Time
	StartTime=Time();
// Prepare for Upload
/////////////////////
	ErrorCodeString="";
	TargetPagesFlashed=0;
	AbortLoad=false;
// Reset Sync as it gets turned off later.
// DCM: You can just set it to "true" here..
	SyncCheck=IniFile->ReadBool("SKYLOAD","SyncCheck",true);

// Heading
	frmSkyLoad2->mprintf("==================================================================");
	frmSkyLoad2->mprintf("SKYSTREAM SOFTWARE UPLOADER %s    %s    %s    (C)Southwest Windpower 2006",
		SKYLOAD_VERSION,__DATE__,__TIME__);
// Initialize Serial Port
	frmSkyLoad2->mprintf("==================================================================");
	SetProgress("Opening Serial Port");
//	SerialPort=new CSerialPort;
//	SerialPort->Open(SerialPortNumber,19200);
	InitSIP();
	if(ErrorCodeString!=""){Cleanup(); return;}
	//if we are here then SerialOK is good...
	SerialOK = true;
	frmSkyLoad2->mprintf("Serial Port %u Opened OK",SerialPort->GetPortNumber());
// Open Coff File
	frmSkyLoad2->mprintf("==================================================================");
	frmSkyLoad2->mprintf("Reading Coff File");
	frmSkyLoad2->mprintf("%s",FName);
	SetProgress("Opening Coff File");
	OpenCOFF(FName);
	if(ErrorCodeString!=""){Cleanup(); return;}
	Load_Init(); // set up section table
	if(ErrorCodeString!=""){Cleanup(); return;}

// Send GetBLStatus till target responds
	frmSkyLoad2->mprintf("==================================================================");
	frmSkyLoad2->mprintf("Getting Boot Loader Status");
	SetProgress("Getting Boot Loader Status");
	GetBLStatusWait(true); // true param means search for baud rate
	if(ErrorCodeString!=""){Cleanup(); return;}
	PrintBootStatus();

// If Application program is running, first shutdown inverter
// Then log a boot shutdown event code
	if(AppRunning)ShutdownInverter();
	if(ErrorCodeString!=""){Cleanup(); return;}
	SetProgress("Shutting Down Inverter");

// If Application program is stopped, then jump to boot loader
	if(AppRunning)StartTargetLoader();
	if(ErrorCodeString!=""){Cleanup(); return;}
	SetProgress("Waiting for Boot Loader Response");

// Check we still can get GetBLStatus
	GetBLStatusWait(false); // false param means don't search for baud rate
	if(ErrorCodeString!=""){Cleanup(); return;}
	SetProgress("Preparing to Program");

// Show info on what's currently loaded in Target
	if(Target_HW_Type==UNPROGRAMMED)
		frmSkyLoad2->mprintf("Target Hardware is UNPROGRAMMED");
	else {
		if(Target_HW_Type==SKYSTREAM)
			frmSkyLoad2->mprintf("Target Hardware is SKYSTREAM");
		else
			frmSkyLoad2->mprintf("Target Hardware is UNKNOWN: %u",Target_HW_Type);

		frmSkyLoad2->mprintf(" - Current Software Rev = %01u.%.02f",Target_SW_Rev/1000,0.01*Target_SW_Rev);
		}
////////////////////////////////////////////////////////////////////////////////
// - Check if it's OK to Program
// If the Hardware Type is not UNPROGRAMMED, it must match the
// hardware type of the selected file, or a download will not be allowed
if(File_HW_Type!=SKYSTREAM) {
	ErrorCodeString.printf("Image File is not a SkyStream File..");
	{Cleanup(); return;}
	}

	frmSkyLoad2->mprintf("==================================================================");
	frmSkyLoad2->mprintf("Starting Upload of Software Rev%6.03f [%u Segments  %u Pages]",
		0.001*File_SW_Rev,NSegments,Image_Pages);

if((Target_HW_Type!=SKYSTREAM)&&(Target_HW_Type!=UNPROGRAMMED)) {
//	 ErrorCode=21;
	frmSkyLoad2->mprintf("WARNING - Target Hardware is not SkyStream..");
//	{Cleanup(); return;}
	}

// Check that SW Rev is later than the one in the device
if(Target_HW_Type!=UNPROGRAMMED) {
	if(File_SW_Rev<Target_SW_Rev) {
		frmSkyLoad2->mprintf("WARNING - File SW Rev(%5.03f) is Earlier than Target SW Rev(%5.03f)..",
			0.001*File_SW_Rev,0.01*Target_SW_Rev);
		}
	else if(File_SW_Rev==Target_SW_Rev) {
		frmSkyLoad2->mprintf("WARNING - File SW Rev(%5.03f) is the same as Current SW Rev(%5.03f)..",
			0.001*File_SW_Rev,0.001*Target_SW_Rev);
		}
	else  {
		frmSkyLoad2->mprintf("Upgrading from Rev%6.03f",0.001*Target_SW_Rev);
		}
	}

// -- start upload - Send Init Command
// The ccBOOT_Init command is sent by PCM Flash to start
// a new image file download sequence.
	SetProgress("Sending Boot Init Command");
	frmSkyLoad2->mprintf("Sending Boot Init Command");
	SendCommandWait(ccBOOT_INIT); if(ErrorCodeString!=""){Cleanup(); return;}

//////////////////////////
// -- Upload Flash Pages
	SetProgress("Uploading Image Pages to Flash Memory");
	frmSkyLoad2->mprintf("Uploading Image:");
	Init_Send_Segment(); // Go to beginning of COFF file
	InitImageCRC16(); // Init CRC3 for Image CRC (DEBUG)
	ImageLengthSent=0; // Zero sent character count
	RetryHappened=false;
	SIP_Receive(RxDelay); // Clear Rx Buffer

// Send and Check Segments
	for(SegNum=0;SegNum<NSegments;SegNum++) {
		frmSkyLoad2->SetProgressBar(((double)SegNum+1)/NSegments,clLime);
		if((SegNum%SegsPerPage)==0) {// First Segment of new page
			InitPageCRC16(); // Init CRC2 for Page CRC
//			DebugPageIndex=0; // for storing whole page
//			fprintf(DBF,"\rPage %u",SegNum/SegsPerPage);
			}

		if(RetryHappened) {
			SIP_Receive(RxDelay); // Clear Rx Buffer
			RetryHappened=false;
			}
		Send_Segment(SegNum);
		if(ErrorCodeString!=""){Cleanup(); return;}
		
		Pages=(SegNum+1)/SegsPerPage; // Pages Flashed

// Show Page Count on Form
		String PageString;
		PageString.printf("Page %03u of %03u",Pages,Image_Pages);
		frmSkyLoad2->lbPageCount->Caption=PageString;

		if((SegNum%SegsPerPage)==(SegsPerPage-1)) {
			LocalPageCRC=ResultPageCRC16();
			PageCRCs[Pages-1]=LocalPageCRC;
			}

		// Response is page number, segment number, Status, Page CRC (valid if Status==2)
		//Status Return: 0=param error, 1=seg loaded, 2=page saved

		frmSkyLoad2->mprintf("\rPage=%03u Segment %03u Address=0x%04x",
		  TargetPagesFlashed,SegNum+1,ImageLengthSent+IMAGE_START_ADDRESS);

		if(AbortLoad) {
			ErrorCodeString="Upload Cancelled by Operator";
			Cleanup(); return;
			}

		if(SegNum!=TargetSegNum) {
			ErrorCodeString.printf("Segnum Mixup: Sent=%u Target=%u",SegNum,TargetSegNum);
			{Cleanup(); return;}
			}

		if(Pages!=TargetPagesFlashed) {
			ErrorCodeString.printf("Page Number Mixup: Pages=%u Target=%u",Pages,TargetPagesFlashed);
			{Cleanup(); return;}
			}

		if(TargetSegStatus==0) {
			ErrorCodeString.printf("Param Error - Boot Save Segment");
			{Cleanup(); return;}
			}
		else if(TargetSegStatus==2) { // page saved - check returned CRC
			if(LocalPageCRC!=TargetPageCRC) { // local and remote calc values
				ErrorCodeString.printf("Page CRC Error - Local 0x%04x Remote  0x%04x ",
					LocalPageCRC,TargetPageCRC);
				{Cleanup(); return;}
				}
			} //if(TargetSegStatus
	} // for SegNum
///////////////////////////////////////////////////////////////////////////////
// -- Check CRC of Uploaded Image (debug)
	LocalImageCRC=ResultImageCRC16();
	frmSkyLoad2->mprintf("Sent Bytes = %u 0x%04x",ImageLengthSent,ImageLengthSent);
	frmSkyLoad2->mprintf("==================================================================");
	frmSkyLoad2->mprintf("Getting Target Image CRC .. Sync Checking OFF ..");
	SetProgress("Getting Target Image CRC");
	SyncCheck=false;
	Target_Image_CRC=0;
	// Clear any prev responses
	SIP_Receive(RxDelay); // This has delay included. Param is rx retry count
	SIPCommandReceived=0;
	// Send Command
	SIPSend(ccBOOT_GET_IMAGE_CRC,0,Image_Pages); // Get Image CRC Starting at zero for NPages
	for(i=0;i<500;i++) {
		SIP_Receive(RxDelay); // This has delay included. Param is rx retry count
		frmSkyLoad2->SetProgressBar((double)i/500,clYellow);
//		frmSkyLoad2->mprintf(".");

		if(SIPCommandReceived) {
			if(SIPCommandReceived!=ccBOOT_GET_IMAGE_CRC) { 
				ErrorCodeString.printf("ImageCRC: Received Different SIP Packet T=0x%04x R=0x%04x!",
					ccBOOT_GET_IMAGE_CRC,SIPCommandReceived);
				{Cleanup(); return;}
				}
			if(SIPCommandReceived)
				goto HaveCRC;
			}
		}
	ErrorCodeString.printf("ImageCRC: SIP Timeout, Cmd=0x%04",ccBOOT_GET_IMAGE_CRC);
	if(ErrorCodeString!=""){Cleanup(); return;}
HaveCRC:
//	frmSkyLoad2->mprintf("Image CRC: OK");
	if(LocalImageCRC!=Target_Image_CRC) { // local and remote calc values
		ErrorCodeString.printf("Image CRC Error - Local 0x%04x Remote  0x%04x ",
			LocalImageCRC,Target_Image_CRC);
		{Cleanup(); return;}
		}
	else {
		frmSkyLoad2->mprintf("Image CRC Match - Local 0x%04x Remote  0x%04x ",
			LocalImageCRC,Target_Image_CRC);
		}

/*
//	time(&current_time);	// returns seconds since 1970 as a time_t (GMT)
//DL_TimeStamp = current_time;						
//Download_TS = Download_TS.AddSeconds(DL_TimeStamp); // convert to DateTime
//Download_TS = Download_TS.ToLocalTime();			// convert to local time
//DL_TimeStamp = (unsigned long)( ( Download_TS.Ticks - TS1970.Ticks ) / 10000000 );
*/
///////////////////////////////////////////////////////////////////////////////
// -- Start Boot Load Operation in Target
frmSkyLoad2->mprintf("==================================================================");
frmSkyLoad2->mprintf("Clearing and programming internal flash..." );
// Timestamp
time_t DL_TimeStamp;
DL_TimeStamp=(unsigned long)time(NULL);
DL_TimeStamp-=_timezone; // this is gmt
if(_daylight)
	DL_TimeStamp+=3600;
frmSkyLoad2->mprintf("Timestamp=%s",TimeString(DL_TimeStamp));
SIPSend(ccBOOT_LOAD_PROGRAM,Image_Pages,LocalImageCRC,File_HW_Type,File_SW_Rev,(unsigned long)DL_TimeStamp);
SetProgress("Programming DSP Flash");
// Get a status back as part of the boot load process:
// - Clear
// - Erase
// - Program
SyncCheck=false;
SIPCommandReceived=0; // This will be filled with RxCommand if a SIP packet is received
frmSkyLoad2->mprintf("Waiting for Application to Respond..");
// Wait Loop
	for(i=0;i<200;i++) { // 10 retries
	frmSkyLoad2->SetProgressBar((double)i/200,clYellow);
		if(GetBLStatus()) {
			frmSkyLoad2->mprintf("Status Received:");PrintBootStatus();
			goto ShowFinalStatus;
			}
		Sleep(10);
		if(AbortLoad){Cleanup(); return;}
		}
// Program Timeout
	ErrorCodeString="Timeout Waiting for Application to Respond";
	Cleanup(); return;

///////////////////////////////////////////////////////////////////////////////
ShowFinalStatus:
// Show Status from programming effort.
String BootStatusString;
	switch(BootStatus) {
		case beOK:
		case beOK2:                             // JDF Added
		case beOK3:                             // JDF Added
			BootStatusString="-OK-";
			{Cleanup(); return;}
			//goto CheckProgCRC;
		case beBAD_IMAGE_CRC:
			BootStatusString="Bad Image CRC";
			break;
		case beCLEAR_FAIL:
			BootStatusString="Clear Failed";
			break;
		case beERASE_FAIL:
			BootStatusString="Erase Failed";
			break;
		case bePAGE_CRC:
			BootStatusString="Bad Page CRC";
			break;
		case bePROG_FAIL:
			BootStatusString="Prog Failed";
			break;
		case beFLASH_ID_ERR:
			BootStatusString="Flash ID Error";
			break;
		case beFLASH_TEST_ERR:
			BootStatusString="Flash Test Error";
			break;
		case beBAD_PROG_CRC:
			BootStatusString="Bad Program CRC";
			break;
		default:
			BootStatusString.printf("Unknown Boot Status Value: %u",BootStatus);
			break;
		}
	frmSkyLoad2->mprintf(BootStatusString.c_str());
	if(BootStatusString=="-OK-")  {
		ErrorCodeString="";
		}
	else {
		ErrorCodeString=BootStatusString;
		 }
	Cleanup();
	return;
} //  End of Upload Routine

///////////////////////////////////////////////////////////////////////////////
void TFlashLoad::Init_Send_Segment(void) {
	CoffSection=0;
	SectionBytes=0;
	if(SectLocation[CoffSection]) // only seek non-fill blocks
		fseek(CoffFile, SectLocation[CoffSection], SEEK_SET); // set to start of section headers
	frmSkyLoad2->mprintf("-- Section %2u Addr=0x%04x  Size=0x%04x %s",
		CoffSection+1,SectAddress[CoffSection],SectSize[CoffSection], SectName+(CoffSection*20) );
	if(SectAddress[CoffSection]!=0x1000) {
		ErrorCodeString.printf("Start of Coff File is not at 0x1000 (=0x%04x)",SectAddress[CoffSection]);
	PrintedSectionInfo=true; // put a CR if segment data is following
	}
}

////////////////////////////////////////////////////////////////////////////////
// Send a Segment
void TFlashLoad::Send_Segment(unsigned int SegmentNum) {
// Read from user out file and transmit to target.
unsigned int i,SegSIPCommand,LoadAddress;
unsigned char SegBuf[MAX_SEGMENT_SIZE];
unsigned char c;
bool SegisAllFill;

	SIP_Receive(10); // Clear Rx Buffer

	SegisAllFill=true;
	ErrorRoutine="Send_Segment"; // For Error Decode
//	ffrmSkyLoad2->mprintf(DBF,"\rSegment %u",SegmentNum);

// Upload
	for(i=0; i<SegmentSize; i++) {
		if(AbortLoad)return;
		if((CoffSection<Num_Sections) // CoffSection == Num_Sections to fill last page
			&& SectLocation[CoffSection]) { // only read non-fill blocks
			fread(&c, 1, 1, CoffFile);
			SegisAllFill=false;
//c=0xff; // DEBUG 0xB441 is the correct CRC for 128 x 4 of 0xff
			}
		else {
			c=0xFF;
			}
		SegBuf[i]=c; // load into buffer, ready to send
//SegisAllFill=true; // ***DEBUG***
//		DebugPage[DebugPageIndex++]=c;
		AppendPageCRC16(c); // Accumulate the page CRC
		AppendImageCRC16(c); // Accumulate the Image CRC
//		if((ImageLengthSent%32)==0)
//			ffrmSkyLoad2->mprintf(DBF,"\r%03u-",i);
//		ffrmSkyLoad2->mprintf(DBF,"%02X",c);
		ImageLengthSent++;
// Check for end of COFF Section
		if(CoffSection<(Num_Sections-1)) { // Not last page fill
			SectionBytes++;
			if(SectionBytes>=SectSize[CoffSection]) {
				CoffSection++;
				//ffrmSkyLoad2->mprintf(DBF,"-%u-",CoffSection);

				LoadAddress=(((SegmentNum*SegmentSize)+i+1)/2)+SectAddress[0];
				if(SectAddress[CoffSection]!=LoadAddress) { // Check COFF address against load so far..
					ErrorCodeString.printf("Coff Seg Address Error: Load=0x%04x Coff=0x%04x",
						SectAddress[CoffSection],LoadAddress);
					}
				SectionBytes=0;
				if(SectLocation[CoffSection]) // only seek non-fill blocks
					fseek(CoffFile, SectLocation[CoffSection], SEEK_SET); // set to start of section headers
					frmSkyLoad2->mprintf("-- Section %2u Addr=0x%04x  Size=0x%04x %s",
					CoffSection+1,SectAddress[CoffSection],SectSize[CoffSection], SectName+(CoffSection*20) );
					PrintedSectionInfo=true;
				} // not last page fill
			} // if SectionBytes..
		} // for i
	if(PrintedSectionInfo) {
		PrintedSectionInfo=false;
//		frmSkyLoad2->mprintf("");
		}
// Send the Segment
	for(i=0;i<100;i++) { // 100 retries
		Sleep(1); // wait a while before Sending
// If segment is all fill, send the short cut fill command, else send the data array
		if(SegisAllFill) {
		SIPSend(ccBOOT_SAVE_FILLED_SEGMENT,1,SegmentNum,SegmentSize); // Args are NBuffer, Segment, SegmentSize
		SegSIPCommand=ccBOOT_SAVE_FILLED_SEGMENT;
 //		frmSkyLoad2->mprintf("TxSeg%03u-FILL:",SegmentNum+1);
//		ffrmSkyLoad2->mprintf(DBF,"Z");
		}
	else {
		TxLoadMasterHeader(ccBOOT_SAVE_SEGMENT);
		SegSIPCommand=ccBOOT_SAVE_SEGMENT;
		TxLoadInt(1); // Args are NBuffer, Segment, SegmentSize
		TxLoadInt(SegmentNum); // Args are NBuffer, Segment, SegmentSize
		TxLoadInt(SegmentSize); // Args are NBuffer, Segment, SegmentSize
		TxLoadStruct((char*)SegBuf,SegmentSize);
		SIPTransmit();
//		frmSkyLoad2->mprintf("TxSeg%03u-DATA:",SegmentNum+1);
		}
// Check for Success
		SIPCommandReceived=0; // This will be filled with RxCommand if a SIP packet is received
		Sleep(5); // wait a while before listening
		SIP_Receive(RxDelay); // This has delay included. Param is rx retry count
		if(ErrorCodeString!="") {
			frmSkyLoad2->mprintf("Segment Send Error %s - Retry",ErrorCodeString);
			ErrorCodeString="";
			goto Retry;
			}
		if(SIPCommandReceived==SegSIPCommand) { // Have Good Response
			//frmSkyLoad2->mprintf("---OK---");
			return;
			}
		else if(SIPCommandReceived) {
			ErrorCodeString.printf("Received Different SIP Packet T=0x%04x R=0x%04x!",
				ccBOOT_SAVE_SEGMENT,SIPCommandReceived);
			continue; // try again
			}
Retry:
		if(AbortLoad)return;
		frmSkyLoad2->mprintf("Retry %u",i+1);
		RetryHappened=true;
		Sleep(10); // wait for inverter to get its act together
		} // end i retries
		ErrorCodeString.printf("Segment Send Failed - %u retries",i);
}

////////////////////////////////////////////////////////////////////////////////
void TFlashLoad::Abort(void) {
	AbortLoad=true;
	ErrorCodeString="Upload Cancelled by Operator";
}

////////////////////////////////////////////////////////////////////////////////
void TFlashLoad::SetProgress(String P) {
Progress=P;
frmSkyLoad2->teProgress->Text=P;
}

///////////////////////////////////////////////////////////////////////////////
// Get Boot Loader Status
bool GetBLStatus(void) {
	FlashLoad->ErrorRoutine="GetBLStatus"; // For Error Decode
	SIPCommandReceived=0; // This will be filled with RxCommand if a SIP packet is received
	SIPSend(ccGET_BL_STATUS,0xbbbb); // bbbb tells embedded BL that we are a BL program
	Sleep(10);
	SIP_Receive(RxDelay); // This has delay included. Param is retry count
	if(SIPCommandReceived==ccGET_BL_STATUS) {
		return true;
		}
	else if(SIPCommandReceived) {
		FlashLoad->ErrorCodeString.printf("Received Non-Status SIP Packet!");
		}
	return false;
}

///////////////////////////////////////////////////////////////////////////////
// Get Boot Loader Status
void GetBLStatusWait(bool FindBaud) {
int i;
// Wait Loop
	for(i=0;i<320;i++) {
		Application->ProcessMessages();
		if(FlashLoad->AbortLoad)
			return;
		if(GetBLStatus()) {
			return;
			}
		frmSkyLoad2->SetProgressBar((double)i/320,clYellow);
		if(FlashLoad->ErrorCodeString!="")  // Error??
			return;
		}
	frmSkyLoad2->mprintf("- Failed - Check Serial Connection - Repower!");
	FlashLoad->ErrorCodeString.printf("Boot Loader Detect Failed");
}
///////////////////////////////////////////////////////////////////////////////
void PrintBootStatus(void) {
	if(FlashLoad->BLRunning)
		frmSkyLoad2->mprintf("Boot Loader Rev %.3f Running in Target",(0.001*FlashLoad->Target_BL_Version));
	else {
		frmSkyLoad2->mprintf("Application Running in Target");
		if(FlashLoad->InverterRun)
			frmSkyLoad2->mprintf(" - Inverter Running");
		else
			frmSkyLoad2->mprintf(" - Inverter Stopped");
		}
}

///////////////////////////////////////////////////////////////////////////////
// Try and Shutdown Inverter, then jump to Boot Loader
// Boot Shutdown Defines
#define bsdBADPARAM 	0xff
#define bsdWAITING		0
#define bsdEVENT_LOG	1
#define bsdLOGGED		2
#define bsdSHUTDOWN		3

void ShutdownInverter(void) {
int i,BootLock;
	FlashLoad->ErrorRoutine="ShutDownInverter"; // For Error Decode
	frmSkyLoad2->mprintf("Shutting Down Inverter..");
// The ccBOOT_RESET command is sent by PCM Flash after receiving
// ‘BootLock’ status = 2 from the ccBOOT_PCM_SHUTDOWN command.
// Upon receipt of this command the Application code jumps to the Boot Loader
// at location 0x0044.
	for(i=0;i<40;i++) { // Try 40 times
		frmSkyLoad2->SetProgressBar((double)i/320,clFuchsia);
		if(SendCommandWait(ccBOOT_PCM_SHUTDOWN,0xABCD,0x5432)) {
			frmSkyLoad2->mprintf("-"); // Activity Indication - dash means we are talking
			BootLock=SIPGetInt(9);
			switch(BootLock) {
				case bsdBADPARAM:
					frmSkyLoad2->mprintf("BL Shutdown: Bad Param");
					break;
				case bsdWAITING:
					frmSkyLoad2->mprintf("BL Shutdown: Waiting");
					break;
				case bsdEVENT_LOG:
					frmSkyLoad2->mprintf("BL Shutdown: Writing Event");
					break;
				case bsdLOGGED:
					frmSkyLoad2->mprintf("BL Shutdown: Event Logged");
					break;
				case bsdSHUTDOWN:
					frmSkyLoad2->mprintf("BL Shutdown: Ready");
					return;
				default:
					frmSkyLoad2->mprintf("BL Shutdown: Unknown Bootlock Code: %u",BootLock);
					break;
				} // end switch
			}
		Sleep(50);
		} // for i
	FlashLoad->ErrorCodeString.printf("Shut Down Inverter Failed! Bootlock=%u",BootLock);
}

///////////////////////////////////////////////////////////////////////////////
// Try and Shutdown Inverter, then jump to Boot Loader
void StartTargetLoader(void) {
int i,Response;
	frmSkyLoad2->mprintf("Starting Boot Loader..");
// -- Then Jump to Boot Loader
// The ccBOOT_RESET command is sent by PCM Flash after receiving
// ‘BootLock’ status = 2 from the ccBOOT_PCM_SHUTDOWN command.
// Upon receipt of this command the Application code jumps to the Boot Loader
// at location 0x0044.
#define brBADPARAM 1
#define brRUNNING	2
#define brBOOTLOCK  3
#define brBOOTLOADER	4
	for(i=0;i<10;i++) { // 10 retries
	frmSkyLoad2->SetProgressBar((double)i/10,clFuchsia);
		if(SendCommandWait(ccBOOT_RESET,0xABCD,0x5432)) {
			Response=SIPGetInt(9);
			if(Response==brBADPARAM) {
				FlashLoad->ErrorCodeString.printf("Bad Param to Boot Reset!");}
			if(Response==brRUNNING) {
				FlashLoad->ErrorCodeString.printf("Inverter Still Running in Boot Reset");}
			if(Response==brBOOTLOCK) {
				FlashLoad->ErrorCodeString.printf("Bootlock has not changed to Ready");}
			if(Response==brBOOTLOADER) {
				frmSkyLoad2->mprintf("Now Running Boot Loader");
				return;
				}
			}
		Sleep(50);
		} // for i
	FlashLoad->ErrorCodeString.printf("Starting Boot Loader Failed!");

}

