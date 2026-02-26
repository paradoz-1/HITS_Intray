// PassDlg.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "PassDlg.h"
#include "HitsDoc.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPassDlg dialog


CPassDlg::CPassDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPassDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CPassDlg)
	//}}AFX_DATA_INIT
	nLevel=0;
	re_enter[0]="";
	re_enter[1]="";
	re_enter[2]="";
    m_pBmp=NULL;
	Str_Operator = "";
	Str_Engineer = "";
	Str_Administrator = "";
	Str_Programmer  = "";
}


void CPassDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPassDlg)
	DDX_Control(pDX, IDC_PASS_SAVE, m_PasswordSave);
	DDX_Control(pDX, IDOK, m_Ok);
	DDX_Control(pDX, IDC_COM_PASS, c_combo);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPassDlg, CDialog)
	//{{AFX_MSG_MAP(CPassDlg)
	ON_EN_CHANGE(IDC_OLD_PASS, OnChangeOldPass)
	ON_CBN_SELCHANGE(IDC_COM_PASS, OnSelchangeComPass)
	ON_EN_CHANGE(IDC_NEW_PASS, OnChangeNewPass)
	ON_CBN_SETFOCUS(IDC_COM_PASS, OnSetfocusComPass)
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_PASS_SAVE, OnPassSave)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPassDlg message handlers

bool CPassDlg::SetBitmap(UINT ID)
{

	BOOL bResult = true;
	LockWindowUpdate();
	if (m_pBmp)
	{
		m_pBmp->DeleteObject();
		delete m_pBmp;
		m_pBmp = NULL;
	}

	m_pBmp = new CBitmap();
	bResult = m_pBmp->LoadBitmap(ID);
	UnlockWindowUpdate();
	bResult = false;
	return false;
}



BOOL CPassDlg::OnInitDialog() 
{
	//IDB_PASSWORDSAVE
	CDialog::OnInitDialog();
	// TODO: Add extra initialization here
	m_pBmp = NULL;
	SetBitmap(IDB_PANNEL_BK);
	m_bmpPasswordSave.LoadBitmap(IDB_PASSWORDSAVE);
	m_PasswordSave.SetBitmap(m_bmpPasswordSave);
	m_bmpOk.LoadBitmap(IDB_OK);
	m_Ok.SetBitmap(m_bmpOk);


	ReadPassFile();
	c_combo.AddString("Operator");
    c_combo.AddString("Engineer");
	c_combo.AddString("Administrator");
    c_combo.SetCurSel(0);

	//c_ok.EnableWindow(false);
	//Pass Data Read 
    
	//c_ok.LoadBitmaps(IDB_OK,IDB_OK,IDB_OK);
	//c_ok.SetTextAlignment(CBitButton::AlignRight);			//문자열의 정렬 방법 지정 
    //c_cancel.LoadBitmaps(IDB_CANCEL,IDB_CANCEL,IDB_CANCEL); 
	//c_cancel.SetTextAlignment(CBitButton::AlignRight);		//문자열의 정렬 방법 지정 

	//m_PasswordSave.EnableWindow(false);
	//Icon Load

	bPassChange[0] =false;
	bPassChange[1] =false;
	bPassChange[2] =false;
	//HICON m_hIcon = AfxGetApp()->LoadIcon(IDI_HIT_ICON);
	//SetIcon(m_hIcon, FALSE);		// Set small icon
	//CFrameWnd* pWnd=(CFrameWnd*)AfxGetMainWnd();
	//CMarktiDoc* pDoc = (CMarktiDoc*)pWnd->GetActiveDocument();
  	
	OnChangeOldPass();
    
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CPassDlg::OnChangeOldPass() 
{
//	CFrameWnd* pWnd=(CFrameWnd*)AfxGetMainWnd();
//	CMarktiDoc* pDoc = (CMarktiDoc*)pWnd->GetActiveDocument();

	if(c_combo.GetCurSel() ==0)//Level 1;
	{
       GetDlgItemText(IDC_OLD_PASS,str);
	   if(str==strpass.chLevel0){
		   ((CEdit*)GetDlgItem(IDC_OLD_PASS))->SetReadOnly(true);
		   ((CEdit*)GetDlgItem(IDC_NEW_PASS))->SetReadOnly(false);
//		   ((CEdit*)GetDlgItem(IDC_RE_ENTER_PASS))->SetReadOnly(false);
		   bPassChange[c_combo.GetCurSel()] =true;
		   ((CButton*)GetDlgItem(IDC_PASS_SAVE))->EnableWindow(true);
	   }
	}
    
	else if (c_combo.GetCurSel() ==1) //Level 1;
	{
       GetDlgItemText(IDC_OLD_PASS,str);
	   if(str==strpass.chLevel1){
		   ((CEdit*)GetDlgItem(IDC_OLD_PASS))->SetReadOnly(true);
		   ((CEdit*)GetDlgItem(IDC_NEW_PASS))->SetReadOnly(false);
//		   ((CEdit*)GetDlgItem(IDC_RE_ENTER_PASS))->SetReadOnly(false);
		   bPassChange[c_combo.GetCurSel()] =true;
		   ((CButton*)GetDlgItem(IDC_PASS_SAVE))->EnableWindow(true);
	   }
	}
    
	else if(c_combo.GetCurSel() ==2) //Level 2;
    {
       GetDlgItemText(IDC_OLD_PASS,str);
	   if(str==strpass.chLevel2){
		   ((CEdit*)GetDlgItem(IDC_OLD_PASS))->SetReadOnly(true);
		   ((CEdit*)GetDlgItem(IDC_NEW_PASS))->SetReadOnly(false);
//		   ((CEdit*)GetDlgItem(IDC_RE_ENTER_PASS))->SetReadOnly(false);
		   bPassChange[c_combo.GetCurSel()] =true;
		   ((CButton*)GetDlgItem(IDC_PASS_SAVE))->EnableWindow(true);
	   }
	}	
	Invalidate();
	str="";
	// TODO: Add your control notification handler code here
}

/*void CPassDlg::OnChangeReEnterPass() 
{
    GetDlgItemText(IDC_NEW_PASS,newpass[nLevel]);
    //GetDlgItemText(IDC_RE_ENTER_PASS,re_enter[nLevel]);
    if(newpass[nLevel] == re_enter[nLevel]) {
	   ((CButton*)GetDlgItem(IDOK))->EnableWindow(true);
	   
	}
    else{
       ((CButton*)GetDlgItem(IDOK))->EnableWindow(false);
	   }
	Invalidate();
}
*/

void CPassDlg::OnSelchangeComPass() 
{
	// TODO: Add your control notification handler code here
	bPassChange[0]=false;
	bPassChange[1]=false;
	bPassChange[2]=false;
    
	nLevel = c_combo.GetCurSel();
	((CEdit*)GetDlgItem(IDC_OLD_PASS))->SetReadOnly(false);
	((CEdit*)GetDlgItem(IDC_NEW_PASS))->SetReadOnly(true);
	//((CEdit*)GetDlgItem(IDC_RE_ENTER_PASS))->SetReadOnly(true);
	SetDlgItemText(IDC_NEW_PASS,"");
	//SetDlgItemText(IDC_RE_ENTER_PASS,"");
	SetDlgItemText(IDC_OLD_PASS,"");
	//((CButton*)GetDlgItem(IDC_PASS_SAVE))->EnableWindow(false);
	OnChangeOldPass();
	Invalidate();
}

void CPassDlg::OnChangeNewPass() 
{
	//SetDlgItemText(IDC_RE_ENTER_PASS,"");
	if(bPassChange[nLevel])
	((CButton*)GetDlgItem(IDC_PASS_SAVE))->EnableWindow(true);
}

#include "mbString.h"
void CPassDlg::OnOK() 
{
	// TODO: Add extra validation here
	CFrameWnd* pWnd=(CFrameWnd*)AfxGetMainWnd();
	//CMarktiDoc* pDoc = (CMarktiDoc*)pWnd->GetActiveDocument();
	//GetDlgItemText(IDC_NEW_PASS,re_enter[nLevel]);
  	//if(re_enter[0] !="")
	//	_mbscpy(pDoc->strpass.chLevel0,(unsigned char*)(LPSTR)(LPCTSTR)re_enter[0]);
	//if(re_enter[1] !="")
	//	_mbscpy(pDoc->strpass.chLevel1,(unsigned char*)(LPSTR)(LPCTSTR)re_enter[1]);
	//if(re_enter[2] !="")
	//	_mbscpy(pDoc->strpass.chLevel2,(unsigned char*)(LPSTR)(LPCTSTR)re_enter[2]);
    WritePassFile();
	CDialog::OnOK();
}

void CPassDlg::OnSetfocusComPass() 
{
	// TODO: Add your control notification handler code here
  
}


HBRUSH CPassDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here
//	if(nCtlColor != CTLCOLOR_EDIT )		
//	{
////		pDC->SetTextColor(RGB(200,200,200));
//		pDC->SetBkColor (RGB(20,100,200));
//		return CreateSolidBrush(RGB(20,100,200));
//	}
	
	  if(nCtlColor==CTLCOLOR_DLG)
		   return hbr;
       
	  else if(nCtlColor ==CTLCOLOR_STATIC )
	   {
               pDC->SetBkMode(TRANSPARENT);
	  	    return (HBRUSH)::GetStockObject(NULL_BRUSH);
		}
   	
	
	// TODO: Return a different brush if the default is not desired
	return hbr;
}


void CPassDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	if (m_pBmp)
	{
		m_pBmp->DeleteObject();
		delete m_pBmp;
		m_pBmp = NULL;

	}
		
}

void CPassDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	CRect rect;
	GetClientRect(&rect);
	dc.SetBkMode(TRANSPARENT);
	if (m_pBmp != NULL)
	{
		BITMAP bm;
		CDC dcMem;
		VERIFY(m_pBmp->GetObject(sizeof(BITMAP), (LPVOID)&bm));
		dcMem.CreateCompatibleDC(NULL);
		CBitmap* pOldBitmap = dcMem.SelectObject(m_pBmp);
		
		for (register int nX = 0; nX < rect.Width(); nX += bm.bmWidth)
			for (register int nY = 0; nY < rect.Height(); nY += bm.bmHeight)
				dc.BitBlt(nX, nY, bm.bmWidth, bm.bmHeight, &dcMem, 0, 0, SRCCOPY);
			
			dcMem.SelectObject(pOldBitmap);
	}	
}


void CPassDlg::OnPassSave() 
{
// TODO: Add your control notification handler code here
//	CFrameWnd* pWnd=(CFrameWnd*)AfxGetMainWnd();
//	CMarktiDoc* pDoc = (CMarktiDoc*)pWnd->GetActiveDocument();

	GetDlgItemText(IDC_NEW_PASS,re_enter[nLevel]);
  	if(nLevel==0)
		_mbscpy(strpass.chLevel0,(unsigned char*)(LPSTR)(LPCTSTR)re_enter[0]);
	if(nLevel==1)
		_mbscpy(strpass.chLevel1,(unsigned char*)(LPSTR)(LPCTSTR)re_enter[1]);
	if(nLevel==2)
		_mbscpy(strpass.chLevel2,(unsigned char*)(LPSTR)(LPCTSTR)re_enter[2]);

    WritePassFile();
   //((CButton*)GetDlgItem(IDC_PASS_SAVE))->EnableWindow(false);	
}

void CPassDlg::ReadPassFile()
{
// BYTE*   temp;
// CString   cmd;
// 에서 cmd 의 값을 temp에 할당하려 할때.

// temp=new BYTE[100];
// temp=(LPBYTE)(LPCSTR)cmd;
// delete []temp;


	CString strOrigPasswd;
	memset(&strpass,0,sizeof(strpass));

	strOrigPasswd = AfxGetApp()->GetProfileString( _T("ACCESS"), _T("OPERATOR"), NULL );
	memcpy(strpass.chLevel0 ,strOrigPasswd,strOrigPasswd.GetLength());

	strOrigPasswd = AfxGetApp()->GetProfileString( _T("ACCESS"), _T("ENGINEER"), NULL );
	memcpy(strpass.chLevel1 ,strOrigPasswd,strOrigPasswd.GetLength());

	strOrigPasswd = AfxGetApp()->GetProfileString( _T("ACCESS"), _T("ADMINISTRATOR"), NULL );
	memcpy(strpass.chLevel2 ,strOrigPasswd,strOrigPasswd.GetLength()); 

	strOrigPasswd = AfxGetApp()->GetProfileString( _T("ACCESS"), _T("PROGRAMER"), NULL );
	memcpy(strpass.chLevel3 ,strOrigPasswd,strOrigPasswd.GetLength()); 

	

//	memset(&strpass,0,sizeof(strpass));
// 	HANDLE fd=CreateFile("pass.dat",GENERIC_READ,
// 			0,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
// 
// 	if(fd==INVALID_HANDLE_VALUE)
// 	{ 
// 		//AfxMessageBox("File Create Fail.");
//  //       memset(&strpass,0,sizeof(strpass));
// 		return ;
// 	}
// 	DWORD len;
// 	ReadFile(fd,&strpass,sizeof(strpass),&len,NULL);
// 	CloseHandle(fd);
}


void CPassDlg::WritePassFile()
{
 //   CPassDlg Passdlg;

	Str_Operator =  strpass.chLevel0;
	Str_Engineer = strpass.chLevel1;
	Str_Administrator = strpass.chLevel2;
	Str_Programmer = strpass.chLevel3;
	AfxGetApp()->WriteProfileString( _T("ACCESS"), _T("OPERATOR"), Str_Operator );
	AfxGetApp()->WriteProfileString( _T("ACCESS"), _T("ENGINEER"), Str_Engineer );
	AfxGetApp()->WriteProfileString( _T("ACCESS"), _T("ADMINISTRATOR"), Str_Administrator);
	AfxGetApp()->WriteProfileString( _T("ACCESS"), _T("PROGRAMER"), Str_Programmer );

// 	HANDLE fd=CreateFile("pass.dat",GENERIC_READ|GENERIC_WRITE,
// 			0,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
// 
// 	if(fd==INVALID_HANDLE_VALUE)
// 	{
// //		AfxMessageBox("File Create Fail.");
// 		return ;
// 	}
// 	DWORD len;
// 	WriteFile(fd,&strpass,sizeof(strpass),&len,NULL);
// 	CloseHandle(fd);
}
