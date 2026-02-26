// IOCardInterface.cpp: implementation of the CIOCardInterface class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "HITS.h"
#include "IOInterface.h"
//#include "Threads.h"
//#include <Dask.h>


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CIoInterface::CIoInterface()
{
	m_bWait = TRUE;
	m_nStatus = 0x0000;
	TestInput=0;
}

CIoInterface::~CIoInterface()
{
//	AfxMessageBox("CIoInterface");
}


#define IO_CARD_NUMBER	1
void CIoInterface::InitIOCard()
{



}

void CIoInterface::CloseIOCard()
{
	
}

long CIoInterface::ReadSignal()
{

	unsigned long inp =0x00;
	return inp;
}

void CIoInterface::WriteSignal(long v)
{
/*	unsigned long  val1,val2;
	unsigned long Output1=v;
	unsigned long Output2=v;
    
	val1=Output1 & 0x0000ffff;
	//val2=Output2 & 0xff00;
	val2 = Output2>>16;

    
	DO_WritePort(m_nCardNum, 0, val1);
	DO_WritePort(m_nCardNum2, 0, val2);*/
}


/////////////////////////////////////////////////////////////////////////////
// CIoInterface




BEGIN_MESSAGE_MAP(CIoInterface, CWnd)
	//{{AFX_MSG_MAP(CIoInterface)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CIoInterface message handlers



void CIoInterface::Init()
{
   InitIOCard();
	//OpenTinyPort(&theApp.hTinyPort);
}
