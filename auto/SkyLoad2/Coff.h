// Coff.h
void OpenCOFF(char* FName);
void  Load_Init(void);
extern unsigned int Image_Size,Image_Pages;
extern unsigned int Image_StartAddr;
extern unsigned int *SectSize,*SectLocation,*SectAddress;
extern char *SectName;
extern unsigned int Num_Sections;
// Coff File Internal Structures & Memory Constant #defines
// force Byte Alignment
#pragma pack(push,1)
struct t_CoffHeader {
unsigned short version;
unsigned short sections;
unsigned long stamp;
unsigned long symptr;
unsigned long symbols;
unsigned short optbytes;
unsigned short flags;
unsigned short magic;
};
#define COFF_HEADER_LENGTH 22

struct t_CoffSectHeader {
char name[8];
long phyaddr;
long virtaddr;
long sectsize;
long rawdataptr;
long relocationptr;
long linnumptr;
unsigned short relocationents;
unsigned short linnums;
unsigned short flags;
char resv;
char page;
};
#define COFF_SECTION_HEADER_LENGTH 40


struct t_CoffSymbolEntry {
char Name[8];
unsigned long Value;
unsigned short SectionNum;
unsigned short Reserved;
unsigned char StorageClass;
unsigned char AuxEntries;
};
#define COFF_SYMBOL_ENTRY_LENGTH 18
// Restore Alignment
#pragma pack(pop)

extern unsigned int File_SW_Rev;
extern unsigned int File_HW_Type;


