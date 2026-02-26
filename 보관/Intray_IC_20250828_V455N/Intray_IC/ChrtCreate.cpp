// ChrtCreate.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "ChrtCreate.h"
#include "HITSDoc.h"
#include "HitsView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CChrtCreate

CChrtCreate::CChrtCreate()
{
}

CChrtCreate::~CChrtCreate()
{
//	AfxMessageBox("CChrtCreate");
}


BEGIN_MESSAGE_MAP(CChrtCreate, CWnd)
	//{{AFX_MSG_MAP(CChrtCreate)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CChrtCreate message handlers
//extern CHITSView* pView1;
void CChrtCreate::ScreenCreate()
{  
   CRect r =pFrame1->GetWindowSize();
   
   DlgChart1.Create(IDD_DLG_CHART1, pFrame1);
   DlgChart1.ShowWindow(SW_SHOW);
   DlgChart2.Create(IDD_DLG_CHART2, pFrame1);
   DlgChart2.ShowWindow(SW_SHOW);
    
}


void CChrtCreate::Reset(int Cam)
{
 /* if(Cam==FRONTQCCAM) //Front QC
       DlgChart1.m_ClickBox1.Reset();
  if(Cam==SMALLTOOLCAM) //Front QC
       DlgChart1.m_ClickBox2.Reset();
  if(Cam==REARQCCAM) //Front QC
       DlgChart1.m_ClickBox3.Reset();
  if(Cam==BIGTOOLCAM) //Front QC
      DlgChart1.m_ClickBox4.Reset();
*/
}
void CChrtCreate::SetError(int Cam,int InspCnt,int col,int row, int Error)
{
   /*if(Cam==FRONTQCCAM) //Front QC
   {
      DlgChart1.m_ClickBox1.setkind(InspCnt,col,row,Error);

   }

   if(Cam==SMALLTOOLCAM) //Front QC
   {
      DlgChart1.m_ClickBox2.setkind(InspCnt,col,row,Error);
   }


   if(Cam==REARQCCAM) //Front QC
   {
      DlgChart1.m_ClickBox3.setkind(InspCnt,col,row,Error);
   }

   if(Cam==BIGTOOLCAM) //Front QC
   {
       DlgChart1.m_ClickBox4.setkind(InspCnt,col,row,Error);
   }
*/


}
