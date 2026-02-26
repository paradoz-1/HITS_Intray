// TimeDefProc.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "TimeDefProc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTimeDefProc

CTimeDefProc::CTimeDefProc()
{
}

CTimeDefProc::~CTimeDefProc()
{
//	AfxMessageBox("CTimeDefProc");
}


BEGIN_MESSAGE_MAP(CTimeDefProc, CWnd)
	//{{AFX_MSG_MAP(CTimeDefProc)
	ON_WM_TIMER()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CTimeDefProc message handlers

void CTimeDefProc::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	switch(nIDEvent)
	{
	  case 0:
	  break;
	
	  case 1:
	  break;

	  
	  default:
	  break;
	}

	CWnd::OnTimer(nIDEvent);
}
