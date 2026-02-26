// Proc.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "Proc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CProc

CProc::CProc()
{
}

CProc::~CProc()
{
//	AfxMessageBox("CProc");
}


BEGIN_MESSAGE_MAP(CProc, CWnd)
	//{{AFX_MSG_MAP(CProc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CProc message handlers

void CProc::ImgMemset(BYTE *Img)
{	
	for(register int j=0;j<IMAGE_Y_SIZE1; j++)  
   		memset(Img+j*IMAGE_X_SIZE1,0,IMAGE_X_SIZE1);

}
