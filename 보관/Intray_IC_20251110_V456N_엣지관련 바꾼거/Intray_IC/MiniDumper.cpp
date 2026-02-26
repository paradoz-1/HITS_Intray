#include "stdafx.h"

#include "MiniDumper.h"

/*
App.cpp에 추가 사항

#include "MiniDumper.h"
App::InitInstance()
{
	
	CMiniDumper mDump( _T("Mark_MiniDump") );
}

*/
LPCTSTR CMiniDumper::m_szAppName;

CMiniDumper::CMiniDumper( LPCTSTR szAppName )
{
    m_szAppName = szAppName ? /*wcsdup*/(szAppName) : _T("Application");

    ::SetUnhandledExceptionFilter( TopLevelFilter );
}

//#include <UtilWin32/xTime.h>
LONG CMiniDumper::TopLevelFilter( struct _EXCEPTION_POINTERS *pExceptionInfo )
{
    LONG retval = EXCEPTION_CONTINUE_SEARCH;
    HWND hParent = NULL;      // find a better value for your app

    // firstly see if dbghelp.dll is around and has the function we need
    // look next to the EXE first, as the one in System32 might be old
    // (e.g. Windows 2000)
    HMODULE hDll = NULL;
    TCHAR szDbgHelpPath[_MAX_PATH];

    if (GetModuleFileName( NULL, szDbgHelpPath, _MAX_PATH ))
    {
        TCHAR *pSlash = _tcsrchr( szDbgHelpPath, '\\' );
        if (pSlash)
        {
            _tcscpy( pSlash+1, _T("DBGHELP.DLL") );
            hDll = ::LoadLibrary( szDbgHelpPath );
        }
    }

    if (hDll==NULL)
    {
        // load any version we can
        hDll = ::LoadLibrary( _T("DBGHELP.DLL") );
    }

    LPCTSTR szResult = NULL;

    if (hDll)
    {
        MINIDUMPWRITEDUMP pDump = (MINIDUMPWRITEDUMP)::GetProcAddress( hDll, "MiniDumpWriteDump" );
        if (pDump)
        {
			// ask the user if they want to save a dump file
			//   if (::MessageBox( NULL, _T("Something bad happened in your program, would you like to save a diagnostic file?"), m_szAppName, MB_YESNO )==IDYES)
			if ( AfxMessageBox( _T("[ Error ] Create dump file?"), MB_YESNO )==IDYES)
            {
				TCHAR szDumpPath[_MAX_PATH];
				TCHAR szScratch [_MAX_PATH];
				
				// work out a good place for the dump file
				//    if (!GetTempPath( _MAX_PATH, szDumpPath ))
                _tcscpy( szDumpPath, _T("c:\\temp\\dump\\") );
	
				//////////////////////////////////////////////////////////////////////////
				//CxTime xTime = CxTime::GetCurrentTime();
				CTime xTime = CTime::GetCurrentTime();
				CString strToday;
				strToday.Format( _T("%04dY_%02dM_%02dD_%02dH_%02dM_%02dS"), xTime.GetYear(), xTime.GetMonth(), xTime.GetDay(), xTime.GetHour(), xTime.GetMinute(), xTime.GetSecond() );
				
				_tcscat( szDumpPath, strToday );
				MakeDirectory( szDumpPath );

				CString strDumpFolder = szDumpPath;
				_tcscat( szDumpPath, _T("\\") );
				//////////////////////////////////////////////////////////////////////////
				
				_tcscat( szDumpPath, m_szAppName );
				_tcscat( szDumpPath, _T(".dmp") );
			
				//////////////////////////////////////////////////////////////////////////
				// Copy File : pdb , exe
				
				CString strExeFileName = GetExecuteFile();
				CString strExeFolderPath = GetExecuteDirectory();
				
				CString strSrcPdbFilePath = strExeFolderPath + _T("\\") + strExeFileName + _T(".pdb");
				CString strDstPdbFilePath = strDumpFolder + _T("\\") + strExeFileName + _T(".pdb");
	
				::CopyFile( strSrcPdbFilePath, strDstPdbFilePath, FALSE );
				//////////////////////////////////////////////////////////////////////////
							
                // create the file
                HANDLE hFile = ::CreateFile( szDumpPath, GENERIC_WRITE, FILE_SHARE_WRITE, NULL, CREATE_ALWAYS,
                    FILE_ATTRIBUTE_NORMAL, NULL );
				
                if (hFile!=INVALID_HANDLE_VALUE)
                {
                    _MINIDUMP_EXCEPTION_INFORMATION ExInfo;

                    ExInfo.ThreadId = ::GetCurrentThreadId();
                    ExInfo.ExceptionPointers = pExceptionInfo;
                    ExInfo.ClientPointers = NULL;

                    // write the dump
                    BOOL bOK = pDump( GetCurrentProcess(), GetCurrentProcessId(), hFile, MiniDumpNormal, &ExInfo, NULL, NULL );
                    if (bOK)
                    {
                        sprintf_s( szScratch, _T("Saved dump file to '%s'"), szDumpPath );
                        szResult = szScratch;
                        retval = EXCEPTION_EXECUTE_HANDLER;
                    }
                    else
                    {
                        sprintf_s( szScratch, _T("Failed to save dump file to '%s' (error %d)"), szDumpPath, GetLastError() );
                        szResult = szScratch;
                    }
                    ::CloseHandle(hFile);
                }
                else
                {
                    sprintf_s( szScratch, _T("Failed to create dump file '%s' (error %d)"), szDumpPath, GetLastError() );
                    szResult = szScratch;
                }
            }
        }
        else
        {
            szResult = _T("DBGHELP.DLL too old");
        }
    }
    else
    {
        szResult = _T("DBGHELP.DLL not found");
    }

    if (szResult)
        AfxMessageBox( szResult ); //::MessageBox( NULL, szResult, m_szAppName, MB_OK );

    return retval;
}

void CMiniDumper::MakeDirectory( CString strDir )
{
	if ( strDir.Right(1) == _T("\\") )
		strDir = strDir.Left(strDir.GetLength()-1); 
	if ( GetFileAttributes(strDir) != -1 )
		return;
	
	DWORD dwErr = GetLastError();
	if ( !((dwErr == ERROR_PATH_NOT_FOUND) || (dwErr == ERROR_FILE_NOT_FOUND)) )
		return;
	
	int nFound = strDir.ReverseFind( _T('\\') );
	MakeDirectory( strDir.Left(nFound) );
	::CreateDirectory( strDir, NULL );
}

CString CMiniDumper::GetExecuteFile()
{
	TCHAR    chPath[_MAX_PATH];
	TCHAR    chDrive[_MAX_DRIVE];
	TCHAR    chDir[_MAX_DIR];
	TCHAR    chFName[_MAX_FNAME];
	TCHAR    chExt[_MAX_EXT];
	CString strFile;
	
	::GetModuleFileName(NULL, chPath, MAX_PATH);
	_tsplitpath(chPath, chDrive, chDir, chFName, chExt);
	strFile.Format(_T("%s"), chFName);
	strFile.MakeUpper();
	
	return strFile;
}


CString CMiniDumper::GetExecuteDirectory()
{
#ifndef MAX_PATH
#	define MAX_PATH 260
#endif
	TCHAR spBuf[MAX_PATH];
	::GetModuleFileName(NULL, spBuf, sizeof(spBuf));
	
	CString strFullPath( spBuf ); 
	
	int nBackSlashPos = strFullPath.ReverseFind( _T('\\') );
	
	CString strPath = strFullPath.Mid( 0, nBackSlashPos );
	
	return strPath;
}
