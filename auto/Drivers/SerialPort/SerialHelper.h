//---------------------------------------------------------------------------

#ifndef SerialHelperH
#define SerialHelperH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include "Serialport.h"

//---------------------------------------------------------------------------
class TSerialWrapper : public TThread
{
private:
protected:
     void __fastcall Execute();

public:
     __fastcall TSerialWrapper();
     __fastcall virtual ~TSerialWrapper(void);
	 void __fastcall Send(String S);
	 int __fastcall Recv(String &S);

	 String Send_Line;
	 String Recv_Line;
	 String EOL_Delimeter;
	 CSerialPort port;

     int ComNumber;
     int Baud;
     CSerialPort::Parity Parity;
     CSerialPort::StopBits StopBits;
     CSerialPort::FlowControl  FlowControl;
     int DataBits;
     bool __fastcall Open();
     void __fastcall Close();


};
//---------------------------------------------------------------------------
#endif
