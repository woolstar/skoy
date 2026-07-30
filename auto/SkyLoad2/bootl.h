
#define FLASH_PAGE_SIZE_BYTES   512     // In Bytes - 256 for Plug, 512 or 1024 for SWWP
#define SEGMENT_SIZE 128 // In Bytes - max is 128, limited by remote boot loader rx buffer len
#define MAX_SEGMENT_SIZE 128
#define MAX_IMAGE_SIZE_BYTES    0x10000 // 64kB
#define IMAGE_START_ADDRESS 0x1000

// Max Image Size is 32K words, (0-0x8000), 64kBytes
// Max Pages is 64K/FLASH_PAGE_SIZE
#define MAX_FLASH_PAGES 128

#define beOK             0
#define beBAD_IMAGE_CRC 100
#define beCLEAR_FAIL    101
#define beERASE_FAIL    102
#define bePAGE_CRC      103
#define bePROG_FAIL     104
#define beFLASH_ID_ERR  105
#define beFLASH_TEST_ERR 106
#define beBAD_PROG_CRC  107
#define beSTART_CRC_ERROR   108

#define bsdBADPARAM     0xff
#define bsdWAITING      0
#define bsdEVENT_LOG    1
#define bsdLOGGED       2
#define bsdSHUTDOWN     3

#define brBADPARAM 1
#define brRUNNING   2
#define brBOOTLOCK  3
#define brBOOTLOADER    4
