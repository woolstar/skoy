///////////////////////////////////////////////////////////////////////////////
// Setpoint.h
// Setpoints for Grid-Connect Inverter
///////////////////////////////////////////////////////////////////////////////
// Be sure to update Setpoint Version Number (in Fact Table) & History if this file changes!
#define SETPOINT_VERSION 1000
// Setpoint History

// V1000	08-26-06	RHW		Created Split Setpoint Tables & enum members

///////////////////////////////////////////////////////////////////////////////
// The Magic Number is a value in the Factory Setpoint Table.
// It is unique to a set of versions of code.
// The program will not run unless the Magic Number Matches
#define MAGIC_VALUE		0x4FEF
#define TC_R2P_SIZE		41	// Power+1 for CRC
#define TC_T2S_SIZE		11	// Scale & Shift +1 for CRC
#define TC_W2T_SIZE		11	// TSR Max +1 for CRC

	///////////////////////////////////////////////////////////////////////////////
// Index definition for Setpoint Tables
enum SPTable	{
sptOWNER,
sptINSTALLER,
sptTECH,
sptGRID,
sptCALIB,
sptFACT,
altPOWER,
altSCALE,
altSHIFT,
altMAX_TSR,
N_SP_TABLES
};

///////////////////////////////////////////////////////////////////////////////
// Setpoint Table Item Definitions (enums)
// Setpoint Member Names are prefixed by a code so that usage with the correct
// SP table can be checked with a global text search
///////////////////////////////////////////////////////////////////////////////

// Owner
enum OSP_Num {
osp_CRC,	// CRC for Table
osp_OWNER_PASSWORD,	// See Access.c for usage
osp_PRIVACY,	// See Access.c for usage
osp_ALT_PQUIET,	// Max Power in Quiet Mode
osp_TABLE_SIZE	 // Size of Cal Table
};

// Installer
enum ISP_Num {
isp_CRC,	// CRC for Table
isp_VAC_PHASES,	// 1 = Single phase - L2 is neutral, 2 = split phase (eg 120/240), 3 = three phase l-l (eg 120/208)
isp_GRID_IMPEDANCE,	// in milliohms
isp_COMM_GROUP, // Freq Hop Comm Group. Default 1, Production >199.
isp_ALTITUDE,	
isp_DATALOG_PERIOD,
isp_ISLAND_LOG_LEVEL,	
isp_TABLE_SIZE	 // Size of Cal Table
};

// Tech
enum TSP_Num {
tsp_CRC,	// CRC for Table
tsp_BG_TASK_CONTROL,
tsp_SAN_CHECK_CONTROL,	
tsp_TABLE_SIZE	 // Size of Cal Table
};

// Grid or Generator Setpoints
enum GSP_Num {
gsp_CRC,	// CRC for Table
// Voltage
gsp_VAC_MIN_STOP,	
gsp_VAC_MIN_QSTOP,	
gsp_VAC_MIN_START,	
gsp_VAC_MAX_STOP,	
gsp_VAC_MAX_QSTOP,	
gsp_VAC_MAX_START,	
gsp_VAC_STOP_TIME_LOW,	// Low voltage slow trip - in cycles
gsp_VAC_STOP_TIME_HIGH,	// High voltage slow trip - in cycles
gsp_VAC_QSTOP_TIME,	// Very high or very low trip - in cycles
gsp_VAC_PKMAX,
// Frequency	
gsp_FREQ_MIN_STOP,	
gsp_FREQ_MIN_START,	
gsp_FREQ_MAX_STOP,	
gsp_FREQ_MAX_START,	
gsp_FREQ_STOP_TIME,	// in cycles
// Restart Time
gsp_GRID_LONGWAIT,	// in seconds
// Anti-Islanding	
gsp_AI_GAIN,	// zero is off, (nom. a value of 128 == gain of 2)
gsp_AI_RESET,	// shift right count for cum ai power if voltage goes up. Nom = 2 (div by 4)
// DPLL
gsp_DPLL_LOCK_LIMIT,	
gsp_DPLL_PROP,	
gsp_DPLL_INTEG,	
gsp_TABLE_SIZE	 // Size of Cal Table
};

// Calibration
enum CSP_Num {
csp_CRC,	// CRC for Table
csp_CAL_VIN,	
csp_CAL_IIN,	
csp_CAL_VDCL,	
csp_CAL_VLINE,	
csp_CAL_VNEUT,	
csp_CAL_IOUT,	
csp_ZERO_VALT,
csp_AD_ZERO,	
csp_SERIAL_NUMBER_LO,	//  Also Inverter Comm Address
csp_SERIAL_NUMBER_HI,	
// Inverter Control
csp_KTL,	// Period/Inductance const.
csp_KVDC,	// VDC to VAC equalizer
csp_INIT_REF_PHASE,
// DC Offset Just In Case
csp_DC_OFFSET,
csp_DC_OFFSET_TEMPCO,
csp_TABLE_SIZE	 // Size of Cal Table
};

// Factory
enum FSP_Num {
// Version
fsp_CRC,	// CRC for Table
fsp_SP_FILE_VERSION,
fsp_MAGIC_NUM,	
// Control	
fsp_AUTOMASK, // 3	
fsp_PWRUP_ENABLE,	
fsp_BRAKE_TEST,
// Alternator	
fsp_ALT_RPM_START,	// Start limits
fsp_ALT_RPM_STOP,	// Stop limits
fsp_ALT_RPM_MAX,	// RPM shutdown limit
fsp_ALT_PNOM,		// Nominal inverter power, W
fsp_ALT_PMAX,		// Maximum (peak) inverter power, W (10)
	
fsp_ALT_TSR_MIN,	// Desired TSR lower bound; LSB=0.01
fsp_ALT_TSR_MAX,	// Desired TSR upper bound; LSB=0.01
fsp_ALT_TSR_INIT,	// TSR Startup Value; LSB=0.01
fsp_ALT_TSR_OVERSPEED_DECR, // Amount to decrease if overspeed fault; LSB=0.01
fsp_ALT_TSR_INCR, // Amount to decrease if overspeed fault; LSB=0.01
fsp_ALT_TSR_DECR, // Amount to raise and lower per iteration; LSB=0.01

fsp_ALT_RAMP_START,	// RPM of beginning of steep ramp
fsp_ALT_RAMP_SLOPE,	// Ramp slope in watts per RPM

fsp_ALT_N_POLES,	// Number of alternator poles
fsp_ALT_ROTOR_DIAM,	// Rotor diameter; LSB=0.1m (20)
fsp_ALT_RPM_V_CONST,	// Convert RPM to alt voltage (Q8)
fsp_ALT_POWER_CURVE_SCALE,	
fsp_ALT_BRAKE_DELAY_CYCLES,	
fsp_ALT_OVERSPEED_WAIT,
fsp_ALT_HIGH_WIND_LIMIT,
fsp_ALT_HIGH_WIND_WAIT,
// Boost Converter	
fsp_BOOST_FF,	// DC link V compensator feedforward
fsp_BOOST_PROP,	// DC link V compensator proportional
fsp_BOOST_INT,	// DC link V compensator integral
fsp_BOOST_DIFF,	// DC link V compensator differential (30)
// DC Link Control
fsp_VDCL_LOWLIM,	// Low limit
fsp_VDCL_HIGHLIM,	// Panic hi limit
fsp_VDCL_MULT,	// Operating setpoint (33)
fsp_VDCL_FILTER_INC,	// Set filter higher by this
// Thermal
fsp_TEMP_RISE_SQUARE,	
fsp_THERM_RESP_SECS,	
fsp_BACKOFF_TEMP,	
fsp_BACKOFF_RATE,
fsp_SHUTDOWN_TEMP,	
fsp_TABLE_SIZE	 // Size of Cal Table (40)
};


#ifdef _alloc_Setpoint

///////////////////////////////////////////////////////////////////////////////
// Allocate Actual Tables
///////////////////////////////////////////////////////////////////////////////
// Setpoints
unsigned int OwnerSP[osp_TABLE_SIZE];
unsigned int InstallerSP[isp_TABLE_SIZE];
unsigned int TechSP[tsp_TABLE_SIZE];
unsigned int GridSP[gsp_TABLE_SIZE];
unsigned int CalibSP[csp_TABLE_SIZE];
unsigned int FactSP[fsp_TABLE_SIZE];

// Alternator Control
unsigned int	RPMtoPower[TC_R2P_SIZE];	// RPM to power lookup table
												// index=10 RPM; value LSB=1W												

unsigned int	TSRtoScale[TC_T2S_SIZE];	// Desired TSR to power table scale factor // EEE Not Signed?
												// index=1 TSR; Value is scale factor x 256

int				TSRtoShift[TC_T2S_SIZE];	// Desired TSR to power table RPM shift value
												// index=1 TSR; Value is signed RPM offset
												
unsigned int	WindToMaxTSR[TC_W2T_SIZE];	// Wind speed to max-allowed TSR table

///////////////////////////////////////////////////////////////////////////////
// Table Sizes & Offsets
///////////////////////////////////////////////////////////////////////////////
const unsigned int SP_Table_Length[N_SP_TABLES] = {
osp_TABLE_SIZE, // Owner
isp_TABLE_SIZE, // Installer
tsp_TABLE_SIZE, // Tech
gsp_TABLE_SIZE, // Grid
csp_TABLE_SIZE, // Calib
fsp_TABLE_SIZE,  // Factory
sizeof(RPMtoPower),
sizeof(TSRtoScale),
sizeof(TSRtoShift),
sizeof(WindToMaxTSR)
};

#define N_SETPOINTS osp_TABLE_SIZE+isp_TABLE_SIZE+tsp_TABLE_SIZE+gsp_TABLE_SIZE+csp_TABLE_SIZE+fsp_TABLE_SIZE;

// These two arrays contain the addresses of the Setpoint Tables and Default Setpoint Tables
// Even with a const qualifier, the SP address and Default SP Address go to RAM
// as the addresses are not fixed until link time
unsigned int * SP_Table_Address[N_SP_TABLES] = {
OwnerSP,
InstallerSP,
TechSP,
GridSP,
CalibSP,
FactSP,
RPMtoPower,
TSRtoScale,
(unsigned int*)TSRtoShift,
WindToMaxTSR
};
extern unsigned int	RPMtoPower[TC_R2P_SIZE];	// RPM to power lookup table												
extern unsigned int	TSRtoScale[TC_T2S_SIZE];	// Desired TSR to power table scale factor // EEE Not Signed?
extern int			TSRtoShift[TC_T2S_SIZE];	// Desired TSR to power table RPM shift value
extern unsigned int	WindToMaxTSR[TC_W2T_SIZE];	// Wind speed to max-allowed TSR table


///////////////////////////////////////////////////////////////////////////////
// Default Table Definitions
///////////////////////////////////////////////////////////////////////////////
// Owner
const unsigned int OwnerSPDefault[] = {
0,		// osp_CRC
0,		// osp_OWNER_PASSWORD
0,		// osp_PRIVACY
1500	// osp_ALT_PQUIET
};

// Installer
const unsigned int InstallerSPDefault[] = {
0,		// isp_CRC
2,		// isp_VAC_PHASES
0,		// isp_GRID_IMPEDANCE
1,  	// isp_COMM_GROUP, // Freq Hop Comm Group. Default 1, Production >199.
1000,	// isp_ALTITUDE - METERS
100		// isp_ISLAND_LOG_LEVEL // Watts of power reduction in Island Code
};

// Tech
const unsigned int TechSPDefault[] = {
0,		// tsp_CRC
0x1f,	// tsp_BG_TASK_CONTROL
0		// tsp_SAN_CHECK_CONTROL (Sanity Check Control)
};

// Grid/Generator
const unsigned int GridSPDefault[] = {
0,		// gsp_CRC
1056,	// gsp_VAC_MIN_STOP
600,	// gsp_VAC_MIN_QSTOP
1066,	// gsp_VAC_MIN_START
1320,	// gsp_VAC_MAX_STOP
1440,	// gsp_VAC_MAX_QSTOP
1270,	// gsp_VAC_MAX_START
90,		// gsp_VAC_STOP_TIME_LOW
45,		// gsp_VAC_STOP_TIME_HIGH
7,		// gsp_VAC_QSTOP_TIME
3750,	// gsp_VAC_PKMAX
5930,	// gsp_FREQ_MIN_STOP
5940,	// gsp_FREQ_MIN_START
6050,	// gsp_FREQ_MAX_STOP
6040,	// gsp_FREQ_MAX_START
6,		// gsp_FREQ_STOP_TIME
10,		// gsp_GRID_LONGWAIT
128,	// gsp_AI_GAIN
2,		// gsp_AI_RESET
800,	// gsp_DPLL_LOCK_LIMIT
100,	// gsp_DPLL_PROP
50		// gsp_DPLL_INTEG
};

// Calib
const unsigned int CalibSPDefault[] = {
0,		// csp_CRC
1155,	// csp_CAL_VIN
900,	// csp_CAL_IIN
1155,	// csp_CAL_VDCL
9230,	// csp_CAL_VLINE
9200,	// csp_CAL_VNEUT
4565,	// csp_CAL_IOUT - was 4820
522,	// csp_ZERO_VALT
0,		// csp_AD_ZERO
-1,		// csp_SERIAL_NUMBER_LO
-1,		// csp_SERIAL_NUMBER_HI
// Inverter Control
1300,	// csp_KTL,	// Period/Inductance const. (11)
8192,	// csp_KVDC,	// VDC to VAC equalizer
25,		// csp_INIT_REF_PHASE,
// DC Offset Just In Case
0,		// csp_DC_OFFSET, (14)
0,		// csp_DC_OFFSET_TEMPCO,

};

// Factory
//////////////////////////
// Config (SP9, AUTOMASK):
// Set SP 9 to 0x13F = 319 = auto Brake,SEQ,DME,INV,CMC,Boost for Dyno
// Set SP 9 to 0x33f = 831 dec. = auto Stall,Brake,SEQ,DME,INV,CMC,Boost for normal wind turbine
const unsigned int FactSPDefault[] = {
-1,					// fsp_CRC - needs to be non zero else CRC checking is disabled!
SETPOINT_VERSION,	// fsp_SP_FILE_VERSION
MAGIC_VALUE,		// fsp_MAGIC_NUM
831,	// fsp_AUTOMASK
1,		// fsp_PWRUP_ENABLE
0,		// fsp_BRAKE_TEST
120,	// fsp_ALT_RPM_START
60,		// fsp_ALT_RPM_STOP
360,	// fsp_ALT_RPM_MAX
2400,	// fsp_ALT_PNOM
3600,	// fsp_ALT_PMAX (10)
50,		// fsp_ALT_TSR_MIN,	// Desired TSR lower bound; LSB=0.01
700,	// fsp_ALT_TSR_MAX,	// Desired TSR upper bound; LSB=0.01
500,	// fsp_ALT_TSR_INIT,	// TSR Startup Value; LSB=0.01
200,	// fsp_ALT_TSR_OVERSPEED_DECR, // Amount to decrease if overspeed fault; LSB=0.01
1,		// fsp_ALT_TSR_INCR, // Amount to decrease if overspeed fault; LSB=0.01
1,		// fsp_ALT_TSR_DECR, // Amount to raise and lower per iteration; LSB=0.01
340,	// fsp_ALT_RAMP_START,	// RPM of beginning of steep ramp
120,	// fsp_ALT_RAMP_SLOPE,	// Ramp slope in watts per RPM
42,		// fsp_ALT_N_POLES
37,		// fsp_ALT_ROTOR_DIAM,	// Rotor diameter; LSB=0.1m (20) // eee this was 370(!)
150,	// fsp_ALT_RPM_V_CONST (20)
256,	// fsp_ALT_POWER_CURVE_SCALE
120,	// fsp_ALT_BRAKE_DELAY_CYCLES
600,	// fsp_ALT_OVERSPEED_WAIT
30,		// fsp_ALT_HIGH_WIND_LIMIT, // in M/S
3600,	// fsp_ALT_HIGH_WIND_WAIT - in seconds. 3600 = 1 hour
0,		// fsp_BOOST_FF
50,		// fsp_BOOST_PROP
90,		// fsp_BOOST_INT
90,		// fsp_BOOST_DIFF
3000,	// fsp_VDCL_LOWLIM
4350,	// fsp_VDCL_HIGHLIM
410,	// fsp_VDCL_MULT (30)
70,		// fsp_VDCL_FILTER_INC
700,	// fsp_TEMP_RISE_SQUARE
600,	// fsp_THERM_RESP_SECS
1100,	// fsp_BACKOFF_TEMP
100,	// fsp_BACKOFF_RATE
750	// fsp_SHUTDOWN_TEMP
};

#define C_R_C -1
const unsigned int	RPMToPowerDefault[] = {	// RPM to power table at sea level (40 items)
	C_R_C,
	0, 0, 0, 0, 0, 0, 0, 0, 3, 6,					// 0-90 RPM		
	16, 32, 56, 84, 113, 144, 177, 213, 252, 296,			// 100 - 190 RPM
	353, 412, 473, 542, 616, 689, 765, 844, 937, 1035,			// 200 - 290 RPM
	1153, 1288, 1457, 1705, 2026, 3070, 5481, 6991, 8000, 8000};	// 300 - 390 RPM

const unsigned int	TSRtoScaleDefault[] = {			// TSR to Scale table (10 items)
	C_R_C, 2048, 1024, 562, 499, 435, 371, 306, 242, 179, 115};	
	
const int	TSRtoShiftDefault[] = {			// TSR-to-RPM offset table (10 items)
	C_R_C, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// This is in steps of 5 m/s (0-45 m/s)	
const unsigned int	WindToMaxTSRDefault[] = {		// Wind speed to max TSR table (10 items)
	C_R_C, 680, 680, 680, 680, 500, 300, 100, 50, 0, 0};	

// This has to be a RAM table as addresses are not fixed till link time
const unsigned int* Default_SP_Table_Address[N_SP_TABLES] = {
OwnerSPDefault,
InstallerSPDefault,
TechSPDefault,
GridSPDefault,
CalibSPDefault,
FactSPDefault,
RPMToPowerDefault,
TSRtoScaleDefault,
(const unsigned int*)TSRtoShiftDefault,
WindToMaxTSRDefault
};
#else
// Turbine Control
extern unsigned int	RPMtoPower[TC_R2P_SIZE];	// RPM to power lookup table												
extern unsigned int	TSRtoScale[TC_T2S_SIZE];	// Desired TSR to power table scale factor // EEE Not Signed?
extern int			TSRtoShift[TC_T2S_SIZE];	// Desired TSR to power table RPM shift value
extern unsigned int	WindToMaxTSR[TC_W2T_SIZE];	// Wind speed to max-allowed TSR table

#endif

///////////////////////////////////////////////////////////////////////////////
// External Definitions
///////////////////////////////////////////////////////////////////////////////
void	SetSetpoint(unsigned int SPTable, unsigned int addr, unsigned int val);
unsigned int GetSetpoint(unsigned int SPTable, unsigned int addr);
void	LoadSetpointsFromFlash(void);
void	WriteSetpointsToFlash(void);
void	LoadSetpointDefaults(void);
unsigned int CalcSPCRC(unsigned int Table);
void CalcSPCRCs(void);
unsigned int SetpointTableLength(unsigned int Table);
unsigned char SPCodeLetter(unsigned int Table);
void SetpointCRCCheck(void);

// Setpoint Tables
extern unsigned int OwnerSP[osp_TABLE_SIZE];
extern unsigned int InstallerSP[isp_TABLE_SIZE];
extern unsigned int TechSP[tsp_TABLE_SIZE];
extern unsigned int GridSP[gsp_TABLE_SIZE];
extern unsigned int CalibSP[csp_TABLE_SIZE];
extern unsigned int FactSP[fsp_TABLE_SIZE];

// SP Defaults
extern const unsigned int OwnerSPDefault[];
extern const unsigned int InstallerSPDefault[];
extern const unsigned int TechSPDefault[];
extern const unsigned int GridSPDefault[];
extern const unsigned int CalibSPDefault[];
extern const unsigned int FactSPDefault[];

// SP Table Lookup
extern const unsigned int SP_Table_Length[N_SP_TABLES];
extern unsigned int* SP_Table_Address[N_SP_TABLES];
extern const unsigned int* Default_SP_Table_Address[N_SP_TABLES];

