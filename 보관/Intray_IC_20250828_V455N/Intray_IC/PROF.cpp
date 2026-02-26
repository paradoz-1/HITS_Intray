#include "stdafx.h"
#include "prof.h"
#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>


long GetProfLong(char *fname, char *section, char *keyfmt,...) {
   char buf[512];
   va_list marker;
   va_start (marker, keyfmt);
   vsprintf_s (buf, (const char *) keyfmt, marker);
   va_end (marker);

   long r = GetPrivateProfileInt(section,buf,0,fname);

   return r;
}

int GetProfInt(char *fname, char *section, char *keyfmt,...) {
   char buf[512];
   va_list marker;
   va_start (marker, keyfmt);
   vsprintf_s (buf, (const char *) keyfmt, marker);
   va_end (marker);

   int r = GetPrivateProfileInt(section,buf,0,fname);

   return r;
}



// get value from multi value, delimiter=','
/*
long GetProfLong(char *fname, char *section, int index, char *keyfmt,...) {
   char buf[512],tstr[512]="";
   long r = 0;
   va_list marker;
   va_start (marker, keyfmt);
   vsprintf_s (buf, (const char *) keyfmt, marker);
   va_end (marker);

   GetProfStr(fname,section,tstr,511,buf);
  CStrToken  tk(tstr,',');
   if (index<0) index=0;
   if (tk.Num()<=index) return r;
   r = atol(tk.Token(index));
   return r;
}
*/

double GetProfDbl(char *fname, char *section, char *keyfmt,...) {
   char entry[512], rstr[512];
   va_list marker;
   va_start (marker, keyfmt);
   vsprintf_s (entry, (const char *) keyfmt, marker);
   va_end (marker);

   long r = GetPrivateProfileString(section,entry,"",rstr,511,fname);
   double v = 0;
   if (r>0) v = atof(rstr);

   return v;
}

void GetProfStr(char *fname, char *section, char *str, int max, char *keyfmt,...) {
   char entry[512];
   va_list marker;
   va_start (marker, keyfmt);
   vsprintf_s (entry, (const char *) keyfmt, marker);
   va_end (marker);

   GetPrivateProfileString(section,entry,"Error",str,max,fname);
}


void SetProfLong(char *fname, char *section, long value, char *keyfmt,...) {
   char buf[512];
   va_list marker;
   va_start (marker, keyfmt);
   vsprintf_s (buf, (const char *) keyfmt, marker);
   va_end (marker);

   char s[100];
   sprintf_s(s,"%ld",value);
   WritePrivateProfileString(section,buf,s,fname);
}

void SetProfInt(char *fname, char *section, int value, char *keyfmt,...) {
   char buf[512];
   va_list marker;
   va_start (marker, keyfmt);
   vsprintf_s (buf, (const char *) keyfmt, marker);
   va_end (marker);

   char s[100];
   sprintf_s(s,"%d",value);
   WritePrivateProfileString(section,buf,s,fname);
}



void SetProfDbl(char *fname, char *section, double value, int decimal, char *keyfmt,...) {
   char entry[512];
   va_list marker;
   va_start (marker, keyfmt);
   vsprintf_s (entry, (const char *) keyfmt, marker);
   va_end (marker);

   char fmt[100], vstr[256];
   sprintf_s(fmt,"%%.%dlf",decimal);
   sprintf_s(vstr,fmt,value);
   WritePrivateProfileString(section,entry,vstr,fname);
}
//key 를 변하게
void SetProfStr(char *fname, char *section, char *str, char *keyfmt,...) {
   char entry[512];
   va_list marker;
   va_start (marker, keyfmt);
   vsprintf_s (entry, (const char *) keyfmt, marker);
   va_end (marker);

   WritePrivateProfileString(section,entry,str,fname);
}


//쓰고자하는 것을 변하게
void SetProfStrV(char *fname, char *section, char *entry, char *strfmt,...) {
   char str[512];
   va_list marker;
   va_start (marker, strfmt);
   vsprintf_s (str, (const char *) strfmt, marker);
   va_end (marker);

   WritePrivateProfileString(section,entry,str,fname);
}

void SetProfStruct(LPCTSTR fname, LPCTSTR section, LPVOID strt,int size, LPCTSTR keyfmt,...) {
   char entry[512];                                                       
   va_list marker;                                                        
   va_start (marker, keyfmt);                                             
   vsprintf_s (entry, (const char *) keyfmt, marker);                       
   va_end (marker);                                                       
                                                                          
   WritePrivateProfileStruct(section,entry,strt,size,fname);    
   
}                                                                         

void GetProfStruct(LPCTSTR fname, LPCTSTR section, LPVOID strt,int size, LPCTSTR keyfmt,...) {
   char entry[512];                                                       
   va_list marker;                                                        
   va_start (marker, keyfmt);                                             
   vsprintf_s (entry, (const char *) keyfmt, marker);                       
   va_end (marker);                                                       
                                                                          
   GetPrivateProfileStruct(section,entry,strt,size,fname);    
   
}   