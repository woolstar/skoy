// OpState.h
// Operating state structure.
// Note "int" changed to "short" for compatibility with windows programs

#define _alloc extern

#define OP_VERSION 200 // 2.00
// WARNING! Update Datalog.c definitions if data structure changes!!!
struct opstate_t {
	unsigned short	SoftwareRev;
	unsigned short	OPVersion;
	unsigned long	Time;				// In seconds since whenever
	unsigned long	AccWh;				// Accumulated Watt Hours
	unsigned short	Vin, Vdcl;		// LSB=0.1V
	unsigned short	Vline1,Vline2,Vrise;	// LSB=0.1V	
	unsigned short	VfrRPM;				// Min input voltage from RPM
	unsigned short	Iout;				// LSB=0.01A RMS
	short			Pout;				// 	unsigned short	Iout;				// LSB=0.01A RMS
	unsigned short	Preq;				// Requested power; LSB=1W
	unsigned short	Pmax;				// Inverter nominal output power LSB=1W
	unsigned short	LineFreq, InvFreq;	// LSB=0.01Hz
	unsigned short	CalcRline;			// Calculated Line Resistance	
	unsigned short	AltRPM;				// LSB=1 RPM
	unsigned short	WindSpeed;			// LSB = 1 m/s   TCC changed
	unsigned short	TargetTSR;			// LSB = 0.01   TCC temp use Db1
	unsigned short	TSRLimit;		// LSB = 0.01   TCC temp use Db1
	unsigned short	Bpw, LimBpw;		// Boost pulsewidth and its limit
	short			InvAmp;				// Inverter current amplitude
	short			ThsMaster,ThsSlave;			// Heatsink temps (master & slave) LSB=0.1C
	unsigned short	Thx;				// Ext temp sensor LSB=0.1C
	unsigned short	EventCount, LastEventCode, EventStatus;	// TBD
	unsigned short	TurbineStatus;		// Bit Mapped
	unsigned short	GridStatus;			// Bit Mapped
	unsigned short	SysStatus;			// System ststus bits; see below
	unsigned short	SlaveStatus;		// Slave ststus bits; see below
	unsigned short	Access;				// Access Level	
	unsigned short	Timer;				// Wait time if disabled, sec
	};

// Opstate Length is 37 ints.

// Structure array used to trace feedback operation
// There is enough room for 50 x 9 = 450 = 75 x 6 ints in Trace.	
#define NTRACE	1
struct trace_t {
unsigned short 	PresentV;
short 			VoltageDiff;
unsigned short 	VAIcount;
unsigned short	Conductance;
unsigned short	PowerShift;
unsigned short	CumPowerShift;
unsigned short	PowerSet;

/* Inverter Control Trace
	unsigned short	angle;
	short				vac, vdc;
	short				InvPw;
	short				Vacn;	// Predicted line voltage
	short				Im, Rc;	// Current meas. and target
	short				Di;		// delta-I to next sample
	short				Vinv;	// Required inverter voltage
*/
	};

#ifndef MONITOR		// Allocate only on embedded processor
_alloc volatile struct trace_t 		Trace[NTRACE];
_alloc volatile unsigned short		TraceAngle, TraceStart, TraceCount;	 
#endif

///////////////////////////////////////////////////////////////////////////////
// Bits of the System status word.  Bit 0 is LSB
#define ST_TX_LEN		2 // SIP Tx too Long
#define ST_TRAP			3

#define ST_DRIVE_OFF	5
#define ST_SLAVE_SHUT	6
#define ST_THSW_SHUT	7

#define ST_RUN			8
#define ST_DISABLED		9
#define ST_WAITING		10
#define ST_ADDR_FLAG	11

#define ST_HITEMP		12
#define ST_BACKOFF		13
#define ST_SETPOINT_MAGIC 14 // bad magic number
#define ST_SETPOINT_CRC	15 // bad CRC

#define STMASK_SETWAIT		0xD0C0 // Setpoint or Hitemp, ThermalSW, Slave
#define STMASK_DISABLE		0xD6C0 // Setpoint, Hitemp, ThermalSW, Slave
#define STMASK_OPENRLY		0xD200 // Setpoint, Hitemp or Disabled
#define STMASK_BRAKE		0xD600 // Setpoint, Hitemp, Wait or Disabled
#define SYS_EVENT_STATUS_MASK	0xF0C6

///////////////////////////////////////////////////////////////////////////////
// Bits of the Turbine Status Word. Bit 0 is LSB
#define TS_LOWSPEED	0
#define TS_BRAKING		1
#define TS_OVERSPEED	2
#define TS_NOSTALL		4

#define TS_RAMP				8
#define TS_TSR_INCR			9
#define TS_POWER_HIGH		10
#define TS_TSR_LIMIT		11
#define TS_QUIET			12

// These are handled explicitly as they are only single bits set
//#define TSMASK_DISABLE		0x0001 // low speed
//#define TURB_EVENT_STATUS_MASK	0x0004 // Overspeed

// Bits of the Grid (AC line) Status word.  Bit 0 is LSB
#define LST_L1V_LOW			0
#define LST_L1V_HIGH		1
#define LST_L2V_LOW			2
#define LST_L2V_HIGH		3

#define LST_L3V_LOW			4
#define LST_L3V_HIGH		5
#define LST_UNUSED_6		6
#define LST_PHASE_ERROR		7

#define LST_FREQ_LOW		8
#define LST_FREQ_HIGH		9
#define LST_DPLL_UNLOCK		10
#define LST_RES_COMP_HIGH	11

#define LST_RELAY_OPEN		12 // does not log
#define LST_VAI				13 // does not log


#define LSTMASK_FAULT		0x07FF
#define LSTMASK_LONGWAIT	0x03FF
#define LSTMASK_OPENRLY		0x03FF

