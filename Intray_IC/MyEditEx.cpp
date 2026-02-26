// MyEditEx.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "MyEditEx.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// MyEditEx

MyEditEx::MyEditEx()
{
}

MyEditEx::~MyEditEx()
{
}


BEGIN_MESSAGE_MAP(MyEditEx, CEdit)
	//{{AFX_MSG_MAP(MyEditEx)
	ON_WM_CHAR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// MyEditEx message handlers

void MyEditEx::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	
	if(pFrame1->nOperationLevel<2) return;
	CEdit::OnChar(nChar, nRepCnt, nFlags);
}
