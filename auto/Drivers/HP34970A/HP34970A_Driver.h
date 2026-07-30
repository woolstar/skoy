//---------------------------------------------------------------------------


#ifndef HP34970A_DriverH
#define HP34970A_DriverH
//---------------------------------------------------------------------------
#include "SerialHelper.h"
//#include "SerialPort.h"
#include <Classes.hpp>


//---------------------------------------------------------------------------

#include "My_hp34970a.h"

//Additional enums for the C++ and especially IDE version of this HP driver

/* Voltage Type  control*/
enum eHP_Voltage_Type {
     eHP34970A_VM_VTYPE_DC = HP34970A_VM_VTYPE_DC, 
     eHP34970A_VM_VTYPE_AC = HP34970A_VM_VTYPE_AC };



/* Voltage Range control*/
enum eHP_Voltage_Range {
     eHP34970A_VM_VRANGE_100MV	= HP34970A_VM_VRANGE_100MV,
     eHP34970A_VM_VRANGE_1V	= HP34970A_VM_VRANGE_1V,
     eHP34970A_VM_VRANGE_10V	= HP34970A_VM_VRANGE_10V,
     eHP34970A_VM_VRANGE_100V	= HP34970A_VM_VRANGE_100V,
     eHP34970A_VM_VRANGE_300V	= HP34970A_VM_VRANGE_300V,
     eHP34970A_VM_VRANGE_AUTO	= HP34970A_VM_VRANGE_AUTO
};

/*Resolution*/
enum eHP_Voltage_Resolution {
     eHP34970A_VM_RES_4_5DIG = HP34970A_VM_RES_4_5DIG,
     eHP34970A_VM_RES_5_5DIG = HP34970A_VM_RES_5_5DIG,
     eHP34970A_VM_RES_6_5DIG = HP34970A_VM_RES_6_5DIG
};


/*****************************************************/
/* Constants used by hp34790a_freqPeriodMeasure      */
/*****************************************************/

   /* Type control */   
enum eHP_Freq_Type {
     eHP34970A_FPM_TYPE_FREQ	= 0,
     eHP34970A_FPM_TYPE_PERIOD	= 1
};

/*  Aperture Time */
enum eHP_Freq_ApertureTime {
     eHP34970A_FPM_APER_10MS		= 0,
     eHP34970A_FPM_APER_100MS            = 1,
     eHP34970A_FPM_APER_1SEC             = 2
};


#define MAX_BUFFER 256

/*****************************************************************************/
/*  VISA Globals data structure.                                             */
/*****************************************************************************/
struct hp34970a_globals
{
     ViStatus     errNumber;
     char         errMessage[160];

     ViBoolean    errQueryDetect;

     ViInt32      dTime;

     ViUInt16     interfaceType;

     /**************************/
     /*  Instrument Specific   */
     /*          NONE          */
     /**************************/

};


//---------------------------------------------------------------------------
class THP34970A : public TThread
{

protected:

private:	// User declarations

     struct hp34970a_globals *thisPtr;  //from the HP driver

public:		// User declarations
     __fastcall THP34970A();//TThread *CurrentThread);
     __fastcall virtual ~THP34970A();

	 CSerialPort *HP_SerialPort;
     int ppty_SendDelayTime_ms;

     ViStatus __fastcall Init();
	 void __fastcall Execute();

     //Wrapper to include handy enums for all the modes in a voltage measurement
     ViStatus  VoltageMeasure ( ViChar  channelList[],
				eHP_Voltage_Type VoltageType,
				eHP_Voltage_Range VoltageRange,
				eHP_Voltage_Resolution VoltageResolution,
				double *voltageReading);

     ViStatus  FreqPeriodMeasure (  ViChar  channelList[],
				    eHP_Freq_Type MeasureType,
				    eHP_Freq_ApertureTime ApertureTime,
				    double *FrequencyPeriodReading);
     //Wrapper to include handy enums for all the modes in a byte output
     ViStatus  ByteOutput ( ViChar  channelList[], ViInt16 byteOut);
     ViStatus  ErrorMessage(
	  ViStatus   statusCode,
	  String  & Message );

     //Wrapper to hp34970a_byteRead below 
     ViStatus ByteRead (ViChar channelList [],
			unsigned char *Byte);

protected:

     ViStatus hp34970a_byteRead (ViSession instrumentHandle,
				 ViChar channelList [],
				 ViChar readings[]);

     ViStatus delayVPrintf(ViSession  instrumentHandle,
			   ViString   printFmt,
			   ... );
     ViStatus delayVScanf(ViSession  instrumentHandle,
			  ViString   scanFmt,
			  ... );

     ViStatus hp34970a_error_message(
	  ViSession  instrumentHandle,
	  ViStatus   statusCode,
	  ViPString  message);

     ViStatus  hp34970a_voltageMeasure (ViSession instrumentHandle,
					ViChar  channelList[],
					ViInt16 voltageType,
					ViInt16 voltageRange, ViInt16 resolution,
					ViChar  voltageReading[]);

     ViStatus  hp34970a_byteOutput (ViSession instrumentHandle,
				    ViChar  channelList[],
				    ViInt16 byteOut);

     //these functions below need to have a wrapper like above in VoltageMeasure(...)
     ViStatus hp34970a_temperatureMeasure(ViSession instrumentHandle,
					  char channelList[],
					  int transducer,
					  char temperatureReading[]);




     ViStatus  hp34970a_resistanceMeasure (ViSession instrumentHandle,
					   ViChar  channelList[],
					   ViInt16 resistanceType,
					   ViInt16 resistanceRange,
					   ViInt16 resolution,
					   ViChar  resistanceReading[]);

     ViStatus  hp34970a_currentMeasure (ViSession instrumentHandle,
					ViChar  channelList[],
					ViInt16 currentType,
					ViInt16 currentRange, ViInt16 resolution,
					ViChar  currentReading[]);
     ViStatus  hp34970a_freqPeriodMeasure (ViSession instrumentHandle,
					   ViChar  channelList[],
					   ViInt16 measureType,
					   ViInt32 apertureTime,
					   ViChar  frequencyPeriodReading[]);

     ViStatus statusUpdate(
          ViSession  instrumentHandle,
          struct     hp34970a_globals *thisPtr,
          ViStatus   s );


};
//---------------------------------------------------------------------------
//extern PACKAGE THP_Comm2 *HP_Comm;
//---------------------------------------------------------------------------
#endif

