// HITSView.cpp : implementation of the CImgScrnView3 class
//

#include "stdafx.h"
#include "HITS.h"
#include "ChildFrm.h"
#include "HITSDoc.h"
#include "HITSView.h"
#include "ImgScrnView3.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CImgScrnView3
//extern CChildFrame* pChildFrame;
IMPLEMENT_DYNCREATE(CImgScrnView3, CHITSView)

BEGIN_MESSAGE_MAP(CImgScrnView3, CHITSView)
	//{{AFX_MSG_MAP(CImgScrnView3)
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	ON_WM_SETCURSOR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CImgScrnView3 construction/destruction

CImgScrnView3::CImgScrnView3()
{
	//{{AFX_DATA_INIT(CImgScrnView3)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// TODO: add construction code here
	ImgSizeX = IMAGE_X_SIZE3;
	ImgSizeY = IMAGE_Y_SIZE3;
	m_ZoomInMode=true;
	m_ZoomOutMode=false;
	Exlib.WIDTH = IMAGE_X_SIZE3;
	Exlib.HEIGHT = IMAGE_Y_SIZE3;
	SrtScale=0.0;
    ScrScale =0.0;

	pChildFrame=NULL;
	NoNeedDisplay=true;
	ToolResultDisplay=true;
    BoxCnt=0;
    LineCnt=0;
	StrCnt=0;
	StrCnt2=0;
	PixCnt=0;
	bInspResult=-1;
}

CImgScrnView3::~CImgScrnView3()
{
//	AfxMessageBox("CImgScrnView3");
}

void CImgScrnView3::DoDataExchange(CDataExchange* pDX)
{
	CHITSView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CImgScrnView3)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}

BOOL CImgScrnView3::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CHITSView::PreCreateWindow(cs);
}

CImgScrnView3* pImgScrnView3=NULL;
void CImgScrnView3::OnInitialUpdate()
{
	CHITSView::OnInitialUpdate();
	
	pImgScrnView3=this;
    
    //SetWindowPos(NULL,1,1,1024,768,SWP_SHOWWINDOW);
}

/////////////////////////////////////////////////////////////////////////////
// CImgScrnView3 diagnostics

#ifdef _DEBUG
void CImgScrnView3::AssertValid() const
{
	CHITSView::AssertValid();
}

void CImgScrnView3::Dump(CDumpContext& dc) const
{
	CHITSView::Dump(dc);
}

CHITSDoc* CImgScrnView3::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CHITSDoc)));
	return (CHITSDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CImgScrnView3 message handlers


/////////////////////////////////////////////////////////////////////////////
// CImgScrnView3 message handlers

void CImgScrnView3::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
   if(bPixelLengthView)
	{
	  
		m_bDown = true;
       //realpoint=Exlib.GetRealPosition(point,pDoc1->scale,m_nHscrollPos,m_nVscrollPos);
	   m_StartPoint.x =point.x;//+m_edit_horz; 
	   m_StartPoint.y =point.y;//+m_edit_ondo0;
	  
	   m_OldPoint.x = point.x;//+m_edit_horz;
	   m_OldPoint.y = point.y;//+m_edit_ondo0;
      // m_OldPixelPoint=p;
       //ImageUpdate(); 
	   Invalidate(false);
	}

    CMyTracker* pTrack;
	CMyTracker2* pTrack2;
	if(pFrame1->TeachProc.GetCam2TeachMode())
	{   
		pTrack = pFrame1->TeachProc.GetCam2CurTeachTrack();
		RectTrackCheck(pTrack,point);
	}

	else if(pFrame1->TeachProc.GetCam2GridUseMode())
	{   
		pTrack2 = pFrame1->TeachProc.GetCam2GridTeachTrack();
		if(pTrack2 !=NULL)
		   RectTrackCheck(pTrack2,point);
	}


	
	CPoint p=Exlib.GetRealPosition(point,ScrScale,m_nHscrollPos,m_nVscrollPos);
	


   CHITSView::OnLButtonDown(nFlags, point);
}

void CImgScrnView3::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
    ImageUpdate(NULL);
	
 	HDC hDC= dc.GetSafeHdc();
    DrawGraphic();
	//BgaGraphicDraw();
    if(bInspResult==1)    ResultDraw(true);
	else  if(bInspResult==0) ResultDraw(false);
	
}


void CImgScrnView3::ImageUpdate(BYTE *pImg)
{

}



void CImgScrnView3::OnLButtonUp(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	CString str;
	CPoint realStartpoint,realEndpoint;
	
   if(bPixelLengthView && m_bDown) // && !pDoc1->m_MarkLearn && !pDoc1->m_FindPkgOutline)
   {
		m_bDown = false;	
		CDC* pDC = GetDC();
		CPen pen, *oldpen;
		pen.CreatePen(PS_SOLID,1,F_LIGHTGREEN);
		oldpen = pDC->SelectObject(&pen);
   		pDC->MoveTo(m_StartPoint);//p는 마우스를 누른 지점이고 
		pDC->LineTo(point);//point는 마우스를 땐 지점이다. 
		m_EndPoint.x =point.x; //+m_edit_horz;
		m_EndPoint.y =point.y;// +m_edit_ondo0;
		pDC->SelectObject(oldpen);

		pen.DeleteObject();
		ReleaseDC(pDC);
		//ImageUpdate();
		
	    realStartpoint=Exlib.GetRealPosition(m_StartPoint,ScrScale,m_nHscrollPos,m_nVscrollPos);
	    realEndpoint=Exlib.GetRealPosition(m_EndPoint,ScrScale,m_nHscrollPos,m_nVscrollPos);
		 strPixelLength=_T("");
		strPixelLength.Format("dx=%.2f dy=%.2f",abs(realEndpoint.x-realStartpoint.x)*12,abs(realEndpoint.y-realStartpoint.y)*12);  
//		Cam0Caption.c_pixellength.SetText(str);
		//rPixelMsg= CRect(120,4,200,20); 
		//MessageDisplay(rPixelMsg,strPixelLength,RGB(248,245,211));
		pChildFrame->m_InfoBar.UpdateInfoMessage(strPixelLength);
	    PixelCrossDraw((short)m_StartPoint.x,(short)m_StartPoint.y,F_LIGHTGREEN);
		PixelCrossDraw((short)m_EndPoint.x,(short)m_EndPoint.y,F_LIGHTGREEN);
	}
	CHITSView::OnLButtonUp(nFlags, point);
}

void CImgScrnView3::OnMouseMove(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
		if(Exlib.GetOverPosition(point,ScrScale,m_nHscrollPos,m_nVscrollPos)) return ;
       GrayValueDisplay(point);
	CHITSView::OnMouseMove(nFlags, point);
}


void CImgScrnView3::SetDispImg(BYTE *pImg)
{
    int nWidth;
	int nHeight;
	register int j;
	//CPaintDC dc(this);
	if(!m_Dib.m_Bitmap)
	{
		//DispImg = NULL;
		TRACE("\nERROR: Current Dib is not Valid\n");
		return;
	}

	nWidth = ImgSizeX;
	nHeight =ImgSizeY;

	//DispImg = pDispImg;
	for(j=0 ; j<nHeight ; j++)
	{
		for(int i=nWidth-1 ; i>=0 ; i--)
		{
			//m_Dib.m_Bits[i+(nHeight-1-j)*nWidth] =RGB(pDispImg[i+j*nWidth], pDispImg[i+j*nWidth], pDispImg[i+j*nWidth]);//bRgbColor[pDispImg[i+j*nWidth]];// RGB(pDispImg[i+j*nWidth], pDispImg[i+j*nWidth], pDispImg[i+j*nWidth]);
			m_Dib.m_Bits[i+(nHeight-1-j)*nWidth] =bRgbColor[pImg[i+j*nWidth]];// RGB(pDispImg[i+j*nWidth], pDispImg[i+j*nWidth], pDispImg[i+j*nWidth]);

		}
	}
//	if(!pFrame1->AutoProc.GetAutoMode())
//	    ImageUpdate(NULL);
}

void CImgScrnView3::GrayValueDisplay(CPoint p)
{

}

void CImgScrnView3::OnRButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default

}

BOOL CImgScrnView3::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	// TODO: Add your message handler code here and/or call default

	return CHITSView::OnSetCursor(pWnd, nHitTest, message);
}

void CImgScrnView3::GraphicReset()
{
    BoxCnt=0;
    LineCnt=0;
	StrCnt=0;
	StrCnt2=0;
	PixCnt=0;
	bInspResult=-1;
}

void CImgScrnView3::BgaGraphicDraw()
{
    
}
