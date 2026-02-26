// DlgCommTest.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "DlgCommTest.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgCommTest dialog


CDlgCommTest::CDlgCommTest(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgCommTest::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgCommTest)
	m_StrCommData = _T("");
	//}}AFX_DATA_INIT
}


void CDlgCommTest::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgCommTest)
	DDX_Control(pDX, IDC_EDIT_COMM, c_strComm);
	DDX_Text(pDX, IDC_EDIT_COMM, m_StrCommData);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgCommTest, CDialog)
	//{{AFX_MSG_MAP(CDlgCommTest)
	ON_BN_CLICKED(IDC_RESET, OnReset)
	ON_BN_CLICKED(IDC_BUTTON1, OnButton1)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgCommTest message handlers

void CDlgCommTest::OnReset() 
{
	// TODO: Add your control notification handler code here
	m_StrCommData="";
	pFrame1->ReceiveProc.Reset(1);
	UpdateData(false);
}

void CDlgCommTest::AddString(CString str)
{
     //m_StrCommData=str;
	 //UpdateData(false);
	 //m_StrCommData+=str;
	 //UpdateData(true);
	 //c_strComm.SetWindowText(m_StrCommData);
	 
}

void CDlgCommTest::OnButton1() 
{
	// TODO: Add your control notification handler code here
	pFrame1->WriteProc.TransmitDeviceData(8,"20030312",1);
}
