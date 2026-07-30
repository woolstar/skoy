// Access.cpp
#include "stdafx.h"
#include "Access.h"

unsigned int AccessPassword;
unsigned long AccessChallenge;
unsigned int RequestedAccess;

////////////////////////////////////////////////////////////////////////////////////////////////	
void AccessInit(void) {
	AccessPassword=PW_BETA;
	RequestedAccess=Access_ANYONE;
}

////////////////////////////////////////////////////////////////////////////////////////////////	
/*
unsigned int OldGetSecurityKey(void) {
unsigned int T1,T2;
// #define PW 2355 // Production
#define PW 1234 // Beta
	if(RequestedAccess==0)
 		return(0);	
	T1=SecurityChallenge;

	T2=	PW | ((~PW)<<8);
	T1^=T2;

	T2=SecurityChallenge>>16;
	T1^=T2;

	T2=	Rx1Sync | ((~Rx1Sync)<<8);
	T1^=T2;

	T2=	RequestedAccess | ((~RequestedAccess)<<8);
	T1^=T2;
	return(T1);
}
*/
///////////////////////////////////////////////////////////////////////////////////////////	
unsigned short GetSecurityKey(unsigned short sync) {
unsigned short T1,T2;
	if(RequestedAccess==0)
 		return(0);	

	T1=(unsigned short)AccessChallenge;

	T2=	AccessPassword | ((~AccessPassword)<<8);
	T1^=T2;

	T2=(unsigned short)(AccessChallenge>>16);
	T1-=T2;

	T2=	sync | ((~sync)<<8);
	T1+=T2;

	T2=	RequestedAccess | ((~RequestedAccess)<<8);
	T1*=T2;
	return(T1);
}

/////////////////////////////////////////////////////////////////////////////////////
char* AccessString(unsigned int AccessLevel) {
const char* AString[]={
		"ANYONE ","OWNER  ","INSTALL","TECH   ","GRID   ","CALIB  ",
			"FACT   ","UNKNOWN"};
if(AccessLevel>Access_FACTORY)
	return (char*)AString[Access_FACTORY+1];
else
	return (char*)AString[AccessLevel];
}
// Index definition for Setpoint Tables
enum SPTable	{
sptOWNER,
sptINSTALLER,
sptTECH,
sptGRID,
sptCALIB,
sptFACT,
altPOWER,
altSCALE,
altSHIFT,
altMAX_TSR,
N_SP_TABLES
};

/////////////////////////////////////////////////////////////////////////////////////
char* TableString(unsigned int TableLevel) {
const char* AString[]={
		"OWNER  ","INSTALL","TECH   ","GRID   ","CALIB  ",
			"FACT   ","POWER  ","SCALE  ","XOFFSET","MAXTSR ","UNKNOWN"};
if(TableLevel>altMAX_TSR)
	return (char*)AString[N_SP_TABLES];
else
	return (char*)AString[TableLevel];
}

