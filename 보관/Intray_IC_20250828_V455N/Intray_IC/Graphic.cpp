// Graphic.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "Graphic.h"
#include "Gendif.h"
#include "Commondef.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CGraphic

CGraphic::CGraphic()
{
}

CGraphic::~CGraphic()
{
//	AfxMessageBox("CGraphic");
}


BEGIN_MESSAGE_MAP(CGraphic, CWnd)
	//{{AFX_MSG_MAP(CGraphic)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CGraphic message handlers

void CGraphic::Init()
{

	for(int i=0; i<BALL_NO; i++)
	{
		for(int j=0; j<BALL_NO; j++)
		{
			bBallExist[i][j]=false;
		    BallR[i][j]=CRect(0,0,0,0);
		}
	}
	BallCol=0;
	BallRow=0;
}

void CGraphic::Draw(CDC *pDC, int hs, int vs, float scale)
{
     int StartX =100;
	 int StartY =100;
    
     
 	 for(int i=0; i<BallCol; i++)
       for(int j=0; j<BallRow; j++)
		 pDC->Rectangle(BallR[i][j]);
	   

}

void CGraphic::SetColandRowNumber(int Col, int Row)
{
  
}

void CGraphic::FindPtInRect(CPoint p)
{

}
