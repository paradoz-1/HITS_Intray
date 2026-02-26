#include "stdafx.h"
#include "Logger.h"
#include "Util.h"

CPSLogger::CPSLogger(CString strLogPath,CString strFileName, bool bAppend)
{

	m_strLogFileName = "";	//로그파일명
	m_strLogPath = "";		//로그파일경로
	m_bAppend = false;		//추가여부
	m_loglevels = lvNone;	//로그레벨
	m_state = stStopped;	//로거상태

	//로그개수
	m_nDebugMsgs	= 0;
	m_nInfoMsgs		= 0;
	m_nSuccessMsgs	= 0;
	m_nWarningMsgs	= 0;
	m_nErrorMsgs	= 0;
	m_nFatalMsgs	= 0;

	m_strLogPath = strLogPath;
	if(m_strLogPath.Right(1) != "\\")	//끝에 역슬래시 붙여주기
		m_strLogPath += "\\";

	//로그 폴더가 없는 경우 생성
	if(!IsDirectoryExists(m_strLogPath))
	{
		CreateDir((char*) m_strLogPath.GetBuffer(64));	//dihans_64추가
	}

	if( strFileName == "" )
		m_strLogFileName = MakeValidLogFileName();
	else
		m_strLogFileName = MakeValidLogFileName(strFileName);

	m_bAppend = bAppend;
	m_loglevels = lvAll;
}

CPSLogger::~CPSLogger()
{
	Stop();
}

//중복되지 않는 로그파일명 구함
CString CPSLogger::MakeValidLogFileName()
{
	CString strRet("");
	CString strLogFileName("");
	CString strFileName("");

	bool bTodayLogExist = false;
	int nCnt = 0;

	//파일명은 오늘날짜를 구해서 생성
	CTime time = CTime::GetTickCount();
	CString strTodayLogDate("");
	strTodayLogDate.Format("%04d-%02d-%02d", time.GetYear(), time.GetMonth(), time.GetDay());
	CFileFind ff;

	BOOL bWorking = ff.FindFile(m_strLogPath + "*.log");

	while(bWorking)
	{
		bWorking = ff.FindNextFile();
		
		if(ff.IsDirectory())
			continue;

		strFileName = ff.GetFileName();
		if(strFileName.Left(10) == strTodayLogDate)
		{
			bTodayLogExist = true;
			nCnt++;
		}
	}

	strLogFileName.Format("%04d-%02d-%02d.log", time.GetYear(), time.GetMonth(), time.GetDay());
	strRet = m_strLogPath + strLogFileName;

	return strRet;
}


//인자로 받은 파일명 사용함.
CString CPSLogger::MakeValidLogFileName(CString strFileName)
{
	CString strRet("");
	CString strLogFileName("");
	//CString strFileName("");
	
	bool bTodayLogExist = false;
	int nCnt = 0;

	CFileFind ff;
	CString strFullName;
	strFullName.Format("%s%s",m_strLogPath,strFileName);
	
//	BOOL bWorking = ff.FindFile(strFullName);
	
	
	strRet = strFullName;
	
	return strRet;
}


//로그레벨의 text 리턴
CString CPSLogger::GetLevelText(LogLevel lv)
{
	switch(lv)
	{
	case lvNone:
		return "[N]";

	case lvDebug:
		return "[D]";

	case lvInfo:
		return "[I]";

	case lvSuccess:
		return "[S]";

	case lvWarning:
		return "[W]";

	case lvError:
		return "[E]";

	case lvFatal:
		return "[F]";

	case lvAll:
		return "[A]";

	}

	return "[N]";
}

//로그쓰기
bool CPSLogger::WriteLogMsg(LogLevel level, CString strMsg)
{
	if(m_state != stRunning)
		return false;

	if( (m_loglevels & (UINT) level) != (UINT) level)
		return false;

	CString strLogMsg("");
	CString strTodayLogDate("");
	CString strNowFileName("");

	m_cs.Lock();

	CTime time = CTime::GetTickCount();
	strLogMsg.Format("%02d:%02d:%02d %s %s\n", time.GetHour(), time.GetMinute(), time.GetSecond(), GetLevelText(level), strMsg);

	//로그를 쓰기전에 날짜변경이 있는지 체크(즉 새벽12시 가 넘어가는지 체크)
	strTodayLogDate.Format("%04d-%02d-%02d", time.GetYear(), time.GetMonth(), time.GetDay());
	strNowFileName = ::PathFindFileNameA( m_strLogFileName);
	strNowFileName = strNowFileName.Left(10);

	//날짜가 변경됐으면 정지후 다시 시작시킴
	if(strTodayLogDate != strNowFileName)
	{
		Stop();
		m_nDebugMsgs	= 0;
		m_nInfoMsgs		= 0;
		m_nSuccessMsgs	= 0;
		m_nWarningMsgs	= 0;
		m_nErrorMsgs	= 0;
		m_nFatalMsgs	= 0;

		m_strLogFileName = MakeValidLogFileName();

		Start();
	}

	//m_File
	m_File.WriteString(strLogMsg);	
	m_File.Flush();	//플러싱을 해서 파일을 실제로 써주어야 함. (프로그램이 갑자기 죽어도 마지막 로그가 남도록)

	m_cs.Unlock();

	return true;
}


bool CPSLogger::WriteLogHeader()
{
	if(m_state != stRunning)
		return false;
	
	m_cs.Lock();

	CString strLogMsg;
	CTime time = CTime::GetTickCount();
	strLogMsg.Format("- Date : %04d/%02d/%02d\n", time.GetYear(), time.GetMonth(), time.GetDay());
	
	m_File.WriteString("################ HITS Inspection System ################\n");
	m_File.WriteString("- Created by HITS LogSystem\n");
	m_File.WriteString(strLogMsg);
	m_File.WriteString("####################################################\n");

	m_File.Flush();

	
	m_cs.Unlock();
	
	return true;
}



//opertation
bool CPSLogger::Start()
{	
	if(m_state != stStopped)
	{
		return false;
	}

	if(m_strLogFileName == "")
		return false;

	if(m_strLogPath == "")
		return false;

	m_cs.Lock();

	if(!m_bAppend)
	{
		DeleteFile(m_strLogFileName);
	}
	
	BOOL bNewFile = FALSE;	//dihans

	//파일이 존재할 경우
	if(FileExist(m_strLogFileName))
	{
		m_File.Open(m_strLogFileName,  CFile::modeReadWrite | CFile::typeText | CFile::shareDenyNone);
		m_File.SeekToEnd();	//dihans_추가
	}
	else
	{
		bNewFile = TRUE;
		m_File.Open(m_strLogFileName,  CFile::modeReadWrite | CFile::modeCreate | CFile::typeText | CFile::shareDenyNone);
	}

	//WriteLogMsg(lvInfo, "[Log Started].");

	m_state = stRunning;

	if( bNewFile )
	{
		WriteLogHeader();
	}
	
	m_cs.Unlock();

	
	return true;
}

//로거 일시정지 기능
bool CPSLogger::Pause()
{	
	m_cs.Lock();

	if(m_state != stRunning)
		return false;

	m_state = stPaused;

	m_cs.Unlock();

	return true;
}

//로거 resume
bool CPSLogger::Resume()
{
	m_cs.Lock();

	if(m_state != stPaused)
		return false;

	m_state = stRunning;

	m_cs.Unlock();

	return true;
}

//로거 정지
bool CPSLogger::Stop()
{
	m_cs.Lock();

	if(m_state != stRunning)
		return false;

	m_state = stStopped;
	m_File.Close();

	m_cs.Unlock();	

	return false;
}

//write log 
bool CPSLogger::Debug(CString msg)
{
	m_nDebugMsgs++;

	return WriteLogMsg(lvDebug, msg);
}

bool CPSLogger::Info(CString msg)
{
	m_nInfoMsgs++;

	return WriteLogMsg(lvInfo, msg);
}

bool CPSLogger::Success(CString msg)
{
	m_nSuccessMsgs++;

	return WriteLogMsg(lvSuccess, msg);
}

bool CPSLogger::Warning(CString msg)
{
	m_nWarningMsgs++;

	return WriteLogMsg(lvWarning, msg);
}

bool CPSLogger::Error(CString msg)
{
	m_nErrorMsgs++;

	return WriteLogMsg(lvError, msg);;
}
	
bool CPSLogger::Fatal(CString msg)
{
	m_nFatalMsgs++;

	return WriteLogMsg(lvFatal, msg);
}



