// FileWarnDlg.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "FileWarnDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFileWarnDlg dialog


CFileWarnDlg::CFileWarnDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CFileWarnDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CFileWarnDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CFileWarnDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFileWarnDlg)
	DDX_Control(pDX, IDC_STATIC2, m_Static2);
	DDX_Control(pDX, IDC_STATIC1, m_Static1);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFileWarnDlg, CDialog)
	//{{AFX_MSG_MAP(CFileWarnDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFileWarnDlg message handlers

BOOL CFileWarnDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	

    m_Static1.SetFontBold(true);
	m_Static1.SetFontSize(12);
    
	m_Static2.SetFontBold(true);
	m_Static2.SetFontSize(14);

	m_Static1.SetText(m_str1);
	m_Static2.SetText(m_str2);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
