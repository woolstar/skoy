// SlaveOpState.h
// Slave Operating state structure; passed from slave to master.
// Note "int" changed to "short" for compatibility with windows programs

#define SOP_VERSION 100 // 1.00
struct slaveopstate_t {
	unsigned short	SoftwareRev;
	unsigned short	SLOPVersion;
	unsigned short	Vdcl;		// LSB=0.1V
	unsigned short	Vline1,Vline2,Vrise;	// LSB=0.1V	
	unsigned short	Iout;				// LSB=0.01A RMS
	unsigned short	LineFreq, InvFreq;	// LSB=0.01Hz
	short			Ths;	
	unsigned short	SlaveStatus;		// Bit Mapped
	unsigned short	GridStatus;			// Bit Mapped
	unsigned short	Timer;				// Wait time if should be disabled, sec
	};

// SlaveOpState Length is 13 ints.


//#ifndef MONITOR		// Allocate only on embedded processor
extern volatile struct slaveopstate_t 	SLOP; 
//#endif
// Bits of the Slave Line Status word.  Bit 0 is LSB
#define S_ST_IOUT_ERROR		0
#define S_ST_THS_ERROR		1
#define S_ST_NO_COMM		15

// Bits of the Slave Line (AC Grid) Status word.  Bit 0 is LSB
#define SLST_L1V_LOW		0
#define SLST_L1V_HIGH		1
#define SLST_L2V_LOW		2
#define SLST_L2V_HIGH		3

#define SLST_L3V_LOW		4
#define SLST_L3V_HIGH		5
#define SLST_UNUSED_6		6
#define SLST_PHASE_ERROR	7

#define SLST_FREQ_LOW		8
#define SLST_FREQ_HIGH		9

#define SLST_DPLL_UNLOCK	10
#define SLST_RELAY_OPEN		12


#define SLSTMASK_FAULT		0x07FF
#define SLSTMASK_LONGWAIT	0x03FF
#define SLSTMASK_OPENRLY	0x03FF
//#endif
