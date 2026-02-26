// Insp3.cpp : implementation file

//



#include "stdafx.h"

#include "HITS.h"

#include "Insp3.h"



#ifdef _DEBUG

#define new DEBUG_NEW

#undef THIS_FILE

static char THIS_FILE[] = __FILE__;

#endif



/////////////////////////////////////////////////////////////////////////////

// CInsp3



CInsp3::CInsp3()

{

    
}



CInsp3::~CInsp3()
{

}





BEGIN_MESSAGE_MAP(CInsp3, CInspMain)

	//{{AFX_MSG_MAP(CInsp3)

		// NOTE - the ClassWizard will add and remove mapping macros here.

	//}}AFX_MSG_MAP

END_MESSAGE_MAP()





/////////////////////////////////////////////////////////////////////////////

// CInsp3 message handlers

void CInsp3::Init()

{

 

}



void CInsp3::InspProcVis()

{



}
int CInsp3::GetOperationMode()
{
  return OperationMode;
}

void CInsp3::SetOperationMode(int mode)
{
  OperationMode=mode;
}



void CInsp3::SetFlagInitial()
{
}



void CInsp3::AutoRunProc()
{
	//int shutnum;

}



void CInsp3::SignalClear()
{
//  GrabNo=0; 
 // InspShutNo=0;
}

void CInsp3::TimeDelayOk()
{
}



void CInsp3::SetCheckType(int Type)
{
  CheckType =Type;
}



int CInsp3::GetCheckType()
{
 return CheckType;
}


void CInsp3::SetError(int InspNo,int CamNo,int ProNo)
{
   

}



void CInsp3::SetMask(int Type,bool bIsTeach)
{
   //int dx,dy;
  
}









































