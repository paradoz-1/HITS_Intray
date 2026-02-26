// CG: This file was added by the Splash Screen component.
// Splash.cpp : implementation file
//

#include "stdafx.h"  // e. g. stdafx.h
#include "resource.h"  // e.g. resource.h
#include "Splash.h"  // e.g. splash.h
//#include "CommonDef.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
//   Splash Screen class

BOOL CSplashWnd::c_bShowSplashWnd;
CSplashWnd* CSplashWnd::c_pSplashWnd;
CSplashWnd::CSplashWnd()
{
	nTextPos = 600;
}

CSplashWnd::~CSplashWnd()
{
//	AfxMessageBox("CSplashWnd");
	// Clear the static window pointer.
	ASSERT(c_pSplashWnd == this);
	c_pSplashWnd = NULL;
}

BEGIN_MESSAGE_MAP(CSplashWnd, CWnd)
	//{{AFX_MSG_MAP(CSplashWnd)
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_TIMER()
	ON_WM_SHOWWINDOW()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

void CSplashWnd::EnableSplashScreen(BOOL bEnable /*= TRUE*/)
{
	c_bShowSplashWnd = bEnable;
}

void CSplashWnd::ShowSplashScreen(CWnd* pParentWnd /*= NULL*/, int mode /*=MAIN_SPLASH*/)
{
	if (!c_bShowSplashWnd || c_pSplashWnd != NULL)
		return;

	// Allocate a new splash screen, and create the window.
	c_pSplashWnd = new CSplashWnd;
	if (!c_pSplashWnd->Create(pParentWnd, mode))
	{
		delete c_pSplashWnd;
		c_pSplashWnd =NULL;    
	}
	else
		c_pSplashWnd->UpdateWindow();
}

BOOL CSplashWnd::PreTranslateAppMessage(MSG* pMsg)
{
	if (c_pSplashWnd == NULL)
		return FALSE;

	// If we get a keyboard or mouse message, hide the splash screen.
	if (pMsg->message == WM_KEYDOWN			||
	    pMsg->message == WM_SYSKEYDOWN		||
	    pMsg->message == WM_LBUTTONDOWN		||
	    pMsg->message == WM_RBUTTONDOWN		||
	    pMsg->message == WM_MBUTTONDOWN		||
	    pMsg->message == WM_NCLBUTTONDOWN	||
	    pMsg->message == WM_NCRBUTTONDOWN	||
	    pMsg->message == WM_NCMBUTTONDOWN)
	{
		c_pSplashWnd->HideSplashScreen();
		return TRUE;	// message handled here
	}

	return FALSE;	// message not handled
}

BOOL CSplashWnd::Create(CWnd* pParentWnd /*= NULL*/, int mode/*= MAIN_SPLASH*/)
{
	BOOL bReturn;

	if(mode == MAIN_SPLASH) {
		if (!m_bitmap.LoadBitmap(IDB_SPLASH))
			return FALSE;
	}
	else {
		if(!m_bitmap.LoadBitmap(IDB_SPLASH2))
			return FALSE;
	}

	BITMAP bm;
	m_bitmap.GetBitmap(&bm);

	bReturn = CreateEx(0,
		AfxRegisterWndClass(0, AfxGetApp()->LoadStandardCursor(IDC_ARROW)),
		NULL, WS_POPUP | WS_VISIBLE, 0, 0, bm.bmWidth, bm.bmHeight, pParentWnd->GetSafeHwnd(), NULL);

	if (bReturn)
	{
		nTextPos = 160;//103;
		CSplashWnd::ShowMessage("Application Initialize");
	}

	return bReturn;

}

void CSplashWnd::HideSplashScreen()
{
	c_pSplashWnd->DestroyWindow();
}


void CSplashWnd::PostNcDestroy()
{
	// Free the C++ class.
	delete this;
}

int CSplashWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// Center the window.
	CenterWindow();

	// Set a timer to destroy the splash screen.
//	SetTimer(1, 3000, NULL);

	return 0;
}

void CSplashWnd::OnPaint()
{
	CPaintDC dc(this);

	CDC dcImage;
	if (!dcImage.CreateCompatibleDC(&dc))
		return;

	BITMAP bm;
	m_bitmap.GetBitmap(&bm);

	// Paint the image.
	CBitmap* pOldBitmap = dcImage.SelectObject(&m_bitmap);
	dc.BitBlt(0, 0, bm.bmWidth, bm.bmHeight, &dcImage, 0, 0, SRCCOPY);
	dcImage.SelectObject(pOldBitmap);
}

void CSplashWnd::OnTimer(UINT nIDEvent)
{
	// Destroy the splash screen window.
//	HideSplashScreen();
}

void CSplashWnd::ShowMessage(CString str)
{
	char buf[100];
	sprintf_s(buf, "%s", str);

	c_pSplashWnd->nTextPos += 13;
	//::Sleep(100);
//	if(c_pSplashWnd->IsVisible())
	if(c_pSplashWnd)
	c_pSplashWnd->TextOut(400, c_pSplashWnd->nTextPos, buf, RGB(0,102,106), 10);
}

void CSplashWnd::SetCheckOK()
{
//	::Sleep(300);
//	if(c_pSplashWnd->IsVisible())
	if(c_pSplashWnd)
	c_pSplashWnd->TextOut(385, c_pSplashWnd->nTextPos, "OK", RGB(200,0,0), 10);
}

void CSplashWnd::SetCheckError()
{
//	::Sleep(100);
//	if(c_pSplashWnd->IsVisible())
	if(c_pSplashWnd)
	c_pSplashWnd->TextOut(385, c_pSplashWnd->nTextPos, "NG", RGB(200,0,0), 10);
}

void CSplashWnd::TextOut(int x, int y, char *str, COLORREF tcolor, int Fontsize)
{
	CBrush Brush;
	COLORREF pOldTextColor;
	CClientDC dc(this);
	CFont Font,*oldFont;

	dc.SetBkMode(TRANSPARENT);

	Font.CreateFont(Fontsize,6,0,0,FW_NORMAL,FALSE,FALSE,FALSE,
	DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,DEFAULT_QUALITY,
	DEFAULT_PITCH,"MS Sans Serif");

	oldFont = dc.SelectObject(&Font);
	pOldTextColor=dc.SetTextColor(tcolor);
	dc.TextOut(x,y,str,strlen(str));
	dc.SelectObject(oldFont);
	dc.SetTextColor(pOldTextColor);
	Font.DeleteObject();
}

void CSplashWnd::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CWnd::OnShowWindow(bShow, nStatus);
}
