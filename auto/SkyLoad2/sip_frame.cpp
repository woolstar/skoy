#include "sip_frame.h"
#include "ucrc.h"

#include <stdio.h>

	extern int	_raw ;

void	sip_frame::data( const dbuffer & abuf )
{
	add( abuf) ;
	check() ;
}

void	sip_frame::check(void)
{
	int	state, esc ;
	dbuf_tscan<unsigned char>	scan( *this) ;

	if ( mx_special && ( scan.size_remaining() >= 3 )) {
		scan.setoffset( 1) ;
		if ( ( 0x7f & * scan ) == mx_special ) {
			if ( m_parent ) m_parent-> signal( 1) ; 
			pass( *this ) ;
			clear() ;

			mx_special= 0 ;
			return ;
		}
	}

	state = 0, esc= 0 ;
	while ( scan.hasdata() ) {
		if ( esc ) {
			switch ( * scan ) {
				case 0x01:
				case 0x02:
					 state= 1 ;
					 break ;
				case 0x03:
					pass( *this ) ;
					++ scan ;
					
						// recycle any remaining data
					if ( scan.hasdata() ) {
						dbuffer xtra( scan.remaining() ) ;
						clear() ;
						add( xtra ) ;
					}
					else
						clear() ;

					return ;
			}
			esc= 0 ;
		}
		else {
			if ( 0x10 == * scan ) { esc= 1 ; }
		}
		++ scan ;
	}
}

	////

void	sip_message::data( const dbuffer & abuf )
{
	int	state, esc ;
	dbuf_tscan<unsigned char>	scan(abuf) ;

	if ( mx_special && ( 3 == abuf.getsize())) {
		m_dev= * scan ;  ++ scan ;
		m_cmd= 0x7f & ( * scan ) ;
		m_result= 0x80 & ( * scan ) ;
		return ;
	}

	clear() ;
	for ( state= 0, esc= 0 ; ( scan.hasdata() ) ; ++ scan ) {
		if ( esc ) {
			switch ( * scan ) {
				case 0x01:
				case 0x02:
					state= m_type= * scan ;
					clear() ;
					break ;
				case 0x03:
					if ( ! confirm() ) { 
						if (_raw) {
							::printf("From raw: ") ;
							out_raw( abuf) ;
						}
					}
					return ;
				case 0x10:
					if ( state)  {
						addc( '\020') ;
						break ;
					}
						else continue ;
			}
			esc= 0 ;
			continue ;
		}

		if ( 0x10 == * scan ) { esc= 1 ;  continue ; }
		if ( state ) { addc( (char) *scan) ; }
	}
}

bool	sip_message::confirm()
{
	if ( getsize() < (9 + 2) ) {
		if ( _raw ) {
			::printf("Short packet:  ") ;
			out_raw( *this) ;
		}
			else { ::printf("~ ") ; }
		return false ;
	}

	dbuf_tscan<unsigned char>	scan( *this) ;
	unsigned short  crc= 0, crc_read ;

	while ( scan.size_remaining() > 2 ) {
		crcbyte(& crc, * scan ) ;
		++ scan ;
	}
	crc= reflect(crc, 16) ;

	crc_read= * scan ;
	++ scan ;
	crc_read |= ( *scan << 8 ) ;

	if ( crc != crc_read ) {
		unsigned short crcwk, crcv ;

		if ( _raw ) {
			::printf("Failed crc: %04x vs %04x [r] \n", crc, crc_read) ;  out_raw( *this) ;

			scan.reset() ;
			crcwk= 0 ;
			while ( scan.size_remaining() > 2 ) {
				unsigned char c= * scan ;
				crcbyte(&crcwk, c) ;
				crcv= reflect(crcwk, 16) ;
				printf(" . %02x: %04x\n", c, crcv) ;
				++ scan ;
			}

			::printf(".\n") ;
		}
			else { ::printf("x ") ; }

		return false ;
	}

	chomp() ;
	chomp() ;

	if ( m_parent ) m_parent-> signal( 1) ;

//	out_frame( m_message ) ;
	scan.reset() ;
	m_serno= * scan, ++ scan ;  m_serno |= ( * scan << 8 ), ++ scan ;  m_serno |= ( * scan << 16 ), ++ scan ;
	m_dev= * scan, ++ scan ;
	m_seq= 0x3f & *scan ;
	m_result= 0xc0 & *scan ;
	++ scan ;
	m_cmd= * scan, ++ scan ;
	m_cmd |= ( *scan << 8 ), ++ scan ;

	m_ack ++ ;

	return true ;
}

void	sip_message::out_raw(const dbuffer & abuf )
{
	dbuf_tscan<unsigned char>	scan(abuf) ;
	int len ;

	::printf(" (%d) ", scan.getsize() ) ;
	len= 16 ;
	while ( scan.hasdata() ) {
		::printf(" %02x,", * scan) ;
		++ scan ;
		if ( ! -- len ) { ::printf("\n") ;  len= 16 ; }
	}

	::printf("\n") ;
}

void	sip_message::out_frame( const dbuffer & abuf ) 
{
	dbuf_tscan<unsigned char>	scan(abuf) ;
	long vser ;
	int vcmd, vtyp, vsecu, vseq ;

	vser= * scan, ++ scan ;
	vser |= ( * scan << 8 ), ++ scan ;
	vser |= ( * scan << 16 ), ++ scan ;
	vtyp= * scan, ++ scan ;
	vseq= * scan, ++ scan ;
	vcmd= * scan, ++ scan ;
	vcmd |= (* scan << 8 ), ++ scan ;
	vsecu= * scan, ++ scan ;
	vsecu |= (* scan << 8 ), ++ scan ;

	::printf("FRM: %ld ser, %02x (%c) type,  %04x CMD, %c%c %2d seq, %04x security.\n",
		vser, vtyp, vtyp, vcmd,
		(vseq & 0x80) ? 'R' : ' ', ( vseq & 0x40 ) ? 'E' : ' ', ( vseq & 0x3f ),
		vsecu
		) ;
	if ( scan.hasdata() ) {
		::printf(" body:") ;
		out_raw( scan.remaining() ) ;
	}

}
