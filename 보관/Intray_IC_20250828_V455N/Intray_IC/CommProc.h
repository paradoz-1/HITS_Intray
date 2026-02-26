#if !defined(AFX_COMMPROC_H__0E9B670C_1026_4574_B71A_23535AF8F13E__INCLUDED_)
#define AFX_COMMPROC_H__0E9B670C_1026_4574_B71A_23535AF8F13E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CommProc.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CCommProc window
#define MAXCOUNT   1000
struct tagCommInfo {
	int PortNumber;		// 포트번호	
	HANDLE hDev;		// 장치 핸들
	DCB dcb;			// 데이타 콘트롤 블럭
	COMMTIMEOUTS CommTimeOuts;
	DWORD dwThreadID;
	HANDLE hCommWatchThread;
	BOOL bConnected;	// 연결되었는가?
	OVERLAPPED  osRead, osWrite;
	char BufferQue[MAXCOUNT];   // 시리얼 버퍼 큐
	int InBufferCount;		// 버퍼에 들어 있는 량
	int BufferR;			// 시리얼 버퍼 읽기 포인터
	int BufferW;			// 시리얼 버퍼 쓰기 포인터
};

class CCommProc : public CWnd
{
// Construction
public:
	CCommProc();
    struct tagCommInfo m_CommInfo[5];//Port 3개 오픈 
// Attributes
public:
    BOOL OpenComm(BOOL bThread ,int port);	// 불특정 포트 열기
    BOOL CloseComm(BOOL bThread,int port);	// 불특정 포트 닫기
    int ReadCommBlock(LPSTR lpszBlock, int nMaxLength,int port);
    BOOL WritecommBlock(LPCSTR lpByte, DWORD dwBytesToWrite,int port);
    void PushToQue(LPSTR str, int count,int port);
    
	void ConnectComm(int port); 
	void SetCommConfig1();
	void SetCommConfig3();
	void SetCommConfig4();
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCommProc)
	//}}AFX_VIRTUAL

// Implementation
public:
	void Init();
	virtual ~CCommProc();

	// Generated message map functions
protected:
	//{{AFX_MSG(CCommProc)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COMMPROC_H__0E9B670C_1026_4574_B71A_23535AF8F13E__INCLUDED_)
