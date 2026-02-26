// PrsProc.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "PrsProc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPrsProc

CPrsProc::CPrsProc()
{
}

CPrsProc::~CPrsProc()
{
}


BEGIN_MESSAGE_MAP(CPrsProc, CProc)
	//{{AFX_MSG_MAP(CPrsProc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPrsProc message handlers
void CPrsProc::ImageTransfer(int CamNo,int ProNo,int Width, int Height, BYTE *Img)
{
    
}

void CPrsProc::Init()
{

}
