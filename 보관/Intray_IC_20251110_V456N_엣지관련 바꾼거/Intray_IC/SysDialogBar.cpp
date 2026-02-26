// SysDialogBar.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "SysDialogBar.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
CString ex_Device_Name = "";

/////////////////////////////////////////////////////////////////////////////
// CSysDialogBar dialog


CSysDialogBar::CSysDialogBar(CWnd* pParent /*=NULL*/)
	: CDialog(CSysDialogBar::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSysDialogBar)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	 //m_hBrush = ::CreateSolidBrush(RGB(254,249,205));

}


void CSysDialogBar::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSysDialogBar)
	DDX_Control(pDX, IDC_STATIC_ACCESS_LEVEL, c_accesslevel);
	DDX_Control(pDX, IDC_STATIC_JOB_NAME, c_staticjobname);
	DDX_Control(pDX, IDC_JOB_NUM, c_JobNum);
	DDX_Control(pDX, IDC_COMBO_LEVEL, m_ComboLevel);
	DDX_Control(pDX, IDC_JOB_FILE, c_jobFile);
	DDX_Control(pDX, IDC_STATIC_USE_FTP, m_UseFtp);
	DDX_Control(pDX, IDC_STATIC_NOT_USE_FTP, m_NotUseFtp);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSysDialogBar, CDialog)
	//{{AFX_MSG_MAP(CSysDialogBar)
	ON_WM_TIMER()
	ON_WM_CTLCOLOR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSysDialogBar message handlers

BOOL CSysDialogBar::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	CRect r;
	GetWindowRect(r);
    SetWindowPos(NULL,1,1,r.Width(),r.Height(),SWP_SHOWWINDOW);
	c_jobFile.SetBkColor(RGB(234,241,253));
	//c_jobFile.SetTextColor(F_BLACK);
	c_staticjobname.SetTextColor(RGB(50,50,50));
	c_jobFile.SetFontBold(true);
	c_jobFile.SetFontSize(16);

	c_JobNum.SetBkColor(RGB(234,241,253));
	//c_JobNum.SetTextColor(F_BLACK);
	c_staticjobname.SetTextColor(RGB(50,50,50));
	c_JobNum.SetFontBold(true);
	c_JobNum.SetFontSize(16);
		
	//c_staticjobname.SetTextColor(F_BLACK);
	c_staticjobname.SetTextColor(RGB(50,50,50));
	c_staticjobname.SetFontBold(true);
	c_staticjobname.SetFontSize(14);
	c_staticjobname.SetText("Job File:");

	//c_accesslevel.SetTextColor(F_BLACK);
	c_staticjobname.SetTextColor(RGB(50,50,50));
	c_accesslevel.SetFontBold(true);
	c_accesslevel.SetFontSize(14);
	c_accesslevel.SetText("Access Level:");

	memset(&lf,0,sizeof(LOGFONT));
	lf.lfHeight =20;
    lf.lfWeight = FW_BOLD;
	m_font.CreateFontIndirect (&lf);
	//pEdit->SetFont(&m_font,true);
	m_ComboLevel.SetFont(&m_font,true);
	if(pFrame1->nOperationLevel==0)
		m_ComboLevel.SetCurSel(0);
	else if(pFrame1->nOperationLevel==1)
		m_ComboLevel.SetCurSel(1);
	else if(pFrame1->nOperationLevel==2)
		m_ComboLevel.SetCurSel(2);
	else if(pFrame1->nOperationLevel==3)
		m_ComboLevel.SetCurSel(3);

	CFont fnt;
	LOGFONT lf;
	::ZeroMemory(&lf, sizeof(lf));
	lf.lfHeight = 25;
	lf.lfWeight = FW_BOLD;
	LPCSTR lpcstr;
	lpcstr = "Tahoma";
	::lstrcpy(lf.lfFaceName, lpcstr);
	fnt.CreateFontIndirect(&lf);
	GetDlgItem(IDC_STATIC_USE_FTP)->SetFont(&fnt);
	GetDlgItem(IDC_STATIC_NOT_USE_FTP)->SetFont(&fnt);
	fnt.Detach();
    
	
	SetTimer(0,500,NULL);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

CSysDialogBar::~CSysDialogBar()
{
   m_font.DeleteObject();
//	AfxMessageBox("CSysDialogBar");
}

void CSysDialogBar::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	if(nIDEvent==0)
	{
      if(pFrame1->nOperationLevel==0)
		m_ComboLevel.SetCurSel(0);
	  else if(pFrame1->nOperationLevel==1)
		m_ComboLevel.SetCurSel(1);
	  else if(pFrame1->nOperationLevel==2)
		m_ComboLevel.SetCurSel(2);
	  else if(pFrame1->nOperationLevel==3)
		m_ComboLevel.SetCurSel(3);

     //if(pFrame1->m_DataSocket.b_ConnetServer==true)
	//	 c_Comm.SetBtnColor(F_LIGHTRED);   
	 //else  c_Comm.SetBtnColor(F_LIGHTGRAY);   
	}
	CDialog::OnTimer(nIDEvent);
}


HBRUSH CSysDialogBar::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	
	if( pWnd->GetDlgCtrlID() == IDC_STATIC_USE_FTP)
	{
		pDC->SetTextColor(RGB(0, 255, 0));
		pDC->SetBkColor(RGB(166, 166, 166));
	}
	if( pWnd->GetDlgCtrlID() == IDC_STATIC_NOT_USE_FTP)
	{
		pDC->SetTextColor(RGB(255, 0, 0));
		pDC->SetBkColor(RGB(166, 166, 166));
	}

	return hbr;
}

void CSysDialogBar::SetCurrentFileName(CString strf)
{
   c_jobFile.SetText(strf);
   c_jobFile.Invalidate(true);
   if(pFrame1->LanInface.m_babo_Juns == 1)
   {
	   strf.Replace(".ini","");
	   ex_Device_Name =strf;
		
   }
 
 
}

void CSysDialogBar::SetCurrentFileNum(int Num)
{
   c_JobNum.SetText(Num);
   c_JobNum.Invalidate(true);

}

BOOL CSysDialogBar::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	 if(pMsg->wParam ==VK_ESCAPE || pMsg->wParam ==VK_RETURN) return true;
	 if(GetKeyState(VK_MENU) <0) if(pMsg->wParam == VK_F4) return TRUE;
	return CDialog::PreTranslateMessage(pMsg);	
}
