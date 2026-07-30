///////////////////////////////////////////////////////////////////////////////
// CMD.h
///////////////////////////////////////////////////////////////////////////////
#include <stdio.h>

#define CMD_XPOS 10
extern char CMDLine[255];

void CMDInit(void);
void ProcessCMDChar(void);
void DoCommand(void);
void WaitKey(bool ClearChar);
bool NoCharHit(void);
void ShowHelp(void);
void ExitRoutine(void);
void SetpointLoad(void);

extern unsigned int InCount;
extern bool Logging;
extern bool OnLine;
extern bool EndCommand;
extern bool SIP_ShowHex, Listen, SyncEnable, ReportEnable;
extern bool Reporting, SPReporting;
extern unsigned int ListenAddr, ListenType; // filters
extern unsigned int PollPeriod,RetryWait;
extern unsigned int Retry, RetryCount,LogPeriod;
extern char LogFileName[200];

extern FILE *Flog;
extern FILE *FHexlog;

extern const char AccessCode[];


