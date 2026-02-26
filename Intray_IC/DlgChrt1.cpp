// DlgChrt1.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "DlgChrt1.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgChrt1 dialog
CDlgChrt1::CDlgChrt1(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgChrt1::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgChrt1)
	//}}AFX_DATA_INIT
	OldShutNum=0;
	NowShutNum=0;
	m_hBrush = ::CreateSolidBrush(RGB(255,216,216));
	bInit=false;
	NowColNum=OldColNum=0;
	NowRowNum=OldRowNum=0;
}


void CDlgChrt1::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgChrt1)
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgChrt1, CDialog)
	//{{AFX_MSG_MAP(CDlgChrt1)
	ON_WM_TIMER()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_CTLCOLOR()
	ON_WM_SIZING()
	ON_WM_SIZE()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgChrt1 message handlers

BOOL CDlgChrt1::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here

    int sx,sy,dx,dy;
	sx=Wconfig.OutResChart.left;
	sy=Wconfig.OutResChart.top;

	dx = Wconfig.OutResChart.right-Wconfig.OutResChart.left;
	dy = Wconfig.OutResChart.bottom-Wconfig.OutResChart.top;

	if((dx)<30) { sx=50;sy=50; dx=200; dy=200; }
	SetWindowPos(NULL,sx,sy,dx,dy,SWP_SHOWWINDOW);
	
    CRect r;
	GetClientRect(r);
	WRect=r;
	
	m_ClickBox1.Cam=0;
	//m_ClickBox1.Create(this,CRect(r.Width()/2.5+50,25,r.Width()/3.5,40),1,1,theApp.BallInfo.ShutNum[0][0]);	//Front QC
	m_ClickBox1.Create(this,CRect(1,5,r.Width(),r.Height()),1,1,1);	//Front QC
 	m_ClickBox1.Reset();		//?? 수현 수정 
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
	;*/
	SetTimer(0,500,NULL);
	bInit=true;
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CDlgChrt1::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	 if(pMsg->wParam ==VK_ESCAPE || pMsg->wParam ==VK_RETURN) return true;
	 if(GetKeyState(VK_MENU) <0) if(pMsg->wParam == VK_F4) return TRUE;
	    return CDialog::PreTranslateMessage(pMsg);	

	return CDialog::PreTranslateMessage(pMsg);
}


void CDlgChrt1::SetChkButDisable(bool bEnable)
{
}

CDlgChrt1::~CDlgChrt1()
{
//	AfxMessageBox("CDlgChrt1");
   m_font.DeleteObject();
}

void CDlgChrt1::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	
    CRect r;
	//r=WRect;//GetClientRect(r);
	if(nIDEvent==0)
	{
		
        GetClientRect(r);
		
	
		NowColNum =theApp.MarkPkg.TrayColNum;
		NowRowNum =theApp.MarkPkg.TrayRowNum;
		if(NowColNum!=OldColNum || NowRowNum!=OldRowNum)
		{
			m_ClickBox1.Chart1ReCreate(CRect(1,5,r.Width(),r.Height()),
				theApp.MarkPkg.TrayColNum,
				theApp.MarkPkg.TrayRowNum,
				1);
			m_ClickBox1.Cam=0;
			m_ClickBox1.Reset();
			OldColNum=theApp.MarkPkg.TrayColNum;
			OldRowNum=theApp.MarkPkg.TrayRowNum;
		}
		
	}

	CDialog::OnTimer(nIDEvent);
}

void CDlgChrt1::ErrReset(int CamNo)
{
  /*else if(CamNo==1)
	  m_SToolErr.SetText("");
  else if(CamNo==2)
	  m_ReQcErr.SetText("");
  else if(CamNo==3)
	  m_BToolErr.SetText("");*/

}

void CDlgChrt1::SetError(int CamNo,CString strerr)
{
 // if(CamNo==0)
//	  m_FrQcErr.SetText(strerr);
  /*else if(CamNo==1)
	  m_SToolErr.SetText(strerr);
  else if(CamNo==2)
	  m_ReQcErr.SetText(strerr);
  else if(CamNo==3)
	  m_BToolErr.SetText(strerr);*/
}

/*
void CDlgChrt1::OnChkSmallSpank() 
{
	// TODO: Add your control notification handler code here
	//UpdateData(true);
	
}
*/
void CDlgChrt1::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default

	return;


	
	CDialog::OnLButtonDblClk(nFlags, point);
}

HBRUSH CDlgChrt1::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here
	
	// TODO: Return a different brush if the default is not desired
	return hbr;
}


void CDlgChrt1::OnSizing(UINT fwSide, LPRECT pRect) 
{
	CDialog::OnSizing(fwSide, pRect);
    

}

void CDlgChrt1::OnSize(UINT nType, int cx, int cy) 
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
				m_ClickBox1.Chart1ReCreate(CRect(1,5,r.Width(),r.Height()),
				theApp.MarkPkg.TrayColNum,
				theApp.MarkPkg.TrayRowNum,
				1);
						

				OldChrtRect=r;
			}
		}
	}
}

void CDlgChrt1::OnDestroy() 
{
	CDialog::OnDestroy();
	
	// TODO: Add your message handler code here
	CRect rect;
	GetWindowRect(rect);
	Wconfig.OutResChart.left = rect.left;
	Wconfig.OutResChart.top = rect.top;
	Wconfig.OutResChart.right = rect.right;
	Wconfig.OutResChart.bottom = rect.bottom;	
}

//????
void CDlgChrt1::SetError(int Col, int Row, int ShutCnt,int type)
{
	m_ClickBox1.setkind(ShutCnt, Col, Row, type);
}


void CDlgChrt1::Reset()
{
     m_ClickBox1.Reset();
}
