// stdafx.cpp : source file that includes just the standard includes
//	HITS.pch will be the pre-compiled header
//	stdafx.obj will contain the pre-compiled type information

#include "stdafx.h"




void trace(LPCTSTR lpszFormat, ...)
{
    HWND hTracePlus = ::FindWindow(NULL,"TracePlus");
    if (hTracePlus)
    {
        char szBuf[1024]={0,};
        va_list args;
        va_start(args, lpszFormat);
        _vsntprintf_s(szBuf, 1024, lpszFormat, args);
        va_end(args);
        szBuf[1023] = 0;

        COPYDATASTRUCT cds;
        cds.dwData = 0;
        cds.cbData = strlen(szBuf);
        cds.lpData = szBuf;
        ::SendMessage(hTracePlus, WM_COPYDATA, (WPARAM)NULL, (LPARAM)&cds);
    }
}