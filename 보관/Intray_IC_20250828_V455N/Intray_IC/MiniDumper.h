
#include <windows.h>

#if _MSC_VER < 1300
#define DECLSPEC_DEPRECATED
// VC6: Platform SDK headers Path ( Or, Add Path To Vision Studio ) 
#include "dbghelp.h"   // must be XP version of file
#else
// VC7: ships with updated headers
#include "dbghelp.h"
#endif

// based on dbghelp.h
typedef BOOL (WINAPI *MINIDUMPWRITEDUMP)(HANDLE hProcess, DWORD dwPid, HANDLE hFile, MINIDUMP_TYPE DumpType,
                                         CONST PMINIDUMP_EXCEPTION_INFORMATION ExceptionParam,
                                         CONST PMINIDUMP_USER_STREAM_INFORMATION UserStreamParam,
                                         CONST PMINIDUMP_CALLBACK_INFORMATION CallbackParam
                                         );

class CMiniDumper
{
private:
    static LPCTSTR m_szAppName;

    static LONG WINAPI TopLevelFilter( struct _EXCEPTION_POINTERS *pExceptionInfo );
	static void MakeDirectory( CString strDir );
	static CString GetExecuteFile();
	static CString GetExecuteDirectory();
public:
    CMiniDumper( LPCTSTR szAppName );
};



