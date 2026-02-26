// DemoPopupDlg.cpp : implementation file
//

#include "stdafx.h"
#include "HITS.h"
#include "DemoPopupDlg.h"
#include "Dib3.h"
#include "MainFrm.h"
#include "HITSView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern CMainFrame *pFrame1;
extern CHITSView* pFErrorMsgView;
/////////////////////////////////////////////////////////////////////////////
// CDemoPopupDlg dialog


/////////////////////////////////////////////////////////////////////////////
// CDemoPopupDlg dialog

const int trstep = 5;			// translate step
const double rtstep = 5;	// rotate step
const double PI  = 3.14;

COLORREF paintcolor = RGB(0,0,0);
CDib3* pDib;		// DIB structure where the actuel drawing is implementted

double delta;	// distance between viewer and projection plane (3D coord)
double CubCenter;	// distance between init pos. of viewer and the center of the cube.
double sa;
double ca;
BOOL bColor = FALSE;

static HGDIOBJ hBtmp;
extern int m_File_Remove;
extern CString str_BackUp;

CDemoPopupDlg::CDemoPopupDlg(CPoint pt, CWnd* pParent /*=NULL*/)
	: // CAniDialog(CDemoPopupDlg::IDD, pParent) // original
	CAniDialog(pt, CDemoPopupDlg::IDD, pParent) // now
{
	//{{AFX_DATA_INIT(CDemoPopupDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CDemoPopupDlg::DoDataExchange(CDataExchange* pDX)
{
	CAniDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDemoPopupDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here

	//}}AFX_DATA_MAP
}


// BEGIN_MESSAGE_MAP(CDemoPopupDlg, CAniDialog) // original
BEGIN_MESSAGE_MAP(CDemoPopupDlg, CAniDialog) // now
	//{{AFX_MSG_MAP(CDemoPopupDlg)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_KILLFOCUS()
	ON_BN_CLICKED(IDC_BUTTON_END, OnButtonEnd)
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
typedef BOOL (WINAPI *SetLayer)(HWND hWnd, COLORREF crKey, BYTE bAlpha, DWORD dwFlags);
#define LWA_ALPHA               0x02
#define LWA_COLORKEY            0x01
//#define LWA_ALPHA               0x02
/////////////////////////////////////////////////////////////////////////////
// CDemoPopupDlg message handlers
BOOL CDemoPopupDlg::OnInitDialog() 
{
	CAniDialog::OnInitDialog();

// 윈도우를 투명하게	
	HMODULE hUser32 = GetModuleHandle(_T("USER32.DLL"));
	SetLayer pSetLayer = (SetLayer)GetProcAddress(hUser32, "SetLayeredWindowAttributes");
	if(pSetLayer == NULL)
	{
		MessageBox("abnormal win2000");
		return FALSE;
	}
	char chAlpha = (char)220; //투명도 설정 0 ~ 255
	SetWindowLong(this->m_hWnd, GWL_EXSTYLE, GetWindowLong(this->m_hWnd, GWL_EXSTYLE) | 0x80000);
	pSetLayer(this->m_hWnd, 0,chAlpha, LWA_ALPHA);	
	
	// TODO: Add extra initialization here
//	CSheetDlg dlg(IDC_TAB1);
//	dlg.DoModal(); 

//	InitControlPosition();
	CClientDC dc(this);
	memDC.CreateCompatibleDC(&dc);
	
	if (!pDib == NULL) 
	{
		pDib->m_hBitmap = SelectObject(memDC.m_hDC, hBtmp);
		delete pDib;
		pDib = NULL;
	}
	// recreates the DIB object with the new screen size
	pDib = new CDib3(dc.m_hDC, 1800, 800);
	hBtmp = SelectObject(memDC.m_hDC, pDib->m_hBitmap);
	


	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
void CDemoPopupDlg::CloseDialog(WORD wStyle)
{
	// set animation styles
	wStyle = AS_CENTER;
	SetAniStyles(wStyle, wStyle);
	
	// poof
	CDialog::OnOK();
}


/*void CDemoPopupDlg::OnOsRefer() 
{
	CloseDialog(AS_REFER);	
}*/

/////////////////////////////////////////////////////////////////////////////
// CDemoPopupDlg message handlers

void CDemoPopupDlg::InitBGRect()
{
	CRect rect;
	CString Temp;
	CPoint Point;
	rect.left = 20;
	rect.top = 20;
	rect.right = 620;


}

void CDemoPopupDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	RECT rc;
  

	rc.left = 0;rc.top = 0;rc.right = 1800;rc.bottom = 900;
	FillRect(memDC.m_hDC, &rc, (HBRUSH) GetStockObject(DKGRAY_BRUSH));

	// draws the cub.HBRUSH 
//	pCub->Draw(Viewer, delta, pDib, paintcolor);
	// blits the pic. onto screen 
	dc.BitBlt(0, 0, 1800, 800,&memDC, 0, 0, SRCCOPY);		
	// TODO: Add your message handler code here
    CDC pDC;
	pDC.CreateCompatibleDC (this->GetDC ());
	DrawText(&pDC);
	// Do not call CAniDialog::OnPaint() for painting messages
}

BOOL CDemoPopupDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
//	CVertex TempVertex;
	int i = 0;

    if(pMsg->message == WM_KEYDOWN)    { // if message is key down
        switch (pMsg->wParam){
			
		case VK_LEFT:
//			Viewer.x = Viewer.x + trstep; 
//			Invalidate(FALSE);
			break;
		case VK_RIGHT:
//			Viewer.x = Viewer.x - trstep; 
//			Invalidate(FALSE);
			break;
		case VK_UP:
//			Viewer.y = Viewer.y + trstep; 
//			Invalidate(FALSE);
			break;
		case VK_DOWN:
//			Viewer.y = Viewer.y - trstep; 
///			Invalidate(FALSE);
			break;
		case VK_PRIOR:
//			Viewer.z = Viewer.z + trstep; 
//			Invalidate(FALSE);
			break;
		case VK_NEXT:
//			Viewer.z = Viewer.z - trstep; 
//			Invalidate(FALSE);
			break;
		case VK_ESCAPE:
/*			bColor = (bColor) ? FALSE: TRUE;
			delete  pCub;
			if (bColor)
				pCub = new CCub(CVertex(-100,80,500),CVertex(100,80,500),
				CVertex(100,-80,500),CVertex(-100,-80,500),
				CVertex(-100,80,700),CVertex(-100,-80,700),
				CVertex(100,80,700),CVertex(100,-80,700),
				new CRectPolygon(),new CRectPolygon(),new CRectPolygon(),
				new CRectPolygon(),new CRectPolygon(),new CRectPolygon());
			else
				pCub = new CCub(CVertex(-100,80,500),CVertex(100,80,500),
				CVertex(100,-80,500),CVertex(-100,-80,500),
				CVertex(-100,80,700),CVertex(-100,-80,700),
				CVertex(100,80,700),CVertex(100,-80,700),
				new CPolygon(),new CPolygon(),new CPolygon(),
				new CPolygon(),new CPolygon(),new CPolygon());
			Invalidate(FALSE);*/
			break;
			
/*		case 0x58: // X-key rotate
			for (i= 0 ; i< pCub->m_nVert; i++)
			{
				pCub->m_Vertex[i].z = pCub->m_Vertex[i].z - CubCenter;
				TempVertex = CVertex(pCub->m_Vertex[i].x,
					pCub->m_Vertex[i].y,
					pCub->m_Vertex[i].z);
				pCub->m_Vertex[i].y = TempVertex.y * ca - TempVertex.z * sa; 
				pCub->m_Vertex[i].z = TempVertex.y * sa + TempVertex.z * ca; 
				pCub->m_Vertex[i].z = pCub->m_Vertex[i].z + CubCenter;
			}
			Invalidate(FALSE);
			break;
		case 0x59: // Y-key rotate
			for (i= 0 ; i< pCub->m_nVert; i++)
			{
				pCub->m_Vertex[i].z = pCub->m_Vertex[i].z - CubCenter;
				TempVertex = CVertex(pCub->m_Vertex[i].x,
					pCub->m_Vertex[i].y,
					pCub->m_Vertex[i].z);
				pCub->m_Vertex[i].x = TempVertex.x * ca + TempVertex.z * sa; 
				pCub->m_Vertex[i].z = -TempVertex.x * sa + TempVertex.z * ca; 
				pCub->m_Vertex[i].z = pCub->m_Vertex[i].z + CubCenter;
			}
			
			Invalidate(FALSE);
			break;
		case 0x5A: // Z-key rotate
			for (i= 0 ; i< pCub->m_nVert; i++)
			{
				pCub->m_Vertex[i].z = pCub->m_Vertex[i].z - CubCenter;
				TempVertex = CVertex(pCub->m_Vertex[i].x,
					pCub->m_Vertex[i].y,
					pCub->m_Vertex[i].z);
				pCub->m_Vertex[i].x = TempVertex.x * ca - TempVertex.y * sa; 
				pCub->m_Vertex[i].y = TempVertex.x * sa + TempVertex.y * ca; 
				pCub->m_Vertex[i].z = pCub->m_Vertex[i].z + CubCenter;
			}
			
			Invalidate(FALSE);
			break;*/
        } // end of switch
    } // end of if	
	return CAniDialog::PreTranslateMessage(pMsg);
}

/////////////////////////////////////////////////////////////////////////////
// CDemoPopupDlg message handlers

void CDemoPopupDlg::OnSize(UINT nType, int cx, int cy) 
{
	CAniDialog::OnSize(nType, cx, cy);
//	::MoveWindow(this->m_hWnd,1,1, 500, 500, FALSE);	
	// TODO: Add your message handler code here
	
}
extern CString ex_DeviceChange;
void CDemoPopupDlg::DrawText(CDC *pDC)
{

	CClientDC dc(this);
	CFont axisFont, yUnitFont, *oldFont ;
	CFont axisFont_alarm;
	CString str_Input;
	dc.SetTextColor(0x000000ff);
	dc.SetBkMode(TRANSPARENT);
	axisFont.CreateFont (
		50,
		0,
		0,
		0,
		FW_BOLD ,
		FALSE,
		FALSE,
		0,
		ANSI_CHARSET,
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, 
		DEFAULT_PITCH|FF_SWISS, "Arial") ;
	oldFont = dc.SelectObject(&axisFont) ;

	if(pFrame1->FileManager.m_bDeviceNOt)
	{
		dc.TextOut(10,280,ex_DeviceChange);
	}
	else if ( pFrame1->Chart.DlgChart2.OneNight )
	{
		dc.TextOut(10,280,ex_DeviceChange);
	}
	else
	{
		dc.TextOut(10,280,str_BackUp ) ;
	}


	

	dc.SelectObject(oldFont) ;
	axisFont.DeleteObject(); 



}

BOOL CDemoPopupDlg::PreCreateWindow(CREATESTRUCT& cs) 
{
	// TODO: Add your specialized code here and/or call the base class

	

	return CAniDialog::PreCreateWindow(cs);
}

void CDemoPopupDlg::OnKillFocus(CWnd* pNewWnd) 
{
	CAniDialog::OnKillFocus(pNewWnd);
	
	// TODO: Add your message handler code here

}

void CDemoPopupDlg::OnButtonEnd() 
{
	// TODO: Add your control notification handler code here
//	GetOpenStyle();
	CDialog::OnOK();
}

void CDemoPopupDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default

	CAniDialog::OnMouseMove(nFlags, point);

}
extern CMainFrame* pFrame1;
extern BOOL m_POPUP;
void CDemoPopupDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	m_POPUP = FALSE;	
	if (pDib != NULL) 
	{
		pDib->m_hBitmap = SelectObject(memDC.m_hDC, hBtmp);
		delete pDib;
		pDib = NULL;
	}
	memDC.DeleteDC();
	m_File_Remove = 1;	
	CloseDialog(AS_REFER);


	
}
