#ifndef _CORE_CRC
#	define _CORE_CRC	1

#ifdef __cplusplus
extern "C" {
#endif

typedef unsigned char uchar ;
typedef unsigned short	ushort ;

extern ushort	reflect(ushort, int)  ;
extern void		crcbyte(ushort *, uchar)  ;

#ifdef	DBUF

extern ushort    crc(dbuf * abuf)  ;
#endif

#ifdef __cplusplus
}
#endif

#endif
