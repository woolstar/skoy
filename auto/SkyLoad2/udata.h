#ifndef	C_DATA_DEF
#	define	C_DATA_DEF	1

#	include "ucore.h"

	/****** dbuffer */

typedef const unsigned char	cuc ;

class	dbuffer_clone : public dbuffer
{
	public:
		dbuffer_clone(const dbuffer &) ;
		~ dbuffer_clone() ;

		void	zap(void) ;
} ;

template <class TCHAR> class	dbuf_tscan : public dbuffer
{
	public:
		dbuf_tscan(const dbuffer & arec)
			: dbuffer(arec),
				m_ptr((const TCHAR *) arec.getbuf()),
				m_limit(m_ptr + arec.getsize())
			{ }
		dbuf_tscan(const dbuffer & arec, unsigned int aoffset)
			: dbuffer(arec),
				m_ptr(((const TCHAR *) arec.getbuf()) +aoffset),
				m_limit(m_ptr + arec.getsize())
			{ }
		dbuf_tscan(const void * aptr, size_t asz)
			: dbuffer((void *) aptr, asz),
				m_ptr((const TCHAR *) aptr),
				m_limit(m_ptr + asz)
			{ }
		dbuf_tscan(const dbuf_tscan<TCHAR> & abuf)
			: dbuffer(abuf),
				m_ptr(abuf.m_ptr),
				m_limit(abuf.m_limit)
			{ }

		const dbuffer	sub(size_t asz) const {
							return dbuffer (m_ptr, asz) ;
						}
		const dbuffer	remaining(void) const
						{ return dbuffer(m_ptr, (size_t) (m_limit - m_ptr)) ; }

		const TCHAR *	ptr(void) const { return m_ptr ; }

		TCHAR 			operator*() const { return * m_ptr ; }

		const dbuf_tscan<TCHAR>&	operator++() { m_ptr ++; check(); return *this ; }
		const dbuf_tscan<TCHAR>&	operator--() {
										if (m_ptr > m_rawbuffer) m_ptr --; 
										return * this ;
									}
		const TCHAR * 				operator++(int) {
										if (m_ptr == m_limit) return m_ptr ;
											else return ( m_ptr ++ ) ;
									}
		const dbuf_tscan<TCHAR>&	operator+=(unsigned int adelt)
									{ m_ptr += adelt ;  check() ;  return *this ; }
		const dbuf_tscan<TCHAR>&	operator-=(unsigned int adelt) {
										m_ptr -= adelt ;
										if ((void *) m_ptr < m_rawbuffer)
											m_ptr= (const TCHAR *) m_rawbuffer ;
										return *this ;
									}

		void	reset(void) { m_ptr= (const TCHAR *) m_rawbuffer ; }
		void	setoffset(unsigned int aoff)
				{ m_ptr= ((const TCHAR *) m_rawbuffer) +aoff; check(); }
		void	setdone(void) { m_ptr= m_limit ; }

		bool	isdone(void) const { return m_ptr == m_limit ; }
		bool	hasdata(void) const { return m_ptr != m_limit ; }

		size_t	get_offset(void) const { return m_ptr - (const TCHAR *) m_rawbuffer ; }
		size_t	size_remaining(void) const { return m_limit - m_ptr ; }

		int		find_c(TCHAR achar) const {
					const TCHAR * m_sear ;
					for (m_sear= m_ptr; (m_sear < m_limit); m_sear ++)
						{ if (achar == * m_sear) { return m_sear - m_ptr ; } }
					return -1 ;
				}
		int		find_c(TCHAR achar, int aoff) const {
					const TCHAR * m_sear ;
					for (m_sear= m_ptr +aoff; (m_sear < m_limit); m_sear ++)
						{ if (achar == * m_sear) { return m_sear - m_ptr ; } }
					return -1 ;
				}

		void	check(void) { if (m_ptr > m_limit) m_ptr= m_limit ; }

	private:
		dbuf_tscan(const dbuffer & arec, const TCHAR * aptr)
			: dbuffer(arec),
				m_ptr(aptr),
				m_limit(arec.getsize())
			{ }

	protected:
		const TCHAR *	m_ptr ;
		const TCHAR *	m_limit ;

#ifdef	TEST
	public:
		static void	test(void) ;
#endif
} ;

typedef dbuf_tscan<unsigned char>	dbyte_scan ;

class	dbuild : public dbuffer
{
	public:
		dbuild() ;
		dbuild(int) ;
		dbuild(const char *) ;
		~ dbuild() ;

		bool	isempty(void) const { return ( m_ptr == m_rawbuffer ) ; }
		void	clear(void) { m_size= 0, m_ptr= (char *) m_rawbuffer ; }

		void	addc(char) ;
		void	adds(short) ;
		void	addl(long) ;

		void	add(const char *) ;
		void	add(const void *, size_t) ;
		void	add(const dbuffer & abuf) { add(abuf.getbuf(), abuf.getsize()) ; }
		void	addf(const char * atmpl, ...) ;

		void	poke(unsigned int aoffset, char) ;

		void	terminate(void) ;
		void	chomp(void) { if ( m_ptr > m_rawbuffer ) { m_ptr -- ; } }

	protected:
		char *	m_ptr, * m_limit ;

#if 0
#ifndef	WIN32
		const static int	kSizeStart = 1024 ;
		const static int	kSizeIncrement = 256 ;
		const static int	kSizePivot = 8192 ;
#else
#		define	kSizeStart	1024
#		define	kSizeIncrement 256
#		define	kSizePivot	8192
#endif
#endif

		void	grow(size_t) ;
		void	size(size_t) ;

		size_t	getmax(void) { return m_max ; }

	private:
		void	expand(size_t) ;

		size_t	m_max ;
} ;

#endif	// C_DATA_DEF
