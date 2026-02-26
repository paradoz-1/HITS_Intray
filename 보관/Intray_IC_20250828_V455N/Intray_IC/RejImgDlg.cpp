// RejImgDlg.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "RejImgDlg.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CRejImgDlg dialog

extern CChildFrame* pChildFrame1;
CRejImgDlg::CRejImgDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CRejImgDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CRejImgDlg)
	m_ChkImgSave = FALSE;
	//}}AFX_DATA_INIT
	m_hFile = NULL;
	m_file=Wconfig.RecentLogFile;
	m_imgpath=Wconfig.RecentLogPath;
	if(m_file=="")
		m_file="C:\\Hitvwork\\ErrorLog\\Default.log";
	if(m_imgpath=="")
		m_imgpath = "c:\\hitvwork\\ErrorLog";
	
	findex=0;
	pPreViewDlg =NULL;
}

void CRejImgDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CRejImgDlg)
	DDX_Control(pDX, IDC_LOGLIST, m_ctrlList);
	DDX_Check(pDX, IDC_CHK_IMG_SAVE, m_ChkImgSave);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CRejImgDlg, CDialog)
	//{{AFX_MSG_MAP(CRejImgDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_DESTROY()
	ON_WM_TIMER()
	ON_NOTIFY(NM_CLICK, IDC_LOGLIST, OnClickLoglist)
	ON_BN_CLICKED(IDC_CHK_IMG_SAVE, OnChkImgSave)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CRejImgDlg message handlers
CRejImgDlg* pRejImgP;
BOOL CRejImgDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	CString wt = "Log View - Reject Image";
	SetWindowText(wt);

	CRect rt;
	m_ctrlList.GetClientRect(rt);

	m_ctrlList.InsertColumn(0, "ID", LVCFMT_LEFT, 40);
	m_ctrlList.InsertColumn(1, "NAME", LVCFMT_LEFT, 90);
	m_ctrlList.InsertColumn(2, "TIME", LVCFMT_LEFT, rt.Width() -40 -90 -20);
   
	m_ctrlList.SetExtendedStyle(LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES );
   	
	Update();

	pRejImgP =this;
	m_ChkImgSave  =Wconfig.bDefectImgSave;
	//SetTimer(0,1000,NULL);
    GetWindowRect(WRect);
	UpdateData(false);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


int CRejImgDlg::Update()
{
	errno_t err;

	err = fopen_s(&of, m_file, "r");
	if( err != 0)
	{
		pFrame1->WriteLog(_T("File Open Fail(Update)"));
		return 0;
	}
	char id[10], name[30], time[30], image[50];
	for(long i = findex; !feof(of); i++)
	{
		if(fscanf_s(of, "%s %s %s", name, time, image) == EOF)
			break;
		sprintf_s(id, "%03d", i+1);

		m_ctrlList.InsertItem(i, id);
		m_ctrlList.SetItemText(i, 1, name);
		m_ctrlList.SetItemText(i, 2, time);
		m_image.AddTail(image);
	}
	fclose(of);

	return 1;
}



void CRejImgDlg::OnSysCommand(UINT nID, LPARAM lParam) 
{
	// TODO: Add your message handler code here and/or call default
	if(nID == SC_CLOSE)
	{

		if(pPreViewDlg != NULL)
		{
			pPreViewDlg->DestroyWindow();
		    delete pPreViewDlg;
		    pPreViewDlg =NULL;
		}
	
		DestroyWindow();


			 
		return;
	}

	CDialog::OnSysCommand(nID, lParam);
}

BOOL CRejImgDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if(pMsg->wParam ==VK_ESCAPE || pMsg->wParam ==VK_RETURN) return TRUE;
	
	if(GetKeyState(VK_MENU) <0) if(pMsg->wParam == VK_F4) return TRUE;
	  
	 
	 return CDialog::PreTranslateMessage(pMsg);	
	
}

BEGIN_EVENTSINK_MAP(CRejImgDlg, CDialog)
    //{{AFX_EVENTSINK_MAP(CRejImgDlg)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()


void CRejImgDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	// TODO: Add your message handler code here
	delete pImgScrnView1->pChildFrame->pRejImgDlg;    //오류 발생하여 수정 	 
	delete pImgScrnView2->pChildFrame->pRejImgDlg;	
	//delete pImgScrnView3->pChildFrame->pRejImgDlg;	
	//delete pImgScrnView4->pChildFrame->pRejImgDlg;	
	
	pImgScrnView1->pChildFrame->pRejImgDlg =NULL;
	pImgScrnView2->pChildFrame->pRejImgDlg =NULL;
	//pImgScrnView3->pChildFrame->pRejImgDlg =NULL;
	//pImgScrnView4->pChildFrame->pRejImgDlg =NULL;		
}

void CRejImgDlg::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	
	
	
	
	CDialog::OnTimer(nIDEvent);
}

void CRejImgDlg::OnClickLoglist(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	int nItem = m_ctrlList.GetNextItem(-1, LVNI_SELECTED);
	if(nItem < 0) return;

	POSITION pos = m_image.FindIndex(nItem);
	if(!pos) return;

	CString img = m_image.GetAt(pos);
	CString Testimg;
    //Testimg.Format("c:\\hitvwork\\ErrorLog\\%s",img);
	Testimg.Format("%s",img);
	CString path=m_imgpath;
	path+="\\";
    path+=img;
	


	if(pPreViewDlg != NULL)
	{
         pPreViewDlg->DestroyWindow();
		 delete pPreViewDlg;
		 pPreViewDlg =NULL;
		 
		 pPreViewDlg =new CPreviewDlg(path, this);
    	 pPreViewDlg->Create(IDD_PREVIEWDLG, this);
		 pPreViewDlg->ShowWindow(SW_SHOW);	  
	}
	else
	{
		pPreViewDlg= new CPreviewDlg(path, this);
    	pPreViewDlg->Create(IDD_PREVIEWDLG, this);
        pPreViewDlg->ShowWindow(SW_SHOW);
		pPreViewDlg->SetFocus();
	}

	*pResult = 0;

}


void CRejImgDlg::DeletePreviewWindow()
{
	pPreViewDlg->DestroyWindow();

	if(pPreViewDlg != NULL)
	{
		delete pPreViewDlg;
		pPreViewDlg =NULL;
	}
}

void CRejImgDlg::OnChkImgSave() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
	Wconfig.bDefectImgSave = (m_ChkImgSave==TRUE);
}
