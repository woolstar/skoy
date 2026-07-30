
#ifndef	SIP_FRAME
#	define	SIP_FRAME	1

#include "sip_const.h"

#include "udata.h"
#include "dchan.h"

#include <stdarg.h>

#define	MSGZ	-1

	// SIP build
	// buffer for building up a valid SIP message
	// with automated transport encoding, crc & security fields
	//
class	sip_build
{
	public:
			// message bracketting
		void	start(void) ;
		void	crc(void) ;
		void	end(void) ;

			// section building
		void	add_header(int acmd = 0, int adev= 0, int aseq = 0, long ser = 0) ;
		void	add_data(const dbuffer &) ;
		void	add_char( unsigned char ) ;
		void	add_word( unsigned short ) ;
		void	addc( unsigned char c ) { add_char( c) ; }

			// shortcut for messages with no body
		void	message_short( int acmd = 0, int adev = 0, int aseq = 0, long ser = 0 ) {
					start() ;
					add_header( acmd, adev, aseq, ser ) ;
					crc() ;
					end() ;
		}

			// all in one, message + prebuild body
		void	message( int acmd, int adev, int aseq , long ser, const dbuffer & adata) {
					start() ;
					add_header( acmd, adev, aseq, ser ) ;
					add_data( adata) ;
					crc() ;
					end() ;
		}

			// all in one, message + arbitrary length list of words
		void	params( int acmd, int adev, int aseq, long ser, unsigned int aval, ...) ;
					// MUST Terminate with MSGZ
					// params( ... , MSGZ )

			// set the security mode for all subsequent messages
		static void	security(int alevel, int achal1 = 0, int achal2 = 0) 
				{ _gseclevel= alevel, _gsec_chala= achal1, _gsec_chalb= achal2 ; }

		const dbuffer 	getbuf(void) const { return m_buffer ; }

			// alternate protocol FAST triggers
		static bool	isfast(void) { return _isfast ; }
		static void	fast( bool) ;

	protected:
		dbuild	m_buffer ;

		static	bool	_isfast ;

		static int	_gsec_chala, _gsec_chalb ;
		static int	_gseclevel ;
} ;

	// SIP retry
	// gather up the un-encoded message and then build on demand
	// so that each time through the message can be coded with a seperate SEQ number
	//
class	sip_retry
{
	public:
		sip_retry() : m_progress( false)  { }

			// same interface as SIP build
		void	start(void) ;
		void	crc(void) {}
		void	end(void) {}

		void	setprogress(void) { m_progress= true ; }

		void	add_header(int acmd = 0, int adev= 0, int aseq = 0, long ser = 0) ;
		void	add_data(const dbuffer &) ;
		void	add_char( unsigned char ) ;
		void	add_word( unsigned short ) ;
		void	addc( unsigned char c ) { add_char( c) ; }

		void	message_short( int acmd = 0, int adev = 0, int aseq = 0, long ser = 0 ) {
					start() ;
					add_header( acmd, adev, aseq, ser ) ;
		}
		void	message( int acmd, int adev, int aseq , long ser, const dbuffer & adata) {
					start() ;
					add_header( acmd, adev, aseq, ser ) ;
					add_data( adata) ;
					crc() ;
					end() ;
		}
		void	params( int acmd, int adev, int aseq, long ser, unsigned int aval, ...) ;

		static int	getlevel( void) { return _gseclevel ; }
		static void	security(int alevel, int achal1 = 0, int achal2 = 0) 
				{ _gseclevel= alevel, _gsec_chala= achal1, _gsec_chalb= achal2 ; }

		void	cycle() ;
		const dbuffer 	getbuf(void) ;

	protected:
		dbuild	m_message, m_build ;

		static int	_gsec_chala, _gsec_chalb ;
		static int	_gseclevel ;

		bool	m_progress ;
} ;

	// SIP frame
	// parse incoming datastream for 1001/1002 begin, and 1003 end of message
	//
class	sip_frame : public data_chan, public dbuild
{
	public:
		sip_frame() : mx_special( 0) { }

		bool	init(void) { clear() ;  if (m_target) m_target-> init() ; return true ; }
		void	data( const dbuffer & adata ) ;
		void	signal(int asig) { if ( m_parent) { m_parent-> signal( asig) ; } }

	protected:
		void	check(void) ;

		int		mx_special ;
} ;

#define UNPK_S(uu)      uu= * (scan ++), uu |= ( * (scan ++) << 8 ) ;
#define	UNPK_L(uu)	uu= * (scan ++), uu |= ( * (scan ++) << 8 ), \
						uu |= ( * (scan ++) << 16), uu |= ( * (scan ++) << 24 ) ;

#define	SIPWORD(aa, vv)	aa.addc( vv & 0xff ) ;  aa.addc( vv >> 8)

	// SIP message
	// breakdown of message header parameters and message body
	//
class	sip_message : public data_chan, protected dbuild
{
	public:
		void	set_special( int acmd ) { mx_special= acmd ;  m_parent->signal( acmd) ; }

			// data_chan
		void	data(const dbuffer &) ;
		bool	init(void) { mx_special= 0, m_cmd= 0, clear() ;  return true ; }
		bool	done(void) { return false ; }

		static void	out_raw(const dbuffer &) ;
		static void	out_frame(const dbuffer &) ;

		bool	disconnect(void) { return false ; }

		int		getcmd(void) const { return m_cmd ; }
		int		getseq(void) const { return m_seq ; }
		int	getresult(void) const { return m_result ; }
		int	getdev(void) const { return m_dev ; }
		int	gettid(void) const { return m_serno ; }
                int     get_special(void) const { return mx_special ; }

		const dbuffer	getmessage(void) const { return *this ; }
		const dbuffer	getbody(void) const
				{ return dbuffer( (char * ) getbuf() +SIP_HEADER_SZ, getsize() - SIP_HEADER_SZ -2) ; }

		sip_message() : m_ack( 0) { init() ; }

		int		m_ack ;

	protected:
		int		m_type ;

		int		mx_special ;

		int	m_cmd, m_seq, m_result, m_dev ;
		long	m_serno ;

		// dbuild	m_message ;

		bool	confirm() ;
} ;

	// SIP debug
	// take a basic buffer and try and breakdown as much as possible as a SIP packet
	//
class	sip_debug : public dbuf_tscan<unsigned char> 
{
	public:
		sip_debug(const dbuffer & arec) : dbuf_tscan<unsigned char>(arec) { }

		void	compose(char * adest, int amax) ;
		const dbuffer	getstr(void) ;

	protected:
			dbuild	m_txt ;
} ;

#endif
