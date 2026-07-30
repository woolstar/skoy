#include <stdlib.h>
#include <string.h>

#include 	"ucoff.h"
#include	"bootl.h"

// Coff File Internal Structures & Memory Constant #defines
// force Byte Alignment
#pragma pack(push,1)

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

coff *	coff_file::open(const char * afile)
{
	int iret ;
	t_Header	hdr ;

	FILE * fsrc= fopen(afile, "rb") ;
	if (NULL == fsrc)
		return NULL ;

	iret= fread( &hdr, COFF_HEADER_LENGTH, 1, fsrc) ;
	if ( 1 != iret ) {
		fclose( fsrc) ;
		return NULL ;
	}
	if ( 0x92 != hdr.magic ) {
		fclose( fsrc) ;
		return NULL ;
	}

	return new coff_file(fsrc, &hdr) ;
}

	////

coff_file::coff_file(FILE * asrc, t_Header * aheader) : _fptr( asrc ), m_sectors(NULL)
{
	int i, n ;
	m_count= aheader-> sections ;

	n= m_count * 2 + 1;
	m_sectors= (sector *) malloc(n * sizeof(sector)) ;

	t_CoffSymbolEntry sym ;
	long addr_swver = 0, addr_appver = 0 ;

	fseek( asrc, aheader->symptr, SEEK_SET ) ;
	for(  i=aheader->symbols; i -- ; )
	{
		if( ! fread( &sym, COFF_SYMBOL_ENTRY_LENGTH, 1, _fptr ) ) break ;

		if(  !strcmp( sym.Name, "_bSWVer" ) ) { addr_swver = sym.Value ; }
		if ( ! strcmp( sym.Name, "_bAppCd" ) ) { addr_appver = sym.Value ; }
	}

	load_sectors() ;

	sector * sear ;
	for ( i= m_count, sear= m_sectors ; ( i && strcmp( sear->name, ".const" ) ) ; i --, sear ++ ) {}
	if ( i ) {
		long fpos ;
		unsigned short	aval= 0 ;

		if( addr_appver ) {
			fpos = sear-> loc + ( addr_appver - m_staticloc ) * 2 ;
			fseek( _fptr, fpos, SEEK_SET ) ;
			fread( &aval, sizeof(aval), 1, _fptr ) ;
			m_hwvers= aval ;
		}

		if( addr_swver ) {
			fpos = sear-> loc + ( addr_swver - m_staticloc ) * 2 ;
			fseek( _fptr, fpos, SEEK_SET ) ;
			fread( &aval, sizeof(aval), 1, _fptr ) ;
			m_swvers = aval ;
		}
	}

}

coff_file:: ~ coff_file()
{
	if ( m_sectors) {
		free( m_sectors) ;
	}
}

void	coff_file::load_sectors()
{
	int i, j, ict, iret ;
	long wdmax, wdbase ;
	unsigned char * ptr ;
	sector * spa ;
	t_CoffSectHeader shdr ;

	fseek( _fptr, 50, SEEK_SET) ;

	wdmax= 0, wdbase= 0xffff ;

	for ( i= m_count, ict= 0, spa= m_sectors; ( i -- ) ;  ) {
		iret= fread( &shdr, COFF_SECTION_HEADER_LENGTH, 1, _fptr) ;
		if ( 1 != iret )
			break ;

		if ( ( 0 == shdr.page ) && ( shdr.virtaddr >= 0x1000 ) && shdr.sectsize ) {
			strcpy(spa-> name, shdr.name) ;
			spa-> size= shdr.sectsize * 2 ;
			spa-> addr= shdr.virtaddr ;
			spa-> loc= shdr.rawdataptr ;

			j= shdr.virtaddr ;
			if ( j < wdbase ) wdbase= j ;
			j= shdr.virtaddr + shdr.sectsize ;
			if ( j > wdmax ) wdmax= j ;

			spa ++, ict ++ ;
		}

		if ( ! strcmp( shdr.name, ".const") )
			{ m_staticloc= shdr.phyaddr ; }
	}

	m_count= ict ;
	j= 2 * ( wdmax - wdbase ) ;
	m_imagepg= j / FLASH_PAGE_SIZE_BYTES ;  if ( j % FLASH_PAGE_SIZE_BYTES ) m_imagepg ++ ;
	m_imagesize= m_imagepg * FLASH_PAGE_SIZE_BYTES ;

	m_base= wdbase ;
	m_block= (unsigned char *) malloc( m_imagesize) ;
	memset( m_block, 0xff, m_imagesize) ;

	for ( i= m_count, spa= m_sectors ; ( i -- ) ; spa ++ )
	{
		fseek( _fptr, spa-> loc, SEEK_SET ) ;
		ptr= m_block + 2 * ( spa->addr - m_base ) ;
		fread( ptr, sizeof( char), spa->size, _fptr ) ;
	}
}

	////

coff *	coff_def::create( coff_def::t_Header &ahdr, const dbuffer & adata )
{
	coff_def * rec= new coff_def( adata) ;

	rec-> m_segct= ahdr.n_segs,
		rec-> m_hwvers= ahdr.ver_hw,
		rec-> m_swvers= ahdr.ver_sw ;

	return rec ;
}
