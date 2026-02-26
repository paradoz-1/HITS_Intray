// DryRunDlg.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "DryRunDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDryRunDlg dialog


CDryRunDlg::CDryRunDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDryRunDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDryRunDlg)
	//}}AFX_DATA_INIT
    OutDryRejCnt=10;
	InDryRejCnt=10;
	bOutDryRun=false;
	bInDryRun=false;
	OutDryOption=0;
	InDryOption=0;
	
}


void CDryRunDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDryRunDlg)

	//}}AFX_DATA_MAP


	
	
}


BEGIN_MESSAGE_MAP(CDryRunDlg, CDialog)
	//{{AFX_MSG_MAP(CDryRunDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDryRunDlg message handlers

BOOL CDryRunDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here

	UpdateData(false);
	GetWindowRect(m_rect);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

