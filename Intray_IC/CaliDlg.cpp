// CaliDlg.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "CaliDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCaliDlg dialog

CCaliDlg::CCaliDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCaliDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCaliDlg)
	m_Calx = 0.0f;
	m_Caly = 0.0f;
	m_DotMaxSize = 0.0f;
	m_DotMinSize = 0.0f;
	m_DotPitchX = 0.0f;
	m_DotPitchY = 0.0f;
	m_DotType = -1;
	m_FOVHeight = 0.0f;
	m_FOVWidth = 0.0f;
	m_ResHeight = 0;
	m_ResWidth = 0;
	//}}AFX_DATA_INIT
	Cam=0;
}


void CCaliDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCaliDlg)
	DDX_Text(pDX, IDC_CAL_X, m_Calx);
	DDX_Text(pDX, IDC_CAL_Y, m_Caly);
	DDX_Text(pDX, IDC_DOT_MAXSIZE, m_DotMaxSize);
	DDX_Text(pDX, IDC_DOT_MINSIZE, m_DotMinSize);
	DDX_Text(pDX, IDC_DOT_PITCHX, m_DotPitchX);
	DDX_Text(pDX, IDC_DOT_PITCHY, m_DotPitchY);
	DDX_Radio(pDX, IDC_DOT_TYPE, m_DotType);
	DDX_Text(pDX, IDC_FOV_HEIGHT, m_FOVHeight);
	DDX_Text(pDX, IDC_FOV_WIDTH, m_FOVWidth);
	DDX_Text(pDX, IDC_RES_HEIGHT, m_ResHeight);
	DDX_Text(pDX, IDC_RES_WIDTH, m_ResWidth);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CCaliDlg, CDialog)
	//{{AFX_MSG_MAP(CCaliDlg)
	ON_BN_CLICKED(IDC_CALIBRATION, OnCalibration)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCaliDlg message handlers

BOOL CCaliDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	if(pFrame1->nOperationLevel == 3)
	{
       GetDlgItem(IDC_CAL_X)->EnableWindow(true);
	   GetDlgItem(IDC_CAL_Y)->EnableWindow(true);
	}
	else
	{
       GetDlgItem(IDC_CAL_X)->EnableWindow(false);
	   GetDlgItem(IDC_CAL_Y)->EnableWindow(false);
	}
	m_Calx =theApp.CaliData.Cali_X[Cam];
	m_Caly =theApp.CaliData.Cali_Y[Cam];

    UpdateData(false);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CCaliDlg::OnOK() 
{
	// TODO: Add extra validation here
	theApp.SaveCaliFile();
	
	CDialog::OnOK();
}


void CCaliDlg::OnCalibration() 
{
	// TODO: Add your control notification handler code here
	//if(Cam==0)
	//	pImgScrnView_FIN->Calibration();
	UpdateData(true);

	theApp.CaliData.Cali_X[Cam] =m_Calx;
	theApp.CaliData.Cali_Y[Cam] =m_Caly;
}
