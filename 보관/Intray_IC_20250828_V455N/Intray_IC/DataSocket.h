#if !defined(AFX_DATASOCKET_H__A47D8B8F_D376_4367_A045_7C86DD261E5D__INCLUDED_)
#define AFX_DATASOCKET_H__A47D8B8F_D376_4367_A045_7C86DD261E5D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DataSocket.h : header file
//


#define  WM_RECEIVE_DATA WM_USER+2

/////////////////////////////////////////////////////////////////////////////
// CDataSocket command target

class CDataSocket : public CAsyncSocket
{
// Attributes
public:
	bool ConnectToServer();
    void RecieveData();
	void TestRecieveData();

// Operations
public:
	bool b_ConnetServer;
	CDataSocket();
	virtual ~CDataSocket();

// Overrides
public:
	bool RetryConnect();
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDataSocket)
	public:
	virtual void OnReceive(int nErrorCode);
	virtual void OnConnect(int nErrorCode);
	virtual void OnClose(int nErrorCode);
	//}}AFX_VIRTUAL

	// Generated message map functions
	//{{AFX_MSG(CDataSocket)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG

// Implementation
protected:
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DATASOCKET_H__A47D8B8F_D376_4367_A045_7C86DD261E5D__INCLUDED_)
