// Insp4.cpp : implementation file
//

#include "stdafx.h"
#include "HITS.h"
#include "Insp4.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CInsp3

CInsp4::CInsp4()
{
}

CInsp4::~CInsp4()
{
//	delete[] bFlag;
}


BEGIN_MESSAGE_MAP(CInsp4, CInspMain)
	//{{AFX_MSG_MAP(CInsp4)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CInsp4 message handlers
void CInsp4::Init()
{
 
}

void CInsp4::InspProcVis()
{

    int MissCnt=0; int ExtraCnt=0;
	pImgScrnView4->NoNeedDisplay=true;
	pImgScrnView4->GraphicReset();
	pImgScrnView4->Invalidate(false);
	if(GetOperationMode()==LIVEMODE)
	{
        pFrame1->TeachProc.Cam3FlagInitial();
	
		pImgScrnView4->ImageUpdate();
		if(pFrame1->bABoard)
		{
			pFrame1->Board.InternalImageRead(3);	
		}
		else
		{
			pFrame1->MBoard.InternalImageRead(3);
		}
        
	}
	
	else if(GetOperationMode()==TESTMODE || GetOperationMode()==CONTINUTESTMODE)
	{
		pFrame1->TeachProc.Cam3FlagInitial();
		pImgScrnView4->NoNeedDisplay=false;
        pImgScrnView4->ImageUpdate();

	    SetOperationMode(-1);

	
		SetFlagInitial();

	}
    
	
	else if(GetOperationMode()==TEACHMODE)
	{
		SetOperationMode(-1);
		//pImgScrnView4->ToolResultDisplay=true;
		
	}

	
}

int CInsp4::GetOperationMode()
{
  return OperationMode;
}

void CInsp4::SetOperationMode(int mode)
{
  OperationMode=mode;
}


void CInsp4::SetFlagInitial()
{

}


void CInsp4::AutoRunProc()
{
   

}
void CInsp4::SignalClear()
{
//    InspShutNo=0;
//   GrabNo=0; 
}


void CInsp4::TimeDelayOk()
{
}

int CInsp4::GetCheckType()
{
 return CheckType;

}

