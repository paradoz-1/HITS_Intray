// ErrorDlg.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "ErrorDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CErrorDlg dialog


CErrorDlg::CErrorDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CErrorDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CErrorDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
     

}


void CErrorDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CErrorDlg)
	DDX_Control(pDX, IDCANCEL, c_cancel);
	DDX_Control(pDX, IDC_STATIC_ERROR1, c_StaticError1);
	DDX_Control(pDX, IDC_ERRORBTN, m_ErrorBut);
	DDX_Control(pDX, IDOK, c_ok);
	DDX_Control(pDX, IDC_STATIC_ERROR, c_StaticError);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CErrorDlg, CDialog)
	//{{AFX_MSG_MAP(CErrorDlg)
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CErrorDlg message handlers

BOOL CErrorDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	UINT ID;
	switch(IconNum) 
	{
		case 0: ID = IDB_GOOD;
		break;
		
		case 1: ID = IDB_FAIL;
		break;
     
		case 2: ID = IDB_SYSTEM;
		break;
		
		case 3: ID = IDB_SYSTEM2;
		break;

		default: break;
	}
   
    
//	c_ok.LoadBitmaps(IDB_OK,IDB_OK,IDB_OK);
	c_ok.SetTextAlignment(CBitButton::AlignCenter);		
//	c_cancel.LoadBitmaps(IDB_CANCEL,IDB_CANCEL,IDB_CANCEL); 
	c_cancel.SetTextAlignment(CBitButton::AlignCenter);		//문자열의 정렬 방법 지정 
	//c_StaticError.SetFontSize(15);
    //c_StaticError.SetFontBold(TRUE);
	//c_StaticError.SetTextColor(F_BLACK);
	
	//c_StaticError1.SetFontSize(15);
    //c_StaticError1.SetFontBold(TRUE);
	//c_StaticError1.SetTextColor(F_BLACK);
			
	SetDlgItemText(IDC_STATIC_ERROR,strMessage);
	SetDlgItemText(IDC_STATIC_ERROR1,strMessage1);
	

	SetWindowText(strTitle);
    m_ErrorBut.LoadBitmaps(ID); 


	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CErrorDlg::NullCheck(CString str)
{

}

void CErrorDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	// TODO: Add your message handler code here
	
}
