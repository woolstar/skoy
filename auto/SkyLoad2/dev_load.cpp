#include <time.h>
#include "dinv.h"

#define	LOG	0

#ifdef	LOG
#include <stdio.h>

	FILE	* flog = NULL ;

#endif

#define	BOOTLOAD	4

devload::devload(const coff * aobj, struct notif & anotif ) : _ignorestat(false),
										m_src( aobj), m_scan( aobj->getbuf() ), m_notif( anotif )
{
	const dbuffer	test( aobj->getbuf() ) ;
}

#if	(2==BOOTLOAD)
bool	devload::setup()
{
	int istep, ival ;
	dev_inverter::loader	dboot ;

	dev_basic::setretry( 2) ;
	for ( istep= 20 ; ( istep ) ; istep --) {
		ival= dboot.check( false, false ) ;
		if ( 0x1234 == ival )
			return true ;
		if ( 0x4321 == ival )
			break ;
		if ( ival )
			break ;
		ival= dboot.check( true, false ) ;
		if ( 0x1234 == ival ) 
			return true ;
		if ( ival )
			break ;
	}
	if ( ! istep )
		return false ;

	dev_basic::setretry( 40) ;

	if ( ! dboot.halt() && ! _ignorestat )
		return false ;
	if ( ! dboot.reset() )
		return false ;

	ival= dboot.check( true, false ) ;
	return ( 0x1234 == ival ) ;
}

bool	devload::send(int asegmentsize)
{
	int iseg, nseg, icrc ;
	int	pgsegs ;
	dev_inverter::loader	dboot ;

	c_image.init() ;

	m_pages= 0 ;
	m_imagecrc= 0 ;
	pgsegs= FLASH_PAGE_SIZE_BYTES / asegmentsize ;
	nseg= m_scan.getsize() / asegmentsize ;

	dboot.init() ;
	dev_basic::settimeout(3200) ;

	m_notif.mode( emBurning) ;
	m_notif.range( nseg ) ;
	iseg= 0 ;

	while ( m_scan.hasdata() )
	{
		const dbuffer	dbpage( m_scan.sub( FLASH_PAGE_SIZE_BYTES)) ;
		dbuf_tscan<unsigned char>	scan_page( dbpage) ;

		m_scan += FLASH_PAGE_SIZE_BYTES ;

			// clear the page crc at the beginning of each page
		if ( dev_basic::israw() ) { ::printf("----\n" ) ; }
		c_page.init() ; 

		icrc= -1 ;
		while ( scan_page.hasdata())
		{
			unsigned int isz= asegmentsize ;
			if ( isz > scan_page.size_remaining()) isz= scan_page.size_remaining() ;

			{
					// make a segment from the page buffer
				const dbuffer dbseg( scan_page.sub( isz ) ) ;
#if 1
				if ( ! dboot.writeseg( iseg, dbseg, icrc ) )
					return false ;
#else
				icrc= -1 ;
#endif
				c_page.add( dbseg) ;
				c_image.add( dbseg) ;
				iseg ++ ;
			}

			scan_page += isz ;
			m_notif.step() ;
		}

		if ( -1 != icrc ) {

				// check returned crc at each page boundary
			if ( c_page.value != icrc ) {
				::printf("page crc error ( %04x vs their %04x)\n",
					c_page.value, icrc) ;
				return false ;
			}

				// progress
			m_pages ++ ;
		}
		else {
			::printf("ended page %d without confirm crc.\n", m_pages) ;
			return false ;
		}
	}

	if ( ! m_pages ) {
		m_pages= m_src-> m_segct / pgsegs ;
	}

	return true ;
}
#endif

bool	devload::test()
{
	dev_inverter::loader	dboot ;
	dev_basic::temp_timeout	mytime( 6000) ;
	int icrc ;

	icrc= dboot.crc( m_pages) ;

	return ( c_image.value == icrc ) ;
}

#if (4==BOOTLOAD)
bool	devload::shutdown()
{
	int	istep, ival ;
	dev_inverter::loader	dboot ;

	{
		dev_basic::temp_retry	rtry(2) ;

		for ( istep= 20 ; ( istep ) ; istep -- )
		{
			ival= dboot.check( false, false ) ;
			if ( 0x12 == ival ) return true ;
			if ( 0x11 == ival ) break ;
			ival= dboot.check( true, false ) ;
			if ( 0x12 == ival ) return true ;
			if ( 0x11 == ival ) break ;
		}
	}

	if ( ! istep )
		return false ;

	if ( ! dboot.halt())
		return false ;

	dboot.reset( false) ;
	return true ;
}

bool	devload::setup()
{
	int istep, ival ;
	dev_inverter::loader	dboot ;

	{
		dev_basic::temp_retry	rtry(2) ;

		for ( istep= 20 ; ( istep ) ; istep --) {
			ival= dboot.check( false, false ) ;
			if ( 0x12 == ival ) return true ;
			if ( 0x11 == ival ) break ;
			ival= dboot.check( true, false ) ;
			if ( 0x12 == ival ) return true ;
			if ( 0x11 == ival ) break ;
		}
	}
	if ( ! istep )
		return false ;

	if ( ! dboot.halt() && ! _ignorestat )
		return false ;
	if ( ! dboot.reset() )
		return false ;

	ival= dboot.check( true, false ) ;
	return ( 0x10 == ( 0xf0 & ival )) ;
}

bool	devload::send(int asegmentsize)
{
	int ipgs, icrc, itry ;
	dev_inverter::loader	dboot ;

	c_image.init() ;
	m_pages= 0 ;
	ipgs= m_scan.getsize() / FLASH_PAGE_SIZE_BYTES ;

	dboot.init() ;
	_timeout= 2000 ;

	m_notif.mode( emBurning) ;
	m_notif.range( ipgs ) ;

	while ( m_scan.hasdata() )
	{
		const dbuffer	dbpage( m_scan.sub( FLASH_PAGE_SIZE_BYTES)) ;
		dbuf_tscan<unsigned char>	scan_page( dbpage) ;

		m_scan += FLASH_PAGE_SIZE_BYTES ;

			// clear the page crc at the beginning of each page
		if ( dev_basic::israw() ) { ::printf("----\n" ) ; }

		for ( itry= 3 ; ( itry ) ; itry -- ) {
			scan_page.reset() ;
			c_page.init() ; 

			while ( scan_page.hasdata())
			{
				unsigned int isz= asegmentsize ;
				if ( isz > scan_page.size_remaining()) isz= scan_page.size_remaining() ;

				{
						// make a segment from the page buffer
					const dbuffer dbseg( scan_page.sub( isz ) ) ;
					if ( ! dboot.writebuf( scan_page.get_offset() / 2, dbseg ))
						break ;

					c_page.add( dbseg) ;
					c_image.add( dbseg) ;
				}

				scan_page += isz ;
			}
			if ( scan_page.hasdata())
				continue ;

			icrc= dboot.crc_buffer() ;
			if ( icrc == c_page.value )
				break ;
			else if ( dev_basic::israw() )
				{ ::printf( "- fault buffer %04d vs %04d\n", icrc, c_page.value) ; }
		}
		if ( ! itry ) {
			m_notif.fail( efConfirm) ;
			return false ;
		}

		if ( ! dboot.page_record( m_pages, icrc ) )
		{
			m_notif.fail( efFlash) ;
			return false ;
		}

		m_notif.step() ;
		m_pages ++ ;
	}

	return true ;
}

#endif

#if	(2==BOOTLOAD)
#	define	PROG_MINTIME	35
#else
#	define	PROG_MINTIME	15
#endif

bool	devload::burn()
{
	dev_inverter::loader	dboot ;
	bool bret ;
	time_t t, t0 ;
	unsigned long tv ;

	t0= time(NULL) ;

	m_notif.mode( emProgramming) ;
	m_notif.range( 0) ;

	bret= dboot.prog( m_pages, c_image.value, m_src-> m_swvers ) ;

	return bret ;
}

