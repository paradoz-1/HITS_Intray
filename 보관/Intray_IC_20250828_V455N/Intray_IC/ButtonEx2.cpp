// BitButton.cpp : implementation file
//

#include "stdafx.h"
#include "ButtonEx2.h"
#include "HITS.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CBitButton
//#include "motor.h"
#include "resource.h"
//#include "defcolor.h"

#define RGB_BUTTON_BLACK    (GetSysColor(COLOR_WINDOWFRAME))
#define RGB_BUTTON_WHITE    (GetSysColor(COLOR_BTNHIGHLIGHT))
#define RGB_BUTTON_LIGHT    (GetSysColor(COLOR_BTNFACE))

#define RGB_BUTTON_DARK     (GetSysColor(COLOR_3DDKSHADOW))

#define BORDER_CLEAR		0x0000L
#define BORDER_PUSHED		0x0001L
#define BORDER_NONPUSHED	0x0002L

CButtonEx2::CButtonEx2()
{
  btnColor=F_BLUE;
  m_bDisabled=FALSE;
}

CButtonEx2::~CButtonEx2()
{
//	AfxMessageBox("CButtonEx2");
}


BEGIN_MESSAGE_MAP(CButtonEx2, CButton)
	//{{AFX_MSG_MAP(CBitButton)
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CButtonEx2 message handlers
/////
////////////////////////////////////////
////////////////////////////////////////////////

void CButtonEx2 ::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) 
{

	CDC* pDC;
	CBrush brush(RGB(0,0,255));
	CRect rc;
	CString	strTitle;
	UINT	nFormat; //For DrawText
//	UINT	nFlags;	//For DrawBitmap
	CBitmap*	pBitmap=NULL;
	
	pDC=CDC::FromHandle(lpDrawItemStruct->hDC);
	VERIFY(pDC);
	rc.CopyRect(&lpDrawItemStruct->rcItem);

	nFormat=DT_SINGLELINE;
	//iSaveDC=pDC->SaveDC();
		
	int nOldBkMode = pDC->SetBkMode(TRANSPARENT);
	
	pDC->FillSolidRect(rc,btnColor);

	GetWindowText( strTitle );
	DWORD dwOldColor = pDC->SetTextColor( RGB(0xff,0xff,0xff) );
	pDC->DrawText( strTitle, &lpDrawItemStruct->rcItem, DT_VCENTER|DT_CENTER|DT_SINGLELINE );
	pDC->SetTextColor( dwOldColor );
	pDC->SetBkMode( nOldBkMode );
	//pDC->RestoreDC(iSaveDC);
}


int CButtonEx2 ::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CButton::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	m_bDisabled=(lpCreateStruct->style & WS_DISABLED);
	return 0;
}


void CButtonEx2::SetBtnColor(COLORREF color)
{
   
   btnColor = color;
   if(btnColor !=OldbtnColor)
     RedrawWindow(NULL);
   OldbtnColor=color;
}
