// ThreadCtrl.cpp : implementation file
//

#include "stdafx.h"
#include "ThreadCtrl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CThreadCtrl

CThreadCtrl::CThreadCtrl()
{

}

CThreadCtrl::~CThreadCtrl()
{
//	AfxMessageBox("CThreadCtrl");
}


BEGIN_MESSAGE_MAP(CThreadCtrl, CWnd)
	//{{AFX_MSG_MAP(CThreadCtrl)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CThreadCtrl message handlers

void CThreadCtrl::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
/*	 CDC* winDC;
	 CDC memDC;
	 CBrush Brush;
	 CRect rect ;
	 GetClientRect(rect);
     int width = rect.right;
	 COLORREF color;
	 winDC = GetDC();
	 memDC.CreateCompatibleDC(winDC);
	 CBitmap dummyBMP;
	 float fStep;          
     int i;      
     fStep = (float)(width) / 256.0f;
   	 CRect rectFill;
	 GetClientRect(rectFill);
	 //rectFill.bottom=height-1;
      for (int i = 0; i < 256; i++)
		{
			rectFill.left =(int)(i * fStep);
		    rectFill.right= min( (int) ((i+1) * fStep) , width-1 ); 		
        	Brush.CreateSolidBrush(RGB(i,i,i)); 		    
			memDC.FillRect(&rectFill, &Brush);
       		Brush.DeleteObject();
		} 
*/
	CRect rcClient;
	GetClientRect(rcClient);

	if (m_MemDC.GetSafeHdc() != NULL)
		{
    	 dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &m_MemDC, 0, 0, SRCCOPY);
		}
	// Do not call CWnd::OnPaint() for painting messages
}	

BOOL CThreadCtrl::Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext) 
{
	// TODO: Add your specialized code here and/or call the base class
	static CString className = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW);
	return  CWnd::CreateEx(WS_EX_CLIENTEDGE | WS_EX_STATICEDGE, 
		className, NULL, dwStyle, 
		rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top,
		pParentWnd->GetSafeHwnd(), (HMENU) nID);

}

void CThreadCtrl::InvalidateCtrl()
{
	// Small optimization that just invalidates the client area
	// (The borders don't usually need updating)
	CClientDC dc(this);
	CRect rcClient;
    CRect rect;
	GetClientRect(rcClient);
    GetClientRect(rect);
    
     CBrush Brush;
	 if (m_MemDC.GetSafeHdc() == NULL)
	 {
		m_MemDC.CreateCompatibleDC(&dc);
		m_Bitmap.CreateCompatibleBitmap(&dc,rcClient.Width(),rcClient.Height());
		m_MemDC.SelectObject(m_Bitmap);
		// draw scale
	    float fStep;          
//        int i;      
        fStep = (float)(rcClient.right) / 256.0f;
   	   for (int i = 0; i < 256; i++)
		{
			rect.left =(int)(i * fStep);
		    rect.right= min( (int) ((i+1) * fStep) , rcClient.right ); 		
        	Brush.CreateSolidBrush(RGB(i,i,i)); 		    
			m_MemDC.FillRect(&rect, &Brush);
       		Brush.DeleteObject();
		} 	
	   
	}
	 InvalidateRect(rcClient);
}
