#include "sip_frame.h"
#include "ucrc.h"

	extern int	_seq ;

#define	SEQ_MASK	0x3f

#ifdef  WIN32
#   define  FLSHOUT
#else
#   define  FLSHOUT fflush(stdout) ;
#endif

		static int	_pgcycle = 0 ;
		static char	_pgstr[]= "/-\\|" ;

void	sip_retry::start()
{
	m_message.clear() ;
}

void	sip_retry::add_header( int acmd, int adev, int aseq, long ser)
{
	start() ;
	add_char( ser ) ;
	add_char( ser >> 8 ) ;
	add_char( ser >> 16 ) ;
	add_char( adev ) ;
	add_char( aseq & SEQ_MASK ) ;
	add_char( acmd ) ;
	add_char( acmd >> 8 ) ;
	add_char( 0) ;
	add_char( 0) ;
}

void	sip_retry::add_data(const dbuffer & abuf )
{
	unsigned char c ;
	dbuf_tscan<unsigned char>	scan(abuf) ;

	for ( ; ( scan.hasdata() ) ; ++ scan ) {
		c= * scan ;
		m_message.addc( c) ;
	}
}

void	sip_retry::add_char( unsigned char achar )
{
	m_message.addc( achar ) ;
}

void	sip_retry::add_word( unsigned short aval )
{
	m_message.addc( aval & 0xff ) ;
	m_message.addc( aval >> 8 ) ;
}

void	sip_retry::cycle()
{
	int ival ;
	unsigned char * p= (unsigned char *) m_message.getbuf() ;
	p += 4 ;
	ival= * p ;
	*p= ( ival + 1) & SEQ_MASK ;
	_seq ++ ;

	if ( m_progress ) { 
		::printf("%c\010", _pgstr[_pgcycle ++] ) ;
		FLSHOUT ;
		_pgcycle &= 0x3 ;
	}
}

#define PASSWD  1234
#define PASSMASH    0x2dd2


const dbuffer	sip_retry::getbuf(void)
{
	dbuf_tscan<unsigned char>	scan( m_message) ;

	unsigned char	c ;
	unsigned short		icrc = 0 ;

	if ( _gseclevel ) {
		int iseq, v1, v2, vk ;

		scan.setoffset( 4) ;
		iseq= * scan ;

		v1= ((~ iseq) << 8) | iseq ;
		v2= ((~ _gseclevel) << 8) | _gseclevel ;
		vk= ( ( _gsec_chala ^ PASSMASH ) - _gsec_chalb + v1 ) * v2 ;

		m_message.poke( 7, vk) ;
		m_message.poke( 8, vk >> 8) ;
	}

	scan.reset() ;
	while ( scan.hasdata() ) {
		c= * scan, ++ scan ;
		crcbyte( &icrc, c ) ;
	}
	icrc= reflect( icrc, 16) ;

	m_build.clear() ;
	m_build.addc( COM_DTE ) ;
	m_build.addc( 1) ;

	scan.reset() ;
	while ( scan.hasdata() ) {
		c= * scan, ++ scan ;
		m_build.addc( c) ;
		if ( COM_DTE == c ) m_build.addc( c) ;
	}

	c= 0xff & icrc ;
		m_build.addc( c) ;
		if ( COM_DTE == c ) m_build.addc( c) ;
	c= 0xff & ( icrc >> 8 );
		m_build.addc( c) ;
		if ( COM_DTE == c ) m_build.addc( c) ;

	m_build.addc( COM_DTE) ;
	m_build.addc( 3) ;

	return m_build ;
}

void	sip_retry::params( int acmd, int adev, int aseq, long ser, unsigned int aval, ... )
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


int		sip_retry::_gseclevel= 0 ;
int		sip_retry::_gsec_chala= 0, sip_retry::_gsec_chalb= 0 ;
