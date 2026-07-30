//---------------------------------------------------------------------------


#pragma hdrstop

#include "SkyStreamTextComm.h"
#include <stdio.h>
//---------------------------------------------------------------------------
#include <string.h>
#pragma package(smart_init)

TSkyStreamTextComm::TSkyStreamTextComm()
{
	SerialPort = new CSerialPort();
    SerialPort->EOL_Delimeter = "\r> ";
//TODO:verify if removing TThread from the serial wrapper has killed this functionality	SerialPort->Resume();

}

TSkyStreamTextComm::~TSkyStreamTextComm()
{
	delete SerialPort;



}
void TSkyStreamTextComm::Send(String Command)
{
	SerialPort->Send(Command);
	SleepEx(1000,true);

}

bool TSkyStreamTextComm::GetNumber(String Command, double *Number)
{
	bool IsValidNumber;
	String Response;

	Send(Command);
	Recv(Response, Number, &IsValidNumber, TSkyStreamTextComm::eLastLineOnly);

	return IsValidNumber;
}

bool TSkyStreamTextComm::GetString(String Command, String &Str)
{
	bool IsValidNumber;
	int status;
	String Response;
	double Number;

	Send(Command);
	status = Recv(Response, &Number, &IsValidNumber, TSkyStreamTextComm::eLastLineOnly);
	Str = Response;

	return status;
}

bool TSkyStreamTextComm::SendCommandOnly(String Command)
{
	bool IsValidNumber;
	String Response;
	int status;
	double Number;

	Send(Command);
	status = Recv(Response, &Number, &IsValidNumber, TSkyStreamTextComm::eLastLineOnly);

	return status;
}

int TSkyStreamTextComm::Recv(String &Response,
									double *Value,
									bool *NumberValid,
									enum EResponseFlags WhatPartOfResponse)
{
	String OurResponse;
	int status;
	char *response;
 //	char **tokens;
	char *ptr;
	double pos_number, neg_number;
	bool in_token = false;
	char *beginToken = NULL;

	TStringList *TokenList = new TStringList;

	COMSTAT stat;  //typedef for _COMSTAT *ptr

	//swallow the echo back of the command (and the newline stuff)
	SerialPort->EOL_Delimeter = "\n\r";
	status = SerialPort->Recv(Response);

	SerialPort->EOL_Delimeter = "\r> "; //change EOL for end of line (carrat prompt)
	do
	{
		String Response;

		Response = "";

		SerialPort->GetStatus(stat);
		if(stat.cbInQue > 0)
		{
			status = SerialPort->Recv(Response);
			OurResponse += Response;

			SerialPort->GetStatus(stat);
		}
	}while(status && (stat.cbInQue > 0) );

	if(!status)
	{
		//timed out?
			return status;
	}


//	response = (char *) malloc(OurResponse.Length() * sizeof(char));
	response =  new char[OurResponse.Length() + 1];
	strcpy(response, OurResponse.c_str());

//	tokens = (char **) malloc(sizeof(char **));
//	tokens = new char *[1];
//	tokens[token_index] = NULL;

	//walk down the string, replace white space with '\0'
	//and malloc/realloc char *tokens[] to make an array of strings from the squashed white space...
	for(ptr = response; *ptr != '\0'; ptr++)
	{

		if(!isspace(*ptr) && in_token == false) //non white-space
		{
		  //this is a one shot execution at the beginning of any non white-space
		  in_token = true;
		  //assign current string to token[token_index] before increment below
		  //tokens[token_index] = ptr;
		  //++token_index;
		  beginToken = ptr;

		  //always keep char *tokens[x] n+1 elements long where tokens[n+1] is NULL like argv
		  //tokens = (char **) realloc((void *)tokens, sizeof(char **) * (token_index + 1));
		  //token_index is now n+1 from above... assign NULL to tokens[n+1]...
		  //tokens[token_index] = NULL;
		}
		if(in_token == false)
		{
               beginToken = ptr;
          }
		//squash whitespace with string null chars '\0'
		if(isspace(*ptr)) //concatentate one or more white spaces
		{
			*ptr = '\0';
			in_token = false;
			if(beginToken != NULL && beginToken != ptr)
				TokenList->Add(String(beginToken));
		}
	}

 //	int foo;
	*NumberValid = false;
	if(TokenList->Count > 1)
	{
		char pos_string[256];
		char neg_string[256];
		//test if it is a number

		if(((sscanf(TokenList->Strings[0].c_str(), "%[-+.0-9]", &pos_string)) > 0)
			&& ((sscanf(TokenList->Strings[1].c_str(), "%[-+.0-9]", &neg_string)) > 0))
		{
			sscanf(TokenList->Strings[0].c_str(), "%lf", &pos_number);
			sscanf(TokenList->Strings[1].c_str(), "%lf", &neg_number);
			if( pos_number == -neg_number)
			{
				*Value = atof(pos_string);
				*NumberValid = true;
			}
		}
	}

	if (response) delete response;

	if(WhatPartOfResponse == eTheWholeEnchilada)
		OurResponse = Response + OurResponse;

	Response = OurResponse;
	return 0; //SUCCESS

}

