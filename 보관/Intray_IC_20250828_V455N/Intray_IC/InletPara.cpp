// InletPara.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "InletPara.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CInletPara dialog

extern CParaWindow* pParaWinDlg;

IMPLEMENT_DYNCREATE(CInletPara, CPropertyPage)		

CInletPara::CInletPara() : CPropertyPage(CInletPara::IDD)
{
	//{{AFX_DATA_INIT(CInletPara)
	m_InPkgColPitch = 0;
	m_InPkgRow = 0;
	m_InPkgRowPitch = 0;
	m_InShutStrip = 0;
	m_InPkgCol = 0;
	m_IdInspType = 0;
	m_IdCam = 0;
	m_InletCamOffsetValue = 0;
	m_LightType = -1;
	m_InDeviceType = -1;
	m_InletCamExposureValue = 0;
	m_InSelectMarkingUse = FALSE;
	//}}AFX_DATA_INIT

}

CInletPara::~CInletPara()
{

}

void CInletPara::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CInletPara)
	DDX_Control(pDX, IDC_INLET_EXPOSURE_SLIDER, m_InletExposureSlider);
	DDX_Control(pDX, IDC_INLET_OFFSET_SLIDER, m_InletOffsetSlider);
	DDX_Text(pDX, IDC_PKG_COL_PITCH, m_InPkgColPitch);
	DDV_MinMaxInt(pDX, m_InPkgColPitch, 0, 1000);
	DDX_Text(pDX, IDC_PKG_ROW, m_InPkgRow);
	DDV_MinMaxInt(pDX, m_InPkgRow, 0, 12);
	DDX_Text(pDX, IDC_PKG_ROW_PITCH, m_InPkgRowPitch);
	DDV_MinMaxInt(pDX, m_InPkgRowPitch, 0, 1000);
	DDX_Text(pDX, IDC_SHUT_STRIP, m_InShutStrip);
	DDV_MinMaxInt(pDX, m_InShutStrip, 0, 50);
	DDX_Text(pDX, IDC_PKG_COL, m_InPkgCol);
	DDV_MinMaxInt(pDX, m_InPkgCol, 0, 40);
	DDX_Text(pDX, IDC_INLET_CAM_OFFSET_VALUE, m_InletCamOffsetValue);
	DDV_MinMaxInt(pDX, m_InletCamOffsetValue, -500, 500);
	DDX_Radio(pDX, IDC_RADIO_LIGHT1, m_LightType);
	DDX_Radio(pDX, IDC_RADIO_DEVICETYPE1, m_InDeviceType);
	DDX_Text(pDX, IDC_INLET_CAM_EXPOSURE_VALUE, m_InletCamExposureValue);
	DDV_MinMaxInt(pDX, m_InletCamExposureValue, 100, 10000);
	DDX_Check(pDX, IDC_CHK_USE_SELECT_MARKING, m_InSelectMarkingUse);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CInletPara, CPropertyPage)
	//{{AFX_MSG_MAP(CInletPara)
	ON_WM_SYSCOMMAND()
	ON_NOTIFY(UDN_DELTAPOS, IDC_PKG_COL_SPIN, OnDeltaposPkgColSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_PKG_ROW_SPIN, OnDeltaposPkgRowSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_PKG_COL_PITCH_SPIN, OnDeltaposPkgColPitchSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_PKG_ROW_PITCH_SPIN, OnDeltaposPkgRowPitchSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SHUT_STRIP_SPIN, OnDeltaposShutStripSpin)
	ON_WM_TIMER()
	ON_NOTIFY(UDN_DELTAPOS, IDC_INLET_CAM_OFFSET_VALUE_SPIN, OnDeltaposInletCamOffsetValueSpin)
	ON_EN_CHANGE(IDC_INLET_CAM_OFFSET_VALUE, OnChangeInletCamOffsetValue)
	ON_WM_HSCROLL()
	ON_NOTIFY(UDN_DELTAPOS, IDC_INLET_CAM_EXPOSURE_VALUE_SPIN, OnDeltaposInletCamExposureValueSpin)
	ON_EN_CHANGE(IDC_INLET_CAM_EXPOSURE_VALUE, OnChangeInletCamExposureValue)
	ON_EN_CHANGE(IDC_PKG_COL, OnChangePkgCol)
	ON_EN_CHANGE(IDC_PKG_ROW, OnChangePkgRow)
	ON_EN_CHANGE(IDC_PKG_COL_PITCH, OnChangePkgColPitch)
	ON_EN_CHANGE(IDC_PKG_ROW_PITCH, OnChangePkgRowPitch)
	ON_EN_CHANGE(IDC_SHUT_STRIP, OnChangeShutStrip)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CInletPara message handlers

BEGIN_EVENTSINK_MAP(CInletPara, CPropertyPage)  
    //{{AFX_EVENTSINK_MAP(CInletPara)
	ON_EVENT(CInletPara, IDC_COMMANDBUTTON2, -600 /* Click */, OnClickSave, VTS_NONE)
	ON_EVENT(CInletPara, IDC_DEF_OPEN, -600 /* Click */, OnClickDefOpen, VTS_NONE)
	ON_EVENT(CInletPara, IDC_DEF_SAVE, -600 /* Click */, OnClickDefSave, VTS_NONE)
	ON_EVENT(CInletPara, IDC_COMMANDBUTTON3, -600 /* Click */, OnClickCommandbutton3, VTS_NONE)
	ON_EVENT(CInletPara, IDC_FMLABEL_HALF_LIGHT, -600 /* Click */, OnClickFmlabelHalfLight, VTS_NONE)
	ON_EVENT(CInletPara, IDC_FMLABEL_SQUARE_LIGHT, -600 /* Click */, OnClickFmlabelSquareLight, VTS_NONE)
	ON_EVENT(CInletPara, IDC_FMLABEL_DEVICETYPE1, -600 /* Click */, OnClickFmlabelDevicetype1, VTS_NONE)
	ON_EVENT(CInletPara, IDC_FMLABEL_DEVICETYPE2, -600 /* Click */, OnClickFmlabelDevicetype2, VTS_NONE)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()



BOOL CInletPara::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	// TODO: Add extra initialization here
	m_InPkgColPitch    = theApp.MarkPkg.InPkgPitchX;
	m_InPkgRowPitch    = theApp.MarkPkg.InPkgPitchY;
	m_InPkgCol         = theApp.MarkPkg.InPkgCol;
	m_InPkgRow         = theApp.MarkPkg.InPkgRow;
	m_InShutStrip      = theApp.MarkPkg.InShutNum;
		
    m_InletCamExposureValue =theApp.MarkPkg.InCamExposureValue;
    m_InSelectMarkingUse   =theApp.MarkPkg.InSelectMarkingUse;
	
	m_InletOffsetSlider.SetRange(-500, 500);
    for(int i=-500; i<=500; i+=50)
	{
		m_InletOffsetSlider.SetTic(i);
	}
	if((theApp.MarkPkg.InCamOffsetValue < 50) && (theApp.MarkPkg.InCamOffsetValue >= 0))
	{
		m_InletOffsetSlider.SetPos(10);    
	}
	else    m_InletOffsetSlider.SetPos(theApp.MarkPkg.InCamOffsetValue);

	m_InletCamOffsetValue =theApp.MarkPkg.InCamOffsetValue;       //Inlet Camera Offset Value 
	if(pFrame1->bABoard)
	{
		pFrame1->Board.SetOffsetValue(1, theApp.MarkPkg.InCamOffsetValue);		
	}
	else
	{
		pFrame1->MBoard.SetOffsetValue(1, theApp.MarkPkg.InCamOffsetValue);	
	}



	// 함수명이 Offset으로 되어 있어 수정 
	m_InletExposureSlider.SetRange(100, 10000);
    for(i=100; i<=10000; i+=200)
	{
		m_InletExposureSlider.SetTic(i);
	}
	if(m_InletCamExposureValue < 100)
		theApp.MarkPkg.InCamExposureValue = 1000;

	m_InletExposureSlider.SetPos(theApp.MarkPkg.InCamExposureValue);

	m_InletCamExposureValue =theApp.MarkPkg.InCamExposureValue;       //Inlet Camera Offset Value 
	if(pFrame1->bABoard)
	{
		pFrame1->Board.SetExposure(1, theApp.MarkPkg.InCamExposureValue);		
	}
	else
	{
		pFrame1->MBoard.SetExposure(1, theApp.MarkPkg.InCamExposureValue);		
	}

	
	m_LightType = theApp.MarkPkg.InletLightType;
	m_InDeviceType = theApp.MarkPkg.InletDeviceType;

	UpdateData(false);
    
	SetTimer(1, 1000, NULL);
	
	if(pFrame1->nOperationLevel > 0)
	{
		GetDlgItem(IDC_DEF_OPEN)->EnableWindow(true);
		GetDlgItem(IDC_DEF_SAVE)->EnableWindow(true);
	}
	else
	{
        GetDlgItem(IDC_DEF_OPEN)->EnableWindow(false);
		GetDlgItem(IDC_DEF_SAVE)->EnableWindow(false);
	}
	
	return TRUE;  // return TRUE unless you set the focus to a control

}


//Save Parameter 
void CInletPara::OnClickSave() 
{
	// TODO: Add your control notification handler ;code here
	UpdateData(true);

	//Strip Information 
	theApp.MarkPkg.InPkgPitchX =m_InPkgColPitch;
	theApp.MarkPkg.InPkgPitchY =m_InPkgRowPitch;
	theApp.MarkPkg.InPkgCol    =m_InPkgCol;
	theApp.MarkPkg.InPkgRow    =m_InPkgRow;
	theApp.MarkPkg.InShutNum   =m_InShutStrip;
    theApp.MarkPkg.InSelectMarkingUse=m_InSelectMarkingUse ;
	
	// 자재 재질이 달라서 조명을 밝기를 하나로 통일할 수 없어서 사용 
	theApp.MarkPkg.InCamOffsetValue   =m_InletCamOffsetValue;       //Inlet Camera Offset Value 
	
	if(pFrame1->bABoard)
	{
		pFrame1->Board.SetOffsetValue(1, theApp.MarkPkg.InCamOffsetValue);	
	}
	else
	{
		pFrame1->MBoard.SetOffsetValue(1, theApp.MarkPkg.InCamOffsetValue);
	}
	

	// 함수명이 Offset으로 되어 있어서 수정  
	theApp.MarkPkg.InCamExposureValue   =m_InletCamExposureValue;       //Inlet Camera Offset Value 
	if(pFrame1->bABoard)
	{
		pFrame1->Board.SetExposure(1, theApp.MarkPkg.InCamExposureValue);
	}
	else
	{
		pFrame1->MBoard.SetExposure(1, theApp.MarkPkg.InCamExposureValue);
	}
	
	
	theApp.MarkPkg.InletLightType = m_LightType;
	if(theApp.MarkPkg.InletLightType==0)
		pFrame1->pio.SignalOutput(_OIN_TOP_LIGHT);
	else
		pFrame1->pio.SignalOutput(_OIN_BOT_LIGHT);
	
	theApp.MarkPkg.InletDeviceType = m_InDeviceType;
	


}


void CInletPara::OnSysCommand(UINT nID, LPARAM lParam) 
{
	// TODO: Add your message handler code here and/or call default
	if(nID == SC_CLOSE)
	{
		DestroyWindow();

		return;
	}

	CPropertyPage::OnSysCommand(nID, lParam);
}


void CInletPara::OnClickDefOpen() 
{
	// TODO: Add your control notification handler code here
	CString filepath;
	char    buf[300];
  
	filepath  ="C:\\Hitvwork\\Data\\Def";
    filepath +=Wconfig.RecentFile.operator LPCTSTR();
	
	//if(AfxMessageBox("정말로 Default File을 여시겠읍니까?",MB_YESNO)==IDYES)
	if(AfxMessageBox("Are you sure ! You wannt to open the Default File?", MB_YESNO) == IDYES)
	{
		LMARK_PKG_INFO* pDefData =new LMARK_PKG_INFO;
		if(pFrame1->pParaSheet->DefaultDataOpen(pDefData))
		{
		   sprintf(buf,"File Open Ok<%s>", filepath);
	       AfxMessageBox(buf);
		}
		else
		{
           sprintf(buf,"File Open Fail<%s>", filepath);
	       AfxMessageBox(buf);
		}
		
		m_InPkgColPitch    =pDefData->InPkgPitchX;
		m_InPkgRowPitch    =pDefData->InPkgPitchY;
		m_InPkgCol         =pDefData->InPkgCol;
		m_InPkgRow         =pDefData->InPkgRow;
		m_InShutStrip      =pDefData->InShutNum;


		m_InletCamOffsetValue =pDefData->InCamOffsetValue;
		UpdateData(false);
		
		if(pDefData != NULL)
		{
			delete pDefData;
			pDefData =NULL;
		}
	}
}

void CInletPara::OnClickDefSave() 
{
	// TODO: Add your control notification handler code here
	OnClickSave();
	
	LMARK_PKG_INFO* pDefData =new LMARK_PKG_INFO;

    pFrame1->pParaSheet->DefaultDataOpen(pDefData);
	
	pDefData->InPkgPitchX	  =m_InPkgColPitch;
	pDefData->InPkgPitchY	  =m_InPkgRowPitch;
    pDefData->InPkgCol		  =m_InPkgCol;
    pDefData->InPkgRow		  =m_InPkgRow;
    pDefData->InShutNum       =m_InShutStrip;

	//Inlet Functions 
/*	pDefData->InUsePatternMatch =m_chkUsePatternMatch;        //Use Pattern Match 
	pDefData->TolInMatchRatio   =m_InMatchRatio;              

	pDefData->InUsePkgSize	 =m_chkUsePackageSizeCheck;    //Use Package Size 
	pDefData->TolInPkgSizeDx =m_InPackageSizeDX;			
	pDefData->TolInPkgSizeDy =m_InPackageSizeDY;			

	pDefData->InUsePixelSumRatio =m_chkUsePixelSumRatio;		//Use Pixel Sum Ratio 
	pDefData->InCheckLevel		 =m_rdoCheckLevel;				
	pDefData->InThresholdValue   =m_InThresholdValue;			
	pDefData->TolInPixelSumRatio =m_InPixelSumRatio;	
	*/
	pDefData->InCamOffsetValue   =m_InletCamOffsetValue;
	
	pFrame1->pParaSheet->DefaultDataSave(pDefData);
	
	if(pDefData != NULL)
	{
		delete pDefData;
		pDefData =NULL;
	}

}

void CInletPara::OnDeltaposPkgColSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_PKG_COL,this);
	*pResult = 0;
}

void CInletPara::OnDeltaposPkgRowSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_PKG_ROW,this);
	*pResult = 0;
}

void CInletPara::OnDeltaposPkgColPitchSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_PKG_COL_PITCH,this);
	*pResult = 0;
}

void CInletPara::OnDeltaposPkgRowPitchSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_PKG_ROW_PITCH,this);
	*pResult = 0;
}

void CInletPara::OnDeltaposShutStripSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_SHUT_STRIP,this);
	*pResult = 0;
}


void CInletPara::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
    if(nIDEvent == 1)    
	{
		if(pFrame1->nOperationLevel > 0)    //Engineer Level 이상에서는 Default 파라메타를 사용할 수 있다. 
		{
			GetDlgItem(IDC_DEF_OPEN)->EnableWindow(true);
			GetDlgItem(IDC_DEF_SAVE)->EnableWindow(true);
		}
		else
		{
			GetDlgItem(IDC_DEF_OPEN)->EnableWindow(false);
			GetDlgItem(IDC_DEF_SAVE)->EnableWindow(false);
		}
	}
	CPropertyPage::OnTimer(nIDEvent);
}

void CInletPara::OnDeltaposInletCamOffsetValueSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc2(pNMUpDown, IDC_INLET_CAM_OFFSET_VALUE, this,-500,500);
	m_InletOffsetSlider.SetPos(m_InletCamOffsetValue);   //사용자 편의 위해 사용 
	UpdateData(false);
	*pResult = 0;
}

void CInletPara::OnClickCommandbutton3() 
{
	// TODO: Add your control notification handler code here
	DestroyWindow();    //    창을 닫기 위해 
	if(pFrame1->pParaSheet != NULL)
	{
		delete pFrame1->pParaSheet;
		pFrame1->pParaSheet =NULL;
	}
}

void CInletPara::OnChangeInletCamOffsetValue() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	theApp.MarkPkg.InCamOffsetValue =m_InletCamOffsetValue;
	m_InletOffsetSlider.SetPos(m_InletCamOffsetValue);
	
}


//사용자 편의를 위해서 사용 
void CInletPara::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	// TODO: Add your message handler code here and/or call default
	if((CSliderCtrl*)pScrollBar == &m_InletOffsetSlider)
	{
		switch(nSBCode)
		{
		case SB_LINELEFT:
			if(m_InletCamOffsetValue >= -490)
				m_InletCamOffsetValue -=10;
			else
				m_InletCamOffsetValue  =0; 
			break;
			
		case SB_LINERIGHT:
			if(m_InletCamOffsetValue <= 490) 
				m_InletCamOffsetValue +=10;
			else
				m_InletCamOffsetValue  =500;
			break;
			
		case SB_PAGELEFT:
			if(m_InletCamOffsetValue >= -490) 
				m_InletCamOffsetValue -=10;
			else
				m_InletCamOffsetValue  =0;
			break;
			
		case SB_PAGERIGHT:
			if(m_InletCamOffsetValue <= 490) 
				m_InletCamOffsetValue +=10;
			else
				m_InletCamOffsetValue =500;
			break;
			
		case SB_THUMBTRACK:
			m_InletCamOffsetValue =nPos;
			break;
			
		default:
			break;			
		}
		
		UpdateData(false);
	
		//UpdateData(true);
		//m_InletOffsetSlider.SetPos(m_InletCamOffsetValue);
	}
	else if((CSliderCtrl*)pScrollBar == &m_InletExposureSlider)
	{
		switch(nSBCode)
		{
		case SB_LINELEFT:
			if(m_InletCamExposureValue >= -490)
				m_InletCamExposureValue -=10;
			else
				m_InletCamExposureValue  =0; 
			break;
			
		case SB_LINERIGHT:
			if(m_InletCamExposureValue <= 490) 
				m_InletCamExposureValue +=10;
			else
				m_InletCamExposureValue  =500;
			break;
			
		case SB_PAGELEFT:
			if(m_InletCamExposureValue >= -490) 
				m_InletCamExposureValue -=10;
			else
				m_InletCamExposureValue  =0;
			break;
			
		case SB_PAGERIGHT:
			if(m_InletCamExposureValue <= 490) 
				m_InletCamExposureValue +=10;
			else
				m_InletCamExposureValue =500;
			break;
			
		case SB_THUMBTRACK:
			m_InletCamExposureValue =nPos;
			break;
			
		default:
			break;			
		}
		
		UpdateData(false);

	}
	

	CPropertyPage::OnHScroll(nSBCode, nPos, pScrollBar);
}


void CInletPara::OnClickFmlabelHalfLight() 
{
	// TODO: Add your control notification handler code here
	m_LightType=0;
	UpdateData(false);
//	SetDlgItemInt(IDC_RADIO_LIGHT1,1,false);
	
}

void CInletPara::OnClickFmlabelSquareLight() 
{
	// TODO: Add your control notification handler code here
	m_LightType=1;
	UpdateData(false);
	//SetDlgItemInt(IDC_RADIO_LIGHT1,FALSE,false);
	
}

void CInletPara::OnClickFmlabelDevicetype1() 
{
	// TODO: Add your control notification handler code here
	m_InDeviceType =0;
	m_LightType =0;
	UpdateData(false);
//	GetDlgItem(IDC_LABEL_TRAY_COL)->EnableWindow(FALSE);
//	GetDlgItem(IDC_LABEL_TRAY_ROW)->EnableWindow(FALSE);
//	GetDlgItem(IDC_TRAY_COL_NUM)->EnableWindow(FALSE);
//	GetDlgItem(IDC_TRAY_ROW_NUM)->EnableWindow(FALSE);
//	GetDlgItem(IDC_TRAY_COL_PITCH_SPIN)->EnableWindow(FALSE);
//	GetDlgItem(IDC_TRAY_ROW_PITCH_SPIN)->EnableWindow(FALSE);

	
		

}

void CInletPara::OnClickFmlabelDevicetype2() 
{
	// TODO: Add your control notification handler code here
	m_InDeviceType =1;
	m_LightType =1;
	UpdateData(false);
//	GetDlgItem(IDC_LABEL_TRAY_COL)->EnableWindow(TRUE);
//	GetDlgItem(IDC_LABEL_TRAY_ROW)->EnableWindow(TRUE);
//	GetDlgItem(IDC_TRAY_COL_NUM)->EnableWindow(TRUE);
//	GetDlgItem(IDC_TRAY_ROW_NUM)->EnableWindow(TRUE);
//	GetDlgItem(IDC_TRAY_COL_PITCH_SPIN)->EnableWindow(TRUE);
//	GetDlgItem(IDC_TRAY_ROW_PITCH_SPIN)->EnableWindow(TRUE);

}

void CInletPara::OnDeltaposTrayColPitchSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_TRAY_COL_NUM,this);
	*pResult = 0;
}

void CInletPara::OnDeltaposTrayRowPitchSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_TRAY_ROW_NUM,this);
	*pResult = 0;
}

void CInletPara::OnDeltaposInletCamExposureValueSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc2(pNMUpDown, IDC_INLET_CAM_EXPOSURE_VALUE, this,100,1000);
	
	m_InletExposureSlider.SetPos(m_InletCamExposureValue);   //사용자 편의 위해 사용 
	UpdateData(false);
	
	*pResult = 0;
}

void CInletPara::OnChangeInletCamExposureValue() 
{
	UpdateData(true);
	if(m_InletCamExposureValue<100)
	{
		m_InletCamExposureValue=100;
		UpdateData(false);
//		GetDlgItem(IDC_INLET_CAM_EXPOSURE_VALUE)->SetDlgItemInt(IDC_INLET_CAM_EXPOSURE_VALUE,100,FALSE);
//		GetDlgItem(IDC_INLET_CAM_EXPOSURE_VALUE)->Invalidate(true);
	}
	theApp.MarkPkg.InCamExposureValue =m_InletCamExposureValue;
	m_InletExposureSlider.SetPos(m_InletCamExposureValue);
	
}

void CInletPara::OnChangePkgCol() 
{
	UpdateData(true);
	
}

void CInletPara::OnChangePkgRow() 
{
	UpdateData(true);
	
}

void CInletPara::OnChangePkgColPitch() 
{
	UpdateData(true);
}

void CInletPara::OnChangePkgRowPitch() 
{
	UpdateData(true);
	
}

void CInletPara::OnChangeShutStrip() 
{
	UpdateData(true);
}


