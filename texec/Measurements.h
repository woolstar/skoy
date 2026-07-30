//---------------------------------------------------------------------------
#include "TestSuite.h"
#ifndef MeasurementsH
#define MeasurementsH

#include <vcl.h>

class TMeasurement;
class TTestSuite;
typedef unsigned char uchar;

#if 0 /*the following class is not used yet... */
//inherit from the class for device driver uniformity
template <class DeviceType> class TDevice
{
public:

	void *Implimentation;
	String Name;
	bool Simulate;

	virtual DeviceType *operator->() = 0;

};
#endif

//results class used to pass information between
//test conditions, measurements, and the Test Executive
class TResults
{
public:
	String Text;
	int ErrorCode;
	typedef enum eStatus {eIdle, eReady, eRunning, eSkip, ePass, eFail, eError, eAbort }EStatus ;
	EStatus Status;
	int CurrentSubStep;
	String CurrentSubStepTitle;
	int operator=(int RHS) {Status = RHS != 0 ? ePass : eFail; return RHS;};
	int LineNumber;
	char *FileName;
	double LowLimit;    	// JDF - Added 4/20/2008
	double HighLimit;        // JDF - Added 4/20/2008
//	char	*StrLimit;	     // JDF - Added 5/10/2008
	TResults(){FileName = NULL; LineNumber = 0; Suite = NULL;}
	String OperationText;  //used in all the overloaded operator functions to make a text string of param names and operations...
	TTestSuite *Suite;
};

//The actual measurement class to be inherited for all types of measurements (number, string etc.)
class TMeasurement
{
public:
	String Name; //set by param macros in TTestSuite inherited classes
	String Units; //set by OnMeasure in TMeasurement inherited classes
	TResults *Results; //set by param macros in TTestSuite inherited classes
//	 bool *Simulate; //set by param macros in TTestSuite inherited classes

//	 TDevice<void> *Device;
	void *Device;        //tmp for now...

	TMeasurement() {OnMeasure = NULL;};


	virtual void ExecuteVerb() = 0;
	virtual String LogData() = 0;

	//the following callback functionality allows multiple 'Execute Verb' functions
	//to be written per one single class, thus for example,
	//VCC can Execute both a 'measure voltage' and 'measure frequency' by setting the OnMeasure
	//if OnMeasure is not set, then the default ExecuteVerb will execute (pure and abstract, thus
	//must be written into each inherited class)
	void (__closure *OnMeasure)();

	//conversion routines and overloaded operators allow functionality like: VCC = VGRID = 0;
	//and also allow function call functionality like SIMULATE(VCC = 0.0); where SIMULATE expects a TMeasurement &
	virtual operator TMeasurement *() {return this;}
	virtual operator TMeasurement &() {return *this;}

};

#define OPERATOR_OVERLOAD(op, type)      operator ## op(type RHS) \
	{Results->Text = this->Name + " " + String(#op) + " " + String(RHS) \
	+ ": Where " + this->Name + " is " + String(this-> type ## _value); \
	   return type ## _value op RHS;}

class TStringMeasurement : public TMeasurement
{
public:
	String String_value;

	virtual TStringMeasurement &operator=(String RHS) {String_value = RHS; return *this;}
	virtual TStringMeasurement &operator=(char *RHS) {String_value = String(RHS); return *this;}


	//conversion functions

	virtual operator String() {return String_value;};
	virtual operator TStringMeasurement *() {return this;}
	virtual operator TStringMeasurement &() {return *this;}

//////////////Strings
	//binary operators
	virtual String OPERATOR_OVERLOAD(+,String);

	//associative operators
	virtual int operator==(String RHS) {Results->Text = this->Name + " == " + String(RHS); return !String_value.AnsiCompare(RHS);};
	virtual int operator==(char *RHS) { Results->Text = this->Name + " == " + String(RHS); return !String_value.AnsiCompare(String(RHS));};
	virtual int operator!=(String RHS) { Results->Text = this->Name + " != " + String(RHS); return String_value.AnsiCompare(RHS);};
	virtual int operator!=(char *RHS) { Results->Text = this->Name + " != " + String(RHS); return String_value.AnsiCompare(String(RHS));};

};

class TByteMeasurement : public TMeasurement
{
public:
	uchar uchar_value;

//     virtual TByteMeasurement  &operator=(uchar RHS) {uchar_value = RHS; return *this;};
	virtual uchar  operator=(uchar RHS) {return uchar_value = RHS; }

	//conversion functions

	virtual operator uchar()  {return uchar_value;};
	virtual operator TByteMeasurement *() {return this;}
	virtual operator TByteMeasurement &() {return *this;}

//////////////uchars
	//binary operators
	virtual uchar OPERATOR_OVERLOAD(+,uchar);
	virtual uchar OPERATOR_OVERLOAD(-,uchar);
	virtual uchar OPERATOR_OVERLOAD(*,uchar);
	virtual uchar OPERATOR_OVERLOAD(/,uchar);

	//associative operators
	virtual int OPERATOR_OVERLOAD(!=,uchar);
	virtual int OPERATOR_OVERLOAD(==,uchar);
	virtual int OPERATOR_OVERLOAD(<,uchar);
	virtual int OPERATOR_OVERLOAD(<=,uchar);
	virtual int OPERATOR_OVERLOAD(>,uchar);
	virtual int OPERATOR_OVERLOAD(>=,uchar);
	virtual int OPERATOR_OVERLOAD(&&,uchar);
	virtual int OPERATOR_OVERLOAD(||,uchar);

	//auto-incremental/decrimental operators
	virtual uchar OPERATOR_OVERLOAD(+=,uchar);
	virtual uchar OPERATOR_OVERLOAD(-=,uchar);
	virtual uchar OPERATOR_OVERLOAD(*=,uchar);
	virtual uchar OPERATOR_OVERLOAD(/=,uchar);

	//unary operators
	virtual uchar operator~() {return ~uchar_value;};
	virtual uchar operator!() {return !uchar_value;};

	//bitwise operators
	virtual uchar OPERATOR_OVERLOAD(|=,uchar);
	virtual uchar OPERATOR_OVERLOAD(&=,uchar);
	virtual uchar OPERATOR_OVERLOAD(^=,uchar);
	virtual uchar OPERATOR_OVERLOAD(>>=,uchar);
	virtual uchar OPERATOR_OVERLOAD(<<=,uchar);
	virtual uchar OPERATOR_OVERLOAD(<<,uchar);
	virtual uchar OPERATOR_OVERLOAD(>>,uchar);
	virtual uchar OPERATOR_OVERLOAD(&,uchar);
	virtual uchar OPERATOR_OVERLOAD(|,uchar);
	virtual uchar OPERATOR_OVERLOAD(^,uchar);

};

class TNumberMeasurement : public TMeasurement
{
public:

	double double_value;

	///-----------------------
	class TRange
	{
	public:
	  TNumberMeasurement *Parent;
	  double Low;
	  double High;


	  TResults within_range(double dLow,double dHigh)
		  {
		    Low = dLow; High = dHigh;
		    //Parent->Results->Value = Parent->double_value;	//JDF - Added 4/20/2008
		    Parent->Results->LowLimit = dLow;             	//JDF - Added 4/20/2008
		    Parent->Results->HighLimit = dHigh;           	//JDF - Added 4/20/2008

		    if( Parent->double_value > High || Parent->double_value < Low)
		    {
			 String msg;
			 msg.printf(" %s = %0.3lf %s is NOT between %0.3lf %s and %0.3lf %s.",
				    Parent->Name,
				    Parent->double_value,
				    Parent->Units,
				    Low,
				    Parent->Units,
				    High,
				    Parent->Units
				 );
			 Parent->Results->Text += msg;
			 Parent->Results->Status = TResults::eFail;
		    }
		    else
		    {
			 String msg;
			 msg.printf(" %s = %0.3lf %s is between %0.3lf %s and %0.3lf %s.",
				    Parent->Name,
				    Parent->double_value,
				    Parent->Units,
				    Low,
				    Parent->Units,
				    High,
				    Parent->Units
				 );
			 Parent->Results->Text += msg;
			 Parent->Results->Status = TResults::ePass;
		    }
		    return  *Parent->Results;
		  }
	}range;

	///----------------------
	class TPercentage
	{
	public:
	  double percentage;
	  TNumberMeasurement *Parent;

	  TResults operator&&(int RHS) { return operator&&((double) RHS); };
	  TResults operator&&(TNumberMeasurement &RHS) { return operator&&(RHS.double_value); };
	  TResults operator&&(double RHS)
		  {
		    double plus_percentage;
		    double minus_percentage;

		    plus_percentage = RHS + (RHS * (percentage / 100));
		    minus_percentage = RHS - (RHS * (percentage / 100));
		    Parent->Results->LowLimit = minus_percentage;     	//JDF - Added 4/27/2008
		    Parent->Results->HighLimit = plus_percentage;      //JDF - Added 4/27/2008

		    if( Parent->double_value > plus_percentage || Parent->double_value < minus_percentage)
		    {
			 String msg;
			 msg.printf(" %s = %0.3lf %s is NOT within %0.2lf %% of %0.3lf %s (between %0.3lf %s and %0.3lf %s).",
				    Parent->Name,
				    Parent->double_value,
				    Parent->Units,
				    percentage,
				    RHS,
				    Parent->Units,
				    minus_percentage,
				    Parent->Units,
				    plus_percentage,
				    Parent->Units
				 );
			 Parent->Results->Text += msg;
			 Parent->Results->Status = TResults::eFail;
		    }
		    else
		    {
			 String msg;
			 msg.printf(" %s = %0.3lf %s is within %0.2lf %% of %0.3lf %s (between %0.3lf %s and %0.3lf %s).",
				    Parent->Name,
				    Parent->double_value,
				    Parent->Units,
				    percentage,
				    RHS,
				    Parent->Units,
				    minus_percentage,
				    Parent->Units,
				    plus_percentage,
				    Parent->Units
				 );

			 Parent->Results->Text += msg;
			 Parent->Results->Status = TResults::ePass;

		    }
		    return  *Parent->Results;
		  };

	  //return a TPercentage class in this context as it will then carry the
	  // overloaded operator&& above for the rest of the complex statement in this context
	  TPercentage within_percent(double percent) {percentage = percent; return *this;};

	} percentage;

	//Ctor
	TNumberMeasurement() { percentage.Parent = this; range.Parent = this;};


	virtual double OPERATOR_OVERLOAD(==,double);
	//virtual double OPERATOR_OVERLOAD(=,double);
	virtual TNumberMeasurement &operator=(double RHS) {double_value = RHS; return *this;};
	//conversion functions

	virtual operator double() {return double_value;};
	virtual operator TNumberMeasurement *() {return this;}
	virtual operator TNumberMeasurement &() {return *this;}


//////////////doubles
	//binary operators
	virtual double OPERATOR_OVERLOAD(+,double);
	virtual double OPERATOR_OVERLOAD(-,double);
	virtual double OPERATOR_OVERLOAD(*,double);
	virtual double OPERATOR_OVERLOAD(/,double);

	//associative operators
	virtual int OPERATOR_OVERLOAD(!=,double);
	virtual int OPERATOR_OVERLOAD(<,double);
	virtual int OPERATOR_OVERLOAD(<=,double);
	virtual int OPERATOR_OVERLOAD(>,double);
	virtual int OPERATOR_OVERLOAD(>=,double);

	//auto-incremental/decrimental operators
	virtual double OPERATOR_OVERLOAD(+=,double);
	virtual double OPERATOR_OVERLOAD(-=,double);
	virtual double OPERATOR_OVERLOAD(*=,double);
	virtual double OPERATOR_OVERLOAD(/=,double);


};
//defines for TMeasurement derived classes (usually used in TestSuite derived classes)
#define PARAM(name) name.Name = #name; name.Results = &Results; name
#define CREATE_LOCAL_PARAM(type,name)  type name; name.Name = #name; name.Results = &Results;   name
#define USES_DRIVER_INSTANCE    .Device =
#define MEASUREMENT_CALLS     .OnMeasure =


//defines for helpers with Measurements and TMeasurement derived classes
#define WITHIN_PLUS_MINUS_PERCENT(percent)  \
	 .percentage.within_percent(percent)  /*returns a TPercentage class from a TNumberMeasurement so that the below && operator can be used to compare said percentage range */
#define OF &&  /*used in conjunction with percentages above... && is overloaded to compare a TPercentage */

#define WITHIN_RANGE(low,high)  \
	 .range.within_range(low,high)


//---------------------------------------------------------------------------
#endif
