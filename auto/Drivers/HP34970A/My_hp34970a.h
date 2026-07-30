/*****************************************************************************/
/*  hp34970a.h                                                               */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*  Driver for hp34970a, $instrument desc$                                   */
/*  Driver Version: A.00.04   Dec     2002									 */
/*    																		 */
/*    Changes																 */
/*    +Channel error verification by slot 101 to 150, 201 to 250, 301 to 350.*/
/*    +Function hp34970a_readArray fixed to read more than 1500 points with  */
/*     time and channel stamp.												 */
/*   +Parameters of hp34970a_readArray in Example 5 and 6 on help file were  */
/*     fixed																 */
/*    +Description of how to create a command button was corrected.  		 */
/*****************************************************************************/

#ifndef hp34970a_INCLUDE 
#define hp34970a_INCLUDE
//#include "vpptype.h"

/* Used for "C" externs in C++ */
#if defined(__cplusplus) || defined(__cplusplus__)
extern "C" {
#endif

/*****************************************************************************/
/*  STANDARD SECTION                                                         */
/*  Constants and function prototypes for Agilent standard functions.        */
/*****************************************************************************/
        /*****************************************************/
        /*  Standard constant error conditions returned      */
        /*  by driver functions.                             */
        /*    Agilent Common Error numbers start at BFFC0D00 */
        /*    The parameter errors extend the number of      */
        /*      errors over the eight defined in VPP 3.4     */
        /*****************************************************/

#define hp34970a_INSTR_ERROR_NULL_PTR      (_VI_ERROR+0x3FFC0D02L) /* 0xBFFC0D02 */
#define hp34970a_INSTR_ERROR_RESET_FAILED  (_VI_ERROR+0x3FFC0D03L) /* 0xBFFC0D03 */
#define hp34970a_INSTR_ERROR_UNEXPECTED    (_VI_ERROR+0x3FFC0D04L) /* 0xBFFC0D04 */
#define hp34970a_INSTR_ERROR_INV_SESSION   (_VI_ERROR+0x3FFC0D05L) /* 0xBFFC0D05 */
#define hp34970a_INSTR_ERROR_LOOKUP        (_VI_ERROR+0x3FFC0D06L) /* 0xBFFC0D06 */
#define hp34970a_INSTR_ERROR_DETECTED      (_VI_ERROR+0x3FFC0D07L) /* 0xBFFC0D07 */
#define hp34970a_INSTR_NO_LAST_COMMA       (_VI_ERROR+0x3FFC0D08L) /* 0xBFFC0D08 */ 

#define hp34970a_INSTR_ERROR_PARAMETER9    (_VI_ERROR+0x3FFC0D20L) /* 0xBFFC0D20 */
#define hp34970a_INSTR_ERROR_PARAMETER10   (_VI_ERROR+0x3FFC0D21L) /* 0xBFFC0D21 */
#define hp34970a_INSTR_ERROR_PARAMETER11   (_VI_ERROR+0x3FFC0D22L) /* 0xBFFC0D22 */
#define hp34970a_INSTR_ERROR_PARAMETER12   (_VI_ERROR+0x3FFC0D23L) /* 0xBFFC0D23 */
#define hp34970a_INSTR_ERROR_PARAMETER13   (_VI_ERROR+0x3FFC0D24L) /* 0xBFFC0D24 */
#define hp34970a_INSTR_ERROR_PARAMETER14   (_VI_ERROR+0x3FFC0D25L) /* 0xBFFC0D25 */
#define hp34970a_INSTR_ERROR_PARAMETER15   (_VI_ERROR+0x3FFC0D26L) /* 0xBFFC0D26 */
#define hp34970a_INSTR_ERROR_PARAMETER16   (_VI_ERROR+0x3FFC0D27L) /* 0xBFFC0D27 */
#define hp34970a_INSTR_ERROR_PARAMETER17   (_VI_ERROR+0x3FFC0D28L) /* 0xBFFC0D28 */
#define hp34970a_INSTR_ERROR_PARAMETER18   (_VI_ERROR+0x3FFC0D29L) /* 0xBFFC0D29 */

	 /* Instrument specific*/
#define HP34970A_INSTR_NUM_ERROR_INVALID_CHAR       	  -101
#define HP34970A_INSTR_NUM_ERROR_SYNTAX_ERROR       	  -102
#define HP34970A_INSTR_NUM_ERROR_INVALID_SEPARATOR  	  -103
#define HP34970A_INSTR_NUM_ERROR_DATA_TYPE_ERROR		  -104
#define HP34970A_INSTR_NUM_ERROR_GET_NOT_ALLOWED    	  -105
#define HP34970A_INSTR_NUM_ERROR_PARAMETER_NOT_ALL  	  -108
#define HP34970A_INSTR_NUM_ERROR_MISSING_PARAMETER  	  -109
#define HP34970A_INSTR_NUM_ERROR_MNEMONIC_TOO_LONG  	  -112
#define HP34970A_INSTR_NUM_ERROR_UNDEFINED_HEADER   	  -113
#define HP34970A_INSTR_NUM_ERROR_INV_CHAR_IN_NUM		  -121
#define HP34970A_INSTR_NUM_ERROR_NUMERIC_OV		  		  -123
#define HP34970A_INSTR_NUM_ERROR_TOO_MANY_DIGITS	  	  -124
#define HP34970A_INSTR_NUM_ERROR_INV_SUFFIX				  -131
#define HP34970A_INSTR_NUM_ERROR_SUFFIX_NOT_ALL    		  -138
#define HP34970A_INSTR_NUM_ERROR_CHARACTER_DATA	   		  -148
#define HP34970A_INSTR_NUM_ERROR_INVALID_STRING_D  		  -151
#define HP34970A_INSTR_NUM_ERROR_STR_DATA_NOT_ALL   	  -158
#define HP34970A_INSTR_NUM_ERROR_BLOCK_DATA_ERR     	  -160
#define HP34970A_INSTR_NUM_ERROR_BLOCK_DATA_ERR1     	  -161
#define HP34970A_INSTR_NUM_ERROR_BLOCK_DATA_ERR2     	  -162
#define HP34970A_INSTR_NUM_ERROR_BLOCK_DATA_ERR3     	  -163
#define HP34970A_INSTR_NUM_ERROR_BLOCK_DATA_ERR4     	  -164
#define HP34970A_INSTR_NUM_ERROR_BLOCK_DATA_ERR5     	  -165
#define HP34970A_INSTR_NUM_ERROR_BLOCK_DATA_ERR6     	  -166
#define HP34970A_INSTR_NUM_ERROR_BLOCK_DATA_ERR7     	  -167
#define HP34970A_INSTR_NUM_ERROR_BLOCK_DATA_ERR8     	  -168
#define HP34970A_INSTR_NUM_ERROR_EXPRESSION_ERR	   		  -170
#define HP34970A_INSTR_NUM_ERROR_EXPRESSION_ERR1   		  -171
#define HP34970A_INSTR_NUM_ERROR_EXPRESSION_ERR2   		  -172
#define HP34970A_INSTR_NUM_ERROR_EXPRESSION_ERR3   		  -173
#define HP34970A_INSTR_NUM_ERROR_EXPRESSION_ERR4   		  -174
#define HP34970A_INSTR_NUM_ERROR_EXPRESSION_ERR5   		  -175
#define HP34970A_INSTR_NUM_ERROR_EXPRESSION_ERR6   		  -176
#define HP34970A_INSTR_NUM_ERROR_EXPRESSION_ERR7   		  -177
#define HP34970A_INSTR_NUM_ERROR_EXPRESSION_ERR8   		  -178
#define HP34970A_INSTR_NUM_ERROR_TRG_IGNORED       		  -211
#define HP34970A_INSTR_NUM_ERROR_INIT_IGNORED      		  -213
#define HP34970A_INSTR_NUM_ERROR_TRG_DEADLOK      		  -214
#define HP34970A_INSTR_NUM_ERROR_SET_CONFLICT     	      -221						   
#define HP34970A_INSTR_NUM_ERROR_DATA_OUT_RANGE     	  -222
#define HP34970A_INSTR_NUM_ERROR_TOO_MUCH_DATA      	  -223
#define HP34970A_INSTR_NUM_ERROR_ILLEG_PARAM_VAL    	  -224
#define HP34970A_INSTR_NUM_ERROR_DATA_STALE         	  -230
#define HP34970A_INSTR_NUM_ERROR_SELF_TEST_FAIL	  		  -330
#define HP34970A_INSTR_NUM_ERROR_TOO_MANY_ERR	   		  -350
#define HP34970A_INSTR_NUM_ERROR_QUERY_INTERR	 		  -410
#define HP34970A_INSTR_NUM_ERROR_QUERY_UNTERMIN	   		  -420
#define HP34970A_INSTR_NUM_ERROR_QUERY_DEADLOCKED   	  -430
#define HP34970A_INSTR_NUM_ERROR_QUERY_UN_A_I_R     	  -440
/* Positive errors*/									  
#define HP34970A_INSTR_NUM_ERROR_I_UART_FRAMING     	   501
#define HP34970A_INSTR_NUM_ERROR_I_UART_OVERRUN     	   502
#define HP34970A_INSTR_NUM_ERROR_RS232_F            	   511
#define HP34970A_INSTR_NUM_ERROR_RS232_O			   	   512
#define HP34970A_INSTR_NUM_ERROR_RS232_P			   	   513
#define HP34970A_INSTR_NUM_ERROR_COMMAND_ALL        	   514
#define HP34970A_INSTR_NUM_ERROR_INP_BUF_OV        		   521
#define HP34970A_INSTR_NUM_ERROR_OUTP_BUF_OV			   522
#define HP34970A_INSTR_NUM_ERROR_INSUF_MEM		  		   531
#define HP34970A_INSTR_NUM_ERROR_ACHIVE_REQ_RES     	   532
#define HP34970A_INSTR_NUM_ERROR_OVERLOAD_MATH	   		   540
#define HP34970A_INSTR_NUM_ERROR_COMM_NOT_ALL	   		   550
#define HP34970A_INSTR_NUM_ERROR_FRONT_PANEL        	   601
#define HP34970A_INSTR_NUM_ERROR_RAM_R_W            	   602
#define HP34970A_INSTR_NUM_ERROR_A_D_SYNC           	   603
#define HP34970A_INSTR_NUM_ERROR_A_D_SLOPE          	   604
#define HP34970A_INSTR_NUM_ERROR_CAL_RUNDOWN        	   605
#define HP34970A_INSTR_NUM_ERROR_RUND_GAIN         		   606
#define HP34970A_INSTR_NUM_ERROR_RUND_NOISY         	   607
#define HP34970A_INSTR_NUM_ERROR_SERIAL_CONF        	   608
#define HP34970A_INSTR_NUM_ERROR_DC_GAIN_X1		   		   609
#define HP34970A_INSTR_NUM_ERROR_DC_GAIN_X10		   	   610
#define HP34970A_INSTR_NUM_ERROR_DC_GAIN_X100	   		   611
#define HP34970A_INSTR_NUM_ERROR_OHMS_500          		   612
#define HP34970A_INSTR_NUM_ERROR_OHMS_5             	   613
#define HP34970A_INSTR_NUM_ERROR_DC_1000            	   614
#define HP34970A_INSTR_NUM_ERROR_OHMS_10            	   615
#define HP34970A_INSTR_NUM_ERROR_DC_CURR_F          	   616
#define HP34970A_INSTR_NUM_ERROR_OHMS_100          		   617
#define HP34970A_INSTR_NUM_ERROR_DC_HIGH            	   618
#define HP34970A_INSTR_NUM_ERROR_OHMS_1            		   619
#define HP34970A_INSTR_NUM_ERROR_AC_RMS_ZERO        	   620
#define HP34970A_INSTR_NUM_ERROR_AC_RMS_FULL        	   621
#define HP34970A_INSTR_NUM_ERROR_FREC_COUNT        		   622
#define HP34970A_INSTR_NUM_ERROR_CAL_PRECH          	   623
#define HP34970A_INSTR_NUM_ERROR_UN_SENS_LINE_F    		   624
#define HP34970A_INSTR_NUM_ERROR_I_O_RESPOND        	   625
#define HP34970A_INSTR_NUM_ERROR_I_O_FAIL           	   626
#define HP34970A_INSTR_NUM_ERROR_CAL_SEC_DIS			   701
#define HP34970A_INSTR_NUM_ERROR_CAL_SEC				   702
#define HP34970A_INSTR_NUM_ERROR_INVALID_S_CODE    		   703
#define HP34970A_INSTR_NUM_ERROR_S_CODE_LONG        	   704
#define HP34970A_INSTR_NUM_ERROR_CAL_ABORT          	   705
#define HP34970A_INSTR_NUM_ERROR_CAL_VAL_OUT        	   706
#define HP34970A_INSTR_NUM_ERROR_CAL_SIG_MEAS       	   707
#define HP34970A_INSTR_NUM_ERROR_CAL_SIG_FREQ      		   708
#define HP34970A_INSTR_NUM_ERROR_NO_CAL             	   709
#define HP34970A_INSTR_NUM_ERROR_FULL_SCALE         	   710
#define HP34970A_INSTR_NUM_ERROR_CAL_DCV            	   720
#define HP34970A_INSTR_NUM_ERROR_CAL_DCI            	   721
#define HP34970A_INSTR_NUM_ERROR_CAL_RES           		   722
#define HP34970A_INSTR_NUM_ERROR_CAL_FRES           	   723
#define HP34970A_INSTR_NUM_ERROR_EXTEN_RES          	   724
#define HP34970A_INSTR_NUM_ERROR_500V_DC           		   725
#define HP34970A_INSTR_NUM_ERROR_PRECHARGE_DAC      	   730
#define HP34970A_INSTR_NUM_ERROR_A_D_TURNOVER      		   731
#define HP34970A_INSTR_NUM_ERROR_AC_FLAT            	   732
#define HP34970A_INSTR_NUM_ERROR_AC_LOW             	   733
#define HP34970A_INSTR_NUM_ERROR_AC_LOW_FREQ        	   734
#define HP34970A_INSTR_NUM_ERROR_AC_RMS_NOISE       	   735
#define HP34970A_INSTR_NUM_ERROR_AC_RMS_100		  		   736
#define HP34970A_INSTR_NUM_ERROR_CAL_S_S			  	   740
#define HP34970A_INSTR_NUM_ERROR_CAL_S_D			  	   741
#define HP34970A_INSTR_NUM_ERROR_CAL_DCV_CORR     	       742
#define HP34970A_INSTR_NUM_ERROR_CAL_DCI_CORR   	       743
#define HP34970A_INSTR_NUM_ERROR_CAL_RES_CORR   	 	   744
#define HP34970A_INSTR_NUM_ERROR_CAL_FRES_CORR     		   745
#define HP34970A_INSTR_NUM_ERROR_CAL_AC			   		   746
#define HP34970A_INSTR_NUM_ERROR_CAL_HPIB		   		   747
#define HP34970A_INSTR_NUM_ERROR_CAL_INTERNAL	   		   748
															  
        /***************************************************/
        /*  Constants used by system status functions      */
        /*    These defines are bit numbers which define   */
        /*    the operation and questionable registers.    */
        /*    They are instrument specific.                */
        /***************************************************/

#define hp34970a_QUES_BIT0          1
#define hp34970a_QUES_BIT1          2
#define hp34970a_QUES_BIT2          4
#define hp34970a_QUES_BIT3          8
#define hp34970a_QUES_BIT4         16
#define hp34970a_QUES_BIT5         32
#define hp34970a_QUES_BIT6         64
#define hp34970a_QUES_BIT7        128
#define hp34970a_QUES_BIT8        256
#define hp34970a_QUES_BIT9        512
#define hp34970a_QUES_BIT10      1024
#define hp34970a_QUES_BIT11      2048
#define hp34970a_QUES_BIT12      4096
#define hp34970a_QUES_BIT13      8192
#define hp34970a_QUES_BIT14     16384
#define hp34970a_QUES_BIT15     32768

#define hp34970a_OPER_BIT0          1
#define hp34970a_OPER_BIT1          2
#define hp34970a_OPER_BIT2          4
#define hp34970a_OPER_BIT3          8
#define hp34970a_OPER_BIT4         16
#define hp34970a_OPER_BIT5         32
#define hp34970a_OPER_BIT6         64
#define hp34970a_OPER_BIT7        128
#define hp34970a_OPER_BIT8        256
#define hp34970a_OPER_BIT9        512
#define hp34970a_OPER_BIT10      1024
#define hp34970a_OPER_BIT11      2048
#define hp34970a_OPER_BIT12      4096
#define hp34970a_OPER_BIT13      8192
#define hp34970a_OPER_BIT14     16384
#define hp34970a_OPER_BIT15     32768

        /***************************************************/
        /*  Constants used by function hp34970a_timeOut    */
        /***************************************************/

#define hp34970a_TIMEOUT_MAX         2147483647L
#define hp34970a_TIMEOUT_MIN         0L

        /***************************************************/
        /*  Required plug and play functions from VPP-3.1  */
        /***************************************************/

/*ViStatus _VI_FUNC hp34970a_init
                        (ViRsrc     resourceName,
                         ViBoolean  IDQuery,
                         ViBoolean  resetDevice,
                         ViPSession instrumentHandle);

ViStatus _VI_FUNC hp34970a_close
                        (ViSession  instrumentHandle);

ViStatus _VI_FUNC hp34970a_reset
                        (ViSession  instrumentHandle);

ViStatus _VI_FUNC hp34970a_self_test
                        (ViSession  instrumentHandle,
                         ViPInt16   selfTestResult,
                         ViPString  selfTestMessage);

ViStatus _VI_FUNC hp34970a_error_query
                        (ViSession  instrumentHandle,
                         ViPInt32   errorCode,
                         ViPString  errorMessage);

ViStatus _VI_FUNC hp34970a_error_message
                        (ViSession  instrumentHandle,
                         ViStatus   statusCode,
                         ViPString  message);

ViStatus _VI_FUNC hp34970a_revision_query
                        (ViSession  instrumentHandle,
                         ViPString  instrumentDriverRevision,
                         ViPString  firmwareRevision);

*/
        /***************************************************/
        /*  Agilent standard utility functions             */
        /***************************************************/

/*ViStatus _VI_FUNC hp34970a_timeOut
                        (ViSession  instrumentHandle,
                         ViInt32    setTimeOut);

ViStatus _VI_FUNC hp34970a_timeOut_Q
                        (ViSession  instrumentHandle,
                         ViPInt32   timeOut);

ViStatus _VI_FUNC hp34970a_errorQueryDetect
                        (ViSession  instrumentHandle,
                         ViBoolean  setErrorQueryDetect);

ViStatus _VI_FUNC hp34970a_errorQueryDetect_Q
                        (ViSession  instrumentHandle,
                         ViPBoolean errorQueryDetect);

ViStatus _VI_FUNC hp34970a_dcl
                        (ViSession  instrumentHandle);

ViStatus _VI_FUNC hp34970a_opc_Q
                        (ViSession  instrumentHandle,
                         ViPBoolean instrumentReady);


        /***************************************************/
        /*  Agilent standard status functions              */
        /***************************************************/

/*ViStatus _VI_FUNC hp34970a_readStatusByte_Q
                        (ViSession  instrumentHandle,
                         ViPInt16   statusByte);

ViStatus _VI_FUNC hp34970a_operEvent_Q
                        (ViSession  instrumentHandle,
                         ViPInt32   operationEventRegister);

ViStatus _VI_FUNC hp34970a_operCond_Q
                        (ViSession  instrumentHandle,
                         ViPInt32   operationConditionRegister );

ViStatus _VI_FUNC hp34970a_quesEvent_Q
                        (ViSession  instrumentHandle,
                         ViPInt32   questionableEventRegister );

ViStatus _VI_FUNC hp34970a_quesCond_Q
                        (ViSession  instrumentHandle,
                         ViPInt32   questionableConditionRegister );


        /***************************************************/
        /*  Agilent standard command passthrough functions */
        /***************************************************/

/*ViStatus _VI_FUNC hp34970a_cmd
                        (ViSession  instrumentHandle,
                         ViString   sendStringCommand);

ViStatus _VI_FUNC hp34970a_cmdString_Q
                        (ViSession  instrumentHandle,
                         ViString   queryStringCommand,
	                     ViInt32    stringSize,
                         ViPString  stringResult);

ViStatus _VI_FUNC hp34970a_cmdInt
                        (ViSession  instrumentHandle,
                         ViString   sendIntegerCommand,
                         ViInt32    sendInteger);

ViStatus _VI_FUNC hp34970a_cmdInt16_Q
                        (ViSession  instrumentHandle,
                         ViString   queryI16Command,
                         ViPInt16   i16Result);

ViStatus _VI_FUNC hp34970a_cmdInt32_Q
                        (ViSession  instrumentHandle,
                         ViString   queryI32Command,
                         ViPInt32   i32Result);

/* ViStatus _VI_FUNC hp34970a_cmdInt16Arr_Q
                        (ViSession  instrumentHandle,
                         ViString   queryI16ArrayCommand,
                         ViInt32    i16ArraySize,
                         ViInt16    i16ArrayResult[],
                         ViPInt32   i16ArrayCount); */

/* ViStatus _VI_FUNC hp34970a_cmdInt32Arr_Q
                        (ViSession  instrumentHandle,
                         ViString   queryI32ArrayCommand,
                         ViInt32    i32ArraySize,
                         ViInt32    i32ArrayResult[],
                         ViPInt32   i32ArrayCount); */

/*ViStatus _VI_FUNC hp34970a_cmdReal
                        (ViSession  instrumentHandle,
                         ViString   sendRealCommand,
                         ViReal64   sendReal);

ViStatus _VI_FUNC hp34970a_cmdReal64_Q
                        (ViSession  instrumentHandle,
                         ViString   queryRealCommand,
                         ViPReal64  realResult);

/* End of Agilent standard declarations */
/*---------------------------------------------------------------------------*/

/****************************************************************/
/*= Instrument Specific Constants   ============================*/
/****************************************************************/

/*****************************************************/
/*   All the constants names are constructed as      */
/* follows:											 */
/*     Name = Instrument name + function id +        */
/*            parameter id + constant name           */
/*****************************************************/
   /*****************************************************/
   /* Constants used by hp34790a_scanner                */
   /*****************************************************/

	/* Number Of Sweeps range */
#define HP34970A_SCAN_NOS_MIN      1
#define HP34970A_SCAN_NOS_MAX 	   50000
#define HP34970A_SCAN_NOS_BYPASS    -100

	/* Sweep value range */
#define HP34970A_SCAN_SWV_MIN	   0.000
#define HP34970A_SCAN_SWV_MAX	   359999.999
#define HP34970A_SCAN_SWV_BYPASS   -100.0

	/* Include Channel And Time control */
#define HP34970A_SCAN_INCL_NO         0
#define HP34970A_SCAN_INCL_YES        1
#define HP34970A_SCAN_INCL_BYPASS	  2


   /*****************************************************/
   /* Constants used by hp34790a_temperatureSetup       */
   /*****************************************************/ 

   /* Transducer control */
#define HP34970A_TS_TRANS_TOCOUPLE_B            0
#define HP34970A_TS_TRANS_TOCOUPLE_E	        1
#define HP34970A_TS_TRANS_TOCOUPLE_J		    2
#define HP34970A_TS_TRANS_TOCOUPLE_K		    3
#define HP34970A_TS_TRANS_TOCOUPLE_N		    4
#define HP34970A_TS_TRANS_TOCOUPLE_R		    5
#define HP34970A_TS_TRANS_TOCOUPLE_S		    6
#define HP34970A_TS_TRANS_TOCOUPLE_T		    7
#define HP34970A_TS_TRANS_TISTOR_2252		    8
#define HP34970A_TS_TRANS_TISTOR_5000		    9
#define HP34970A_TS_TRANS_TISTOR_10000 		    10
#define HP34970A_TS_TRANS_RTD_85	   			11
#define HP34970A_TS_TRANS_RTD_91	   			12
#define HP34970A_TS_TRANS_RTD_4WIRE_85 		  	13
#define HP34970A_TS_TRANS_RTD_4WIRE_91 			14
#define HP34970A_TS_TRANS_BYPASS                15

   /* Reference Junction control */
#define HP34970A_TS_REF_JUN_INTERNAL            0
#define HP34970A_TS_REF_JUN_EXTERNAL	   	    1
#define HP34970A_TS_REF_JUN_FIXED			    2	   
#define HP34970A_TS_REF_JUN_BYPASS              3

   /* Reference Temperature Limits in °C */
#define HP34970A_TS_REF_TEMPE_MIN               -20
#define HP34970A_TS_REF_TEMPE_MAX               80		   
#define HP34970A_TS_REF_TEMPE_BYPASS            -100

   /* Reference Resistance Limits in Ohms */
#define HP34970A_TS_REF_RES_MIN                 49
#define HP34970A_TS_REF_RES_MAX                 2100	  
#define HP34970A_TS_REF_RES_BYPASS              -100

   /* Measure Units  */
#define HP34970A_TS_UNIT_CELSIUS                0
#define HP34970A_TS_UNIT_KELVIN					1
#define HP34970A_TS_UNIT_FAHR     				2
#define HP34970A_TS_UNIT_BYPASS                 -100

   /*****************************************************/
   /* Constants used by hp34790a_voltageSetup           */
   /*****************************************************/ 


   /* Voltage Type  control*/
#define HP34970A_VS_VTYPE_DC					0
#define HP34970A_VS_VTYPE_AC					1


   /* Voltage Range control*/
#define HP34970A_VS_VRANGE_100MV	            0
#define HP34970A_VS_VRANGE_1V		            1
#define HP34970A_VS_VRANGE_10V		            2
#define HP34970A_VS_VRANGE_100V		            3
#define HP34970A_VS_VRANGE_300V		            4
#define HP34970A_VS_VRANGE_AUTO		            5
#define HP34970A_VS_VRANGE_BYPASS				6

   /* Resolution */
#define HP34970A_VS_RES_4_5DIG                  0 
#define HP34970A_VS_RES_5_5DIG                  1 
#define HP34970A_VS_RES_6_5DIG                  2
#define HP34970A_VS_RES_BYPASS                  3

   /*****************************************************/
   /* Constants used by hp34790a_resistanceSetup        */
   /*****************************************************/ 

   /* Resistance Type control*/
#define HP34970A_RS_RTYPE_2WIRE				    0
#define HP34970A_RS_RTYPE_4WIRE				    1

   /* Resistance Range control*/
#define HP34970A_RS_RANGE_100                   0
#define HP34970A_RS_RANGE_1K                    1
#define HP34970A_RS_RANGE_10K                   2
#define HP34970A_RS_RANGE_100K                  3
#define HP34970A_RS_RANGE_1M                    4
#define HP34970A_RS_RANGE_10M                   5
#define HP34970A_RS_RANGE_100M                  6
#define HP34970A_RS_RANGE_AUTO                  7
#define HP34970A_RS_RANGE_BYPASS                8

   /* Resolution */
#define HP34970A_RS_RES_4_5DIG                  0 
#define HP34970A_RS_RES_5_5DIG                  1 
#define HP34970A_RS_RES_6_5DIG                  2
#define HP34970A_RS_RES_BYPASS                  3

   /*****************************************************/
   /* Constants used by hp34790a_currentSetup           */
   /*****************************************************/ 

   /* Current Type  control*/
#define HP34970A_CS_CTYPE_DC					0
#define HP34970A_CS_CTYPE_AC					1

   /* Current Range control */
#define HP34970A_CS_CRANGE_10MA  				0
#define HP34970A_CS_CRANGE_100MA				1
#define HP34970A_CS_CRANGE_1A					2
#define HP34970A_CS_CRANGE_AUTO		   	    	3
#define HP34970A_CS_CRANGE_BYPASS				4

   /* Resolution */
#define HP34970A_CS_RES_4_5DIG                  0 
#define HP34970A_CS_RES_5_5DIG                  1 
#define HP34970A_CS_RES_6_5DIG                  2
#define HP34970A_CS_RES_BYPASS                  3
   
   
   /*****************************************************/
   /* Constants used by hp34790a_freqPeriodSetup        */
   /*****************************************************/

   /* Type control */   
#define HP34970A_FPS_TYPE_FREQ   		         0
#define HP34970A_FPS_TYPE_PERIOD				 1

   /* Voltage Range */
#define HP34970A_FPS_VR_100MV   				 0
#define HP34970A_FPS_VR_1V   			   	     1 
#define HP34970A_FPS_VR_10V   				     2 
#define HP34970A_FPS_VR_100V   				     3 
#define HP34970A_FPS_VR_300V   				     4 
#define HP34970A_FPS_VR_AUTO   				     5 
#define HP34970A_FPS_VR_BYPASS   				 6

   /*  Aperture Time */
#define HP34970A_FPS_APER_10MS                   0
#define HP34970A_FPS_APER_100MS                  1
#define HP34970A_FPS_APER_1SEC                   2
#define HP34970A_FPS_APER_BYPASS                 -100

   /*****************************************************/
   /* Constants used by hp34790a_temperatureMeasure     */
   /*****************************************************/ 

   /* Transducer control */
#define HP34970A_TM_TRANS_TOCOUPLE_B            0
#define HP34970A_TM_TRANS_TOCOUPLE_E	        1
#define HP34970A_TM_TRANS_TOCOUPLE_J		    2
#define HP34970A_TM_TRANS_TOCOUPLE_K		    3
#define HP34970A_TM_TRANS_TOCOUPLE_N		    4
#define HP34970A_TM_TRANS_TOCOUPLE_R		    5
#define HP34970A_TM_TRANS_TOCOUPLE_S		    6
#define HP34970A_TM_TRANS_TOCOUPLE_T		    7
#define HP34970A_TM_TRANS_TISTOR_2252		    8		
#define HP34970A_TM_TRANS_TISTOR_5000		    9
#define HP34970A_TM_TRANS_TISTOR_10000 		    10
#define HP34970A_TM_TRANS_RTD_85	   			11
#define HP34970A_TM_TRANS_RTD_91	   			12
#define HP34970A_TM_TRANS_RTD_4WIRE_85 		  	13
#define HP34970A_TM_TRANS_RTD_4WIRE_91 			14
#define HP34970A_TM_TRANS_BYPASS                15

   /*****************************************************/
   /* Constants used by hp34790a_voltageMeasure         */
   /*****************************************************/ 


   /* Voltage Type  control*/
#define HP34970A_VM_VTYPE_DC					0
#define HP34970A_VM_VTYPE_AC					1


   /* Voltage Range control*/
#define HP34970A_VM_VRANGE_100MV	            0
#define HP34970A_VM_VRANGE_1V		            1
#define HP34970A_VM_VRANGE_10V		            2
#define HP34970A_VM_VRANGE_100V		            3
#define HP34970A_VM_VRANGE_300V		            4
#define HP34970A_VM_VRANGE_AUTO		            5

   /* Resolution */
#define HP34970A_VM_RES_4_5DIG                  0 
#define HP34970A_VM_RES_5_5DIG                  1 
#define HP34970A_VM_RES_6_5DIG                  2

   /*****************************************************/
   /* Constants used by hp34790a_resistanceMeasure      */
   /*****************************************************/ 

   /* Resistance Type control*/
#define HP34970A_RM_RTYPE_2WIRE				    0
#define HP34970A_RM_RTYPE_4WIRE				    1

   /* Resistance Range control*/
#define HP34970A_RM_RANGE_100                   0
#define HP34970A_RM_RANGE_1K                    1
#define HP34970A_RM_RANGE_10K                   2
#define HP34970A_RM_RANGE_100K                  3
#define HP34970A_RM_RANGE_1M                    4
#define HP34970A_RM_RANGE_10M                   5
#define HP34970A_RM_RANGE_100M                  6
#define HP34970A_RM_RANGE_AUTO                  7
				   
   /* Resolution */
#define HP34970A_RM_RES_4_5DIG                  0 
#define HP34970A_RM_RES_5_5DIG                  1 
#define HP34970A_RM_RES_6_5DIG                  2

   /*****************************************************/
   /* Constants used by hp34790a_currentMeasure         */
   /*****************************************************/ 

   /* Current Type  control*/
#define HP34970A_CM_CTYPE_DC					0
#define HP34970A_CM_CTYPE_AC					1

   /* Current Range control */
#define HP34970A_CM_CRANGE_10MA  				0
#define HP34970A_CM_CRANGE_100MA				1
#define HP34970A_CM_CRANGE_1A					2
#define HP34970A_CM_CRANGE_AUTO		   	    	3

   /* Resolution */
#define HP34970A_CM_RES_4_5DIG                  0 
#define HP34970A_CM_RES_5_5DIG                  1 
#define HP34970A_CM_RES_6_5DIG                  2
   
   /*****************************************************/
   /* Constants used by hp34790a_freqPeriodMeasure      */
   /*****************************************************/

   /* Type control */   
#define HP34970A_FPM_TYPE_FREQ   		         0
#define HP34970A_FPM_TYPE_PERIOD				 1

   /*  Aperture Time */
#define HP34970A_FPM_APER_10MS                   0
#define HP34970A_FPM_APER_100MS                  1
#define HP34970A_FPM_APER_1SEC                   2

   /*****************************************************/
   /* Constants used by hp34790a_totalizerSetup        */
   /*****************************************************/

   /* Reset control*/
#define HP34970A_TS_RESET_NO                     0
#define HP34970A_TS_RESET_YES                    1   

   /* Slope control */
#define HP34970A_TS_SLOPE_NEG                    0
#define HP34970A_TS_SLOPE_POS					 1
#define HP34970A_TS_SLOPE_BYPASS				 2


   /*****************************************************/
   /* Constants used by hp34790a_readData               */ 
  /*****************************************************/

  /* Number Of Readings control */
#define HP34970A_RD_NOR_MIN                       0  
#define HP34970A_RD_NOR_MAX						  50000


   /*****************************************************/
   /* Constants used by hp34790a_readArray              */ 
   /*****************************************************/
  
  /* Number Of Readings control */
#define HP34970A_RA_NOR_MIN                       0  
#define HP34970A_RA_NOR_MAX						  50000

   /* Include Channel And Time control */
#define HP34970A_RA_INCL_NO                       0
#define HP34970A_RA_INCL_YES                      1

   /*****************************************************/
   /* Constants used by hp34790a_scanListSetup          */ 
   /*****************************************************/
   /* None */

   /*****************************************************/
   /* Constants used by hp34790a_scanSetup              */ 
   /*****************************************************/

   /* Trigger Source control*/
#define HP34970A_SS_TSOURCE_BUS					  0
#define HP34970A_SS_TSOURCE_AUTO       			  1
#define HP34970A_SS_TSOURCE_EXT					  2
#define HP34970A_SS_TSOURCE_A1 					  3
#define HP34970A_SS_TSOURCE_A2 					  4
#define HP34970A_SS_TSOURCE_A3 					  5
#define HP34970A_SS_TSOURCE_A4 					  6
#define HP34970A_SS_TSOURCE_TIMER   			  7
#define HP34970A_SS_TSOURCE_BYPASS  			  8

   /* Sweeps Intervals control */
#define HP34970A_SS_SINTERVAL_MIN				  0.0
#define HP34970A_SS_SINTERVAL_MAX				  359999.999
#define HP34970A_SS_SINTERVAL_BYPASS              -100.0
 
   /* Number Of Sweeps control */
#define HP34970A_SS_NOS_MIN						  1
#define HP34970A_SS_NOS_MAX						  50000
#define HP34970A_SS_NOS_BYPASS					  -100

   /* Include Channel And Time control */
#define HP34970A_SS_INCL_NO                       0
#define HP34970A_SS_INCL_YES                      1
#define HP34970A_SS_INCL_BYPASS                   2


   /*****************************************************/
   /* Constants used by hp34790a_channelDelay           */ 
   /*****************************************************/
	/* Auto Value ON */

#define HP34970A_CD_DELAY_AUTO		0

    /* Channel Delay control*/
#define HP34970A_CD_CDELAY_MIN		0.000
#define HP34970A_CD_CDELAY_MAX		60.000

   /*****************************************************/
   /* Constants used by hp34790a_switch                 */ 
   /*****************************************************/

   /* Position control */
#define HP34970A_SW_POS_CLOSE        0
#define HP34970A_SW_POS_OPEN         1

   /* Mode control */
#define HP34970A_SW_MODE_NORMAL		 0
#define HP34970A_SW_MODE_EXCLUSIVE	 1

   /*****************************************************/
   /* Constants used by hp34790a_analogOutput           */ 
   /*****************************************************/

   /* Voltage control*/
#define HP34970A_AO_VOLT_MIN     -12.000 
#define HP34970A_AO_VOLT_MAX      12.000 

   /*****************************************************/
   /* Constants used by hp34790a_byteOutput             */ 
   /*****************************************************/

   /* Byte control */
#define HP34970A_BO_BYTE_MIN     0
#define HP34970A_BO_BYTE_MAX     255

   /*****************************************************/
   /* Constants used by hp34790a_scaleSetup             */ 
   /*****************************************************/

   /* Gain control */
#define HP34970A_SCALES_GAIN_MIN      -1E12
#define HP34970A_SCALES_GAIN_MAX       1E12   

   /* Gain Bypass control */
#define HP34970A_SCALES_GB_NO          0
#define HP34970A_SCALES_GB_YES		   1

   /* Offset control */
#define HP34970A_SCALES_OB_MIN         -1E12       
#define HP34970A_SCALES_OB_MAX			1E12 	   

   /* Offset Bypass control */
#define HP34970A_SCALES_OB_NO           0
#define HP34970A_SCALES_OB_YES			1

   /*****************************************************/
   /* Constants used by hp34790a_alarmSetup             */
   /*****************************************************/

   /* Limits control */
#define HP34970A_AS_LIM_UPPER					0
#define HP34970A_AS_LIM_LOWER					1
#define HP34970A_AS_LIM_BOTH					2

   /* Alarm control*/
#define HP34970A_AS_ALARM_1						0
#define HP34970A_AS_ALARM_2						1
#define HP34970A_AS_ALARM_3						2
#define HP34970A_AS_ALARM_4						3
#define HP34970A_AS_ALARM_BYPASS				4

   /*****************************************************/
   /* Constants used by hp34790a_digitalAlarmSetup      */ 
   /*****************************************************/

   /* Compare Mode */
#define HP34970A_DAS_COMPM_EQ   			    0
#define HP34970A_DAS_COMPM_NEQ   			    1
#define HP34970A_DAS_COMPM_BYPASS   			2

   /* Pattern control */
#define HP34970A_DAS_PATT_MIN					0
#define HP34970A_DAS_PATT_MAX					255
#define HP34970A_DAS_PATT_BYPASS               -100

   /* Mask control */
#define HP34970A_DAS_MASK_MIN					0
#define HP34970A_DAS_MASK_MAX					255
#define HP34970A_DAS_MASK_BYPASS			   -100

   /* Alarm control */ 
#define HP34970A_DAS_ALARM_1                     0
#define HP34970A_DAS_ALARM_2                     1
#define HP34970A_DAS_ALARM_3                     2
#define HP34970A_DAS_ALARM_4                     3
#define HP34970A_DAS_ALARM_BYPASS                4

   /*****************************************************/
   /* Constants used by hp34790a_scale                  */ 
   /*****************************************************/


   /* Scale control */ 
#define HP34970A_SCALE_STATE_OFF                 0
#define HP34970A_SCALE_STATE_ON					 1

   /*****************************************************/
   /* Constants used by hp34790a_alarmState             */ 
   /*****************************************************/

   /* State control */
#define HP34970A_ALARM_STATE_OFF                 0
#define HP34970A_ALARM_STATE_ON                  1
#define HP34970A_ALARM_STATE_BYPASS              2

	/* Alarm Type control */
#define HP34970A_ALARM_TYPE_ANALOG				 0
#define HP34970A_ALARM_TYPE_DIGITAL				 1
#define HP34970A_ALARM_TYPE_BYPASS				 2

   /* Alarm control */
#define HP34970A_ALARM_AL_UPPER                  0 
#define HP34970A_ALARM_AL_LOWER					 1
#define HP34970A_ALARM_AL_BOTH					 2

        /***************************************************/
        /*  Instrument specific functions                  */
        /***************************************************/
                                                                        

																  
/*ViStatus _VI_FUNC hp34970a_scanner (ViSession instrumentHandle, ViChar scanList[],
                                    ViChar  functionList[], ViInt32 numberOfSweeps,
                                    ViReal64 sweepValue,
                                    ViInt32 includeChannelAndTime,
                                    ViPInt16 numberOfChannels);
                                    
ViStatus _VI_FUNC hp34970a_byteRead (ViSession instrumentHandle,
                                     ViChar  channelList  [],
                                     ViChar  readings[]);
                                     
ViStatus _VI_FUNC hp34970a_temperatureSetup (ViSession instrumentHandle,
                                    ViChar channelList[], 
                                    ViInt32 transducer,
                                    ViInt32 referenceJunction,
                                    ViReal64 referenceTemperature,
                                    ViReal64 referenceResistance,
                                    ViInt32 measureUnits);
                                             
ViStatus _VI_FUNC hp34970a_voltageSetup (ViSession instrumentHandle,
                                         ViChar  channelList[], 
                                         ViInt16 voltageType,
                                         ViInt16 voltageRange, 
                                         ViInt16 resolution);
                                         
ViStatus _VI_FUNC hp34970a_resistanceSetup (ViSession instrumentHandle,
                                            ViChar  channelList[],
                                            ViInt16 resistanceType,
                                            ViInt16 resistanceRange,
                                            ViInt16 resolution);
                                            
ViStatus _VI_FUNC hp34970a_currentSetup (ViSession instrumentHandle,
                                         ViChar  channelList[], 
                                         ViInt16 currentType,
                                         ViInt16 currentRange,
                                         ViInt16 resolution);

ViStatus _VI_FUNC hp34970a_freqPeriodSetup (ViSession instrumentHandle, 
                                   ViChar channelList[],
                                   ViInt16 type, 
                                   ViInt16 voltageRange,
                                   ViInt32 apertureTime);
                             
ViStatus _VI_FUNC hp34970a_totalizerSetup (ViSession instrumentHandle,
                                           ViChar  channelList[], 
                                           ViInt16 reset,
                                           ViInt16 slope);
                                           
ViStatus _VI_FUNC hp34970a_readData (ViSession instrumentHandle,
                                     ViInt32 numberOfReadings,
                                     ViPInt32 numberOfReadingsTaken,
                                     ViChar  readingsFromInstrument[]);
                                     
ViStatus _VI_FUNC hp34970a_readNumberOfDataPoints (ViSession instrumentHandle,
                                                   ViPInt32 dataPoints);
                               
ViStatus _VI_FUNC hp34970a_readArray (ViSession instrumentHandle,
                                      ViInt32 numberOfReadings,
                                      ViInt32 includeChannelAndTime,
                                      ViPInt32 readingsTaken,
                                      ViReal64  dataReadings[],
                                      ViInt16  channels[],
                                      ViReal64  times[]);
                                      
ViStatus _VI_FUNC hp34970a_scanListSetup (ViSession instrumentHandle,
                                          ViChar  channelList[]);
                                          
ViStatus _VI_FUNC hp34970a_scanSetup (ViSession instrumentHandle,
                                      ViInt16 triggerSource,
                                      ViReal64 sweepsInterval,
                                      ViInt32 numberOfSweeps,
                                      ViInt32 includeChannelAndTime,
                                      ViPInt16 numberOfChannels);
                                      
ViStatus _VI_FUNC hp34970a_channelDelay (ViSession instrumentHandle,
                                         ViChar  channelList[], 
                                         ViReal64 channelDelay);
                                         
ViStatus _VI_FUNC hp34970a_switch (ViSession instrumentHandle, 
                                   ViChar  channelList[],
                                   ViInt16 position, ViInt16 mode);
                                   
ViStatus _VI_FUNC hp34970a_analogOutput (ViSession instrumentHandle,
                                         ViChar  channelList[],
                                         ViReal64 voltage);
                                         
ViStatus _VI_FUNC hp34970a_byteOutput (ViSession instrumentHandle,
                                       ViChar  channelList[], 
                                       ViInt16 byteOut);
                                       
ViStatus _VI_FUNC hp34970a_scaleSetup (ViSession instrumentHandle,
                                       ViChar  channelList[], 
                                       ViReal64 gain,
                                       ViInt16 gainBypass, 
                                       ViReal64 offset,
                                       ViInt16 offsetBypass, 
                                       ViChar  label[]);
                                       
ViStatus _VI_FUNC hp34970a_alarmSetup (ViSession instrumentHandle, 
                                       ViChar  channelList[],
                                       ViInt16 limits,
                                       ViReal64 upperLimit,
                                       ViReal64 lowerLimit, 
                                       ViInt16 alarmNumber);
                                       
ViStatus _VI_FUNC hp34970a_digitalAlarmSetup (ViSession instrumentHandle,
                                              ViChar  channelList[],
                                              ViInt16 compareMode, ViInt16 pattern,
                                              ViInt16 mask, ViInt16 alarmNumber);
                                              
ViStatus _VI_FUNC hp34970a_scale (ViSession instrumentHandle, 
                                  ViChar  channelList[],
                                  ViInt16 state);
                                  
ViStatus _VI_FUNC hp34970a_alarmState (ViSession instrumentHandle,
                                       ViChar  channelList[], ViInt16 state,
                                       ViInt16 alarmType, ViInt16 alarmLimits);
                                  
ViStatus _VI_FUNC hp34970a_armTrigger (ViSession instrumentHandle);

ViStatus _VI_FUNC hp34970a_busTrigger (ViSession instrumentHandle);

ViStatus _VI_FUNC hp34970a_abortScan (ViSession instrumentHandle);

ViStatus _VI_FUNC hp34970a_alarmQueue_Q (ViSession instrumentHandle,
                                         ViPReal64 dataReading,
                                         ViChar  units[],
                                         ViChar  alarmdate[],
                                         ViChar  alarmtime[], ViPInt16 channel,
                                         ViPInt16 limitThreshold, ViPInt16 alarm);
                                         
ViStatus _VI_FUNC hp34970a_temperatureMeasure (ViSession instrumentHandle,
                                               ViChar  channelList[],
                                               ViInt32 transducer,
                                               ViChar  temperatureReading[]);
                                               
ViStatus _VI_FUNC hp34970a_voltageMeasure (ViSession instrumentHandle,
                                           ViChar  channelList[],
                                           ViInt16 voltageType,
                                           ViInt16 voltageRange, ViInt16 resolution,
                                           ViChar  voltageReading[]);
                                           
ViStatus _VI_FUNC hp34970a_resistanceMeasure (ViSession instrumentHandle,
                                              ViChar  channelList[],
                                              ViInt16 resistanceType,
                                              ViInt16 resistanceRange,
                                              ViInt16 resolution,
                                              ViChar  resistanceReading[]);
                                              
ViStatus _VI_FUNC hp34970a_currentMeasure (ViSession instrumentHandle,
                                           ViChar  channelList[],
                                           ViInt16 currentType,
                                           ViInt16 currentRange, ViInt16 resolution,
                                           ViChar  currentReading[]);
                                           
ViStatus _VI_FUNC hp34970a_freqPeriodMeasure (ViSession instrumentHandle,
                                              ViChar  channelList[],
                                              ViInt16 measureType,
                                              ViInt32 apertureTime,
                                              ViChar  frequencyPeriodReading[]);


/* End of instrument specific declarations */
/*---------------------------------------------------------------------------*/



/*****************************************************************************/
/*  Driver Message Strings.                                                  */
/*****************************************************************************/

#define hp34970a_MSG_VI_OPEN_ERR            "vi was zero.  Was the hp34970a_init() successful?"
#define hp34970a_MSG_CONDITION              "condition"
#define hp34970a_MSG_EVENT                  "event"	
#define hp34970a_MSG_EVENT_HDLR_INSTALLED   "event handler is already installed for event happening"
#define hp34970a_MSG_EVENT_HDLR_INST2       "Only 1 handler can be installed at a time."	
#define hp34970a_MSG_INVALID_HAPPENING      "is not a valid happening."
#define hp34970a_MSG_NOT_QUERIABLE          "is not queriable."	
#define hp34970a_MSG_INVALID_STATUS         "Parameter 2 is invalid in function hp34970a_error_message()."
#define hp34970a_MSG_INVALID_STATUS_VALUE   "is not a valid viStatus value."
#define hp34970a_MSG_INVALID_VI             "Parameter 1 is invalid in function hp34970a_error_message()."  \
                                        "  Using an inactive ViSession may cause this error."	\
                                        "  Was the instrument driver closed prematurely?"
#define hp34970a_MSG_NO_ERRORS              "No Errors"
#define hp34970a_MSG_SELF_TEST_FAILED       "Self test failed." 	
#define hp34970a_MSG_SELF_TEST_PASSED       "Self test passed."

#define hp34970a_MSG_BOOLEAN                "Expected 0 or 1; Got %hd"
#define hp34970a_MSG_REAL                   "Expected %lg to %lg; Got %lg"
#define hp34970a_MSG_INT                    "Expected %hd to %hd; Got %hd"
#define hp34970a_MSG_LONG                   "Expected %ld to %ld; Got %ld"
#define hp34970a_MSG_LOOKUP                 "Error converting string response to integer"
#define hp34970a_MSG_NO_MATCH               "Could not match string %s"

#define VI_ERROR_PARAMETER1_MSG           "Parameter 1 is invalid"
#define VI_ERROR_PARAMETER2_MSG           "Parameter 2 is invalid"
#define VI_ERROR_PARAMETER3_MSG           "Parameter 3 is invalid"
#define VI_ERROR_PARAMETER4_MSG           "Parameter 4 is invalid"
#define VI_ERROR_PARAMETER5_MSG           "Parameter 5 is invalid"
#define VI_ERROR_PARAMETER6_MSG           "Parameter 6 is invalid"
#define VI_ERROR_PARAMETER7_MSG           "Parameter 7 is invalid"
#define VI_ERROR_PARAMETER8_MSG           "Parameter 8 is invalid"
#define VI_ERROR_PARAMETER9_MSG           "Parameter 9 is invalid"
#define VI_ERROR_PARAMETER10_MSG          "Parameter 10 is invalid"
#define VI_ERROR_PARAMETER11_MSG          "Parameter 11 is invalid"
#define VI_ERROR_PARAMETER12_MSG          "Parameter 12 is invalid"
#define VI_ERROR_PARAMETER13_MSG          "Parameter 13 is invalid"
#define VI_ERROR_PARAMETER14_MSG          "Parameter 14 is invalid"
#define VI_ERROR_PARAMETER15_MSG          "Parameter 15 is invalid"
#define VI_ERROR_PARAMETER16_MSG          "Parameter 16 is invalid"
#define VI_ERROR_PARAMETER17_MSG          "Parameter 17 is invalid"
#define VI_ERROR_PARAMETER18_MSG          "Parameter 18 is invalid"
#define VI_ERROR_FAIL_ID_QUERY_MSG        "Instrument IDN does not match."

#define INSTR_ERROR_INV_SESSION_MSG       "ViSession (parameter 1) was not created by this driver"
#define INSTR_ERROR_NULL_PTR_MSG          "NULL pointer detected"
#define INSTR_ERROR_RESET_FAILED_MSG      "reset failed"
#define INSTR_ERROR_UNEXPECTED_MSG        "An unexpected error occurred"
#define INSTR_ERROR_DETECTED_MSG          "Instrument Error Detected, call hp34970a_error_query()."
#define INSTR_ERROR_LOOKUP_MSG            "String not found in table"
#define INSTR_ERROR_NO_LAST_COMMA         "no last comma found in IDN string"

   /**********************************/
   /*   Hp34970a Instrument Errors   */
   /**********************************/

/* Negative errors*/
#define INSTR_ERROR_INVALID_CHAR       "Invalid character"
#define INSTR_ERROR_SYNTAX_ERROR       "Syntax error "
#define INSTR_ERROR_INVALID_SEPARATOR  "Invalid separator"
#define INSTR_ERROR_DATA_TYPE_ERROR	   "Data type error"
#define INSTR_ERROR_GET_NOT_ALLOWED    "GET not allowed"
#define INSTR_ERROR_PARAMETER_NOT_ALL  "Parameter not allowed"
#define INSTR_ERROR_MISSING_PARAMETER  "Missing Parameter"
#define INSTR_ERROR_MNEMONIC_TOO_LONG  "Program mnemonic too long"
#define INSTR_ERROR_UNDEFINED_HEADER   "Undefined header"
#define INSTR_ERROR_INV_CHAR_IN_NUM	   "Invalid character in number"
#define INSTR_ERROR_NUMERIC_OV		   "Numeric overflow"
#define INSTR_ERROR_TOO_MANY_DIGITS	   "Too many digits"
#define INSTR_ERROR_INV_SUFFIX		   "Invalid suffix"
#define INSTR_ERROR_SUFFIX_NOT_ALL     "Suffix not allowed"
#define INSTR_ERROR_CHARACTER_DATA	   "Caracter data not allowed"
#define INSTR_ERROR_INVALID_STRING_D   "Invalid strin data"
#define INSTR_ERROR_STR_DATA_NOT_ALL   "String data not allowed"
#define INSTR_ERROR_BLOCK_DATA_ERR     "Block data errors"
#define INSTR_ERROR_BLOCK_DATA_ERR1    "Block data errors"
#define INSTR_ERROR_BLOCK_DATA_ERR2    "Block data errors"
#define INSTR_ERROR_BLOCK_DATA_ERR3    "Block data errors"
#define INSTR_ERROR_BLOCK_DATA_ERR4    "Block data errors"
#define INSTR_ERROR_BLOCK_DATA_ERR5    "Block data errors"
#define INSTR_ERROR_BLOCK_DATA_ERR6    "Block data errors"
#define INSTR_ERROR_BLOCK_DATA_ERR7    "Block data errors"
#define INSTR_ERROR_BLOCK_DATA_ERR8    "Block data errors"
#define INSTR_ERROR_EXPRESSION_ERR	   "Expression errors"
#define INSTR_ERROR_EXPRESSION_ERR1    "Expression errors"
#define INSTR_ERROR_EXPRESSION_ERR2    "Expression errors"
#define INSTR_ERROR_EXPRESSION_ERR3    "Expression errors"
#define INSTR_ERROR_EXPRESSION_ERR4    "Expression errors"
#define INSTR_ERROR_EXPRESSION_ERR5    "Expression errors"
#define INSTR_ERROR_EXPRESSION_ERR6    "Expression errors"
#define INSTR_ERROR_EXPRESSION_ERR7    "Expression errors"
#define INSTR_ERROR_EXPRESSION_ERR8    "Expression errors"
#define INSTR_ERROR_TRG_IGNORED        "Trigger ignored"
#define INSTR_ERROR_INIT_IGNORED       "Init ignored"					 
#define INSTR_ERROR_TRG_DEADLOK        "Trigger deadlock"
#define INSTR_ERROR_SET_CONFLICT       "Settings conflict"									   
#define INSTR_ERROR_DATA_OUT_RANGE     "Data out of range"
#define INSTR_ERROR_TOO_MUCH_DATA      "Too much data"
#define INSTR_ERROR_ILLEG_PARAM_VAL    "Illegal parameter value"
#define INSTR_ERROR_DATA_STALE         "Data stale"
#define INSTR_ERROR_SELF_TEST_FAIL	   "Self test failed"
#define INSTR_ERROR_TOO_MANY_ERR	   "Too many errors"
#define INSTR_ERROR_QUERY_INTERR	   "Query interrupted"
#define INSTR_ERROR_QUERY_UNTERMIN	   "Query unterminated"
#define INSTR_ERROR_QUERY_DEADLOCKED   "Query deadlocked"
#define INSTR_ERROR_QUERY_UN_A_I_R     "Query unterminated after indefinite response"
   /*******************/
   /* Positive errors */
   /*******************/
#define INSTR_ERROR_I_UART_FRAMING     "Isolator UART framing error"
#define INSTR_ERROR_I_UART_OVERRUN     "Isolator UART overrun error"
#define INSTR_ERROR_RS232_F            "RS-232 framing error"
#define INSTR_ERROR_RS232_O			   "RS-232 overrun error"
#define INSTR_ERROR_RS232_P			   "RS-232 parity error"
#define INSTR_ERROR_COMMAND_ALL        "Command allowed only with RS-232"
#define INSTR_ERROR_INP_BUF_OV         "Input buffer overflow"
#define INSTR_ERROR_OUTP_BUF_OV		   "Output buffer overflow"
#define INSTR_ERROR_INSUF_MEM		   "Insufficient memory"
#define INSTR_ERROR_ACHIVE_REQ_RES     "Cannot achive requested resolution" 
#define INSTR_ERROR_OVERLOAD_MATH	   "Cannot use overload as math reference"
#define INSTR_ERROR_COMM_NOT_ALL	   "Command not allowed in local"
#define INSTR_ERROR_FRONT_PANEL        "Front panel does not respond"
#define INSTR_ERROR_RAM_R_W            "RAM read/write failed"
#define INSTR_ERROR_A_D_SYNC           "A/D sync stuck" 
#define INSTR_ERROR_A_D_SLOPE          "A/D slope convergence failed"
#define INSTR_ERROR_CAL_RUNDOWN        "Cannot calibrate rundown gain"
#define INSTR_ERROR_RUND_GAIN          "Rundown gain out of range"
#define INSTR_ERROR_RUND_NOISY         "Rundown too noisy"
#define INSTR_ERROR_SERIAL_CONF        "Serial configuration readback failed"
#define INSTR_ERROR_DC_GAIN_X1		   "DC gain x1 failed"
#define INSTR_ERROR_DC_GAIN_X10		   "DC gain x10 failed"
#define INSTR_ERROR_DC_GAIN_X100	   "DC gain x100 failed"		 
#define INSTR_ERROR_OHMS_500           "Ohms 500 nA source failed"
#define INSTR_ERROR_OHMS_5             "Ohms 5 uA source failed"
#define INSTR_ERROR_DC_1000            "DC 1000V zero failed"
#define INSTR_ERROR_OHMS_10            "Ohms 10 uA source failed"
#define INSTR_ERROR_DC_CURR_F          "DC curent sense failed"
#define INSTR_ERROR_OHMS_100           "Ohms 100 uA source failed"
#define INSTR_ERROR_DC_HIGH            "DC high voltage attenuator failed"
#define INSTR_ERROR_OHMS_1             "Ohms 1 mA source failed"
#define INSTR_ERROR_AC_RMS_ZERO        "AC rms zero failed"
#define INSTR_ERROR_AC_RMS_FULL        "AC rms full scale failed"
#define INSTR_ERROR_FREC_COUNT         "Frequency counter failed"
#define INSTR_ERROR_CAL_PRECH          "Cannot calibrate precharge"
#define INSTR_ERROR_UN_SENS_LINE_F     "Unable to sense line frequency"
#define INSTR_ERROR_I_O_RESPOND        "I/O procesor does not respond" 
#define INSTR_ERROR_I_O_FAIL           "I/O procesor failed self-test"
#define INSTR_ERROR_CAL_SEC_DIS		   "Cal security disabled by jumper"
#define INSTR_ERROR_CAL_SEC			   "Cal secured"
#define INSTR_ERROR_INVALID_S_CODE     "Invalid secure code"
#define INSTR_ERROR_S_CODE_LONG        "Secure code too long"
#define INSTR_ERROR_CAL_ABORT          "Cal aborted"
#define INSTR_ERROR_CAL_VAL_OUT        "Cal value out of range"
#define INSTR_ERROR_CAL_SIG_MEAS       "Cal signal measurement out of range"
#define INSTR_ERROR_CAL_SIG_FREQ       "Cal frequency measurement out of range"
#define INSTR_ERROR_NO_CAL             "No cal for this function or range"
#define INSTR_ERROR_FULL_SCALE         "Full scale correction out of range"
#define INSTR_ERROR_CAL_DCV            "Cal DCV offset out of range"
#define INSTR_ERROR_CAL_DCI            "Cal DCI offset out of range"
#define INSTR_ERROR_CAL_RES            "Cal RES offset out of range"
#define INSTR_ERROR_CAL_FRES           "Cal FRES offset out of range"
#define INSTR_ERROR_EXTEN_RES          "Extended resistance self cal failed"
#define INSTR_ERROR_500V_DC            "500v DCcorrection out of range"
#define INSTR_ERROR_PRECHARGE_DAC      "Precharge DAC convergence failed"
#define INSTR_ERROR_A_D_TURNOVER       "A/D turnover correction out of range"
#define INSTR_ERROR_AC_FLAT            "AC flatness DAC convergence failed"
#define INSTR_ERROR_AC_LOW             "AC low frequency convergence failed"
#define INSTR_ERROR_AC_LOW_FREQ        "AC low frequency correction out of range"
#define INSTR_ERROR_AC_RMS_NOISE       "AC rms converter noise correction out of range"
#define INSTR_ERROR_AC_RMS_100		   "AC rms 100th scale linearity correction out of range"
#define INSTR_ERROR_CAL_S_S			   "Cal checksum failed, secure state"
#define INSTR_ERROR_CAL_S_D			   "Cal checksum failed, string data"
#define INSTR_ERROR_CAL_DCV_CORR	   "Cal checksum failed, DCV corrections"
#define INSTR_ERROR_CAL_DCI_CORR	   "Cal checksum failed, DCI corrections"
#define INSTR_ERROR_CAL_RES_CORR	   "Cal checksum failed, RES corrections"
#define INSTR_ERROR_CAL_FRES_CORR      "Cal checksum failed, FRES corrections"
#define INSTR_ERROR_CAL_AC			   "Cal checksum failed, AC corrections"
#define INSTR_ERROR_CAL_HPIB		   "Cal checksum failed, HP-IB addres"
#define INSTR_ERROR_CAL_INTERNAL	   "Cal checksum failed, internal data"

//---- VISA types for compatability
typedef signed long     ViInt32;
typedef unsigned long	ViUInt32;
typedef signed long     ViStatus;
typedef unsigned long   ViSession;
typedef char		ViChar;
typedef char *          ViString;
typedef short           ViInt16;
typedef unsigned short  ViUInt16;
typedef unsigned char   ViBoolean;
typedef char *         ViPString;
#define VI_SUCCESS                  (0L)
#define _VI_ERROR                   (-2147483647L-1)  /* 0x80000000 */
#define VI_ERROR_SYSTEM_ERROR       (_VI_ERROR+0x3FFF0000L) /* BFFF0000, -1073807360 */
#define VI_ERROR_TMO                (_VI_ERROR+0x3FFF0015L) /* BFFF0015, -1073807339 */
//-----

struct instrErrStruct
{
	ViStatus errStatus;
	ViString errMessage;
};

const static struct instrErrStruct instrErrMsgTable[] =
{
        /**************************/
        /*  Template Messages     */
        /**************************/

#define VI_ERROR_FAIL_ID_QUERY -999  /* dcm defined this it is made-up */

    { VI_ERROR_FAIL_ID_QUERY,             VI_ERROR_FAIL_ID_QUERY_MSG },
/*    { VI_ERROR_PARAMETER1,                VI_ERROR_PARAMETER1_MSG },
    { VI_ERROR_PARAMETER2,                VI_ERROR_PARAMETER2_MSG },
    { VI_ERROR_PARAMETER3,                VI_ERROR_PARAMETER3_MSG },
    { VI_ERROR_PARAMETER4,                VI_ERROR_PARAMETER4_MSG },
    { VI_ERROR_PARAMETER5,                VI_ERROR_PARAMETER5_MSG },
    { VI_ERROR_PARAMETER6,                VI_ERROR_PARAMETER6_MSG },
    { VI_ERROR_PARAMETER7,                VI_ERROR_PARAMETER7_MSG },
    { VI_ERROR_PARAMETER8,                VI_ERROR_PARAMETER8_MSG },
    { hp34970a_INSTR_ERROR_PARAMETER9,      VI_ERROR_PARAMETER9_MSG },
    { hp34970a_INSTR_ERROR_PARAMETER10,     VI_ERROR_PARAMETER10_MSG },
    { hp34970a_INSTR_ERROR_PARAMETER11,     VI_ERROR_PARAMETER11_MSG },
    { hp34970a_INSTR_ERROR_PARAMETER12,     VI_ERROR_PARAMETER12_MSG },
    { hp34970a_INSTR_ERROR_PARAMETER13,     VI_ERROR_PARAMETER13_MSG },
    { hp34970a_INSTR_ERROR_PARAMETER14,     VI_ERROR_PARAMETER14_MSG },
    { hp34970a_INSTR_ERROR_PARAMETER15,     VI_ERROR_PARAMETER15_MSG },
    { hp34970a_INSTR_ERROR_PARAMETER16,     VI_ERROR_PARAMETER16_MSG },
    { hp34970a_INSTR_ERROR_PARAMETER17,     VI_ERROR_PARAMETER17_MSG },
    { hp34970a_INSTR_ERROR_PARAMETER18,     VI_ERROR_PARAMETER18_MSG },
    { hp34970a_INSTR_ERROR_INV_SESSION,     INSTR_ERROR_INV_SESSION_MSG },
    { hp34970a_INSTR_ERROR_NULL_PTR,        INSTR_ERROR_NULL_PTR_MSG },
    { hp34970a_INSTR_ERROR_RESET_FAILED,    INSTR_ERROR_RESET_FAILED_MSG },
    { hp34970a_INSTR_ERROR_UNEXPECTED,      INSTR_ERROR_UNEXPECTED_MSG },
    { hp34970a_INSTR_ERROR_DETECTED,        INSTR_ERROR_DETECTED_MSG },
    { hp34970a_INSTR_ERROR_LOOKUP,          INSTR_ERROR_LOOKUP_MSG },
    { hp34970a_INSTR_NO_LAST_COMMA,         INSTR_ERROR_NO_LAST_COMMA },
*/
        /**************************/
        /*  Instrument Specific   */
        /**************************/

    { HP34970A_INSTR_NUM_ERROR_INVALID_CHAR       , INSTR_ERROR_INVALID_CHAR     },
    { HP34970A_INSTR_NUM_ERROR_SYNTAX_ERROR       , INSTR_ERROR_SYNTAX_ERROR     },
    { HP34970A_INSTR_NUM_ERROR_INVALID_SEPARATOR  , INSTR_ERROR_INVALID_SEPARATOR},
    { HP34970A_INSTR_NUM_ERROR_DATA_TYPE_ERROR    ,	INSTR_ERROR_DATA_TYPE_ERROR  },
    { HP34970A_INSTR_NUM_ERROR_GET_NOT_ALLOWED    , INSTR_ERROR_GET_NOT_ALLOWED  },
    { HP34970A_INSTR_NUM_ERROR_PARAMETER_NOT_ALL  , INSTR_ERROR_PARAMETER_NOT_ALL}, 
    { HP34970A_INSTR_NUM_ERROR_MISSING_PARAMETER  , INSTR_ERROR_MISSING_PARAMETER}, 
    { HP34970A_INSTR_NUM_ERROR_MNEMONIC_TOO_LONG  , INSTR_ERROR_MNEMONIC_TOO_LONG}, 
    { HP34970A_INSTR_NUM_ERROR_UNDEFINED_HEADER   , INSTR_ERROR_UNDEFINED_HEADER }, 
    { HP34970A_INSTR_NUM_ERROR_INV_CHAR_IN_NUM	  , INSTR_ERROR_INV_CHAR_IN_NUM  },
    { HP34970A_INSTR_NUM_ERROR_NUMERIC_OV		  , INSTR_ERROR_NUMERIC_OV		 },
    { HP34970A_INSTR_NUM_ERROR_TOO_MANY_DIGITS	  , INSTR_ERROR_TOO_MANY_DIGITS  },
    { HP34970A_INSTR_NUM_ERROR_INV_SUFFIX		  , INSTR_ERROR_INV_SUFFIX		 },
    { HP34970A_INSTR_NUM_ERROR_SUFFIX_NOT_ALL     , INSTR_ERROR_SUFFIX_NOT_ALL   },
    { HP34970A_INSTR_NUM_ERROR_CHARACTER_DATA	  , INSTR_ERROR_CHARACTER_DATA   },
    { HP34970A_INSTR_NUM_ERROR_INVALID_STRING_D   , INSTR_ERROR_INVALID_STRING_D },
    { HP34970A_INSTR_NUM_ERROR_STR_DATA_NOT_ALL   , INSTR_ERROR_STR_DATA_NOT_ALL },
    { HP34970A_INSTR_NUM_ERROR_BLOCK_DATA_ERR     , INSTR_ERROR_BLOCK_DATA_ERR	 }, 
    { HP34970A_INSTR_NUM_ERROR_BLOCK_DATA_ERR1    , INSTR_ERROR_BLOCK_DATA_ERR1  }, 	 
    { HP34970A_INSTR_NUM_ERROR_BLOCK_DATA_ERR2    , INSTR_ERROR_BLOCK_DATA_ERR2	 }, 
    { HP34970A_INSTR_NUM_ERROR_BLOCK_DATA_ERR3    , INSTR_ERROR_BLOCK_DATA_ERR3	 }, 
    { HP34970A_INSTR_NUM_ERROR_BLOCK_DATA_ERR4    , INSTR_ERROR_BLOCK_DATA_ERR4	 }, 
    { HP34970A_INSTR_NUM_ERROR_BLOCK_DATA_ERR5    , INSTR_ERROR_BLOCK_DATA_ERR5	 }, 
    { HP34970A_INSTR_NUM_ERROR_BLOCK_DATA_ERR6    , INSTR_ERROR_BLOCK_DATA_ERR6	 },
    { HP34970A_INSTR_NUM_ERROR_BLOCK_DATA_ERR7    , INSTR_ERROR_BLOCK_DATA_ERR7	 },  
    { HP34970A_INSTR_NUM_ERROR_BLOCK_DATA_ERR8    , INSTR_ERROR_BLOCK_DATA_ERR8	 }, 
    { HP34970A_INSTR_NUM_ERROR_EXPRESSION_ERR	  , INSTR_ERROR_EXPRESSION_ERR	 },	 
    { HP34970A_INSTR_NUM_ERROR_EXPRESSION_ERR1    , INSTR_ERROR_EXPRESSION_ERR1  },		 
    { HP34970A_INSTR_NUM_ERROR_EXPRESSION_ERR2    ,	INSTR_ERROR_EXPRESSION_ERR2	 }, 
    { HP34970A_INSTR_NUM_ERROR_EXPRESSION_ERR3    ,	INSTR_ERROR_EXPRESSION_ERR3	 }, 
    { HP34970A_INSTR_NUM_ERROR_EXPRESSION_ERR4    ,	INSTR_ERROR_EXPRESSION_ERR4	 },
    { HP34970A_INSTR_NUM_ERROR_EXPRESSION_ERR5    , INSTR_ERROR_EXPRESSION_ERR5	 },	 
    { HP34970A_INSTR_NUM_ERROR_EXPRESSION_ERR6    , INSTR_ERROR_EXPRESSION_ERR6	 },	  
    { HP34970A_INSTR_NUM_ERROR_EXPRESSION_ERR7    , INSTR_ERROR_EXPRESSION_ERR6	 },	  
    { HP34970A_INSTR_NUM_ERROR_EXPRESSION_ERR8    , INSTR_ERROR_EXPRESSION_ERR8  },		  
    { HP34970A_INSTR_NUM_ERROR_TRG_IGNORED        , INSTR_ERROR_TRG_IGNORED 	 },
    { HP34970A_INSTR_NUM_ERROR_INIT_IGNORED       , INSTR_ERROR_INIT_IGNORED	 },
    { HP34970A_INSTR_NUM_ERROR_TRG_DEADLOK        , INSTR_ERROR_TRG_DEADLOK		 },
    { HP34970A_INSTR_NUM_ERROR_SET_CONFLICT       , INSTR_ERROR_SET_CONFLICT     },							   
    { HP34970A_INSTR_NUM_ERROR_DATA_OUT_RANGE     , INSTR_ERROR_DATA_OUT_RANGE   },
    { HP34970A_INSTR_NUM_ERROR_TOO_MUCH_DATA      , INSTR_ERROR_TOO_MUCH_DATA    },
    { HP34970A_INSTR_NUM_ERROR_ILLEG_PARAM_VAL    , INSTR_ERROR_ILLEG_PARAM_VAL  },
    { HP34970A_INSTR_NUM_ERROR_DATA_STALE         , INSTR_ERROR_DATA_STALE		 }, 
    { HP34970A_INSTR_NUM_ERROR_SELF_TEST_FAIL	  , INSTR_ERROR_SELF_TEST_FAIL   }, 
    { HP34970A_INSTR_NUM_ERROR_TOO_MANY_ERR	      , INSTR_ERROR_TOO_MANY_ERR	 },
    { HP34970A_INSTR_NUM_ERROR_QUERY_INTERR	 	  , INSTR_ERROR_QUERY_INTERR	 }, 
    { HP34970A_INSTR_NUM_ERROR_QUERY_UNTERMIN	  , INSTR_ERROR_QUERY_UNTERMIN   },
    { HP34970A_INSTR_NUM_ERROR_QUERY_DEADLOCKED   , INSTR_ERROR_QUERY_DEADLOCKED },
    { HP34970A_INSTR_NUM_ERROR_QUERY_UN_A_I_R     , INSTR_ERROR_QUERY_UN_A_I_R   },
    
       /*******************/
       /* Positive errors */
       /*******************/
       
    { HP34970A_INSTR_NUM_ERROR_I_UART_FRAMING     , INSTR_ERROR_I_UART_FRAMING },
    { HP34970A_INSTR_NUM_ERROR_I_UART_OVERRUN     , INSTR_ERROR_I_UART_OVERRUN },
    { HP34970A_INSTR_NUM_ERROR_RS232_F            , INSTR_ERROR_RS232_F		   },
    { HP34970A_INSTR_NUM_ERROR_RS232_O			  , INSTR_ERROR_RS232_O		   },
    { HP34970A_INSTR_NUM_ERROR_RS232_P			  , INSTR_ERROR_RS232_P		   },
    { HP34970A_INSTR_NUM_ERROR_COMMAND_ALL        , INSTR_ERROR_COMMAND_ALL    },
    { HP34970A_INSTR_NUM_ERROR_INP_BUF_OV         , INSTR_ERROR_INP_BUF_OV	   },
    { HP34970A_INSTR_NUM_ERROR_OUTP_BUF_OV		  , INSTR_ERROR_OUTP_BUF_OV    },
    { HP34970A_INSTR_NUM_ERROR_INSUF_MEM		  , INSTR_ERROR_INSUF_MEM	   },
    { HP34970A_INSTR_NUM_ERROR_ACHIVE_REQ_RES     , INSTR_ERROR_ACHIVE_REQ_RES },
    { HP34970A_INSTR_NUM_ERROR_OVERLOAD_MATH	  , INSTR_ERROR_OVERLOAD_MATH  },
    { HP34970A_INSTR_NUM_ERROR_COMM_NOT_ALL	      , INSTR_ERROR_COMM_NOT_ALL   },
    { HP34970A_INSTR_NUM_ERROR_FRONT_PANEL        , INSTR_ERROR_FRONT_PANEL	   },
    { HP34970A_INSTR_NUM_ERROR_RAM_R_W            , INSTR_ERROR_RAM_R_W		   },
    { HP34970A_INSTR_NUM_ERROR_A_D_SYNC           , INSTR_ERROR_A_D_SYNC	   },
    { HP34970A_INSTR_NUM_ERROR_A_D_SLOPE          , INSTR_ERROR_A_D_SLOPE	   },
    { HP34970A_INSTR_NUM_ERROR_CAL_RUNDOWN        , INSTR_ERROR_CAL_RUNDOWN    },
    { HP34970A_INSTR_NUM_ERROR_RUND_GAIN          , INSTR_ERROR_RUND_GAIN	   },
    { HP34970A_INSTR_NUM_ERROR_RUND_NOISY         , INSTR_ERROR_RUND_NOISY	   },
    { HP34970A_INSTR_NUM_ERROR_SERIAL_CONF        , INSTR_ERROR_SERIAL_CONF    },
    { HP34970A_INSTR_NUM_ERROR_DC_GAIN_X1		  , INSTR_ERROR_DC_GAIN_X1	   },
    { HP34970A_INSTR_NUM_ERROR_DC_GAIN_X10		  , INSTR_ERROR_DC_GAIN_X10    },
    { HP34970A_INSTR_NUM_ERROR_DC_GAIN_X100	      ,	INSTR_ERROR_DC_GAIN_X100   },	 
    { HP34970A_INSTR_NUM_ERROR_OHMS_500           , INSTR_ERROR_OHMS_500	   },
    { HP34970A_INSTR_NUM_ERROR_OHMS_5             , INSTR_ERROR_OHMS_5		   },
    { HP34970A_INSTR_NUM_ERROR_DC_1000            , INSTR_ERROR_DC_1000		   },
    { HP34970A_INSTR_NUM_ERROR_OHMS_10            , INSTR_ERROR_OHMS_10		   },
    { HP34970A_INSTR_NUM_ERROR_DC_CURR_F          , INSTR_ERROR_DC_CURR_F	   },
    { HP34970A_INSTR_NUM_ERROR_OHMS_100           , INSTR_ERROR_OHMS_100	   },
    { HP34970A_INSTR_NUM_ERROR_DC_HIGH            , INSTR_ERROR_DC_HIGH		   },
    { HP34970A_INSTR_NUM_ERROR_OHMS_1             , INSTR_ERROR_OHMS_1		   },
    { HP34970A_INSTR_NUM_ERROR_AC_RMS_ZERO        , INSTR_ERROR_AC_RMS_ZERO    },
    { HP34970A_INSTR_NUM_ERROR_AC_RMS_FULL        , INSTR_ERROR_AC_RMS_FULL    },
    { HP34970A_INSTR_NUM_ERROR_FREC_COUNT         , INSTR_ERROR_FREC_COUNT	   },
    { HP34970A_INSTR_NUM_ERROR_CAL_PRECH          , INSTR_ERROR_CAL_PRECH	   },
    { HP34970A_INSTR_NUM_ERROR_UN_SENS_LINE_F     , INSTR_ERROR_UN_SENS_LINE_F },
    { HP34970A_INSTR_NUM_ERROR_I_O_RESPOND        , INSTR_ERROR_I_O_RESPOND    },
    { HP34970A_INSTR_NUM_ERROR_I_O_FAIL      	  , INSTR_ERROR_I_O_FAIL	   },
    { HP34970A_INSTR_NUM_ERROR_CAL_SEC_DIS	      ,	INSTR_ERROR_CAL_SEC_DIS	   },
    { HP34970A_INSTR_NUM_ERROR_CAL_SEC			  ,	INSTR_ERROR_CAL_SEC   	   },
    { HP34970A_INSTR_NUM_ERROR_INVALID_S_CODE     , INSTR_ERROR_INVALID_S_CODE },
    { HP34970A_INSTR_NUM_ERROR_S_CODE_LONG        , INSTR_ERROR_S_CODE_LONG    },
    { HP34970A_INSTR_NUM_ERROR_CAL_ABORT          , INSTR_ERROR_CAL_ABORT	   },
    { HP34970A_INSTR_NUM_ERROR_CAL_VAL_OUT        , INSTR_ERROR_CAL_VAL_OUT    },
    { HP34970A_INSTR_NUM_ERROR_CAL_SIG_MEAS       , INSTR_ERROR_CAL_SIG_MEAS   },
    { HP34970A_INSTR_NUM_ERROR_CAL_SIG_FREQ       , INSTR_ERROR_CAL_SIG_FREQ   },
    { HP34970A_INSTR_NUM_ERROR_NO_CAL             , INSTR_ERROR_NO_CAL		   },
    { HP34970A_INSTR_NUM_ERROR_FULL_SCALE         , INSTR_ERROR_FULL_SCALE	   },
    { HP34970A_INSTR_NUM_ERROR_CAL_DCV            , INSTR_ERROR_CAL_DCV		   },
    { HP34970A_INSTR_NUM_ERROR_CAL_DCI            , INSTR_ERROR_CAL_DCI		   },
    { HP34970A_INSTR_NUM_ERROR_CAL_RES            , INSTR_ERROR_CAL_RES		   },
    { HP34970A_INSTR_NUM_ERROR_CAL_FRES           , INSTR_ERROR_CAL_FRES	   },
    { HP34970A_INSTR_NUM_ERROR_EXTEN_RES          , INSTR_ERROR_EXTEN_RES	   },
    { HP34970A_INSTR_NUM_ERROR_500V_DC            , INSTR_ERROR_500V_DC		   },
    { HP34970A_INSTR_NUM_ERROR_PRECHARGE_DAC      , INSTR_ERROR_PRECHARGE_DAC  },
    { HP34970A_INSTR_NUM_ERROR_A_D_TURNOVER       , INSTR_ERROR_A_D_TURNOVER   },
    { HP34970A_INSTR_NUM_ERROR_AC_FLAT            , INSTR_ERROR_AC_FLAT		   }, 
    { HP34970A_INSTR_NUM_ERROR_AC_LOW             , INSTR_ERROR_AC_LOW		   },  
    { HP34970A_INSTR_NUM_ERROR_AC_LOW_FREQ        , INSTR_ERROR_AC_LOW_FREQ    },
    { HP34970A_INSTR_NUM_ERROR_AC_RMS_NOISE       , INSTR_ERROR_AC_RMS_NOISE   },
    { HP34970A_INSTR_NUM_ERROR_AC_RMS_100		  , INSTR_ERROR_AC_RMS_100	   },
    { HP34970A_INSTR_NUM_ERROR_CAL_S_S			  , INSTR_ERROR_CAL_S_S		   }, 
    { HP34970A_INSTR_NUM_ERROR_CAL_S_D			  , INSTR_ERROR_CAL_S_D		   },  
    { HP34970A_INSTR_NUM_ERROR_CAL_DCV_CORR 	  , INSTR_ERROR_CAL_DCV_CORR   },
    { HP34970A_INSTR_NUM_ERROR_CAL_DCI_CORR		  , INSTR_ERROR_CAL_DCI_CORR   },
    { HP34970A_INSTR_NUM_ERROR_CAL_RES_CORR	      , INSTR_ERROR_CAL_RES_CORR   },
    { HP34970A_INSTR_NUM_ERROR_CAL_FRES_CORR      , INSTR_ERROR_CAL_FRES_CORR  },
    { HP34970A_INSTR_NUM_ERROR_CAL_AC			  , INSTR_ERROR_CAL_AC		   },
    { HP34970A_INSTR_NUM_ERROR_CAL_HPIB		      , INSTR_ERROR_CAL_HPIB	   }, 
    { HP34970A_INSTR_NUM_ERROR_CAL_INTERNAL	      , INSTR_ERROR_CAL_INTERNAL   },
	
};






/* Used for "C" externs in C++ */
#if defined(__cplusplus) || defined(__cplusplus__)
}
#endif 

#endif /* hp34970a_INCLUDE */

