#ifndef	ECORE_DEF
#	define	ECORE_DEF

#	include <stdio.h>
#	include <sys/types.h>

#	include <IO.H>
#	include <winsock2.h>
#	define	vsnprintf	_vsnprintf

	// core object
	//	the base object of most everything
	//	does a virtual destructor to save us greif

class	ecore_object
{
	public:
		ecore_object() {}
		virtual ~ ecore_object() {}

		virtual void	checkself(const char *) const {}
} ;

class	ecio_set ;
class	ecio_manager ;

class	dbuffer : public ecore_object
{
	public:
		dbuffer() : m_rawbuffer(NULL), m_size(0) { }
		dbuffer(void *, size_t) ;
		dbuffer(const char *) ;
		dbuffer(const void *, size_t) ;

		void	getstr(char *, size_t) const ;
		void *	getbuf(void) const { return m_rawbuffer ; }
		size_t	getsize(void) const { return m_size ; }

		const dbuffer	part(unsigned int ioffset, int ilen = -1 )
		{
			if ( ioffset >= m_size ) return dbuffer(m_rawbuffer, 0) ;
			if ( (ilen < 0 ) || ( ( ioffset + ilen ) > m_size ) ) ilen= m_size - ioffset ;
			return dbuffer(((char *) m_rawbuffer) + ioffset, ilen) ;
		}

	protected:
		void *	m_rawbuffer ;
		size_t	m_size ;

#ifdef	TEST
	public:
		static void	test(void) ;
#endif
} ;

	// ecore io
	//	the basis of all network and other io systems

class	ecore_io : public ecore_object
{
	public:
		typedef	int	IO_Port ;

			// public constructor
			//	pass in an active IO
		ecore_io(IO_Port) ;

			// io callbacks
		virtual int		doread(void) = 0 ;
		virtual bool	dowrite(void) { return false ; }

			// io operations
		virtual void	close(void) ;
		virtual int		read(void *, unsigned long) const ;
		virtual int		print(const void *, unsigned long) const ;
		virtual int		print(const dbuffer & abuf) const
						{ return print(abuf.getbuf(), abuf.getsize()) ; }

			// state access
		bool	isActive(void) const { return m_active; }
		bool	isactive(void) const { return m_active; }

			// constants for specifying access and direction
		enum EDirection
		{
			eNone = 0,
			eRead,
			eWrite,
			eReadWrite
		} ;

	protected:
			// internal default constructor
		ecore_io() : m_active(false), m_port(0), m_set(NULL) {}

		void	setID(IO_Port) ;

		friend	class ecio_set ;
		friend  class ecio_manager ;

			// get port
			//	interface to retrieve port
		virtual IO_Port
			getPort(EDirection = eReadWrite) { return m_port ; }

		bool	m_active ;
		IO_Port	m_port ;

		ecio_set	* m_set ;
} ;

class	ecio_selectset ;

class	ecore_selio : virtual public ecore_io
{
	protected:
		friend	class ecio_selectset ;

			// seperately test for read and write activity
		virtual void
			testRead(fd_set *),
			testWrite(fd_set *) ;
} ;

#ifndef TRAP
#	define	TRAP(eee)		ecore_exception::trap(eee)
#endif

#endif	// ECORE

