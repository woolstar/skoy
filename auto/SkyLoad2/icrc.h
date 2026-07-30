
#ifndef	_CRC_DEF
#	define	_CRC_DEF	1

#include "udata.h"

class	crc
{
	public:
		crc() ;

		void	init() { value= 0 ; }
		void	add(unsigned char c) ;
		void	add(const dbuffer &) ;

		unsigned short	value ;
} ;

#endif

