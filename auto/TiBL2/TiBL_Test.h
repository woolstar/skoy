//---------------------------------------------------------------------------

#include "TiBLEngine.h"
#ifndef TiBL_TestH
#define TiBL_TestH
//#include "TiBL.h"
#include "Measurements.h"
#include "SerialPort.h"
extern TfrmTiBL2 *frmTiBL2Slave;
extern TfrmTiBL2 *frmTiBL2Master;

class TTiBL_Test  : public TMeasurement
{
public:

	//constructor
	TTiBL_Test();

	//destructor
	~TTiBL_Test();

	CSerialPort *Tibl_SerialPort;

	void LoadBL();
	TfrmTiBL2 *OurForm;
	TTiBLEngine *Engine;

	String FileName;

	//these functions are defined to keep TMeasurment abstract base class pure functions happy; these functions do nothing
	virtual void ExecuteVerb() {}
	virtual String LogData() {return "";}

	void WaitForCompletion();
	void __fastcall SynCreateForm();

	String AppPath;

	void (__closure *ProgramVerb)();

	void Master() {Engine->FileName = FileName; Engine->AppPath = AppPath; Engine->OurTiBLForm = OurForm = frmTiBL2Master;}
	void Slave()  {Engine->FileName = FileName; Engine->AppPath = AppPath; Engine->OurTiBLForm = OurForm = frmTiBL2Slave;}

	#define PROGRAMS .ProgramVerb = &  /*Master or Slave as shown above*/

};
//---------------------------------------------------------------------------
#endif
