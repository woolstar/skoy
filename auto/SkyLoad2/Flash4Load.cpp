#include "Flash4Load.h"
#include "SerialPort.h"
#include "SkyLoad.h"
#include "udata.h"
#include <IniFiles.hpp>

#include <time.h>

	extern CSerialPort *SerialPort ;
	extern TIniFile	* IniFile ;

	extern TFlash4Load	* Flash4Load ;

	int _raw= 0 ;

	sip_frame	sipfrm ;
	sip_message	result ;

TFlash4Load::TFlash4Load( ) : m_steps( 0), m_cur( 0)
{
	dptr= NULL ;

	sipfrm.target( &result, true) ;
}

	#define	MSG(uuu)		frmSkyLoad2->mprintf(uuu)
	#define	FAIL(uuu)		ErrorCodeString= uuu;  frmSkyLoad2->mprintf(uuu)

void	TFlash4Load::Upload(const char * aname, unsigned int)
{
	coff * cob ;
	MSG("Bootloader 400 series interface") ;

	StartTime= Time() ;
	cob= coff_file::open( aname) ;
	if ( NULL == cob ) {
		MSG("Unable to open coff source") ;
		ErrorCodeString= "Unable to open" ;
		return ;
	}

	dptr= new devload( cob, *this) ;

	SerialPort-> SetBaud( 57600) ;
	SetProgress("Prepping") ;
	
	if ( !dptr-> setup()) {
		FAIL("Failed setup") ;
		return ;
	}

	SetProgress("Loading") ;
	if ( !dptr-> send( 64)) {
		FAIL("Failed send") ;
		return ;
	}
	if ( !dptr-> test()) {
		FAIL("Failed final crc image test") ;
		return ;
	}

	SetProgress("Programming") ;
	dptr-> burn() ;
	delete dptr ;
	SerialPort-> SetBaud( 19200) ;

	SetProgress("Waiting for init") ;
	if (! recv()) {
		dev_inverter::status	istat ;
		SetProgress("Check stat") ;
		if (! istat.getstatus()) {
			FAIL("No responce from inverter") ;
			return ;
		}
	}

	ErrorCodeString= "" ;
}

void TFlash4Load::Abort(void) {
	ErrorCodeString="Upload Cancelled by Operator";
}

void	TFlash4Load::fail( Nfail afail )
{
	frmSkyLoad2->mprintf("fault message %d.", afail) ;
	if ( efComplete != afail )
		ErrorCodeString= "Process fail." ;
}

void	TFlash4Load::range( int arange )
{
	m_steps= arange, m_cur= 0 ;
	frmSkyLoad2->SetProgressBar((double) 0., clYellow) ;
}

void	TFlash4Load::step( int astep )
{
	m_cur += astep ;
	frmSkyLoad2->SetProgressBar((double) m_cur/(m_steps +40), clLime) ;
}

void	TFlash4Load::SetProgress(String p)
{
	Progress= p ;
	frmSkyLoad2->teProgress->Text= p ;
}

bool	TFlash4Load::recv(void)
{
	int istep, j ;
	char msg[256] ;
	extern const char * tohex(const dbuffer &) ;

	MSG("receive begin") ;
	if (SerialPort-> BytesWaiting() > 0) {
		frmSkyLoad2-> mprintf("some bytes already there (%d)", SerialPort-> BytesWaiting()) ;
	}
	SerialPort-> ClearReadBuffer() ;
	Sleep( 1000) ;
	MSG("scan") ;
	for (istep= 80; ( istep -- ) ; )
	{
		if ( ( j= SerialPort-> BytesWaiting()) > 0 )
		{
			if ( j > sizeof(msg)) j= sizeof(msg) ;
			SerialPort-> Read(msg, j) ;
			frmSkyLoad2->mprintf("  <rd %d, [%s]", j, tohex(dbuffer( msg, j))) ;
			return true ;
		}

		Sleep( 100) ;
	}

	return false ;
}

