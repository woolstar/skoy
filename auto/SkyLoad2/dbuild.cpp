#include	<stdio.h>
#include	<stdarg.h>
#include	<stdlib.h>
#include	<string.h>

#include "udata.h"

#ifndef	THROW
#	define	THROW	throw 1
#endif

		const static int	kSizeStart = 1024 ;
		const static int	kSizeIncrement = 256 ;
		const static int	kSizePivot = 8192 ;

dbuild::dbuild() : m_ptr(NULL), m_limit(NULL), m_max(0)
{
	m_rawbuffer= malloc(kSizeStart) ;
	if (NULL == m_rawbuffer)
		{ THROW ; }

	m_max= kSizeStart,
	m_ptr= (char *) m_rawbuffer, m_limit= m_ptr +m_max;
}

dbuild::dbuild(int asize) : m_ptr(NULL), m_limit(NULL), m_max(0)
{
	m_rawbuffer= malloc(asize) ;
	if (NULL == m_rawbuffer)
		{ THROW ; }

	m_max= asize,
	m_ptr= (char *) m_rawbuffer, m_limit= m_ptr +m_max;
}

dbuild::dbuild(const char * astr) : m_ptr(NULL), m_limit(NULL), m_max(0)
{
	if (astr && * astr) { 
		int	itarget, ilen= strlen(astr) ;
		itarget= ilen & ~(kSizeStart -1), itarget += kSizeStart ;
		size(itarget) ;
		add(astr) ;
	}
	else {
		m_rawbuffer= malloc(kSizeStart) ;
		if (NULL == m_rawbuffer)
			{ THROW ; }

		m_max= kSizeStart,
		m_ptr= (char *) m_rawbuffer, m_limit= m_ptr +m_max;
	}
}

dbuild:: ~ dbuild()
{
	if (m_max && m_rawbuffer) {
		free(m_rawbuffer) ;
		m_rawbuffer= NULL ;
	}
}

	////

void	dbuild::addc(char ac)
{
	if (m_ptr == m_limit) grow(1) ;
	*(m_ptr ++)= ac, m_size ++ ;
}

void	dbuild::adds(short as)
{
	if ((getmax() - m_size) < sizeof(short)) grow(sizeof(short)) ;
	memcpy(m_ptr, & as, sizeof(short)) ;
	m_ptr += sizeof(short) ;
	m_size += sizeof(short) ;
}

void	dbuild::addl(long as)
{
	if ((getmax() - m_size) < sizeof(long)) grow(sizeof(long)) ;
	memcpy(m_ptr, & as, sizeof(long)) ;
	m_ptr += sizeof(long) ;
	m_size += sizeof(long) ;
}

void	dbuild::add(const char * astr)
{
	char c;

		// copy while there's space
	while ((m_ptr != m_limit) && (c= * astr)) {
		*(m_ptr ++)= c, m_size ++, astr ++ ;
	}

		// check if buffer full with string left
	if ( * astr) {
		const char * asear ;
		int isize ;

		for (isize= 0, asear= astr; (c= * (asear ++)); isize ++) { } ;
		grow(isize) ;
		add(astr, isize) ;
	}
}

void	dbuild::add(const void * aptr, size_t asize)
{
	unsigned int	itmp= getmax() - m_size ;
	if (asize > itmp)
		grow(asize - itmp) ;

	memcpy(m_ptr, aptr, asize) ;
	m_ptr += asize, m_size += asize ;
}

void	dbuild::addf(const char * afmt, ...)
{
	va_list	vl ;
	char tmppad[256] ;
	int ilen ;

	va_start(vl, afmt) ;
#ifdef WIN32
	ilen= vsprintf(tmppad, afmt, vl) ;
#else
	ilen= vsnprintf(tmppad, sizeof(tmppad), afmt, vl) ;
#endif
	if (ilen) add(tmppad, ilen) ;
	va_end(vl) ;
}

void	dbuild::poke(unsigned int aoffset, char ac)
{
	char * aptr= static_cast<char *>( m_rawbuffer ) ;
	aptr += aoffset ;
	if ( aptr >= m_ptr )
		return ;

	* aptr= ac ;
}

void	dbuild::terminate(void)
{
	if (m_ptr == m_limit) grow(1) ;
	* m_ptr= '\0' ;
}

	////

#define		ROUND(ee, uu)	uu + (ee & ~(uu -1))

void	dbuild::grow(size_t asize)
{
	size_t	ttarget ;

		// figure growth size
	if (asize < kSizeIncrement) ttarget= kSizeIncrement ;
		else if (asize < kSizePivot) { ttarget= ROUND(asize, kSizeIncrement) ; }
		else { ttarget= ROUND(asize, kSizePivot) ; }

	expand(ttarget + m_max) ;
}

void	dbuild::size(size_t asize)
{
	size_t	ttarget ;

	if (m_max >= asize)
		return ;

		// determine new buffer size
	if (m_max < kSizePivot) {
		ttarget= ROUND(asize, kSizeIncrement) ;
	}
	else {
		if (asize > (2 * m_max)) {
			ttarget= (asize & ~(kSizePivot -1)) + 2 * kSizePivot ;
		}
			else ttarget= 2 * m_max ;
	}

	expand(ttarget) ;
}

void	dbuild::expand(size_t asize)
{
	size_t	tuse ;

	if (! asize) { THROW ; }

	tuse= m_ptr - (char *) m_rawbuffer ;

		// allocate new space
	if (m_rawbuffer) { m_rawbuffer= realloc(m_rawbuffer, asize) ; }
		else { m_rawbuffer= malloc(asize) ; }

		// test results
	if (NULL == m_rawbuffer)
		{ THROW ; }

		// set new bounds
	m_max= asize ;
	m_ptr= ((char *) m_rawbuffer) + tuse,
	m_limit= ((char *) m_rawbuffer) + asize ;
}

