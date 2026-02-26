// TestBar.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "TestBar.h"
#include "FtpDlg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTestBar dialog

bool bTrayStart=false;
CTestBar::CTestBar(CWnd* pParent /*=NULL*/)
	: CDialog(CTestBar::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTestBar)
	m_ChkBlack = FALSE;
	m_ChkWhite = FALSE;
	m_ValueOfBlack = 0;
	m_ValueOfWhite = 0;
	m_GValueOfBlack = 0;
	m_GValueOfWhite = 0;
	m_DeviceValue = 0;
	//}}AFX_DATA_INIT
}



void CTestBar::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTestBar)
	DDX_Check(pDX, IDC_CHK_BLACK, m_ChkBlack);
	DDX_Check(pDX, IDC_CHK_WHITE, m_ChkWhite);
	DDX_Text(pDX, IDC_EDIT1_VALUE_OF_BLACK, m_ValueOfBlack);
	DDX_Text(pDX, IDC_EDIT2_VALUE_OF_WHITE, m_ValueOfWhite);
	DDX_Text(pDX, IDC_EDIT1_GVALUE_OF_BLACK, m_GValueOfBlack);
	DDX_Text(pDX, IDC_EDIT2_GVALUE_OF_WHITE2, m_GValueOfWhite);
	DDX_Text(pDX, IDC_DEVICE_VALUE, m_DeviceValue);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTestBar, CDialog)
	//{{AFX_MSG_MAP(CTestBar)
	ON_BN_CLICKED(IDC_CHK_BLACK, OnChkBlack)
	ON_BN_CLICKED(IDC_CHK_WHITE, OnChkWhite)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_CHIP_OUT_START, OnOutletStart)
	ON_BN_CLICKED(IDC_INLET_START, OnInletStart)
	ON_EN_CHANGE(IDC_EDIT1_VALUE_OF_BLACK, OnChangeEdit1ValueOfBlack)
	ON_EN_CHANGE(IDC_EDIT2_VALUE_OF_WHITE, OnChangeEdit2ValueOfWhite)
	ON_EN_CHANGE(IDC_EDIT1_GVALUE_OF_BLACK, OnChangeEdit1GvalueOfBlack)
	ON_EN_CHANGE(IDC_EDIT2_GVALUE_OF_WHITE2, OnChangeEdit2GvalueOfWhite2)
	ON_BN_CLICKED(IDC_DEVICE_CHANGE, OnDeviceChange)
	ON_BN_CLICKED(IDC_SEND_COMM, OnSendComm)
	ON_BN_CLICKED(IDC_INLET_STRIP_START, OnInletStripStart)
	ON_BN_CLICKED(IDC_OUTLET_STRIP_START, OnOutletStripStart)
	ON_BN_CLICKED(IDC_RECEIVE_COMM, OnReceiveComm)
	ON_BN_CLICKED(IDC_RS232_SEND_SIGNAL, OnRs232SendSignal)
	ON_BN_CLICKED(IDC_DEL_REJ, OnDelRej)
	ON_BN_CLICKED(IDC_INLET_STRIP_RESET, OnInletStripReset)
	ON_BN_CLICKED(IDC_OUTLET_STRIP_RESET, OnOutletStripReset)
	ON_BN_CLICKED(IDC_INLET_STRIP_TEST_START, OnInletStripTestStart)
	ON_BN_CLICKED(IDC_BTN_SERVER, OnBtnServer)
	ON_BN_CLICKED(IDC_BUTTON_TEST, OnButtonTest)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTestBar message handlers
#define OUTLET_START_SIG  0x01
#define INLET_START_SIG   0x02
#define OUTLET_STRIP_SIG  0x04
#define INLET_STRIP_SIG   0x08




void CTestBar::OnChkBlack() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
}


void CTestBar::OnChkWhite() 
{
	// TODO: Add your control notification handler code here
    UpdateData(true);	
}


int nTestOutlet = 1;
int nTestInlet = 1;
void CTestBar::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	if(nIDEvent == 0)
	{
		KillTimer(0);
		pFrame1->IoInface.TestInput =0;
		bTrayStart=false;		
	}


	if( nIDEvent == 100 )	// Outlet
	{
		KillTimer(100);

		pFrame1->IoInface.TestInput = _IFINAL_TEST_START;
		SetTimer(0, 50, NULL);

		if( (nTestOutlet % 29) != 0 ) {
			SetTimer(100, 1000, NULL);

			nTestOutlet = nTestOutlet + 1;
		}
		else {

			OutletStart();
			nTestOutlet = 1;
		}		
	}

	if( nIDEvent == 200 )	// Inlet
	{
		KillTimer(200);

		pFrame1->IoInface.TestInput = _IPRE_TEST_START;
		SetTimer(0, 50, NULL);	

		if( (nTestInlet % 29) != 0 ) {
			SetTimer(200, 1000, NULL);

			nTestInlet = nTestInlet + 1;
		}
		else {

			InletStart();
			nTestInlet = 1;
		}	
	}

	if( nIDEvent == 300) // LOT End
	{
		KillTimer(300);

		pFrame1->IoInface.TestInput = _I_LOT_END;
		SetTimer(0, 50, NULL);

		if( (nTestInlet % 29) != 0)
		{
			SetTimer(300, 1000, NULL);
			nTestInlet = nTestInlet + 1;
		}
		else
		{
			nTestInlet = 1;
		}
	}

	CDialog::OnTimer(nIDEvent);

}



BOOL CTestBar::OnInitDialog() 
{
	CDialog::OnInitDialog();
	// TODO: Add extra initialization here

	//Intial Data
	m_ValueOfWhite =2;
	m_ValueOfBlack =2;
	m_GValueOfWhite =220;
	m_GValueOfBlack =30;

	UpdateData(false);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}



void CTestBar::OnOutletStart() 
{
	// TODO: Add your control notification handler code here
	// TODO: Add your control notification handler code here
	pFrame1->IoInface.TestInput =_IFINAL_TEST_START;
	SetTimer(0, 50, NULL);
	//bTrayStart=true;
}


void CTestBar::OnInletStart() 
{
	// TODO: Add your control notification handler code here
	pFrame1->IoInface.TestInput = _IPRE_TEST_START;
	
	SetTimer(0, 50, NULL);	
	//bTrayStart=true;
	
}


void CTestBar::OnChangeEdit1ValueOfBlack() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	if(m_ValueOfBlack <= 0)    m_ValueOfBlack =2;
	
}

void CTestBar::OnChangeEdit2ValueOfWhite() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	if(m_ValueOfWhite <= 0)    m_ValueOfWhite =2;
	
}

void CTestBar::OnChangeEdit1GvalueOfBlack() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	if( (m_GValueOfBlack <= 0) || (m_GValueOfBlack >= 255) )    m_GValueOfBlack =0;	
}

void CTestBar::OnChangeEdit2GvalueOfWhite2() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	if( (m_GValueOfWhite <= 0) || (m_GValueOfWhite >= 255) )    m_GValueOfWhite =255;	
}

void CTestBar::OnDeviceChange() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);

	if(m_DeviceValue == 0)
	{
		pFrame1->IoInface.TestInput =0;
	}
	else
	{
		pFrame1->IoInface.TestInput =m_DeviceValue;// *256;
	}




}

void CTestBar::OnSendComm() 
{
	// TODO: Add your control notification handler code here
	// TODO: Add your control notification handler code here
//	pFrame1->IoInface.TestInput =_OLASER_DATA_REC_FAIL;    //0->pass 1->x-mark
	SetTimer(0, 200, NULL);

}


void CTestBar::OnInletStripStart() 
{
//  TODO: Add your control notification handler code here
    


	InletStart();
}

void CTestBar::OnOutletStripStart() 
{
////  TODO: Add your control notification handler code here
	//	pFrame1->IoInface.TestInput =_IOUT_STRIP_START;

//	pFrame1->IoInface.TestInput =_IFINAL_TRAY_START;
//	SetTimer(0, 50, NULL);	

	OutletStart();

}

//COMM Receive 확인 테스트 
void CTestBar::OnReceiveComm() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);

	pFrame1->ReceiveProc.bWaitACK =TRUE;

	pFrame1->CommProc.m_CommInfo[1].BufferW =10;   

	pFrame1->CommProc.m_CommInfo[1].BufferQue[0] ='A';
	pFrame1->CommProc.m_CommInfo[1].BufferQue[1] ='C';
	pFrame1->CommProc.m_CommInfo[1].BufferQue[2] ='K';
	
}

void CTestBar::OnRs232SendSignal() 
{
	// TODO: Add your control notification handler code here
	//pFrame1->IoInface.TestInput =0x0010;
	//SetTimer(0, 50, NULL);

	int data[160];

	for(int i=0; i<160; i++)
	   data[i]=i+1;

	pFrame1->LanInface.WritePreVisData(data,160);
	
     
}

void CTestBar::OutletStart()
{
	pFrame1->IoInface.TestInput =_IFINAL_TRAY_START;
	SetTimer(0, 50, NULL);
	pFrame1->pErrShoot.ClearPreMsg();
	if(pFrame1->bABoard)
	{
		pFrame1->Board.Insp1.SignalClear();
	}
	else
	{
		pFrame1->MBoard.Insp1.SignalClear();
	}


	SetTimer(100, 100, NULL);	
}

void CTestBar::InletStart()
{
	
	pFrame1->IoInface.TestInput =_IPRE_TRAY_START;
	SetTimer(0, 50, NULL);
	pFrame1->bABoard = true;

 	pFrame1->pErrShoot.ClearPreMsg();
 	if(pFrame1->bABoard)
 	{
 		pFrame1->Board.Insp2.SignalClear();	
 	}
 	else
 	{
 		pFrame1->MBoard.Insp2.SignalClear();	
 	}
	SetTimer(200, 100, NULL);
	
}

void CTestBar::OnDelRej() 
{

	pFrame1->IoInface.TestInput =_I_LOT_END;
	SetTimer(0, 50, NULL);

	pFrame1->pErrShoot.ClearPreMsg();
	if(pFrame1->bABoard)
	{
		pFrame1->Board.Insp1.SignalClear();
		pFrame1->Board.Insp2.SignalClear();
	}
	else
	{
		pFrame1->MBoard.Insp1.SignalClear();
		pFrame1->MBoard.Insp2.SignalClear();	
	}


	SetTimer(300, 100, NULL);

//	DelRej();

}








void CTestBar::OnInletStripReset() 
{
	// TODO: Add your control notification handler code here

	pFrame1->IoInface.TestInput =_IPRE_DATA_RESET;
	SetTimer(0, 50, NULL);	
}

void CTestBar::OnOutletStripReset() 
{
	// TODO: Add your control notification handler code here

	pFrame1->IoInface.TestInput =_IFINAL_DATA_RESET;
	SetTimer(0, 50, NULL);	
}

void CTestBar::OnInletStripTestStart() 
{
//		pFrame1->IoInface.TestInput =_IPRE_TRAY_START;
//	SetTimer(0, 50, NULL);
//	pFrame1->bABoard = true;

// 	pFrame1->pErrShoot.ClearPreMsg();
// 	if(pFrame1->bABoard)
// 	{
// 		pFrame1->Board.Insp2.SignalClear();	
// 	}
// 	else
// 	{
// 		pFrame1->MBoard.Insp2.SignalClear();	
// 	}
//	SetTimer(200, 100, NULL);
// 	for ()
// 	{
// 		for()
// 		{
// 
// 		}
// 	}

/*

			m_PkgRow		= theApp.MarkPkg.PkgRow;
		m_PkgCol		= theApp.MarkPkg.PkgCol;
				m_TrayRowNum	= theApp.MarkPkg.TrayRowNum;
		m_TrayColNum	= theApp.MarkPkg.TrayColNum;


	char fname[255];
	char  szFilter[] = "Files (*.bmp)|*.bmp |Bmp Files (*.bmp)|*.bmp|All Files (*.*)|*.*||";
	//CSingulationApp *App=(CSingulationApp*)AfxGetApp();
	CFileDialog dlg(TRUE,"","*.bmp",OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
	if(dlg.DoModal()==IDOK){
		strcpy(fname,dlg.GetFileName());
		short ftype = FindFileType(fname);
		if(!ftype)return;
		if(ftype==12)
		{
           LoadImage(fname,1);
		   pImgScrnView2->GraphicReset();
		   pImgScrnView2->Invalidate();
		}
	}
*/
	int su = 0;
		for (int Row = 0 ; Row < (theApp.MarkPkg.TrayRowNum / theApp.MarkPkg.PkgRow); Row++)
		{
			for (int Col = 0 ; Col < (theApp.MarkPkg.TrayColNum / theApp.MarkPkg.PkgCol); Col++)
			{
				//////////////////////////////////////////////////////////////////////////
//				char fname[255];
				char  szFilter[] = "Files (*.bmp)|*.bmp |Bmp Files (*.bmp)|*.bmp|All Files (*.*)|*.*||";
				//CSingulationApp *App=(CSingulationApp*)AfxGetApp();
//				CFileDialog dlg(TRUE,"","*.bmp",OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
// 				if(dlg.DoModal()==IDOK){
// 					strcpy(fname,dlg.GetFileName());
// 					short ftype = FindFileType(fname);
// 					if(!ftype)return;
// 					if(ftype==12)
// 					{
// 					   LoadImage(fname,1);
// 					   pImgScrnView2->GraphicReset();
// 					   pImgScrnView2->Invalidate();
//					}
//				}

				//////////////////////////////////////////////////////////////////////////
				
				pFrame1->Board.Insp2.AutoRunProc(Col,Row);
			}
		}
// 		pFrame1->Board.Insp2.AutoRunProc(3,0);
}

void CTestBar::OnBtnServer() 
{
	CFtpDlg* pFtp = new CFtpDlg();
	pFtp->DoModal();
}

void CTestBar::OnButtonTest() 
{
	// TODO: Add your control notification handler code here
	pImgScrnView2->GraphicReset();

	if(pFrame1->bABoard)
	{
		memcpy(pFrame1->Board.Insp2.InspRealImg,pFrame1->Board.InspImg2,IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
	}
	else
	{
		memcpy(pFrame1->MBoard.Insp2.InspRealImg,pFrame1->MBoard.InspImg2,IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
	}
	
	pFrame1->EFind.ImageTransfer(1, IMAGE_X_SIZE2, IMAGE_Y_SIZE2, pFrame1->MBoard.Insp2.InspRealImg);
	
	pFrame1->MBoard.Insp2.InletInspection(0, 0);
	

/*
	CString strMsg;
	EMatch eMatch;
	eMatch.Load("c:\\100.mch");
	
	if( !eMatch.IsPatternLearnt() )
		AfxMessageBox("Learn fail");
	
	EGenericROI* eRoi;
	EImageBW8 eImg;
	eRoi = eMatch.CreatePatternCopy();
	
	int nWidth = eRoi->GetWidth();
	int nHeight = eRoi->GetHeight();
	eImg.SetSize(nWidth,nHeight);
	eImg.SetImagePtr(eRoi->GetImagePtr(0,0));
	eImg.Save("c:\\00.bmp",E_FILE_FORMAT_AUTO);


	if(pFrame1->AutoTeachDlg.m_ChkAutoTeach)
	{

		pImgScrnView1->GraphicReset();
		pFrame1->EFind.ImageTransfer(0, IMAGE_X_SIZE1, IMAGE_Y_SIZE1, pFrame1->Board.InspImg1);	
		pFrame1->TeachProc.MarkAreaAutoTeach();
	}
*/

/*

	pImgScrnView2->GraphicReset();
	pFrame1->EFind.ImageTransfer(1, IMAGE_X_SIZE2, IMAGE_Y_SIZE2, pFrame1->Board.InspImg2);	
	

	if( !pFrame1->Board.Insp2.InletInspection(0, 0) )
		pImgScrnView2->ResultDraw(false);
	else 
	{
		//pFrame1->Board.Insp2.InletAutoTeach();
	}
*/

/*
	CResultValue ResVal(0);		
	ResVal.SetInletRejImg(10);
	ResVal.SetOutletRejImg(10);
*/
/*
	CString strMsg;
	EMatch eMatch;
	eMatch.Load("c:\\100.mch");

	if( !eMatch.IsPatternLearnt() )
		AfxMessageBox("Learn fail");

	EGenericROI* eRoi;
	EImageBW8 eImg;
	eRoi = eMatch.CreatePatternCopy();

	int nWidth = eRoi->GetWidth();
	int nHeight = eRoi->GetHeight();
	eImg.SetSize(nWidth,nHeight);
	eImg.SetImagePtr(eRoi->GetImagePtr(0,0));
	eImg.Save("c:\\00.bmp",E_FILE_FORMAT_AUTO);
*/

}
