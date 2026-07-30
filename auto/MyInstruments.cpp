//---------------------------------------------------------------------------


#pragma hdrstop

#include "MyInstruments.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

void TSkyStreamNumber::FetchNumber()
{
	bool status;

	TSkyStreamTextComm *Skystream;
	//cast parameters and arguments to known specific types
	TSkyStreamNumber *Parameter = this;
	Skystream = (TSkyStreamTextComm *) Parameter->Device;

	status = Skystream->GetNumber(Parameter->Command, &(Parameter->double_value));

	if(status == true) //true == Number is valid
	{
		Results->Status = TResults::ePass;
		Results->Text.printf("%s = %lf", Parameter->Name, Parameter->double_value);

	}
	else
	{
		Results->Status = TResults::eFail;
		Results->Text = "Could not get SkyStream Number or Number is invalid";
	}
}

void TSkyStreamString::FetchString()
{
	bool status;

	TSkyStreamTextComm *Skystream;
	//cast parameters and arguments to known specific types
	TSkyStreamString *Parameter = this;
	Skystream = (TSkyStreamTextComm *) Parameter->Device;

	status = Skystream->GetString(Parameter->Command, (String &)Parameter->String_value);

	if(status == VI_SUCCESS) //0 == VI_SUCCESS
	{
		Results->Status = TResults::ePass;
		String_value.Delete(String_value.Pos("\n"), String_value.Length());
		if (String_value != "")
			Parameter->Results->Text.printf("%s = %s", Parameter->Name, String_value);

	}
	else
	{
		Results->Status = TResults::eFail;
		Results->Text = "Could not get SkyStream String";
	}

}

int TSkyStreamTestFixtureParameter::EngageSubMux()
{
	THP34970A *Agilent;
	//cast parameters and arguments to known specific types
	TSkyStreamTestFixtureParameter *Parameter = this;
	Agilent = (THP34970A *) Parameter->Device;
	ViStatus status;


	if(Parameter->RoutingInFixture.SubMuxAddr >=0)
	{
	  //we are using the submux
	  //first read the Agilent for our current byte sets
	  status = Agilent->ByteRead("201", &ByteReading);
	  if(status != VI_SUCCESS)
	  {
		  String Message;
		  Parameter->Results->Status = TResults::eError;

		  Agilent->ErrorMessage(status, Message);
		  Parameter->Results->Text += Message;
		  return status;
	  }
	  //send bits out to stablize first then mask in bit 7 below
	  status = Agilent->ByteOutput("201",Parameter->RoutingInFixture.SubMuxAddr | 0xF0 ); //   | (ByteReading & 0x40));
	  if(status != VI_SUCCESS)
	  {
		  String Message;
		  Parameter->Results->Status = TResults::eError;
		  Parameter->Results->ErrorCode = status;

		  Agilent->ErrorMessage(status, Message);
		  Parameter->Results->Text += "ERROR: " + Message;
		  return status;
	  }

	  SleepEx(200,true);
	  //enable submux  (remember, bit 7 is low true for enable bit)
	  //disable CT-ENA (bit 6, set high)
	  status = Agilent->ByteOutput("201",(Parameter->RoutingInFixture.SubMuxAddr & ~0x80) | 0x70 ); //  (ByteReading & 0x40));
	  if(status != VI_SUCCESS)
	  {
		  String Message;
		  Parameter->Results->Status = TResults::eError;
		  Parameter->Results->ErrorCode = status;

		  Agilent->ErrorMessage(status, Message);
		  Parameter->Results->Text += Message;
		  return status;
	  }
	}
	else
	{
	  status = Agilent->ByteOutput("201", 0x80 | (ByteReading & 0x40));  //disable submux
	  if(status != VI_SUCCESS)
	  {
		  String Message;
		  Parameter->Results->Status = TResults::eError;
		  Parameter->Results->ErrorCode = status;

		  Agilent->ErrorMessage(status, Message);
		  Parameter->Results->Text += Message;
		  return status;
	  }

	}

	return VI_SUCCESS;
}

int TSkyStreamTestFixtureParameter::DisengageSubMux()
{
	THP34970A *Agilent;
	//cast parameters and arguments to known specific types
	TSkyStreamTestFixtureParameter *Parameter = this;
	Agilent = (THP34970A *) Parameter->Device;
	ViStatus status;

	//cleanup the submux if it is being used...
	if(Parameter->RoutingInFixture.SubMuxAddr >=0)
	{
	  //we are using the submux so Disable it now since we are done...
	  status = Agilent->ByteOutput("201", 0x80);
	  if(status != VI_SUCCESS)
	  {
		  String Message;
		  Parameter->Results->Status = TResults::eError;
		  Parameter->Results->ErrorCode = status;

		  Agilent->ErrorMessage(status, Message);
		  Parameter->Results->Text += Message;
		  return status;
	  }
	}

	return VI_SUCCESS;
}
void TSkyStreamTestFixtureParameter::MeasureVoltage()
{
	MeasureType = eMeasureVoltage;
	MeasureHP();

}
void TSkyStreamTestFixtureParameter::MeasureFrequency()
{
	MeasureType = eMeasureFrequency;
	MeasureHP();

}

void TSkyStreamTestFixtureParameter::MeasureHP()
{
	String msg;
	THP34970A *Agilent;
	//cast parameters and arguments to known specific types
	TSkyStreamTestFixtureParameter *Parameter = this;
	Agilent = (THP34970A *) Parameter->Device;

	double reading;
	ViStatus status;

	String ChannelList = String(Parameter->RoutingInFixture.ChannelList);

	status = EngageSubMux();
	if(status != VI_SUCCESS)
	{
	  String Message;
	  Parameter->Results->Status = TResults::eError;
	  Parameter->Results->ErrorCode = status;

	  Agilent->ErrorMessage(status, Message);
	  Parameter->Results->Text += Message;
	  return;
	}

	switch(MeasureType)
	{
	case eMeasureFrequency:
	  Units = "Hz";
	  status = Agilent->FreqPeriodMeasure(ChannelList.c_str(),
						 eHP34970A_FPM_TYPE_FREQ,
						 eHP34970A_FPM_APER_1SEC,
						 &reading);
	  break;
	case eMeasureVoltage:
	  Units = "V";
	  status = Agilent->VoltageMeasure(ChannelList.c_str(),
					   RoutingInFixture.VoltageType,
					   eHP34970A_VM_VRANGE_AUTO,
					   eHP34970A_VM_RES_6_5DIG,
					   &reading);
	  break;
	}

	if(status != VI_SUCCESS)
	{
	  String Message;
	  Parameter->Results->Status = TResults::eError;
	  Parameter->Results->ErrorCode = status;

	  Agilent->ErrorMessage(status, Message);
	  Parameter->Results->Text += Message;
	  return;
	}

	//else we succeeded in the measurement...
	Parameter->double_value = reading;
	Parameter->Results->Status = TResults::ePass;

	Parameter->Results->Text.printf("%s = %0.4lf", Parameter->Name, reading);

	status = DisengageSubMux();
	if(status != VI_SUCCESS)
	{
	  String Message;
	  Parameter->Results->Status = TResults::eError;
	  Parameter->Results->ErrorCode = status;

	  Agilent->ErrorMessage(status, Message);
	  Parameter->Results->Text += Message;
	  return;
	}

	return;
}


void TSkyStreamTestFixtureBitController::SetBitOnDIO()
{
//THP34970A *Agilent, struct tByteBit Bit, enum BitForByte ON_OFF, TTestResults *Results)

	ViStatus status;
	char *channelList;

	TByte ByteReading;
	TByte BitMask;

	THP34970A *Agilent;
	//cast parameters and arguments to known specific types
	TSkyStreamTestFixtureBitController *Parameter = (TSkyStreamTestFixtureBitController *) this;
	Agilent = (THP34970A *) Parameter->Device;

	channelList = Byte == 0 ? "201" : "202";

	switch(BitPolarity)
	{
	case ACTIVE_LOW:
	  set = (~set) & 0x01;
	  break;

	default:
	case ACTIVE_HIGH:
	  set = set & 0x01;
	}

	//first read the Agilent for our current byte sets
	status = Agilent->ByteRead(channelList, &ByteReading);
	if(status != VI_SUCCESS)
	{
	  String Message;
	  Parameter->Results->Status = TResults::eError;

	  Agilent->ErrorMessage(status, Message);
	  Parameter->Results->Text += Message;
	  return;
	}

	BitMask = 0x01 << Bit; //Bit is the bit number of interest defined in the class
	//set or reset bit
	ByteReading = set ? (ByteReading |= BitMask) : (ByteReading &= ~BitMask);

	//write the new byte sets...
	status = Agilent->ByteOutput(channelList, ByteReading);
	if(status != VI_SUCCESS)
	{
	  String Message;
	  Parameter->Results->Status = TResults::eError;

	  Agilent->ErrorMessage(status, Message);
	  Parameter->Results->Text += Message;
	  return;
	}
	return;
}


