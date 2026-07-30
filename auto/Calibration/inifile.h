
// Inifile.h----------------------------------------------------------------------
void trim( char *s );
extern void GetIniString(char * String, char *section, char *key, char *def );
extern bool SetIniString(char *section, char *key, char *value );
extern long GetIniLong(char *section, char *key, long def );
extern long SetIniLong(char *section, char *key, long value );
bool GetIniBool(char *section, char *key, bool def );
