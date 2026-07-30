#include "sip_frame.h"
#include "crc.h"

void	sip_build::start()
{
	m_buffer.clear() ;
	m_buffer.addc( COM_DTE) ;

	if ( _isfast ) {
			m_buffer.addc(0xf0) ;
			m_buffer.addc( 0) ;
			m_buffer.addc( 0) ;
	}
		else m_buffer.addc( 1) ;
}

void	sip_build::crc()
{
	dbuf_tscan<unsigned char>	scan(m_buffer) ;
	unsigned char c ;
	scan.setoffset( 2) ;

	unsigned short	crc = 0 ;
	while ( scan.hasdata() )
	{
		c= * scan ;
		crcbyte(& crc, c) ;
		if ( COM_DTE == c ) { ++ scan ; }
		++ scan ;
	}

	crc= reflect(crc, 16) ;
	add_char( crc) ;
	add_char( crc >> 8) ;
}

void	sip_build::end()
{
	if ( _isfast ) {
		dbuf_tscan<unsigned char>	dchk( m_buffer) ;
		int ilen ;
		unsigned char uchk = 0 ;
		dchk += 4 ;
		ilen= dchk.getsize() ;
		if ( ilen ) {
			while ( dchk.hasdata() ) { uchk ^= * dchk ;   ++ dchk ; }
			m_buffer.poke( 1, 0xf0 | ( ilen >> 8) ) ;
			m_buffer.poke( 2, ( ilen & 0xff ) ) ;
			m_buffer.poke( 3, uchk ) ;
			m_buffer.addc( 0 ) ;
			m_buffer.addc( 0 ) ;
		}
	}
	else {
		m_buffer.addc( COM_DTE) ;
		m_buffer.addc( 3) ;
	}
}

#define PASSWD  1234
#define PASSMASH    0x2dd2

void	sip_build::add_header( int acmd, int adev, int aseq, long ser)
{
	start() ;
	add_char( ser ) ;
	add_char( ser >> 8 ) ;
	add_char( ser >> 16 ) ;
	add_char( adev ) ;
	add_char( aseq & 0x3f ) ;
	add_char( acmd ) ;
	add_char( acmd >> 8 ) ;

	if ( ! _gseclevel ) {
		add_char( 0) ;
		add_char( 0) ;
	}
	else {
		int	 v1, v2, vk ;

		aseq &= 0xff ;
		v1= ((~ aseq) << 8) | aseq ;
		v2= ((~ _gseclevel) << 8) | _gseclevel ;
		vk= ( ( _gsec_chala ^ PASSMASH ) - _gsec_chalb + v1 ) * v2 ;

		add_char( vk) ;
		add_char( vk >> 8) ;
	}
}

void	sip_build::add_data(const dbuffer & abuf )
{
	unsigned char c ;
	dbuf_tscan<unsigned char>	scan(abuf) ;

	for ( ; ( scan.hasdata() ) ; ++ scan ) {
		c= * scan ;
		m_buffer.addc( c) ;
		if (( COM_DTE == c ) && ! _isfast ) { m_buffer.addc( COM_DTE ) ; }
	}
}

void	sip_build::add_char( unsigned char achar )
{
	m_buffer.addc( achar ) ;
	if (( COM_DTE == achar ) && ! _isfast ) { m_buffer.addc( COM_DTE ) ; }
}

void	sip_build::add_word( unsigned short aval )
{
	add_char( aval & 0xff ) ;
	add_char( aval >> 8 ) ;
}

void	sip_build::params( int acmd, int adev, int aseq, long ser, unsigned int aval, ... )
{
	va_list vl ;
	int ival ;

	start() ;
	add_header( acmd, adev, aseq, ser ) ;
	add_word( aval) ;

	va_start(vl, aval) ;
	while ( MSGZ != ( ival= va_arg( vl, int ) ) ) { add_word( ival ) ; }
	va_end( vl) ;

	crc() ;
	end() ;
}

void	sip_build::fast(bool isf) { _isfast= isf ; }

bool	sip_build::_isfast = false ;

int		sip_build::_gseclevel= 0 ;
int		sip_build::_gsec_chala= 0, sip_build::_gsec_chalb= 0 ;


