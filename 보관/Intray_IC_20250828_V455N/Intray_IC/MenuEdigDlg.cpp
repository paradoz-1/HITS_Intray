// MenuEdigDlg.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "MenuEdigDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#pragma warning (disable : 4800)
/////////////////////////////////////////////////////////////////////////////
// CMenuEdigDlg dialog


CMenuEdigDlg::CMenuEdigDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CMenuEdigDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMenuEdigDlg)
	m_RadioLevel = 0;
	m_ChkAccount = FALSE;
	m_ChkAutoRun = FALSE;
	m_ChkAutoStop = FALSE;
	m_ChkDio = FALSE;
	m_ChkDryRun = FALSE;
	m_ChkExit = FALSE;
	m_ChkFileManager = FALSE;
	m_ChkOption = FALSE;
	m_ChkParameter = FALSE;
	m_ChangeTime = 0;
	m_ChkInletTeach = FALSE;
	m_ChkInletTest = FALSE;
	m_ChkOutletTeach = FALSE;
	m_ChkOutletTest = FALSE;
	//}}AFX_DATA_INIT
}


void CMenuEdigDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMenuEdigDlg)
	DDX_Radio(pDX, IDC_RADIO_LEVEL, m_RadioLevel);
	DDX_Check(pDX, IDC_CHK_ACCOUNT, m_ChkAccount);
	DDX_Check(pDX, IDC_CHK_AUTORUN, m_ChkAutoRun);
	DDX_Check(pDX, IDC_CHK_AUTOSTOP, m_ChkAutoStop);
	DDX_Check(pDX, IDC_CHK_DIO, m_ChkDio);
	DDX_Check(pDX, IDC_CHK_DRYRUN, m_ChkDryRun);
	DDX_Check(pDX, IDC_CHK_EXIT, m_ChkExit);
	DDX_Check(pDX, IDC_CHK_FILE_MANAGER, m_ChkFileManager);
	DDX_Check(pDX, IDC_CHK_OPTION, m_ChkOption);
	DDX_Check(pDX, IDC_CHK_PARAMETER, m_ChkParameter);
	DDX_Check(pDX, IDC_CHK_INLET_TEACH, m_ChkInletTeach);
	DDX_Check(pDX, IDC_CHK_INLET_TEST, m_ChkInletTest);
	DDX_Check(pDX, IDC_CHK_OUTLET_TEACH, m_ChkOutletTeach);
	DDX_Check(pDX, IDC_CHK_OUTLET_TEST, m_ChkOutletTest);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMenuEdigDlg, CDialog)
	//{{AFX_MSG_MAP(CMenuEdigDlg)
	ON_BN_CLICKED(IDC_RADIO_LEVEL, OnRadioLevel)
	ON_BN_CLICKED(IDC_RADIO5, OnRadio5)
	ON_BN_CLICKED(IDC_SAVE, OnSave)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMenuEdigDlg message handlers

void CMenuEdigDlg::OnRadioLevel() 
{
	// TODO: Add your control notification handler code here
	m_RadioLevel=0;
	m_ChkAccount =Wconfig.ChkAccount[0];
	m_ChkAutoRun = Wconfig.ChkAutoRun[0];
	m_ChkAutoStop =Wconfig.ChkAutoStop[0];
	m_ChkDio = Wconfig.ChkDio[0];
	m_ChkDryRun = Wconfig.ChkDryRun[0];
	m_ChkExit = Wconfig.ChkExit[0];
	m_ChkFileManager = Wconfig.ChkFileManager[0];
	m_ChkOption = Wconfig.ChkOption[0];
	m_ChkParameter = Wconfig.ChkParameter[0];

	m_ChkInletTeach = Wconfig.ChkInTeach[0];
	m_ChkInletTest = Wconfig.ChkInTest[0];
	m_ChkOutletTeach = Wconfig.ChkOutTeach[0];
	m_ChkOutletTest =  Wconfig.ChkOutTest[0];


	/*m_ChkPrsTeach = Wconfig.ChkPrsTeach[0];
	m_ChkPrsTest = Wconfig.ChkPrsTest[0];
	m_ChkSmallTeach = Wconfig.ChkSmallTeach[0];
	m_SmallTest = Wconfig.ChkSmallTest[0];
	m_ToolTeach = Wconfig.ChkToolTeach[0];
	m_ToolTest = Wconfig.ChkToolTest[0];*/
	UpdateData(false);
}

void CMenuEdigDlg::OnRadio5() 
{
 
	// TODO: Add your control notification handler code here
    m_RadioLevel=1;

	m_ChkAccount =Wconfig.ChkAccount[1];
	m_ChkAutoRun = Wconfig.ChkAutoRun[1];
	m_ChkAutoStop =Wconfig.ChkAutoStop[1];
	m_ChkDio = Wconfig.ChkDio[1];
	m_ChkDryRun = Wconfig.ChkDryRun[1];

	m_ChkExit = Wconfig.ChkExit[1];
	m_ChkFileManager = Wconfig.ChkFileManager[1];
	m_ChkOption = Wconfig.ChkOption[1];
	m_ChkParameter = Wconfig.ChkParameter[1];
	
	m_ChkInletTeach = Wconfig.ChkInTeach[1];
	m_ChkInletTest = Wconfig.ChkInTest[1];
	m_ChkOutletTeach = Wconfig.ChkOutTeach[1];
	m_ChkOutletTest =  Wconfig.ChkOutTest[1];
	/*m_ChkPrsTeach = Wconfig.ChkPrsTeach[1];
	m_ChkPrsTest = Wconfig.ChkPrsTest[1];
	m_ChkSmallTeach = Wconfig.ChkSmallTeach[1];
	m_SmallTest = Wconfig.ChkSmallTest[1];
	m_ToolTeach = Wconfig.ChkToolTeach[1];
	m_ToolTest = Wconfig.ChkToolTest[1];*/
	UpdateData(false);
}

BOOL CMenuEdigDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	m_ChkAccount =Wconfig.ChkAccount[0];
	m_ChkAutoRun = Wconfig.ChkAutoRun[0];
	m_ChkAutoStop =Wconfig.ChkAutoStop[0];
	m_ChkDio = Wconfig.ChkDio[0];
	m_ChkDryRun = Wconfig.ChkDryRun[0];
	m_ChkExit = Wconfig.ChkExit[0];
	m_ChkFileManager = Wconfig.ChkFileManager[0];
	m_ChkOption = Wconfig.ChkOption[0];
	m_ChkParameter = Wconfig.ChkParameter[0];
	
	m_ChkInletTeach = Wconfig.ChkInTeach[0];
	m_ChkInletTest = Wconfig.ChkInTest[0];
	m_ChkOutletTeach = Wconfig.ChkOutTeach[0];
	m_ChkOutletTest =  Wconfig.ChkOutTest[0];
	/*m_ChkPrsTeach = Wconfig.ChkPrsTeach[0];
	m_ChkPrsTest = Wconfig.ChkPrsTest[0];
	m_ChkSmallTeach = Wconfig.ChkSmallTeach[0];
	m_SmallTest = Wconfig.ChkSmallTest[0];
	m_ToolTeach = Wconfig.ChkToolTeach[0];
	m_ToolTest = Wconfig.ChkToolTest[0];
	*/
	UpdateData(false);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CMenuEdigDlg::OnSave() 
{
	// TODO: Add your control notification handler code here
	int Level;
	if(m_RadioLevel==0) Level=0;
	else if(m_RadioLevel==1) Level=1;
	UpdateData(true);
	 Wconfig.ChkAccount[Level]=m_ChkAccount;
	 Wconfig.ChkAutoRun[Level]=m_ChkAutoRun;
	 Wconfig.ChkAutoStop[Level]=m_ChkAutoStop;
	 Wconfig.ChkDio[Level]=m_ChkDio;
	 Wconfig.ChkDryRun[Level]=m_ChkDryRun;
	 Wconfig.ChkExit[Level]=m_ChkExit;
	 
	 Wconfig.ChkFileManager[Level]=m_ChkFileManager;
	 Wconfig.ChkOption[Level]=m_ChkOption;
	 Wconfig.ChkParameter[Level]=m_ChkParameter;

	 Wconfig.ChkInTeach[Level]  =m_ChkInletTeach;
     Wconfig.ChkInTest[Level]	=m_ChkInletTest;
     Wconfig.ChkOutTeach[Level]	=m_ChkOutletTeach;
     Wconfig.ChkOutTest[Level]	=m_ChkOutletTest;
	 
	 
	 /*Wconfig.ChkBigTeach[Level]=m_ChkBigTeach;
	 Wconfig.ChkBigTest[Level]=m_ChkBigTest;
	 
	 Wconfig.ChkPrsTeach[Level]=m_ChkPrsTeach;
	 Wconfig.ChkPrsTest[Level]=m_ChkPrsTest;
	 Wconfig.ChkSmallTeach[Level]=m_ChkSmallTeach;
	 Wconfig.ChkSmallTest[Level]=m_SmallTest;
	 Wconfig.ChkToolTeach[Level]=m_ToolTeach;
	 Wconfig.ChkToolTest[Level]=m_ToolTest;*/

}
