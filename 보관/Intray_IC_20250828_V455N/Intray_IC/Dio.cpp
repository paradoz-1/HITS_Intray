// Dio.cpp : implementation file
//

#include "stdafx.h"
#include "HITS.h"
#include "dio.h"
#include "Piofunc.h"
#include "MainFrm.h"
#include "HITSDoc.h"
#include "HITSView.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// procount dialog
#include "Config.h"
extern CHITSView* pView1;
//CInspChart Chart;

/////////////////////////////////////////////////////////////////////////////
// procount message handlers
bool m_Out[32];

/////////////////////////////////////////////////////////////////////////////
// CDio dialog
extern _WCONFIG Wconfig;
CDio::CDio(CWnd* pParent /*=NULL*/)
	: CDialog(CDio::IDD, pParent)
{
	
//	m_brush.CreateSolidBrush(F_WHITE);
	//{{AFX_DATA_INIT(CDio)
	//}}AFX_DATA_INIT
	InitialWidth=0;
}


void CDio::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDio)
	DDX_Control(pDX, IDC_SDIO_OUT2_ADD, c_DioOut2Add);
	DDX_Control(pDX, IDC_SDIO_IN2_ADD, c_DioIn2Add);
	DDX_Control(pDX, IDC_MSFLEXGRID1, m_grid);
	//}}AFX_DATA_MAP
	
	for(int i=0; i<16;i++){
	    DDX_Control(pDX, IDC_BUT_IN1+i, c_inbut[i]);  
	    DDX_Control(pDX, IDC_BUT_OUT1+i, c_outbut[i]);
	    DDX_Control(pDX, IDC_BUT_IN17+i, c_inbut[i+16]);  
	    DDX_Control(pDX, IDC_BUT_OUT17+i, c_outbut[i+16]);
	}

}

BEGIN_MESSAGE_MAP(CDio, CDialog)
	ON_WM_CONTEXTMENU()
	//{{AFX_MSG_MAP(CDio)
	ON_WM_PAINT()
	ON_WM_TIMER()
	ON_WM_SYSCOMMAND()
	ON_WM_CLOSE()
	ON_WM_DESTROY()
	ON_WM_WINDOWPOSCHANGED()
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_DESC_SHOW, OnDescShow)
	//}}AFX_MSG_MAP
	ON_CONTROL_RANGE(BN_CLICKED,IDC_BUT_OUT1,IDC_BUT_OUT32,OnOutbClick)
END_MESSAGE_MAP()

#define xwidth 45
#define f_size 16

BOOL CDio::OnInitDialog() 
{
	CDialog::OnInitDialog();

	// LoadBitmap 버튼의 3번째 인자값이 버튼에 Focus가 잡혀있을 때이므로 
	// 버튼의 Up, Down의 효과를 줄 수 있다. 
	CRect r;

	//SetWindowPos(NULL,20,20,265,115,SWP_SHOWWINDOW);
	SetWindowPos(NULL,20,20,460,340,SWP_SHOWWINDOW);
    GetWindowRect(r);
	sx=r.left; sy=r.top; dx=r.right-r.left; dy=r.bottom-r.top;
    InitialWidth=dx;
	GridInitial();

	// TODO: Add extra initialization here
	for( int i=0; i<32; i++)m_Out[i]=false;
	SetTimer(1,10,NULL);
	
	bInitial=true;
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

union IOP
{
	unsigned char BYTE;
	struct 
	{
		unsigned b0:1;
		unsigned b1:1;
		unsigned b2:1;
		unsigned b3:1;
		unsigned b4:1;
		unsigned b5:1;
		unsigned b6:1;
		unsigned b7:1;
	}iob;
}Inp,Inp1,Inp2,Inp3,Outp,Outp1,Outp2,Outp3;

void CDio::OutP()
{
	//Piofunc pio;
	Outp.iob.b0=m_Out[0];
	Outp.iob.b1=m_Out[1];
	Outp.iob.b2=m_Out[2];
	Outp.iob.b3=m_Out[3];
	Outp.iob.b4=m_Out[4];
	Outp.iob.b5=m_Out[5];
	Outp.iob.b6=m_Out[6];
	Outp.iob.b7=m_Out[7];

	Outp1.iob.b0=m_Out[8];
	Outp1.iob.b1=m_Out[9];
	Outp1.iob.b2=m_Out[10];
	Outp1.iob.b3=m_Out[11];
	Outp1.iob.b4=m_Out[12];
	Outp1.iob.b5=m_Out[13];
	Outp1.iob.b6=m_Out[14];
	Outp1.iob.b7=m_Out[15];

	Outp2.iob.b0=m_Out[16];
	Outp2.iob.b1=m_Out[17];
	Outp2.iob.b2=m_Out[18];
	Outp2.iob.b3=m_Out[19];
	Outp2.iob.b4=m_Out[20];
	Outp2.iob.b5=m_Out[21];
	Outp2.iob.b6=m_Out[22];
	Outp2.iob.b7=m_Out[23];

	Outp3.iob.b0=m_Out[24];
	Outp3.iob.b1=m_Out[25];
	Outp3.iob.b2=m_Out[26];
	Outp3.iob.b3=m_Out[27];
	Outp3.iob.b4=m_Out[28];
	Outp3.iob.b5=m_Out[29];
	Outp3.iob.b6=m_Out[30];
	Outp3.iob.b7=m_Out[31];

	pFrame1->pio.ManOutsig(Outp.BYTE,Outp1.BYTE,Outp2.BYTE,Outp3.BYTE);

}


void CDio::OnOutbClick(UINT Id)
{
	// TODO: Add your control notification handler code here
	
    if(pFrame1->nOperationLevel==0  || pFrame1->nOperationLevel==1)
	{
       if(pFrame1->AutoProc.GetFinAutoMode() || pFrame1->AutoProc.GetPreAutoMode())	return;
	}
	
	IoRead();
	int i=Id - IDC_BUT_OUT1;
	if(m_Out[i] == FALSE) // Down시 
	{
	    c_outbut[i].SetBtnColor(F_LIGHTRED);   
		m_Out[i] = TRUE;
	}
	else // Up시 
	{
		c_outbut[i].SetBtnColor(F_BLUE);   
		m_Out[i] = FALSE;
	}

	OutP();
}


void CDio::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here
	//Piofunc pio;
	pFrame1->pio.IoRet(&Inv,&Inv1,&Inv2,&Inv3,&Outv,&Outv1,&Outv2,&Outv3);
	//char buf[30];
	int i;
	// TODO: Add your message handler code here
	for( i=0; i<8;i++)
	{
		if(Inv & 0x01){  // LED ON
	        c_inbut[i].SetBtnColor(F_LIGHTRED);   
		}
		else{ // LED OFF
		    c_inbut[i].SetBtnColor(F_BLUE);
		}
		Inv >>=1;
	}
	

    for( i=8; i<16;i++)
		 {
			 if(Inv1 & 0x01){  // LED OFF
			    c_inbut[i].SetBtnColor(F_LIGHTRED);   
			 }
			 else{ // LED ON
			    c_inbut[i].SetBtnColor(F_BLUE);   
			 }
			Inv1 >>=1;
		 }
    /*for( i=16; i<24;i++)
		 {
			 if(Inv2 & 0x01){  // LED OFF
			    c_inbut[i].SetBtnColor(F_LIGHTRED);   
			 }
			 else{ // LED ON
			    c_inbut[i].SetBtnColor(F_BLUE);   
			 }
			Inv2 >>=1;
		 }
    for( i=24; i<32;i++)
		 {
			 if(Inv3 & 0x01){  // LED OFF
			    c_inbut[i].SetBtnColor(F_LIGHTRED);   
			 }
			 else{ // LED ON
			    c_inbut[i].SetBtnColor(F_BLUE);   
			 }
			Inv3 >>=1;
		 }
*/	
	for(int i=0; i<8;i++)
	{
		if(Outv & 0x01){ // LED OFF
			c_outbut[i].SetBtnColor(F_LIGHTRED);    
		}
		else{// LED ON{
		   c_outbut[i].SetBtnColor(F_BLUE);    
		}
		Outv >>=1;
	}
	for(int i=8; i<16;i++)
		{
			if(Outv1 & 0x01){ // LED OFF
			   c_outbut[i].SetBtnColor(F_LIGHTRED);    
			}
			else{ // LED ON
		       c_outbut[i].SetBtnColor(F_BLUE);    
			}
			Outv1 >>=1;
		}
	for(int i=16; i<24;i++)
	{
		if(Outv2 & 0x01){ // LED OFF
			c_outbut[i].SetBtnColor(F_LIGHTRED);    
		}
		else{// LED ON{
		   c_outbut[i].SetBtnColor(F_BLUE);    
		}
		Outv2 >>=1;
	}
	for(int i=24; i<32;i++)
		{
			if(Outv3 & 0x01){ // LED OFF
			   c_outbut[i].SetBtnColor(F_LIGHTRED);    
			}
			else{ // LED ON
		       c_outbut[i].SetBtnColor(F_BLUE);    
			}
			Outv3 >>=1;
		}    

	// Do not call CDialog::OnPaint() for painting messages
}

void CDio::IoRead()
{
    //Piofunc io;
    BYTE Outv,Outv1,Inv,Inv1,Outv2,Outv3;
	Outv=0;
	Outv1=0;
	Outv2=0;
	Outv3=0;
	pFrame1->pio.IoRet(&Inv,&Inv1,&Inv2,&Inv3,&Outv,&Outv1,&Outv2,&Outv3);
	for(int i=0; i<8; i++)
	{  
	 if(Outv & 0x01)  m_Out[i]  =true;
	 else		      m_Out[i]  =false;
	 
	 if(Outv1 & 0x01) m_Out[i+8] =true;
	 else	          m_Out[i+8] =false;

	 if(Outv2 & 0x01) m_Out[i+16] =true;
	 else	          m_Out[i+16] =false;

	 if(Outv3 & 0x01) m_Out[i+24] =true;
	 else	          m_Out[i+24] =false;

	 Outv >>=1;
	 Outv1 >>=1;
	 Outv2 >>=1;
	 Outv3 >>=1;
	}

}

void CDio::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
    //Piofunc pio;
	
    if(nIDEvent == 1)
		OnPaint();

	CDialog::OnTimer(nIDEvent);
}

void CDio::OnSysCommand(UINT nID, LPARAM lParam) 
{
	// TODO: Add your message handler code here and/or call default

	CDialog::OnSysCommand(nID, lParam);
}

BOOL CDio::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if(pMsg->wParam ==VK_ESCAPE)
	    return true;
	if(pMsg->wParam ==VK_RETURN)
		return true;
	if(GetKeyState(VK_MENU) <0){
    if(pMsg->wParam == VK_F4)
         return TRUE;
   }
		
	return CDialog::PreTranslateMessage(pMsg);
}

void CDio::OnDestroy() 
{
	CDialog::OnDestroy();
	//pro.SetTimer(1,2,NULL);

	// TODO: Add your message handler code here
	
}

void CDio::OnContextMenu(CWnd*, CPoint point)
{

	// CG: This block was added by the Pop-up Menu component


}

void CDio::OnDioDesc() 
{
   	// TODO: Add your command handler code here
	bDioDescShow=!bDioDescShow;
	CRect r;
	GetWindowRect(r);
	if(bDioDescShow) 
		SetWindowPos(NULL,sx,sy,InitialWidth+520,dy,SWP_SHOWWINDOW);
	else
	{
		sx=r.left;sy=r.top;dx=r.right-r.left;dy=r.bottom-r.top; 
	    SetWindowPos(NULL,sx,sy,InitialWidth,dy,SWP_SHOWWINDOW);
	}

	
}

void CDio::OnUpdateDioDesc(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
	//pCmdUI->SetCheck(pDoc1->bDioDescShow);
}

void CDio::GridInitial()
{
     CClientDC dc(this);
	 CSize size;
	 dc.SetMapMode(MM_TWIPS);
	 size.cx=65;
	 size.cy=20;
	 dc.DPtoLP(&size);//디바이스 좌표를 논리적인 좌표로 변환  
	 
	 for(int i=0; i <8 ; i++)
	 {
        m_grid.SetFixedAlignment(i,2);
	    m_grid.SetColWidth(i,size.cx);
		
	 }

	 /*
	 for(int i=0; i<2; i++)
		 m_grid.SetRowHeight(i,size.cy);
     for(int i=0; i<2; i++)
		 for(int j=0; j<8; j++)
	      m_grid.SetTextMatrix(i, j,Wconfig.strIoDesc[i][j]);
	 */

	 // 4줄 사용 으로 수정 
	 for(int i=0; i<4; i++)    m_grid.SetRowHeight(i, size.cy);
     
	 for(int i=0; i<4; i++)
		 for(int j=0; j<8; j++)
			 m_grid.SetTextMatrix(i, j, Wconfig.strIoDesc[i][j]);


}

void CDio::OnWindowPosChanged(WINDOWPOS FAR* lpwndpos) 
{
	CDialog::OnWindowPosChanged(lpwndpos);
	
	// TODO: Add your message handler code here
	if(bInitial)
	{
		sx=lpwndpos->x;
		sy=lpwndpos->y;
	}
}

BEGIN_EVENTSINK_MAP(CDio, CDialog)
    //{{AFX_EVENTSINK_MAP(CDio)
	ON_EVENT(CDio, IDC_MSFLEXGRID1, -601 /* DblClick */, OnDblClickMsflexgrid1, VTS_NONE)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()
#include "WorkFileNamChange.h"
void CDio::OnDblClickMsflexgrid1() 
{
	// TODO: Add your control notification handler code here
	 CString str;
	 CWorkFileNamChange dlg;
	 int col=m_grid.GetColSel();
     int row=m_grid.GetRowSel();
	 dlg.m_workfilechange=m_grid.GetTextMatrix(row,col);
	 dlg.strcaption="I/O Name";
	 dlg.strname="I/O Name";
	 if(dlg.DoModal()==IDOK) 
	 {
		str=dlg.m_workfilechange;
		m_grid.SetTextMatrix(row,col,str);
		Wconfig.strIoDesc[row][col]=str;
	 }

}

void CDio::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);
	
	// TODO: Add your message handler code here

	
}

void CDio::OnDescShow() 
{
	// TODO: Add your control notification handler code here
	bDioDescShow = !bDioDescShow;
	CRect r;
	GetWindowRect(r);
	if(bDioDescShow) 
		SetWindowPos(NULL,sx,sy,InitialWidth+570,dy,SWP_SHOWWINDOW);
	else
	{
		sx=r.left;sy=r.top;dx=r.right-r.left;dy=r.bottom-r.top; 
	    SetWindowPos(NULL,sx,sy,InitialWidth,dy,SWP_SHOWWINDOW);
	}

}

void CDio::ScreenCreate()
{
   pFrame1->DioDlg.Create(IDD_DIO_PAN,pFrame1);
   pFrame1->DioDlg.ShowWindow(SW_HIDE);
   
}
