#ifndef	_CONST_SIP
#	define	_CONST_SIP	1

#define	COM_DTE	0x10

#define	SIP_HEADER_SZ	9

/** SIP devices **/
#define SIP_DEVICE_BROADCAST        0x00 //All devices
#define SIP_DEVICE_TURBINE          0x0A //Inverter
#define SIP_DEVICE_BATTERY_MON      0x14 //Battery monitor
#define SIP_DEVICE_HOUSE_MON        0x1E //House monitor
#define SIP_DEVICE_UPTOWER          0x5A //Uptower RF board (beemup)
#define SIP_DEVICE_DOWNTOWER        0x5B //Downtower RF board (beemer)
#define SIP_DEVICE_REPEATER         0x5D //Repeater
#define SIP_DEVICE_INV_BOOTLOADER   0xBB //Inverter in bootloader mode

#define	SIP_ACCESSLEVEL		0x7002

/** Inverter SIP commands **/
#define SIPCMD_STAT			0x0500
#define	RF_RAWSEND			0x0a11

/** Common SIP commands **/
#define SIPCMD_ECHO			0x0A00
#define SIPCMD_PING			0x0A00
#define	SIPCMD_RECORDSN		0x0A05
#define SIPCMD_PEEK			0x0A06

#define	SIPCMD_RESET		0xFFFF

#define	SIPSUP_SET_SITEKEY	0x0227
#define	SIPSUP_RESET_SITEKEY	0x0228
#define	SIPSUP_RESTORE_SITEKEY	0x0229

#define	SIPGET_UPTIME		0x0301
#define	SIPGET_VERSION		0x0302
#define SIPGET_CHANNEL		0x0A01
#define SIPGET_SN			0x0A03

#define	SIPBOOT_JUMP	0x0401
#define	SIPBOOT_RUN		0x0402
#define	SIPBOOT_PROG	0x0403

#define SIPBATT_VOLT_RAW	0x0380
#define	SIPBATT_VOLT_FILTERED	0x0381
#define	SIPBATT_BOUND		0x0382
#define	SIPBATT_CONFIG		0x0383
#define	SIPBATT_REGULATE	0x0387
#define SIPBATT_INFO		0x0388

#define	SIPSERX_FAST		0x0601
#define	SIPSERX_SLOW		0x0602

#define SIPSET_CHANNEL		0x0A02
#define SIPSET_SN			0x0A04

#define	EEPARAM_GET			0x0b00
#define EE_PREF_CLEAR		0x0B01
#define	EEPAGE_LOAD			0x0b10
#define	EEPAGE_STORE		0x0b11
#define	EEPAGE_READ			0x0b12
#define	EEPAGE_READSEG		0x0b13
#define EEPAGE_LOADREAD     0x0b14
#define	EEPAGE_WRITESEG		0x0b15
#define	EEPAGE_ERBURN		0x0b18
#define EEPAGE_QUADBURN	0x0b1d

#define	RF_ALLOFF		0x0c00
#define	RF_ALLON		0x0c01

#define	SIP_DTOBOOT		0x0003


// Product Information
#define ccGET_MANUFACTURER_NAME_STRING          0X0100
#define ccGET_PRODUCT_NAME_STRING               0X0101
#define ccGET_MODEL_NUMBER_STRING               0X0103
#define ccGET_SN_NUMBER_STRING                  0X0104
#define ccGET_SOFTWARE_VERSION_STRING           0X0105
#define ccGET_PROTOCOL_VERSION_STRING           0X0106
#define ccGET_SERIAL_NUMBER                     0x0107
#define ccGET_VERSION_AND_SP_CRCS               0x0108

// Revision Tracking
#define ccGET_HARDWARE_REVISION_STRING          0X0110
#define ccGET_SOFTWARE_SUBREV_STRING            0X0111

// About the unit
#define ccGET_WHAT_AM_I_STRING                  0X0150 
#define ccGET_GET_WHAT_AM_I_CODE                0X0151 
#define ccVOLTAGE_POWER_RATING                  0X0152
#define ccGET_UNITS_SCALING                     0X0160

// Addressing
#define ccADDRESS_FLAG_ENABLE_BY_MANUFACTURER_DATA  0X0200
#define ccCONDITIONAL_SET_ADDRESS               0X0201
#define ccADDRESS_FLAG_SET                      0X0202 // SIP32
#define ccCOND_GET_MANUF_DATA                   0X0203
#define ccCOND_GET_MANUF_DATA_WITH_DELAY        0X0204
#define ccUNIT_IDENTIFICATION                   0X0220
#define ccSET_SERIAL_NUMBER                     0x0221 // SIP32
#define ccCOND_SEND_SN_DELAY                    0x0222 // SIP32 Conditional Send Serial Number with Delay

#define ccGET_REMOTE_TIMEOUT                    0X0225
#define ccSET_REMOTE_TIMEOUT                    0X0226

#define ccSET_SITE_KEY                          0X0227
#define ccRESET_SITE_KEY                        0X0228
#define ccRESTORE_SITE_KEY                      0X0229

// Master Control
#define ccMASTER_ENABLE                         0X0230
#define ccREPORT_MASTER_ENABLE_STATE            0X0231
#define ccMASTER_HELLO                          0X0232

// Event Buffer
#define ccGET_EVENT_BUFFER                      0x0033

// Date and Time
#define ccGET_DATE_TIME                         0X0300
#define ccSET_DATE_TIME                         0X0301
#define ccGET_DATE                              0X0311
#define ccSET_DATE                              0X0312
#define ccGET_TIME                              0X0320
#define ccSET_TIME                              0X0321

// Data Retrieval
#define ccGET_MAIN_STATUS                       0X0500

// Main Inverter Control
#define ccMAIN_ON_OFF                           0X4200
#define ccQUIET_ON_OFF                          0X4201
#define ccRESET_GRID_TIMER                      0X4202

// Battery Monitor Control
#define ccSET_POWER_PERCENT                     0x4300
#define ccGET_BATMON_INFO                       0x4301

// Inverter system manual test commands
#define ccTEST_DME      0x4400
#define ccTEST_ENA      0x4401
#define ccTEST_FAN      0x4403
#define ccTEST_RELAY    0x4404
#define ccTEST_INVAMP   0x4410
#define ccTEST_AUXAMP   0x4411
#define ccTEST_FLASH    0x4412 // test FLASH and commands
#define ccSTALL_ON_OFF  0x4415
#define ccSET_TSR       0x4416
#define ccSET_POWER     0x4417
#define ccSET_RPM       0x4418

// Comm
#define ccGET_COMM_ERROR_COUNTERS               0X05F0

// Commands 0x10nn are not used as they cause a DLE stuff (inefficient)
// Data Log
#define ccGET_DATA_LOG_TYPE                     0X2000
#define ccGET_DATA_LOG_POINTERS                 0X2001
#define ccGET_DATA_LOG_TIME_STAMP               0X2100
#define ccGET_LAST_DATA_LOG_RECORD              0X2200
#define ccGET_DATA_LOG_RECORD_N                 0X2300
#define ccGET_N_DATA_LOG_RECORDS                0X2400
#define ccGET_LAST_N_DATA_LOG_RECORDS           0X2500
#define ccCLEAR_KWH                             0x2600
#define ccGET_DAY_DATA                          0x2700
#define ccSAVE_15MIN_DATA                       0x2780
#define ccGET_POWER_CURVE                       0x2800
#define ccCLEAR_POWER_CURVE                     0x2900

// Event Log
#define ccGET_EVENT_LOG_TYPE                    0X3000
#define ccGET_EVENT_LOG_POINTERS                0X3001
#define ccSET_EVENT_POINTERS                    0X3002
#define ccGET_EVENT_LOG_TIME_STAMP              0X3100
#define ccGET_LAST_EVENT_LOG_RECORD             0X3200
#define ccGET_EVENT_LOG_RECORD_N                0X3300
#define ccGET_N_EVENT_LOG_RECORDS               0X3400
#define ccGET_LAST_N_EVENT_LOG_RECORDS          0X3500
#define ccMAKE_TEST_EVENT                       0x3600

// Memory
#define ccGET_MEMORY_ADDRESS_SIZE               0X5000
#define ccMEMORY_READ_WORD                      0X5001
#define ccMEMORY_READ_STRUCT                    0X5002
#define ccMEMORY_READ_WORD_LIST                 0X5003
#define ccGET_CS_INT                            0X5004
#define ccGET_CS_LONG                           0X5005
#define ccGET_CS_LEN                            0X5006
#define ccGET_OP_INT                            0X5007
#define ccGET_OP_LONG                           0X5008
#define ccGET_OP_LEN                            0X5009
#define ccMEMORY_WRITE_STRUCT                   0X5011
#define ccSTART_TRACE                           0x5015
#define ccGET_TRACE                             0x5016

#define ccGET_SLOP_INT                          0X5027
#define ccGET_SLOP_LONG                         0X5028
#define ccGET_SLOP_LEN                          0X5029

#define ccGET_FLASH_DATA                        0X5030
#define ccCLEAR_FLASH_PAGE                      0X5031

// Setpoints
#define ccGET_SETPOINT_INFO                     0X5800
#define ccGET_INFO_FOR_SETPOINT_N               0X5801
#define ccGET_SETPOINT_VALUE                    0X5811
#define ccSET_SETPOINT_VALUE                    0X5812
#define ccWRITE_SETPOINTS_TO_NVM                0X5820
#define ccREAD_SETPOINTS_FROM_NVM               0X5821
#define ccWRITE_DEFAULT_SETPOINTS               0X5822
#define ccCALC_SETPOINT_CRC                     0x5823
#define ccGET_SETPOINT_TABLE                    0X5824
#define ccSET_SETPOINT_TABLE                    0X5825

// Security
#define ccGET_ACCESS_LEVEL                      0X7000
#define ccSET_ACCESS_LEVEL                      0X7001
#define ccGET_SECURITY_CHALLENGE                0X7002 // SIP32
#define ccGET_SECURITY_CHALLENGE_DELAY          0X7003 // SIP32
#define ccSET_OWNER_PASSWORD                    0x7004 // SIP32

// Manufacturing
#define ccGET_MFR_DATA                          0X7100
#define ccSET_MFR_DATA                          0X7101

// RF/Net
#define ccGET_RF_SIGNAL_STRENGTH                0X7500 // SIP32
#define ccNET_TRACE                             0X7501 // SIP32
#define ccNET_PROBE                             0X7502 // SIP32
#define ccREPEATER_ENABLE                       0X7503 // SIP32

// Boot Loader
#define ccBOOT_Init                     0x8100
#define ccBOOT_SAVE_SEGMENT             0x8101 // depricated
#define ccBOOT_SAVE_FILLED_SEGMENT      0x8102 // depricated
#define ccBOOT_GET_BUFFER_CRC           0x8103
#define ccBOOT_GET_PAGE_CRC             0x8104 // depricated
#define ccBOOT_GET_IMAGE_CRC            0x8105
#define ccBOOT_LOAD_PROGRAM             0x8106 
#define ccBOOT_RESET                    0x8107
#define ccBOOT_STATUS                   0x8108
#define ccBOOT_PCM_SHUTDOWN             0x8109

#define ccSET_BAUD                      0x810A // depricated
#define ccSET_COMM_DELAYS               0x810B // future

#define ccBOOT_CLEAR_RESTART			0x810C

// New Commands
#define ccBOOT_SAVE_BUFFER				0x8201
#define ccBOOT_FILL_BUFFER				0x8202
#define ccBOOT_READ_BUFFER				0x8203
#define ccBOOT_BUFFER_CRC				0x8204
#define ccBOOT_SAVE_PAGE				0x8205
#define ccBOOT_READ_PAGE				0x8206


// Index definition for Setpoint Tables
enum SPTable    {
sptOWNER,
sptINSTALLER,
sptTECH,
sptGRID,
sptCALIB,
sptFACT,
N_BASIC_TABLES,
altPOWER = N_BASIC_TABLES,
altSCALE,
altSHIFT,
altMAX_TSR,
N_SP_TABLES
};

// Owner
enum OSP_Num {
osp_CRC,    // CRC for Table
osp_SITE_KEY_LO, // Site Password - default = 0 has no effect
osp_SITE_KEY_HI, // Site Passwrod Hi word (total 32 bits)
osp_ALT_PQUIET, // Max Power in Quiet Mode
osp_TABLE_SIZE   // Size of Cal Table
};

// Installer
enum ISP_Num {
isp_CRC,    // CRC for Table
isp_VAC_PHASES, // 1 = Single phase - L2 is neutral, 2 = split phase (eg 120/240), 3 = three phase l-l (eg 120/208)
isp_GRID_IMPEDANCE, // in milliohms
isp_ALTITUDE,
isp_DATALOG_PERIOD,
isp_ISLAND_LOG_LEVEL,
isp_BATMON_ID, // ID of battery monitor
isp_BATMON_TIMEOUT, // seconds  
isp_TABLE_SIZE   // Size of Cal Table
};

// Tech
enum TSP_Num {
tsp_CRC,    // CRC for Table
tsp_BG_TASK_CONTROL,
tsp_CHECK_CONTROL,
tsp_TABLE_SIZE   // Size of Cal Table
};

// Grid or Generator Setpoints
enum GSP_Num {
gsp_CRC,    // CRC for Table
// Voltage
gsp_VAC_MIN_STOP,
gsp_VAC_MIN_QSTOP,
gsp_VAC_MIN_START,
gsp_VAC_MAX_STOP,
gsp_VAC_MAX_QSTOP,
gsp_VAC_MAX_START,
gsp_VAC_STOP_TIME_LOW,  // Low voltage slow trip - in cycles
gsp_VAC_STOP_TIME_HIGH, // High voltage slow trip - in cycles
gsp_VAC_QSTOP_TIME, // Very high or very low trip - in cycles
gsp_VAC_PKMAX,
// Frequency    
gsp_FREQ_MIN_STOP,
gsp_FREQ_MIN_START,
gsp_FREQ_MAX_STOP,
gsp_FREQ_MAX_START,
gsp_FREQ_STOP_TIME, // in cycles
// Restart Time
gsp_GRID_LONGWAIT,  // in seconds
// Anti-Islanding   
gsp_AI_GAIN,    // zero is off, (nom. a value of 128 == gain of 2)
gsp_AI_RESET,   // shift right count for cum ai power if voltage goes up. Nom = 2 (div by 4)
// DPLL
gsp_DPLL_LOCK_LIMIT,
gsp_DPLL_PROP,
gsp_DPLL_INTEG,
gsp_TABLE_SIZE   // Size of Cal Table
};

// Calibration
enum CSP_Num {
csp_CRC,    // CRC for Table
csp_CAL_VIN,
csp_CAL_IIN, // not used at present (SWWP) - place holder for future    
csp_CAL_VDCL,
csp_CAL_VLINE,
csp_CAL_VNEUT,
csp_CAL_IOUT,
csp_ZERO_VALT,
csp_AD_ZERO,
csp_SERIAL_NUMBER_LO,   //  Also Inverter Comm Address
csp_SERIAL_NUMBER_HI,
// Inverter Control
csp_KTL,    // Period/Inductance const.
csp_KVDC,   // VDC to VAC equalizer
csp_INIT_REF_PHASE,
// DC Offset Just In Case
csp_DC_OFFSET,
csp_DC_OFFSET_TEMPCO,
csp_TABLE_SIZE   // Size of Cal Table
};

// Factory
enum FSP_Num {
// Version
fsp_CRC,    // CRC for Table
fsp_SP_FILE_VERSION,
fsp_MAGIC_NUM,
// Control  
fsp_AUTOMASK, // 3  
fsp_PWRUP_ENABLE,
fsp_BRAKE_TEST,
// Alternator   
fsp_ALT_RPM_START,  // Start limits
fsp_ALT_RPM_STOP,   // Stop limits
fsp_ALT_RPM_MAX,    // RPM shutdown limit
fsp_ALT_PNOM,       // Nominal inverter power, W
fsp_ALT_PMAX,       // Maximum (peak) inverter power, W (10)

fsp_ALT_TSR_MIN,    // Desired TSR lower bound; LSB=0.01
fsp_ALT_TSR_MAX,    // Desired TSR upper bound; LSB=0.01
fsp_ALT_TSR_INIT,   // TSR Startup Value; LSB=0.01
fsp_ALT_TSR_OVERSPEED_DECR, // Amount to decrease if overspeed fault; LSB=0.01
fsp_ALT_TSR_INCR, // Amount to decrease if overspeed fault; LSB=0.001
fsp_ALT_TSR_DECR, // Amount to raise and lower per iteration; LSB=0.001

fsp_ALT_RAMP_START, // RPM of beginning of steep ramp
fsp_ALT_RAMP_SLOPE, // Ramp slope in watts per RPM

fsp_ALT_RPM_CONTROL,    // RPM above which TSR is lowered
fsp_ALT_TSR_INC_DELAY,  // Delay in seconds before allowing TSR to rise (20)

fsp_ALT_N_POLES,    // Number of alternator poles
fsp_ALT_ROTOR_DIAM, // Rotor diameter; LSB=0.1m
fsp_ALT_RPM_V_CONST,    // Convert RPM to alt voltage (Q8)
fsp_ALT_POWER_CURVE_SCALE,
fsp_ALT_BRAKE_DELAY_CYCLES,
fsp_ALT_OVERSPEED_WAIT,
fsp_ALT_HIGH_WIND_LIMIT,
fsp_ALT_HIGH_WIND_WAIT,
// Boost Converter  
fsp_BOOST_FF,   // DC link V compensator feedforward
fsp_BOOST_PROP, // DC link V compensator proportional (30)
fsp_BOOST_INT,  // DC link V compensator integral
fsp_BOOST_DIFF, // DC link V compensator differential
// DC Link Control
fsp_VDCL_LOWLIM,    // Low limit
fsp_VDCL_HIGHLIM,   // Panic hi limit
fsp_VDCL_MULT,  // Operating setpoint (35)
fsp_VDCL_FILTER_INC,    // Set filter higher by this
// Thermal
fsp_TEMP_RISE_SQUARE,
fsp_THERM_RESP_SECS,
fsp_BACKOFF_TEMP,
fsp_BACKOFF_RATE,
fsp_SHUTDOWN_TEMP,
fsp_TABLE_SIZE   // Size of Fact Table (42)
};

#endif

