//---------------------------------------------------------------------------

#ifndef SkyStreamTextCommH
#define SkyStreamTextCommH
#include "SerialHelper.h"

class TSkyStreamTextComm
{
public:
	CSerialPort *SerialPort;
	TSkyStreamTextComm::TSkyStreamTextComm();
	TSkyStreamTextComm::~TSkyStreamTextComm();

	void Send(String Command);
	enum EResponseFlags {eTheWholeEnchilada, eLastLineOnly};
	int Recv(String &Response, double *Value, bool *NumberValid, enum EResponseFlags);
    bool GetNumber(String Command, double *Number);
	bool GetString(String Command, String &Str);
	bool SendCommandOnly(String Command);

protected:




};
//---------------------------------------------------------------------------
#endif
