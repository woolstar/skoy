///////////////////////////////////////////////////////////////////////////////
// FlashLoad.h
///////////////////////////////////////////////////////////////////////////////
#include <vcl.h>
#pragma hdrstop

#define FLASH_PAGE_SIZE_BYTES	512		// In Bytes - 256 for Plug, 512 or 1024 for SWWP
#define SEGMENT_SIZE 128 // In Bytes - max is 128, limited by remote boot loader rx buffer len
#define MAX_SEGMENT_SIZE 128
#define MAX_IMAGE_SIZE_BYTES	0x10000 // 64kB
#define IMAGE_START_ADDRESS 0x1000
// Max Image Size is 32K words, (0-0x8000), 64kBytes
// Max Pages is 64K/FLASH_PAGE_SIZE
#define MAX_FLASH_PAGES 128

#define beOK			 0
#define beBAD_IMAGE_CRC 100
#define beCLEAR_FAIL	101
#define beERASE_FAIL	102
#define bePAGE_CRC		103
#define bePROG_FAIL		104
#define beFLASH_ID_ERR	105
#define beFLASH_TEST_ERR 106
#define beBAD_PROG_CRC	107
#define beSTART_CRC_ERROR	108
#define beOK2			7963			// JDF Added 7963
#define beOK3			7665			// JDF Added 7665

enum FlashState {
	DISCONNECTED,
	BL_CONNECTED,
	DSP_CONNECTED,
	SENDING_IMAGE,
	DOWNLOAD_INIT,
	DOWNLOAD_END,
	WAITING_FOR_FLASH,
	REQUESTING_SHUTDOWN,
	READY_FOR_RESET
};

// Constants used to define hardware type
enum Hardware_Type {
	SKYSTREAM	= 1000,
	UNPROGRAMMED = 9999
};

class TFlashLoad
{
public:
///////////////////////////////////////////////////////////////////////////////
TFlashLoad(void); // Constructor
void Upload(char *FName, unsigned int SerialPortNumber);
void Abort(void);
///////////////////////////////////////////////////////////////////////////////
String ErrorCodeString; // Global Error Code
String ErrorRoutine; // Global Error Routine ID
String Progress; // Global Progress ID

TDateTime StartTime;
unsigned int Target_BL_Version;
unsigned int Target_HW_Type;
unsigned int Target_SW_Rev;
unsigned int Target_File_TS;
unsigned int Target_FileCRC;
unsigned int Target_AppPages;
unsigned int Target_AppCRC;
unsigned int Target_Image_CRC;
unsigned int BootStatus;
unsigned int AppStatus;
unsigned int BLCode;

unsigned int TargetPagesFlashed,TargetSegNum,TargetSegStatus;
unsigned short TargetPageCRC;

unsigned int NSegments;
unsigned int SegmentSize;
unsigned int FlashPageSize;
unsigned int SegsPerPage;


bool AppRunning;
bool BLRunning;
bool InverterRun;
bool AbortLoad;
bool RetryHappened;

private:
///////////////////////////////////////////////////////////////////////////////
void UploadCode(const unsigned short *Algo);
void UploadProgram(void);
void Init_Send_Segment(void);
void Send_Segment(unsigned int SegmentNum);
void Cleanup(void);
void SetProgress(String P);

unsigned int CoffSection; // Static Section Count
unsigned int SectionBytes; // Static Section Byte Count
bool PrintedSectionInfo;

unsigned int PagesFlashed;
unsigned int SegNumber;
unsigned short int  DSP_imageCRC;
unsigned int SegStatus; // Status: 0=param error, 1=seg loaded, 2=page saved
unsigned short PageCRCs[MAX_FLASH_PAGES]; // This is an array of CRCs for each page
unsigned int Flash_State;
unsigned int page_crcval;
unsigned int ImageCRCval;
unsigned int ImageLengthSent;
unsigned int current_page_seg;
unsigned int current_seg;
}; // end of class
bool GetBLStatus(void);
void GetBLStatusWait(bool FindBaud);
void PrintBootStatus(void);
void ShutdownInverter(void);
void StartTargetLoader(void);

