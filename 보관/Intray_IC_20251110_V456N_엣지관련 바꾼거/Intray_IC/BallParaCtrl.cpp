// BallParaCtrl1.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "BallParaCtrl.h"
#include "Gendif.h"
#include "HITSDoc.h"
#include "HITSView.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CBallParaCtrl

CBallParaCtrl::CBallParaCtrl()
{
	DrawType=0;
    BallColCnt=1;
    BallRowCnt=1;
    UnitColCnt=1;
    UnitRowCnt=1;
    ShutCnt=1;
	CamNo=0;
	InspNo=0;
	ToolArrayMap=false;
}


CBallParaCtrl::~CBallParaCtrl()
{
//	AfxMessageBox("CBallParaCtrl");
}


BEGIN_MESSAGE_MAP(CBallParaCtrl, CWnd)
	//{{AFX_MSG_MAP(CBallParaCtrl)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CBallParaCtrl message handlers
BOOL CBallParaCtrl::Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext) 
{
	// TODO: Add your specialized code here and/or call the base class
	static CString className = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW);
	return  CWnd::CreateEx(WS_EX_CLIENTEDGE | WS_EX_STATICEDGE, 
		className, NULL, dwStyle, 
		rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top,
		pParentWnd->GetSafeHwnd(), (HMENU) nID);

}

void CBallParaCtrl::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	InvalidateCtrl(&dc);
	// Do not call CWnd::OnPaint() for painting messages
}
#define BWID 5
#define BHEI 5
#define BGAP 1
#define BSRTP 5


#define UGAP 1
#define USRTP 1
#define SHUTGAP 2
int testcnt=0;
void CBallParaCtrl::InvalidateCtrl(CDC* pDC)
{

  CRect TotBallRect,Ballr;
  CBrush BSelbrush,BNotSelbrush;
  CBrush *oldBSelbrush=NULL;
  CBrush *oldBNotSelbrush=NULL;
  CBrush UnitSelbru,UnitNotSelbru;
  CBrush *oldUnitSelbru=NULL,*oldUnitNotSelbru=NULL;
  int UWID=10;
  int UHEI=10;

  int i=0,j=0,k=0;
  int gap=0;
  CRect r;
  GetClientRect(&r);

  

  DataOverfloaCheck();
  //CRect rd=CRect(2,2,2,2);
  TotBallRect=CRect(BSRTP,BSRTP,BSRTP+BWID*BallRowCnt,
	                BSRTP+BHEI*BallColCnt);
  pDC->FillSolidRect(&r,RGB(128,128,128));

 
  
  int Width=0;
  int usrtpy2=r.bottom-12;//밑에 부분...그림.  
  switch(DrawType)
  {
   case 0:
   
   break;
      
        
   case 1:
	 UWID = (r.Width()/(UnitColCnt*ShutCnt))-UGAP;
	 UHEI = (r.Height()/UnitRowCnt)-UGAP; 
	 if(UWID*UnitColCnt+(UGAP*UnitColCnt)>r.Width()-2)
	    UWID-=2;

	 BSelbrush.CreateSolidBrush(RGB(37,84,34));
     oldBSelbrush=pDC->SelectObject(&BSelbrush);  
     for(int i=0; i<UnitRowCnt; i++)
	 {
		 for(j=0; j<UnitColCnt; j++){
			UnitRect[0][i][j].left=USRTP+UWID*j+(UGAP*j);
			UnitRect[0][i][j].top=USRTP+UHEI*i+(UGAP*i);
			UnitRect[0][i][j].right=UnitRect[0][i][j].left+UWID;
			UnitRect[0][i][j].bottom=UnitRect[0][i][j].top+UHEI;
		    pDC->Rectangle(UnitRect[0][i][j]);
		 }
	 }
	 pDC->SelectObject(oldBSelbrush);  
   break;

   case 2:
	  UWID = (r.Width()/(UnitColCnt*ShutCnt))-UGAP;
	  UHEI = (r.Height()/UnitRowCnt)-UGAP; 
	  if(UWID*(UnitColCnt*ShutCnt)+(UGAP*UnitColCnt)*ShutCnt+ShutCnt*SHUTGAP>r.Width())
	     UWID-=2;
	  UnitSelbru.CreateSolidBrush(RGB(37,84,34));
	  //UnitNotSelbru.CreateSolidBrush(RGB(219,219,219));
     //
 	 for(k=0; k<ShutCnt; k++)
	 {
	     gap=k*Width+SHUTGAP*k;
	   	 for(int i=0; i<UnitRowCnt; i++)
		 {
		   for(j=0; j<UnitColCnt; j++)
		   {	 //if(k !=0)  gap=0;
			 oldUnitNotSelbru=pDC->SelectObject(&UnitSelbru); 
			 /*UnitRect[k][i][j].left=USRTP+UWID*i+(UGAP*i)+gap;
			 UnitRect[k][i][j].top=usrtpy2-UHEI*j-(UGAP*j);
			 UnitRect[k][i][j].right=UnitRect[k][i][j].left+UWID;
			 UnitRect[k][i][j].bottom=UnitRect[k][i][j].top+UHEI;*/

			 UnitRect[k][i][j].left=USRTP+UWID*j+(UGAP*j)+gap;
			 UnitRect[k][i][j].top=USRTP+UHEI*i+(UGAP*i);
			 UnitRect[k][i][j].right=UnitRect[k][i][j].left+UWID;
			 UnitRect[k][i][j].bottom=UnitRect[k][i][j].top+UHEI;
	         pDC->Rectangle(UnitRect[k][i][j]);
		 }
	   }
	   if(k==0)
	      Width=UnitRect[0][0][UnitColCnt-1].right;
	 }

	 pDC->SelectObject(oldUnitSelbru);  
	 //pDC->SelectObject(oldUnitNotSelbru);  
	 
   break;

   default:
   break;
  }

}


void CBallParaCtrl::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default

	CWnd::OnLButtonDown(nFlags, point);
}

void CBallParaCtrl::DataOverfloaCheck()
{
   if(BallRowCnt<=0) BallRowCnt=1;
   if(BallRowCnt>BALL_NO) BallRowCnt=BALL_NO;
   if(BallColCnt<=0) BallColCnt=1;
   if(BallColCnt>BALL_NO) BallColCnt=BALL_NO;

   if(UnitRowCnt<=0) UnitRowCnt=1;
   if(UnitRowCnt>BALL_NO) UnitRowCnt=BALL_NO;
   if(UnitColCnt<=0) UnitColCnt=1;
   if(UnitColCnt>BALL_NO) UnitColCnt=BALL_NO;
   if(ShutCnt<=0) ShutCnt =1;
   if(ShutCnt>=MAXSHUTNUM) ShutCnt =MAXSHUTNUM;

}
