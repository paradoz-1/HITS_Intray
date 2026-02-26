// TimerDlg.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "TimerDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTimerDlg dialog


CTimerDlg::CTimerDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTimerDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTimerDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CTimerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTimerDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTimerDlg, CDialog)
	//{{AFX_MSG_MAP(CTimerDlg)
	ON_WM_TIMER()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTimerDlg message handlers

void CTimerDlg::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
    if(nIDEvent==0)
	{
		KillTimer(0);
		if(pFrame1->bABoard)
		{
			pFrame1->Board.Insp1.TimeDelayOk();		
		}
		else
		{
			pFrame1->MBoard.Insp1.TimeDelayOk();
		}
	

	}

	if(nIDEvent==1)
	{
		KillTimer(1);
		if(pFrame1->bABoard)
		{
			pFrame1->Board.Insp2.TimeDelayOk();		
		}
		else
		{
			pFrame1->MBoard.Insp2.TimeDelayOk();	
		}
	
	}

	if(nIDEvent==2)
	{
		KillTimer(2);
	}

	if(nIDEvent==3)
	{
		KillTimer(3);
	}

	if(nIDEvent==4)
	{
		//pFrame1->ReceiveProc.PrsInfoDataReceieve();
		//pFrame1->ReceiveProc.OtherFrameRecieve();

	}

	if(nIDEvent==5)
	{
		//pFrame1->ReceiveProc.PrsInfoDataReceieve();
		//pFrame1->ReceiveProc.OtherFrameRecieve();
		 KillTimer(5);
		 if(pFrame1->bABoard)
		 {
			 pFrame1->Board.Insp2.TimeDelayOk();		 
		 }
		 else
		 {
			 pFrame1->MBoard.Insp2.TimeDelayOk();		 
		 }
		 
	}

	if(nIDEvent==202)
	{
		KillTimer(202);
//		if(!pFrame1->m_DataSocket.ConnectToServer())
//		{
//			pFrame1->DebugDlg.Trace("Connection fail\nRetry the connection");

//		}
//		else pFrame1->DebugDlg.Trace("Connection Ok");
	}

	if(nIDEvent==300)
	{
		KillTimer(300);


	}

	if(nIDEvent==10)
	{
		KillTimer(10);
//		pFrame1->pio.SignalOutput(_OIN_BUSY_CLEAR);
	}

	if(nIDEvent == 100)    // Device Change 루틴이 빠져 있어서 추가 
	{
		
		KillTimer(100);
		pFrame1->FileManager.DeviceChange((short)pFrame1->pio.Dev_type);
	}


	CDialog::OnTimer(nIDEvent);
}

void CTimerDlg::SetTimerEnable(int ID,int Interval)
{
	SetTimer(ID,Interval,NULL);

}

BOOL CTimerDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	SetTimer(4,40,NULL);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
