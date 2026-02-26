// AutoProc.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "AutoProc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAutoProc

CAutoProc::CAutoProc()
{
	bPreAutoMode=false;
	bFinAutoMode=false;

}

CAutoProc::~CAutoProc()
{
//	AfxMessageBox("CAutoProc");
}


BEGIN_MESSAGE_MAP(CAutoProc, CWnd)
	//{{AFX_MSG_MAP(CAutoProc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CAutoProc message handlers

void CAutoProc::SetInitWindowPos()
{

	pImgScrnView2->pChildFrame->SetWindowPos(NULL,1,32,472,465,SWP_SHOWWINDOW);
	pImgScrnView1->pChildFrame->SetWindowPos(NULL,1,500,472,464,SWP_SHOWWINDOW);
    pFrame1->Chart.DlgChart2.SetWindowPos(NULL,474,37,220,465,SWP_SHOWWINDOW);
	pFrame1->Chart.DlgChart1.SetWindowPos(NULL,474,502,220,464,SWP_SHOWWINDOW);
	pFrame1->MarkRefer.SetWindowPos(NULL,922,37,355,180,SWP_SHOWWINDOW);
	pFrame1->OcrRefer.SetWindowPos(NULL,694,37,227,130,SWP_SHOWWINDOW);
	pFrame1->m_DlgOcrDataInfo.SetWindowPos(NULL,694,167,227,50,SWP_SHOWWINDOW);
	pFrame1->m_DlgMarkOcrDataInfo.SetWindowPos(NULL,694,217,227,70,SWP_SHOWWINDOW);

	pFrame1->AutoTeachDlg.SetWindowPos(NULL,694,287,227,370,SWP_SHOWWINDOW);
	
	
	pFrame1->Desc.DlgDesc1.SetWindowPos(NULL,922,216,355,441,SWP_SHOWWINDOW);
    pFrame1->pErrShoot.SetWindowPos(NULL,694,657,583,310,SWP_SHOWWINDOW);
	
	//pFrame1->BufClearDlg.SetWindowPos(NULL,755,39,240,100,SWP_SHOWWINDOW);
	
	pImgScrnView1->TeachMode=false;
	pImgScrnView2->TeachMode=false;
	pImgScrnView1->bScreenMaximizeStatus=false;
	pImgScrnView2->bScreenMaximizeStatus=false;

	pImgScrnView1->ZoomInOutandFit(2);
	pImgScrnView2->ZoomInOutandFit(2);

}
void CAutoProc::PrsAutoRunStart()
{

}

void CAutoProc::PrsVisionAutoStop()
{

}



void CAutoProc::AutoRunStart()
{

	
}

void CAutoProc::FinAutoRunStart()
{
	bFinAutoMode =true;      
	pFrame1->MenuDlg.MenuEnable(0);
	pFrame1->pio.SignalOutput(_OFINAL_VIS_READY);
	if(pFrame1->bABoard)	
	{
		pFrame1->Board.Insp1.SignalClear();
		pFrame1->Board.Insp1.SetOperationMode(-1);
	}
	else
	{
		pFrame1->MBoard.Insp1.SignalClear();
		pFrame1->MBoard.Insp1.SetOperationMode(-1);
		pFrame1->MBoard.Insp2.m_nPreEdgeNgNum = 0;
	}
	SetInitWindowPos();
	pFrame1->LanInface.AllAutoModeCheck();
	pFrame1->m_nFinGrabType = Grab_Edge;
	if(theApp.MarkPkg.bChkFinEdge == FALSE)
		pFrame1->m_nFinGrabType = Grab_Default;
	
}


void CAutoProc::PreAutoRunStart()
{
	bPreAutoMode =true;      
	pFrame1->MenuDlg.MenuEnable(1);
	pFrame1->pio.SignalOutput(_OPRE_VIS_READY);
	if(pFrame1->bABoard)	
	{
		pFrame1->Board.Insp2.SignalClear();
		pFrame1->Board.Insp2.SetOperationMode(-1);
	}
	else
	{
		pFrame1->MBoard.Insp2.SignalClear();
		pFrame1->MBoard.Insp2.SetOperationMode(-1);
	}
	SetInitWindowPos();
	pFrame1->LanInface.AllAutoModeCheck();
}


void CAutoProc::FinAutoRunStop()
{
 	bFinAutoMode =false;    
	pFrame1->TeachProc.Cam0FlagInitial();
	pFrame1->MenuDlg.MenuEnable(2);
	pFrame1->pio.SignalOutput(_OFINAL_VIS_READY_CLEAR);
	
    SetInitWindowPos();
	
	pFrame1->m_nFinGrabType = Grab_Edge;
	if(theApp.MarkPkg.bChkFinEdge == FALSE)
		pFrame1->m_nFinGrabType = Grab_Default;
}

void CAutoProc::PreAutoRunStop()
{

	bPreAutoMode =false;    
	pFrame1->TeachProc.Cam1FlagInitial();
	pFrame1->MenuDlg.MenuEnable(3);
	pFrame1->pio.SignalOutput(_OPRE_VIS_READY_CLEAR);
    SetInitWindowPos();
	pFrame1->m_bPreEdgeGrab = FALSE;
}
void CAutoProc::AutoRunStop()
{

	
	
}


bool CAutoProc::GetPreAutoMode()
{
	return bPreAutoMode;
}

bool CAutoProc::GetFinAutoMode()
{
	return bFinAutoMode;
}









