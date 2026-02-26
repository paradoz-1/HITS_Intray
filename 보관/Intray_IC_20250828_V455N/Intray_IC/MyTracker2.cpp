// MyTracker2.cpp: implementation of the CMyTracker2 class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "HITS.h"
#include "MyTracker2.h"
#include "math.h"
//#include "..\src\AFXIMPL.H"
#include "HITSDoc.h"
#ifdef AFX_CORE4_SEG
#pragma code_seg(AFX_CORE4_SEG)
#endif

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif
extern CHITSDoc* pDoc1;
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
AFX_STATIC_DATA HCURSOR _afxCursors[10] = { 0, };
AFX_STATIC_DATA HBRUSH _afxHatchBrush = 0;
AFX_STATIC_DATA HPEN _afxBlackDottedPen = 0;
AFX_STATIC_DATA int _afxHandleSize = 0;
#define _countof(array) (sizeof(array)/sizeof(array[0]))


CMyTracker2::CMyTracker2()
{
  hscrlpos=0;
  vscrlpos=0;
  scale=0.0f;
  Construct();
  m_subtractY=0;
  m_subtractX=0;
  TrackType=0;
  rsx=rsy=rex=rey=0;
  BallCol=5,BallRow=5;
  PenStyle=0;
  Color=F_LIGHTMAGENTA;
  for(int i=0; i<BALL_NO; i++)
	  for(int j=0; j<BALL_NO; j++)
          SmallRect[i][j] = CRect(0,0,0,0);

  HandleColor=F_WHITE;
  bGridTeachType=false;
}

CMyTracker2::~CMyTracker2()
{
//	AfxMessageBox("CMyTracker2");
}

//CRect tempTrackRect;

void CMyTracker2::DrawObliquelineRect(CDC* pDC,short type,short rsx,short rsy,short rex,short rey)
{
	CPen pen;
    

	CPen* pOldPen = NULL;
	pen.CreatePen(PS_SOLID,1,F_YELLOW);
	pOldPen = (CPen*)pDC->SelectObject(&pen);
	if(type==0 || type==2 ){
	 pDC->MoveTo(rex,rsy);
	 pDC->LineTo(rsx,rey);
	}
	else if(type==1 || type==3 ){
	 pDC->MoveTo(rsx,rsy);
	 pDC->LineTo(rex,rey);
	}
    pDC->SelectObject(pOldPen);

    pen.DeleteObject();
	pen.CreatePen(PS_DASH,1,RGB(98,244,241));
	pOldPen = (CPen*)pDC->SelectObject(&pen);
    
	if(type==0){
	 pDC->MoveTo(rex,rsy);
	 pDC->LineTo(rex,rey);
	 pDC->LineTo(rsx,rey);

	}
	else if(type==1){
	 pDC->MoveTo(rsx,rsy);
	 pDC->LineTo(rsx,rey);
	 pDC->LineTo(rex,rey);
	}
    else if(type==2){
	 pDC->MoveTo(rsx,rey);
	 pDC->LineTo(rsx,rsy);
	 pDC->LineTo(rex,rsy);
	}

	 else if(type==3){
	 pDC->MoveTo(rsx,rsy);
	 pDC->LineTo(rex,rsy);
	 pDC->LineTo(rex,rey);
	}
	pDC->SelectObject(pOldPen);
	pen.DeleteObject();



}

void CMyTracker2::DrawSmallRectangle(CDC* pDC,CRect r,int xscr,int yscr,float zoomscale) 
{
  
  float Width,Height;
  if(BallCol<=0 || BallRow<=0) return;
  if(BallCol>=BALL_NO || BallRow>=BALL_NO) return;

  Width =  r.Width()/(float)BallCol;
  Height = r.Height()/(float)BallRow;

  float cx,cy;
  //ºñ±³ 
  for(int i=0; i<BallCol; i++)
  {
	  for(int j=0; j<BallRow; j++)
	  {
		   if(CalX>0  && CalY>0)
		   {
			   //SmallRect[i][j] = CRect(r.left+Width*i+(BallWidth/2.0)/CalX *scale,
				//				       r.top+Height*j+(BallWidth/2.0)/CalY *scale,
				//				       r.left+Width*(i+1)-(BallWidth/2.0)/CalX*scale,
				//				       r.top+Height*(j+1)-(BallWidth/2.0)/CalY*scale);
                 
			   SmallRect[i][j] = CRect(r.left+(int)(Width*i),
								       r.top+(int)(Height*j),
								       r.left+(int)(Width*(i+1)),
								       r.top+(int)(Height*(j+1)));

			   cx = SmallRect[i][j].left+(SmallRect[i][j].right-SmallRect[i][j].left)/2.0f;
			   cy = SmallRect[i][j].top+(SmallRect[i][j].bottom-SmallRect[i][j].top)/2.0f;

			   BallRect[i][j].left   = (LONG)(cx-((BallWidth/2.0f)/CalX *scale));
			   BallRect[i][j].top    = (LONG)(cy-((BallWidth/2.0f)/CalY *scale));
			   BallRect[i][j].right  = (LONG)(cx+((BallWidth/2.0f)/CalX *scale));
			   BallRect[i][j].bottom = (LONG)(cy+((BallWidth/2.0f)/CalY *scale));
			   if(bGridTeachType)  {
				   //pDC->Ellipse(BallRect[i][j]);
				   pDC->Rectangle(BallRect[i][j]);
				   //    pDC->MoveTo(cx-(3.0*scale),cy);
				   //	 pDC->LineTo(cx+(3.0*scale),cy);
				   //	 pDC->MoveTo(cx,cy-(3.0*scale));
				   //	 pDC->LineTo(cx,cy+(3.0*scale));




			   }
			   else{
				   pDC->SetTextColor(F_LIGHTRED);
				   pDC->Rectangle(SmallRect[i][j]);
			   }

		   }
	  }
  }


}

void CMyTracker2::Draw(CDC* pDC,int xscr,int yscr,float zoomscale) 
{
	VERIFY(pDC->SaveDC() != 0);
	pDC->SetMapMode(MM_TEXT);
	pDC->SetViewportOrg(0, 0);
	pDC->SetWindowOrg(0, 0);
	pDC->SetBkMode(TRANSPARENT);
	CRect rect = m_rect;
	rect.NormalizeRect();
	CPen pen;
    pen.CreatePen(PS_SOLID,1,Color);

	CPen* pOldPen = NULL;
	CBrush* pOldBrush = NULL;
//	CGdiObject* pTemp;
	CRect rectClient=CRect(100,100,300,200);
	int nOldROP;
    float zscale=zoomscale;
	short hs=xscr;
	short vs=yscr;
	CRect GridR;
    double f=0.0f; double n=0; 
	if ((m_nStyle & (dottedLine|solidLine)) != 0)
	{
		pOldPen = (CPen*)pDC->SelectObject(&pen);
		pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
		nOldROP = pDC->SetROP2(R2_COPYPEN);
	    
		rect.InflateRect(1, 1);   // borders are one pixel outside
        f =InitalRect.left*zscale;
		if(modf(f,&n)>0.5f) f+=0.5;
		rsx =int(f-(double)hs); 

		f =InitalRect.top*zscale;
		if(modf(f,&n)>0.5f) f+=0.5;
       	rsy =int(f-(double)vs);
	    
		f =InitalRect.right*zscale;
		if(modf(f,&n)>0.5f) f+=0.5;
		rex =int(f-(double)hs);

        f =InitalRect.bottom*zscale;
		if(modf(f,&n)>0.5f) f+=0.5;
		rey =int(f-(double)vs);
		pDC->Rectangle(rsx,rsy,rex, rey);
		//pDC->Ellipse(rsx,rsy,rex, rey);
		GridR =CRect(rsx,rsy,rex,rey);

		DrawSmallRectangle(pDC,GridR,xscr,yscr,zoomscale);
		pDC->SetTextColor(F_LIGHTGREEN);
		pDC->TextOut(rsx,rsy-20,strRoi);
		TrackRect.left =rsx;
	    TrackRect.top =rsy;
	    TrackRect.right =rex;
	    TrackRect.bottom =rey;
        m_rect=TrackRect; 
   		pDC->SetROP2(nOldROP);
	}
	// if hatchBrush is going to be used, need to unrealize it
	if ((m_nStyle & (hatchInside|hatchedBorder)) != 0)
		UnrealizeObject(_afxHatchBrush);


	int nstart;
	
	
	//if(TrackType==0) 
	//	nstart =0;
	
    //else 	
	nstart =0;

    CRect r[4];
	// draw resize handles
	//if ((m_nStyle & (resizeInside|resizeOutside)) != 0)
	//{
	    m_nStyle &= ~CRectTracker::resizeOutside;
	    m_nStyle ^= CRectTracker::resizeInside;
		UINT mask = GetHandleMask();
		for (int i = nstart; i < 8; ++i)
		{
			if (mask & (1<<i))
			{
		        GetHandleRect((TrackerHit)i, &rect);
				//rect.left =rect.left*zscale-hs;
				//rect.top  =rect.top*zscale-vs;
				//rect.right=rect.right*zscale-hs;
				//rect.bottom=rect.bottom*zscale-vs;
				
				rect.left+=1;rect.top+=1;
				rect.right-=1;rect.bottom-=1;
				//rect.right=rect.left+1;
				//rect.bottom=rect.top+1;
				//pDC->FillSolidRect(rect,Color);
				pDC->FillSolidRect(rect,HandleColor);
			}
		}
	//}

	// cleanup pDC state
	if (pOldPen != NULL)
		pDC->SelectObject(pOldPen);
	if (pOldBrush != NULL)
		pDC->SelectObject(pOldBrush);
	VERIFY(pDC->RestoreDC(-1));
    scale=zscale;
	hscrlpos=hs;
    vscrlpos=vs;
}

void CMyTracker2::ChangeHandlePosition(int i,CRect newrect,CRect oldrect)
{
	// save original width & height in pixels
	int nWidth = TrackRect.Width();
	int nHeight = TrackRect.Height();

	// set capture to the window which received this message
	//pWnd->SetCapture();
	//ASSERT(pWnd == CWnd::GetCapture());
//	pCam1dlg.UpdateWindow();
	//if (pWndClipTo != NULL)
	//	pWndClipTo->UpdateWindow();
	CRect rectSave = m_rect;

	// find out what x/y coords we are supposed to modify
	int *px, *py;
	int xDiff, yDiff;
	GetModifyPointers(i, &px, &py, &xDiff, &yDiff);
	xDiff = newrect.left-oldrect.left;
	yDiff = newrect.top-oldrect.top;

	// get DC for drawing
	//CDC* pDrawDC;
	//if (pWndClipTo != NULL)
	//{
		// clip to arbitrary window by using adjusted Window DC
	//	pDrawDC = pWndClipTo->GetDCEx(NULL, DCX_CACHE);
	//}
	//else
	//{
		// otherwise, just use normal DC
	//	pDrawDC = pWnd->GetDC();
	//}
	//ASSERT_VALID(pDrawDC);

	CRect rectOld;
	BOOL bMoved = FALSE;

	// get messages until capture lost or cancelled/accepted
	//for (;;)
	//{
	//	MSG msg;
	//	VERIFY(::GetMessage(&msg, NULL, 0, 0));

	//	if (CWnd::GetCapture() != pWnd)
	//		break;

	//	switch (msg.message)
	//	{
		// handle movement/accept messages
	//	case WM_LBUTTONUP:
	//	case WM_MOUSEMOVE:
			rectOld = m_rect;
			// handle resize cases (and part of move)
	//		if (px != NULL)
	//			*px = (int)(short)LOWORD(msg.lParam) - xDiff;
	//		if (py != NULL)
	//			*py = (int)(short)HIWORD(msg.lParam) - yDiff;

			// handle move case
			if (i == hitMiddle)
			{
				m_rect.right = m_rect.left + nWidth;
				m_rect.bottom = m_rect.top + nHeight;
			}
			// allow caller to adjust the rectangle if necessary
			AdjustRect(i, &m_rect);

			// only redraw and callback if the rect actually changed!
	//		m_bFinalErase = (msg.message == WM_LBUTTONUP);
			//if (!rectOld.EqualRect(&m_rect) || m_bFinalErase)
			//{
				//if (bMoved)
				//{
					m_bErase = TRUE;
					//DrawTrackerRect(&rectOld, &pCam1dlg, pDrawDC, pWnd);
				//}
				OnChangedRect(TrackRect);
	//			if (msg.message != WM_LBUTTONUP)
	//				bMoved = TRUE;
	//		}
	//		if (m_bFinalErase)
	//			goto ExitLoop;

			//if (!rectOld.EqualRect(&m_rect))
			//{
			//	m_bErase = FALSE;
//				DrawTrackerRect(&m_rect, pWndClipTo, pDrawDC, pWnd);
			//}
//			break;

		// handle cancel messages
	//	case WM_KEYDOWN:
	//		if (msg.wParam != VK_ESCAPE)
	//			break;
	//	case WM_RBUTTONDOWN:
	//		if (bMoved)
	//		{
				m_bErase = m_bFinalErase = TRUE;
//				DrawTrackerRect(&m_rect, pWndClipTo, pDrawDC, pWnd);
	//		}
			m_rect = rectSave;
	//		goto ExitLoop;

		// just dispatch rest of the messages
	//	default:
	//		DispatchMessage(&msg);
	//		break;
	//	}
	//}

	if (!bMoved)
	m_rect = rectSave;
	m_bFinalErase = FALSE;
	m_bErase = FALSE;

	// return TRUE only if rect has changed
	//!rectSave.EqualRect(&m_rect);


}

void CMyTracker2::SetAdjustRectSize(int sx,int sy,int ex,int ey)
{

        CRect r=CRect(sx,sy,ex,ey);

      
}

BOOL CMyTracker2::SetCursor(CWnd* pWnd, UINT nHitTest) const
{
	// trackers should only be in client area
	if (nHitTest != HTCLIENT)
		return FALSE;
	// convert cursor position to client co-ordinates
	CPoint point;
	GetCursorPos(&point);
	
	pWnd->ScreenToClient(&point);
	//point.x 
    // do hittest and normalize hit
	//point.x +=40;
	//point.y +=40;
	int nHandle = HitTestHandles(point);
	if (nHandle < 0)
		return FALSE;
	// need to normalize the hittest such that we get proper cursors
	nHandle = NormalizeHit(nHandle);
	// handle special case of hitting area between handles
	//  (logically the same -- handled as a move -- but different cursor)
	
	if (nHandle == hitMiddle && !m_rect.PtInRect(point))
	{
		// only for trackers with hatchedBorder (ie. in-place resizing)
		if (m_nStyle & hatchedBorder)
			nHandle = (TrackerHit)9;
	}

	ASSERT(nHandle < _countof(_afxCursors));
	::SetCursor(_afxCursors[nHandle]);
	return TRUE;
}



void CMyTracker2::Construct()
{
	// do one-time initialization if necessary
//	AfxLockGlobals(CRIT_RECTTRACKER);
	static BOOL bInitialized;
//	if (!bInitialized)
/*	{
		// sanity checks for assumptions we make in the code
		ASSERT(sizeof(((RECT*)NULL)->left) == sizeof(int));
		ASSERT(offsetof(RECT, top) > offsetof(RECT, left));
		ASSERT(offsetof(RECT, right) > offsetof(RECT, top));
		ASSERT(offsetof(RECT, bottom) > offsetof(RECT, right));

		if (_afxHatchBrush == NULL)
		{
			// create the hatch pattern + bitmap
			WORD hatchPattern[8];
			WORD wPattern = 0x1111;
			for (int i = 0; i < 4; i++)
			{
				hatchPattern[i] = wPattern;
				hatchPattern[i+4] = wPattern;
				wPattern <<= 1;
			}
			HBITMAP hatchBitmap = CreateBitmap(8, 8, 1, 1, &hatchPattern);
			if (hatchBitmap == NULL)
			{
				AfxUnlockGlobals(CRIT_RECTTRACKER);
				AfxThrowResourceException();
			}

			// create black hatched brush
			_afxHatchBrush = CreatePatternBrush(hatchBitmap);
			DeleteObject(hatchBitmap);
			if (_afxHatchBrush == NULL)
			{
				AfxUnlockGlobals(CRIT_RECTTRACKER);
				AfxThrowResourceException();
			}
		}

		if (_afxBlackDottedPen == NULL)
		{
			// create black dotted pen
			_afxBlackDottedPen = CreatePen(PS_DOT, 0, RGB(0, 0, 0));
			if (_afxBlackDottedPen == NULL)
			{
				AfxUnlockGlobals(CRIT_RECTTRACKER);
				AfxThrowResourceException();
			}
		}
*/

		// Note: all track cursors must live in same module
		HINSTANCE hInst = AfxFindResourceHandle(
			MAKEINTRESOURCE(AFX_IDC_TRACK4WAY), RT_GROUP_CURSOR);

		// initialize the cursor array
		_afxCursors[0] = ::LoadCursor(hInst, MAKEINTRESOURCE(AFX_IDC_TRACKNWSE));
		_afxCursors[1] = ::LoadCursor(hInst, MAKEINTRESOURCE(AFX_IDC_TRACKNESW));
		_afxCursors[2] = _afxCursors[0];
		_afxCursors[3] = _afxCursors[1];
		_afxCursors[4] = ::LoadCursor(hInst, MAKEINTRESOURCE(AFX_IDC_TRACKNS));
		_afxCursors[5] = ::LoadCursor(hInst, MAKEINTRESOURCE(AFX_IDC_TRACKWE));
		_afxCursors[6] = _afxCursors[4];
		_afxCursors[7] = _afxCursors[5];
		_afxCursors[8] = ::LoadCursor(hInst, MAKEINTRESOURCE(AFX_IDC_TRACK4WAY));
		_afxCursors[9] = ::LoadCursor(hInst, MAKEINTRESOURCE(AFX_IDC_MOVE4WAY));

		// get default handle size from Windows profile setting
		static const TCHAR szWindows[] = _T("windows");
		static const TCHAR szInplaceBorderWidth[] =
			_T("oleinplaceborderwidth");
		_afxHandleSize = GetProfileInt(szWindows, szInplaceBorderWidth, 4);
		bInitialized = TRUE;
	//}
//	AfxUnlockGlobals(CRIT_RECTTRACKER);

	m_nStyle = 0;
	m_nHandleSize = _afxHandleSize;
	m_sizeMin.cy = m_sizeMin.cx = m_nHandleSize*2;

	m_rectLast.SetRectEmpty();
	m_sizeLast.cx = m_sizeLast.cy = 0;
	m_bErase = FALSE;
	m_bFinalErase =  FALSE;
}


void CMyTracker2::OnChangedRect( const CRect& rectOld )
{

  
}
void CMyTracker2::SetImageWidthandHeight()
{


}
void CMyTracker2::SetTest()
{

}


BOOL CMyTracker2::TrackHandle(int nHandle, CWnd* pWnd, CPoint point,
	CWnd* pWndClipTo)
{
	ASSERT(nHandle >= 0);
	ASSERT(nHandle <= 8);   // handle 8 is inside the rect

	// don't handle if capture already set
	if (::GetCapture() != NULL)
		return FALSE;

	AfxLockTempMaps();  // protect maps while looping

	ASSERT(!m_bFinalErase);

		// save original width & height in pixels
		int nWidth = m_rect.Width();
		int nHeight = m_rect.Height();

		// set capture to the window which received this message
		//pWnd->SetCapture();
		//ASSERT(pWnd == CWnd::GetCapture());
		pWnd->UpdateWindow();
		if (pWndClipTo != NULL)
			pWndClipTo->UpdateWindow();
		CRect rectSave = m_rect;

		// find out what x/y coords we are supposed to modify
		int *px, *py;
		int xDiff, yDiff;
		GetModifyPointers(nHandle, &px, &py, &xDiff, &yDiff);
		xDiff = point.x - xDiff;
		yDiff = point.y - yDiff;

		// get DC for drawing
		CDC* pDrawDC;
		if (pWndClipTo != NULL)
		{
			// clip to arbitrary window by using adjusted Window DC
			pDrawDC = pWndClipTo->GetDCEx(NULL, DCX_CACHE);
		}
		else
		{
			// otherwise, just use normal DC
			pDrawDC = pWnd->GetDC();
		}
		ASSERT_VALID(pDrawDC);

		CRect rectOld;
		BOOL bMoved = FALSE;

		// get messages until capture lost or cancelled/accepted
		for (;;)
		{
			MSG msg;
			VERIFY(::GetMessage(&msg, NULL, 0, 0));

			//if (CWnd::GetCapture() != pWnd)
			//	break;

			switch (msg.message)
			{
			// handle movement/accept messages
			case WM_LBUTTONUP:
			case WM_MOUSEMOVE:
				rectOld = m_rect;
				// handle resize cases (and part of move)
				if (px != NULL)
					*px = (int)(short)LOWORD(msg.lParam) - xDiff;
				if (py != NULL)
					*py = (int)(short)HIWORD(msg.lParam) - yDiff;

				// handle move case
				if (nHandle == hitMiddle)
				{
					m_rect.right = m_rect.left + nWidth;
					m_rect.bottom = m_rect.top + nHeight;
				}
				// allow caller to adjust the rectangle if necessary
				AdjustRect(nHandle, &m_rect);

				// only redraw and callback if the rect actually changed!
				m_bFinalErase = (msg.message == WM_LBUTTONUP);
				if (!rectOld.EqualRect(&m_rect) || m_bFinalErase)
				{
					if (bMoved)
					{
						m_bErase = TRUE;
						DrawTrackerRect(&rectOld, pWndClipTo, pDrawDC, pWnd);
					}
					OnChangedRect(rectOld);
					if (msg.message != WM_LBUTTONUP)
						bMoved = TRUE;
				}
				if (m_bFinalErase)
					goto ExitLoop;

				if (!rectOld.EqualRect(&m_rect))
				{
					m_bErase = FALSE;
					DrawTrackerRect(&m_rect, pWndClipTo, pDrawDC, pWnd);
				}
				break;

			// handle cancel messages
			case WM_KEYDOWN:
				if (msg.wParam != VK_ESCAPE)
					break;
			case WM_RBUTTONDOWN:
				if (bMoved)
				{
					m_bErase = m_bFinalErase = TRUE;
					DrawTrackerRect(&m_rect, pWndClipTo, pDrawDC, pWnd);
				}
				m_rect = rectSave;
				goto ExitLoop;

			// just dispatch rest of the messages
			default:
				DispatchMessage(&msg);
				break;
			}
		}

	ExitLoop:
		if (pWndClipTo != NULL)
			pWndClipTo->ReleaseDC(pDrawDC);
		else
			pWnd->ReleaseDC(pDrawDC);
		//ReleaseCapture();

		AfxUnlockTempMaps(FALSE);

		// restore rect in case bMoved is still FALSE
		if (!bMoved)
		m_rect = rectSave;
//		bTrackMoved=true;
		SetTrackRectData();
		m_bFinalErase = FALSE;
		m_bErase = FALSE;

		// return TRUE only if rect has changed
		return !rectSave.EqualRect(&m_rect);
}
void CMyTracker2::SetTrackRectData()
{
	float hs=(float)hscrlpos;
	float vs=(float)vscrlpos;
	CRect oldrect;
	InitalRect=FirstIniRect;
    InitalRect.left  =long((float(m_rect.left))/scale   +hs/scale+0.5f);//-InitalRect.left;
	InitalRect.top   =long((float(m_rect.top))/scale   +vs/scale+0.5f);//-InitalRect.top;
	InitalRect.right =long((float(m_rect.right))/scale +hs/scale+0.5f);//-InitalRect.right;
    InitalRect.bottom=long((float(m_rect.bottom))/scale+vs/scale+0.5f);//-InitalRect.bottom;
    
   for(int i=0; i<BallCol; i++)
	{
		for(int j=0; j<BallRow; j++)
		{
			  InitalSmallRect[i][j].left  =long((float(SmallRect[i][j].left))/scale   +hs/scale+0.5f);//-InitalRect.left;
	          InitalSmallRect[i][j].top   =long((float(SmallRect[i][j].top))/scale   +vs/scale+0.5f);//-InitalRect.top;
	          InitalSmallRect[i][j].right =long((float(SmallRect[i][j].right))/scale +hs/scale+0.5f);//-InitalRect.right;
              InitalSmallRect[i][j].bottom=long((float(SmallRect[i][j].bottom))/scale+vs/scale+0.5f);//-InitalRect.bottom;
			

			  InitalBallRect[i][j].left  =long((float(BallRect[i][j].left))/scale   +hs/scale+0.5f);//-InitalRect.left;
	          InitalBallRect[i][j].top   =long((float(BallRect[i][j].top))/scale   +vs/scale+0.5f);//-InitalRect.top;
	          InitalBallRect[i][j].right =long((float(BallRect[i][j].right))/scale +hs/scale+0.5f);//-InitalRect.right;
              InitalBallRect[i][j].bottom=long((float(BallRect[i][j].bottom))/scale+vs/scale+0.5f);//-InitalRect.bottom;
		      
		
		}
	}
   

	/*if(TrackType==104)
	{
       RebuildTrack();
	}
	else if(TrackType==100)
	{
	  pDoc1->SurfaceTrack[0].InitalRect.left=InitalRect.left;
	  pDoc1->SurfaceTrack[0].InitalRect.top=InitalRect.top;
	}
    
	else if(TrackType==101)
	{
	  pDoc1->SurfaceTrack[1].InitalRect.right=InitalRect.right;
	  pDoc1->SurfaceTrack[1].InitalRect.top=InitalRect.top;
	}
    
	else if(TrackType==102)
	{
	  pDoc1->SurfaceTrack[2].InitalRect.right=InitalRect.right;
	  pDoc1->SurfaceTrack[2].InitalRect.bottom=InitalRect.bottom;
	}

	else if(TrackType==103)
	{
	  pDoc1->SurfaceTrack[3].InitalRect.left=InitalRect.left;
	  pDoc1->SurfaceTrack[3].InitalRect.bottom=InitalRect.bottom;
	}*/
}

void CMyTracker2::RebuildTrack()
{

    int sx=InitalRect.left;
	int sy=InitalRect.top;
	int ex=InitalRect.right;
	int ey=InitalRect.bottom;

  

	/*dx=pDoc1->SurfaceTrack[0].InitalRect.Width();
	dy=pDoc1->SurfaceTrack[0].InitalRect.Height();
    
   
	pDoc1->SurfaceTrack[0].InitalRect.left=InitalRect.left;
	pDoc1->SurfaceTrack[0].InitalRect.top=InitalRect.top;
	pDoc1->SurfaceTrack[0].InitalRect.right=InitalRect.left+dx;
	pDoc1->SurfaceTrack[0].InitalRect.bottom=InitalRect.top+dy;


	dx=pDoc1->SurfaceTrack[1].InitalRect.Width();
	dy=pDoc1->SurfaceTrack[1].InitalRect.Height();
	pDoc1->SurfaceTrack[1].InitalRect.left=InitalRect.right-dx;
	pDoc1->SurfaceTrack[1].InitalRect.top=InitalRect.top;
	pDoc1->SurfaceTrack[1].InitalRect.right=InitalRect.right;
	pDoc1->SurfaceTrack[1].InitalRect.bottom=InitalRect.top+dy;


	
	dx=pDoc1->SurfaceTrack[2].InitalRect.Width();
	dy=pDoc1->SurfaceTrack[2].InitalRect.Height();
	pDoc1->SurfaceTrack[2].InitalRect.left=InitalRect.right-dx;
	pDoc1->SurfaceTrack[2].InitalRect.top=InitalRect.bottom-dy;
	pDoc1->SurfaceTrack[2].InitalRect.right=InitalRect.right;
	pDoc1->SurfaceTrack[2].InitalRect.bottom=InitalRect.bottom;


	dx=pDoc1->SurfaceTrack[3].InitalRect.Width();
	dy=pDoc1->SurfaceTrack[3].InitalRect.Height();
	pDoc1->SurfaceTrack[3].InitalRect.left=InitalRect.left;
	pDoc1->SurfaceTrack[3].InitalRect.top=InitalRect.bottom-dy;
	pDoc1->SurfaceTrack[3].InitalRect.right=InitalRect.left+dx;
	pDoc1->SurfaceTrack[3].InitalRect.bottom=InitalRect.bottom;
*/






}

BOOL CMyTracker2::Track(CWnd* pWnd, CPoint point, BOOL bAllowInvert,
	CWnd* pWndClipTo)
{
	// perform hit testing on the handles
	int nHandle = HitTestHandles(point);

	if(TrackType==100 || TrackType==101 || TrackType==102 || TrackType==103)
	{
		if(nHandle==8) return false;
		if(TrackType==100){
			if(!(nHandle ==2 || nHandle ==5 || nHandle ==6))
				return false;
		}

		if(TrackType==101){
			if(!(nHandle ==3 || nHandle ==6 || nHandle ==7))
				return false;
		}

		if(TrackType==102){
			if(!(nHandle ==0 || nHandle ==4 || nHandle ==7))
				return false;
		}

		if(TrackType==103){
			if(!(nHandle ==1 || nHandle ==4 || nHandle ==5))
				return false;
		}

	}
	if (nHandle < 0)
	{
		// didn't hit a handle, so just return FALSE
		return FALSE;
	}

	// otherwise, call helper function to do the tracking
	m_bAllowInvert = bAllowInvert;
	return TrackHandle(nHandle, pWnd, point, pWndClipTo);
}

