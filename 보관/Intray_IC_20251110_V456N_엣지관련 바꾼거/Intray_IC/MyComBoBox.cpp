// MyComBoBox.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "MyComBoBox.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMyComBoBox

CMyComBoBox::CMyComBoBox()
{
}

CMyComBoBox::~CMyComBoBox()
{
//	AfxMessageBox("CMyComBoBox");
}


BEGIN_MESSAGE_MAP(CMyComBoBox, CComboBox)
	//{{AFX_MSG_MAP(CMyComBoBox)
	ON_WM_LBUTTONDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMyComBoBox message handlers

void CMyComBoBox::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	AfxMessageBox("CAN NOT CHANGE ACCESS RIGHT IN HERE.\nPLEASE USE BUTTON ACCOUNT");
	return;
	CComboBox::OnLButtonDown(nFlags, point);
}
