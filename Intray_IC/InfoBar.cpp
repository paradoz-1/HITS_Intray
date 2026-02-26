/*
 Written by Steve Bryndin (fishbed@tezcat.com, steveb@gvsi.com).

 This code may be used in compiled form in any way you wish. This
 file may be redistributed unmodified by any means PROVIDING it is 
 not sold for profit without the authors written consent, and 
 providing that this notice and the authors name is included. 
 An email letting me know that you are using it would be 
 nice as well. 

 This software is provided "as is" without express or implied warranty. 
 Use it at you own risk! The author accepts no liability for any damages 
 to your computer or data these products may cause.
*/


// InfoBar.cpp : implementation file
//

#include "stdafx.h"
// For bitmap resources
#include "resource.h"
#include "InfoBar.h"
#include "ChildFrm.h"
#include <afxpriv.h>
#include "MainFrm.h"
#include "HITSView.h"
#include "ImgScrnView1.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern CMainFrame* pFrame1;
class CStaticCmdUI : public CCmdUI      
{
public: 
	virtual void SetText(LPCTSTR lpszText);
};

void CStaticCmdUI::SetText(LPCTSTR lpszText)
{
	CInfoBar* pInfoBar = (CInfoBar*)m_pOther;
	ASSERT(pInfoBar != NULL);

	pInfoBar->SetText(lpszText);
}


/////////////////////////////////////////////////////////////////////////////
// CInfoBar


extern CImgScrnView1* pImgScrnView_FIN;
CInfoBar::CInfoBar()
{
	m_cyBottomBorder = m_cyTopBorder = 4;	// l&r default to 6; t&b was 1
	m_caption = "Default";					// must have some text for CalcFixedLayout
	m_cxAvailable = 0;
	m_crBackgroundColor = ::GetSysColor(COLOR_3DSHADOW); //Gray
	m_crTextColor = RGB(255,255,255); // White
}

CInfoBar::~CInfoBar()
{
//	AfxMessageBox("CInfoBar");
}


BEGIN_MESSAGE_MAP(CInfoBar, CControlBar)
	//{{AFX_MSG_MAP(CInfoBar)
	ON_WM_CREATE()
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_SIZEPARENT, OnSizeParent)
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CInfoBar message handlers

int CInfoBar::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CControlBar::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	// TODO: Add your specialized creation code here
	// Comment out this next line for a different 3D effect
	ModifyStyleEx(0, WS_EX_CLIENTEDGE /*WS_EX_STATICEDGE*/);
//	ModifyStyle(0, WS_DLGFRAME);
//	ModifyStyle(0, WS_THICKFRAME);
	// Create a font twice as tall as the system status bar font
	NONCLIENTMETRICS metrics;
	metrics.cbSize = sizeof(metrics);
	SystemParametersInfo(SPI_GETNONCLIENTMETRICS, 0, &metrics, 0);

	metrics.lfStatusFont.lfHeight =14;
	VERIFY(m_font.CreateFontIndirect(&metrics.lfStatusFont));
	return 0;
}

BOOL CInfoBar::OnEraseBkgnd(CDC* pDC) 
{
	// TODO: Add your message handler code here and/or call default
	CRect rect;
	GetClientRect(rect);
	pDC->FillSolidRect(rect, m_crBackgroundColor);

	return CControlBar::OnEraseBkgnd(pDC);
}

void CInfoBar::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	CRect r;
	GetClientRect(r);
	CalcInsideRect(r, TRUE);
	r.InflateRect(0, 2);
    Inforect =CRect(r.left,r.top,r.left+r.Width()/2+r.Width()/3,r.top+r.Height()/2+r.Height()/3);
	CFont* pOldFont = dc.SelectObject(&m_font);

	dc.SetTextColor(m_crTextColor);
	dc.DrawText(m_caption, -1, r, DT_EDITCONTROL |
		DT_EXTERNALLEADING | DT_LEFT | DT_WORDBREAK | DT_END_ELLIPSIS);

	dc.DrawState(CPoint((r.right - m_sizeBitmap.cx), 
		         (r.bottom - m_sizeBitmap.cy)/2), 
				 m_sizeBitmap, &m_bm, DST_BITMAP);

	if (pOldFont != NULL)
		dc.SelectObject(pOldFont);
	rZoomMenu=CRect(r.Width()-75,0,r.Width()-75+14,19);
	rZoomFit=CRect(r.Width()-55,0,r.Width()-55+14,19);
	rZoomIn=CRect(r.Width()-33,0,r.Width()-33+14,19);
	rZoomOut=CRect(r.Width()-11,0,r.Width()-11+14,19);

	DrawZoomInOutBut(3,true);
}

LRESULT CInfoBar::OnSizeParent(WPARAM, LPARAM lParam)
{
	AFX_SIZEPARENTPARAMS* lpLayout = (AFX_SIZEPARENTPARAMS*)lParam;

	// keep track of the available width for use by CalcFixedLayout later	
	m_cxAvailable = lpLayout->rect.right - lpLayout->rect.left;

	return CControlBar::OnSizeParent(0, lParam);
}

// Overridden virtual helper methods

void CInfoBar::OnUpdateCmdUI(CFrameWnd* pTarget, BOOL bDisableIfNoHndler)
{
	CStaticCmdUI state;
	state.m_pOther = this;
	state.m_nIndexMax = 1;		// there's only one thing to update
	state.m_nID = AFX_IDW_STATUS_BAR;

	// allow the statusbar itself to have update handlers
	if (CWnd::OnCmdMsg(state.m_nID, CN_UPDATE_COMMAND_UI, &state, NULL))
		return;

	// allow target (owner) to handle the remaining updates
	state.DoUpdate(pTarget, FALSE);
}

CSize CInfoBar::CalcFixedLayout(BOOL bStretch, BOOL bHorz)
{
	// Get border size (values will be negative)
	CRect rBorder; rBorder.SetRectEmpty();
	CalcInsideRect(rBorder, bHorz);

	// Based on the available width minus the border area,
	// calculate the necessary Y value to hold the text
	rBorder.top =4; rBorder.bottom=-4;
	rBorder.left =6; rBorder.right =-6;
	CRect rCalc(0, 0, m_cxAvailable - (-rBorder.Width()), 0);
	{
		CClientDC dc(this);
		CFont* pOldFont = dc.SelectObject(&m_font);

		dc.DrawText(m_caption, -1, rCalc, DT_CALCRECT | DT_EDITCONTROL |
			DT_EXTERNALLEADING | DT_LEFT | DT_WORDBREAK);

		if (pOldFont != NULL)
			dc.SelectObject(pOldFont);
	}

	// The Y value is the sum of the calculated height from DrawText,
	// plus the top and bottom border.
	CSize size;
	size.cx = 32767;
	size.cy = rCalc.Height();
	size.cy += (-rBorder.Height());
    size.cy =24;
	return size;
}

void CInfoBar::SetText(LPCTSTR lpszNew)
{
	ASSERT(lpszNew && AfxIsValidString(lpszNew));

	if (m_caption != lpszNew)
	{
		m_caption = lpszNew;
		Invalidate();
	}
}


BOOL CInfoBar::SetBitmap(UINT nResID)
{
	BOOL bRet = FALSE;
	BITMAP	bitmap;	
	CSize bitSize;

	m_bm.DeleteObject();
	bRet = m_bm.LoadBitmap(nResID);
	if(bRet)
	{
		m_bm.GetBitmap(&bitmap);
		m_sizeBitmap.cx = bitmap.bmWidth;
		m_sizeBitmap.cy = bitmap.bmHeight;
	}
	Invalidate();
	return bRet;
}

BOOL CInfoBar::SetTextFont(LPCTSTR lpFontName)
{
	BOOL bRet;
	m_font.DeleteObject();
	
	NONCLIENTMETRICS metrics;
	metrics.cbSize = sizeof(metrics);
	SystemParametersInfo(SPI_GETNONCLIENTMETRICS, 0, &metrics, 0);

	metrics.lfStatusFont.lfHeight *= 2;
	strcpy_s(metrics.lfStatusFont.lfFaceName, lpFontName);
	bRet = m_font.CreateFontIndirect(&metrics.lfStatusFont);
	Invalidate();
	return bRet;
}

void CInfoBar::SetBackgroundColor(COLORREF crNew)
{
	m_crBackgroundColor = crNew;
	Invalidate();
}

void CInfoBar::SetTextColor(COLORREF crNew)
{
	m_crTextColor = crNew;
	Invalidate();
}


void CInfoBar::DrawZoomInOutBut(int s,bool up)
{
	CClientDC dc(this);	
	
	// Memory delete를 시켜 주기 위해 사용(Onpaint에서 호출 되다가 delete안되고 프로그램이 죽는 경우 방지)
	CDC _pDisplayMemDC1;
	CDC _pDisplayMemDC2;
	CDC _pDisplayMemDC3;
	CDC _pDisplayMemDC4;
	CDC* pDisplayMemDC1 =&_pDisplayMemDC1;
	CDC* pDisplayMemDC2 =&_pDisplayMemDC2;
	CDC* pDisplayMemDC3 =&_pDisplayMemDC3;
	CDC* pDisplayMemDC4 =&_pDisplayMemDC4;
	
	CBitmap _pZoomBitmap1;
	CBitmap _pZoomBitmap2;
	CBitmap _pZoomBitmap3;
	CBitmap _pZoomBitmap4;
	CBitmap* pZoomBitmap1=&_pZoomBitmap1;
	CBitmap* pZoomBitmap2=&_pZoomBitmap2;
	CBitmap* pZoomBitmap3=&_pZoomBitmap3;
	CBitmap* pZoomBitmap4=&_pZoomBitmap4;
	
	/*
	CDC* pDisplayMemDC1 = new CDC;
	CDC* pDisplayMemDC2 = new CDC;
	CDC* pDisplayMemDC3 = new CDC;
	CDC* pDisplayMemDC4 = new CDC;
	
	CBitmap* pZoomBitmap1 = new CBitmap;
	CBitmap* pZoomBitmap2 = new CBitmap;
	CBitmap* pZoomBitmap3 = new CBitmap;
	CBitmap* pZoomBitmap4 = new CBitmap;
	*/
	switch(s)
	{
	case 0:
		
        if(up)
			pZoomBitmap1->LoadBitmap(IDB_ZOOMFIT);
		else 
			pZoomBitmap1->LoadBitmap(IDB_ZOOMFITD);
		break;
		
	case 1:
		if(up)
			pZoomBitmap2->LoadBitmap(IDB_ZOOMIN);
		else 
			pZoomBitmap2->LoadBitmap(IDB_ZOOMIND);
		break;
		
	case 2:
		if(up)
			pZoomBitmap3->LoadBitmap(IDB_ZOOMOUT);
		else 
			pZoomBitmap3->LoadBitmap(IDB_ZOOMOUTD);
		break;
		
	case 3:
		pZoomBitmap1->LoadBitmap(IDB_ZOOMFIT);
		pZoomBitmap2->LoadBitmap(IDB_ZOOMIN);
		pZoomBitmap3->LoadBitmap(IDB_ZOOMOUT);
		pZoomBitmap4->LoadBitmap(IDB_MENU);
		
		break;
		
	case 4:
        if(up)
			pZoomBitmap4->LoadBitmap(IDB_MENU);
		else 
			pZoomBitmap4->LoadBitmap(IDB_MENUD);
		
		break;
	}
	pDisplayMemDC1->CreateCompatibleDC(&dc);
	CBitmap* pOldBitmap1 = (CBitmap*) pDisplayMemDC1->SelectObject(pZoomBitmap1);
	dc.BitBlt(rZoomFit.left,rZoomFit.top,rZoomFit.right,rZoomFit.bottom,pDisplayMemDC1,0,0,SRCCOPY);
	
	pDisplayMemDC2->CreateCompatibleDC(&dc);
	CBitmap* pOldBitmap2 = (CBitmap*) pDisplayMemDC2->SelectObject(pZoomBitmap2);
	dc.BitBlt(rZoomIn.left,rZoomFit.top,rZoomFit.right,rZoomFit.bottom,pDisplayMemDC2,0,0,SRCCOPY);
	
	pDisplayMemDC3->CreateCompatibleDC(&dc);
	CBitmap* pOldBitmap3 = (CBitmap*) pDisplayMemDC3->SelectObject(pZoomBitmap3);
	dc.BitBlt(rZoomOut.left,rZoomFit.top,rZoomFit.right,rZoomFit.bottom,pDisplayMemDC3,0,0,SRCCOPY);
	
	pDisplayMemDC4->CreateCompatibleDC(&dc);
	CBitmap* pOldBitmap4 = (CBitmap*) pDisplayMemDC4->SelectObject(pZoomBitmap4);
	dc.BitBlt(rZoomMenu.left,rZoomMenu.top,rZoomMenu.right,rZoomMenu.bottom,pDisplayMemDC4,0,0,SRCCOPY);
	
	pDisplayMemDC1->SelectObject(pOldBitmap1);
	//delete pDisplayMemDC1->SelectObject(pOldBitmap1);
	//delete pDisplayMemDC1; 
	//pDisplayMemDC1 =NULL;
	
	pDisplayMemDC2->SelectObject(pOldBitmap2);
	//delete pDisplayMemDC2->SelectObject(pOldBitmap2);
	//delete pDisplayMemDC2; 
	//pDisplayMemDC2 =NULL;
	
	pDisplayMemDC3->SelectObject(pOldBitmap3);
	//delete pDisplayMemDC3->SelectObject(pOldBitmap3);
	//delete pDisplayMemDC3; 
	//pDisplayMemDC3 =NULL;
	
	pDisplayMemDC4->SelectObject(pOldBitmap4);
	//delete pDisplayMemDC4->SelectObject(pOldBitmap4);
	//delete pDisplayMemDC4; 
	//pDisplayMemDC4 =NULL;	

	/*
	switch(s)
	{
	case 0:
		
        if(up)
			pZoomBitmap1->LoadBitmap(IDB_ZOOMFIT);
		else 
			pZoomBitmap1->LoadBitmap(IDB_ZOOMFITD);
		break;
		
	case 1:
		if(up)
			pZoomBitmap2->LoadBitmap(IDB_ZOOMIN);
		else 
			pZoomBitmap2->LoadBitmap(IDB_ZOOMIND);
		break;
		
	case 2:
		if(up)
			pZoomBitmap3->LoadBitmap(IDB_ZOOMOUT);
		else 
			pZoomBitmap3->LoadBitmap(IDB_ZOOMOUTD);
		break;
		
	case 3:
		pZoomBitmap1->LoadBitmap(IDB_ZOOMFIT);
		pZoomBitmap2->LoadBitmap(IDB_ZOOMIN);
		pZoomBitmap3->LoadBitmap(IDB_ZOOMOUT);
		pZoomBitmap4->LoadBitmap(IDB_MENU);
		
		break;
		
	case 4:
        if(up)
			pZoomBitmap4->LoadBitmap(IDB_MENU);
		else 
			pZoomBitmap4->LoadBitmap(IDB_MENUD);
		
		break;
	}
	pDisplayMemDC1->CreateCompatibleDC(&dc);
	CBitmap* pOldBitmap1 = (CBitmap*) pDisplayMemDC1->SelectObject(pZoomBitmap1);
	dc.BitBlt(rZoomFit.left,rZoomFit.top,rZoomFit.right,rZoomFit.bottom,pDisplayMemDC1,0,0,SRCCOPY);
	
	pDisplayMemDC2->CreateCompatibleDC(&dc);
	CBitmap* pOldBitmap2 = (CBitmap*) pDisplayMemDC2->SelectObject(pZoomBitmap2);
	dc.BitBlt(rZoomIn.left,rZoomFit.top,rZoomFit.right,rZoomFit.bottom,pDisplayMemDC2,0,0,SRCCOPY);
	
	pDisplayMemDC3->CreateCompatibleDC(&dc);
	CBitmap* pOldBitmap3 = (CBitmap*) pDisplayMemDC3->SelectObject(pZoomBitmap3);
	dc.BitBlt(rZoomOut.left,rZoomFit.top,rZoomFit.right,rZoomFit.bottom,pDisplayMemDC3,0,0,SRCCOPY);
	
	pDisplayMemDC4->CreateCompatibleDC(&dc);
	CBitmap* pOldBitmap4 = (CBitmap*) pDisplayMemDC4->SelectObject(pZoomBitmap4);
	dc.BitBlt(rZoomMenu.left,rZoomMenu.top,rZoomMenu.right,rZoomMenu.bottom,pDisplayMemDC4,0,0,SRCCOPY);
	
	delete pDisplayMemDC1->SelectObject(pOldBitmap1);
	//delete pDisplayMemDC1;   메모리 delete 위해 
	
	delete pDisplayMemDC2->SelectObject(pOldBitmap2);
	//delete pDisplayMemDC2; 
	
	delete pDisplayMemDC3->SelectObject(pOldBitmap3);
	//delete pDisplayMemDC3; 
	
	delete pDisplayMemDC4->SelectObject(pOldBitmap4);
	//delete pDisplayMemDC4; 

	*/
}


void CInfoBar::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	if(rZoomFit.PtInRect(point)){
       bZoomFitDown =true;
       DrawZoomInOutBut(0,false);
	}
	else if(rZoomIn.PtInRect(point)){
       bZoomInDown =true;
       DrawZoomInOutBut(1,false);
	  
	}
	else if(rZoomOut.PtInRect(point)){
       bZoomOutDown =true;
       DrawZoomInOutBut(2,false);
	}

	else if(rZoomMenu.PtInRect(point))
	{
        bZoomMenu =true;
		if(pFrame1->nOperationLevel ==0 || pFrame1->nOperationLevel ==1)
		{

		  CChildFrame* pFrame=(CChildFrame*)CWnd::FromHandle(Childhwnd);
		  if(pFrame ==pImgScrnView_FIN->pChildFrame)
		  {
           if(pFrame1->AutoProc.GetFinAutoMode() )
		   {
		    //SetText("AutoMode에서는 메뉴를 볼 수 없읍니다.");
			  SetText("don't see menu at the time of Auto-mode");
		    return;
		   }
		  }

		  else
		  {
			if(pFrame1->AutoProc.GetPreAutoMode() )
			{
		      //SetText("AutoMode에서는 메뉴를 볼 수 없읍니다.");
			  SetText("don't see menu at the time of Auto-mode");
		     return;
			} 
		  }
		}

       DrawZoomInOutBut(4,false);
	 }

	else 
	{
		CChildFrame* pFrame=(CChildFrame*)CWnd::FromHandle(Childhwnd);
		pFrame->SendMessage(WM_NCLBUTTONDOWN, WPARAM(HTCAPTION));
	}
	
	CControlBar::OnLButtonDown(nFlags, point);
}

void CInfoBar::OnLButtonUp(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	CChildFrame* pFrame=(CChildFrame*)CWnd::FromHandle(Childhwnd);
	if(rZoomFit.PtInRect(point)){
       DrawZoomInOutBut(0,true);
       if(bZoomFitDown){
	      pFrame->ZoomState(2);
		  bZoomFitDown=false;
	   }
	}
	else if(rZoomIn.PtInRect(point)){
       DrawZoomInOutBut(1,true);
       if(bZoomInDown){
	      pFrame->ZoomState(0);
		  bZoomInDown=false;
	   }
	}
	else if(rZoomOut.PtInRect(point)){
       DrawZoomInOutBut(2,true);
       if(bZoomOutDown){
	     // ZoomInOutandFit(1);
		  bZoomOutDown=false;
		  pFrame->ZoomState(1);
	   }
	}

	else if(rZoomMenu.PtInRect(point)){
       DrawZoomInOutBut(4,true);
	   
	   CChildFrame* pFrame=(CChildFrame*)CWnd::FromHandle(Childhwnd);
	   if(pFrame ==pImgScrnView_FIN->pChildFrame)
	   {
		   if(pFrame1->nOperationLevel ==0 || pFrame1->nOperationLevel ==1)
		   {
			 if(!pFrame1->AutoProc.GetFinAutoMode())
			 {
			   if(bZoomMenu)
			   {
				 ExecuteContextMenu();
				 bZoomMenu=false;
			   }
			   else bZoomMenu=false;
			 }
		   }

		   else
		   {
			   if(bZoomMenu)
			   {
				 ExecuteContextMenu();
				 bZoomMenu=false;
			   }
		   }
	   }
	   else
	   {
		   if(pFrame1->nOperationLevel ==0 || pFrame1->nOperationLevel ==1)
		   {
			 if(!pFrame1->AutoProc.GetPreAutoMode())
			 {
			   if(bZoomMenu)
			   {
				 ExecuteContextMenu();
				 bZoomMenu=false;
			   }
			   else bZoomMenu=false;
			 }
		   }

		   else
		   {
			   if(bZoomMenu)
			   {
				 ExecuteContextMenu();
				 bZoomMenu=false;
			   }
		   }
	   }
	   

	}
	CControlBar::OnLButtonUp(nFlags, point);
}
void CInfoBar::ExecuteContextMenu()
{

	CChildFrame* pFrame=(CChildFrame*)CWnd::FromHandle(Childhwnd);
	pFrame->ContextMenu();
}
void CInfoBar::UpdateInfoMessage(CString strInfo)
{
     m_caption = strInfo;
	 InvalidateRect(Inforect);
}


void CInfoBar::SetCurrentP(HWND m_hwnd)
{
	Childhwnd =m_hwnd;
}
