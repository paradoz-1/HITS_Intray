// EditEx.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "EditEx.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEditEx

CEditEx::CEditEx()
{
 m_brush.CreateSolidBrush(RGB(0,0,0));

}

CEditEx::~CEditEx()
{
//	AfxMessageBox("CEditEx");
	m_brush.DeleteObject();
}


BEGIN_MESSAGE_MAP(CEditEx, CEdit)
	//{{AFX_MSG_MAP(CEditEx)
	ON_WM_CTLCOLOR_REFLECT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CEditEx message handlers

HBRUSH CEditEx::CtlColor(CDC* pDC, UINT nCtlColor) 
{
	// TODO: Change any attributes of the DC here
	
	pDC->SetBkMode(TRANSPARENT);		
	//pDC->SetBkColor (RGB(255,255,255));
	pDC->SetTextColor(RGB(0,255,0));
	// TODO: Return a non-NULL brush if the parent's handler should not be called
	return(HBRUSH) m_brush;
	// TODO: Return a non-NULL brush if the parent's handler should not be called
}
