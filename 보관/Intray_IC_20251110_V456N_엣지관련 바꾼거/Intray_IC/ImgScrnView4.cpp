// HITSView.cpp : implementation of the CImgScrnView4 class
//

#include "stdafx.h"
#include "HITS.h"
#include "ChildFrm.h"
#include "HITSDoc.h"
#include "HITSView.h"
#include "ImgScrnView4.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CImgScrnView4
//extern CChildFrame* pChildFrame;
IMPLEMENT_DYNCREATE(CImgScrnView4, CHITSView)

BEGIN_MESSAGE_MAP(CImgScrnView4, CHITSView)
	//{{AFX_MSG_MAP(CImgScrnView4)
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	ON_WM_SETCURSOR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CImgScrnView4 construction/destruction

CImgScrnView4::CImgScrnView4()
{
	//{{AFX_DATA_INIT(CImgScrnView4)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// TODO: add construction code here
	ImgSizeX = IMAGE_X_SIZE4;
	ImgSizeY = IMAGE_Y_SIZE4;
	m_ZoomInMode=true;
	m_ZoomOutMode=false;
	Exlib.WIDTH = IMAGE_X_SIZE4;
	Exlib.HEIGHT = IMAGE_Y_SIZE4;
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

CImgScrnView4::~CImgScrnView4()
{
//	AfxMessageBox("CImgScrnView4");
}

void CImgScrnView4::DoDataExchange(CDataExchange* pDX)
{
	CHITSView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CImgScrnView4)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}

BOOL CImgScrnView4::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CHITSView::PreCreateWindow(cs);
}
CImgScrnView4* pImgScrnView4=NULL;
void CImgScrnView4::OnInitialUpdate()
{
	CHITSView::OnInitialUpdate();
	ResizeParentToFit();
	pImgScrnView4=this;

   // pChildFrame->TitleDisplay("Screen1");
}

/////////////////////////////////////////////////////////////////////////////
// CImgScrnView4 diagnostics

#ifdef _DEBUG
void CImgScrnView4::AssertValid() const
{
	CHITSView::AssertValid();
}

void CImgScrnView4::Dump(CDumpContext& dc) const
{
	CHITSView::Dump(dc);
}

CHITSDoc* CImgScrnView4::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CHITSDoc)));
	return (CHITSDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CImgScrnView4 message handlers


/////////////////////////////////////////////////////////////////////////////
// CImgScrnView4 message handlers

void CImgScrnView4::OnLButtonDown(UINT nFlags, CPoint point) 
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
	if(pFrame1->TeachProc.GetCam3TeachMode())
	{   
		pTrack = pFrame1->TeachProc.GetCam3CurTeachTrack();
		RectTrackCheck(pTrack,point);
	}

	else if(pFrame1->TeachProc.GetCam3GridUseMode())
	{   
		pTrack2 = pFrame1->TeachProc.GetCam3GridTeachTrack();
		if(pTrack2 !=NULL)
		   RectTrackCheck(pTrack2,point);
	}

		CPoint p=Exlib.GetRealPosition(point,ScrScale,m_nHscrollPos,m_nVscrollPos);
	


	CHITSView::OnLButtonDown(nFlags, point);
}

void CImgScrnView4::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	ImageUpdate();
    HDC hDC= dc.GetSafeHdc();
	DrawGraphic();
	//BgaGraphicDraw();
	//Draw blobs
	//int BalNum = pFrame1->ToolProc.E_Bga[0][0].GetNumBalls();
	//int BallMiss= pFrame1->ToolProc.E_Bga.GetNumMissingBalls();
	//int NowPanX=pFrame1->ToolProc.E_Bga.GetPanX();
	//int NowPany=pFrame1->ToolProc.E_Bga.GetPanY();
	//UpdateScale();
	
	
    if(bInspResult==1)    ResultDraw(true);
	else  if(bInspResult==0) ResultDraw(false);
	// Do not call CHITSView::OnPaint() for painting messages
}
void CImgScrnView4::ImageUpdate(BYTE *pImg)
{

}


void CImgScrnView4::SetDispImg(BYTE *pImg)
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
	//Invalidate();
}

void CImgScrnView4::OnLButtonUp(UINT nFlags, CPoint point) 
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

void CImgScrnView4::OnMouseMove(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	if(Exlib.GetOverPosition(point,ScrScale,m_nHscrollPos,m_nVscrollPos)) return ;
       GrayValueDisplay(point);
	CHITSView::OnMouseMove(nFlags, point);
}



void CImgScrnView4::GrayValueDisplay(CPoint p)
{

}

void CImgScrnView4::OnRButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default

	CHITSView::OnRButtonDown(nFlags, point);
}

BOOL CImgScrnView4::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	// TODO: Add your message handler code here and/or call default
	CMyTracker* pTrack;
	if(pFrame1->TeachProc.GetCam3TeachMode())
	{   
		pTrack = pFrame1->TeachProc.GetCam3CurTeachTrack();
        if(pTrack !=NULL)
		{
			if (pWnd == this && pTrack->SetCursor(this, nHitTest))
		  	  return TRUE;
		}
	}
	return CHITSView::OnSetCursor(pWnd, nHitTest, message);
}

void CImgScrnView4::GraphicReset()
{
    BoxCnt=0;
    LineCnt=0;
	StrCnt=0;
	StrCnt2=0;
	PixCnt=0;
	bInspResult=-1;
}



void CImgScrnView4::BgaGraphicDraw()
{
     
}
