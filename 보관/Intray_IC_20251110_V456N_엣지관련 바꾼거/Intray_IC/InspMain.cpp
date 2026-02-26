// Insp1.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "InspMain.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CInsp1

CInspMain::CInspMain()
{
	bDryRun=FALSE;
}

CInspMain::~CInspMain()
{
//	AfxMessageBox("CInspMain");
}


BEGIN_MESSAGE_MAP(CInspMain, CWnd)
	//{{AFX_MSG_MAP(CInspMain)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CInsp1 message handlers

void CInspMain::Init()
{
   OperationMode=4;
   CheckType=0;
}


void CInspMain::ImgCopy(BYTE *dstImg, BYTE *srcImg)
{
	for(register int j=0;j<IMAGE_Y_SIZE1; j++)  
   		memcpy(dstImg+j*IMAGE_X_SIZE1,srcImg+j*IMAGE_X_SIZE1,IMAGE_X_SIZE1);

}

void CInspMain::ImgMemset(BYTE *Img)
{
	
	for(register int j=0;j<IMAGE_Y_SIZE1; j++)  
   		memset(Img+j*IMAGE_X_SIZE1,0,IMAGE_X_SIZE1);

}

void CInspMain::ImgMemset(bool  *bFlag)
{
	
	for(register int j=0;j<IMAGE_Y_SIZE1; j++)  
   		memset(bFlag+j*IMAGE_X_SIZE1,0,IMAGE_X_SIZE1);

}

void CInspMain::ImgOverFlow(int* x1, int* y1, int* x2, int* y2, int ImgSizeX, int ImgSizeY)
{
  if(*x1<=2) *x1=2;
  if(*y1<=2) *y1=2;

  if(*x2>=ImgSizeX-2)  *x2 =ImgSizeX-2;
  if(*y2>=ImgSizeY-2)  *y2 =ImgSizeY-2;


}

