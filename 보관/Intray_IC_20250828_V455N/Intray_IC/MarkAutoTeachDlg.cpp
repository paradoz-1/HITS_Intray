// MarkAutoTeachDlg.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "MarkAutoTeachDlg.h"
#include "HitsLightCtrl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMarkAutoTeachDlg dialog


CMarkAutoTeachDlg::CMarkAutoTeachDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CMarkAutoTeachDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMarkAutoTeachDlg)
	m_ChkAutoTeach = FALSE;
	m_ChkFinNoGrab = FALSE;
	m_ChkPreNoGrab = FALSE;
	m_LAYOUT = FALSE;
	m_ChkPreAutoTeach = FALSE;
	m_bPreEdge = FALSE;
	m_bFinEdge = FALSE;
	m_bFinCrack = FALSE;
	//}}AFX_DATA_INIT
}


void CMarkAutoTeachDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMarkAutoTeachDlg)
	DDX_Control(pDX, IDC_CHK_PRE_AUTO_TEACH, C_ChkPreAutoTeach);
	DDX_Control(pDX, IDC_CHK_FINALTHRES, m_FinalThres);
	DDX_Control(pDX, IDC_CHK_PRETHRES, m_PreThres);
	DDX_Control(pDX, IDC_CHECK_LAYOUT, m_LAYOUT_CTRL);
	DDX_Control(pDX, IDC_PRE_TEACH, m_PreTeach);
	DDX_Control(pDX, IDC_PRE_TEST, m_PreTest);
	DDX_Control(pDX, IDC_FINAL_TEACH, m_FinTeach);
	DDX_Control(pDX, IDC_FINAL_TEST, m_FinTest);
	DDX_Control(pDX, IDC_STATIC_PRODUCT, m_Chk_Product);
	DDX_Control(pDX, IDC_STATIC_DEVICE, m_Chk_Device);
	DDX_Control(pDX, IDC_CHK_AUTO_TEACH, C_ChkAutoTeach);
	DDX_Check(pDX, IDC_CHK_AUTO_TEACH, m_ChkAutoTeach);
	DDX_Control(pDX, IDC_LABEL1, m_Label);
	DDX_Check(pDX, IDC_CHK_FIN_NOGRAB, m_ChkFinNoGrab);
	DDX_Check(pDX, IDC_CHK_PRE_NOGRAB, m_ChkPreNoGrab);
	DDX_Check(pDX, IDC_CHECK_LAYOUT, m_LAYOUT);
	DDX_Check(pDX, IDC_CHK_PRE_AUTO_TEACH, m_ChkPreAutoTeach);
	DDX_Check(pDX, IDC_CHECK_PRE_EDGE, m_bPreEdge);
	DDX_Check(pDX, IDC_CHECK_FIN_EDGE, m_bFinEdge);
	DDX_Check(pDX, IDC_CHECK_FIN_CRACK, m_bFinCrack);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMarkAutoTeachDlg, CDialog)
	//{{AFX_MSG_MAP(CMarkAutoTeachDlg)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_CHK_AUTO_TEACH, OnChkAutoTeach)
	ON_BN_CLICKED(IDC_CHK_PRE_NOGRAB, OnChkPreNograb)
	ON_BN_CLICKED(IDC_CHK_FIN_NOGRAB, OnChkFinNograb)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_REJ, OnRej)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_CHECK_LAYOUT, OnCheckLayout)
	ON_BN_CLICKED(IDC_CHK_PRETHRES, OnChkPrethres)
	ON_BN_CLICKED(IDC_CHK_FINALTHRES, OnChkFinalthres)
	ON_BN_CLICKED(IDC_CHK_PRE_AUTO_TEACH, OnChkPreAutoTeach)
	ON_BN_CLICKED(IDC_BUTTON_TEST_FUNC, OnButtonTestFunc)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_CHECK_PRE_EDGE, &CMarkAutoTeachDlg::OnBnClickedCheckPreEdge)
	ON_BN_CLICKED(IDC_CHECK_FIN_EDGE, &CMarkAutoTeachDlg::OnBnClickedCheckFinEdge)
	ON_BN_CLICKED(IDC_CHECK_FIN_CRACK, &CMarkAutoTeachDlg::OnBnClickedCheckFinCrack)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMarkAutoTeachDlg message handlers

BOOL CMarkAutoTeachDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	if((pMsg->wParam == VK_ESCAPE) || (pMsg->wParam == VK_RETURN))    return TRUE;

	if((GetKeyState(VK_MENU) < 0) || (pMsg->wParam == VK_F4))    return TRUE;

	return CDialog::PreTranslateMessage(pMsg);	
}


void CMarkAutoTeachDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	// TODO: Add your message handler code here
	CRect rect;
	GetWindowRect(rect);
	Wconfig.AutoTeachRect.left   =rect.left;
	Wconfig.AutoTeachRect.top    =rect.top;
	Wconfig.AutoTeachRect.right  =rect.right;
	Wconfig.AutoTeachRect.bottom =rect.bottom;	
}


BOOL CMarkAutoTeachDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	int sx =0, sy =0, dx =0, dy =0;
	sx =Wconfig.AutoTeachRect.left;
	sy =Wconfig.AutoTeachRect.top;

	dx =Wconfig.AutoTeachRect.right  -Wconfig.AutoTeachRect.left;
	dy =Wconfig.AutoTeachRect.bottom -Wconfig.AutoTeachRect.top;

	if((dx < 50) || (dy <30))    {    sx =600; sy =500; dx =200; dy =200;    }
	
	SetWindowPos(NULL, sx, sy, dx, dy, SWP_SHOWWINDOW);
	SetTimer(0,500,NULL);
	m_Chk_Device.ShowWindow(FALSE);
	m_Chk_Product.ShowWindow(FALSE);


	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CMarkAutoTeachDlg::OnChkAutoTeach() 
{
	// TODO: Add your control notification handler code here
	if(!m_ChkAutoTeach) 
	{
		m_ChkAutoTeach =true;
	}
	else
	{
		m_ChkAutoTeach =false;
	}
	
	UpdateData(false);

}


BEGIN_EVENTSINK_MAP(CMarkAutoTeachDlg, CDialog)
    //{{AFX_EVENTSINK_MAP(CMarkAutoTeachDlg)
	ON_EVENT(CMarkAutoTeachDlg, IDC_LABEL1, -600 /* Click */, OnClickLabel1, VTS_NONE)
	ON_EVENT(CMarkAutoTeachDlg, IDC_PRE_TEACH, -600 /* Click */, OnClickPreTeach, VTS_NONE)
	ON_EVENT(CMarkAutoTeachDlg, IDC_PRE_TEST, -600 /* Click */, OnClickPreTest, VTS_NONE)
	ON_EVENT(CMarkAutoTeachDlg, IDC_FINAL_TEACH, -600 /* Click */, OnClickFinalTeach, VTS_NONE)
	ON_EVENT(CMarkAutoTeachDlg, IDC_FINAL_TEST, -600 /* Click */, OnClickFinalTest, VTS_NONE)
	ON_EVENT(CMarkAutoTeachDlg, IDC_REJ, 3 /* BeforeDragOver */, OnDelRej, VTS_DISPATCH VTS_DISPATCH VTS_R4 VTS_R4 VTS_I4 VTS_DISPATCH VTS_I2)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()


void CMarkAutoTeachDlg::OnClickLabel1() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
	
	if(!m_ChkAutoTeach) 
	{
		m_ChkAutoTeach =true;
	}
	else
	{
		m_ChkAutoTeach =false;
	}
	
	UpdateData(false);

}


void CMarkAutoTeachDlg::SetCheck(bool bIsChk)
{
	if(bIsChk)
	{
		C_ChkAutoTeach.SetCheck(true);
	}
	else
	{
		C_ChkAutoTeach.SetCheck(false);
	}
}


// Pre Teach.
void CMarkAutoTeachDlg::OnClickPreTeach() 
{
	// TODO: Add your control notification handler code here
	if(!pFrame1->InletTeachOk())    return;

	if(pFrame1->bABoard)
	{
		pFrame1->Board.Insp2.SetOperationMode(TEACHMODE);		
	}
	else
	{
		pFrame1->MBoard.Insp2.SetOperationMode(TEACHMODE);		
	}

	pFrame1->TeachProc.Cam1FlagInitial();

	pFrame1->TeachProc.TrackerPositionAdjust1();

	pImgScrnView2->SetZoomTeachMode(USER_ZOOM_IN, 3);
	pImgScrnView2->pChildFrame->SetChangeScreen(MAGNIFICATION);
	pFrame1->TeachProc.bCam1TeachMode =true;
	pFrame1->TeachProc.bInUnitAreaTeach = false;
	if(m_bPreEdge == FALSE)
	{
		if( theApp.MarkPkg.ChkPin1Insp )
		{
			pFrame1->TeachProc.bOcrAreaTeach	= false;
		    pFrame1->TeachProc.bIdAreaTeach = true;

		}
		else
		{
			pFrame1->TeachProc.bOcrAreaTeach	= true;
		    pFrame1->TeachProc.bIdAreaTeach = false;

		}
		pFrame1->TeachProc.bInMarkAreaTeach = false;
		pFrame1->TeachProc.bInTHRES = false;
		pFrame1->TeachProc.bInUnitEdgeTeach = false;
	}
	else
	{
		pFrame1->TeachProc.bInUnitEdgeTeach = true;
	}
		pImgScrnView2->GraphicReset();
		pImgScrnView2->ImageUpdate();
		pImgScrnView2->Invalidate(false);

		if(pFrame1->bABoard)
		{
			if(!m_ChkPreNoGrab)	pFrame1->Board.Grab(1, TEACHMODE);
			else pFrame1->Board.Insp2.InspProcVis();		
		}
		else
		{
			if(!m_ChkPreNoGrab)	pFrame1->MBoard.Grab(1, TEACHMODE);
			else pFrame1->MBoard.Insp2.InspProcVis();		
		}

}

void CMarkAutoTeachDlg::OnClickPreTest() 
{
	if(!pFrame1->InletTestOk()) return;
	if(pFrame1->bABoard)
	{
		pFrame1->Board.Insp2.SetFlagInitial();
		if(!m_ChkPreNoGrab) pFrame1->Board.Grab(1,TESTMODE);
		else
		{
			pFrame1->Board.Insp2.SetOperationMode(TESTMODE); 
			pFrame1->Board.Insp2.InspProcVis();
		}		
	}
	else
	{
		pFrame1->MBoard.Insp2.SetFlagInitial();		// Nothing to do...
		if(!m_ChkPreNoGrab) pFrame1->MBoard.Grab(1,TESTMODE);
		else
		{
			pFrame1->MBoard.Insp2.SetOperationMode(TESTMODE); 
			pFrame1->MBoard.Insp2.InspProcVis();
		}		
	}
}

// Final Teach.
void CMarkAutoTeachDlg::OnClickFinalTeach() 
{
	// TODO: Add your control notification handler code here
	if(!pFrame1->OutletTeachOk())    return;
	if(pFrame1->bABoard)
	{
		pFrame1->Board.Insp1.SetOperationMode(TEACHMODE);		
	}
	else
	{
		pFrame1->MBoard.Insp1.SetOperationMode(TEACHMODE);		
	}

	pFrame1->TeachProc.Cam0FlagInitial();

	pFrame1->TeachProc.TrackerPositionAdjust0();

	pImgScrnView1->SetZoomTeachMode(USER_ZOOM_IN, 3);
	pImgScrnView1->pChildFrame->SetChangeScreen(MAGNIFICATION);
	pFrame1->TeachProc.bCam0TeachMode =true;
	if(m_bFinEdge == FALSE)
	{
		pFrame1->TeachProc.bOutUnitEdgeTeach = false;
		pFrame1->m_nFinGrabType = Grab_Default;
	}
	else
	{
		pFrame1->TeachProc.bOutUnitEdgeTeach = true;
		pFrame1->m_nFinGrabType = Grab_Edge;
	}
	if(pFrame1->bABoard)
	{
		if(!m_ChkFinNoGrab)	pFrame1->Board.Grab(0, TEACHMODE);
		else pFrame1->Board.Insp1.InspProcVis();		
	}
	else
	{
		if(!m_ChkFinNoGrab)	pFrame1->MBoard.Grab(0, TEACHMODE);
		else pFrame1->MBoard.Insp1.InspProcVis();		
	}
}

void CMarkAutoTeachDlg::OnClickFinalTest() 
{
	// TODO: Add your control notification handler code here
	if(!pFrame1->OutletTestOk()) return;

// 
// 	pFrame1->TeachProc.MarkAreaTeach();
//	return;
	if(pFrame1->bABoard)
	{
		pFrame1->Board.Insp1.SetFlagInitial();
		if(!m_ChkFinNoGrab) pFrame1->Board.Grab(0,TESTMODE);
		else
		{
			pFrame1->Board.Insp1.SetOperationMode(TESTMODE); 
			pFrame1->Board.Insp1.InspProcVis();
		}		
	}
	else
	{
		pFrame1->MBoard.Insp1.SetFlagInitial();
		if(!m_ChkFinNoGrab) pFrame1->MBoard.Grab(0,TESTMODE);
		else
		{
			pFrame1->MBoard.Insp1.SetOperationMode(TESTMODE);
			pFrame1->MBoard.Insp1.InspProcVis();
		}		
	}

}

void CMarkAutoTeachDlg::OnChkPreNograb() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
}

void CMarkAutoTeachDlg::OnChkFinNograb() 
{
	// TODO: Add your control notification handler code here
    UpdateData(true);	
}

void CMarkAutoTeachDlg::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	if(pFrame1->AutoProc.GetPreAutoMode()) 
	{
		m_PreTeach.EnableWindow(false);
		m_PreTest.EnableWindow(false);
//		GetDlgItem(IDC_PRE_TEACH)->EnableWindow(false);
//		GetDlgItem(IDC_PRE_TEST)->EnableWindow(false);
	}
	else
	{
		m_PreTeach.EnableWindow(true);
		m_PreTest.EnableWindow(true);
//		GetDlgItem(IDC_PRE_TEACH)->EnableWindow(true);
//		GetDlgItem(IDC_PRE_TEST)->EnableWindow(true);

	}

	if(pFrame1->AutoProc.GetFinAutoMode()) 
	{
		m_FinTeach.EnableWindow(false);
		m_FinTest.EnableWindow(false);
	//	GetDlgItem(IDC_FINAL_TEACH)->EnableWindow(false);
	//	GetDlgItem(IDC_FINAL_TEST)->EnableWindow(false);
	}
	else
	{
		m_FinTeach.EnableWindow(true);
		m_FinTest.EnableWindow(true);
	//	GetDlgItem(IDC_FINAL_TEACH)->EnableWindow(true);
	//	GetDlgItem(IDC_FINAL_TEST)->EnableWindow(true);
	}

	if (pFrame1->AutoProc.GetPreAutoMode() && pFrame1->AutoProc.GetFinAutoMode())
	{
		// Ahn - level init.
//		pFrame1->nOperationLevel = 0;     
		if(pFrame1->m_bLevelTimer == FALSE)
		{
			pFrame1->m_bLevelTimer = TRUE;
			pFrame1->SetTimer(5, 180000, NULL);
		}
	}
	else
	{
		pFrame1->m_bLevelTimer = FALSE;
		pFrame1->KillTimer(5);
	}

	if(pFrame1->nOperationLevel==0 )
	{

		m_LAYOUT_CTRL.ShowWindow(FALSE);
		m_FinalThres.ShowWindow(FALSE);
		m_PreThres.ShowWindow(FALSE);
		pFrame1->pErrShoot.m_PartialClear.ShowWindow(FALSE);
		pFrame1->pErrShoot.m_OCRClear.ShowWindow(FALSE);
		pFrame1->pErrShoot.m_OCRReCheck.ShowWindow(FALSE);
	}
	else
	{

		m_LAYOUT_CTRL.ShowWindow(TRUE);
		m_FinalThres.ShowWindow(TRUE);
		m_PreThres.ShowWindow(TRUE);
		pFrame1->pErrShoot.m_PartialClear.ShowWindow(TRUE);
		pFrame1->pErrShoot.m_OCRClear.ShowWindow(TRUE);
		pFrame1->pErrShoot.m_OCRReCheck.ShowWindow(TRUE);
	}
	CDialog::OnTimer(nIDEvent);
}

void CMarkAutoTeachDlg::OnDelRej(LPDISPATCH Cancel, LPDISPATCH Data, float X, float Y, long DragState, LPDISPATCH Effect, short Shift) 
{
	// TODO: Add your control notification handler code hereV

}

void CMarkAutoTeachDlg::OnRej() 
{
	// TODO: Add your control notification handler code here
//	pFrame1->TestBar.DelRej();
}

void CMarkAutoTeachDlg::OnChkInletMark() 
{
	 UpdateData(true);	
}

HBRUSH CMarkAutoTeachDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	

	if(nCtlColor == CTLCOLOR_SCROLLBAR       )
    {
        return HBRUSH(hbr);
    }
    else if(nCtlColor == CTLCOLOR_STATIC)
    {
		if((pWnd->GetDlgCtrlID() ==IDC_STATIC_DEVICE) )
		{
			pDC->SetTextColor(RGB(255, 0, 0)); 
		}
		if((pWnd->GetDlgCtrlID() ==IDC_STATIC_PRODUCT) )
		{
			pDC->SetTextColor(RGB(255, 0, 0)); 
		}
		
        return HBRUSH(hbr);
    }
    else if(nCtlColor == CTLCOLOR_BTN)
    {

        return HBRUSH(hbr);
    }

	
	
	
	// TODO: Return a different brush if the default is not desired
	return hbr;
}

void CMarkAutoTeachDlg::OnCheckLayout() 
{
	if(!m_LAYOUT)
	{
		pImgScrnView2->pChildFrame->SendMessage(WM_MSG_MENU_ONE,TRUE,0l);
		m_LAYOUT=TRUE;
	}
	else
	{
		pImgScrnView2->pChildFrame->SendMessage(WM_MSG_MENU_ONE,FALSE,0l);
		m_LAYOUT=FALSE;
	}
	UpdateData(false);	
// 	if(!m_LAYOUT)
// 	{
// 		SetEvent(pFrame1->m_hCampain);
// 		m_LAYOUT=TRUE;
// 	}
// 	else
// 	{
// 		ResetEvent(pFrame1->m_hCampain);
// 		m_LAYOUT=FALSE;
//  	}	
}

void CMarkAutoTeachDlg::OnChkPrethres() 
{
	// TODO: Add your control notification handler code here
	if(!pFrame1->InletTeachOk())    return;
	if(pFrame1->bABoard)
	{
		pFrame1->Board.Insp2.SetOperationMode(TEACHMODE);		
	}
	else
	{
		pFrame1->MBoard.Insp2.SetOperationMode(TEACHMODE);		
	}

	pFrame1->TeachProc.Cam1FlagInitial();

	pFrame1->TeachProc.TrackerPositionAdjust1();

	pImgScrnView2->SetZoomTeachMode(USER_ZOOM_IN, 3);
	pImgScrnView2->pChildFrame->SetChangeScreen(MAGNIFICATION);
	pFrame1->TeachProc.bCam1TeachMode =true;
	pFrame1->TeachProc.bInUnitAreaTeach = false;
    pFrame1->TeachProc.bIdAreaTeach =false;
	pFrame1->TeachProc.bInMarkAreaTeach = false;
	pFrame1->TeachProc.bInTHRES = true;
	if(pFrame1->bABoard)
	{
		if(!m_ChkPreNoGrab)	pFrame1->Board.Grab(1, TEACHMODE);
		else pFrame1->Board.Insp2.InspProcVis();		
	}
	else
	{
		if(!m_ChkPreNoGrab)	pFrame1->MBoard.Grab(1, TEACHMODE);
		else pFrame1->MBoard.Insp2.InspProcVis();		
	}
	
}

void CMarkAutoTeachDlg::OnChkFinalthres() 
{
	// TODO: Add your control notification handler code here
	if(!pFrame1->OutletTeachOk())    return;
	if(pFrame1->bABoard)
	{
		pFrame1->Board.Insp1.SetOperationMode(TEACHMODE);	
	}
	else
	{
		pFrame1->MBoard.Insp1.SetOperationMode(TEACHMODE);	
	}
	
	pFrame1->TeachProc.Cam0FlagInitial();
	pFrame1->TeachProc.TrackerPositionAdjust0();
	pImgScrnView1->SetZoomTeachMode(USER_ZOOM_IN, 3);
	pImgScrnView1->pChildFrame->SetChangeScreen(MAGNIFICATION);
	pFrame1->TeachProc.bCam0TeachMode =true;

	pFrame1->TeachProc.bPreAlignTeach = false;
	pFrame1->TeachProc.bSurfaceTeach = false;
	pFrame1->TeachProc.bMarkAreaTeach = false;
	pFrame1->TeachProc.bMaskAreaTeach = false;
	pFrame1->TeachProc.bUnitAreaTeach = false;
	pFrame1->TeachProc.bOutTHRES = true;

	if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
		pFrame1->m_nFinGrabType = Grab_Edge;
	else if(pFrame1->AutoTeachDlg.m_bFinCrack == TRUE)
		pFrame1->m_nFinGrabType = Grab_Crack;
	else
		pFrame1->m_nFinGrabType = Grab_Default;

	if(pFrame1->bABoard)
	{
		if(!m_ChkFinNoGrab)	pFrame1->Board.Grab(0, TEACHMODE);
		else pFrame1->Board.Insp1.InspProcVis();			
	}
	else
	{
		if(!m_ChkFinNoGrab)	pFrame1->MBoard.Grab(0, TEACHMODE);
		else pFrame1->MBoard.Insp1.InspProcVis();			
	}

}

void CMarkAutoTeachDlg::OnChkPreAutoTeach() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
}


void CMarkAutoTeachDlg::SetCheckPreAuto(bool bIsChk)
{//dihans_130324 , add , pre-ocr auto teach 변수 세팅
	if(bIsChk)
	{
		pFrame1->pErrShoot.ClearPreMsg();
		C_ChkPreAutoTeach.SetCheck(true);
		m_ChkPreAutoTeach = true;
		ErrMessage("Pre : OCR auto teach Check On",0);
	}
	else
	{
		C_ChkPreAutoTeach.SetCheck(false);
		m_ChkPreAutoTeach = false;
		ErrMessage("Pre : OCR auto teach Check Off",0);
	}
}

void CMarkAutoTeachDlg::SetCheckFinalAuto(bool bIsChk)
{//dihans_130324 , add , pre-ocr auto teach 변수 세팅
	if(bIsChk)
	{
		pFrame1->pErrShoot.ClearFinalMsg();
		C_ChkAutoTeach.SetCheck(true);
		m_ChkAutoTeach = true;
		ErrMessage("Final : Auto teach Check On",1);
	}
	else
	{
		C_ChkAutoTeach.SetCheck(false);
		m_ChkAutoTeach = false;
		ErrMessage("Final : Auto teach Check Off",1);
	}
}

void CMarkAutoTeachDlg::OnButtonTestFunc() 
{
	// TODO: Add your control notification handler code here
	if(pFrame1->AutoTeachDlg.m_ChkAutoTeach)
	{
		pImgScrnView1->GraphicReset();
		pImgScrnView1->ImageUpdate();
		pFrame1->EFind.ImageTransfer(0, IMAGE_X_SIZE1, IMAGE_Y_SIZE1, pFrame1->Board.InspImg1);	
		pFrame1->TeachProc.MarkAreaAutoTeach();
	}
	
}


void CMarkAutoTeachDlg::OnBnClickedCheckPreEdge()
{
	UpdateData(TRUE);
}


void CMarkAutoTeachDlg::OnBnClickedCheckFinEdge()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(!pFrame1->AutoProc.GetFinAutoMode())
		CHitsLightCtrl::GetInstance().SetHitsLight(0, TRUE, Grab_Edge);
	CheckDlgButton(IDC_CHECK_FIN_CRACK, FALSE);
	UpdateData(TRUE);
}


void CMarkAutoTeachDlg::OnBnClickedCheckFinCrack()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(!pFrame1->AutoProc.GetFinAutoMode())
		CHitsLightCtrl::GetInstance().SetHitsLight(0, TRUE, Grab_Crack);
	CheckDlgButton(IDC_CHECK_FIN_EDGE, FALSE);
	UpdateData(TRUE);
}
