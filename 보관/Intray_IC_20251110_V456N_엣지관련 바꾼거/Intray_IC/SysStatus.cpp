// SysStatus.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "SysStatus.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSysStatus

CSysStatus::CSysStatus()
{
	bAutoRunStatus=false;
}

CSysStatus::~CSysStatus()
{
//	AfxMessageBox("CSysStatus");
}


BEGIN_MESSAGE_MAP(CSysStatus, CWnd)
	//{{AFX_MSG_MAP(CSysStatus)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CSysStatus message handlers
bool CSysStatus::GetSysOperMode()
{

   if(bAutoRunStatus) return bAutoRunStatus;
   //if()
   return true;
}
void CSysStatus::SetSysOperMode(int mode)
{

}
