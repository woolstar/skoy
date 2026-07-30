//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "SerialHelper.h"
#pragma package(smart_init)
#include "Serialport.h"


__fastcall TSerialWrapper::TSerialWrapper() : TThread(false)
{
     EOL_Delimeter = "\n";


}

bool __fastcall TSerialWrapper::Open()
{
    if (!port.IsOpen())
		return port.Open(ComNumber, Baud, Parity, DataBits, StopBits, FlowControl);

    return true;
}
void __fastcall TSerialWrapper::Close()
{

     port.TerminateOutstandingReads();

     port.ClearDTR();

     port.ClearRTS();

     port.SetDTR();

     port.SetRTS();

     port.SetXOFF();

     port.SetXON();

     port.ClearWriteBuffer();

     port.ClearReadBuffer();

     port.Flush();

     port.Close();

}

//------------------------------------------------------------------------
__fastcall TSerialWrapper::~TSerialWrapper()
{

     if (port.IsOpen()) Close();
}

//---------------------------------------------------------------------------
void __fastcall TSerialWrapper::Execute()
{

}
//---------------------------------------------------------------------------
void __fastcall TSerialWrapper::Send(String S)
{
	 port.Write((void *) S.c_str(), S.Length());

}

//---------------------------------------------------------------------------
int __fastcall TSerialWrapper::Recv(String &S)
{
	 int chars_read;
	 int last_delim_index;

	 Recv_Line = "";   //clear the recv string

	Sleep(1);   //allow threads to sync and get correct cbInQue

	 int times_in_sleep = 0;
	 do
	 {
	  char sBuff[2];

	  COMSTAT stat;  //typedef for _COMSTAT *ptr

	  port.GetStatus(stat);

	  if(stat.cbInQue > 0 )	// any bytes in the recv portion?
	  {
		   chars_read = port.Read(sBuff, 1); //read any chars on the port
		   sBuff[chars_read] = '\0'; //terminate as string

		   Recv_Line += sBuff; //append string to growable AnsiString type
	       times_in_sleep = 0;
	  }
	  else
	  {
	       Sleep(100); // TODO: this should be made a property
		   times_in_sleep++;
	  }

	  Application->ProcessMessages(); //process Messages

	  S = Recv_Line;		// pass back the string via arg above
	  //if we have timed out too many times, return standard '0'
	  if(times_in_sleep >= 60) // TODO: this should be made a property
		   return 0;

	  //upon newline, trip the while below to exit
//	  if(sBuff[0] == '\n')
//		   chars_read = 0;  //terminate the while loop...


	  last_delim_index = Recv_Line.LastDelimiter(EOL_Delimeter);
	  if((last_delim_index-1) >= EOL_Delimeter.Length())
	  {
		   String DelimeterMask =
		    String((char *)(&(Recv_Line.c_str()[last_delim_index - EOL_Delimeter.Length()])));

	       port.GetStatus(stat);

	       if(!DelimeterMask.AnsiCompareIC(EOL_Delimeter) || stat.cbInQue <=0)
			chars_read = 0;  //terminate the while loop...
	  }

     }while(chars_read > 0);

     return Recv_Line.Length();	// return standard 'length'
}


