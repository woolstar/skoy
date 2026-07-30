// IniFile.cpp - ini file processor
#include "stdafx.h"
#include <stdio.h>
#include <ctype.h>
#include <string.h>
//#include <conio.h>
#include <stdlib.h>
#include "filename.h"
#include "inifile.h"

#define INIBUFSIZE ( 512 + 1 )
#define FILELENGTH ( 80 + 1 ) /* dos file length limit */
extern char ApplDir[100];
FILE *IniFile = NULL;
//----------------------------------------------------------------------
bool OpenIniFile(void) {
// Open IniFile
char filename[81];
strcpy(filename,ApplDir);
strcat(filename,"iComm.ini");
//mprintf("setting file name to <%s>",filename);
if ((IniFile = fopen( filename, "rt")) != NULL )
	return true;
else
	mprintf("\nIni File %s not found --",filename);
	return false;
}

//----------------------------------------------------------------------
void CloseIniFile(void) {
if(IniFile != NULL)
	fclose(IniFile);
}

//----------------------------------------------------------------------
void trim( char *s )
{
    char *p, *q;

    /* trim left spaces */
    for ( p = s ; (*p) && isspace(*p) ; p++ );
    for ( q = s ; *p ; ) *q++ = *p++;
    *q = 0;

    /* trim right spaces */
    if ( q != s ) {
        while ( isspace( *(--q) ))
           *q = 0;
    }
}


//----------------------------------------------------------------------

/* GetSectionName destructive */
static char *GetSectionName( char *line )
{
    char *p;
    if ( *line == '[') {
        if ( (p = strchr( line , ']' )) != NULL ) {
            *p = 0;
            *line = ' ';
            trim( line );
            return( line );
        }
    }
    return( NULL );
}

//----------------------------------------------------------------------

static char *GetKeyData( char *line )
{
    char *p;

    if ( *line == '[' ) return( NULL );

    if ((p = strchr(line,'='))!=NULL ) {
        *p++ = 0;
        trim( line );
        trim( p );
        return( p );
    }
    return( NULL );
}

//----------------------------------------------------------------------
void GetIniString(char * OutString, char *section, char *key, char *def ) {
// Extracts string and copies to output buffer "OutString"
// If there is a problem with the ini file or keys, the default string is returned 
	 char *p;
     int insection = 0;
	 char buf[INIBUFSIZE];
// Open Ini File
	 if(!OpenIniFile()) {
	 	  strcpy(OutString, def );
		  cprintf("\n     [%s]%s - Using Default Value = %s",section,key,def);
		return;
		}
// Ini Open OK
        while ( fgets( buf, INIBUFSIZE - 1, IniFile ) != NULL ) {
            buf[ INIBUFSIZE - 1 ] = 0;
            trim( buf );
            if ( (*buf != '#') && ( *buf != ';' )) { // comment
                 if ( ( p = GetSectionName( buf )) != NULL ) //check if section name
					insection = !stricmp( p, section );
                else {
                    if ( insection != 0 ) { // data line
                        if ( (p = GetKeyData( buf )) != NULL ) {
                            if ( !stricmp( buf, key )) {
									strcpy(OutString, p);
									CloseIniFile();
									return;
							}
                        }
                    }
                }
            }
        } // end while
 
	CloseIniFile();
    /* didn't find it, use default */
	 	  strcpy(OutString, def );
		  cprintf("\nINI File Section (%s) or Key (%s) not found!!!",section,key);
		  cprintf("\n     Using Default Value - %s",def);
}

//----------------------------------------------------------------------

bool SetIniString(char *section, char *key, char *value )
{
	 char *name2;
	 FILE *in = NULL, *out = NULL;
	 int result = 0;
	 char *buf = NULL;
    char *p;
    int insection = 0;

	 char *filename;
	 if(!OpenIniFile())
		return false;

/* terminate values with CR or LF */
    if ( ( p = strchr( value , 13 )) != NULL ) *p = 0;
    if ( ( p = strchr( value , 10 )) != NULL ) *p = 0;

    do {
		  if ((buf = (char*)calloc( INIBUFSIZE , 1 )) == NULL ) break;
		  if ((name2 = (char*)calloc( FILELENGTH, 1 )) == NULL ) break;

//		  FileChangeExt(filename, ".TMP", name2 );
        if ( FileExists( name2 )) unlink( name2 );

        if (( out = fopen( name2, "wt" )) == NULL ) break;

        if (( in = fopen( filename, "rt" )) == NULL ) {
            fprintf( out, "[%s]\n", section );
            fprintf( out, "%s=%s\n", key, value );
            result = 1;
            break;
        }

        while ( fgets( buf, INIBUFSIZE - 1, in ) != NULL ) {
            buf[ INIBUFSIZE - 1 ] = 0;

            trim( buf );

            /* preserve comments */
            if ( (*buf == '#') || ( *buf == ';' )) {
                fprintf( out, "%s\n", buf );
                continue;
            }

            /* look for section names */
            if ( ( p = GetSectionName( buf )) != NULL ) {
                fprintf( out, "\n[%s]\n", p );

                if ( (insection = !stricmp( p, section )) != 0 ) {
                    /* write our new data */
                    fprintf( out , "%s=%s\n", key, value );
                    result = 1;
                }
                continue;
            }

            /* look for x=y */
            if ( ( p = GetKeyData( buf )) != NULL ) {
                if ( !insection || stricmp( buf, key )) {
                    fprintf(out,"%s=%s\n", buf, p );
                }
            }
            continue;
        }
        if ( result == 0 ) {
            fprintf( out, "[%s]\n", section );
            fprintf( out, "%s=%s\n", key, value );
            result = 1 ;
        }

    } while ( 0 );

    if ( in    != NULL ) fclose( in );
    if ( out   != NULL ) fclose( out );

    if ( result ) {
		  if ( FileExists( filename ) )
            FileRenameExt( filename, ".BAK" );
		  result = FileRenameExt( name2, FileGetExt( filename ));
    }

	 if ( buf   != NULL ) free( buf );
    if ( name2 != NULL ) free( name2 );
	 if ( filename != NULL ) free( filename );

//    dos_exit();
    return( true );
}
//----------------------------------------------------------------------
long GetIniLong(char *section, char *key, long def )
{
	 char s[200],defs[200];
	 long x;

	 sprintf(defs,"%u",def);
	 GetIniString(s, section, key, defs );
	 trim( s );  /* get rid of leading spaces */
	 x = atoi( s );

	 return( x );
}
//----------------------------------------------------------------------
bool GetIniBool(char *section, char *key, bool def ) {
	 char s[200],defs[200];

	 if(def)
		 strcpy(defs,"true");
	 else
		 strcpy(defs,"false");

	 GetIniString(s, section, key, defs );
	 trim( s );  /* get rid of leading spaces */
	 if(stricmp(s,"true")==0)
		return true;
	 else
		 return false;
}
//----------------------------------------------------------------------
long SetInilong(char *section, char *key, long value ) {
	 char s[32];

	 sprintf( s, "%u" , value );
	 return( SetIniString(section, key, s ));
}


