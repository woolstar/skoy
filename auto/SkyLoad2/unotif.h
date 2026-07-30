
#ifndef	_C_NOTIF
#	define	_C_NOTIF

typedef enum {
	emNone =0,
		emInspect,
		emBoot,
		emWaiting,
		emSetup,
		emBurning,
		emProgramming,
		emConfiguring,
		emOther,
} Nmode ;

typedef enum {
	efComplete = 0,
		efUSB,
		efDisplay,
		efComm,
		efCommID,
		efFlash,
		efConfirm,
		efEnterBL,
		efExitBL,
		efDataparse,
		efPage,
		efOpClear,
		efOpSuper,
		efOpConfigure,
		efRecord,
		efRecycle,
		efRecycleStart,
		efRecycleProgram,
		efEnable,
		efOther,
} Nfail ;

struct notif
{
	virtual void	mode(Nmode) {} ;
	virtual void	fail( Nfail)  = 0;
	virtual void	range( int)  = 0 ;
	virtual void	step( int astep=1 )  = 0 ;

	Nmode imode ;
} ;


#endif
