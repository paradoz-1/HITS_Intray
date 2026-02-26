// ChildFrm.cpp : implementation of the CChildFrame class
//

#include "stdafx.h"
#include "HITS.h"

#include "ChildFrm.h"
#include "Scrn3ChildFrm.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CScrn1ChildFrm

IMPLEMENT_DYNCREATE(CScrn3ChildFrame, CChildFrame)

BEGIN_MESSAGE_MAP(CScrn3ChildFrame, CChildFrame)
	//{{AFX_MSG_MAP(CScrn3ChildFrame)
	ON_WM_CREATE()
	ON_WM_TIMER()
	ON_COMMAND(IDM_IMG_OPEN, OnImgOpen)
	ON_COMMAND(IDM_IMG_SAVE, OnImgSave)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CChildFrame construction/destruction


CScrn3ChildFrame::CScrn3ChildFrame()
{
	// TODO: add member initialization code here
	strTitle = "Rear QC Vision System";
	strInfo = "";
	ImgIndex=0;
	ImgSelecting=0;
}
CScrn3ChildFrame::~CScrn3ChildFrame()
{
//	AfxMessageBox("CScrn3ChildFrame");
	//	m_font.DeleteObject();
}

BOOL CScrn3ChildFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs
    cs.style &= ~(WS_MAXIMIZEBOX |WS_MINIMIZEBOX |WS_SYSMENU); 
      //cs.style &= ~(WS_MAXIMIZEBOX |WS_MINIMIZEBOX |WS_SYSMENU); 
	  cs.style &= ~FWS_ADDTOTITLE ;
     return CChildFrame::PreCreateWindow(cs);

}



/////////////////////////////////////////////////////////////////////////////
// CChildFrame diagnostics

#ifdef _DEBUG
void CScrn3ChildFrame::AssertValid() const
{
	CChildFrame::AssertValid();
}

void CScrn3ChildFrame::Dump(CDumpContext& dc) const
{
	CChildFrame::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CChildFrame message handlers
int CScrn3ChildFrame::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CChildFrame::OnCreate(lpCreateStruct) == -1)
		return -1;
	 CRect r=pFrame1->GetWindowSize();
   	 SetWindowPos(NULL,1,38,r.Width()-r.Width()/3,r.Height()-r.Height()/3,SWP_SHOWWINDOW);
     //StatusBarCreate("Big Ball","Small Ball");
	 //pStatic->SetWindowText("0");
	 SetTimer(0,1000,NULL);
	return 0;
}

void CScrn3ChildFrame::TitleDisplay(CString str)
{
     SetWindowText(str);
}


void CScrn3ChildFrame::ContextMenu()
{
        CRect r;
        GetWindowRect(r); 
		CPoint point(r.right,r.top+25);
        CMenu menu;
		VERIFY(menu.LoadMenu(IDR_MENU3));
        
		CMenu* pPopup = menu.GetSubMenu(0);
		ASSERT(pPopup != NULL);
		CWnd* pWndPopupOwner = this;

		while (pWndPopupOwner->GetStyle() & WS_CHILD)
			pWndPopupOwner = pWndPopupOwner->GetParent();
//        pView1->CheckMenuItem(1,MF_CHECKED | MF_BYPOSITION);
		//pView1->CheckPopupMenuStatuc(pPopup,0);
		//pDoc1->DlgVisNum=0;
		//if(!pDoc1->bTeachMode1)
		 pPopup->TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, pWndPopupOwner);
		 DrawMenuBar();
}

void CScrn3ChildFrame::ZoomState(int state)
{
   if(state==2) pImgScrnView3->ZoomInOutandFit(2);
   if(state==0) pImgScrnView3->ZoomInOutandFit(0);
   if(state==1) pImgScrnView3->ZoomInOutandFit(1);
}



void CScrn3ChildFrame::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	KillTimer(0);
	if(pImgScrnView3 != NULL)
	{
		 pImgScrnView3->pChildFrame = this;
		 CRect r=pFrame1->GetWindowSize();
   	     //SetWindowPos(NULL,1,36,350,673,SWP_SHOWWINDOW);
		 int sx,sy,dx,dy;
		 sx=Wconfig.Cam2PosRect.left;
	     sy=Wconfig.Cam2PosRect.top;

	     dx = Wconfig.Cam2PosRect.right-Wconfig.Cam2PosRect.left;
	     dy = Wconfig.Cam2PosRect.bottom-Wconfig.Cam2PosRect.top;

		if((dx)<30 || sx+dx<0 || sy+dy<0) 
		{
			sx=550;sy=550; dx=200; dy=200; 
		}
		SetWindowPos(NULL,sx,sy,dx,dy,SWP_SHOWWINDOW);

		pImgScrnView3->SetupScrollbars();
		ZoomState(2);    //All
	}

	else TRACE("pImgScrnView3 =NULL-CScrn1ChildFrame3-OnTimer");

	CChildFrame::OnTimer(nIDEvent);
}
void CScrn3ChildFrame::StatusBarCreate(CString strfirstname, CString strsecname)
{
    
}


void CScrn3ChildFrame::OnImgOpen() 
{
	// TODO: Add your command handler code here
	char fname[255];
	char  szFilter[] = "Files (*.bmp)|*.bmp |Bmp Files (*.bmp)|*.bmp|All Files (*.*)|*.*||";
	//CSingulationApp *App=(CSingulationApp*)AfxGetApp();
	CFileDialog dlg(TRUE,"","*.bmp",OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
	if(dlg.DoModal()==IDOK){
		strcpy_s(fname,dlg.GetFileName());
		short ftype = FindFileType(fname);
		if(!ftype)return;
		if(ftype==12)
		{
           LoadImage(fname,2);
		   pImgScrnView3->GraphicReset();
		   pImgScrnView3->Invalidate();
		}
	}
}



void CScrn3ChildFrame::OnImgSave() 
{
	// TODO: Add your command handler code here
	char fname[255];
	char  szFilter[] = "Files (*.bmp)|*.bmp |Bmp Files (*.bmp)|*.bmp|All Files (*.*)|*.*||";
	//CSingulationApp *App=(CSingulationApp*)AfxGetApp();
	CFileDialog dlg(false,"","*.bmp",OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
	if(dlg.DoModal()==IDOK){
		strcpy_s(fname,dlg.GetFileName());
		short ftype = FindFileType(fname);
		if(!ftype)return;
		if(ftype==12)
		{
           SaveImge(fname,2);
		}
	}
}



BOOL CScrn3ChildFrame::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if(GetKeyState(VK_MENU) <0 || GetKeyState(VK_CONTROL)<0)
	{
		if(pMsg->wParam == VK_F4) return TRUE;
	}
	
	if(pMsg->wParam ==VK_ESCAPE || pMsg->wParam ==VK_RETURN)
		return true;

	return CChildFrame::PreTranslateMessage(pMsg);
}
