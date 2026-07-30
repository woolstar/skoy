//---------------------------------------------------------------------------

#ifndef MyInstrumentsH
#define MyInstrumentsH
#include "Measurements.h"


#include "HP34970A_Driver.h"
#include "SkyStreamTextComm.h"
//"TimeStamp, TestStep, SubStep, SubStep Title, ParamName, LowLimit, Value, HighLimit, Results";

class TTestNumber : public TNumberMeasurement
{
	String Log;
public:
	String LogData() {Log.printf("%s,%s,%s,%s,%s,%0.4lf,%0.4lf,%0.4lf,%s\n",
				  FormatDateTime("mm/dd/yyy hh:nn:ss.zzz", Now()),
				  Results->Suite->CurrentTestStep->TestStepName,
				  // String(Results->CurrentSubStep).c_str(),
				  String(Results->LineNumber).c_str(),
				  Results->CurrentSubStepTitle,
				  this->Name,
				  Results->LowLimit,
				  double_value,
				  Results->HighLimit,
				  String(Results->Status).c_str());
	 return Log;}

};

class TTestString : public TStringMeasurement
{
	 String Log;
public:
//							   1, 2, 3, 4, 5, 6, 7, 8, 9
	 String LogData() { Log.printf("%s,%s,%s,%s,%s,%s,%s,%s,%s\n",
				   FormatDateTime("mm/dd/yyy hh:nn:ss.zzz", Now()),	// 1
				   Results->Suite->CurrentTestStep->TestStepName,		// 2
				   // String(Results->CurrentSubStep).c_str(),
				   String(Results->LineNumber).c_str(),				// 3
				   Results->CurrentSubStepTitle,					// 4
				   this->Name,									// 5
				   " ", //Results->LowLimit,						// 6
				   String_value,                              		// 7
				   " ", //Results->HighLimit,                 		// 8
				   String(Results->Status).c_str());            		// 9
	 return Log;}

};

class TTestByte : public TByteMeasurement
{
	 String Log;
public:
	 String LogData() { Log.printf("%s,%s,%s,%s,%s,%d\n",
				   FormatDateTime("mm/dd/yyy hh:nn:ss.zzz", Now()),
				   Results->Suite->CurrentTestStep->TestStepName,
				   String(Results->CurrentSubStep).c_str(),
				   Results->CurrentSubStepTitle,
				   this->Name,
				   uchar_value);
     return Log;};

};

typedef unsigned char TByte;

enum EAgilentChannelList
{
     eMUX_CONTROL1	= 101,   //TODO: I wonder if this should be 101....  should all of these be incremented...
     eV_COMM		= 105,
     eV_DC_SUP		= 106,
     eV_RECT		= 107,
	eMUX_BOOST    	= 108,
	eMUX_DC		= 109,
	eI_DC_SUP		= 110,
	eV_LINE1		= 111,
     eV_LINE2		= 112
};

enum EAgilentSubMuxAddresses
{
     //important... Do not reorder these enumerations
     //they are part of a parallel indexing scheme for easy lookup...
	eVCC	= 2,
     eVCC3	= 1,
     eVNEG	= 11,
	eVPOS	= 12,
     eVANEG	= 3,
     eVAPOS	= 0,
     eVREF	= 8,
     eSVREF	= 4,
     eVREFH	= 5,
     eVDRV	= 9,
	eV_Q8G	= 14,
	eV_Q9G	= 15,
	eG2	= 13,
	eG3	= 12,
	eG4	= 11,
	eG5	= 10,
	eVDCL	= 8,
	eVPS	= 9,
	eRB1       = 13,
	eRB2       = 14,
	eRB3       = 15,
     eNONE      = -1    //Note: this is a flag to disable the submux address and is beyond the bounds of the parallel enums
};


#include "calib.h"
bool DoCalibrate(char *ID,char *ValueString);
class TSkyStreamTestFixtureParameter : public TTestNumber
{
public:
	 typedef enum {eMeasureVoltage, eMeasureFrequency} EMeasurementType;

	//ctor (defualt OnMeasure to measure voltage...)
	 TSkyStreamTestFixtureParameter() {OnMeasure = MeasureVoltage;}
	 TSkyStreamTestFixtureParameter(EMeasurementType MeasurementType )  {if(MeasurementType == eMeasureFrequency) OnMeasure = MeasureFrequency; else OnMeasure = MeasureVoltage;}

//	virtual double operator=(double RHS) {return double_value = RHS; };
     virtual TNumberMeasurement &operator=(double RHS) {double_value = RHS; return *this;};

     //information on how to change sub mux on the Skystream test fixture
     struct subMuxOnVMChannel
     {
	  enum EAgilentSubMuxAddresses SubMuxAddr;	// sub mux parameters is...
	  enum EAgilentChannelList     ChannelList;		// ...is on this voltmeter channel
	  enum eHP_Voltage_Type 	   VoltageType;
	  //     char *Name;
     }RoutingInFixture;

	 //accessor to set the routing information above
	 void SetRoutingInFixture(EAgilentSubMuxAddresses SubMuxAddr, EAgilentChannelList Channel, eHP_Voltage_Type VoltageType) { RoutingInFixture.SubMuxAddr = SubMuxAddr; RoutingInFixture.ChannelList = Channel; RoutingInFixture.VoltageType = VoltageType;}


	TByte ByteReading;  //used to keep byte readings between engage/disengage submux...
     int EngageSubMux();
     int DisengageSubMux();
     void MeasureHP();             //raw measurement defined by measurement type

	 EMeasurementType MeasureType;

	 void MeasureVoltage(); 		//sets Measurement type and calls Measure
	 void MeasureFrequency(); 	//sets Measurement type and calls Measure
	 void ExecuteVerb() {return MeasureVoltage();};

	 String CalibrationKey;

	 void Calibrate()
	 {
		bool retval;

		retval = DoCalibrate(this->CalibrationKey.c_str(), String(this->double_value).c_str());
		if (retval == false) {
			Results->Text = "Calibration Failed.  Please see this log for reason.";
			Results->Status = TResults::eFail;
		}
		else
		{
			Results->Text = "Calibration Passed.";
			Results->Status = TResults::ePass;
		}
	 }


};

#define Fetch(Skystream) Measure(Skystream)

class TSkyStreamNumber : public TTestNumber
{
public:
     //ctor (defualt OnMeasure to FetchNumber...)
     TSkyStreamNumber() {OnMeasure = FetchNumber;};

     String Command;
//	 virtual double operator=(double RHS) {return double_value = RHS; };
	virtual TSkyStreamNumber &operator=(double RHS) {double_value = RHS; return *this;};

	void FetchNumber();
     void ExecuteVerb() {return FetchNumber();};

};
class TSkyStreamString : public TTestString
{
public:
     //ctor (defualt OnMeasure to FetchString...)
     TSkyStreamString() {OnMeasure = FetchString;};
     String Command;
     virtual TSkyStreamString &operator=(String RHS) {String_value = RHS; return *this;}
     virtual TSkyStreamString &operator=(char *RHS) {String_value = String(RHS);return *this;}

	void FetchString();
	void ExecuteVerb() {return FetchString();}

};



//Note: in C/C++, having a parenthesized list returns the last item (namely here 0x01 etc.)
//Thusly when using the below ON and OFF macros the filename and line number
//are a-priori stuffed before the value of 0x01 or 0x00 is returned for the actual assignment
//as these ON/OFF macros are used like: SOME_BIT = ON; or SOME_BIT = OFF;
#define ON  (Results.Text = String("ON"), Results.FileName = __FILE__, Results.LineNumber = __LINE__, 0x01); RETURN_IF_ERROR
#define OFF (Results.Text = String("OFF"), Results.FileName = __FILE__, Results.LineNumber = __LINE__, 0x00); RETURN_IF_ERROR


//Macros for param chains in TTestSuite (inherited for us as SkyStream3_7_Test)
#define IS_ON_BYTE(ByteNumber) .Byte = ByteNumber
#define IS_BIT(BitNumber) .Bit = BitNumber
#define HAS_BIT_POLARITY   .BitPolarity =
#define ACTIVE_HIGH	0x01
#define ACTIVE_LOW	0xFF /* -1 for the "unsigned" char*/

class TSkyStreamTestFixtureBitController : public TTestByte
{

public:


     //ctor (defualt OnMeasure to SetBitOnDIO...)
     TSkyStreamTestFixtureBitController() {OnMeasure = SetBitOnDIO;};

     TByte Bit;
     TByte BitPolarity;
     TByte Byte;

     TByte set;

	 inline	virtual uchar operator=(TByte RHS) {String State = Results->Text; uchar_value = RHS; set = RHS; Results->Suite->Make_Measurement(*this, Results->LineNumber, Results->FileName);  Results->Text = this->Name + " = " + State; Results->Suite->Log(); return uchar_value;}
     void SetBitOnDIO();
	void ExecuteVerb() {return SetBitOnDIO();};

};
//---------------------------------------------------------------------------
#endif
