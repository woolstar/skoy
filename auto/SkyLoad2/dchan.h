#ifndef	H_DATACHAN
#	define	H_DATACHAN	1

#	include "udata.h"

#ifdef WIN32
#pragma warning(disable:4250)
#endif

class	data_chan ;

class	data_node
{
	public:
		virtual ~ data_node() { }

		virtual void	data(const dbuffer &) = 0 ;

		virtual bool	init(void) { return true ; }
		virtual bool	done(void) { return true ; }

		virtual	void	signal(int) { }
		virtual void	signal(int, int) { }

		virtual void	link( data_chan * ) { }
		virtual void	exception(void) { }
} ;

#define	IPASS			if (m_target) m_target-> init() ;  return true
#define	SIGPASS			void signal(int asig) { if (m_parent) { m_parent-> signal( asig) ; } }

class	data_chan : virtual public data_node
{
	public:
		data_chan( data_chan * aparent = NULL) : m_parent( aparent ), m_target(NULL), m_pending(NULL) {}

		void	link( data_chan * aparent )
		{
			m_parent= aparent ;
		}

		void	target( data_node * anode, bool immediate = false )
				{
					m_pending= anode ;
					if ( immediate ) marshall() ;
				}
		void	pass( const dbuffer & abuf )
				{
					marshall() ;
					if ( m_target ) {
						m_target-> data( abuf) ;
						marshall() ;
					}
				}
		void	swap( data_node * anode )
					{ if ( m_parent ) m_parent-> target( anode ) ; }

	protected:

		void	marshall(void)
		{
			if ( m_pending == m_target ) return ;
			if ( m_target && m_target-> done() ) { delete m_target ; }
			m_target= m_pending ;
			if ( m_target ) {
				m_target-> link( this) ;
				m_target-> init() ;
			}
		}

		data_chan
			* m_parent ;
		data_node
			* m_target,
			* m_pending ;
} ;

class	data_root : virtual public data_node
{
	public:
		data_root() : m_full( false) {}

		bool	init(void) ;
		void	signal(int) ;

		bool	isfull(void) const { return m_full ; }

	protected:
		bool	m_full ;
} ;

class	adata_feed : public data_root, public data_chan, virtual public ecore_io { } ;

template < int BufferLen = 256 > class data_feed : public adata_feed
{
	public:
		data_feed() { }

		void	data(const dbuffer & abuf ) { pass( abuf) ; }

			// ecore_io
		int		doread(void)
		{
			char tmpstr[BufferLen] ;
			int iret ;

			iret= read(tmpstr, BufferLen) ;
			if ( ! iret )
				return 1 ;
			if ( iret < 0 )
				return iret ;

			marshall() ;
			data(dbuffer(tmpstr, iret)) ;

			marshall() ;
			return 0 ;
		}
} ;

#endif
