// ParaWindow.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "ParaWindow.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CParaWindow dialog

CParaWindow* pParaWinDlg;
CParaWindow::CParaWindow(CWnd* pParent /*=NULL*/)
	: CDialog(CParaWindow::IDD, pParent)
{
	//{{AFX_DATA_INIT(CParaWindow)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	pCommonParaDlg = NULL;
	pMarkEdgeParaDlg = NULL;
	pMarkTeachParaDlg = NULL;
   // pInOCrParaDlg  = NULL;
}


void CParaWindow::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CParaWindow)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CParaWindow, CDialog)
	//{{AFX_MSG_MAP(CParaWindow)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CParaWindow message handlers


BOOL CParaWindow::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	 if(pMsg->wParam ==VK_ESCAPE || pMsg->wParam ==VK_RETURN) return true;
	 if(GetKeyState(VK_MENU) <0) if(pMsg->wParam == VK_F4) return TRUE;
	   return CDialog::PreTranslateMessage(pMsg);	
	return CDialog::PreTranslateMessage(pMsg);
}

void CParaWindow::OnOK() 
{
	// TODO: Add extra validation here
	
}

BOOL CParaWindow::OnInitDialog() 
{
	CDialog::OnInitDialog();
	// TODO: Add extra initialization here
	
	CRect Wr;
	GetWindowRect(&Wr);
	SetWindowPos(NULL, 10, 30, Wr.Width(), Wr.Height(), SWP_SHOWWINDOW);
	pParaWinDlg =this;

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

/*void CParaWindow::OnInletParaWindow() 
{
	// TODO: Add your control notification handler code here
	if(pFrame1->pParaSheet==NULL)
	{
		  pFrame1->pParaSheet= new CParaSheet("Parameter Sheet",this,0,0);
		  pFrame1->pParaSheet->Create(this);//WS_SYSMENU | WS_POPUP | WS_CAPTION | DS_MODALFRAME  | WS_VISIBLE |WS_EX_CONTEXTHELP  );
		  
	}
	
	else  
	{
		   pFrame1->pParaSheet->SetActiveWindow();	
		   pFrame1->pParaSheet->ShowWindow(SW_SHOW);
           
	}
}

void CParaWindow::OnMarkParaWindow() 
{
	// TODO: Add your control notification handler code here
	
	if(pFrame1->pParaSheet==NULL)
	{
		  pFrame1->pParaSheet= new CParaSheet("Parameter Sheet",this,0,1);
		  pFrame1->pParaSheet->Create(this);//WS_SYSMENU | WS_POPUP | WS_CAPTION | DS_MODALFRAME  | WS_VISIBLE |WS_EX_CONTEXTHELP  );
	}
	else
	{
		pFrame1->pParaSheet->SetActiveWindow();	
	    pFrame1->pParaSheet->ShowWindow(SW_SHOW);
	}
}
*/

BEGIN_EVENTSINK_MAP(CParaWindow, CDialog)
    //{{AFX_EVENTSINK_MAP(CParaWindow)
	ON_EVENT(CParaWindow, IDC_MARK_PARA_WINDOW, -600 /* Click */, OnClickMarkParaWindow, VTS_NONE)
	ON_EVENT(CParaWindow, IDC_CLOSE, -600 /* Click */, OnClickClose, VTS_NONE)
	ON_EVENT(CParaWindow, IDC_COMM_PARA_WINDOW, -600 /* Click */, OnClickCommParaWindow, VTS_NONE)
	ON_EVENT(CParaWindow, IDC_OCR_PARA_WINDOW, -600 /* Click */, OnClickOcrParaWindow, VTS_NONE)
	ON_EVENT(CParaWindow, IDC_MARK_EDGE_PARA_WINDOW, -600 /* Click */, OnClickMarkEdgeParaWindow, VTS_NONE) //20200722 JW
	ON_EVENT(CParaWindow, IDC_MARK_TEACH_PARA, -600 /* Click */, OnClickMarkTeachParaWindow, VTS_NONE) //20200722 JW
//	ON_EVENT(CParaWindow, IDC_COMM_PARA_WINDOW, 3 /* BeforeDragOver */, OnBeforeDragOverCommParaWindow, VTS_DISPATCH VTS_DISPATCH VTS_R4 VTS_R4 VTS_I4 VTS_DISPATCH VTS_I2)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()
	


void CParaWindow::OnClickMarkParaWindow() 
{
	// TODO: Add your control notification handler code here
	
	if(pFrame1->pParaSheet == NULL)
	{
		pFrame1->pParaSheet= new CParaSheet("Mark Parameter", this, 0, 1);
		pFrame1->pParaSheet->Create(this);//WS_SYSMENU | WS_POPUP | WS_CAPTION | DS_MODALFRAME  | WS_VISIBLE |WS_EX_CONTEXTHELP  );
	}
	
	else
	{
		pFrame1->pParaSheet->SetActiveWindow();	
		pFrame1->pParaSheet->ShowWindow(SW_SHOW);
	}
	
   
}

void CParaWindow::OnClickClose() 
{
	// TODO: Add your control notification handler code here
	if( ( pFrame1->pParaSheet != NULL ) || ( pCommonParaDlg != NULL ) )
	{	// OCR 이나 Mark 를 관리하는 파라미터 대화 상자 혹은
		// 공통 파라미터 대화상자가 열렸을 경우 두 상자가 열려 있을 경우

		if(pFrame1->pParaSheet != NULL)
		{	// OCR 과 Mark 의 파라미터를 관리하는 대화상자를 닫는다.
			pFrame1->pParaSheet->DestroyWindow();
			delete pFrame1->pParaSheet;
			pFrame1->pParaSheet =NULL;
		}
		if(pCommonParaDlg != NULL)
		{	// 공통 파라미터 대화상자를 닫는다.
			pCommonParaDlg->DestroyWindow();
			delete pCommonParaDlg;
			pCommonParaDlg = NULL;
		}
		if(pMarkEdgeParaDlg != NULL)
		{	// Mark Edge 파라미터 대화상자를 닫는다.
			pMarkEdgeParaDlg->DestroyWindow();
			delete pMarkEdgeParaDlg;
			pMarkEdgeParaDlg = NULL;
		}
		if(pMarkTeachParaDlg != NULL)
		{	// Mark Edge 파라미터 대화상자를 닫는다.
			pMarkTeachParaDlg->DestroyWindow();
			delete pMarkTeachParaDlg;
			pMarkTeachParaDlg = NULL;
		}
    }

	//Jun's	// 메뉴버튼을 살린다.
//	pFrame1->MenuDlg.MenuEnable(5);

	
	CDialog::OnOK();
}

void CParaWindow::OnClickCommParaWindow() 
{
	// TODO: Add your control notification handler code here
	if(pCommonParaDlg == NULL)
	{
		pCommonParaDlg =new CCommonPara(this);
		pCommonParaDlg->Create(IDD_COMMON_PARA, this);
		pCommonParaDlg->ShowWindow(SW_SHOW);	  
	}
	else  
	{
		pCommonParaDlg->ShowWindow(SW_SHOW);
		pCommonParaDlg->SetFocus();
	}
}

void CParaWindow::OnClickOcrParaWindow() 
{
	// TODO: Add your control notification handler code here
/*	if(pInOCrParaDlg == NULL)
	{
		pInOCrParaDlg =new CInOcrPara(this);
		pInOCrParaDlg->Create(IDD_INOCR_PARA, this);
		pInOCrParaDlg->ShowWindow(SW_SHOW);	  
	}
	else  
	{
		pInOCrParaDlg->ShowWindow(SW_SHOW);
		pInOCrParaDlg->SetFocus();
	}
*/

	if(pFrame1->pParaSheet == NULL)
	{
		pFrame1->pParaSheet= new CParaSheet("OCR Parameter", this, 0, 0);
		pFrame1->pParaSheet->Create(this);//WS_SYSMENU | WS_POPUP | WS_CAPTION | DS_MODALFRAME  | WS_VISIBLE |WS_EX_CONTEXTHELP  );
	}
	
	else
	{
		pFrame1->pParaSheet->SetActiveWindow();	
		pFrame1->pParaSheet->ShowWindow(SW_SHOW);
	}
	
	
}

void CParaWindow::OnClickMarkEdgeParaWindow() 
{
	// TODO: Add your control notification handler code here

	if(pMarkEdgeParaDlg == NULL)
	{
		pMarkEdgeParaDlg= new CMarkEdgePara(this);
		pMarkEdgeParaDlg->Create(IDD_MARK_EDGE_PARA, this);
		pMarkEdgeParaDlg->ShowWindow(SW_SHOW);
	}

	else
	{
		pMarkEdgeParaDlg->ShowWindow(SW_SHOW);
		pMarkEdgeParaDlg->SetFocus();
	}	
}

void CParaWindow::OnClickMarkTeachParaWindow() 
{
	// TODO: Add your control notification handler code here

	if(pMarkTeachParaDlg == NULL)
	{
		pMarkTeachParaDlg= new CMarkTeachPara(this);
		pMarkTeachParaDlg->Create(IDD_MARK_TEACH_PARA, this);
		pMarkTeachParaDlg->ShowWindow(SW_SHOW);
	}

	else
	{
		pMarkTeachParaDlg->ShowWindow(SW_SHOW);
		pMarkTeachParaDlg->SetFocus();
	}	
}

