// nComm.cpp: implementation of the CnComm class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "nComm.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

#define WM_NCOMM_CLOSE    0x0380
#define WM_NCOMM_RECEIVE  0x0381
#define WM_NCOMM_DISCONNECT_DEVICE 0x0382

#define MAX_BUF_SIZE   8192


class CnCommWorkGroup
{
public:
	CnCommWorkGroup()
		{ m_hWnd = NULL; m_bOwnerClassDestroy = FALSE; }
	~CnCommWorkGroup()
		{ DestroyCommWindow(); }

	BOOL	m_bOwnerClassDestroy;

private:
	HWND m_hWnd;
	static const TCHAR c_szWindowName[];

public:
	static BOOL RegisterClassWnd( HINSTANCE hInstance )
	{
   		WNDCLASS wc;
		wc.lpszClassName = CnCommWorkGroup::c_szWindowName;
		ASSERT( hInstance );
		wc.hInstance = hInstance;
		wc.lpfnWndProc = CnCommWorkGroup::NCOMMWGProc;
		wc.hCursor = NULL;
		wc.hIcon = NULL;
		wc.lpszMenuName = NULL;
		wc.hbrBackground = NULL;
		wc.style = CS_GLOBALCLASS;
		wc.cbClsExtra = 0;
		wc.cbWndExtra = 0;

		WNDCLASS wndcls;
		if ( ::GetClassInfo(wc.hInstance, wc.lpszClassName, &wndcls) )
		{
			if ( wndcls.style != wc.style )
			{
				ASSERT(FALSE);	// a other class exists that has same class name
				return FALSE;
			}
		}
		else return ::RegisterClass(&wc);

		return TRUE;
	}
	BOOL CreateCommWindow()
	{
		if ( m_hWnd ) return TRUE;
		m_hWnd = ::CreateWindowEx(0, CnCommWorkGroup::c_szWindowName,
			NULL, WS_OVERLAPPED, 0, 0, 0, 0, NULL, NULL, NULL, NULL);
		if ( m_hWnd == NULL )
		{
			ASSERT(FALSE);
			return FALSE;
		}
		::SetWindowLong(m_hWnd, GWL_USERDATA, (long)this);
		return TRUE;
	}
	BOOL DestroyCommWindow()
	{
		if ( m_hWnd )
		{
			BOOL bRet = ::DestroyWindow(m_hWnd);
			m_hWnd = NULL;
			return bRet;
		}
		return TRUE;
	}
	BOOL PostMessage( CnComm * pComm, UINT uMsg, DWORD dwRet )
	{
		if( m_bOwnerClassDestroy )
			return FALSE;
		if ( m_hWnd == NULL || pComm == NULL ) return FALSE;
		return ::PostMessage(m_hWnd, uMsg, (WPARAM)pComm, dwRet );
	}
private:
	static LRESULT CALLBACK NCOMMWGProc( HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam );
} s_CommWorkGroup;

const TCHAR CnCommWorkGroup::c_szWindowName[] = _T("A_Window_for_The_CnCommWorkGroup");

LRESULT CALLBACK CnCommWorkGroup::NCOMMWGProc( HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam )
{
	CnCommWorkGroup * pWorkGroup;
	CnComm * pComm;

	switch ( iMsg )
	{
	case WM_PAINT:
		::ValidateRect(hwnd, NULL);
		break;

	case WM_NCOMM_CLOSE:
		if ( (pWorkGroup=(CnCommWorkGroup*)::GetWindowLong(hwnd, GWL_USERDATA)) == NULL ||
			(pComm=(CnComm*)wParam) == NULL )
		{
			break;
		}
		if( pWorkGroup->m_bOwnerClassDestroy )
		{
			//NTRACE( "Owner Class Destory!" );
			break;
		}
		pComm->OnCommClose(lParam);
		break;

	case WM_NCOMM_RECEIVE:
		if ( (pWorkGroup=(CnCommWorkGroup*)::GetWindowLong(hwnd, GWL_USERDATA)) == NULL ||
			(pComm=(CnComm*)wParam) == NULL )
		{
			break;
		}
		if( pWorkGroup->m_bOwnerClassDestroy )
		{
			//NTRACE( "Owner Class Destory!" );
			break;
		}
		pComm->OnCommReceive((CReceivePacket*)lParam);
		break;

	case WM_NCOMM_DISCONNECT_DEVICE:
		if ( (pWorkGroup=(CnCommWorkGroup*)::GetWindowLong(hwnd, GWL_USERDATA)) == NULL ||
			(pComm=(CnComm*)wParam) == NULL )
		{
			break;
		}
		if( pWorkGroup->m_bOwnerClassDestroy )
		{
			//NTRACE( "Owner Class Destory!" );
			break;
		}
		pComm->OnCommDisconnectDevice(lParam);
		break;

	default:
		break;
	}

	return ::DefWindowProc(hwnd, iMsg, wParam, lParam);
}


BOOL WINAPI AfxCommInit( HINSTANCE hInstance )
{
	// register a socket window class
	if ( hInstance == NULL )
	{
		hInstance = ::GetModuleHandle(NULL);
	}
	CnCommWorkGroup::RegisterClassWnd(hInstance);

	return TRUE;
}

//////////////////////////////////////////////////////////////////////
// CnComm
//////////////////////////////////////////////////////////////////////

CnComm::CnComm()
{
	m_chHeader = COM_STX;
	m_chTail = COM_ETX;

	m_pReceiveBuf = NULL;
	m_nFilledSize = 0;
	m_bFoundHeader = FALSE;
	m_nPacketSize = 0;
	m_nSTXPos = 0;

	m_bCreate = FALSE;
	m_bConnected = FALSE;

	m_cPort = 1;
	m_dwBaudRate = CBR_9600;
	m_cByteSize = 8;
	m_cParity = NOPARITY;
	m_cStopBits = ONESTOPBIT;
	m_hComm = INVALID_HANDLE_VALUE;

	m_hWatchEvent = NULL;
	m_hWatchThread = NULL;
#ifndef _WIN32_WCE
	m_osRead.hEvent = NULL;
	m_osWrite.hEvent = NULL;
#endif
	m_dwThreadID = 0;
}

CnComm::~CnComm()
{
	s_CommWorkGroup.m_bOwnerClassDestroy = TRUE;
	Destroy();
}

BOOL CnComm::Setup()
{
	BOOL	bRetVal;
	BOOL	bSet;
	DCB		dcb;
	
	if( m_hComm == INVALID_HANDLE_VALUE )
		return FALSE;
	
	dcb.DCBlength = sizeof( DCB );
	
	::GetCommState( m_hComm, &dcb );
	
	dcb.BaudRate = m_dwBaudRate;
	dcb.ByteSize = m_cByteSize;
	dcb.Parity = m_cParity;
	dcb.StopBits = m_cStopBits;
	
	// setup hardware flow control
	
	bSet = (BOOL)( (m_cFlowCtrl & FC_DTRDSR) != 0 );
	dcb.fOutxDsrFlow = bSet;
	if( bSet )
		dcb.fDtrControl = DTR_CONTROL_HANDSHAKE;
	else
		dcb.fDtrControl = DTR_CONTROL_ENABLE;
	
	bSet = (BOOL)( (m_cFlowCtrl & FC_RTSCTS) != 0 );
	dcb.fOutxCtsFlow = bSet;
	if( bSet )
		dcb.fRtsControl = RTS_CONTROL_HANDSHAKE;
	else
		dcb.fRtsControl = RTS_CONTROL_ENABLE;
	
	// setup software flow control
	bSet = (BOOL)( (m_cFlowCtrl & FC_XONXOFF) != 0 );
	
	dcb.fInX = dcb.fOutX = bSet;
	dcb.XonChar = 0x00;
	dcb.XoffChar = 0x00;
	dcb.XonLim = 100;
	dcb.XoffLim = 100;
	
	// other various settings
	dcb.fBinary = TRUE;
	dcb.fParity = FALSE;
	
	bRetVal = ::SetCommState( m_hComm, &dcb ) ;
	
	return ( bRetVal ) ;
}

BOOL CnComm::CreateInternal()
{
	// initialize TTY info structure
	
	m_hComm = INVALID_HANDLE_VALUE;
	m_bConnected = FALSE;
	
	m_cFlowCtrl = FC_NONE;

#ifndef _WIN32_WCE
	m_osWrite.Offset = 0;
	m_osWrite.OffsetHigh = 0;
	m_osRead.Offset = 0;
	m_osRead.OffsetHigh = 0;
	
	// create I/O event used for overlapped reads / writes
	m_osRead.hEvent = ::CreateEvent( NULL, TRUE, FALSE, NULL );

	if( m_osRead.hEvent == NULL )
	{
		return FALSE;
	}

	m_osWrite.hEvent = ::CreateEvent( NULL, TRUE, FALSE, NULL );

	if( m_osWrite.hEvent == NULL )
	{
		::CloseHandle( m_osRead.hEvent );
		return FALSE;
	}
#endif

	m_bCreate = TRUE;
	return TRUE;
}

BOOL CnComm::Create( long lPort, DWORD dwBaudRate /*= CBR_4800*/, BYTE byByteSize /*= 8*/, BYTE byStopBits /*= ONESTOPBIT*/, BYTE byParity /*= NOPARITY*/ )
{
	Destroy();

	m_cPort = (BYTE)lPort;
	m_cParity = byParity;
	m_cStopBits = byStopBits;
	m_dwBaudRate = dwBaudRate;
	m_cByteSize = byByteSize;
	BOOL dwRet = CreateInternal();
	if ( dwRet == FALSE )
	{
		return dwRet;
	}

	ASSERT( m_pReceiveBuf == NULL );

	m_pReceiveBuf = new BYTE[ MAX_BUF_SIZE ];

	if ( !s_CommWorkGroup.CreateCommWindow() )
	{
		return FALSE;
	}

	return dwRet;
}

BOOL CnComm::WriteCommBlock( BYTE* pData, DWORD dwBytesToWrite )
{
	BOOL        bWriteStat;
	DWORD       dwBytesWritten;
	DWORD       dwBytesSent = 0;
	LPOVERLAPPED pOverlap = NULL;

	if( !IsConnected() )
		return FALSE;

#ifndef _WIN32_WCE
	pOverlap = &m_osWrite;
#endif

	CheckModemStatus();	

	CString str = LPCTSTR(pData);
	
	dwBytesToWrite  = str.GetLength();
	bWriteStat = ::WriteFile( m_hComm, pData, dwBytesToWrite, &dwBytesWritten, pOverlap );
	
#ifndef _WIN32_WCE
	DWORD       dwErrorFlags;
	COMSTAT     ComStat;
	DWORD   	dwError;
	TCHAR       szError[128];
	
	if( !bWriteStat )
	{
		if( ::GetLastError() == ERROR_IO_PENDING )
		{
			while( !::GetOverlappedResult( m_hComm,	&m_osWrite, &dwBytesWritten, TRUE ) )
			{
				dwError = ::GetLastError();
				if( dwError == ERROR_IO_INCOMPLETE )
				{
					// normal result if not finished
					dwBytesSent += dwBytesWritten;
					continue;
				}
				else
				{
					CheckModemStatus();
					// an error occurred, try to recover
					wsprintf( szError, TEXT("<CE-%u>"), dwError );
					TRACE( TEXT("%s\r\n"), szError );

					::ClearCommError( m_hComm, &dwErrorFlags, &ComStat );
					if( dwErrorFlags > 0 )
					{
						wsprintf( szError, TEXT("<CE-%u>"), dwErrorFlags ) ;
						TRACE( TEXT("%s\r\n"), szError );
					}
					break;
				}
			}
			
			dwBytesSent += dwBytesWritten;
			
			if( dwBytesSent != dwBytesToWrite )
				wsprintf(szError, TEXT("Probable Write Timeout: Total of %ld bytes sent"), dwBytesSent);
			else
				wsprintf(szError, TEXT("%ld bytes written"), dwBytesSent);
			
			TRACE( TEXT("%s\r\n"), szError );
		}
		else
		{
			CheckModemStatus();
			// some other error occurred
			::ClearCommError( m_hComm, &dwErrorFlags, &ComStat );
			if( dwErrorFlags > 0)
			{
				wsprintf( szError, TEXT("<CE-%u>"), dwErrorFlags );
				TRACE( TEXT("%s\r\n"), szError );
			}
			return FALSE;
		}
	}

#endif

	CheckModemStatus();

	return bWriteStat;
}

int CnComm::ReadCommBlock( BYTE* pBlock, int nMaxLength )
{
	BOOL       bReadStat;
	COMSTAT    ComStat;
	DWORD      dwErrorFlags;
	DWORD      dwLength;
	LPOVERLAPPED lpOverlap = NULL;

#ifndef _WIN32_WCE
	lpOverlap = &m_osRead;
#endif
	
	// only try to read number of bytes in queue
	::ClearCommError( m_hComm, &dwErrorFlags, &ComStat );
	dwLength = min( (DWORD) nMaxLength, ComStat.cbInQue ) ;
	
	if( dwLength > 0 )
	{
		bReadStat = ::ReadFile( m_hComm, pBlock, dwLength, &dwLength, lpOverlap );

#ifndef _WIN32_WCE
		DWORD      dwError;
		TCHAR      szError[ 10 ];
		
		if( !bReadStat )
		{
			if( ::GetLastError() == ERROR_IO_PENDING )
			{
				TRACE( TEXT("IO Pending\r\n") );
				// We have to wait for read to complete.
				// This function will timeout according to the
				// CommTimeOuts.ReadTotalTimeoutConstant variable
				// Every time it times out, check for port errors
				while( !GetOverlappedResult( m_hComm, &m_osRead, &dwLength, TRUE ) )
				{
					dwError = ::GetLastError();
					if( dwError == ERROR_IO_INCOMPLETE )
						// normal result if not finished
						continue;
					else
					{
						// an error occurred, try to recover
						wsprintf( szError, TEXT("<CE-%u>"), dwError );
						TRACE( TEXT("%s\r\n"), szError );
						::ClearCommError( m_hComm, &dwErrorFlags, &ComStat );
						if( dwErrorFlags > 0 )
						{
							wsprintf( szError, TEXT("<CE-%u>"), dwErrorFlags ) ;
							TRACE( TEXT("%s\r\n"), szError );
						}
						break;
					}
				}
			}
			else
			{
				// some other error occurred
				dwLength = 0 ;
				::ClearCommError( m_hComm, &dwErrorFlags, &ComStat );
				if( dwErrorFlags > 0 )
				{
					wsprintf( szError, TEXT("<CE-%u>"), dwErrorFlags ) ;
					TRACE( TEXT("%s\r\n"), szError );
				}
			}
		}
#endif
	}
	
	return dwLength;
}

void CnComm::CheckModemStatus()
{
	DWORD dwEvtMask;
	// Retrieve modem control-register values.
	::GetCommModemStatus( m_hComm, &dwEvtMask );

	#ifdef _DEBUG
		CString strEvt;
		if( (dwEvtMask & MS_DSR_ON) != 0 )
			strEvt += TEXT("DSR ");
		if( (dwEvtMask & MS_RLSD_ON) != 0 )
			strEvt += TEXT("RLSD ");
		if( (dwEvtMask & MS_CTS_ON) != 0 )
			strEvt += TEXT("CTS ");
		if( (dwEvtMask & MS_RING_ON) != 0 )
		{
			strEvt += TEXT("RING ");
//			ASSERT( FALSE );
		}

		strEvt += TEXT("\r\n");
		TRACE( strEvt );
	#endif

	if( (dwEvtMask & (MS_RLSD_ON|MS_RING_ON)) != 0 )//(dwEvtMask & (MS_DSR_ON|MS_RLSD_ON)) == 0 && (dwEvtMask & MS_CTS_ON) != 0 )
	{
		// Disconnect Device
		DWORD dwRet = 0x00;
		s_CommWorkGroup.PostMessage( this, WM_NCOMM_DISCONNECT_DEVICE, dwRet );
	}
}

DWORD CnComm::CommWatchProc( LPVOID lpData )
{
	DWORD		dwEvtMask;
	int			nLength;
	BYTE		pcIn[ MAXBLOCK + 1];
	CnComm*		pComm = (CnComm*) lpData;

	DWORD		dwSetEvtmask;

#ifndef _WIN32_WCE
	OVERLAPPED	os;	
	memset( &os, 0, sizeof( OVERLAPPED ) );
	
	// create I/O event used for overlapped read
	os.hEvent = ::CreateEvent( NULL, TRUE, FALSE, NULL );
	if (os.hEvent == NULL)
	{
		TRACE( TEXT("Failed to create event for thread!\r\n") );
		return FALSE;
	}

	dwSetEvtmask = EV_RXCHAR;
#else
	dwSetEvtmask = EV_RXCHAR | EV_CTS | EV_DSR | EV_RLSD | EV_RING;
#endif
	
	if( !::SetCommMask( pComm->m_hComm, dwSetEvtmask ) )
		return FALSE;
	
	while( pComm->IsConnected() )
	{
		dwEvtMask = 0;

		pComm->CheckModemStatus();
		
		::WaitCommEvent( pComm->m_hComm, &dwEvtMask, NULL );

#ifdef _WIN32_WCE
		::SetCommMask( pComm->m_hComm, EV_RXCHAR | EV_CTS | EV_DSR | EV_RING);
#endif
		
		if( (dwEvtMask & EV_RXCHAR) == EV_RXCHAR )
		{
			do
			{
				if( nLength = pComm->ReadCommBlock( pcIn, MAXBLOCK ) )
				{
					pComm->OnReceive( pcIn, nLength ) ;
				}
			}
			while ( nLength > 0 ) ;
		}
	}
	
#ifndef _WIN32_WCE
	// get rid of event handle
	::CloseHandle( os.hEvent ) ;
#endif
	
	// clear information in structure (kind of a "we're done flag")
	pComm->m_dwThreadID = 0;
	pComm->m_hWatchThread = NULL;

	// notify close
	DWORD dwRet = 0x00;
	s_CommWorkGroup.PostMessage( pComm, WM_NCOMM_CLOSE, dwRet );
	
	return TRUE;
}

BOOL CnComm::Open()
{
	if( IsOpen() )
		Close();
	
	TCHAR szComFile[16];

	if( m_cPort < 10 )	_stprintf( szComFile, _T("COM%d:"), m_cPort );
	else				_stprintf( szComFile, _T("\\\\.\\COM%d"), m_cPort );
	
	DWORD dwFlag = 0;

#ifndef _WIN32_WCE
	dwFlag = FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED;
#endif
	
	if( ( m_hComm  =
		::CreateFile( szComFile, GENERIC_READ | GENERIC_WRITE,
		0,                    // exclusive access
		NULL,                 // no security attrs
		OPEN_EXISTING,
		dwFlag,
		NULL ) ) == INVALID_HANDLE_VALUE )
	{
		TRACE( "%d\r\n", GetLastError() );
		return FALSE;
	}
	else
	{
		// get any early notifications
		::SetCommMask( m_hComm, EV_RXCHAR );
		
		// setup device buffers
		::SetupComm( m_hComm, 4096, 4096 );
		
		// purge any information in the buffer
		::PurgeComm( m_hComm, PURGE_TXABORT | PURGE_RXABORT | PURGE_TXCLEAR | PURGE_RXCLEAR );
		
		COMMTIMEOUTS  CommTimeOuts;
		// set up for overlapped I/O
		CommTimeOuts.ReadIntervalTimeout = 0xFFFFFFFF;
		CommTimeOuts.ReadTotalTimeoutMultiplier = 0;
		CommTimeOuts.ReadTotalTimeoutConstant = 0;
		// CBR_9600 is approximately 1byte/ms. For our purposes, allow
		// double the expected time per character for a fudge factor.
		CommTimeOuts.WriteTotalTimeoutMultiplier = 2*CBR_9600/m_dwBaudRate;
		CommTimeOuts.WriteTotalTimeoutConstant = 0;
		::SetCommTimeouts( m_hComm, &CommTimeOuts );
	}
	
	HANDLE	hCommWatchThread = NULL;
	DWORD	dwThreadID;
	
	if( Setup() )
	{
		m_bConnected = TRUE;
		
		// Create a secondary thread
		// to watch for an event.
		if( NULL == (hCommWatchThread =
				::CreateThread( (LPSECURITY_ATTRIBUTES) NULL,
								0,
								(LPTHREAD_START_ROUTINE)CommWatchProc,
								(LPVOID) this,
								0, &dwThreadID ) ) )
		{
			m_bConnected = FALSE;
			::CloseHandle( m_hComm ) ;
			return FALSE;
		}
		else
		{
			m_dwThreadID = dwThreadID;
			m_hWatchThread = hCommWatchThread;
		
			// assert DTR
			::EscapeCommFunction( m_hComm, SETDTR );
		}
	}
	else
	{
		m_bConnected = FALSE;
		::CloseHandle( m_hComm );
	}
	
	return TRUE;
}

BOOL CnComm::Close()
{

	if( !IsConnected() )
		return FALSE;

	// set connected flag to FALSE
	m_bConnected = FALSE;

#ifdef _WIN32_WCE
	::TerminateThread( m_hWatchThread, 0 );
#else
	// disable event notification and wait for thread
	// to halt
	::SetCommMask( m_hComm, 0 );
	
	// block until thread has been halted
	if( ::WaitForSingleObject( m_hWatchThread, 2000 ) != WAIT_OBJECT_0 )
	{
		TerminateThread( m_hWatchThread, 0 );
	}
	//while( m_hWatchThread != NULL ) ;
	
	// drop DTR
	::EscapeCommFunction( m_hComm, CLRDTR );
	
	// purge any outstanding reads/writes and close device handle
	::PurgeComm( m_hComm, PURGE_TXABORT | PURGE_RXABORT | PURGE_TXCLEAR | PURGE_RXCLEAR );
#endif
	::CloseHandle( m_hComm );

	m_hComm = INVALID_HANDLE_VALUE;
	
	return TRUE;
}

BOOL CnComm::Destroy()
{
	if( !IsCreate() )
		return FALSE;

   if( IsOpen() )
	   Close();

#ifndef _WIN32_WCE
   // clean up event objects
   CloseHandle( m_osRead.hEvent );
   CloseHandle( m_osWrite.hEvent );
#endif

   if( m_pReceiveBuf != NULL )
   {
	   delete[] m_pReceiveBuf;
	   m_pReceiveBuf = NULL;
   }

	m_nFilledSize = 0;
	m_bFoundHeader = FALSE;
	m_nPacketSize = 0;

   m_bCreate = FALSE;

   return TRUE;
}

void CnComm::ReceivePacket()
{
	CReceivePacket* pPacket = new CReceivePacket;
	char cCMD = m_cPort;
	unsigned short nLength = m_nPacketSize + 1;
	BYTE* pcData = NULL;
	if( nLength > 3 )
	{
		pcData = m_pReceiveBuf;
	}
	pPacket->AssignData( nLength, cCMD, pcData, m_nPacketSize );

	if( m_nFilledSize-m_nSTXPos > m_nPacketSize )
	{
		BYTE* pTemp = new BYTE[ MAX_BUF_SIZE ];
		memcpy( pTemp, m_pReceiveBuf+m_nPacketSize+m_nSTXPos, m_nFilledSize-m_nPacketSize-m_nSTXPos );
		delete[] m_pReceiveBuf;
		m_pReceiveBuf = pTemp;
	}
	m_nFilledSize -= m_nPacketSize;
	m_nSTXPos = 0;

	m_bFoundHeader = FALSE;
	
	s_CommWorkGroup.PostMessage( this, WM_NCOMM_RECEIVE, (DWORD)pPacket );
}

BOOL CnComm::FindSTX()
{
	BOOL bFoundSTX = FALSE;
	if( m_bFoundHeader != TRUE )
	{
		m_nSTXPos = 0;
	}

	for( int i=m_nSTXPos ; i<m_nFilledSize ; i++ )
	{
		if( m_pReceiveBuf[i] == m_chHeader)	//COM_STX )
		{
			m_nSTXPos = i;
			bFoundSTX = TRUE;
			break;
		}
	}

	if( m_nSTXPos != 0 )
	{
		memcpy( m_pReceiveBuf, m_pReceiveBuf+m_nSTXPos, m_nFilledSize-m_nSTXPos );
		m_nFilledSize -= m_nSTXPos;
		m_nSTXPos = 0;
	}

	return bFoundSTX;
}

void CnComm::OnReceive( BYTE* pData, int nSize ) 
{ 
	TRACE( TEXT("Received: %d\r\n"), nSize );

	if( m_nFilledSize + nSize >= MAX_BUF_SIZE )
	{
		// overflow
		m_nFilledSize = 0;
		m_bFoundHeader = FALSE;
		//m_nPacketSize = 4;

		TRACE( TEXT("OnReceive: Overflow\r\n") );
		return;
	}

	memcpy( m_pReceiveBuf+m_nFilledSize, pData, nSize );
	m_nFilledSize += nSize;

	if( m_bFoundHeader )
	{

		LARGE_INTEGER ltCurTime;
		LARGE_INTEGER ltFreq;
		double dElapsedTime;

		QueryPerformanceCounter( &ltCurTime );
		QueryPerformanceFrequency( &ltFreq );
		dElapsedTime = ((double)(ltCurTime.QuadPart - m_ltPacketIdleTime.QuadPart))/((double)ltFreq.QuadPart);

		if( dElapsedTime > 3. )		// 3초 이상 유효패킷이 들어오지 않을 경우 리셋!
		{
			m_nFilledSize = 0;
			m_bFoundHeader = FALSE;
			//m_nPacketSize = 4;

			TRACE( TEXT("Time out!!!\r\n") );
			return;
		}

		// shortage
		if( m_nPacketSize > m_nFilledSize-m_nSTXPos )
			return;

		if( !IsValidPacket() )
		{
			m_nSTXPos++;
			goto goto_FindSTX;
		}

		ReceivePacket();
		return;
	}

goto_FindSTX:
	if( !FindSTX() )
	{
		m_nFilledSize = 0;
		m_nSTXPos = 0;
		m_bFoundHeader = FALSE;
		return;
	}
	else
	{
		QueryPerformanceCounter( &m_ltPacketIdleTime );
	}

	if( m_nFilledSize-m_nSTXPos >= 0 )
	{
		//m_nPacketSize = (((unsigned short)m_pReceiveBuf[m_nSTXPos+2] << 8) | (unsigned short) m_pReceiveBuf[m_nSTXPos+1]);
		//m_nPacketSize = m_nFilledSize;

		m_bFoundHeader = TRUE;

		if( m_nPacketSize > 1024 || m_nPacketSize <= 0 )		// invalid packet size
		{
			m_nSTXPos++;
			goto goto_FindSTX;
		}

		if( m_nPacketSize > m_nFilledSize-m_nSTXPos )
		{
			// shortage
			return;
		}

		if( !IsValidPacket() )
		{
			m_nSTXPos++;
			goto goto_FindSTX;
		}

		ReceivePacket();
	}
}

void CnComm::SetReceivePacketSize( int nPacketSize )
{

	m_nPacketSize = nPacketSize;
}

void CnComm::SetFrameHeaderTail(char chHeader, char chTail)
{
	m_chHeader = chHeader;
	m_chTail = chTail;
}
