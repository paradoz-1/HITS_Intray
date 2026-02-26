// ErrMsg.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "ErrMsg.h"
#include "ErrMsgDef.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CErrMsg dialog

typedef  struct
{
   char strShoot[MAXERR_NUM][3000];
   char strCaution[MAXERR_NUM][3000];
   char strEName[MAXERR_NUM][50];
   int  ErrItemNum;
   //char* strInspItem[10];
}_ERRNAME;

_ERRNAME ErrCf;

CErrMsg::CErrMsg(CWnd* pParent /*=NULL*/)
	: CDialog(CErrMsg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CErrMsg)
	m_strErrCaution = _T("");
	m_strErrName = _T("");
	m_strErrNum = _T("");
	m_strErrShoot = _T("");
	m_ChkTShoot = FALSE;
	//}}AFX_DATA_INIT
	ErrIndex=0;
	Cnt=0;
	CString str;
	for(int i=0; i<MAXERR_NUM; i++)
	{
	  str.Format("%d",i);
	  //ErrCf.strEName[i]=str;
	  //ErrCf.strCaution[i]="정의 되어 있지 않습니다.";
	  strcpy_s(ErrCf.strEName[i],"정의 되어 있지 않습니다.");
	  strcpy_s(ErrCf.strCaution[i],"정의 되어 있지 않습니다.");
	  strcpy_s(ErrCf.strShoot[i],"정의 되어 있지 않습니다.");
	}


	//Error 안났을 경우 이걸로 대체.
	strcpy_s(ErrCf.strEName[0],"");
	strcpy_s(ErrCf.strCaution[0],"");
	strcpy_s(ErrCf.strShoot[0],"");
    LoadFile();
	bInitial=false;
	bResizing=false;
}


void CErrMsg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CErrMsg)
	DDX_Control(pDX, IDC_MSG_LIST2, m_MsgPreList);
	DDX_Control(pDX, IDC_ERR_SHOOT, c_ErrShoot);
	DDX_Control(pDX, IDC_ERR_NAME, c_ErrName);
	DDX_Control(pDX, IDC_ERR_CAUTION, c_ErrCaution);
	DDX_Control(pDX, IDC_MSG_LIST, m_MsgList);
	DDX_Text(pDX, IDC_ERR_CAUTION, m_strErrCaution);
	DDX_Text(pDX, IDC_ERR_NAME, m_strErrName);
	DDX_Text(pDX, IDC_ERR_NUM, m_strErrNum);
	DDX_Text(pDX, IDC_ERR_SHOOT, m_strErrShoot);
	DDX_Check(pDX, IDC_CHK_TSHOOT, m_ChkTShoot);
	DDX_Control(pDX, IDC_PARTIAL_CLEAR, m_PartialClear);
	DDX_Control(pDX, IDC_OCR_CLEAR, m_OCRClear);
	DDX_Control(pDX, IDC_OCR_RECHECK, m_OCRReCheck);
	DDX_Control(pDX, IDC_LABEL_FONT_TYPE, m_LbFontType);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CErrMsg, CDialog)
	//{{AFX_MSG_MAP(CErrMsg)
	ON_BN_CLICKED(IDC_MOVE_FIRST, OnMoveFirst)
	ON_BN_CLICKED(IDC_MOVE_PRE, OnMovePre)
	ON_BN_CLICKED(IDC_MOVE_NEXT, OnMoveNext)
	ON_BN_CLICKED(IDC_MOVE_END, OnMoveEnd)
	ON_BN_CLICKED(IDC_SAVE, OnSave)
	ON_WM_SIZE()
	ON_WM_SIZING()
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_CHK_TSHOOT, OnChkTshoot)
	ON_WM_SYSCOMMAND()
	ON_BN_CLICKED(IDC_CLEAR, OnClear)
	ON_BN_CLICKED(IDC_PRECLEAR, OnPreclear)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_PRECLEAR2, &CErrMsg::OnBnClickedPreclear2)
	ON_BN_CLICKED(IDC_PRECLEAR3, &CErrMsg::OnBnClickedPreclear3)
	ON_BN_CLICKED(IDC_PARTIAL_CLEAR, &CErrMsg::OnBnClickedPartialClear)
	ON_BN_CLICKED(IDC_OCR_CLEAR, &CErrMsg::OnBnClickedOcrClear)
	ON_BN_CLICKED(IDC_OCR_RECHECK, &CErrMsg::OnBnClickedOcrRecheck)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CErrMsg message handlers

void CErrMsg::Init()
{

}


void CErrMsg::LoadFile()
{
	CString buf;
	memset(&ErrCf,0,sizeof(_ERRNAME));
	HANDLE fd=CreateFile("C:\\Hitvwork\\EMsg.dat",GENERIC_READ|GENERIC_WRITE,
			0,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
	if(fd == INVALID_HANDLE_VALUE )
	{ 
//		AfxMessageBox("File Create Fail.");
		return ;
	}
	else
	{
		 
		buf.Format("<EMsg.dat> file open O.K!");
		//pView1->pMsgDisp.AddMessage(buf);
	}
	DWORD len;
	ReadFile(fd,&ErrCf,sizeof(_ERRNAME),&len,NULL);
	CloseHandle(fd);
}

void CErrMsg::SaveFile()
{
	CString buf;
	HANDLE fd=CreateFile("C:\\HitvWork\\EMsg.dat",GENERIC_READ|GENERIC_WRITE,
			0,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
	if(fd==INVALID_HANDLE_VALUE)
	{
//		AfxMessageBox("File Create Fail.");
		return ;
	}
	else
	{
		buf.Format("<EMsg.dat> file save O.K!");
		//pView1->pMsgDisp.AddMessage(buf);
	}
	DWORD len;
	WriteFile(fd,&ErrCf,sizeof(_ERRNAME),&len,NULL);
	CloseHandle(fd);

}

void CErrMsg::SetError(int err)
{

}

void CErrMsg::OnMoveFirst() 
{
	// TODO: Add your control notification handler code here
	ErrIndex=0;
	Update();
}

void CErrMsg::OnMovePre() 
{
	// TODO: Add your control notification handler code here
	if(ErrIndex>0)
		ErrIndex--;

	Update();
}

void CErrMsg::OnMoveNext() 
{
	// TODO: Add your control notification handler code here
	if(ErrIndex<MAXERR_NUM-1)
		ErrIndex++;

	Update();
}

void CErrMsg::OnMoveEnd() 
{
	// TODO: Add your control notification handler code here
	ErrIndex=MAXERR_NUM-1;
	Update();
}

void CErrMsg::OnSave() 
{
	// TODO: Add your control notification handler code here
    UpdateData(true);
	int m=ErrIndex;
    strcpy_s(ErrCf.strEName[m],m_strErrName.operator LPCTSTR());
	strcpy_s(ErrCf.strCaution[m],m_strErrCaution.operator LPCTSTR());
	strcpy_s(ErrCf.strShoot[m],m_strErrShoot.operator LPCTSTR());
    SaveFile();
}


void CErrMsg::Update()
{
    int m =ErrIndex; 
	CString str;
	str.Format("%d",m);
	m_strErrNum     =str;
   	m_strErrName    =ErrCf.strEName[m];
	m_strErrCaution =ErrCf.strCaution[m];
	m_strErrShoot   =ErrCf.strShoot[m];

	SetDlgItemText(IDC_ERR_NUM,m_strErrNum);
	SetDlgItemText(IDC_ERR_NAME,m_strErrName);
	SetDlgItemText(IDC_ERR_CAUTION,m_strErrCaution);
	SetDlgItemText(IDC_ERR_SHOOT,m_strErrShoot);

 	//UpdateData(false);
}

void CErrMsg::FindCarReturn(CString str)
{
	CString msg;
    for(int i=0; i<str.GetLength(); i++)
	{
        if(str.GetAt(i) ==0x0d)
		{
			m_MsgList.AddString(msg);
			
			Cnt++;
			msg="";
		}
		else
			msg+=str.GetAt(i);  
	}
    
	if(Cnt>1000)
	{
		m_MsgList.ResetContent();
		
		Cnt=0;
	}
}


void CErrMsg::AddMessage(CString strmsg,int Err)
{   
	bool bError = false;
	if( Err > 0 )
		bError = true;

	if(bError ==  true)
	{
		m_MsgList.AddString(strmsg);
		FindCarReturn(strmsg);
		m_MsgList.SendMessage(WM_VSCROLL, SB_BOTTOM, 0);
	//	ErrIndex =Err;
	}
	if (bError ==  false)
	{
		m_MsgPreList.AddString(strmsg);
		FindCarReturn(strmsg);
		m_MsgPreList.SendMessage(WM_VSCROLL, SB_BOTTOM, 0);
	//	ErrIndex =Err;
	}
	       
	Update();
}



void CErrMsg::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
	
	// TODO: Add your message handler code here
	if(bInitial && bResizing)
	{
      /* CRect r; int ddx,ddy;
	   CRect r1,r2,r3,r4;
       GetWindowRect(r);
	   ddx =r.Width()-WRect.Width();
	   ddy =r.Height()-WRect.Height();
       
	   c_ErrShoot.GetClientRect(r1);
	   c_ErrName.GetClientRect(r2);
	   c_ErrCaution.GetClientRect(r3);
	   m_MsgList.GetClientRect(r4);

	   //c_ErrShoot.SetWindowPos(NULL,r1.left,r1.top,r1.Width()+ddx,r1.Height()+ddy,SWP_SHOWWINDOW);
	   //c_ErrName.SetWindowPos(NULL,r2.left,r2.top,r2.Width()+ddx,r2.Height()+ddy,SWP_SHOWWINDOW);
	   //c_ErrCaution.SetWindowPos(NULL,r3.left,r3.top,r3.Width()+ddx,r3.Height()+ddy,SWP_SHOWWINDOW);
	   m_MsgList.MoveWindow(r4.left,r4.top,r4.Width()+ddx,r4.Height()+ddy,0);
	   bResizing=false;
	   WRect=r;*/
	}
}

BOOL CErrMsg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here

	int sx =0, sy =0, dx =0, dy =0;
	sx =Wconfig.ErrMsgRect.left;
	sy =Wconfig.ErrMsgRect.top;

	dx =Wconfig.ErrMsgRect.right  -Wconfig.ErrMsgRect.left;
	dy =Wconfig.ErrMsgRect.bottom -Wconfig.ErrMsgRect.top;

	if((dx < 30) || (dy < 50)) 
	{
		sx =3;     sy =357; 
		dx =350;    dy =236; 
	}

	SetWindowPos(NULL, sx, sy, dx, dy, SWP_SHOWWINDOW);

	GetWindowRect(WRect);
	bInitial =true;

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CErrMsg::OnSizing(UINT fwSide, LPRECT pRect) 
{
	CDialog::OnSizing(fwSide, pRect);
	
	// TODO: Add your message handler code here
	bResizing=true;	
}

void CErrMsg::OnDestroy() 
{
	CDialog::OnDestroy();
	// TODO: Add your message handler code here
	CRect rect;
	GetWindowRect(rect);
	Wconfig.ErrMsgRect.left = rect.left;
	Wconfig.ErrMsgRect.top = rect.top;
	Wconfig.ErrMsgRect.right = rect.right;
	Wconfig.ErrMsgRect.bottom = rect.bottom;	
}

void CErrMsg::OnChkTshoot() 
{
	return; // TODO: Add your control notification handler code here
	UpdateData(true);
	
	CRect r;
	GetWindowRect(r);

	/*if(m_ChkTShoot)
	    SetWindowPos(NULL, r.left, r.top, WRect.Width(), 445, SWP_SHOWWINDOW);
	else
		SetWindowPos(NULL, r.left, r.top, WRect.Width(), WRect.Height(), SWP_SHOWWINDOW);
		*/
	if(m_ChkTShoot)    // 윈도우 창 고정 요청 
	    SetWindowPos(NULL, 3, 357, 350, 515, SWP_SHOWWINDOW);
	else
		SetWindowPos(NULL, 3, 357, 350, 225, SWP_SHOWWINDOW);


}

void CErrMsg::OnSysCommand(UINT nID, LPARAM lParam) 
{
	// TODO: Add your message handler code here and/or call default
	
	CDialog::OnSysCommand(nID, lParam);
}

BOOL CErrMsg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	if(pMsg->wParam ==VK_ESCAPE || pMsg->wParam ==VK_RETURN) return true;
	if(GetKeyState(VK_MENU) <0) if(pMsg->wParam == VK_F4) return TRUE;
	    return CDialog::PreTranslateMessage(pMsg);	

}

void CErrMsg::OnClear() 
{
	// TODO: Add your control notification handler code here
		m_MsgList.ResetContent();
		Cnt =0;
}

void CErrMsg::OnPreclear() 
{
	// TODO: Add your control notification handler code here
	//pre 쪽 clear 상명
	m_MsgPreList.ResetContent();
	Cnt =0;
}

void CErrMsg::ClearPreMsg()
{
	m_MsgPreList.ResetContent();

	Cnt = 0;
}

void CErrMsg::ClearFinalMsg()
{
	m_MsgList.ResetContent();
	Cnt = 0;
}


void CErrMsg::OnBnClickedPreclear2()
{
//	pFrame1->GigeCam.bStop = FALSE;
//	pFrame1->GigeCam.Grab(0);
//	pFrame1->GigeCam.Grab(1);
	pFrame1->GigeCam.Live(0);
	pFrame1->GigeCam.Live(1);
}


void CErrMsg::OnBnClickedPreclear3()
{
//	pFrame1->GigeCam.bStop = TRUE;
	pFrame1->GigeCam.Idle(0);
	pFrame1->GigeCam.Idle(1);
}


void CErrMsg::OnBnClickedPartialClear()
{
	pFrame1->LanInface.WritePreEmptyClear();
	pFrame1->MBoard.Insp2.bEmpChk = FALSE;
	pFrame1->MBoard.Insp2.bPreEmpInsp = FALSE;
//	pFrame1->PostMessage( USER_MESSAGE, MARK, 0 );


}


void CErrMsg::OnBnClickedOcrClear()
{
	pFrame1->LanInface.WriteFinalOcrReadClear();
}


void CErrMsg::OnBnClickedOcrRecheck()
{
	pFrame1->MarkProc.bMarkOCR = FALSE;
}
