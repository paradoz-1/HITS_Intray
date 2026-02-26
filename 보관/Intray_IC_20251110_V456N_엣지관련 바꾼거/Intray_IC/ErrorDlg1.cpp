// ErrorDlg1.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "ErrorDlg1.h"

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
	//}}AFX_DATA_INIT
     

}


void CErrorDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CErrorDlg)
	DDX_Control(pDX, IDC_STATIC_ERROR1, c_StaticError1);
	DDX_Control(pDX, IDC_ERRORBTN, m_ErrorBut);
	DDX_Control(pDX, IDC_STATIC_ERROR, c_StaticError);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CErrorDlg, CDialog)
	//{{AFX_MSG_MAP(CErrorDlg)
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
