#ifndef __PROF_H__
#define __PROF_H__

//
// Examples
//
//     int threshold = GetProfLong("test.ini","Common","Threshold");
//     SetProfLong("test.ini","Common",threshold,"Threshold");
//
// Parameters
//
//     fname    : ini file name
//     section  : section
//     keyfmt   : entry (variable parameter)
//     entry    : entry(same as keyfmt but not variable parameter)
//     str      : receive string buffer
//     max      : maximum length of receive string
//     index    : automaticaly added to tail of entry
//     value    : value to write
//
// Description
//     GetProfLong   Get integer value from ini file
//     GetProfLong   Get integer value from ini file and bye generated index
//     GetProfDbl    Get double value from ini file
//     GetProfStr    Get string value from ini file
//     SetProfLong   Set integer value to ini file
//     SetProfDbl    Set integer value to ini file
//     SetProfStr    Set string value to ini file
//     SetProfStrV   Set string value to ini file but different parameter order

long   GetProfLong(char *fname, char *section, char *keyfmt,...);
long   GetProfLong(char *fname, char *section, int index, char *keyfmt,...);
double GetProfDbl (char *fname, char *section, char *keyfmt,...);
void   GetProfStr (char *fname, char *section, char *str, int max, char *keyfmt,...);
void   SetProfLong(char *fname, char *section, long value, char *keyfmt,...);
void   SetProfDbl (char *fname, char *section, double value, int decimal, char *keyfmt,...);
void   SetProfStr (char *fname, char *section, char *str, char *keyfmt,...);
void   SetProfStrV(char *fname, char *section, char *entry, char *strfmt,...);
void   SetProfInt(char *fname, char *section, int value, char *keyfmt,...);
int    GetProfInt(char *fname, char *section, char *keyfmt,...);


void   SetProfStruct(LPCTSTR fname, LPCTSTR section, LPVOID strt,int size, LPCTSTR keyfmt,...);
void   GetProfStruct(LPCTSTR fname, LPCTSTR section, LPVOID strt,int size, LPCTSTR keyfmt,...);

#endif