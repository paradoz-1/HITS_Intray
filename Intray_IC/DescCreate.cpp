// DescCreate.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "DescCreate.h"
#include "HITSDoc.h"
#include "HitsView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDescCreate

CDescCreate::CDescCreate()
{
}

CDescCreate::~CDescCreate()
{
//	AfxMessageBox("CDescCreate");
}


BEGIN_MESSAGE_MAP(CDescCreate, CWnd)
	//{{AFX_MSG_MAP(CDescCreate)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CDescCreate message handlers
//extern CHITSView* pView1;

void CDescCreate::ScreenCreate()
{
   
   CRect r =pFrame1->GetWindowSize();
      
   DlgDesc1.Create(IDD_DESC_DLG, pFrame1);
   DlgDesc1.ShowWindow(SW_SHOW);
}






