// MaskNumDlg.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "MaskNumDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMaskNumDlg dialog


CMaskNumDlg::CMaskNumDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CMaskNumDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMaskNumDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	Masknum=0;
}


void CMaskNumDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMaskNumDlg)
	DDX_Control(pDX, IDC_MASK_NUM, c_masknum);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMaskNumDlg, CDialog)
	//{{AFX_MSG_MAP(CMaskNumDlg)
	ON_NOTIFY(UDN_DELTAPOS, IDC_MASKNUM_SPIN, OnDeltaposMasknumSpin)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMaskNumDlg message handlers

BOOL CMaskNumDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	
/*	Masknum=theApp.MarkPkg.MaskNum;
    SetDlgItemInt(IDC_MASK_NUM,Masknum,false);
	CRect r;
	GetWindowRect(&r);
	SetWindowPos(NULL,900,37,r.Width(),r.Height(),SWP_SHOWWINDOW);
	*/
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BEGIN_EVENTSINK_MAP(CMaskNumDlg, CDialog)
    //{{AFX_EVENTSINK_MAP(CMaskNumDlg)
	ON_EVENT(CMaskNumDlg, IDC_OK, -600 /* Click */, OnClickOk, VTS_NONE)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

void CMaskNumDlg::OnClickOk() 
{
	// TODO: Add your control notification handler code here
//	theApp.MarkPkg.MaskNum=Masknum;
	OnOK();
}

void CMaskNumDlg::OnDeltaposMasknumSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	//CString strValue;
	//증가 부분은 음의 값을 가짐 
	int Val =0;
	//CString str;
    //pthis->GetDlgItemText(ID,str);
	//Val=atoi(str.operator LPCTSTR());

	if(pNMUpDown->iDelta < 0)
	{
	    Masknum +=1;

		if(Masknum >= MASKNUM)    Masknum =MASKNUM; 
		SetDlgItemInt(IDC_MASK_NUM, Masknum, false);
	}
	//감소 시키는 부분 
	else 
	{
		Masknum -=1;

		if(Masknum <= 0)    Masknum =0;
		SetDlgItemInt(IDC_MASK_NUM, Masknum, false);
	}

	*pResult =0;
}


void CMaskNumDlg::MaskDataInit()
{
	Masknum =0;
	SetDlgItemInt(IDC_MASK_NUM, 0, false);
}
