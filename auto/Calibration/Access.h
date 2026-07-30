// Access.h

#define	Access_ANYONE		0
#define	Access_OWNER		1
#define	Access_INSTALLER	2
#define	Access_TECH			3
#define	Access_GRID			4
#define	Access_CALIB		5
#define	Access_FACTORY		6
#define   Access_SUPERUSER    7

#define PW_PRODUCTION 2355 // Production
#define PW_BETA 1234 // Beta

extern unsigned int AccessPassword;
extern unsigned long AccessChallenge;
extern unsigned int RequestedAccess;

////////////////////////////////////////////////////////////////////////////////////////////////	
unsigned int OldGetSecurityKey(void);
unsigned short GetSecurityKey(unsigned short sync);
void AccessInit(void);
char* AccessString(unsigned int AccessLevel);
char* TableString(unsigned int TableLevel);