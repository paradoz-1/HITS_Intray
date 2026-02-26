// DataSocket.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "DataSocket.h"
#include "MainFrm.h"
#include "HitsDoc.h"
#include "HitsView.h"
//#include "ComMenu.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDataSocket m_DataSocket;

/////////////////////////////////////////////////////////////////////////////
// CDataSocket

CDataSocket::CDataSocket()
{
	b_ConnetServer=false;
}

CDataSocket::~CDataSocket()
{
//	AfxMessageBox("CDataSocket");
}


// Do not edit the following lines, which are needed by ClassWizard.
#if 0
BEGIN_MESSAGE_MAP(CDataSocket, CAsyncSocket)
	//{{AFX_MSG_MAP(CDataSocket)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
#endif	// 0

/////////////////////////////////////////////////////////////////////////////
// CDataSocket member functions


void CDataSocket::RecieveData()
{
    

}

void CDataSocket::TestRecieveData()
{
  
}

void CDataSocket::OnReceive(int nErrorCode) 
{
	// TODO: Add your specialized code here and/or call the base class
//	TRACE("Errorcode = %d",nErrorCode);
//	SendMessage(m_pHwnd,WM_RECEIVE_DATA,0,0);

  

	CAsyncSocket::OnReceive(nErrorCode);
}

void CDataSocket::OnConnect(int nErrorCode) 
{
	// TODO: Add your specialized code here and/or call the base class
	CString errMsg;
	if(nErrorCode !=0 )
	{
	    switch( nErrorCode )
	    {
		case WSAEADDRINUSE:
			errMsg="The specified address is in use.";
			break;
		case WSAEADDRNOTAVAIL:
			errMsg="The specified address is not available from the local machine.";
			break;
		case WSAEAFNOSUPPORT:
			errMsg="Addresses in the specified family cannot be used with this socket.";
			break;
		case WSAECONNREFUSED:
	        errMsg="The attempt to connect was forcefully rejected.";
			break;
		case WSAEDESTADDRREQ:
	        errMsg="A destination address is required.";
			break;
		case WSAEFAULT:
	        errMsg="The lpSockAddrLen argument is incorrect.";
			break;
		case WSAEINVAL: 
	        errMsg="The socket is already bound to an address.";
			break;
		case WSAEISCONN: 
	        errMsg="The socket is already connected.";
			break;
		case WSAEMFILE: 
	        errMsg="No more file descriptors are available.";
			break;
		case WSAENETUNREACH: 
	        errMsg="The network cannot be reached from this host at this time.";
			break;
		case WSAENOBUFS: 
	        errMsg="No buffer space is available. The socket cannot be connected.";
			break;
		case WSAENOTCONN: 
	        errMsg="The socket is not connected.";
			break;
		case WSAENOTSOCK: 
	        errMsg="The descriptor is a file, not a socket.";
			break;
		case WSAETIMEDOUT: 
	        errMsg="The attempt to connect timed out without establishing a connection. ";
			break;
		default:
	        errMsg.Format("OnConnect error: %d", nErrorCode);
			break;
		}
//		pView1->m_strErrMsg=errMsg;
//		if(pView1->connErr.DoModal() == IDOK)
//			m_datasocket1.ConnectToServer();
	}
	else
	{
//		theApp.m_bConnect=true;
//		pView1->MsgDisp.AddMessage("Success Server Connect");
		//pView1->FrameDlg.AddMessage("Success Server Connect");
//		pDoc1->b_ConnetServer = true;
	}
	
	CAsyncSocket::OnConnect(nErrorCode);
}

void CDataSocket::OnClose(int nErrorCode) 
{
	// TODO: Add your specialized code here and/or call the base class
	b_ConnetServer = false;	
//	pFrame1->TimeDlg.SetTimer(200,1000,NULL);
	
//	pView1->MsgDisp.AddMessage("Disconnection to Server");
	//pView1->FrameDlg.AddMessage("Disconnection to Server");
	//pComdMenu->m_btnSocket.LoadBitmaps(IDB_SOCKETDISU, IDB_SOCKETDISD, IDB_SOCKETDISU, IDB_SOCKETDISU );

//	ConnectToServer();

	CAsyncSocket::OnClose(nErrorCode);
}

bool CDataSocket::ConnectToServer()
{
	
	
	
  	 if(!Create())
	 {
 		AfxMessageBox("Client socket fail to created!!");
		return false;
	 }

	 if(Connect("192.168.0.1",5001))
	 {
		// pFrame1->SysDialogBar.c_Comm.SetBtnColor(F_LIGHTGREEN);
		 //AfxMessageBox("Comm");
		 return true;
	 }
	 else
	 {
		 //AfxMessageBox("Not Comm");
		 return false;
	 }

//	pFrame1->SetTimer(2,2000,NULL);
}


bool CDataSocket::RetryConnect()
{
	 if(Connect("192.168.0.1",5001))
		 return true;
	 else return false;

}
