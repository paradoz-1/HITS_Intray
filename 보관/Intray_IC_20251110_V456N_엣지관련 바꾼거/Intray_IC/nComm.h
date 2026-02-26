// nComm.h: interface for the CnComm class.
// App::InitInstance() 내에 AfxCommInit(); 추가 할 것

/* 쓸려고 하는 클래스 헤더에 다음 루틴 카피
protected:
	class CCommPort : public CnComm
	{
	public:
		CMarktiDoc* m_pDoc;
		CCommPort() {}
		virtual ~CCommPort() {}
		
		virtual void OnCommClose( DWORD dwRet ) {}
		
		virtual void OnCommReceive( CReceivePacket* pPacket ) 
		{
			m_pDoc->OnCommReceive( pPacket );
		}
		
		virtual void OnCommDisconnectDevice( DWORD dwRet ) {}
	};
public:
	CCommPort m_xxxxxx;
*/
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_NCOMM_H__DE259074_44C5_416B_B140_48127C87B32E__INCLUDED_)
#define AFX_NCOMM_H__DE259074_44C5_416B_B140_48127C87B32E__INCLUDED_

#define COM_STX		0x02
#define COM_ETX		0x03

#define COM_ENQ		0x05
#define COM_EOT		0x04

#define COM_ACK		0x06

/*
//////////////////////////////////////////////////////////////////////////
// VMU <-> PDA Communication Command
#define CMD_CONNECT_REQUEST	0x61		// 연결요청 VMU->PDA
#define CMD_CONNECT_ACK		0x41		// 연결응답 VMU<-PDA

#define CMD_REQ_CAR_INFO	0x64		// 차량정보 요청 VMU->PDA
#define CMD_ACK_CAR_INFO	0x44		// 차량정보 응답 VMU<-PDA

#define CMD_REQ_CAR_NUMBER	0x42		// 차량번호 요청 VMU<-PDA
#define CMD_ACK_CAR_NUMBER	0x62		// 차량번호 응답 VMU->PDA

#define CMD_REQ_SECTOR_NUMBER	0x63	// 섹터번호 요청 VMU->PDA
#define CMD_ACK_SECTOR_NUMBER	0x43	// 섹터번호 응답 VMU<-PDA

#define CMD_REQ_UNIQUE_ID	0x65		// 고유번호 요청 VMU->PDA
#define CMD_ACK_UNIQUE_ID	0x45		// 고유번호 응답 VMU<-PDA

#define CMD_VMU_INFO		0x66		// VMU정보 전송 VMU->PDA
#define CMD_GPS_INFO		0x67		// GPS정보 전송 VMU->PDA

#define CMD_REQ_SEND_SECT	0x69		// 섹터전송		VMU->PDA
#define CMD_ACK_SEND_SECT	0x49		// 섹터저장완료	VMU<-PDA

#define CMD_REQ_COM_CLOSE	0x6A		// Power-Off 요청 VMU->PDA
#define CMD_ACK_COM_CLOSE	0x4A		// Power-Off 응답 VMU<-PDA

#define CMD_CONTROL_DATA_TRANSTER	0x50	// Data전송 제어 명령 VMU<-PDA
#define CMD_CONTROL_DATA_ACK		0x70	// Data전송 제어 명령 VMU->PDA

#define CMD_REQ_REMOVE_SDMEM	0x6F	// SD데이터 삭제 요청 VMU->PDA
#define CMD_ACK_REMOVE_SDMEM	0x4F	// SD데이터 삭제 응답 VMU<-PDA

#define CMD_ACK_REMOVE_CFDATA	0x6D	// CF데이터 삭제 응답 VMU->PDA
#define CMD_REQ_REMOVE_CFDATA	0x4D	// CF데이터 삭제 요청 VMU<-PDA

#define CMD_VMU_ERR_CODE	0x6E		// Error전송	VMU->PDA

#define CMD_IGOFF			0x71		// IG OFF		VMU->PDA
#define CMD_IGOFF_ACK		0x51		// IG OFF ACK	VMU<-PDA

#define CMD_CF_MEMORY_STATUS	0x68	// CF 메모리 상태 전송 VMU->PDA
//
//////////////////////////////////////////////////////////////////////////
*/

// 받은 패킷 이닷!
class CReceivePacket
{
public:
	CReceivePacket() { m_nLength=0, m_cCommand=0, m_pcData=NULL; }
	virtual ~CReceivePacket() { delete[] m_pcData; }

private:
	unsigned short	m_nLength;
	BYTE			m_cCommand;
	BYTE*			m_pcData;

public:
	const unsigned short GetLength() const { return m_nLength; }
	const BYTE GetCommand() const { return m_cCommand; }
	const BYTE* GetData() const { return m_pcData; }

	// Packet 할당
	void AssignData( unsigned short nLength, BYTE cCommand, BYTE* pcData, unsigned short nDataSize ) 
	{ 
		if( m_pcData != NULL ) delete[] m_pcData;

		m_pcData = new BYTE[nDataSize];
		memcpy( m_pcData, pcData, nDataSize );

		m_nLength = nLength;
		m_cCommand = cCommand;
	}
};

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define MAXBLOCK        80

#define FC_NONE			0x00
#define FC_DTRDSR       0x01
#define FC_RTSCTS       0x02
#define FC_XONXOFF      0x04

#define ASCII_BEL       0x07
#define ASCII_BS        0x08
#define ASCII_LF        0x0A
#define ASCII_CR        0x0D
#define ASCII_XON       0x11
#define ASCII_XOFF      0x13

BOOL WINAPI AfxCommInit( HINSTANCE hInstance = NULL );

class CnComm
{
protected:
	BYTE*	m_pReceiveBuf;
	int		m_nFilledSize;
	int		m_nPacketSize;
	int		m_nSTXPos;
	BOOL	m_bFoundHeader;

	HANDLE		m_hComm;
	BYTE		m_cPort;
	BOOL		m_bConnected;
	BYTE		m_cByteSize, m_cFlowCtrl, m_cParity, m_cStopBits;
	DWORD		m_dwBaudRate;
	HANDLE		m_hWatchEvent;
	HANDLE		m_hWatchThread;
	DWORD		m_dwThreadID;

#ifndef _WIN32_WCE
	OVERLAPPED	m_osWrite, m_osRead;
#endif

	BOOL		m_bCreate;

	BOOL Setup();
	BOOL CreateInternal();

	void ReceivePacket();
	BOOL FindSTX();
	BOOL IsValidPacket();


	LARGE_INTEGER m_ltPacketIdleTime;

public:
	void SetFrameHeaderTail(char chHeader,char chTail);
	char m_chTail;
	char m_chHeader;
	void SetReceivePacketSize(int nPacketSize);
	CnComm();
	virtual ~CnComm();

	void CheckModemStatus();

	BOOL Destroy();
	BOOL Create( long lPort, DWORD dwBaudRate = CBR_4800, BYTE byByteSize = 8, BYTE byStopBits = ONESTOPBIT, BYTE byParity = NOPARITY );

	int ReadCommBlock( BYTE* pBlock, int nMaxLength );
	BOOL WriteCommBlock( BYTE* pData, DWORD dwBytesToWrite );

	BOOL Open();
	BOOL Close();

	HANDLE GetSafeHComm();
	BOOL IsOpen();
	BOOL IsConnected();

	BOOL IsCreate();

	void OnReceive( BYTE* pData, int nSize );

	virtual void OnCommClose ( DWORD dwRet ) = 0;
	virtual void OnCommReceive ( CReceivePacket* pPacket ) = 0;
	virtual void OnCommDisconnectDevice( DWORD dwRet ) = 0;

	static DWORD CommWatchProc( LPVOID lpData );
};

inline HANDLE CnComm::GetSafeHComm()
	{ return m_hComm; }
inline BOOL CnComm::IsOpen()
	{ return m_hComm != INVALID_HANDLE_VALUE; }
inline BOOL CnComm::IsConnected()
	{ return m_bConnected; }
inline BOOL CnComm::IsCreate()
	{ return m_bCreate; }
inline BOOL CnComm::IsValidPacket()
{
	return BOOL(m_pReceiveBuf[m_nSTXPos+m_nPacketSize-1] == m_chTail);	//COM_ETX);
}

#endif // !defined(AFX_NCOMM_H__DE259074_44C5_416B_B140_48127C87B32E__INCLUDED_)
