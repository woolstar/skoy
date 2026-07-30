extern bool	do_msg( const dbuffer &amsg, int atime, int atry, bool aseqck = true  ) ;
extern bool	do_msg( const sip_build & abld, int atime = 0, int atry = 4 , bool aseqck = true ) ;
extern bool	do_msg( sip_retry & abld, int atime = 0, int atry = 4, bool aseqck = true ) ;

extern int	_ignore ;

