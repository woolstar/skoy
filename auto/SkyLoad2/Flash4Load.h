#include <vcl.h>
#include "dinv.h"

class	TFlash4Load : public notif
{
    public:
        TFlash4Load() ;

		// public
		void	Upload(const char * aname, unsigned int aport ) ;
		void	Abort() ;

		// notif
		void	fail( Nfail) ;
		void	range( int) ;
		void	step( int) ;

			// wrapper
		void	SetProgress( String ) ;

		String ErrorCodeString; // Global Error Code
		String ErrorRoutine; // Global Error Routine ID
		String Progress; // Global Progress ID

		TDateTime StartTime;

    protected:
		devload	* dptr ;

		bool	recv(void) ;

		int	m_steps, m_cur ;
} ;

