#include <time.h>
#include "dinv.h"
#include "ucomm.h"
#include "estring.h"

static	sip_retry	msg ;

	extern int	_seq ;
	extern sip_message	result ;


bool	dev_inverter::status::getmode(int &amond)
{
	return false ;
}

bool	dev_inverter::status::getstatus(void)
{
	msg.message_short( SIPCMD_STAT, _dev, _seq ++, _target ) ;
	if ( _sprogress )
		msg.setprogress() ;

	return do_msg( msg, _timeout, _retry);
}

bool    dev_inverter::datetime::getdatetime(void)
{
        msg.message_short( ccGET_DATE_TIME, _dev, _seq ++, _target ) ;

        return do_msg( msg, _timeout, _retry) ;
}

bool    dev_inverter::datetime::getdatetime(time_t & zval)
{
	msg.message_short( ccGET_DATE_TIME, _dev, _seq ++, _target ) ;
	if ( ! do_msg( msg, _timeout, _retry))
		return false ;

	{
		dbyte_scan	scan( result.getbody()) ;
		UNPK_L( zval) ;
	}
	return true ;
}

bool    dev_inverter::datetime::setdatetime(int ia, int ib)
{
        msg.params( ccSET_DATE_TIME, _dev, _seq ++, _target, ia, ib, MSGZ ) ;

        return do_msg( msg, _timeout, _retry) ;
}

bool    dev_inverter::event::geteventbuffer(int n)
{
        msg.params( ccGET_EVENT_LOG_RECORD_N, _dev, _seq ++, _target, n, MSGZ ) ;

	return do_msg( msg, _timeout, _retry) ;
}

bool    dev_inverter::event::geteventrange(int cnt, int s)
{
        msg.params( ccGET_N_EVENT_LOG_RECORDS, _dev, _seq ++, _target, cnt, s, MSGZ) ;

        return do_msg( msg, _timeout, _retry) ;
}

int	dev_inverter::mem::getsize( void)
{
	int ival ;
	msg.message_short( ccGET_MEMORY_ADDRESS_SIZE, SIP_DEVICE_TURBINE, _seq ++, _target ) ;

	if ( ! do_msg( msg, _timeout, _retry) )
		return -1 ;

	dbuf_tscan<unsigned char> scan( result.getbody() ) ;
	if ( scan.hasdata()) {
		UNPK_S( ival) ;
		return ival ;
	}

	return 0 ;
}

bool	dev_inverter::mem::cs_int(int aoffset, int asize)
{
	msg.params( ccGET_CS_INT,  SIP_DEVICE_TURBINE, _seq ++, _target, aoffset, asize, MSGZ ) ;

	return do_msg( msg, _timeout, _retry) ;
}

bool	dev_inverter::mem::start_trace()
{
	return false ;
}
bool	dev_inverter::mem::end_trace()
{
	return false ;
}

bool	dev_inverter::status::_sprogress= false ;

	////
	////

bool	dev_inverter::control::enable(int astate)
{
	if ( ( sip_retry::getlevel() < 2 ) &&  ! security( 2) )
		return false ;

	msg.params( ccMAIN_ON_OFF,  SIP_DEVICE_TURBINE, _seq ++, _target, astate, MSGZ ) ;
	return do_msg( msg, _timeout, _retry );
}

bool	dev_inverter::control::security(int alevel)
{
	int ia, ib ;

	msg.params( SIP_ACCESSLEVEL, SIP_DEVICE_TURBINE, _seq ++, _target, alevel, MSGZ ) ;
	if ( ! do_msg( msg, _timeout, _retry) )
		return false ;

	dbuf_tscan<unsigned char> scan( result.getbody() ) ;
	scan += 2 ;

	if ( scan.hasdata() ) {
		UNPK_S( ia) ;
		UNPK_S( ib) ;

		sip_retry::security( alevel, ia, ib) ;
		return true ;
	}

	sip_retry::security( 0, 0, 0) ;
	return false ;
}

bool	dev_inverter::control::set( dev_inverter::InverterField amode, unsigned short aval )
{
	sip_build	emsg ;
	int icmd ;

	switch ( amode ) {
		case ivPower : icmd= 0x4417 ;  break ;
		case ivRPM : icmd= 0x4418 ;  break ;
		case ivTSR : icmd= 0x4416 ;  break ;
		default:
			printf("invalid field.\n") ;
			return false ;
	}

	msg.params( icmd, 0xa, _seq, _target, aval, MSGZ ) ;
	return do_msg( msg, _timeout, _retry ) ;
}

bool	dev_inverter::control::clrkey(void)
{
	sip_build	emsg ;
	int istep, ival ;

	for ( istep= _retry ; ( istep -- ) ; ) {
		++ _seq ;
		_seq &= 0x3f ;
		ival= 2355 * _seq ;
		emsg.params( SIPSUP_RESET_SITEKEY,
									0xa, _seq, _target,
									ival, 0xdead, MSGZ
									) ;
		if ( do_msg( emsg, _timeout, 1 ) )
			return true ;
	}

	return false ;
}

	////

int	dev_inverter::sp::atosp(int acode)
{
	switch ( acode ) {
		case 'own':
		case 'owne':
		case'O':
			return sptOWNER ;
		case 'inst':  case 'I': return sptINSTALLER ;
		case 'tech':  case 'T': return sptTECH ;
		case 'grid':  case 'G': return sptGRID ;
		case 'cali':  case 'C': return sptCALIB ;
		case 'fact':  case 'F': return sptFACT ;
		case 'apow':  case 'P': return altPOWER ;
		case 'asca':  case 'S': return altSCALE ;
		case 'ashi':  case 'X': return altSHIFT ;
		case 'amax':  return altMAX_TSR ;
	}

	return -1  ;
}

int	dev_inverter::sp::atosp(const char * acode)
{
	int istep= 4 ;
	long lv= 0 ;

	while ( istep -- && * acode ) { lv= ( lv << 8 ) | * ( acode ++ ) ; }
	return atosp( lv) ;
}

int	dev_inverter::sp::gettable(int atbl, int * adest, int maxlen)
{
	int ict, ival ;

	msg.params( ccGET_SETPOINT_TABLE, SIP_DEVICE_TURBINE, _seq ++, _target, atbl, MSGZ ) ;
	if ( ! do_msg( msg, 3200, _retry ) )
		return -1 ;

	dbuf_tscan<unsigned char> scan( result.getbody() ) ;

	for ( ict= 0;  ( scan.hasdata() && maxlen ) ; ict ++, adest ++, maxlen -- )
		{ UNPK_S( ival) ; * adest= ival ; }

	return ict;
}

bool	dev_inverter::sp::settable(int atbl, int * alist, int alen)
{
	int * ifill ;

	msg.add_header( ccSET_SETPOINT_TABLE, SIP_DEVICE_TURBINE, _seq ++, _target ) ;
	msg.add_word( atbl) ;
	msg.add_word( alen ) ;
	for ( ifill= alist ; ( alen -- ) ; ifill ++ ) { msg.add_word( * ifill ) ; }
	msg.crc() ;
	msg.end() ;

	return do_msg( msg, _timeout, _retry ) ;
}

bool	dev_inverter::sp::setvalue(int atbl, int aindex, int aval)
{
	msg.params( ccSET_SETPOINT_VALUE, 
		SIP_DEVICE_TURBINE, _seq ++, _target,
		atbl, aindex, aval, MSGZ
		) ;

	return do_msg( msg, _timeout, _retry ) ;
}

bool	dev_inverter::sp::load(FILE * asrc)
{
	char	ixline[1024], ixword[32] ;
	const char * p ;
	int ia, ival, ict ;

	ict= 0 ;
	while ( fgets( ixline, sizeof(ixline), asrc ))
	{
		estring::skip_space(p= ixline) ;
		if ( ! * p || ( ';' == * p ) )
			continue ;

		estring::ncaptureword( ixword, p, sizeof( ixword), ',') ;
		ival= atosp( * ixword) ;
		if (( -1 == ival ) || ( ! * p ))
			continue ;

		msg.add_header( ccSET_SETPOINT_TABLE, SIP_DEVICE_TURBINE, _seq ++, _target ) ;
		msg.add_word( ival) ;

			// get number of elements in table
		estring::ncaptureword( ixword, p, sizeof( ixword), ',') ;
		ival= atoi( ixword) ;
		if ( ! ival )
			continue ;
		msg.add_word( ival) ;

		while ( ival -- ) {
			estring::ncaptureword( ixword, p, sizeof( ixword), ',') ;
			ia= atoi( ixword) ;
			msg.add_word( ia) ;
		}
		msg.crc() ;
		msg.end() ;

		if ( ! do_msg( msg))
			return false ;

		ict ++ ;
	}

	return ( ict > 0 ) ;
}

bool	dev_inverter::sp::loade(FILE * asrc)
{
	char	ixline[1024], ixword[32] ;
	const char * p ;
	int ia, ival, itbl, ioff, ict ;

	ict= 0 ;
	while ( fgets( ixline, sizeof(ixline), asrc ))
	{
		estring::skip_space(p= ixline) ;
		if ( ! * p || ( ';' == * p ) )
			continue ;

		estring::ncaptureword( ixword, p, sizeof( ixword), ',') ;
		itbl= atosp( * ixword) ;
		if (( -1 == itbl ) || ( ! * p ))
			continue ;
		::printf("%c: ", * ixword) ;

			// get number of elements in table
		estring::ncaptureword( ixword, p, sizeof( ixword), ',') ;
		ival= atoi( ixword) ;
		if ( ! ival )
			continue ;

		ioff = 0 ;
		while ( ival -- ) {
			estring::ncaptureword( ixword, p, sizeof( ixword), ',') ;
			ia= atoi( ixword) ;

			if ( ! setvalue( itbl, ioff ++, ia ))
				break ;

			::printf(".") ;
			Sleep(300) ;
		}
		::printf("\n") ;

		ict ++ ;
	}

	return ( ict > 0 ) ;
}

bool	dev_inverter::sp::setid(long atid)
{
	int hitn= atid >> 16 ;
	msg.params( ccSET_SERIAL_NUMBER, SIP_DEVICE_TURBINE, _seq ++, _target, atid, hitn, MSGZ) ;
	return do_msg( msg, _timeout, _retry ) ;
}

bool	dev_inverter::sp::defaults(void)
{
	msg.params( ccWRITE_DEFAULT_SETPOINTS,
		_dev, _seq ++, _target,
		0xa7dd, MSGZ
		) ;

	return do_msg( msg, _timeout, _retry ) ;
}

bool	dev_inverter::sp::crc(void)
{
	msg.message_short( ccCALC_SETPOINT_CRC, SIP_DEVICE_TURBINE, _seq ++, _target ) ;
	return do_msg( msg, _timeout, _retry ) ;
}

bool	dev_inverter::sp::write(void)
{
	msg.params( ccWRITE_SETPOINTS_TO_NVM,
		_dev, _seq ++, _target,
		0xa7df,  1, MSGZ
		) ;

	return do_msg( msg, _timeout, _retry ) ;
}

bool    dev_inverter::sp::getverandspcrcs(void)
{
        msg.message_short( ccGET_VERSION_AND_SP_CRCS, SIP_DEVICE_TURBINE, _seq ++, _target) ;

        return do_msg( msg, _timeout, _retry) ;
}
	////
	////	loader (boot loader)
	////

int		dev_inverter::loader::check(bool isbootloader, bool runapp)
{
	int acmd= ( runapp ) ? 0 : 0xbbbb ;

	if ( isbootloader ) {
		msg.params( ccBOOT_STATUS,
			0xbb, _seq ++, 0xffffbb,
			acmd, MSGZ
			) ;
	}
	else {
		msg.params( ccBOOT_STATUS,
			_dev, _seq ++, _target,
			acmd, MSGZ
			) ;
	}

	if ( ! do_msg( msg, _timeout, _retry ) )
		return 0 ;

	return status( ccBOOT_STATUS ) ;
}

bool	dev_inverter::loader::enter(void)
{
	return ( 0x1234 == check( false, false ) ) ;
}

bool	dev_inverter::loader::exit(void)
{
	return ( 0x4321 == check( true, true ) ) ;
}

bool	dev_inverter::loader::clear_app(void)
{
	msg.message_short( ccBOOT_CLEAR_RESTART, 0xbb, _seq ++, 0xffffbb ) ;
	return do_msg( msg, _timeout, _retry ) ;
}

bool	dev_inverter::loader::halt(void)
{
	int i, iret ;

	msg.params( ccBOOT_PCM_SHUTDOWN,
		_dev, _seq ++, _target,
		0xabcd, 0x5432, MSGZ
		) ;

	for (i = _retry ; ( i -- ) ; )
	{
		if ( ! do_msg( msg, _timeout, 1) )
			continue ;

		iret= status( ccBOOT_PCM_SHUTDOWN ) ;
		if ( bsdSHUTDOWN == iret )
			return true ;
	}

	Sleep( 3) ;

	return false ;
}

bool	dev_inverter::loader::reset(void)
{
	int i, iret ;

	msg.params( ccBOOT_RESET,
		_dev, _seq ++, _target,
		0xabcd, 0x5432, MSGZ ) ;

	for (i = _retry ; ( i -- ) ; )
	{
		if ( ! do_msg( msg, _timeout, 1) )
			continue ;

		iret= status( ccBOOT_RESET ) ;
		if ( brBOOTLOADER == iret )
			return true ;
	}

	return false ;
}

bool	dev_inverter::loader::reset(bool ack)
{
	int i, iret ;

	msg.params( ccBOOT_RESET, _dev, _seq ++, _target, 0xabcd, 0x5432, MSGZ ) ;

	for (i = _retry ; ( i -- ) ; )
	{
		if ( ! do_msg( msg, _timeout, ( ack ) ? 1 : 0) )
			continue ;

		if ( ! ack ) return true ;

		iret= status( ccBOOT_RESET ) ;
		if ( brBOOTLOADER == iret )
			return true ;
	}

	return false ;
}

bool	dev_inverter::loader::init(void)
{
	msg.message_short( ccBOOT_Init, 0xbb, _seq ++, 0xffffbb  ) ;

	return do_msg( msg, _timeout, _retry) ;
}

	////
	// BL 2 - version

bool	dev_inverter::loader::writeseg( int aseg, const dbuffer & abuf, int & zcrc )
{
	int icmd, iv, icrc, isz ;
	bool isblank = true ;
	dbuf_tscan<unsigned char> chk( abuf) ;

	isz= abuf.getsize() ;
	while ( chk.hasdata() && ( 0xff == * chk ) ) { ++ chk ; }
	isblank= ! chk.hasdata() ;

	if ( isblank ) {
		msg.params( icmd= ccBOOT_SAVE_FILLED_SEGMENT, 0xbb, _seq ++, 0xffffbb,
					1, aseg, isz, MSGZ
				) ;
	}
	else {
		msg.add_header( icmd= ccBOOT_SAVE_SEGMENT, 0xbb, _seq ++, 0xffffbb ) ;
		msg.add_word( 1) ;
		msg.add_word( aseg) ;
		msg.add_word( isz) ;
		msg.add_data( abuf) ;
		msg.crc() ;  msg.end() ; 
	}

	if ( ! do_msg( msg, _timeout, _retry ) )
		return false ;
	
	dbuf_tscan<unsigned char> scan( result.getbody() ) ;
	scan += 4 ;

	UNPK_S( iv) ;
	UNPK_S( icrc) ;
	zcrc= ( 2 == iv ) ? icrc : -1 ;

#define	LOG	0
#ifdef	LOG
	{
		extern FILE * flog ;
		if ( flog ) {
			fprintf( flog, "\tseg %d : %d = %04x ( %d / %d)\n",
				aseg, iv, icrc, result.getbody().getsize(), result.getseq()
				) ;
		}
	}
#endif

	return true ;
}

	////
	// BL 4 - version

bool	dev_inverter::loader::writebuf( int aoff, const dbuffer & abuf )
{
	int ioff, ilen ;

	msg.add_header( ccBOOT_SAVE_BUFFER, 0xbb, _seq ++, 0xffffbb ) ;
	msg.add_word( aoff) ;
	msg.add_word( abuf.getsize() / 2 ) ;
	msg.add_data( abuf) ;
	msg.crc() ;  msg.end() ; 

	if ( ! do_msg( msg, _timeout, _retry ) )
		return false ;

	dbuf_tscan<unsigned char> scan( result.getbody() ) ;
	UNPK_S( ioff) ;
	UNPK_S( ilen) ;

	return ( ioff == aoff ) && ( (ilen * 2) == abuf.getsize() ) ;
}

bool	dev_inverter::loader::fillbuf( int aoff, unsigned short apat, int alen )
{
	int ioff, ilen ;

	msg.params( ccBOOT_FILL_BUFFER, 0xbb, _seq ++, 0xffffbb,
				aoff, alen, apat, MSGZ
			) ;

	if ( ! do_msg( msg, _timeout, _retry ) )
		return false ;

	dbuf_tscan<unsigned char> scan( result.getbody() ) ;
	UNPK_S( ioff) ;
	UNPK_S( ilen) ;

	return ( ioff == aoff ) && ( ilen == alen ) ;
}

bool	dev_inverter::loader::readbuf( int aoff, int alen )
{
	msg.params( ccBOOT_READ_BUFFER, 0xbb, _seq ++, 0xffffbb,
				aoff, alen, MSGZ
			) ;

	return do_msg( msg, _timeout, _retry ) ;
}

bool	dev_inverter::loader::page_record( int apage, int acrc )
{
	int ipg, icrc, iack ;

	msg.params( ccBOOT_SAVE_PAGE, 0xbb, _seq ++, 0xffffbb,
				apage, acrc, MSGZ
			) ;

	if ( ! do_msg( msg, _timeout, _retry ) )
		return false ;

	dbuf_tscan<unsigned char> scan( result.getbody() ) ;
	UNPK_S( ipg) ;
	UNPK_S( icrc) ;
	UNPK_S( iack) ;

	return ( ipg == apage ) && ( icrc == acrc ) && ( 0 == iack ) ;
}

bool	dev_inverter::loader::page_read( int apage )
{
	msg.params( ccBOOT_READ_PAGE, 0xbb, _seq ++, 0xffffbb,
				apage, MSGZ
			) ;

	return do_msg( msg, _timeout, _retry) && ( apage == status( ccBOOT_READ_PAGE ) ) ;
}

	////

int	dev_inverter::loader::crc(int apages)
{
	msg.params( ccBOOT_GET_IMAGE_CRC, 0xbb, _seq ++, 0xffffbb,
				0, apages, MSGZ
			) ;

	if ( ! do_msg( msg, 3200, _retry ) )
		return -1 ;

	return status( ccBOOT_GET_IMAGE_CRC) ;
}

int	dev_inverter::loader::crc_part(int aoffset, int apages)
{
	msg.params( ccBOOT_GET_IMAGE_CRC, 0xbb, _seq ++, 0xffffbb,
				aoffset, apages, MSGZ
			) ;

	if ( ! do_msg( msg, 3200, _retry ) )
		return -1 ;

	return status( ccBOOT_GET_IMAGE_CRC) ;
}

int	dev_inverter::loader::crc_buffer()
{
	msg.message_short( ccBOOT_BUFFER_CRC, 0xbb, _seq ++, 0xffffbb ) ;

	if ( ! do_msg( msg, 3200, _retry ) )
		return -1 ;

	return status( ccBOOT_BUFFER_CRC) ;
}

bool	dev_inverter::loader::prog(int apages, unsigned int acrc, int avers)
{
	time_t  DL_time= (unsigned long) time(NULL) ;

	msg.params( ccBOOT_LOAD_PROGRAM, 0xbb, _seq ++, 0xffffbb,
				apages, acrc,
				1000, avers,
				DL_time, DL_time >> 16,
				MSGZ
			) ;

	return do_msg( msg, 100, 1) ;
}

	// protected

int	dev_inverter::loader::status( int acmd )
{
	int ival ;

	if ( acmd == result.getcmd() )
	{
		dbuf_tscan<unsigned char> scan( result.getbody() ) ;
		UNPK_S( ival) ;

		return ival ;
	}

	return -1 ;
}

	//

long	dev_inverter::_target = 0 ;
int     dev_inverter::_dev = SIP_DEVICE_TURBINE ;
