#ifndef	_COFF_DEF
#	define	_COFF_DEF	1

#include "udata.h"

class	coff
{
	public:
		virtual ~ coff() { }

		unsigned int
			m_segct ;

		unsigned short
			m_hwvers,
			m_swvers ;

		virtual const dbuffer	getbuf(void) const = 0 ;
		virtual void	cleanup(void) { }
} ;

class	coff_file : public coff
{
	public:
		static coff *	open(const char * aname) ;

		~ coff_file() ;

		const dbuffer	getbuf(void) const { return dbuffer(m_block, m_imagesize) ; }

		void	cleanup(void) {
					if ( _fptr) { fclose( _fptr) ; }
				}

	protected:

		FILE	* _fptr ;

		struct sector {
			char name[20] ;
			unsigned int	size, loc, addr ;
		} ;

		sector *	getsector( unsigned int ) ;
		sector *	m_sectors ;

		unsigned int
			m_count,
			m_segsize,
			m_base,
			m_imagesize,
			m_imagepg ;

		unsigned long
			m_staticloc;

		struct t_Header {
			unsigned short version;
			unsigned short sections;
			unsigned long stamp;
			unsigned long symptr;
			unsigned long symbols;
			unsigned short optbytes;
			unsigned short flags;
			unsigned short magic;
			};

		void	load_sectors() ;

		unsigned char
			* m_block ;

		coff_file(FILE * af, t_Header * aheader) ;

} ;

class	coff_def : public coff
{
	public:
		struct	t_Header {
			unsigned int n_segs ;
			unsigned short	ver_hw, ver_sw ;
		} ;

		static coff *	create(t_Header & src, const dbuffer & ) ;

		const dbuffer	getbuf(void) const { return m_buffer ; }

	protected:
		coff_def( const dbuffer & abuffer ) : m_buffer( abuffer ) { }

		const dbuffer	& m_buffer ;

} ;

#endif

