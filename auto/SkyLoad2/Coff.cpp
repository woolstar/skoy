///////////////////////////////////////////////////////////////////////////////
// Coff.cpp - Coff File Routines
// Version 1.0, (c) Intergrid, Rob Wills 2006
///////////////////////////////////////////////////////////////////////////////
#include <stdio.h>
#include "Coff.h"
#include "SIPComm.h"
#include "FlashLoad.h"
#include "SkyLoad.h"

FILE *CoffFile;

unsigned int File_SW_Rev;
unsigned int File_HW_Type;
unsigned int Image_Size,Raw_Image_Size;
unsigned int Image_Pages;
unsigned int Image_StartAddr;
unsigned int Num_Sections;
unsigned int *SectSize,*SectLocation,*SectAddress;
char *SectName;
extern TFlashLoad *FlashLoad;
String AppPath;

///////////////////////////////////////////////////////////////////////////////
// Open & Process the Coff File - check it is valid and get const info on device and version #s
void OpenCOFF(char* FName) {
	struct t_CoffHeader CoffHeader;
	struct t_CoffSectHeader sect_header;
	struct t_CoffSymbolEntry SymbolEntry;

	unsigned char Var[2];
	unsigned int Section;
	unsigned long j,SWVerAddr,AppCodeAddr,Loc;
	FlashLoad->ErrorRoutine="OpenCoff";

	int HeadSize=sizeof(CoffHeader);
	int SectHeadSize=sizeof(sect_header);
	int SymSize=sizeof(SymbolEntry);

// Open File
	CoffFile=fopen(FName,"rb"); // open for read, binary
	if (CoffFile==NULL) { // complain if an error happened
		FlashLoad->ErrorCodeString.printf("Couldn't open COFF file: %s",FName);
		return;
		}

// Read COFF Header
	// Make sure all requested bytes were read in
//	int NRead = fread(header_buff, COFF_HEADER_LENGTH,1,CoffFile);
	int NRead = fread((void*)&CoffHeader, COFF_HEADER_LENGTH,1,CoffFile);
	if (NRead != 1 ) {
		FlashLoad->ErrorCodeString.printf("Could not read COFF header");
		return;
		}

	// copy header buffer to structure
//		char* chp=(char*)(&CoffHeader);
//		for(unsigned int p=0;p<COFF_HEADER_LENGTH;p++)
//			chp[p]=header_buff[p];
        
    // get number of sections in file
		Num_Sections = CoffHeader.sections;

	// Make arrays large enough to handle number of sections plus another
	//     with blank data in between each section (i.e. Num_Sections*2-1).
		int Slots=(Num_Sections*2)-1;
		SectSize = new unsigned int[Slots];
        SectLocation = new unsigned int[Slots];
        SectAddress = new unsigned int[Slots];
		SectName = new char[Slots*20]; // allow for 20 char names

    // Check for 'magic number' to indicate file can be executed in TMS320C2x/C2xx/C5x systems
		if (CoffHeader.magic != 0x92) {
			FlashLoad->ErrorCodeString="Header Magic Number did not Match";
			return;
			}

//------------------------------------------------------------------------------
// Find Application and Version info Constants in source code
//------------------------------------------------------------------------------
// Init all results to zero for testing OK
	File_SW_Rev = 0;
	File_HW_Type = 0;
	SWVerAddr=0;
	AppCodeAddr=0;

	// Seek to location of symbol table in the file and search for Product Type and Version symbols
//	CoffFile.Seek(CoffHeader.symptr, CFile::begin );
	fseek(CoffFile,CoffHeader.symptr, SEEK_SET );
	for(j=0;j<CoffHeader.symbols;j++) {
	   fread((void*)(&SymbolEntry), COFF_SYMBOL_ENTRY_LENGTH,1,CoffFile);
//	   fread(sym_buff, COFF_SYMBOL_ENTRY_LENGTH,1,CoffFile);
	   //CoffFile.Read( sym_buff, COFF_SYMBOL_ENTRY_LENGTH);
//		char* shp=(char*)(&SymbolEntry); // kluge to get around __gc xxx
//		for(unsigned int p=0;p<COFF_SYMBOL_ENTRY_LENGTH;p++)
//			shp[p]=sym_buff[p];
// look for key symbol names
		if(strcmp(SymbolEntry.Name,"_bSWVer")==0) // special name for software version const loc.
			SWVerAddr=SymbolEntry.Value;
		if(strcmp(SymbolEntry.Name,"_bAppCd")==0) // special name for App Code const loc.
			AppCodeAddr=SymbolEntry.Value;
		}
	if((SWVerAddr==0)||(AppCodeAddr==0)) {
			FlashLoad->ErrorCodeString="Could not find consts (SWVer or bAppCd) in Source";
			return;
	}
//------------------------------------------------------------------------------
// read const section header
	fseek(CoffFile,50, SEEK_SET );

	for (Section = 0; Section < Num_Sections; Section++) {
	   fread((void*)&sect_header, COFF_SECTION_HEADER_LENGTH,1,CoffFile);
//	   fread(sect_buff, COFF_SECTION_HEADER_LENGTH,1,CoffFile);
//		char* shp=(char*)(&sect_header); // kluge to get around __gc xxx
//		for(unsigned int p=0;p<COFF_SECTION_HEADER_LENGTH;p++)
//			shp[p]=sect_buff[p];

		if(strcmp(sect_header.name,".const") == 0) { //find const block
			break; // sect_header info applies to .const.
			} // if const
		} // for Sections..

//------------------------------------------------------------------------------
// Seek into .const section to find HWType
	if(SWVerAddr) {
		Loc=sect_header.rawdataptr + (AppCodeAddr-sect_header.phyaddr)*2; // phy addr + offset*2 (bytes)
		fseek(CoffFile,Loc, SEEK_SET );
		//CoffFile.Seek(Loc, CFile::begin );
		fread(Var, 2,1,CoffFile);
		//CoffFile.Read( Var, 2);
		File_HW_Type = (Var[1]<<8)+Var[0];
		}
// Seek into .const section to find SWVersion
	if(SWVerAddr) {
		Loc=sect_header.rawdataptr + (SWVerAddr-sect_header.phyaddr)*2; // phy addr + offset*2 (bytes)
		fseek(CoffFile,Loc, SEEK_SET );
		//CoffFile.Seek(Loc, CFile::begin );
		fread(Var, 2,1,CoffFile);
		//CoffFile.Read( Var, 2);
		File_SW_Rev = (Var[1]<<8)+Var[0];
		}
// Fail?
	if( (File_HW_Type == 0) || (File_SW_Rev==0) ) {
		frmSkyLoad2->mprintf("Error Reading .out File -No Version or App Info-");
		}
	else
		frmSkyLoad2->mprintf("COFF File Read OK - Hardware Type = %u, File Software Rev = %2u.%03u",
			File_HW_Type,File_SW_Rev/1000,File_SW_Rev%1000);
	return; // valid .out file
}
static unsigned int DestSection;
///////////////////////////////////////////////////////////////////////////////
void  Load_Init(void) {
// Read Section Headers, Read, Sort and Fill Segment Table
struct t_CoffSectHeader sect_header;
unsigned char sect_buff[COFF_SECTION_HEADER_LENGTH]; // 40
//unsigned long temp_long;
unsigned int page0_cnt;
unsigned int Remainder;
static unsigned int Section,j,tempint;
char * TempString;
	FlashLoad->ErrorRoutine="Load_Init";
    TempString=new char[21];
// Calculate number of pages and sections
    Image_Size = 0;
    //temp_long = 0;
    // read each section header
	fseek(CoffFile,50, SEEK_SET );
	//CoffFile.Seek(50, CFile::begin ); // set to start of section headers
	page0_cnt=0;            
    for (Section = 0; Section < Num_Sections; Section++) {        
		fread(sect_buff, COFF_SECTION_HEADER_LENGTH,1,CoffFile);
		//CoffFile.Read( sect_buff, COFF_SECTION_HEADER_LENGTH);
		char* shp=(char*)(&sect_header); // copy pointer
		for(unsigned int p=0;p<COFF_SECTION_HEADER_LENGTH;p++)
			shp[p]=sect_buff[p];
// Check for a section that spans 0x1000 (not allowed)
		if( (sect_header.page == 0)  // page zero is program space
			&& (sect_header.virtaddr<0x1000)  // and start address is greater than 0x1000
			&& ((sect_header.virtaddr+sect_header.sectsize)>=0x1000) ) {
				FlashLoad->ErrorCodeString.printf("Coff File Section %u spans 0x1000:",Section);
				frmSkyLoad2->mprintf("Start Address=0x%04x, Len=0x%04x, End=0x%04x",
					sect_header.virtaddr,sect_header.sectsize,sect_header.virtaddr+sect_header.sectsize);
			}
// add up all data from page 0 to program in flash
		if( (sect_header.page == 0)  // page zero is program space
			&& (sect_header.virtaddr>=0x1000) ) { // and start address is greater than 0x1000
            if (sect_header.sectsize != 0) { //skip the section if size is 0
                SectSize[page0_cnt] = sect_header.sectsize * 2;  // multiply by 2 to get size in bytes
                SectAddress[page0_cnt] = sect_header.virtaddr;
                // Get location of each section in the file
                SectLocation[page0_cnt] = sect_header.rawdataptr;
				strcpy(&SectName[page0_cnt*20],sect_header.name);
                page0_cnt++;
            }
        } 
    }
    Num_Sections = page0_cnt;

    //Sort - put sections in correct order by starting address
    for (Section = 0; Section < Num_Sections; Section++) {
        for (DestSection = Section; DestSection < Num_Sections; DestSection++) {                                            
            if (SectAddress[DestSection] < SectAddress[Section]) {                                                    

                tempint = SectAddress[Section];
                SectAddress[Section] = SectAddress[DestSection];
                SectAddress[DestSection] = tempint;
                
                tempint = SectSize[Section];
                SectSize[Section] = SectSize[DestSection];
                SectSize[DestSection] = tempint;

                tempint = SectLocation[Section];
                SectLocation[Section] = SectLocation[DestSection];
                SectLocation[DestSection] = tempint;
 
				strcpy(TempString,&SectName[Section*20]);
				strcpy(&SectName[Section*20],&SectName[DestSection*20]);
				strcpy(&SectName[DestSection*20],TempString);
			}
        }
    }
delete TempString; // clean up after ourselves

// fill in any unused memory sections with FF
    for (Section = 1; Section < (Num_Sections); Section++) {
		unsigned int PrevSect=Section-1;
        // check for unused memory locations; SectSize is bytes, SectAddress is words
        if ((SectAddress[PrevSect] + ((SectSize[PrevSect])/2)) < (SectAddress[Section]-1)) {
            //create a new memory section to hold the unused memory
            for (DestSection = Num_Sections; DestSection > Section; DestSection--) { // move sections above up one slot..               
                //printf("Moving Section %u to %u",DestSection,DestSection+1);
				SectAddress[DestSection] = SectAddress[DestSection-1];
                SectSize[DestSection] = SectSize[DestSection-1];
                SectLocation[DestSection] = SectLocation[DestSection-1];
				strcpy(&SectName[(DestSection)*20],&SectName[(DestSection-1)*20]);
            }
			Num_Sections++;
            DestSection=Section;
            //printf("Creating Section %u",DestSection+1);
			SectAddress[DestSection] = SectAddress[Section-1] + (SectSize[Section-1]/2);
			SectSize[DestSection] = ((SectAddress[DestSection+1] - (SectAddress[DestSection]))*2);
            SectLocation[DestSection] = 0; // set to zero because this section does not exist in the coff file
			strcpy(&SectName[DestSection*20],"FILL");
        }
    }

// If Image Size is less than integral FLASH page size, add a section at the end to fill up
// Round up to a full last page. Note this is simpler overall than
// Keeping track of the image size, as the filled image CRC can be calc. on whole pages
// The downside is that a few more segments have to be transmitted, but they are mainly fill

	Raw_Image_Size = ((SectAddress[Num_Sections-1]-SectAddress[0])*2) + SectSize[Num_Sections-1];
	Image_Pages= Raw_Image_Size/FLASH_PAGE_SIZE_BYTES; // Round Down
	Remainder=Raw_Image_Size-(Image_Pages*FLASH_PAGE_SIZE_BYTES);
	if(Remainder>0) {
        DestSection=Num_Sections;
		Num_Sections++;
		SectAddress[DestSection] = SectAddress[Section-1] + (SectSize[Section-1]/2);
		SectSize[DestSection] = FLASH_PAGE_SIZE_BYTES-Remainder;
        SectLocation[DestSection] = 0; // set to zero because this section does not exist in the coff file
		strcpy(&SectName[DestSection*20],"FILL");
		Image_Pages++;
		}
	Image_Size=Image_Pages*FLASH_PAGE_SIZE_BYTES;

// Show Info
#if 0 // set to 1 for debug
 	frmSkyLoad2->mprintf("Sect  Addr(w)  Size(b)  Location  Name");
	for (Section = 0; Section < Num_Sections; Section++) {
		frmSkyLoad2->mprintf("%2u    0x%04x   0x%04x   0x%04x   %s",
			Section+1,SectAddress[Section],SectSize[Section], SectLocation[Section], SectName+(Section*20) );
		}
#endif
// Get Parameters for Load
	Image_StartAddr=SectAddress[0];
	frmSkyLoad2->mprintf("Image Start=0x%04x, Length=0x%04x(%u) / 0x7000(28672)words",
		Image_StartAddr,Raw_Image_Size/2,Raw_Image_Size/2);
	FlashLoad->SegmentSize=SEGMENT_SIZE; // Bytes - This can be overloaded if necessary
	FlashLoad->FlashPageSize=FLASH_PAGE_SIZE_BYTES; // Bytes - This can be overloaded if necessary
	FlashLoad->SegsPerPage=FLASH_PAGE_SIZE_BYTES/FlashLoad->SegmentSize;
	FlashLoad->NSegments=Image_Pages*FlashLoad->SegsPerPage; // Segments to send

	frmSkyLoad2->mprintf("Upload Length=0x%04x(%u)words, SegSize=%ub PageSize=%ub",
		Image_Size/2,Image_Size/2,FlashLoad->SegmentSize,FLASH_PAGE_SIZE_BYTES);

	if((Image_Size/2) > 0x7000) {
		FlashLoad->ErrorCodeString.printf("Image Too Large - Max Size is 0x7000 Words");
		}

 }

