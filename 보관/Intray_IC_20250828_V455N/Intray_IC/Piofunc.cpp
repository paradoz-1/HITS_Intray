// Piofunc.cpp: implementation of the Piofunc class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Hits.h"
#include "MainFrm.h"
#include "HITSDoc.h"
#include "HITSView.h"
#include "Piofunc.h"
//#include "Config.h"
#include "math.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif
bool m_LotChange = false; 
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
extern CMainFrame* pFrame1;

Piofunc::Piofunc()
{
	
}

Piofunc::~Piofunc()
{

}

union IO{
	unsigned char BYTE;
	struct {
		unsigned b0:1;
		unsigned b1:1;
		unsigned b2:1;
		unsigned b3:1;
		unsigned b4:1;
		unsigned b5:1;
		unsigned b6:1;
		unsigned b7:1;
	}iob;
} In[6],Out[6],OutTemp,OutTemp2; 


#define on  1
#define off 0
void Piofunc::SignalOutput(int type)
{
	switch(type)
	{
	case _OPRE_VIS_READY_CLEAR :
		OutVal &=~(_OPRE_VIS_READY_VAL);
		OutVal &=~(_OPRE_VIS_BUSY_VAL);
		OutVal &=~(_OPRE_VIS_END_TEST_VAL);
		break;
		
	case _OFINAL_VIS_READY_CLEAR :
		OutVal &=~(_OFINAL_VIS_READY_VAL);
		OutVal &=~(_OFINAL_VIS_BUSY_VAL);
		OutVal &=~(_OFINAL_VIS_END_TEST_VAL);
		break;
		
	case _OPRE_VIS_READY :
		OutVal |=_OPRE_VIS_READY_VAL;
		OutVal |=_OPRE_VIS_BUSY_VAL;
		break;
		
	case _OFINAL_VIS_READY :
		OutVal |=_OFINAL_VIS_READY_VAL;
		OutVal |=_OFINAL_VIS_BUSY_VAL;
		break;
		
	case _OPRE_VIS_END_TEST :
		OutVal &=~(_OPRE_VIS_END_TEST_VAL);
		OutputDebugString("[PGM] SignalOutput : _OPRE_VIS_END_TEST");
		break;
		
	case _OPRE_VIS_END_TEST_CLEAR :
		OutVal |=(_OPRE_VIS_END_TEST_VAL);
		OutputDebugString("[PGM] SignalOutput : _OPRE_VIS_END_TEST_CLEAR");
		break;
		
	case _OPRE_VIS_BUSY :
		OutVal &=~(_OPRE_VIS_BUSY_VAL);
		break;
		
	case _OPRE_VIS_BUSY_CLEAR :
		OutVal |=(_OPRE_VIS_BUSY_VAL);
		break;

	case _OFINAL_VIS_END_TEST :
		OutVal &=~(_OFINAL_VIS_END_TEST_VAL);
		break;
		
	case _OFINAL_VIS_END_TEST_CLEAR :
		OutVal |=_OFINAL_VIS_END_TEST_VAL;
		break;
		
	case _OFINAL_VIS_BUSY :
		OutVal &=~(_OFINAL_VIS_BUSY_VAL);
		break;
		
	case _OFINAL_VIS_BUSY_CLEAR :
		OutVal |=_OFINAL_VIS_BUSY_VAL;
		break;
		
	case _O_LOT_END :
		OutVal &=~(_OPRE_VIS_READY_VAL);
		OutVal &=~(_OPRE_VIS_BUSY_VAL);
		OutVal &=~(_OPRE_VIS_END_TEST_VAL);
		OutVal &=~(_OFINAL_VIS_READY_VAL);
		OutVal &=~(_OFINAL_VIS_BUSY_VAL);
		OutVal &=~(_OFINAL_VIS_END_TEST_VAL);
		break;
	default:
		break;
	}

	//pFrame1->IoInface.WriteSignal(OutVal);
	if( pFrame1->IoInface.m_nIoType == IO_TYPE_ADVANTECH )
		pFrame1->IoInface.MWriteSignal(OutVal);
	else if( pFrame1->IoInface.m_nIoType == IO_TYPE_HITS )
		pFrame1->IoInface.WriteSignal(OutVal);
	else if( pFrame1->IoInface.m_nIoType == IO_TYPE_AZIN )
		pFrame1->IoInface.AZWriteSignal(OutVal);
	
}


void Piofunc::ManOutsig(BYTE val,BYTE val1,BYTE val2,BYTE val3)
{

    long temp=0;
 
	temp |= val1;
	temp <<= 8;
	temp |= val;
    OutVal=temp;

	//pFrame1->IoInface.WriteSignal(temp);
	if( pFrame1->IoInface.m_nIoType == IO_TYPE_ADVANTECH )
		pFrame1->IoInface.MWriteSignal(OutVal);
	else if( pFrame1->IoInface.m_nIoType == IO_TYPE_HITS )
		pFrame1->IoInface.WriteSignal(OutVal);
	else if( pFrame1->IoInface.m_nIoType == IO_TYPE_AZIN )
		pFrame1->IoInface.AZWriteSignal(OutVal);


}

extern CTime time_old_Lot;

void  Piofunc::IoRet(BYTE *Inb,BYTE *Inb1, BYTE *Inb2, BYTE *Inb3, BYTE *Outb,BYTE *Outb1,BYTE *Outb2,BYTE *Outb3)
{
// 	BYTE byte,byte1;			
	unsigned long Val, DevVal;

	//DevVal = Val = pFrame1->IoInface.ReadSignal();

	if( pFrame1->IoInface.m_nIoType == IO_TYPE_ADVANTECH )
		DevVal = Val = pFrame1->IoInface.MReadSignal();
	else if( pFrame1->IoInface.m_nIoType == IO_TYPE_HITS )
		DevVal = Val = pFrame1->IoInface.ReadSignal();
	else if( pFrame1->IoInface.m_nIoType == IO_TYPE_AZIN )
		DevVal = Val = pFrame1->IoInface.AZReadSignal();		
	else
		DevVal = Val = 0;


	*Inb =(BYTE)Val;

	Val >>= 8;
	*Inb1 =(BYTE)Val;
		
	if(pFrame1->AutoProc.GetFinAutoMode() && pFrame1->AutoProc.GetPreAutoMode())
	{
	
		Dev_type =pFrame1->LanInface.JobNo;
		if((Dev_type != Old_Dev_type) || (m_LotChange == true))
		{
			m_LotChange = false;
			pFrame1->FileManager.DeviceChange((int)Dev_type);
			Old_Dev_type =Dev_type;
			time_old_Lot = pFrame1->LanInface.time_Lot;
		}

		if(	pFrame1->FileManager.m_bDeviceNOt == TRUE)
		{
			pFrame1->FileManager.DeviceChangeNOT((int)Dev_type);
		}
	}

    unsigned long temp =OutVal;
 	*Outb =(BYTE)temp;
	temp >>= 8;
	*Outb1 =(BYTE)temp;
}


void Piofunc::Init()
{  
  Dev_type=0;
  Old_Dev_type=0;
  OutVal=0;
}

void Piofunc::ChangeDeviceData(char* buf)
{

}

void Piofunc::ChangeDataFile()
{

	pFrame1->FileManager.DeviceChange((int)Dev_type);
}
