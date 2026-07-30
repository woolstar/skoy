#include "sip_const.h"
#include "sip_frame.h"

#include	<vcl.h>
#include	"SerialPort.h"
#include	"SkyLoad.h"

#include "ucomm.h"
#include "udata.h"

	extern sip_message	result ;
	extern CSerialPort * SerialPort ;

	extern sip_frame	sipfrm ;
	extern sip_message	result ;

	int _cusleep= 250 ;
	int	_seq = 1 ;

	static char tohx[]= "0123456789abcdef" ;

///

	static void		comminit()
	{
		SerialPort-> ClearWriteBuffer();
		SerialPort-> ClearReadBuffer();
		SerialPort-> Flush();

		sipfrm.init() ;
	}

	const char *	tohex(const dbuffer & abuf)
	{
		static char	buff[1024] ;
		dbyte_scan scan(abuf) ;
		char * p;
		int istep, ival ;

		for (istep= ( sizeof(buff) / 2 ) - 1, p= buff; ( istep && scan.hasdata()) ; istep -- )
		{
			ival= *( scan ++) ;
			*(p ++)= tohx[ival >> 4] ;
			*(p ++)= tohx[ival & 0xf ] ;
		}

		*p= 0 ;
		return buff ;
	}

	static bool		send(const dbuffer & abuf)
	{
		const char * p= (char *) abuf.getbuf() ;
//		frmSkyLoad2->mprintf("  >out %d, [%s]", abuf.getsize(), tohex(abuf)) ;

		SerialPort-> Write(abuf.getbuf(), abuf.getsize()) ;
	}

	static bool		recv(int atime)
	{
		int istep, j ;
		char msg[64] ;

		for ( istep= atime ; ( istep -- ) ; )
		{
			Sleep( 1) ;
			while ( ( j= SerialPort-> BytesWaiting() ) > 0 ) {
				if ( j > sizeof(msg)) j= sizeof(msg) ;
				SerialPort-> Read(msg, j) ;
//				frmSkyLoad2->mprintf("  <rd %d, [%s]", j, tohex(dbuffer( msg, j))) ;
				sipfrm.data(dbuffer( msg, j)) ;
				if ( result.getcmd()) {
 //               	frmSkyLoad2->mprintf("  <<cmd %04x framed.", result.getcmd()) ;
					return true ;
				}
			}
		}

		return false ;
	}


///

bool	do_msg( const dbuffer &amsg, int atime, int atry, bool aseqck )
{
	int i, iseq, icmd, icmd2 ;

	_seq &= 0x3f ;

	{
		dbuf_tscan<unsigned char> scan( amsg) ;
		scan += 6 ;
		iseq= * scan, ++ scan ;
		icmd= * scan, ++ scan, icmd |= (* scan << 8), ++ scan ;
	}

	icmd2= icmd ;
	if ( 0xb14 == icmd ) icmd2= 0xb12 ;  // 2.0 bug hack

	for (i= atry; ( i ) ; i -- ) {
		comminit() ;

		send( amsg) ;
		if ( recv( atime))
		{
			if ( aseqck && ( result.getresult() != 0x80 ) )
				continue ;
			if ( (result.getcmd() != icmd )  && ( result.getcmd() != icmd2 ))
				continue ;

			return true ;
		}

		Sleep( _cusleep) ;
	}

	return false ;
}

bool	do_msg( const sip_build & abld, int atime, int atry, bool aseqck )
{
	return do_msg( abld.getbuf(), atime, atry, aseqck) ;
}

bool	do_msg( sip_retry & abld, int atime, int atry, bool aseqck )
{
	int	i ;

	for (i= atry ; ( i ) ; i -- ) {
		if ( do_msg( abld.getbuf(), atime, 1, aseqck ) )
			return true ;
		abld.cycle() ;
	}

	return false ;
}

