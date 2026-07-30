#include <stdlib.h>
#include <string.h>

#include "udata.h"

dbuffer::dbuffer(void * aptr, size_t asz)
	: m_rawbuffer(aptr), m_size(asz)
{ }

dbuffer::dbuffer(const char * astr) : m_rawbuffer((void *) astr), m_size(0)
{
	if ((NULL != astr) && * astr) m_size= strlen(astr) ;
}

dbuffer::dbuffer(const void * aptr, size_t asz)
	: m_rawbuffer((void *) aptr), m_size(asz)
{ }

void	dbuffer::getstr(char * abuf, size_t asz) const
{
	char c ;
	const char * psrc= (const char *) m_rawbuffer ;
	int istep ;

	for (istep= m_size; ((c= * psrc) && istep -- && asz); psrc ++, asz --)
		{ *(abuf ++)= c ; }

	if (! asz) abuf -- ;
	* abuf= '\0' ;
}

#ifdef	TEST

void	dbuffer::test(void)
{
}

#endif

dbuffer_clone::dbuffer_clone(const dbuffer & abuf)
{
	if (abuf.getsize()) {
		m_size= abuf.getsize() ;
		m_rawbuffer= malloc(m_size) ;
		memcpy(m_rawbuffer, abuf.getbuf(), m_size) ;
	}
}

dbuffer_clone:: ~ dbuffer_clone()
{
	if (m_size && m_rawbuffer)
		free(m_rawbuffer) ;
}

void	dbuffer_clone::zap()
{
	if (m_size && m_rawbuffer) {
		free(m_rawbuffer) ;
		m_size= 0 ;
		m_rawbuffer= NULL ;
	}
}

