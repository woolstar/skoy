//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
#include "HP34970A_Driver.h"
#include "stdio.h"

#pragma package(smart_init)

//---------------------------------------------------------------------------


#define hp34970a_IDN_STRING  "HEWLETT-PACKARD,34970A"    

//binary bit I/Os
//we must do the shadow as a read resets all the bits!!!!!!!
static unsigned int word = 0xFFFF;  //simulate / shadow the two port word of the Agilent

// Ctor
//---------------------------------------------------------------------------
__fastcall THP34970A::THP34970A() : TThread (false)

{
	 HP_SerialPort = new CSerialPort(); //this);
	 thisPtr = new struct hp34970a_globals;
     strcpy(thisPtr->errMessage, "This is a debug message that should never be seen...");
     ppty_SendDelayTime_ms = 100;
}

__fastcall THP34970A::~THP34970A()
{

     delete thisPtr;
	 delete HP_SerialPort;
}


void __fastcall THP34970A::Execute()
{

}

//---------------------------------------------------------------------------
// Initalize to factory default, then set all inputs to DC Volts, 10 Volt range
ViStatus __fastcall THP34970A::Init()
{
     char idn_buf[256];
     ViStatus errStatus;
     
     delayVPrintf(0,"*RST\n");  // Set to factory default state
     Sleep(1000);//,false);
     delayVPrintf(0,"*CLS\n");  // Clear previous Errors
     Sleep(1000);//,false);
     delayVPrintf(0,"*IDN?\n");  // Get IDeNtity
     Sleep(1000);//,false);
     if (
	  ( (errStatus = delayVScanf (0,"%s",idn_buf))
	    < VI_SUCCESS)
	  || (strncmp(idn_buf, hp34970a_IDN_STRING, strlen(hp34970a_IDN_STRING))))
	  return statusUpdate(0, thisPtr, errStatus );
     
     return VI_SUCCESS;
}
/*****************************************************************************/
ViStatus  THP34970A::ErrorMessage(
     ViStatus   statusCode,
     String  & Message )
{
     char message[256];
     int status  = hp34970a_error_message(0, statusCode, message);

     Message = String(message);
     return status;

}

/*****************************************************************************/
ViStatus THP34970A::hp34970a_error_message(
     ViSession  instrumentHandle,
     ViStatus   statusCode,
     ViPString  message)
/*****************************************************************************/
/*  PARAMETERS                                                               */
/*    ViSession   instrumentHandle (in)                                      */
/*      Instrument Handle returned from hp34970a_init()                      */
/*      May be VI_NULL for this function                                     */
/*    ViStatus    statusCode (in)                                            */
/*      The error return value from an instrument driver function            */
/*    ViPString   message[] (out)                                            */
/*      Error message string.  This is limited to 256 characters.            */
/*****************************************************************************/

{
//     struct    hp34970a_globals *thisPtr;
     ViStatus  errStatus;
     ViUInt32   idx;

     message[0] = 0;

//if (instrumentHandle != VI_NULL)
//    GET_GLOBALS(instrumentHandle, thisPtr)

     if (statusCode == VI_SUCCESS)
     {
	  sprintf(message, hp34970a_MSG_NO_ERRORS);
	  return VI_SUCCESS;
//		return thisPtr->errNumber;
     }

     /*************************************************************/
     /* Search the error message table to see if the error is in  */
     /*   that table.  If it is, copy the corresponding error     */
     /*   message to the output error message.  If context        */
     /*   dependent error messages are being used, append the     */
     /*   context dependent information to the message.           */
     /* If the error is found in the table, exit the routine      */
     /*   successfully.                                           */
     /*************************************************************/

     for (idx=0; idx < (sizeof instrErrMsgTable /
			sizeof(struct instrErrStruct)); idx++)
     {
	  if (instrErrMsgTable[idx].errStatus == statusCode)
	  {
	       strcpy(message, instrErrMsgTable[idx].errMessage);

	       return statusCode;
//			return VI_SUCCESS;
	  }
     }

//	  thisPtr->errNumber = statusCode;
	 delayVPrintf(0, "SYST:ERR?\n");
	 errStatus = delayVScanf(0,"%ld,%[^\r\n]", &(thisPtr->errNumber), thisPtr->errMessage);
	 if(!errStatus)
	  return VI_ERROR_SYSTEM_ERROR;

//	  return VI_SUCCESS;
     return thisPtr->errNumber;
}        /* ----- end of function ----- */



/*****************************************************************************/
ViStatus THP34970A::delayVScanf(
	ViSession  instrumentHandle,
	ViString   scanFmt,
	... )
/*****************************************************************************/
/*  Same as viVScanf, but with a delay added if necessary.                   */
/*                                                                           */
/*  PARAMETERS (same as viVScanf)                                            */
/*    ViSession   instrumentHandle (in)   (*****  NOT USED *****)            */
/*    ViString    scanFmt (in)                                               */
/*    ...                                                                    */
/*****************************************************************************/

{
	ViStatus  errStatus;
	va_list   va;
	char buffer[MAX_BUFFER];
	String recv;


	//this should wait for a full reponse and block otherwise
	errStatus = HP_SerialPort->Recv(recv);

	if(errStatus <= 0)
	{
	  return  HP34970A_INSTR_NUM_ERROR_RS232_F;
	}
	//use the Line recv'd to be the buffer...
	strcpy(buffer, recv.c_str());

	//ues va_start to get past scanFmt in the arg list into this function proto
	va_start(va, scanFmt);
     errStatus = vsscanf(buffer, scanFmt, va);

     va_end(va);  //end of the arglist in the function prototype

//	 if (ppty_SendDelayTime_ms > 0)
//	  Sleep(ppty_SendDelayTime_ms);//, false);

     return errStatus;
}        /* ----- end of function ----- */

/*****************************************************************************/
ViStatus THP34970A::delayVPrintf(
     ViSession  instrumentHandle,
     ViString   printFmt,
     ... )
/*****************************************************************************/
/*  Same as viVPrintf, but with a delay added if necessary.                  */
/*                                                                           */
/*  PARAMETERS (same as viVPrintf)                                           */
/*    ViSession   instrumentHandle (in)  (*****  NOT USED *****)             */
/*    ViString    printFmt (in)                                              */
/*    ...                                                                    */
/*****************************************************************************/

{
	 va_list   va;

     String Send_Line;

     char buffer[MAX_BUFFER];

     va_start(va, printFmt);
	 sprintf(buffer, printFmt, va_arg(va,void *));
     va_end(va);

     if (ppty_SendDelayTime_ms > 0)
	  Sleep(ppty_SendDelayTime_ms);

     Send_Line = buffer;

	 HP_SerialPort->Send(Send_Line);



     return VI_SUCCESS;
}        /* ----- end of function ----- */

/*****************************************************************************/
/*****************************************************************************/
/*****************************************************************************/
/**********************              *****************************************/
/**********************              *****************************************/
/**********************              *****************************************/
/*****************************************************************************/
/*****************************************************************************/
/*****************************************************************************/

ViStatus THP34970A::statusUpdate(
     ViSession  instrumentHandle,
     struct     hp34970a_globals *foo,
     ViStatus   s )
/*****************************************************************************/
/*  PARAMETERS                                                               */
/*    ViSession              instrumentHandle (in)                           */
/*    struct hp34970a_globals *thisPtr (in)                                  */
/*      A pointer to the VISA globals for this VISA session                  */
/*    ViStatus               s (in)                                          */
/*      A driver error return code.                                          */
/*****************************************************************************/

{
     return hp34970a_error_message(
	  0,
	  s,
	  thisPtr->errMessage);

//the rest of this function is garbage...
#if 0
     ViStatus  errStatus;
     ViInt16   eventQ;

//if (thisPtr)
//  thisPtr->errNumber = s;

     /*************************************************************/
     /*  If error query detect is set on and the instrument       */
     /*    has not timed out, then ...                            */
     /*  Read the status byte into eventQ and check the error     */
     /*    bytes.                                                 */
     /*  Potential status byte errors are 0x04 (Query Error),     */
     /*    0x08 (Device Dependent Error), 0x10 (Execution Error), */
     /*    and 0x20 (Command Error).                              */
     /*************************************************************/
     errer
	  thisPtr->errNumber = errStatus;
	 delayVPrintf(0, "SYST:ERR?\n");
	 errStatus = delayVScanf(0,"%ld,%[^\r\n]", &s, thisPtr->errMessage);
	 if(!errStatus)
	  return VI_ERROR_SYSTEM_ERROR;

//    if( (0x04  | 0x08  | 0x10  | 0x20) & eventQ )
//      return hp34970a_INSTR_ERROR_DETECTED;


     return thisPtr->errNumber;
}
return s;
#endif
}        /* ----- end of function ----- */

/******************************************************************************/
ViStatus THP34970A::hp34970a_temperatureMeasure(ViSession instrumentHandle,
     char channelList[],
     int transducer,
     char temperatureReading[])
/******************************************************************************/
{
ViStatus  errStatus;
//     struct hp34970a_globals *thisPtr;
ViChar command0[256];  /* send command buffer */

//     GET_GLOBALS(instrumentHandle, thisPtr)   
  
/**************************************/
/*      Parameter Range Validation    */
/**************************************/
/*	  if (checkChannelString(channelList) != VI_TRUE)
	  return statusUpdate(instrumentHandle, thisPtr, VI_ERROR_PARAMETER2);
	  if (transducer !=  HP34970A_TS_TRANS_BYPASS)								
	  CHK_LONG_RANGE (transducer, HP34970A_TS_TRANS_TOCOUPLE_B, 
	  HP34970A_TS_TRANS_RTD_4WIRE_91,
	  VI_ERROR_PARAMETER3);	
 
	  /**************************************/
/*      Select Command Section        */
/**************************************/

switch  (transducer)
{
 case HP34970A_TS_TRANS_TOCOUPLE_B:
      sprintf (command0,"MEAS:TEMP? TC, B ,(@%s)",channelList);  
      break ;
 case HP34970A_TS_TRANS_TOCOUPLE_E:
      sprintf (command0,"MEAS:TEMP? TC, E ,(@%s)",channelList);
      break ;
 case HP34970A_TS_TRANS_TOCOUPLE_J:
      sprintf (command0,"MEAS:TEMP? TC, J ,(@%s)",channelList);
      break ;
 case HP34970A_TS_TRANS_TOCOUPLE_K:
      sprintf (command0,"MEAS:TEMP? TC, K ,(@%s)",channelList);
      break ;
 case HP34970A_TS_TRANS_TOCOUPLE_N:
      sprintf (command0,"MEAS:TEMP? TC, N ,(@%s)",channelList);
      break ;
 case HP34970A_TS_TRANS_TOCOUPLE_R:
      sprintf (command0,"MEAS:TEMP? TC, R ,(@%s)",channelList);
      break ;
 case HP34970A_TS_TRANS_TOCOUPLE_S:
      sprintf (command0,"MEAS:TEMP? TC, S ,(@%s)",channelList);
      break ;
 case HP34970A_TS_TRANS_TOCOUPLE_T:
      sprintf (command0,"MEAS:TEMP? TC, T ,(@%s)",channelList);
      break ;
      
 case HP34970A_TS_TRANS_TISTOR_2252:
      sprintf (command0,"MEAS:TEMP? THER, 2252 ,(@%s)",channelList);
      break ;
 case HP34970A_TS_TRANS_TISTOR_5000:
      sprintf (command0,"MEAS:TEMP? THER, 5000 ,(@%s)",channelList);
      break ;
 case HP34970A_TS_TRANS_TISTOR_10000:
      sprintf (command0,"MEAS:TEMP? THER, 10000 ,(@%s)",channelList);
      break ;
      
 case HP34970A_TS_TRANS_RTD_85:
      sprintf (command0,"MEAS:TEMP? RTD, 85 ,(@%s)",channelList);
      break ;
 case HP34970A_TS_TRANS_RTD_91:
      sprintf (command0,"MEAS:TEMP? RTD, 91 ,(@%s)",channelList);
      break ;
 case HP34970A_TS_TRANS_RTD_4WIRE_85:
      sprintf (command0,"MEAS:TEMP? FRTD, 85 ,(@%s)",channelList);
      break ;
 case HP34970A_TS_TRANS_RTD_4WIRE_91:
      sprintf (command0,"MEAS:TEMP? FRTD, 91 ,(@%s)",channelList);
      break ;
}					 

   
/**************************************/
/*      Send/Recive  Command Section  */
/**************************************/
 errStatus = delayVPrintf(instrumentHandle,"%s\n",command0);
 if (errStatus < VI_SUCCESS)
	  return statusUpdate(instrumentHandle, thisPtr, errStatus );
 errStatus = delayVScanf (instrumentHandle,"%s%*t",temperatureReading);
 if (errStatus < VI_SUCCESS)
	  return statusUpdate(instrumentHandle, thisPtr, errStatus );

 return statusUpdate(instrumentHandle, thisPtr, errStatus );
}
//---------------------------------------------------------------------------
//Wrapper to hp34970a_voltageMeasure below (provides double return value rather than string)
ViStatus  THP34970A::VoltageMeasure ( ViChar  channelList[],
				      eHP_Voltage_Type VoltageType,
				      eHP_Voltage_Range VoltageRange,
				      eHP_Voltage_Resolution VoltageResolution,
				      double *voltageReading)
{
     char Reading[MAX_BUFFER];
     ViStatus status;

     status = hp34970a_voltageMeasure (0,
				       channelList,
				       VoltageType,
				       VoltageRange,
				       VoltageResolution,
				       Reading);

     *voltageReading = atof(Reading);
     return status;


}

/******************************************************************************/ 
ViStatus  THP34970A::hp34970a_voltageMeasure (ViSession instrumentHandle,
					      ViChar  channelList[],
					      ViInt16 voltageType,
					      ViInt16 voltageRange, ViInt16 resolution,
					      ViChar  voltageReading[])
/******************************************************************************/
{
     ViStatus  errStatus;
//     struct hp34970a_globals *thisPtr;
     ViChar command0[256] = {0};  /* send command buffer */
     ViChar command1[256] = {0};
     ViChar command2[256] = {0};

     /**************************************/
     /*      Select Command Section        */
     /**************************************/
     switch  (voltageType)
     {
     case HP34970A_VM_VTYPE_DC:
     {
	  switch  (voltageRange)
	  {
	  case HP34970A_VM_VRANGE_100MV:
	       sprintf (command0, "CONF:VOLT:DC 0.1,(@%s)",channelList);
	       break ;
	  case HP34970A_VM_VRANGE_1V:
	       sprintf (command0,"CONF:VOLT:DC 1,(@%s)",channelList);
	       break ;
	  case HP34970A_VM_VRANGE_10V:
	       sprintf (command0,"CONF:VOLT:DC 10,(@%s)",channelList);
	       break ;
	  case HP34970A_VM_VRANGE_100V:
	       sprintf (command0,"CONF:VOLT:DC 100,(@%s)",channelList);
	       break ;
	  case HP34970A_VM_VRANGE_300V:
	       sprintf (command0,"CONF:VOLT:DC 300,(@%s)",channelList);
	       break ;
	  case HP34970A_VM_VRANGE_AUTO:
	       sprintf (command0,"CONF:VOLT:DC AUTO ,(@%s)",channelList);
	       break ;
           		
	  }   
	  break ;
     }
     case HP34970A_VM_VTYPE_AC:
       
	  switch  (voltageRange)
	  {
	  case HP34970A_VM_VRANGE_100MV:
	       sprintf (command0,"CONF:VOLT:AC 0.1,(@%s)",channelList);
	       break ;
	  case HP34970A_VM_VRANGE_1V:
	       sprintf (command0,"CONF:VOLT:AC 1,(@%s)",channelList);
	       break ;
	  case HP34970A_VM_VRANGE_10V:
	       sprintf (command0,"CONF:VOLT:AC 10,(@%s)",channelList);
	       break ;
	  case HP34970A_VM_VRANGE_100V:
	       sprintf (command0,"CONF:VOLT:AC 100,(@%s)",channelList);
	       break ;
	  case HP34970A_VM_VRANGE_300V:
	       sprintf (command0,"CONF:VOLT:AC 300,(@%s)",channelList);
	       break ;
	  case HP34970A_VM_VRANGE_AUTO:
	       sprintf (command0,"CONF:VOLT:AC AUTO ,(@%s)",channelList);
	       break ;
	  }
	  break ;
     }
   
     if (voltageType == HP34970A_VM_VTYPE_DC )
	  switch  (resolution)
	  {
	  case HP34970A_VM_RES_4_5DIG:
	       sprintf (command1,"VOLT:DC:NPLC 0.02,(@%s)",channelList);
	       break ;
	  case HP34970A_VM_RES_5_5DIG:
	       sprintf (command1,"VOLT:DC:NPLC 1,(@%s)",channelList);
	       break ;
	  case HP34970A_VM_RES_6_5DIG:
	       sprintf (command1,"VOLT:DC:NPLC 10,(@%s)",channelList);
	       break ;
	  }
	 
     sprintf (command2,"READ?");
     /**************************************/
     /*      Send/Recive  Command Section  */
     /**************************************/
      // ToDo: Move Error Status out of IFs
	 if ((errStatus = delayVPrintf(instrumentHandle,"%s\n",command0))
	 < VI_SUCCESS)
	  return statusUpdate(instrumentHandle, thisPtr, errStatus );
      
     if (voltageType == HP34970A_VM_VTYPE_DC )      										 
	  if ((errStatus = delayVPrintf(instrumentHandle,"%s\n",command1)) 
	      < VI_SUCCESS)
	       return statusUpdate(instrumentHandle, thisPtr, errStatus );


	if ((errStatus = delayVPrintf(instrumentHandle,"%s\n",command2))
	 < VI_SUCCESS)
	  return statusUpdate(instrumentHandle, thisPtr, errStatus );

	if ((errStatus = delayVScanf (instrumentHandle,"%s%*t",voltageReading)) < VI_SUCCESS)
	  return statusUpdate(instrumentHandle, thisPtr, errStatus );


	return statusUpdate(instrumentHandle, thisPtr, errStatus );
}

//---------------------------------------------------------------------------
//Wrapper to hp34970a_byteOutput below
ViStatus  THP34970A::ByteOutput ( ViChar  channelList[], ViInt16 byteOut)
{
	ViStatus status;

	status = hp34970a_byteOutput (0,
				   channelList,
				   byteOut);


	if(status == VI_SUCCESS)
	{
		if(!strcmp(channelList, "201"))
		{
			word = (word & 0xFF00); //zero out the low byte
			word = (word | (byteOut & 0x00FF));
		}
		else
		{
			word = (word & 0x00FF); //zero out the high byte
			word = (word | ((byteOut<<8) & 0xFF00));

          }

	}

	return status;


}

//---------------------------------------------------------------------------
//Wrapper to hp34970a_byteRead below
ViStatus THP34970A::ByteRead (ViChar channelList [],
				 unsigned char *Byte)
{

	ViStatus status;

	unsigned char byte;

	if(!strcmp(channelList, "201"))
	{
		byte = (word & 0xFF);
	}
	else
	{
		byte = (word & 0xFF00) >> 8;
	}

	status = VI_SUCCESS;

	//status = hp34970a_byteRead (0,
	//			 channelList,
	//			 readings);

	//not concerned about returning prematurely here is status is bad
	//first instruction in hp34970a_byteRead is an initialization of readings

	if(status == VI_SUCCESS)
	{
	  //note 'readings' is in scientific notation in ascii
	  //e.g., "2.55000E+02" for 255 integer (meaning all bits are 1's)
//	  byte_d = atof(readings);
	  *Byte = (int)byte;
	}

	return status;


}


/******************************************************************************/                                    
ViStatus THP34970A::hp34970a_byteRead (ViSession instrumentHandle,
				       ViChar channelList [],
				       ViChar readings[])
/******************************************************************************/
{
     ViStatus  errStatus;
//struct hp34970a_globals *thisPtr;
     ViChar command0[256]; 
     
//GET_GLOBALS(instrumentHandle, thisPtr)   
     
     strcpy(readings,"        ");
     
     /**************************************/
     /*      Parameter Range Validation    */
     /**************************************/
     
//    if (checkChannelString(channelList) != VI_TRUE)
//    	return statusUpdate(instrumentHandle, thisPtr, VI_ERROR_PARAMETER2);
     
     /**************************************/
     /*      Select Command Section        */
     /**************************************/
     
     sprintf (command0,"SENS:DIG:DATA:BYTE? (@%s)",channelList); 
     
     /**************************************/
     /*      Send/Recive Command Section   */
     /**************************************/
     
     if ((errStatus = delayVPrintf(instrumentHandle,"%s\n",command0 )) < VI_SUCCESS)
	  return statusUpdate(instrumentHandle, thisPtr, errStatus );
     
     if ((errStatus = delayVScanf(instrumentHandle,"%s%*t",readings)) < VI_SUCCESS)
	  return statusUpdate(instrumentHandle, thisPtr, errStatus );
     
     return statusUpdate(instrumentHandle, thisPtr, errStatus );
     
}
/******************************************************************************/
ViStatus  THP34970A::hp34970a_byteOutput (ViSession instrumentHandle,
					  ViChar  channelList[], ViInt16 byteOut)
/******************************************************************************/
{
     ViStatus  errStatus;
//     struct hp34970a_globals *thisPtr;
     ViChar command0[256];
//GET_GLOBALS(instrumentHandle, thisPtr)


     /**************************************/
     /*      Parameter Range Validation    */
     /**************************************/


/*   CHK_INT_RANGE (byteOut, HP34970A_BO_BYTE_MIN, HP34970A_BO_BYTE_MAX,
     VI_ERROR_PARAMETER3);

     /**************************************/
     /*      Select Command Section        */
     /**************************************/

     sprintf (command0,"SOUR:DIG:DATA:BYTE %d ,(@%s)",byteOut,channelList);


     /**************************************/
     /*      Send Command Section          */
     /**************************************/


     if ((errStatus = delayVPrintf(instrumentHandle,"%s\n",command0))
	 < VI_SUCCESS)
	  return statusUpdate(instrumentHandle, thisPtr, errStatus );

     return statusUpdate(instrumentHandle, thisPtr, errStatus );
}


/******************************************************************************/
ViStatus  THP34970A::hp34970a_resistanceMeasure (ViSession instrumentHandle,
						 ViChar  channelList[],
						 ViInt16 resistanceType,
						 ViInt16 resistanceRange,
						 ViInt16 resolution,
						 ViChar  resistanceReading[]) 
/******************************************************************************/ 
{
     ViStatus  errStatus;
//     struct hp34970a_globals *thisPtr;
     ViChar command0[256];  /* send command buffer */
     ViChar command1[256];
     ViChar command2[256];


     /**************************************/
     /*      Select Command Section        */
     /**************************************/

     switch  (resistanceType)
     {
     case HP34970A_RS_RTYPE_2WIRE:
	  switch (resistanceRange)
	  {
	  case HP34970A_RS_RANGE_100:
	       sprintf (command0,"CONF:RES 100,(@%s)",channelList); 
	       break;
	  case HP34970A_RS_RANGE_1K:
	       sprintf (command0,"CONF:RES 1000,(@%s)",channelList);
	       break;
	  case HP34970A_RS_RANGE_10K:
	       sprintf (command0,"CONF:RES 10000,(@%s)",channelList);
	       break;
	  case HP34970A_RS_RANGE_100K:
	       sprintf (command0,"CONF:RES 100000,(@%s)",channelList);
	       break;
	  case HP34970A_RS_RANGE_1M:
	       sprintf (command0,"CONF:RES 1000000,(@%s)",channelList);
	       break;
	  case HP34970A_RS_RANGE_10M:
	       sprintf (command0,"CONF:RES 10000000,(@%s)",channelList); 
	       break;
	  case HP34970A_RS_RANGE_100M:
	       sprintf (command0,"CONF:RES 100000000,(@%s)",channelList);
	       break;
	  case HP34970A_RS_RANGE_AUTO:
	       sprintf (command0,"CONF:RES AUTO ,(@%s)",channelList); 
	       break;
	  }     
	  switch  (resolution)
	  {
	  case HP34970A_RS_RES_4_5DIG:
	       sprintf (command1,"SENS:RES:NPLC 0.02,(@%s)",channelList);
	       break ;
	  case HP34970A_RS_RES_5_5DIG:
	       sprintf (command1 ,"SENS:RES:NPLC 1,(@%s)",channelList);
	       break ;
	  case HP34970A_RS_RES_6_5DIG:
	       sprintf (command1 ,"SENS:RES:NPLC 10,(@%s)",channelList);
	       break ;
	  }     
	  break ;
     case HP34970A_RS_RTYPE_4WIRE:
	  switch (resistanceRange)
	  {
	  case HP34970A_RS_RANGE_100:
	       sprintf (command0,"CONF:FRES 100,(@%s)",channelList); 
	       break;
	  case HP34970A_RS_RANGE_1K:
	       sprintf (command0,"CONF:FRES 1000,(@%s)",channelList);
	       break;
	  case HP34970A_RS_RANGE_10K:
	       sprintf (command0,"CONF:FRES 10000,(@%s)",channelList);
	       break;
	  case HP34970A_RS_RANGE_100K:
	       sprintf (command0,"CONF:FRES 100000,(@%s)",channelList);
	       break;
	  case HP34970A_RS_RANGE_1M:
	       sprintf (command0,"CONF:FRES 1000000,(@%s)",channelList);
	       break;
	  case HP34970A_RS_RANGE_10M:
	       sprintf (command0,"CONF:FRES 10000000,(@%s)",channelList);
	       break;
	  case HP34970A_RS_RANGE_100M:
	       sprintf (command0,"CONF:FRES 100000000,(@%s)",channelList);
	       break;
	  case HP34970A_RS_RANGE_AUTO:
	       sprintf (command0,"CONF:FRES AUTO ,(@%s)",channelList);
	       break;
	  }     
	  switch  (resolution)
	  {
	  case HP34970A_RS_RES_4_5DIG:
	       sprintf (command1,"SENS:FRES:NPLC 0.02,(@%s)",channelList);
	       break ;
	  case HP34970A_RS_RES_5_5DIG:
	       sprintf (command1,"SENS:FRES:NPLC 1,(@%s)",channelList);
	       break ;
	  case HP34970A_RS_RES_6_5DIG:
	       sprintf (command1,"SENS:FRES:NPLC 10,(@%s)",channelList);
	       break ;
	  }     
	  break ;
     }

     sprintf (command2,"READ?");  
   
     /**************************************/
     /*      Send/Recive  Command Section  */
     /**************************************/
   
     if ((errStatus = delayVPrintf(instrumentHandle,"%s\n",command0)) 
	 < VI_SUCCESS)
	  return statusUpdate(instrumentHandle, thisPtr, errStatus );
      
     if ((errStatus = delayVPrintf(instrumentHandle,"%s\n",command1))
	 < VI_SUCCESS)
	  return statusUpdate(instrumentHandle, thisPtr, errStatus );
      
     if ((errStatus = delayVPrintf(instrumentHandle,"%s\n",command2)) 
	 < VI_SUCCESS)
	  return statusUpdate(instrumentHandle, thisPtr, errStatus );
      
     if ((errStatus = delayVScanf (instrumentHandle,"%s%*t",resistanceReading)) < VI_SUCCESS)
	  return statusUpdate(instrumentHandle, thisPtr, errStatus );
   

     return statusUpdate(instrumentHandle, thisPtr, errStatus );
}


/******************************************************************************/ 
ViStatus  THP34970A::hp34970a_currentMeasure (ViSession instrumentHandle,
					      ViChar  channelList[],
					      ViInt16 currentType,
					      ViInt16 currentRange, ViInt16 resolution,
					      ViChar  currentReading[])
/******************************************************************************/
{
     ViStatus  errStatus;
//     struct hp34970a_globals *thisPtr;
     ViChar command0[256];  /* send command buffer */
     ViChar command1[256];
     ViChar command2[256];

     /**************************************/
     /*      Select Command Section        */
     /**************************************/
     switch  (currentType)
     {
     case HP34970A_CM_CTYPE_DC:
     {
	  switch  (currentRange)
	  {
	  case HP34970A_CM_CRANGE_10MA:
	       sprintf (command0, "CONF:CURR:DC 0.01,(@%s)",channelList);
	       break ;
	  case HP34970A_CM_CRANGE_100MA:
	       sprintf (command0,"CONF:CURR:DC .1,(@%s)",channelList);
	       break ;
	  case HP34970A_CM_CRANGE_1A:
	       sprintf (command0,"CONF:CURR:DC 1,(@%s)",channelList);
	       break ;
	  case HP34970A_CM_CRANGE_AUTO:
	       sprintf (command0,"CONF:CURR:DC AUTO,(@%s)",channelList); 
	       break ;
	  }  
	  switch  (resolution)
	  {
	  case HP34970A_CM_RES_4_5DIG:
	       sprintf (command1,"CURR:DC:NPLC 0.02,(@%s)",channelList);
	       break ;
	  case HP34970A_CM_RES_5_5DIG:
	       sprintf (command1,"CURR:DC:NPLC 1,(@%s)",channelList);
	       break ;
	  case HP34970A_CM_RES_6_5DIG:
	       sprintf (command1,"CURR:DC:NPLC 10,(@%s)",channelList);
	       break ;
	  }
	  break ;
     }
     case HP34970A_CM_CTYPE_AC:
	  switch  (currentRange)
	  {
	  case HP34970A_CM_CRANGE_10MA:
	       sprintf (command1, "CONF:CURR:AC 0.01,(@%s)",channelList);
	       break ;
	  case HP34970A_CM_CRANGE_100MA:
	       sprintf (command1,"CONF:CURR:AC .1,(@%s)",channelList);
	       break ;
	  case HP34970A_CM_CRANGE_1A:
	       sprintf (command1,"CONF:CURR:AC 1,(@%s)",channelList);
	       break ;
	  case HP34970A_CM_CRANGE_AUTO:
	       sprintf (command1,"CONF:CURR:AC AUTO ,(@%s)",channelList);
	       break ;
	  }
	  break ;
     }
     sprintf (command2,"READ?");  
   
     /**************************************/
     /*      Send/Recive  Command Section  */
     /**************************************/
     if (  currentType ==  HP34970A_CS_CTYPE_DC)
	  if ((errStatus = delayVPrintf(instrumentHandle,"%s\n",command0))
	      < VI_SUCCESS)
	       return statusUpdate(instrumentHandle, thisPtr, errStatus );

     if ((errStatus = delayVPrintf(instrumentHandle,"%s\n",command1))
	 < VI_SUCCESS)
	  return statusUpdate(instrumentHandle, thisPtr, errStatus );

     if ((errStatus = delayVPrintf(instrumentHandle,"%s\n",command2))
	 < VI_SUCCESS)
	  return statusUpdate(instrumentHandle, thisPtr, errStatus );

     if ((errStatus = delayVScanf (instrumentHandle,"%s%*t",currentReading)) < VI_SUCCESS)
	  return statusUpdate(instrumentHandle, thisPtr, errStatus );


     return statusUpdate(instrumentHandle, thisPtr, errStatus );
}

/////////////////////////////////////////////////////////////////////////////
ViStatus  THP34970A::FreqPeriodMeasure (  ViChar  ChannelList[],
					  eHP_Freq_Type MeasureType,
					  eHP_Freq_ApertureTime ApertureTime,
					  double *FrequencyPeriodReading)
{
     char Reading[MAX_BUFFER];
     ViStatus status;

     status = hp34970a_freqPeriodMeasure (0,
					  ChannelList,
					  MeasureType,
					  ApertureTime,
					  Reading);
     
     *FrequencyPeriodReading = atof(Reading);
     return status;


     
}


/******************************************************************************/
ViStatus  THP34970A::hp34970a_freqPeriodMeasure (ViSession instrumentHandle,
						 ViChar  channelList[],
						 ViInt16 measureType,
						 ViInt32 apertureTime,
						 ViChar  frequencyPeriodReading[])
/******************************************************************************/
{
     ViStatus  errStatus;
//     struct hp34970a_globals *thisPtr;
     ViChar command0[256];  /* send command buffer */
     ViChar command1[256];
     ViChar command2[256];
     int WaitTime;


     /**************************************/
     /*      Select Command Section        */
     /**************************************/

     switch  (measureType)
     {
     case HP34970A_FPM_TYPE_FREQ:
     {
	  sprintf (command0, "CONF:FREQ (@%s)",channelList);
	  switch  (apertureTime)
	  {
	  case HP34970A_FPM_APER_10MS:
	       sprintf (command1, "SENSE:FREQ:APER 0.01,(@%s)",channelList);
	       break ;
	  case HP34970A_FPM_APER_100MS:
	       sprintf (command1,"SENSE:FREQ:APER 0.1,(@%s)",channelList);
	       break ;
	  case HP34970A_FPM_APER_1SEC:
	       sprintf (command1,"SENSE:FREQ:APER 1,(@%s)",channelList);
	       break ;
	  }
	  break ;
     }
     case HP34970A_FPM_TYPE_PERIOD:
     {
	  sprintf (command0, "CONF:PER (@%s)",channelList);
	  switch  (apertureTime)
	  {
	  case HP34970A_FPM_APER_10MS:
	       sprintf (command1, "SENSE:PER:APER 0.01,(@%s)",channelList);
	       WaitTime = 40;
	       break ;
	  case HP34970A_FPM_APER_100MS:
	       sprintf (command1,"SENSE:PER:APER 0.1,(@%s)",channelList);
	       WaitTime = 400;
	       break ;
	  case HP34970A_FPM_APER_1SEC:
	       sprintf (command1,"SENSE:PER:APER 1,(@%s)",channelList);
	       WaitTime = 4000;
	       break ;
	  }
	  break ;
     }
     }
     sprintf (command2,"READ?");
     /**************************************/
     /*      Send/Recive  Command Section  */
     /**************************************/

     if ((errStatus = delayVPrintf(instrumentHandle,"%s\n",command0))
	 < VI_SUCCESS)
	  return statusUpdate(instrumentHandle, thisPtr, errStatus );
     if ((errStatus = delayVPrintf(instrumentHandle,"%s\n",command1))
	 < VI_SUCCESS)
	  return statusUpdate(instrumentHandle, thisPtr, errStatus );
     if ((errStatus = delayVPrintf(instrumentHandle,"%s\n",command2))
	 < VI_SUCCESS)
	  return statusUpdate(instrumentHandle, thisPtr, errStatus );
     //dcm: added code to wait for integration time to prevent Query interrupted errors
//	Sleep(WaitTime);

     if ((errStatus = delayVScanf (instrumentHandle,"%s%*t",frequencyPeriodReading)) < VI_SUCCESS)
	  return statusUpdate(instrumentHandle, thisPtr, errStatus );


     Sleep(WaitTime);
     return statusUpdate(instrumentHandle, thisPtr, errStatus );
}

