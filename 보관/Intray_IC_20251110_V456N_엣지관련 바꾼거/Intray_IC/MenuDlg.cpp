// MenuDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Hits.h"
#include "MenuDlg.h"
#include "HitsDoc.h"
#include "HitsView.h"
#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMenuDlg dialog


CMenuDlg::CMenuDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CMenuDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMenuDlg)

	//}}AFX_DATA_INIT
}


void CMenuDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMenuDlg)
//	DDX_Control(pDX, IDC_MENU_EXIT, m_Exit);
//	DDX_Control(pDX, IDC_MENU_ACCOUNT, m_Account);
//	DDX_Control(pDX, IDC_MENU_OPTION, m_Option);
//	DDX_Control(pDX, IDC_MENU_DIO, m_Dio);
//	DDX_Control(pDX, IDC_MENU_PARAMETER, m_Parameter);
//	DDX_Control(pDX, IDC_MENU_STOP, m_Stop);
//	DDX_Control(pDX, IDC_MENU_DRY_RUN, m_DryRun);
//	DDX_Control(pDX, IDC_MENU_AUTO_RUN, m_AutoRun);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMenuDlg, CDialog)
	//{{AFX_MSG_MAP(CMenuDlg)
	ON_WM_PAINT()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMenuDlg message handlers

bool CMenuDlg::SetBitmap(UINT ID)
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


BOOL CMenuDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	m_pBmp = NULL;

	// TODO: Add extra initialization here

	SetWindowPos(NULL,1,966,1276,58,SWP_SHOWWINDOW);

	CreateMenuButton();

	SetBitmap(IDB_M_BA_TANG);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}                                                                      



BOOL CMenuDlg::PreTranslateMessage(MSG* pMsg) 
{
   if(pMsg->wParam ==VK_ESCAPE || pMsg->wParam ==VK_RETURN) return true;
	if(GetKeyState(VK_MENU) <0) if(pMsg->wParam == VK_F4) return TRUE;
	return CDialog::PreTranslateMessage(pMsg);	
}


void CMenuDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here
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
	// Do not call CDialog::OnPaint() for painting messages
}

void CMenuDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	if (m_pBmp)
	{
		m_pBmp->DeleteObject();
		delete m_pBmp;
		m_pBmp = NULL;

	}
}

void CMenuDlg::CreateMenuButton()
{
	CRect rect;
	GetClientRect(&rect);

	int nStartX = 160;
	
	int nStartY = 2;
	int nEndY = 45;

	int noffSetX = 0;
	
	//File Manager		160
	m_Bit_FileManager.Create("", WS_CHILD|WS_VISIBLE|BS_OWNERDRAW, CRect(0, nStartY,  160,  nEndY), this, IDM_FILE_MANAGER);
	m_Bit_FileManager.LoadBitmaps(IDB_FILEUP, IDB_FILEDN,IDB_FILEUP,IDB_FILEGRAY);
	
	//PreAuto_Run  //Size 160
	m_Bit_PreAutoRun.Create("", WS_CHILD|WS_VISIBLE|BS_OWNERDRAW, CRect(nStartX, nStartY,  nStartX+160,  nEndY), this, IDM_PREAUTO);
	m_Bit_PreAutoRun.LoadBitmaps(IDB_M_PREAUTO_RUN_UP, IDB_M_PREAUTO_RUN_DOWN,IDB_M_PREAUTO_RUN_UP,IDB_M_PREAUTO_RUN_GRAY);
	nStartX = nStartX + noffSetX + 160;

	//Parameter		160
	m_Bit_Parameter.Create("", WS_CHILD|WS_VISIBLE|BS_OWNERDRAW, CRect(nStartX,  nStartY, nStartX + 160, nEndY), this, IDM_PARA);
	m_Bit_Parameter.LoadBitmaps(IDB_M_PARAMETER_UP, IDB_M_PARAMETER_DOWN,IDB_M_PARAMETER_UP,IDB_M_PARAMETER_GRAY);
	nStartX = nStartX + noffSetX + 160;
	
	//FinalAuto_run		160
	m_Bit_FinAutoRun.Create("", WS_CHILD|WS_VISIBLE|BS_OWNERDRAW, CRect(nStartX, nStartY,  nStartX+160,  nEndY), this, IDM_FINAUTO);
	m_Bit_FinAutoRun.LoadBitmaps(IDB_M_FINAUTO_RUN_UP, IDB_M_FINAUTO_RUN_DOWN,IDB_M_FINAUTO_RUN_UP,IDB_M_FINAUTO_RUN_GRAY);
	nStartX = nStartX + noffSetX + 160;

	//Dry_Run	//Size 114
	/*m_Bit_DryRun.Create("", WS_CHILD|WS_VISIBLE|BS_OWNERDRAW, CRect(nStartX,  nStartY, nStartX+114, nEndY), this, IDM_DRYRUN);
	m_Bit_DryRun.LoadBitmaps(IDB_M_DRY_RUN_UP, IDB_M_DRY_RUN_DOWN,IDB_M_DRY_RUN_UP,IDB_M_DRY_RUN_GRAY);
	nStartX = nStartX + noffSetX + 114;
	
	//Stop	//Size 90
	m_Bit_Stop.Create("", WS_CHILD|WS_VISIBLE|BS_OWNERDRAW, CRect(nStartX, nStartY,  nStartX+90,  nEndY), this, IDM_AUTO_STOP);
	m_Bit_Stop.LoadBitmaps(IDB_M_STOP_GRAY, IDB_M_STOP_GRAY,IDB_M_STOP_GRAY,IDB_M_STOP_GRAY);
	nStartX = nStartX + noffSetX + 90;
	*/
	

	//Parameter
	//m_Bit_Parameter.Create("", WS_CHILD|WS_VISIBLE|BS_OWNERDRAW, CRect(nStartX,  nStartY, nStartX + 142, nEndY), this, IDM_PARA);
	//m_Bit_Parameter.LoadBitmaps(IDB_M_PARAMETER_UP, IDB_M_PARAMETER_DOWN,IDB_M_PARAMETER_UP,IDB_M_PARAMETER_GRAY);
	//nStartX = nStartX + noffSetX + 142;

	//Dio		160
	m_Bit_Dio.Create("", WS_CHILD|WS_VISIBLE|BS_OWNERDRAW, CRect(nStartX,  nStartY, nStartX + 160, nEndY), this, IDM_DIO);
	m_Bit_Dio.LoadBitmaps(IDB_M_DIO_UP, IDB_M_DIO_DOWN,IDB_M_DIO_UP,IDB_M_DIO_GRAY);
	nStartX = nStartX + noffSetX + 160;

	//Option	160
	m_Bit_Option.Create("", WS_CHILD|WS_VISIBLE|BS_OWNERDRAW, CRect(nStartX,  nStartY, nStartX + 160, nEndY), this, IDM_OPTION);
	m_Bit_Option.LoadBitmaps(IDB_M_OPTION_UP, IDB_M_OPTION_DOWN,IDB_M_OPTION_UP,IDB_M_OPTION_GRAY);
	nStartX = nStartX + noffSetX + 160;

	//Account	//160
	m_Bit_Account.Create("", WS_CHILD|WS_VISIBLE|BS_OWNERDRAW, CRect(nStartX,  nStartY, nStartX + 160, nEndY), this, IDM_ACCOUNT);
	m_Bit_Account.LoadBitmaps(IDB_M_ACCOUNT_UP, IDB_M_ACCOUNT_DOWN,IDB_M_ACCOUNT_UP,IDB_M_ACCOUNT_GRAY);
	nStartX = nStartX + noffSetX + 160;

	//Exit	//160
	m_Bit_Exit.Create("", WS_CHILD|WS_VISIBLE|BS_OWNERDRAW, CRect(nStartX,  nStartY, nStartX + 160, nEndY), this, IDM_EXIT);
	m_Bit_Exit.LoadBitmaps(IDB_M_EXIT_UP, IDB_M_EXIT_DOWN,IDB_M_EXIT_UP,IDB_M_EXIT_GRAY);
	
}


void CMenuDlg::MenuEnable(int type)
{
	
  	switch(type)
	{ 
	 case 0:    //Fin Auto
       //m_Bit_Stop.LoadBitmaps(IDB_M_STOP_UP, IDB_M_STOP_DOWN, IDB_M_STOP_UP, IDB_M_STOP_GRAY);
	   m_Bit_FinAutoRun.LoadBitmaps(IDB_M_FINAUTO_RUN_GRAY, IDB_M_FINAUTO_RUN_GRAY, IDB_M_FINAUTO_RUN_GRAY, IDB_M_FINAUTO_RUN_GRAY);
	   //m_Bit_DryRun.LoadBitmaps(IDB_M_DRY_RUN_GRAY, IDB_M_DRY_RUN_GRAY, IDB_M_DRY_RUN_GRAY, IDB_M_DRY_RUN_GRAY);
       m_Bit_Exit.LoadBitmaps(IDB_M_EXIT_GRAY, IDB_M_EXIT_GRAY, IDB_M_EXIT_GRAY, IDB_M_EXIT_GRAY);

       //m_Bit_Stop.Invalidate();
	   //m_Bit_AutoRun.Invalidate();
	   //m_Bit_DryRun.Invalidate();

	   m_Bit_FinAutoRun.Invalidate();
	   m_Bit_PreAutoRun.Invalidate();
	   m_Bit_Exit.Invalidate();
       
	   //m_Bit_Stop.EnableWindow(true);
	   //m_Bit_AutoRun.EnableWindow(false);
	   //m_Bit_DryRun.EnableWindow(false);

		m_Bit_FileManager.EnableWindow(false);
		m_Bit_Parameter.EnableWindow(false);
		m_Bit_Dio.EnableWindow(false);
		m_Bit_Option.EnableWindow(false);
		m_Bit_Account.EnableWindow(true);
		m_Bit_Exit.EnableWindow(false);
	
	   break;

	   case 1:    //Pre Aut0
       //m_Bit_Stop.LoadBitmaps(IDB_M_STOP_UP, IDB_M_STOP_DOWN, IDB_M_STOP_UP, IDB_M_STOP_GRAY);
	   m_Bit_PreAutoRun.LoadBitmaps(IDB_M_PREAUTO_RUN_GRAY, IDB_M_PREAUTO_RUN_GRAY, IDB_M_PREAUTO_RUN_GRAY, IDB_M_PREAUTO_RUN_GRAY);
	   //m_Bit_DryRun.LoadBitmaps(IDB_M_DRY_RUN_GRAY, IDB_M_DRY_RUN_GRAY, IDB_M_DRY_RUN_GRAY, IDB_M_DRY_RUN_GRAY);
       m_Bit_Exit.LoadBitmaps(IDB_M_EXIT_GRAY, IDB_M_EXIT_GRAY, IDB_M_EXIT_GRAY, IDB_M_EXIT_GRAY);

       //m_Bit_Stop.Invalidate();
	   //m_Bit_AutoRun.Invalidate();
	   //m_Bit_DryRun.Invalidate();
	   m_Bit_FinAutoRun.Invalidate();
	   m_Bit_PreAutoRun.Invalidate();
	   m_Bit_Exit.Invalidate();
       
	   //m_Bit_Stop.EnableWindow(true);
	   //m_Bit_AutoRun.EnableWindow(false);
	   //m_Bit_DryRun.EnableWindow(false);


		m_Bit_FileManager.EnableWindow(false);
		m_Bit_Parameter.EnableWindow(false);
		m_Bit_Dio.EnableWindow(false);
		m_Bit_Option.EnableWindow(false);
		m_Bit_Account.EnableWindow(true);
		m_Bit_Exit.EnableWindow(false);
		
	   break;

	 case 2:    //Final Auto Stop
	   m_Bit_FinAutoRun.LoadBitmaps(IDB_M_FINAUTO_RUN_UP, IDB_M_FINAUTO_RUN_DOWN, IDB_M_FINAUTO_RUN_UP, IDB_M_FINAUTO_RUN_GRAY);
       m_Bit_Exit.LoadBitmaps(IDB_M_EXIT_UP, IDB_M_EXIT_DOWN, IDB_M_EXIT_UP, IDB_M_EXIT_GRAY);


	   m_Bit_FinAutoRun.Invalidate();
	   m_Bit_PreAutoRun.Invalidate();


	   m_Bit_FileManager.EnableWindow(true);
	   m_Bit_Parameter.EnableWindow(true);
	   m_Bit_Dio.EnableWindow(true);
	   m_Bit_Option.EnableWindow(true);
	   m_Bit_Account.EnableWindow(true);
	   m_Bit_Exit.EnableWindow(true);

	   break;

	case 3:    //Pre Auto Stop
	   m_Bit_PreAutoRun.LoadBitmaps(IDB_M_PREAUTO_RUN_UP, IDB_M_PREAUTO_RUN_DOWN, IDB_M_PREAUTO_RUN_UP, IDB_M_PREAUTO_RUN_GRAY);
       m_Bit_Exit.LoadBitmaps(IDB_M_EXIT_UP, IDB_M_EXIT_DOWN, IDB_M_EXIT_UP, IDB_M_EXIT_GRAY);

	   m_Bit_FinAutoRun.Invalidate();
	   m_Bit_PreAutoRun.Invalidate();

	   m_Bit_FileManager.EnableWindow(true);
	   m_Bit_Parameter.EnableWindow(true);
	   m_Bit_Dio.EnableWindow(true);
	   m_Bit_Option.EnableWindow(true);
	   m_Bit_Account.EnableWindow(true);
	   m_Bit_Exit.EnableWindow(true);

	   break;


	   // Jun's 추가 조건. 오토런스타트나 오토런 스탑이외의 버튼에서 메뉴버튼 사용 가/ 불가 여부에 관한 이벤트.
	 case 4:	// 오토런 이외의 버튼을 열고 난 다음에 오토런 스타트를 사용 할수 없게끔하는 조건.
		 // 여기서는 파일 매니져를 사용하였다.
		 
		 m_Bit_FileManager.EnableWindow(false);

		 m_Bit_FinAutoRun.EnableWindow(false);
		 m_Bit_PreAutoRun.EnableWindow(false);

		 m_Bit_Parameter.EnableWindow(false);
		 m_Bit_Dio.EnableWindow(false);
		 m_Bit_Option.EnableWindow(false);
		 m_Bit_Account.EnableWindow(false);
		 m_Bit_Exit.EnableWindow(false);		 
		 break;
	 case 5:	// 오토런 이외의 버튼을 닫고 난 다음에 오토런 스타트를 사용 할수 있게끔하는 조건.
		 m_Bit_FileManager.EnableWindow(true);

		 m_Bit_FinAutoRun.EnableWindow(true);
		 m_Bit_PreAutoRun.EnableWindow(true);

		 m_Bit_Parameter.EnableWindow(true);
		 m_Bit_Dio.EnableWindow(true);
		 m_Bit_Option.EnableWindow(true);
		 m_Bit_Account.EnableWindow(true);
		 m_Bit_Exit.EnableWindow(true);
		 
		 break;

	 default:
		 break;

	}

}
