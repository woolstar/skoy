#ifndef	_DINV_H
#define		_DINV_H	1

#include	"ucoff.h"
#include	"icrc.h"
#include	"bootl.h"
#include	"sip_frame.h"
#include	"unotif.h"
#include	<time.h>

#ifdef WIN32
#pragma warning(disable:4800)
#endif

class	dev_basic
{
	public:
		static int	_raw, _timeout, _retry ;

        class   temp_retry
        {
            public:
                temp_retry( int aretry ) : m_old( _retry) { _retry= aretry ; } 
                ~ temp_retry() { _retry= m_old ; }
            protected:
                int m_old ;
        } ;
        class   temp_timeout
        {
            public:
                temp_timeout(int atimeout) : m_old( _timeout) { _timeout= atimeout; }
                ~ temp_timeout() { _timeout= m_old ; }

            protected:
                int m_old ;
        } ;

		bool	israw(void) const { return _raw ; }

} ;

class	dev_inverter : public dev_basic
{
	public:
		static void	target(long atid) { _target= atid ; }

		bool	isactive(void) const ;

			//

		class	status
		{
			public:
				bool	getmode(int &amode) ;
				bool	getstatus(void) ;

				static	bool	_sprogress ;
		} ;

                class   datetime
                {
                        public:
                                bool    getdatetime(void) ;
                                bool    getdatetime(time_t &) ;
                                bool    setdatetime(int ia, int ib) ;
                } ;

		class	event
		{
                        public:
                                bool    geteventbuffer(int n) ;
                                bool    geteventrange(int cnt, int s) ;
                } ;

		class	mem
		{
			public:
				int		getsize() ;
				bool	cs_int(int aoffset= 0, int asize= 1) ;
				bool	start_trace(void) ;
				bool	end_trace(void) ;
		} ;

		typedef enum {
			ivNone = 0,
			ivPower,
			ivRPM,
			ivTSR,
		} InverterField ;

		class	control
		{
			public:
				bool	enable(int astate) ;
				bool	security(int alevel) ;

				bool	set( InverterField, unsigned short aval ) ;

				bool	clrkey(void) ;
		} ;

			// setpoints
		class	sp
		{
			public:
				static int	atosp(int acode) ;
				static int	atosp(const char * astr) ;

				bool	defaults(void) ;
				bool	settid( int atni ) ;

				int		gettable(int atbl, int * adest, int maxlen) ;
				bool	settable(int atbl, int * alist, int len) ;
				bool	setvalue(int atbl, int aindex, int aval) ;
				bool	load(FILE * asrc) ;
				bool	loade(FILE * asrc) ;
				bool	setid(long atid) ;
				bool	crc(void) ;
				bool	write(void) ;

                                bool    getverandspcrcs(void) ;
		} ;

			// bootloader
		class	loader
		{
			public:
				int	check(bool isboot = true, bool runapp= false) ;
				bool	enter(void) ;
				bool	halt(void) ;

				bool	reset(void) ;
				bool	reset(bool ack) ;
				bool	init(void) ;
				bool	exit(void) ;

				bool	clear_app(void) ;

					// OLD 2x version
				bool	writeseg( int aseg, const dbuffer & abuf, int & zcrc ) ;
					// NEW 4x version
				bool	writebuf( int aoff, const dbuffer & abuf ) ;
				bool	fillbuf( int aoff, unsigned short apat, int alen ) ;
				bool	readbuf( int aoff, int alen ) ;
				bool	page_record( int apage, int acrc ) ;
				bool	page_read( int apage ) ;

				int		crc(int apages) ;
				int		crc_part(int aoffset, int apages ) ;
				int		crc_buffer() ;

				bool	prog(int apages, unsigned int crc, int avers) ;

			protected:
				int	status(int acmd) ;
		} ;

	protected:

		friend class status ;
		friend class mem ;
		friend class datetime ;
		friend class event ;
		friend class control ;
		friend class sp ;
		friend class loader ;

		static long		_target ;
		static int		_dev ;
} ;

class	devload : dev_basic
{
	public:
		devload(const coff * aobj, struct notif &) ;

		void	doignore(void) { _ignorestat= true ; }
		bool	shutdown() ;

		bool	setup() ;
		bool	send(int asegmentsize = 128) ;
		bool	test() ;
		bool	burn() ;

		int		getpages() const { return m_pages ; }
		int		getimagecrc() const { return c_image.value ; }

	protected:
		bool	_ignorestat ;

		const coff	* const m_src ;
		notif & m_notif ;

		dbuf_tscan<unsigned char> m_scan ;

		unsigned int	m_pages, m_imagecrc ;
		crc c_image, c_page ;
} ;

#endif
