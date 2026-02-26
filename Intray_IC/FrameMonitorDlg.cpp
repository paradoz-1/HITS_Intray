// FrameMonitorDlg.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "FrameMonitorDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFrameMonitorDlg dialog


CFrameMonitorDlg::CFrameMonitorDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CFrameMonitorDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CFrameMonitorDlg)
	m_ChkOrgFrame = FALSE;
	//}}AFX_DATA_INIT
	Cnt=0;
}


void CFrameMonitorDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFrameMonitorDlg)
	DDX_Control(pDX, IDC_LIST1, m_ListFrame);
	DDX_Check(pDX, IDC_CHK_ORG_FRAME, m_ChkOrgFrame);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFrameMonitorDlg, CDialog)
	//{{AFX_MSG_MAP(CFrameMonitorDlg)
	ON_WM_TIMER()
	ON_WM_CHAR()
	ON_BN_CLICKED(IDC_BUTTON1, OnButton1)
	ON_BN_CLICKED(IDC_CHK_ORG_FRAME, OnChkOrgFrame)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFrameMonitorDlg message handlers
int ncnt=0;
void CFrameMonitorDlg::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
  	CDialog::OnTimer(nIDEvent);
}

BOOL CFrameMonitorDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
//	SetTimer(0,1000,NULL);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CFrameMonitorDlg::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	
	CDialog::OnChar(nChar, nRepCnt, nFlags);
}


void CFrameMonitorDlg::AddMessage(CString str)
{
    //if(Cnt>40) 
	//{
	//	m_ListFrame.ResetContent();
 	//    Cnt=0;
	//}
	//Cnt++;
	/*char msg[100][200];
	int n=str.GetLength();
    char* buf = new char[n+1];
	//memset(msg,0,sizeof(msg));
	int num = MarkPkg.StripRow*MarkPkg.StripCol;
	strcpy(buf,str.operator LPCTSTR());*/
	
   
	//for( int i=0; i<=(n/num); i++)
	//{
		
    //   memcpy(msg[i],buf+i*num,num); 
	//	msg[i][num] ='\0';
        CString msg=""; int mcnt=0;
		if(theApp.MarkPkg.PkgRow<=0) theApp.MarkPkg.PkgRow=1;
	    for(int i=0; i<str.GetLength(); i++)
		{
            
			if((i%theApp.MarkPkg.PkgRow)  ==(theApp.MarkPkg.PkgRow/2))
			{
				msg+=',';//공백 쉽게 구분짓기위함임.
				msg+=str.GetAt(i);
			}
			else msg+=str.GetAt(i);

		    if((theApp.MarkPkg.PkgRow-1)==mcnt)
			{
			  m_ListFrame.AddString(msg);
			  Cnt++;
			  mcnt=0;
			  msg="";
			}
            else mcnt++;
		}
		
		m_ListFrame.SendMessage(WM_VSCROLL,SB_PAGEDOWN,0);
		if(Cnt>1500) {
			Cnt=0;
			m_ListFrame.ResetContent();
		}
	

	//m_ListFrame.AddString(str);
//delete[] buf;
}

void CFrameMonitorDlg::OnButton1() 
{
	// TODO: Add your control notification handler code here
	 m_ListFrame.ResetContent();
 	 Cnt=0;
}

BOOL CFrameMonitorDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->wParam ==VK_ESCAPE || pMsg->wParam ==VK_RETURN) return true;
	if(GetKeyState(VK_MENU) <0) if(pMsg->wParam == VK_F4) return TRUE;
	return CDialog::PreTranslateMessage(pMsg);	
}

void CFrameMonitorDlg::OnChkOrgFrame() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
}
