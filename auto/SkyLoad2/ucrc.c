#include "ucrc.h"

ushort    reflect(unsigned short aval, int b) 
{   
    int i ;
    unsigned short t= aval ;

    aval= 0 ;
    for (i= b; (i --); ) {
        if (t & 1) { aval|= (1 << i) ; }
        t >>= 1 ;
    }
    return aval ;
}

void	crcbyte(unsigned short * acrc, uchar aval) 
{
	int i ;

	* acrc ^= ( 0xff00 & ( reflect(aval, 8) << 8 ) ) ;
	for (i= 8; (i --); ) { if ( *acrc & 0x8000 ) { *acrc= (*acrc << 1) ^ 0x8005 ; } else *acrc <<= 1 ; }
}

#ifdef	DBUF
ushort    crc(dbuf * abuf) 
{
    unsigned short  crc= 0 ;
	dbuf dptr ;

	DBUF_DUP(dptr, (*abuf)) ;

	for ( ; DBUF_HASDATA(dptr) ; DBUF_STEP(dptr) ) { crcbyte(& crc, DBUF_CUR(dptr)); }
    return reflect(crc, 16) ;
}
#endif

