/**********************************************************/
/* Include file for Calib.c                             */
/**********************************************************/
/**********************************************************/
/* Global defines                                         */
/**********************************************************/
#define calOK 1
#define calUnknownID 2
#define calBadRangeL 3
#define calBadRangeH 4
#define calCOMMTimeout 5
#define calTOOVARIABLE 6
#define calZEROOBSERVED 7
#define calNEWVALZERO 8
#define ciVOUT 5
#define ciIOUT 8

/* Check for inclusion in home module                     */
#ifdef __CALIB__
/**********************************************************/
/* Within Module Function Prototypes                      */
/**********************************************************/
void Calib_Init(void);
bool DoCalibrate(char *ID,char *ValueString);
void Calibrate(char *ID,char *ValueString);
/**********************************************************/
/* Within Module Data Declarations                        */
/**********************************************************/
char calGetEEProm;
char calStatus;

#define CALLEN 5  // Cal Items
// Structure IDs
#define structOP 0
#define structCS 1
#define dtCHAR 1
#define dtINT  2
// CAL_VFC, etc definitions are in Setpoint.h include file
 struct {
  char ID[8];
  unsigned short SPAddress; // EEPROM Address
  unsigned short DIndex;    // Data index into MM or LEM report
  double Min;       // Min value for valid observed value
  double Max;       // Max value for valid observed value
  int Source;     // which structure, which command..
  char Unit[12];
  double Scale;
  char Description[22];
} Cal[CALLEN]=
{
//ID		SP Addr   		Dind      Min   Max		Source		Units		Scale	Description
{"Vin",		csp_CAL_VIN,	6,		  0,	500.0,	structOP, 	"Volts DC",	10.0,	"DC Input Voltage"},
{"Vdcl",	csp_CAL_VDCL,	7,		  0,	500.0,	structOP, 	"Volts DC",	10.0,	"DC Link  Voltage"},
{"Vll",		csp_CAL_VLINE,	1,		  0,	270.0,	structCS, 	"Volts AC",	10.0,	"Grid L-L Voltage"},
{"Vln",		csp_CAL_VNEUT,	2,		  0,	135.0,	structCS, 	"Volts AC",	10.0,	"Grid L-N Voltage"},
{"Iout",	csp_CAL_IOUT,	12,		  0,	20.0,	structOP, 	"Amps  AC",	100.0,	"Inv. Output Current"}
};

#else
/*********************************************************/
/* External Function Prototypes                          */
/*********************************************************/
void Calib_Init(void);
void Calibrate(char *ID,char *ValueString);
void CalCheck(char *ID,char *ValueString);
void CalibHelp(void);
unsigned short CalMin(char *IDString);
unsigned short CalMax(char *IDString);
signed int Get_Data(int CalIndex);

/*********************************************************/
/* External Data Declarations                            */
/*********************************************************/
extern char calGetEEProm,calStatus;

#endif
