// CommProc.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "CommProc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCommProc

CCommProc::CCommProc()
{
}

CCommProc::~CCommProc()
{
//	AfxMessageBox("CCommProc");
   CloseComm(m_CommInfo[1].bConnected,1);
   CloseComm(m_CommInfo[3].bConnected,3);
   //CloseComm(m_CommInfo[4].bConnected,4);
}


BEGIN_MESSAGE_MAP(CCommProc, CWnd)
	//{{AFX_MSG_MAP(CCommProc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CCommProc message handlers
#define ASCII_BEL       0x07
#define ASCII_BS        0x08
#define ASCII_LF        0x0A
#define ASCII_CR        0x0D
#define ASCII_XON       0x11
#define ASCII_XOFF      0x13

#define BARCODE_LENGTH 9            


DWORD FAR PASCAL CommWatch1( LPSTR lpData )
{
#define MAXBLOCK 4096

	DWORD       dwEvtMask ;	
	OVERLAPPED	os;
	BYTE		abIn[MAXBLOCK + 1];
	int			nLength;
	//struct tagCommInfo * Comm = (struct tagCommInfo *) lpData;

	memset( &os, 0, sizeof( OVERLAPPED ) ) ;

	// create I/O event used for overlapped read

	os.hEvent = CreateEvent( NULL,    // no security
                            TRUE,    // explicit reset req
                            FALSE,   // initial event reset
                            NULL ) ; // no name
	if (os.hEvent == NULL)
	{
		MessageBox(NULL, "ERROR", "Event Set", MB_OK);
        return ( FALSE ) ;
	}

	if (!SetCommMask(pFrame1->CommProc.m_CommInfo[1].hDev, EV_RXCHAR | EV_TXEMPTY)) 
	{
		MessageBox(NULL, "ERROR", "SetCommMask Error", MB_OK);
		return ( FALSE ) ;
	}

    while (pFrame1->CommProc.m_CommInfo[1].bConnected)
    {
		dwEvtMask = 0 ;

		WaitCommEvent(pFrame1->CommProc.m_CommInfo[1].hDev, &dwEvtMask, NULL );

		if ((dwEvtMask & EV_RXCHAR) == EV_RXCHAR)
		{
			do {
				memset(abIn, 0, MAXBLOCK);
				nLength = pFrame1->CommProc.ReadCommBlock((LPSTR)abIn, MAXBLOCK,1);
				if (nLength != 0) 
				{
//					if (Win.p.wndWork != NULL) Win.p.wndWork->SendMessage(WM_USER + 1, nLength, (LONG)&abIn);
					pFrame1->CommProc.PushToQue((LPSTR)abIn, nLength,1);
				}
			} while (nLength > 0);
		   
		}
    }

   // get rid of event handle
    CloseHandle( os.hEvent ) ;

   // clear information in structure (kind of a "we're done flag")
   pFrame1->CommProc.m_CommInfo[1].dwThreadID = 0 ;
   pFrame1->CommProc.m_CommInfo[1].hCommWatchThread = NULL ;
   return( TRUE ) ;

} // end of CommWatchScanner1()

DWORD FAR PASCAL CommWatch3( LPSTR lpData )
{
	DWORD       dwEvtMask ;	
	OVERLAPPED os;
#define MAXBLOCK 4096
	BYTE abIn[MAXBLOCK + 1];
	int nLength;
	//struct tagCommInfo * Comm = (struct tagCommInfo *) lpData;

	memset( &os, 0, sizeof( OVERLAPPED ) ) ;

	// create I/O event used for overlapped read

	os.hEvent = CreateEvent( NULL,    // no security
                            TRUE,    // explicit reset req
                            FALSE,   // initial event reset
                            NULL ) ; // no name
	if (os.hEvent == NULL)
	{
		MessageBox(NULL, "ERROR", "Event Set", MB_OK);
        return ( FALSE ) ;
	}

	if (!SetCommMask(pFrame1->CommProc.m_CommInfo[3].hDev, EV_RXCHAR | EV_TXEMPTY)) 
	{
		MessageBox(NULL, "ERROR", "SetCommMask Error", MB_OK);
		return ( FALSE ) ;
	}

    while (pFrame1->CommProc.m_CommInfo[3].bConnected)
    {
		dwEvtMask = 0 ;

		WaitCommEvent(pFrame1->CommProc.m_CommInfo[3].hDev, &dwEvtMask, NULL );

		if ((dwEvtMask & EV_RXCHAR) == EV_RXCHAR)
		{
			do {
				memset(abIn, 0, MAXBLOCK);
				nLength = pFrame1->CommProc.ReadCommBlock((LPSTR)abIn, MAXBLOCK,3);
				if (nLength != 0) {
//					if (Win.p.wndWork != NULL) Win.p.wndWork->SendMessage(WM_USER + 1, nLength, (LONG)&abIn);
					pFrame1->CommProc.PushToQue((LPSTR)abIn, nLength,3);
				}
			} while (nLength > 0);
		   
		}
    }

   // get rid of event handle
    CloseHandle( os.hEvent ) ;

   // clear information in structure (kind of a "we're done flag")
   pFrame1->CommProc.m_CommInfo[3].dwThreadID = 0 ;
   pFrame1->CommProc.m_CommInfo[3].hCommWatchThread = NULL ;
   return( TRUE ) ;

} // end of CommWatchScanner1()

DWORD FAR PASCAL CommWatch4( LPSTR lpData )
{
	DWORD       dwEvtMask ;	
	OVERLAPPED os;
#define MAXBLOCK 4096
	BYTE abIn[MAXBLOCK + 1];
	int nLength;
	//struct tagCommInfo * Comm = (struct tagCommInfo *) lpData;

	memset( &os, 0, sizeof( OVERLAPPED ) ) ;

	// create I/O event used for overlapped read

	os.hEvent = CreateEvent( NULL,    // no security
                            TRUE,    // explicit reset req
                            FALSE,   // initial event reset
                            NULL ) ; // no name
	if (os.hEvent == NULL)
	{
		MessageBox(NULL, "ERROR", "Event Set", MB_OK);
        return ( FALSE ) ;
	}

	if (!SetCommMask(pFrame1->CommProc.m_CommInfo[4].hDev, EV_RXCHAR | EV_TXEMPTY)) 
	{
		MessageBox(NULL, "ERROR", "SetCommMask Error", MB_OK);
		return ( FALSE ) ;
	}

    while (pFrame1->CommProc.m_CommInfo[4].bConnected)
    {
		dwEvtMask = 0 ;

		WaitCommEvent(pFrame1->CommProc.m_CommInfo[4].hDev, &dwEvtMask, NULL );

		if ((dwEvtMask & EV_RXCHAR) == EV_RXCHAR)
		{
			do {
				memset(abIn, 0, MAXBLOCK);
				nLength = pFrame1->CommProc.ReadCommBlock((LPSTR)abIn, MAXBLOCK,4);
				if (nLength != 0) {
//					if (Win.p.wndWork != NULL) Win.p.wndWork->SendMessage(WM_USER + 1, nLength, (LONG)&abIn);
					pFrame1->CommProc.PushToQue((LPSTR)abIn, nLength,4);
				}
			} while (nLength > 0);
		   
		}
    }

   // get rid of event handle
    CloseHandle( os.hEvent ) ;

   // clear information in structure (kind of a "we're done flag")
   pFrame1->CommProc.m_CommInfo[4].dwThreadID = 0 ;
   pFrame1->CommProc.m_CommInfo[4].hCommWatchThread = NULL ;
   return( TRUE ) ;

} // end of CommWatchScanner1()

int CCommProc::ReadCommBlock(LPSTR lpszBlock, int nMaxLength,int port)
{
	DWORD dwErrorFlags;
	DWORD dwLength;
	COMSTAT ComStat;
	CString szError;
	DWORD dwError = 0;

	ClearCommError(m_CommInfo[port].hDev, &dwErrorFlags, &ComStat);
	dwLength = min((unsigned)nMaxLength, ComStat.cbInQue);

	if (dwLength > 0) 
	{
		int ret = ReadFile(m_CommInfo[port].hDev, lpszBlock, dwLength, &dwLength, &m_CommInfo[port].osRead);
		if (!ret) 
		{
			if (GetLastError() == ERROR_IO_PENDING)
			{
				while(!GetOverlappedResult(m_CommInfo[port].hDev, &m_CommInfo[port].osRead, &dwLength, TRUE))
				{
					dwError = GetLastError();
					if(dwError == ERROR_IO_INCOMPLETE) 
						continue;
					else
					{
						szError.Format("<CE-%u>", dwError);
						//MessageBox( NULL, szError, "TTY Error!", 
							//MB_ICONEXCLAMATION | MB_OK ) ;
						ClearCommError(m_CommInfo[port].hDev, &dwErrorFlags, &ComStat);
						if (dwErrorFlags > 0) 
						{
							szError.Format("<CE-%u>", dwError);
							//MessageBox( NULL, szError, "TTY Error!", 
							//	MB_ICONEXCLAMATION | MB_OK ) ;
						}
						break;
					}
				}
			}
			else
			{
				dwLength = 0;
				ClearCommError(m_CommInfo[port].hDev, &dwErrorFlags, &ComStat);
				if (dwErrorFlags > 0) {
					szError.Format("<CE-%u>", dwError);
					//MessageBox( NULL, szError, "TTY Error!", MB_ICONEXCLAMATION | MB_OK ) ;
				}
			}
		}
	}

	return dwLength;
}


BOOL CCommProc::WritecommBlock(LPCSTR lpByte, DWORD dwBytesToWrite,int port)
{
	BOOL fWriteStat;
	DWORD dwBytesWritten;
	DWORD dwErrorFlags;
	COMSTAT ComStat;
	CString szError;
	DWORD dwError;

	//if (m_CommInfo[port].bConnected == FALSE) return FALSE;
    //pFrame1->FrameDlg.AddMessage(lpByte);
	fWriteStat = WriteFile(m_CommInfo[port].hDev, lpByte, dwBytesToWrite, &dwBytesWritten, &m_CommInfo[port].osWrite);
	if (!fWriteStat) {
		TRACE("CommIO.cpp GetLastError() = %ld\n", GetLastError());
		if (GetLastError() == ERROR_IO_PENDING) {
			while(!GetOverlappedResult(m_CommInfo[port].hDev, &m_CommInfo[port].osWrite, &dwBytesWritten, TRUE)) {
				dwError = GetLastError();
				if(dwError == ERROR_IO_INCOMPLETE) continue;
				else
				{
					szError.Format("<CE-%u>", dwError);
					//MessageBox( NULL, szError, "TTY Error!", MB_ICONEXCLAMATION | MB_OK ) ;
					ClearCommError(m_CommInfo[port].hDev, &dwErrorFlags, &ComStat);
					if (dwErrorFlags > 0) {
						szError.Format("<CE-%u>", dwError);
						//MessageBox( NULL, szError, "TTY Error!", 
						//	MB_ICONEXCLAMATION | MB_OK ) ;
					}
					break;
				}
			}
		}
		else
		{
			szError.Format("<Port-%d>", m_CommInfo[port].PortNumber);
			//MessageBox( NULL, szError, "TTY Error!", MB_ICONEXCLAMATION | MB_OK ) ;
			ClearCommError(m_CommInfo[port].hDev, &dwErrorFlags, &ComStat);
			return FALSE;
		}
	}
	return TRUE;
}

BOOL CCommProc::OpenComm(BOOL bThread,int port)	// 불특정 포트 열기
{

	CString str;
	if (bThread) {				// 쓰레드가 생상되어야 한다면
		m_CommInfo[port].osRead.Offset = 0;
		m_CommInfo[port].osRead.OffsetHigh = 0;
		m_CommInfo[port].osRead.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
		if (m_CommInfo[port].osRead.hEvent == NULL) return FALSE;

		m_CommInfo[port].osWrite.Offset = 0;
		m_CommInfo[port].osWrite.OffsetHigh = 0;
		m_CommInfo[port].osWrite.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
		if (m_CommInfo[port].osWrite.hEvent == NULL) {
			CloseHandle(m_CommInfo[port].osRead.hEvent);
			return FALSE;
		}	
	}
	else
	{
		m_CommInfo[port].osRead.Offset = 0;
		m_CommInfo[port].osRead.OffsetHigh = 0;
		m_CommInfo[port].osRead.hEvent = NULL;
		m_CommInfo[port].osWrite.Offset = 0;
		m_CommInfo[port].osWrite.OffsetHigh = 0;
		m_CommInfo[port].osWrite.hEvent = NULL;
	}
	
	str.Format("COM%d", m_CommInfo[port].PortNumber);
	//str.Format("COM%d", 1);

	m_CommInfo[port].hDev = CreateFile(str, GENERIC_READ | GENERIC_WRITE, 0, NULL, 
		OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, NULL);

	if (m_CommInfo[port].hDev == INVALID_HANDLE_VALUE) {
		m_CommInfo[port].bConnected = FALSE;
		return FALSE;
	}


	// DCB설정
	m_CommInfo[port].dcb.DCBlength = sizeof(DCB);	
	SetCommMask(m_CommInfo[port].hDev, EV_RXCHAR);
	SetupComm(m_CommInfo[port].hDev, 1024 * 4, 1024 * 4);			// 입력, 출력 버퍼 크기 설정
	PurgeComm(m_CommInfo[port].hDev, PURGE_TXABORT | PURGE_RXABORT |	// 입력, 출력 버퍼 클리어
					PURGE_TXCLEAR | PURGE_RXCLEAR);
    m_CommInfo[port].CommTimeOuts.ReadIntervalTimeout = 0xFFFFFFFF;
	m_CommInfo[port].CommTimeOuts.ReadTotalTimeoutMultiplier = 0;
	m_CommInfo[port].CommTimeOuts.ReadTotalTimeoutConstant = 1000;
	m_CommInfo[port].CommTimeOuts.WriteTotalTimeoutMultiplier = 0;
	m_CommInfo[port].CommTimeOuts.WriteTotalTimeoutConstant = 1000;
	SetCommTimeouts(m_CommInfo[port].hDev, &m_CommInfo[port].CommTimeOuts);

/*
	m_CommInfo[port].dcb.fOutxCtsFlow = TRUE;	// CTS흐름 제어함
	m_CommInfo[port].dcb.fOutxDsrFlow = TRUE;	// DSR흐름 제어함
	m_CommInfo[port].dcb.fDtrControl = DTR_CONTROL_HANDSHAKE;
	m_CommInfo[port].dcb.fRtsControl = RTS_CONTROL_HANDSHAKE;
*/

	m_CommInfo[port].dcb.fBinary = TRUE;		// 항상 TRUE여야 함
	m_CommInfo[port].dcb.fParity = TRUE;		// 패리티 검사함

    m_CommInfo[port].dcb.fInX = m_CommInfo[port].dcb.fOutX = FALSE;
    m_CommInfo[port].dcb.XonChar = ASCII_XON ;
    m_CommInfo[port].dcb.XoffChar = ASCII_XOFF ;
    m_CommInfo[port].dcb.XonLim = 100 ;
    m_CommInfo[port].dcb.XoffLim = 100 ;

	
	BOOL ret = SetCommState(m_CommInfo[port].hDev, &m_CommInfo[port].dcb);	// 상기와 같이 포트 상태를 설정함
	m_CommInfo[port].bConnected = ret;
	if (ret == 0) {
		TRACE("%ld", GetLastError());
	}
	return	ret;
}


BOOL CCommProc::CloseComm( BOOL bThread,int port)	// 불특정 포트 닫기 
{
//	ASSERT(m_CommInfo[port] != NULL);

	// set connected flag to FALSE, 쓰레드의 무한 루프 해제 
	if (m_CommInfo[port].bConnected == FALSE) return FALSE;
	m_CommInfo[port].bConnected = FALSE;

	if (bThread) {
		// disable event notification and wait for thread
		// to halt
		// 쓰레드를 끝내기 위해 이벤트를 보기 대기를 중지
		SetCommMask(m_CommInfo[port].hDev, 0 );

		// 쓰레드가 중지될때까지 대기
		DWORD Time = GetTickCount();
		while(m_CommInfo[port].hCommWatchThread != 0) {
			if (GetTickCount() - Time > 500) {
				CString str;
				//str.Format("%d포트 해제 실패", m_CommInfo[port].PortNumber);
				//AfxMessageBox(str);
				ASSERT(0);
				break;
			}	
		};
	}

	// drop DTR
	EscapeCommFunction(m_CommInfo[port].hDev, CLRDTR) ;

	// purge any outstanding reads/writes and close device handle
	PurgeComm(m_CommInfo[port].hDev, PURGE_TXABORT | PURGE_RXABORT | PURGE_TXCLEAR | PURGE_RXCLEAR ) ;
	CloseHandle(m_CommInfo[port].hDev) ;
	m_CommInfo[port].hDev = NULL;

	if (bThread) {
		ASSERT(m_CommInfo[port].osRead.hEvent != NULL);
		CloseHandle(m_CommInfo[port].osRead.hEvent);
		ASSERT(m_CommInfo[port].osWrite.hEvent != NULL);
		CloseHandle(m_CommInfo[port].osWrite.hEvent);
	}
	return ( TRUE ) ;
}

void CCommProc::PushToQue( LPSTR str, int count,int port)
{
	ASSERT(count > 0);
//	ASSERT(Label != NULL);
	m_CommInfo[port].InBufferCount += count;
	while(count -- > 0) {
		m_CommInfo[port].BufferQue[m_CommInfo[port].BufferW] = *str;
		str ++;
		//pFrame1->CommTest.m_StrCommData+=*str;
		//pFrame1->FrameDlg.AddMessage(str);
          
		if (m_CommInfo[port].BufferW < MAXCOUNT)
		{
			//memset(m_CommInfo[port].BufferQue,0,sizeof(m_CommInfo[port].BufferQue));
			//m_CommInfo[port].BufferW = 0;        
		//DataRecBuf[m_CommInfo[port].BufferW]=m_CommInfo[port].BufferQue[m_CommInfo[port].BufferW];
		m_CommInfo[port].BufferW ++;
		}

		else if(m_CommInfo[port].BufferW>MAXCOUNT-1)
		{
			TRACE("Recieve buffer is over 1000.");
			m_CommInfo[port].BufferW =0;
			m_CommInfo[port].InBufferCount =0;
			memset(m_CommInfo[port].BufferQue,'0',MAXCOUNT);
		}



	}
}

void CCommProc::SetCommConfig1()
{

	CWinApp * pApp = AfxGetApp();
    int port=1;
	m_CommInfo[port].PortNumber = 1;
	m_CommInfo[port].dcb.BaudRate =9600;
	m_CommInfo[port].dcb.StopBits =0;
	m_CommInfo[port].dcb.fOutxDsrFlow = FALSE;
	m_CommInfo[port].dcb.fDtrControl =  DTR_CONTROL_DISABLE;
	m_CommInfo[port].dcb.Parity =  NOPARITY;
	m_CommInfo[port].dcb.fInX =  TRUE;
	m_CommInfo[port].dcb.fOutX =  TRUE;
 
	m_CommInfo[port].dcb.fRtsControl =RTS_CONTROL_DISABLE;
	m_CommInfo[port].dcb.fOutxCtsFlow = FALSE;
	m_CommInfo[port].dcb.ByteSize = 8;
}
void CCommProc::SetCommConfig3()
{
    int port=3;
	CWinApp * pApp = AfxGetApp();
    
	m_CommInfo[port].PortNumber = port;
	m_CommInfo[port].dcb.BaudRate =9600;
	m_CommInfo[port].dcb.StopBits =0;
	m_CommInfo[port].dcb.fOutxDsrFlow = FALSE;
	m_CommInfo[port].dcb.fDtrControl =  DTR_CONTROL_ENABLE;
	m_CommInfo[port].dcb.Parity =  NOPARITY;
	m_CommInfo[port].dcb.fInX =  TRUE;
	m_CommInfo[port].dcb.fOutX =  TRUE;
 
	m_CommInfo[port].dcb.fRtsControl =RTS_CONTROL_ENABLE;
	m_CommInfo[port].dcb.fOutxCtsFlow = FALSE;
	m_CommInfo[port].dcb.ByteSize = 8;
}
void CCommProc::SetCommConfig4()
{

	CWinApp * pApp = AfxGetApp();
    int port=4;
	m_CommInfo[port].PortNumber = port;
	m_CommInfo[port].dcb.BaudRate =9600;
	m_CommInfo[port].dcb.StopBits =0;
	m_CommInfo[port].dcb.fOutxDsrFlow = FALSE;
	m_CommInfo[port].dcb.fDtrControl =  DTR_CONTROL_ENABLE;
	m_CommInfo[port].dcb.Parity =  NOPARITY;
	m_CommInfo[port].dcb.fInX =  TRUE;
	m_CommInfo[port].dcb.fOutX =  TRUE;
 
	m_CommInfo[port].dcb.fRtsControl =RTS_CONTROL_ENABLE;
	m_CommInfo[port].dcb.fOutxCtsFlow = FALSE;
	m_CommInfo[port].dcb.ByteSize = 8;
}

void CCommProc::ConnectComm(int port) 
{
	// TODO: Add your command handler code here
	//for()
	if (!m_CommInfo[port].bConnected) {
		if (OpenComm(TRUE,port)) {
			if(port==1)
			{
			
			m_CommInfo[port].hCommWatchThread = ::CreateThread( (LPSECURITY_ATTRIBUTES) NULL,
						10000,
						(LPTHREAD_START_ROUTINE) CommWatch1,
						//CommWatch,
						&m_CommInfo[port], 
						0,
						&m_CommInfo[port].dwThreadID);
			}

			else if(port==3)
			{           m_CommInfo[port].hCommWatchThread = ::CreateThread( (LPSECURITY_ATTRIBUTES) NULL,
						10000,
						(LPTHREAD_START_ROUTINE) CommWatch3,
						//CommWatch,
						&m_CommInfo[port], 
						0,
						&m_CommInfo[port].dwThreadID);
			}

			else if(port==4)
			{
				        m_CommInfo[port].hCommWatchThread = ::CreateThread( (LPSECURITY_ATTRIBUTES) NULL,
						10000,
						(LPTHREAD_START_ROUTINE) CommWatch4,
						//CommWatch,
						&m_CommInfo[port], 
						0,
						&m_CommInfo[port].dwThreadID);
			}

			if (m_CommInfo[port].hCommWatchThread == NULL) {
				//AfxMessageBox("수신 감시 기능 설정 불가");
			}
			else
			{
				EscapeCommFunction(m_CommInfo[port].hDev, SETDTR);
				//AfxMessageBox("Open Port Success");
			}
		}
		else
		{
			AfxMessageBox("Can not open comm port");
		}
	}
	else
	{
		AfxMessageBox("Port Open Fail");
		CloseComm(TRUE,port);
	}
}

void CCommProc::Init()
{

   memset(m_CommInfo,0,sizeof(m_CommInfo));
   SetCommConfig1();
   //SetCommConfig3();
   //SetCommConfig4();
   ConnectComm(1);
   //ConnectComm(3);
   //ConnectComm(4);

}
