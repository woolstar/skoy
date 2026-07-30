// SIP_Commands_SWWP.h
// Command codes for SWWP Inverter

// Product Information
#define ccGET_MANUFACTURER_NAME_STRING				0X0100
#define ccGET_PRODUCT_NAME_STRING					0X0101
#define ccGET_MODEL_NUMBER_STRING					0X0103
#define ccGET_SN_NUMBER_STRING					0X0104
#define ccGET_SOFTWARE_VERSION_STRING				0X0105
#define ccGET_PROTOCOL_VERSION_STRING				0X0106
#define ccGET_SERIAL_NUMBER						0x0107

// Revision Tracking
#define ccGET_HARDWARE_REVISION_STRING				0X0110
#define ccGET_SOFTWARE_SUBREV_STRING				0X0111

// About the unit
#define ccGET_WHAT_AM_I_STRING					0X0150
#define ccGET_GET_WHAT_AM_I_CODE					0X0151
#define ccVOLTAGE_POWER_RATING					0X0152
#define ccGET_UNITS_SCALING						0X0160

// Addressing
#define ccADDRESS_FLAG_ENABLE_BY_MANUFACTURER_DATA	0X0200
#define ccCONDITIONAL_SET_ADDRESS					0X0201
#define ccADDRESS_FLAG_SET						0X0202 // SIP32
#define ccCOND_GET_MANUF_DATA						0X0203
#define ccCOND_GET_MANUF_DATA_WITH_DELAY			0X0204
#define ccUNIT_IDENTIFICATION						0X0220
#define ccSET_SERIAL_NUMBER						0x0221 // SIP32
#define ccCOND_SEND_SN_DELAY						0x0222// SIP32 Conditional Send Serial Number with Delay

#define ccGET_REMOTE_TIMEOUT						0X0225
#define ccSET_REMOTE_TIMEOUT						0X0226

#define ccSET_KEY								0x0227	//JDF Added (6/29/2008)
#define ccRESET_KEY								0X0228	//JDF Added (6/28/2008)

// Master Control
#define ccMASTER_ENABLE							0X0230
#define ccREPORT_MASTER_ENABLE_STATE				0X0231
#define ccMASTER_HELLO							0X0232

// Date and Time
#define ccGET_DATE_TIME							0X0300
#define ccSET_DATE_TIME							0X0301
#define ccGET_DATE								0X0311
#define ccSET_DATE								0X0312
#define ccGET_TIME								0X0320
#define ccSET_TIME								0X0321

// Data Retrieval
#define ccGET_MAIN_STATUS						0X0500

// Main Inverter Control
#define ccMAIN_ON_OFF							0X4200
#define ccQUIET_ON_OFF							0X4201
#define ccRESET_GRID_TIMER						0X4202

// Inverter system manual test commands
#define	ccTEST_DME		0x4400
#define	ccTEST_ENA		0x4401
#define	ccTEST_FAN		0x4403
#define	ccTEST_RELAY		0x4404
#define	ccTEST_INVAMP		0x4410
#define	ccTEST_AUXAMP		0x4411
#define ccTEST_FLASH		0x4412 // test FLASH and commands
#define	ccSTALL_ON_OFF		0x4415
#define	ccSET_TSR			0x4416
#define	ccSET_POWER		0x4417
#define	ccSET_RPM			0x4418

// Comm
#define ccGET_COMM_ERROR_COUNTERS					0X05F0

// Commands 0x10nn are not used as they cause a DLE stuff (inefficient)
// Data Log
#define ccGET_DATA_LOG_TYPE						0X2000
#define ccGET_DATA_LOG_POINTERS					0X2001
#define ccGET_DATA_LOG_TIME_STAMP					0X2100
#define ccGET_LAST_DATA_LOG_RECORD					0X2200
#define ccGET_DATA_LOG_RECORD_N					0X2300
#define ccGET_N_DATA_LOG_RECORDS					0X2400
#define ccGET_LAST_N_DATA_LOG_RECORDS				0X2500
#define ccCLEAR_KWH								0x2600
#define ccGET_DAY_DATA							0x2700
#define ccSAVE_15MIN_DATA						0x2780
#define ccGET_POWER_CURVE						0x2800
#define ccCLEAR_POWER_CURVE						0x2900

// Event Log
#define ccGET_EVENT_LOG_TYPE					0X3000
#define ccGET_EVENT_LOG_POINTERS				0X3001
#define ccSET_EVENT_POINTERS					0X3002
#define ccGET_EVENT_LOG_TIME_STAMP				0X3100
#define ccGET_LAST_EVENT_LOG_RECORD			0X3200
#define ccGET_EVENT_LOG_RECORD_N				0X3300
#define ccGET_N_EVENT_LOG_RECORDS				0X3400
#define ccGET_LAST_N_EVENT_LOG_RECORDS			0X3500
#define ccMAKE_TEST_EVENT					0x3600

// Memory
#define ccGET_MEMORY_ADDRESS_SIZE				0X5000
#define ccMEMORY_READ_WORD  					0X5001
#define ccMEMORY_READ_STRUCT					0X5002
#define ccMEMORY_READ_WORD_LIST				0X5003
#define ccGET_CS_INT						0X5004
#define ccGET_CS_LONG						0X5005
#define ccGET_CS_LEN						0X5006
#define ccGET_OP_INT						0X5007
#define ccGET_OP_LONG						0X5008
#define ccGET_OP_LEN						0X5009
#define ccMEMORY_WRITE_STRUCT					0X5011
#define ccSTART_TRACE						0x5015
#define ccGET_TRACE							0x5016

#define ccGET_SLOP_INT						0X5027
#define ccGET_SLOP_LONG						0X5028
#define ccGET_SLOP_LEN						0X5029

// Setpoints
#define ccGET_SETPOINT_INFO					0X5800
#define ccGET_INFO_FOR_SETPOINT_N				0X5801
#define ccGET_SETPOINT_VALUE					0X5811
#define ccSET_SETPOINT_VALUE					0X5812
#define ccWRITE_SETPOINTS_TO_NVM				0X5820
#define ccREAD_SETPOINTS_FROM_NVM				0X5821
#define ccWRITE_DEFAULT_SETPOINTS				0X5822
#define ccCALC_SETPOINT_CRC					0x5823
#define ccGET_SETPOINT_TABLE					0X5824
#define ccSET_SETPOINT_TABLE					0X5825

// Security
#define ccGET_ACCESS_LEVEL					0X7000
#define ccSET_ACCESS_LEVEL					0X7001
#define ccGET_SECURITY_CHALLENGE				0X7002 // SIP32
#define ccGET_SECURITY_CHALLENGE_DELAY			0X7003 // SIP32
#define ccSET_OWNER_PASSWORD					0x7004 // SIP32

// Manufacturing
#define ccGET_MFR_DATA						0X7100
#define ccSET_MFR_DATA						0X7101

// RF/Net
#define ccGET_RF_SIGNAL_STRENGTH				0X7500 // SIP32
#define ccNET_TRACE							0X7501 // SIP32
#define ccNET_PROBE							0X7502 // SIP32
#define ccREPEATER_ENABLE					0X7503 // SIP32

// Boot Loader
#define ccBOOT_INIT							0x8100
#define ccBOOT_SAVE_SEGMENT					0x8101
#define ccBOOT_SAVE_FILLED_SEGMENT				0x8102
#define ccBOOT_GET_BUFFER_CRC					0x8103
#define ccBOOT_GET_PAGE_CRC					0x8104
#define ccBOOT_GET_IMAGE_CRC					0x8105
#define ccBOOT_LOAD_PROGRAM					0x8106
#define ccBOOT_RESET						0x8107
#define ccGET_BL_STATUS						0x8108
#define ccBOOT_PCM_SHUTDOWN					0x8109

#define ccSET_BAUD							0x810A
#define ccSET_COMM_DELAYS					0x810B
