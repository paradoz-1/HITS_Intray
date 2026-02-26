// ChildFrm.cpp : implementation of the CChildFrame class
//

#include "stdafx.h"
#include "HITS.h"

#include "ChildFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CChildFrame
const int LINEAR_WASH_SEGMENTS = 60;
#define TIMER_REFRESH 0x2
IMPLEMENT_DYNCREATE(CChildFrame, CMDIChildWnd)

BEGIN_MESSAGE_MAP(CChildFrame, CMDIChildWnd)
	//{{AFX_MSG_MAP(CChildFrame)
	ON_WM_CREATE()
	ON_WM_NCPAINT()
	ON_WM_NCACTIVATE()
	ON_WM_WINDOWPOSCHANGING()
	ON_WM_TIMER()
	ON_COMMAND(IDM_DEBUG_WINDOW, OnDebugWindow)
	ON_COMMAND(IDM_ERR_MSG, OnErrMsg)
	ON_COMMAND(IDM_TROUBLE_SHOOT, OnTroubleShoot)
	ON_COMMAND(IDM_FRAME_DLG, OnFrameDlg)
	ON_COMMAND(IDM_AUTOTEACH_WINDOW, OnAutoteachWindow)
	ON_COMMAND(IDM_MARK_RESULT_CHART, OnMarkResultChart)
	ON_COMMAND(IDM_MARK_REF_IMAGE, OnMarkRefImage)
	ON_COMMAND(IDM_PRODUCTION_WINDOW, OnProductionWindow)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CChildFrame construction/destruction


CChildFrame::CChildFrame()
{
	// TODO: add member initialization code here
	ImgIndex=0;
	ImgSelecting=0;
	bInit=false;
	pRejImgDlg =NULL;
}

CChildFrame::~CChildFrame()
{

}

BOOL CChildFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs
    cs.style &= ~(WS_MAXIMIZEBOX |WS_MINIMIZEBOX |WS_SYSMENU); 
      //cs.style &= ~(WS_MAXIMIZEBOX |WS_MINIMIZEBOX |WS_SYSMENU); 
	  cs.style &= ~FWS_ADDTOTITLE ;
     return CMDIChildWnd::PreCreateWindow(cs);

}



/////////////////////////////////////////////////////////////////////////////
// CChildFrame diagnostics

#ifdef _DEBUG
void CChildFrame::AssertValid() const
{
	CMDIChildWnd::AssertValid();
}

void CChildFrame::Dump(CDumpContext& dc) const
{
	CMDIChildWnd::Dump(dc);
}

#endif //_DEBUG


/////////////////////////////////////////////////////////////////////////////
// CChildFrame message handlers
CChildFrame* pChildFrame1;

int CChildFrame::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CMDIChildWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	pChildFrame1=this;
	//pChildFrame =this; 
	// TODO: Add your specialized creation code here
	//SetWindowText("Screen2");
	/*if (!m_wndStatusBar.Create(this) ||
		!m_wndStatusBar.SetIndicators(indicators,
		  sizeof(indicators)/sizeof(UINT)))
	{
		TRACE0("Failed to create status bar\n");
		return -1;      // fail to create
	}*/

	m_InfoBar.Create(NULL, NULL, WS_VISIBLE | WS_CHILD | WS_CLIPSIBLINGS | CBRS_TOP,
		         CRect(0,0,0,0), this, AFX_IDW_STATUS_BAR);

	m_InfoBar.SetBarStyle(CBRS_ALIGN_TOP);
	m_InfoBar.SetCurrentP(this->m_hWnd);
    SetTimer(0,100,NULL);
    
	return 0;
}

void CChildFrame::TitleDisplay(CString str)
{
   //  SetWindowText(str);
}


void CChildFrame::MessageDisplay(CRect r, CString msg, COLORREF colText)
{
    CWindowDC dc(this);
	dc.SetBkMode(TRANSPARENT);
	COLORREF col1;
	col1 = RGB(51, 52, 58);		// Gradient 색상

    CRect rc;
    GetWindowRect(rc);
    // Size of menu bar (non-client area) is smaller
    rc.bottom = GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYFRAME);
	float dec1, dec2, dec3;
	dec1 = (255.0f-GetRValue(col1)-50)/(rc.Width()-6);
	dec2 = (255.0f-GetGValue(col1)-50)/(rc.Width()-6);
	dec3 = (255.0f-GetBValue(col1)-50)/(rc.Width()-6);
	
	for(int i = r.left; i < r.left+150; i++)
       {
          double color;
          CPen* oldPen;
          //color = LIGHT_COLOR - decrement * (double) i;
		  color =0xF7F7F7;
          CPen pen(PS_SOLID, 1, col1+RGB(dec1*i, dec2*i, dec3*i));
          dc.MoveTo(i,2);
          oldPen = dc.SelectObject(&pen);
          dc.LineTo(i,rc.bottom-1);
          dc.SelectObject(oldPen);
        }


	dc.SetTextColor(RGB(50, 50, 50));
    //dc.TextOut(r.left+1,r.top+1,msg);

	dc.SetTextColor(colText);
    //dc.FillSolidRect(&r,RGB(155,155,155));
    //dc.TextOut(r.left,r.top,msg);
	r.top+=6;
	dc.DrawText(msg, -1, r, DT_CENTER | DT_VCENTER);
}

void CChildFrame::OnNcPaint() 
{
	// TODO: Add your message handler code here
	 CWindowDC dc(this);
    Default();

	COLORREF col1;

	col1 = RGB(51, 52, 58);		// Gradient 색상

    CRect rc;
	CString str;
    GetWindowRect(rc);
    // Size of menu bar (non-client area) is smaller
    rc.bottom = GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYFRAME);
	float dec1, dec2, dec3;
	dec1 = (255.0f-GetRValue(col1)-50)/(rc.Width()-6);
	dec2 = (255.0f-GetGValue(col1)-50)/(rc.Width()-6);
	dec3 = (255.0f-GetBValue(col1)-50)/(rc.Width()-6);
	
	for(int i = 3; i < rc.Width()-3; i++)
       {
          double color;
          CPen* oldPen;
          //color = LIGHT_COLOR - decrement * (double) i;
		  color =0xF7F7F7;
          CPen pen(PS_SOLID, 1, col1+RGB(dec1*i, dec2*i, dec3*i));
          dc.MoveTo(i,2);
          oldPen = dc.SelectObject(&pen);
          dc.LineTo(i,rc.bottom-1);
          dc.SelectObject(oldPen);
	}
		//CRect rStatusMsg= CRect(rc.Width()/2,4,rc.Width(),20); 
		GetClientRect(rc);
		rc.bottom=10;
		rc.bottom=40;
		MessageDisplay(rc,strTitle,RGB(248,245,211));
        m_InfoBar.UpdateInfoMessage("");
		
   
	// Do not call CMDIChildWnd::OnNcPaint() for painting messages
}

BOOL CChildFrame::OnNcActivate(BOOL bActive) 
{
	// TODO: Add your message handler code here and/or call default
	OnNcPaint(); 
	return true;
}

void CChildFrame::ContextMenu()
{

}




void CChildFrame::ZoomState(int state)
{

}

short CChildFrame::FindFileType(char *fn)
{
	CString strFN = fn;

	if( strFN.Find( _T(".mrk") ) != -1 )
		return 10;
	if( strFN.Find( _T(".bal") ) != -1  )
		return 11;
	if( strFN.Find( _T(".bmp") ) != -1  )
		return 12;

	return 0;
}


//Load Image  
void CChildFrame::LoadImage(char* fname,int cam)
{
    CSize size;
	
	if(cam == 0)    m_ImageSrc.SetSize(IMAGE_X_SIZE1,IMAGE_Y_SIZE1);
	if(cam == 1)    m_ImageSrc.SetSize(IMAGE_X_SIZE2,IMAGE_Y_SIZE2);
	//if(cam==2) m_ImageSrc.SetSize(IMAGE_X_SIZE3,IMAGE_Y_SIZE3);
	//if(cam==3) m_ImageSrc.SetSize(IMAGE_X_SIZE4,IMAGE_Y_SIZE4);

	//CString path;
	//path.Format(_T("D:\\Intray\\Vision Image\\"));
	//path += fname;
	
//	m_ImageSrc.Load(pa9th);
	m_ImageSrc.Load(fname);

	size.cx =m_ImageSrc.GetWidth();
	size.cy =m_ImageSrc.GetHeight(); 
	
	if(!ImgSizeCompare(cam, size))
	{
		AfxMessageBox("Invalid Image Size");
		return;
	}
	
	if(cam == 0)    //Outlet Image 
	{
		if(pFrame1->bABoard)
		{
			memcpy(pFrame1->Board.InspImg1, m_ImageSrc.GetImagePtr(0, 0), IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bFinEdge)
				memcpy(pFrame1->MBoard.InspImg4, m_ImageSrc.GetImagePtr(0, 0), IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
			else if(pFrame1->AutoTeachDlg.m_bFinCrack)
				memcpy(pFrame1->MBoard.InspImg5, m_ImageSrc.GetImagePtr(0, 0), IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
			else
				memcpy(pFrame1->MBoard.InspImg1, m_ImageSrc.GetImagePtr(0, 0), IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
		}

		pImgScrnView1->ImageUpdate();
	}
	else if(cam == 1)
	{
		if(pFrame1->bABoard)
		{
			memcpy(pFrame1->Board.InspImg2, m_ImageSrc.GetImagePtr(0, 0), IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
			memcpy(pFrame1->Board.Insp2.InspRealImg, m_ImageSrc.GetImagePtr(0, 0), IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bPreEdge)
			{
				memcpy(pFrame1->MBoard.InspImg3, m_ImageSrc.GetImagePtr(0, 0), IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
			}
			else
			{
				memcpy(pFrame1->MBoard.InspImg2, m_ImageSrc.GetImagePtr(0, 0), IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
				memcpy(pFrame1->MBoard.Insp2.InspRealImg, m_ImageSrc.GetImagePtr(0, 0), IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
			}
		}
		pImgScrnView2->ImageUpdate();

	}
	
}


//Save Image 
void CChildFrame::SaveImge(char* fname,int cam)
{
  // CString filepath ="C:\\Hitvwork\\";
   
  // filepath +=fname;

   switch(cam)
   {
        case 0:    //MARK
			if(pFrame1->bABoard)
			{
				if( pFrame1->AutoTeachDlg.m_bFinEdge == TRUE )
					m_ImageSrc.SetImagePtr(IMAGE_X_SIZE1, IMAGE_Y_SIZE1, pFrame1->Board.InspImg4, 0);
				else if( pFrame1->AutoTeachDlg.m_bFinCrack == TRUE )
					m_ImageSrc.SetImagePtr(IMAGE_X_SIZE1, IMAGE_Y_SIZE1, pFrame1->Board.InspImg5, 0);
				else
					m_ImageSrc.SetImagePtr(IMAGE_X_SIZE1, IMAGE_Y_SIZE1, pFrame1->Board.InspImg1, 0);

				m_ImageSrc.Save(fname/*filepath*/, E_FILE_FORMAT_GRAY_LEVEL_BMP);
			}
			else
			{
				if( pFrame1->AutoTeachDlg.m_bFinEdge == TRUE )
					m_ImageSrc.SetImagePtr(IMAGE_X_SIZE1, IMAGE_Y_SIZE1, pFrame1->MBoard.InspImg4, 0);
				else if( pFrame1->AutoTeachDlg.m_bFinCrack == TRUE )
					m_ImageSrc.SetImagePtr(IMAGE_X_SIZE1, IMAGE_Y_SIZE1, pFrame1->MBoard.InspImg5, 0);
				else
					m_ImageSrc.SetImagePtr(IMAGE_X_SIZE1, IMAGE_Y_SIZE1, pFrame1->MBoard.InspImg1, 0);

				m_ImageSrc.Save(fname/*filepath*/, E_FILE_FORMAT_GRAY_LEVEL_BMP);
			}

        break;

		case 1:    //INLET
			if(pFrame1->bABoard)
			{
				if( pFrame1->AutoTeachDlg.m_bPreEdge == TRUE )
					m_ImageSrc.SetImagePtr(IMAGE_X_SIZE2, IMAGE_Y_SIZE2, pFrame1->Board.InspImg3, 0);
				else
					m_ImageSrc.SetImagePtr(IMAGE_X_SIZE2, IMAGE_Y_SIZE2, pFrame1->Board.InspImg2, 0);

				m_ImageSrc.Save(fname/*filepath*/, E_FILE_FORMAT_GRAY_LEVEL_BMP);
			}
			else
			{
				if( pFrame1->AutoTeachDlg.m_bPreEdge == TRUE )
					m_ImageSrc.SetImagePtr(IMAGE_X_SIZE2, IMAGE_Y_SIZE2, pFrame1->MBoard.InspImg3, 0);
				else
					m_ImageSrc.SetImagePtr(IMAGE_X_SIZE2, IMAGE_Y_SIZE2, pFrame1->MBoard.InspImg2, 0);

				m_ImageSrc.Save(fname/*filepath*/, E_FILE_FORMAT_GRAY_LEVEL_BMP);
			}
        break;


		default:
			break;
   }
}


bool CChildFrame::ImgSizeCompare(int cam,CSize size)
{
	int width  =size.cx;
	int height =size.cy;

	switch(cam)
	{
    case 0:
		if(width  !=IMAGE_X_SIZE1) return false;
		if(height !=IMAGE_Y_SIZE1) return false;
		break;
		
	case 1:
		if(width  !=IMAGE_X_SIZE2) return false;
		if(height !=IMAGE_Y_SIZE2) return false;
		break;
		
	case 2:
		if(width  !=IMAGE_X_SIZE2) return false;
		if(height !=IMAGE_Y_SIZE2) return false;    
		break;
		
	case 3:
		if(width  !=IMAGE_X_SIZE3) return false;
		if(height !=IMAGE_Y_SIZE3) return false;	
		break;
		
	case 4:
		if(width  !=IMAGE_X_SIZE4) return false;
		if(height !=IMAGE_Y_SIZE4) return false;
		break;
		
	default:
		break;
	}
	
	return true;
	
}


//스크린 윈도우 위치 체크
void CChildFrame::OnWindowPosChanging(WINDOWPOS FAR* lpwndpos) 
{
	CMDIChildWnd::OnWindowPosChanging(lpwndpos);
	
	// TODO: Add your message handler code here
	if(bInit)
	{
		if(lpwndpos->y < 35)     lpwndpos->y =35;
		if(lpwndpos->y > 670)    lpwndpos->y =670;
	}
}


void CChildFrame::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	
	KillTimer(0);
	bInit=true;
	CMDIChildWnd::OnTimer(nIDEvent);
}


void CChildFrame::OnDebugWindow() 
{
	// TODO: Add your command handler code here
	pFrame1->DebugDlg.ShowWindow(SW_SHOW);
	pFrame1->DebugDlg.SetFocus();
}


void CChildFrame::OnErrMsg() 
{
	// TODO: Add your command handler code here
	if(pRejImgDlg == NULL)   
	{
		pRejImgDlg =new CRejImgDlg(this);
		pRejImgDlg->Create(IDD_DLG_REJ_IMG, this);
		pRejImgDlg->ShowWindow(SW_SHOW);	  
	}
	else
	{
		pRejImgDlg->ShowWindow(SW_SHOW);	
		pRejImgDlg->SetFocus();
	}
}


void CChildFrame::OnTroubleShoot() 
{
	// TODO: Add your command handler code here
	pFrame1->pErrShoot.ShowWindow(SW_SHOW);
	pFrame1->pErrShoot.SetFocus();
}


void CChildFrame::OnFrameDlg() 
{
	// TODO: Add your command handler code here
	pFrame1->FrameDlg.ShowWindow(SW_SHOW);
	pFrame1->FrameDlg.SetFocus();
}


void CChildFrame::OnAutoteachWindow() 
{
	// TODO: Add your command handler code here
	pFrame1->AutoTeachDlg.ShowWindow(SW_SHOW);
	pFrame1->AutoTeachDlg.SetFocus();	
}

void CChildFrame::OnMarkResultChart() 
{
	// TODO: Add your command handler code here
	pFrame1->Chart.DlgChart1.ShowWindow(SW_SHOW);
	pFrame1->Chart.DlgChart1.SetFocus();
}

void CChildFrame::OnMarkRefImage() 
{
	// TODO: Add your command handler code here
	pFrame1->MarkRefer.ShowWindow(SW_SHOW);
	pFrame1->MarkRefer.SetFocus();
}

void CChildFrame::OnProductionWindow() 
{
	// TODO: Add your command handler code here
	pFrame1->Desc.DlgDesc1.ShowWindow(SW_SHOW);
	pFrame1->Desc.DlgDesc1.SetFocus();
}
