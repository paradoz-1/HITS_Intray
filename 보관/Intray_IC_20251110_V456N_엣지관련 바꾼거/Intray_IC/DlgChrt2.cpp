// DlgChrt1.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "DlgChrt2.h"

extern int ex_LotCol;
extern int ex_LotRow;


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgChrt2 dialog
CDlgChrt2::CDlgChrt2(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgChrt2::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgChrt2)
	//}}AFX_DATA_INIT
	OldShutNum=0;
	NowShutNum=0;
	m_hBrush = ::CreateSolidBrush(RGB(255,216,216));
	bInit=false;
	NowColNum=OldColNum=0;
	NowRowNum=OldRowNum=0;
	OneNight = 0;
}


void CDlgChrt2::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgChrt2)
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgChrt2, CDialog)
	//{{AFX_MSG_MAP(CDlgChrt2)
	ON_WM_TIMER()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_CTLCOLOR()
	ON_WM_SIZING()
	ON_WM_SIZE()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgChrt2 message handlers

BOOL CDlgChrt2::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
    int sx,sy,dx,dy;
	sx=Wconfig.InResChart.left;
	sy=Wconfig.InResChart.top;

	dx = Wconfig.InResChart.right-Wconfig.InResChart.left;
	dy = Wconfig.InResChart.bottom-Wconfig.InResChart.top;

	if((dx)<30) { sx=50;sy=50; dx=200; dy=200; }
	SetWindowPos(NULL,sx,sy,dx,dy,SWP_SHOWWINDOW);

    CRect r;
	GetClientRect(r);
	WRect=r;
	
	m_ClickBox1.Cam=1;
	//m_ClickBox1.Create(this,CRect(r.Width()/2.5+50,25,r.Width()/3.5,40),1,1,theApp.BallInfo.ShutNum[0][0]);	//Front QC
	m_ClickBox1.Create(this,CRect(1,5,r.Width(),r.Height()),1,1,1);	//Front QC
 	m_ClickBox1.Reset();
    OldChrtRect =r;
   
	
	
	/*
	//c_frontqc.SetFontBold(true);
	//c_frontqc.SetFontSize(12);
	m_FrQcErr.SetFontBold(true);
	m_FrQcErr.SetFontSize(12);
	m_FrQcErr.SetTextColor(F_LIGHTRED);
	m_FrQcErr.SetBkColor(F_BLACK);
	
    m_FrQcErr.MoveWindow(10,6,100,16,true);

	//c_frontqc.MoveWindow(25,20,50,50,true);
	//c_bigtool.MoveWindow(25,20,50,50,true);

	//c_frontqc.MoveWindow(10,20,50,50,true);
	*/
	SetTimer(0,500,NULL);
	bInit=true;
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CDlgChrt2::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	 if(pMsg->wParam ==VK_ESCAPE || pMsg->wParam ==VK_RETURN) return true;
	 if(GetKeyState(VK_MENU) <0) if(pMsg->wParam == VK_F4) return TRUE;
	    return CDialog::PreTranslateMessage(pMsg);	

	return CDialog::PreTranslateMessage(pMsg);
}


void CDlgChrt2::SetChkButDisable(bool bEnable)
{

	//  GetDlgItem(IDC_CHK_RESTORE_IMAGE)->EnableWindow(bEnable);

}


CDlgChrt2::~CDlgChrt2()
{
//	AfxMessageBox("CDlgChrt2");
   m_font.DeleteObject();
}
extern CString ex_DeviceChange;
extern int ex_LotCol;
extern int ex_LotRow;
extern int m_nFocusold ;
void CDlgChrt2::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	
    CRect r;


	if(nIDEvent==0)
	{

        GetClientRect(r);
		

		if(pFrame1->FileManager.m_bDeviceNOt == FALSE)
		{
			if((ex_LotCol != theApp.MarkPkg.TrayColNum) || (ex_LotRow != theApp.MarkPkg.TrayRowNum))
			{
				OneNight++;
				if((OneNight%2) == 0)
				{
					pFrame1->AutoTeachDlg.m_Chk_Product.ShowWindow(TRUE);
				}
				else
				{
					pFrame1->AutoTeachDlg.m_Chk_Product.ShowWindow(FALSE);
				}
				
				
			}
			else 
			{
				pFrame1->AutoTeachDlg.m_Chk_Product.ShowWindow(FALSE);
				OneNight = 0;
			}
		}

		
		NowColNum =theApp.MarkPkg.TrayColNum;
		NowRowNum =theApp.MarkPkg.TrayRowNum;
		if(NowColNum!=OldColNum || NowRowNum!=OldRowNum)
		{
			m_ClickBox1.ReCreate(CRect(1,5,r.Width(),r.Height()),
				theApp.MarkPkg.TrayColNum,
				theApp.MarkPkg.TrayRowNum,
				1);
			m_ClickBox1.Cam=1;
			m_ClickBox1.Reset();
			OldColNum=theApp.MarkPkg.TrayColNum;
			OldRowNum=theApp.MarkPkg.TrayRowNum;
		}
		
		
	}
	CDialog::OnTimer(nIDEvent);
}

void CDlgChrt2::ErrReset(int CamNo)
{
  //if(CamNo==0)
//	  m_FrQcErr.SetText("");
  /*else if(CamNo==1)
	  m_SToolErr.SetText("");
  else if(CamNo==2)
	  m_ReQcErr.SetText("");
  else if(CamNo==3)
	  m_BToolErr.SetText("");*/

}

void CDlgChrt2::SetError(int CamNo,CString strerr)
{
  //if(CamNo==0)
//	  m_FrQcErr.SetText(strerr);
  /*else if(CamNo==1)
	  m_SToolErr.SetText(strerr);
  else if(CamNo==2)
	  m_ReQcErr.SetText(strerr);
  else if(CamNo==3)
	  m_BToolErr.SetText(strerr);*/
}

/*
void CDlgChrt2::OnChkSmallSpank() 
{
	// TODO: Add your control notification handler code here
	//UpdateData(true);
	
}
*/
void CDlgChrt2::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	


	
	CDialog::OnLButtonDblClk(nFlags, point);
}

HBRUSH CDlgChrt2::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here
	
	// TODO: Return a different brush if the default is not desired
	return hbr;
}


void CDlgChrt2::OnSizing(UINT fwSide, LPRECT pRect) 
{
	CDialog::OnSizing(fwSide, pRect);
    

}

void CDlgChrt2::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
	
	// TODO: Add your message handler code here
	if(bInit)
	{
		
		CRect r;
		GetClientRect(r);
		WRect=r;
		
		if(OldChrtRect.Width() !=r.Width() || OldChrtRect.Height() !=r.Height())
		{
			if(abs(OldChrtRect.Width()-r.Width())>10|| abs(OldChrtRect.Height() -r.Height())>10)
			{
					m_ClickBox1.ReCreate(CRect(1,5,r.Width(),r.Height()),
						theApp.MarkPkg.TrayColNum,
						theApp.MarkPkg.TrayRowNum,
						1);
					
					OldChrtRect=r;
			}
		}
	}
}

void CDlgChrt2::OnDestroy() 
{
	CDialog::OnDestroy();
	
	// TODO: Add your message handler code here
	CRect rect;
	GetWindowRect(rect);
	Wconfig.InResChart.left = rect.left;
	Wconfig.InResChart.top = rect.top;
	Wconfig.InResChart.right = rect.right;
	Wconfig.InResChart.bottom = rect.bottom;	
}

void CDlgChrt2::SetError(int Col, int Row, int ShutCnt,int type)
{

	m_ClickBox1.setkind(ShutCnt,Col,Row,type);
}

void CDlgChrt2::SetError(int Cnt,int type)
{

	m_ClickBox1.setkind(Cnt,type);
}



void CDlgChrt2::Reset()
{
    m_ClickBox1.Reset();
}

