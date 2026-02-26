// WorkFileNamChange.cpp : implementation file
//

#include "stdafx.h"
#include "HITS.h"
#include "WorkFileNamChange.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWorkFileNamChange dialog


CWorkFileNamChange::CWorkFileNamChange(CWnd* pParent /*=NULL*/)
	: CDialog(CWorkFileNamChange::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWorkFileNamChange)
	m_workfilechange = _T("");
	//}}AFX_DATA_INIT
	strcaption="";
	strname="";
}


void CWorkFileNamChange::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWorkFileNamChange)
	DDX_Control(pDX, IDC_STATIC_FILENAME, c_filename);
	DDX_Text(pDX, IDC_EWORKFILECHANGE, m_workfilechange);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWorkFileNamChange, CDialog)
	//{{AFX_MSG_MAP(CWorkFileNamChange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWorkFileNamChange message handlers

BOOL CWorkFileNamChange::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	SetWindowText(strcaption);
	c_filename.SetText(strname);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
