// Control.h
// Globals related to power control

#ifndef _alloc
#define _alloc extern
#endif

#include "PIDcomp.h"
#include "..\GCcommon\DPLL.h"

#define PREDICT
#define BOOSTPID
	
struct control_t {
	// Raw A/D measurements 0-7
	unsigned int	RawIout, RawIoutAvg;
	unsigned int	RawVline, RawVneut;
	unsigned int	RawVin, RawValt, RawVdcl;
	unsigned int	ovfRawIout, ovfRawIoutAvg, ovfRawVline, ovfRawVdcl;
	int				MinRawC1, MaxRawC1; // 11,12
	int				MinRawC2, MaxRawC2;
	int				MinRawC3, MaxRawC3;
	int				MinRawC4, MaxRawC4;
	int				MinRawC5, MaxRawC5;
	int				MinRawC6, MaxRawC6;

	unsigned int	FilterVsup;  // 23
	
	unsigned int	ValtSign, ValtPcount, AccValtPeriod;
	//unsigned int	NValtAcc, NValtSum;
	//unsigned int	RawNegValt, RawPosValt, PeakValt;
			
	unsigned int	FThs, FThx;
	unsigned int	NAcc, NSum; // 29,30
	
	unsigned long	AccVline, AccVneut, AccIout;
	unsigned long	AccVin, AccVdcl;

	unsigned long	SumVline, SumVneut, SumIout;	// 41-
	unsigned long	SumVin, SumVdcl;
	unsigned long	RawVlineSq;
	
	unsigned int	FgCyclesPerSecond;

	long			AccPout, SumPout;	// -57
	unsigned int	CalPout;
	
	int				MeasVll, MeasVln; //59,60 (OKRW)
	
	unsigned long	ZeroAccVline, ZeroAccVneut;
	unsigned long	ZeroAccIout, ZeroAccIoutAvg;
	unsigned int	ZeroVline, ZeroVneut;
	unsigned int	ZeroIout, ZeroIoutAvg;
	
	struct dpll_t	dpll;

	// Alternator CT deltas
	int				PeakC1, PeakC2, PeakC3;
	int				PeakC4, PeakC5, PeakC6;
	
	// Inverter current control
	int				Im, Rc, Di;	// 70
	int				Vac;	// Present AC voltage
	int				Vac1;	// Previous AC voltage
	int				Vacn;	// Predicted next AC voltage
	int				InvPw;	// 76
	int				InvPw1;	// Prev PWM
	int				Vind1;	// Current Control Intermediate Variables for Debug
	int				Vind2;	// XXX later - make automatic so they end up in registers
	int				Vinv,Div;
	
	// Boost/DC-DC  control 78
	struct pid_t	bc;
	unsigned int	BoostBrake;	// Counter
	unsigned long	FilterRmsVline;
	unsigned int	VdclSet;
	unsigned int	AutoBoostPw, MaxBoostPw, LimBoostPw;
	unsigned int	AltSource;	// Boolean

	// Sine reference
	int				RefAmp, RefPhase;	// 119
	int				WaveRefAmp;
	
	// Voltage anti-island
	int				VAIcount, MaxVAIcount;
	unsigned int	PrevV, PresentV, PowerShift,CumPowerShift;
	int				VoltageDiff;
	unsigned int	Conductance;
	
	// PWM shadows
	unsigned int	BoostPw;
	unsigned int	AuxPW, FanPW;	// 122
	unsigned int	InvEnable, InvWaveEnable;
	int				ManInvPW;
	unsigned int	ManBoostPW, ManFanPW;
	
	unsigned int	MaxIout, MinIout;	// 134
	
	int				MaxRawVline, VlineOvCount;
	unsigned int	VdclErrCount;
	
	unsigned int	IntFault, FaultValue, RunState, SeqTimer;
	
	int				AltFreq, PowerSet; //, FakeRpm;
	int				Pnom;
	unsigned int	RampStart;
	int				AltVfromRPM;
// kWh Calc Vars
	unsigned long	PowerSum;
	unsigned int	PowerSumCount;
	unsigned int	WattSeconds;
// Turbine Control/Override
	unsigned int	NoStallControl;
	unsigned int	ForceTSR;
	unsigned int	ForcePower;
	unsigned int	ForceRPM;
// System/Debug
	unsigned int	CRCFlags;
// SIP Comm
	unsigned int	SIP_Tx_Delay;
// Access/Security
	unsigned int RequestedAccess;
	unsigned long SecurityChallenge;
	
	};

struct	relay_t {
	unsigned int	grid, brake1, brake2, brake3;
	unsigned int	ManGrid, ManBrake;
	unsigned int	g, b1, b2, b3;
	};

//_alloc volatile struct control_t 	CS;
// This puts CS in DARAM which goes from 0x200 to 0x3ff (512 bytes max)
// Note - need to start after event buffer which goes from 0x200 to 0x29f (160 = 0xA0 words long)
// and serial comm buffers (128 words) = a total of 0x120.
// Remainder is 0xe0 long for CS which is 224 words.
// CS is currently 180 words long
#define CS (*(volatile struct control_t *)0x320)
 
_alloc volatile unsigned int		DeadManEnable, DmOkCount, IntCount;
_alloc volatile unsigned int		NewCycle, NewSecond;
_alloc volatile unsigned int		BgNewSecond;
_alloc volatile unsigned int		NewValtCycle;
_alloc volatile unsigned int		NewZC;
_alloc volatile struct relay_t		Relay;
_alloc volatile unsigned int		NonVolatileLockout;

// Timing-related definitions
#define XTALFREQ	40000000L
#define SWFREQ		25000
#define DRVFREQ		120000
#define WAVEDIV		32

#define INT_PER_MS	(SWFREQ/1000)
#define TPERIOD		((XTALFREQ/SWFREQ)/2)	// For up-down = 800
#define TCENTER		(TPERIOD/2)				// = 400
#define DEADTIME	28		// In timer-ticks units (25ns)
#define RPERIOD		((XTALFREQ/SWFREQ)/2)	// For up-down
#define DRVPERIOD	((XTALFREQ/DRVFREQ)/2)	// For up-down

#define WAVECLK		(XTALFREQ/WAVEDIV)

#define MAX_BOOST_PWM	(TPERIOD-(TPERIOD>>3))

// Hard-coded voltage/current limits in Raw A/D units
// Will cause a shutdown
#define MAX_RAW_VDCL	1000	// 450VDC
#define MIN_RAW_IOUT	20		// -30A
#define MAX_RAW_IOUT	1004	// +30A

// Limit on sine ref amplitude
#define MAXREFAMP		3700

// Bits in the InvEnable word
#define ENA_INVERTER	0
#define ENA_BOOST		1
#define ENA_HP			1
#define ENA_BRAKE		4

#define SET_BRAKE_ON	CS.InvEnable=0x12
#define SET_BOOST_ON	CS.InvEnable=0x02
#define SET_INVERTER_ON	CS.InvEnable=0x03

// Prototypes
void	FgTask(void);
void	FgInit(void);
void	FgStart(void);
void	BgTask(void);
void	ProcessLineVoltages(void);
void	RunGridCheck(void);
void	InitGridCheck(void);
void	MonitorBrakeCurrents(void);
void	ClearMem(unsigned int *m, unsigned int len);
int		Calibrate(int raw, unsigned int index);
int		CalToRawDC(int v, unsigned int index);
int		CalToRawAC(unsigned int v, unsigned int index);
unsigned int	SquareRoot(unsigned long x);
void			InitPowerTrack(void);
void			AIreset(void);
void			TempPowerControl(void);
void			PowerTrack(void);
void			SWWP_PowerControl(void);
unsigned int	SWWP_PowerCurve(unsigned int rpm);
void			BoostControl(void);
void			RelayControl(void);

// Temperature() defined in Thermistor.c
int		Temperature(unsigned int adval, unsigned int table);


#define ROOT2_Q12		5793
#define RECIP_ROOT2_Q12	2896	
