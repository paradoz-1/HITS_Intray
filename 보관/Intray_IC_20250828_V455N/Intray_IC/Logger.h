#pragma once

//#include <cstringt.h>
#include <afxmt.h>

class CPSLogger
{
public:
	//로그레벨
	enum LogLevel
	{
		lvNone = 0,
		lvDebug = 1,
		lvInfo = 2,
		lvSuccess = 4,
		lvWarning = 8,
		lvError = 16,
		lvFatal = 32,
		lvAll = 0xFFFF,
	};

	//상태
	enum State
	{
		stStopped = 0,
		stRunning,
		stPaused
	};

protected:
	//필드
	CCriticalSection m_cs;		//크리티컬섹션
	CString m_strLogFileName;	//로그파일명
	CString m_strLogPath;		//로그파일경로
	bool m_bAppend;				//추가여부
	CStdioFile m_File;			//파일
	LogLevel m_loglevels;		//로그레벨
	State m_state;				//로거상태

	//로그개수
	UINT m_nDebugMsgs;
	UINT m_nInfoMsgs;
	UINT m_nSuccessMsgs;
	UINT m_nWarningMsgs;
	UINT m_nErrorMsgs;
	UINT m_nFatalMsgs;

public :
	CPSLogger(CString strLogPath, CString strFileName = "", bool bAppend = true);
	virtual ~CPSLogger();

public:
	CString MakeValidLogFileName();	//중복되지 않는 로그파일명 구함
	CString MakeValidLogFileName(CString strFileName);
	bool WriteLogMsg(LogLevel level, CString strMsg);	//로그쓰기
	bool WriteLogHeader();			//로그 헤더
	CString GetLevelText(LogLevel lv);	//로그레벨의 text 리턴

	//opertation
	bool Start();
	bool Pause();
	bool Resume();
	bool Stop();

	//write log 
	bool Debug(CString msg);
	bool Info(CString msg);
	bool Success(CString msg);
	bool Warning(CString msg);
	bool Error(CString msg);
	bool Fatal(CString msg);
};