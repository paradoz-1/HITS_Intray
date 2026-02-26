// EzInterface.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "EzInterface.h"
#include "conio.h"
#include "ezdll.h"
#include "ezcard.h"
#include "pci_io.h"

#include "AXL.h"
#include "AXD.h"
#include "AXM.h"
#include "AXHS.h"

#pragma comment(lib, "AXL.lib")


#include "driver.h"
#include "os.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEzInterface
//#define SOLIOS_M
CEzInterface::CEzInterface()
{
	m_bWait = TRUE;
	m_nStatus = 0x0000;
	TestInput=0;
	LightVal = 0; 
	
	m_nIoType = IO_TYPE_NONE;
}

CEzInterface::~CEzInterface()
{
//	AfxMessageBox("CEzInterface");
}


BEGIN_MESSAGE_MAP(CEzInterface, CWnd)
	//{{AFX_MSG_MAP(CEzInterface)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CEzInterface message handlers
LONG DriverHandle = (LONG)NULL; 
static PT_ReadPortWord ptReadPortWord; 
static PT_WritePortWord ptWritePortWord;


BOOL CEzInterface::InitIOCard()
{
	DWORD	*Base;			// 반드시 포인터형 변수 선언
	EZ_Init();				// 초기화
	
	m_nCardNum = EZ_GetMaxCards();
	
	if(m_nCardNum <= 0 || m_nCardNum > 10)
		return FALSE;

	Base = (DWORD *)EZ_GetBase(0);    // 0번 카드선택
	EZ_IoModeSet(0,Base);		// 입력 출력 포트 세팅

	return TRUE;
}

void CEzInterface::CloseIOCard()
{
	if(m_nCardNum <= 0 || m_nCardNum > 10)
		return;

	WriteSignal(0);
	EZ_End();

}


long CEzInterface::ReadSignal()
{
    unsigned long input = 0x00;

	if( m_nIoType == IO_TYPE_NONE )
	{
		input = TestInput;
		return input;
	}

	if(m_nCardNum <= 0 || m_nCardNum > 10)
		return 0;


	unsigned long xinput = 0x00;

	if( m_nIoType == IO_TYPE_HITS )
	{
		input  = EZ_ReadWord(0, 8);	// 입력 포트로 부터 16bit 읽음
		xinput =~input;
		return xinput;
	}
	else
	{
		USHORT      gwValue; 
		PT_DioReadPortByte  ptDioReadPortByte;
		ptDioReadPortByte.port = 0;
		ptDioReadPortByte.value = (USHORT far *)&gwValue;
		DRV_DioReadPortByte(DriverHandle,(LPT_DioReadPortByte)&ptDioReadPortByte);
		input =(long)gwValue;
		return input;
	}

}


void CEzInterface::WriteSignal(long v)
{
	if( m_nIoType == IO_TYPE_NONE )
	{
		return;		
	}

	if(m_nCardNum <= 0 || m_nCardNum > 10)
		return;	
	
	if( m_nIoType == IO_TYPE_HITS )
		EZ_WriteWord(0,0,(short)v);	// 출력 포트로 16bit 씀
	else
	{
		static      PT_DioWritePortByte ptDioWritePortByte; // DioWritePortByte table
		
		USHORT chValue = (USHORT)v;
		ptDioWritePortByte.port  = 0;
		ptDioWritePortByte.mask  = 0xFF;
		ptDioWritePortByte.state = chValue;
		
		DRV_DioWritePortByte(DriverHandle,(LPT_DioWritePortByte)&ptDioWritePortByte);

	}
}

void CEzInterface::Init()
{
	/*
	//테스트 루틴 , 추후 지울것...
	if( TRUE == MInitIOCard() )
		m_nIoType = IO_TYPE_ADVANTECH;
	else
		m_nIoType = IO_TYPE_NONE;
	//////////
	*/

	//if( TRUE == InitIOCard() )
	//{
	//	m_nIoType = IO_TYPE_HITS;
	//	pFrame1->WriteLog("IO : HITS ... Initial OK");
	//}
	//else
	//{
	//	if( TRUE == MInitIOCard() )
	//	{
	//		m_nIoType = IO_TYPE_ADVANTECH;
	//		pFrame1->WriteLog("IO : ADVANTECH ... Initial OK");
	//	}
	//	else
	//	{
	//		m_nIoType = IO_TYPE_NONE;
	//		pFrame1->WriteLog("IO : Initial Fail");
	//	}
	//}
	if(AZInitIOCard())
		m_nIoType = IO_TYPE_AZIN;

	if( m_nIoType == IO_TYPE_NONE )
		m_nCardNum = 0;
	
}

void CEzInterface::LightOnOff(int Ch, bool OnOff)
{
	
	if(pFrame1->bABoard)
	{
		if(pFrame1->Board.bNoBoard)    return;
	}
	else
	{
		if(pFrame1->MBoard.bNoBoard)    return;	
	}


	static PT_DioWritePortByte ptDioWritePortByte; // DioWritePortByte table
	
	
	ptDioWritePortByte.port  = 1;
	ptDioWritePortByte.mask  = 0xFF;
	
	
	if(Ch==0) //Mark
	{
		
		if(OnOff)
		{
			
			LightVal|=_OFIN_VIS_LIGHT_VAL;
			ptDioWritePortByte.state = LightVal;
			DRV_DioWritePortByte(DriverHandle,
				(LPT_DioWritePortByte)&ptDioWritePortByte);
		}
		
		else
		{
			LightVal&=~(_OFIN_VIS_LIGHT_VAL);
			ptDioWritePortByte.state =LightVal;// _OFIN_VIS_LIGHT_VAL;
			DRV_DioWritePortByte(DriverHandle,
				(LPT_DioWritePortByte)&ptDioWritePortByte);
		}
		
	}
	
	else if(Ch==1) //Pre
	{
		
		if(OnOff)
		{
			
			LightVal|=_OPRE_VIS_LIGHT_VAL;
			ptDioWritePortByte.state = LightVal;
			DRV_DioWritePortByte(DriverHandle,
				(LPT_DioWritePortByte)&ptDioWritePortByte);
		}
		
		else
		{
			LightVal&=~(_OPRE_VIS_LIGHT_VAL);
			ptDioWritePortByte.state =LightVal;// _OFIN_VIS_LIGHT_VAL;
			DRV_DioWritePortByte(DriverHandle,
				(LPT_DioWritePortByte)&ptDioWritePortByte);
		}
		
		
	}

}

// Not Real Light Controller On/Off, Only I/O On/Off 'cuz Use Strobe Type
void CEzInterface::HitIOLightOnOff(int Ch, bool OnOff)
{

	if(pFrame1->bABoard)
	{
		if(pFrame1->Board.bNoBoard)    return;
	}
	else
	{
		if(pFrame1->MBoard.bNoBoard)    return;	
	}

	if(Ch==0) //Mark
	{
		if((pFrame1->MBoard.Insp1.GetOperationMode()==LIVEMODE)	|| 
			((
			(pFrame1->MBoard.Insp1.GetOperationMode()==TEACHMODE) || 
			(pFrame1->MBoard.Insp1.GetOperationMode()==TESTMODE) || 
			(pFrame1->MBoard.Insp1.GetOperationMode()==CONTINUTESTMODE)
			) && (pFrame1->AutoTeachDlg.m_bFinEdge == TRUE || pFrame1->AutoTeachDlg.m_bFinCrack == TRUE)))
		{

			if(OnOff)
			{
				if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
				{
					pFrame1->pio.OutVal |= _OFIN_VIS_HIT_LIGHT_VAL;
					pFrame1->pio.OutVal &= ~(_OFIN_EDGE_VIS_HIT_LIGHT_VAL);
				}
				else
				{
					pFrame1->pio.OutVal |= _OFIN_EDGE_VIS_HIT_LIGHT_VAL;
					pFrame1->pio.OutVal &= ~(_OFIN_VIS_HIT_LIGHT_VAL);
				}
				WriteSignal(pFrame1->pio.OutVal);
			}
			else
			{
				if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
				{
					pFrame1->pio.OutVal &= ~(_OFIN_VIS_HIT_LIGHT_VAL);
					pFrame1->pio.OutVal &= ~(_OFIN_EDGE_VIS_HIT_LIGHT_VAL);
				}
				else
				{
					pFrame1->pio.OutVal &= ~(_OFIN_EDGE_VIS_HIT_LIGHT_VAL);
					pFrame1->pio.OutVal &= ~(_OFIN_VIS_HIT_LIGHT_VAL);
				}
				WriteSignal(pFrame1->pio.OutVal);
			}

		}

		else
		{
			if(OnOff)
			{
				if(pFrame1->m_nFinGrabType == Grab_Default)
				{
					pFrame1->pio.OutVal |= _OFIN_VIS_HIT_LIGHT_VAL;
					pFrame1->pio.OutVal &= ~(_OFIN_EDGE_VIS_HIT_LIGHT_VAL);
				}
				else
				{
					pFrame1->pio.OutVal |= _OFIN_EDGE_VIS_HIT_LIGHT_VAL;
					pFrame1->pio.OutVal &= ~(_OFIN_VIS_HIT_LIGHT_VAL);
				}
				WriteSignal(pFrame1->pio.OutVal);
			}
			else
			{
				if(pFrame1->m_nFinGrabType == Grab_Default)
				{
					pFrame1->pio.OutVal &= ~(_OFIN_VIS_HIT_LIGHT_VAL);
					pFrame1->pio.OutVal &= ~(_OFIN_EDGE_VIS_HIT_LIGHT_VAL);
				}
				else
				{
					pFrame1->pio.OutVal &= ~(_OFIN_EDGE_VIS_HIT_LIGHT_VAL);
					pFrame1->pio.OutVal &= ~(_OFIN_VIS_HIT_LIGHT_VAL);
				}
				WriteSignal(pFrame1->pio.OutVal);
			}
		}
	}
	else if(Ch==1) //Pre
	{
		if((pFrame1->MBoard.Insp2.GetOperationMode()==LIVEMODE) || 
			(
			((pFrame1->MBoard.Insp2.GetOperationMode()==TEACHMODE) || 
			(pFrame1->MBoard.Insp2.GetOperationMode()==TESTMODE) || 
			(pFrame1->MBoard.Insp2.GetOperationMode()==CONTINUTESTMODE))
			&& (pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
			) )
		{
			if(OnOff)
			{
				if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
				{
					pFrame1->pio.OutVal|= _OPRE_VIS_HIT_LIGHT_VAL;
					pFrame1->pio.OutVal &= ~(_OEDGE_VIS_HIT_LIGHT_VAL);
				}
				else
				{
					pFrame1->pio.OutVal|= _OEDGE_VIS_HIT_LIGHT_VAL;
					pFrame1->pio.OutVal &= ~(_OPRE_VIS_HIT_LIGHT_VAL);
				}
				WriteSignal(pFrame1->pio.OutVal);	
			}
			else
			{
				if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
				{
					pFrame1->pio.OutVal &= ~(_OPRE_VIS_HIT_LIGHT_VAL);
					pFrame1->pio.OutVal &= ~(_OEDGE_VIS_HIT_LIGHT_VAL);
				}
				else
				{
					pFrame1->pio.OutVal &= ~(_OEDGE_VIS_HIT_LIGHT_VAL);
					pFrame1->pio.OutVal &= ~(_OPRE_VIS_HIT_LIGHT_VAL);
				}
				WriteSignal(pFrame1->pio.OutVal);
			}
		}
		else
		{
			if(OnOff)
			{
				if(pFrame1->m_bPreEdgeGrab == FALSE)
				{
					pFrame1->pio.OutVal|= _OPRE_VIS_HIT_LIGHT_VAL;
					pFrame1->pio.OutVal &= ~(_OEDGE_VIS_HIT_LIGHT_VAL);
				}
				else
				{
					pFrame1->pio.OutVal|= _OEDGE_VIS_HIT_LIGHT_VAL;
					pFrame1->pio.OutVal &= ~(_OPRE_VIS_HIT_LIGHT_VAL);
				}
				WriteSignal(pFrame1->pio.OutVal);
			}
			else
			{
				if(pFrame1->m_bPreEdgeGrab == FALSE)
				{
					pFrame1->pio.OutVal &= ~(_OPRE_VIS_HIT_LIGHT_VAL);
					pFrame1->pio.OutVal &= ~(_OEDGE_VIS_HIT_LIGHT_VAL);
				}
				else
				{
					pFrame1->pio.OutVal &= ~(_OEDGE_VIS_HIT_LIGHT_VAL);
					pFrame1->pio.OutVal &= ~(_OPRE_VIS_HIT_LIGHT_VAL);
				}
				WriteSignal(pFrame1->pio.OutVal);
			}

		}
	}
}

void CEzInterface::AZIOLightOnOff(int Ch, bool OnOff)
{

	if(pFrame1->bABoard)
	{
		if(pFrame1->Board.bNoBoard)    return;
	}
	else
	{
		if(pFrame1->MBoard.bNoBoard)    return;	
	}

	if(Ch==0) //Mark
	{
		if((pFrame1->MBoard.Insp1.GetOperationMode()==LIVEMODE)	|| 
			((
			(pFrame1->MBoard.Insp1.GetOperationMode()==TEACHMODE) || 
			(pFrame1->MBoard.Insp1.GetOperationMode()==TESTMODE) || 
			(pFrame1->MBoard.Insp1.GetOperationMode()==CONTINUTESTMODE)
			) && (pFrame1->AutoTeachDlg.m_bFinEdge == TRUE || pFrame1->AutoTeachDlg.m_bFinCrack == TRUE)))
		{

			if(OnOff)
			{
				if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
				{
					pFrame1->pio.OutVal |= _OFIN_VIS_HIT_LIGHT_VAL;
					pFrame1->pio.OutVal &= ~(_OFIN_EDGE_VIS_HIT_LIGHT_VAL);
				}
				else
				{
					pFrame1->pio.OutVal |= _OFIN_EDGE_VIS_HIT_LIGHT_VAL;
					pFrame1->pio.OutVal &= ~(_OFIN_VIS_HIT_LIGHT_VAL);
				}
				AZWriteSignal(pFrame1->pio.OutVal);
			}
			else
			{
				if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
				{
					pFrame1->pio.OutVal &= ~(_OFIN_VIS_HIT_LIGHT_VAL);
					pFrame1->pio.OutVal &= ~(_OFIN_EDGE_VIS_HIT_LIGHT_VAL);
				}
				else
				{
					pFrame1->pio.OutVal &= ~(_OFIN_EDGE_VIS_HIT_LIGHT_VAL);
					pFrame1->pio.OutVal &= ~(_OFIN_VIS_HIT_LIGHT_VAL);
				}
				AZWriteSignal(pFrame1->pio.OutVal);
			}

		}

		else
		{
			if(OnOff)
			{
				if(pFrame1->m_nFinGrabType == Grab_Default)
				{
					pFrame1->pio.OutVal |= _OFIN_VIS_HIT_LIGHT_VAL;
					pFrame1->pio.OutVal &= ~(_OFIN_EDGE_VIS_HIT_LIGHT_VAL);
				}
				else
				{
					pFrame1->pio.OutVal |= _OFIN_EDGE_VIS_HIT_LIGHT_VAL;
					pFrame1->pio.OutVal &= ~(_OFIN_VIS_HIT_LIGHT_VAL);
				}
				AZWriteSignal(pFrame1->pio.OutVal);
			}
			else
			{
				if(pFrame1->m_nFinGrabType == Grab_Default)
				{
					pFrame1->pio.OutVal &= ~(_OFIN_VIS_HIT_LIGHT_VAL);
					pFrame1->pio.OutVal &= ~(_OFIN_EDGE_VIS_HIT_LIGHT_VAL);
				}
				else
				{
					pFrame1->pio.OutVal &= ~(_OFIN_EDGE_VIS_HIT_LIGHT_VAL);
					pFrame1->pio.OutVal &= ~(_OFIN_VIS_HIT_LIGHT_VAL);
				}
				AZWriteSignal(pFrame1->pio.OutVal);
			}
		}
	}
	else if(Ch==1) //Pre
	{
		if((pFrame1->MBoard.Insp2.GetOperationMode()==LIVEMODE) || 
			(
			((pFrame1->MBoard.Insp2.GetOperationMode()==TEACHMODE) || 
			(pFrame1->MBoard.Insp2.GetOperationMode()==TESTMODE) || 
			(pFrame1->MBoard.Insp2.GetOperationMode()==CONTINUTESTMODE))
			&& (pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
			) )
		{
			if(OnOff)
			{
				if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
				{
					pFrame1->pio.OutVal|= _OPRE_VIS_HIT_LIGHT_VAL;
					pFrame1->pio.OutVal &= ~(_OEDGE_VIS_HIT_LIGHT_VAL);
				}
				else
				{
					pFrame1->pio.OutVal|= _OEDGE_VIS_HIT_LIGHT_VAL;
					pFrame1->pio.OutVal &= ~(_OPRE_VIS_HIT_LIGHT_VAL);
				}
				AZWriteSignal(pFrame1->pio.OutVal);	
			}
			else
			{
				if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
				{
					pFrame1->pio.OutVal &= ~(_OPRE_VIS_HIT_LIGHT_VAL);
					pFrame1->pio.OutVal &= ~(_OEDGE_VIS_HIT_LIGHT_VAL);
				}
				else
				{
					pFrame1->pio.OutVal &= ~(_OEDGE_VIS_HIT_LIGHT_VAL);
					pFrame1->pio.OutVal &= ~(_OPRE_VIS_HIT_LIGHT_VAL);
				}
				AZWriteSignal(pFrame1->pio.OutVal);
			}
		}
		else
		{
			if(OnOff)
			{
				if(pFrame1->m_bPreEdgeGrab == FALSE)
				{
					pFrame1->pio.OutVal|= _OPRE_VIS_HIT_LIGHT_VAL;
					pFrame1->pio.OutVal &= ~(_OEDGE_VIS_HIT_LIGHT_VAL);
				}
				else
				{
					pFrame1->pio.OutVal|= _OEDGE_VIS_HIT_LIGHT_VAL;
					pFrame1->pio.OutVal &= ~(_OPRE_VIS_HIT_LIGHT_VAL);
				}
				AZWriteSignal(pFrame1->pio.OutVal);
			}
			else
			{
				if(pFrame1->m_bPreEdgeGrab == FALSE)
				{
					pFrame1->pio.OutVal &= ~(_OPRE_VIS_HIT_LIGHT_VAL);
					pFrame1->pio.OutVal &= ~(_OEDGE_VIS_HIT_LIGHT_VAL);
				}
				else
				{
					pFrame1->pio.OutVal &= ~(_OEDGE_VIS_HIT_LIGHT_VAL);
					pFrame1->pio.OutVal &= ~(_OPRE_VIS_HIT_LIGHT_VAL);
				}
				AZWriteSignal(pFrame1->pio.OutVal);
			}

		}
	}
}

void CEzInterface::MCloseIOCard()
{
	if(pFrame1->MBoard.bNoBoard)    return;
	DRV_DeviceClose((LONG far *)&DriverHandle);
}

void CEzInterface::MInit()
{
   InitIOCard();
}

BOOL CEzInterface::MInitIOCard()
{
	
	LRESULT nResult = DRV_DeviceOpen(0,(LONG far *)&DriverHandle);
	
	if( nResult == 2 )	//일단 2
		return FALSE;
	
	static      PT_DioWritePortByte ptDioWritePortByte; // DioWritePortByte table
	USHORT chValue = 0;
	ptDioWritePortByte.port  = 0;
	ptDioWritePortByte.mask  = 0xFF;
	ptDioWritePortByte.state = chValue;
	
	DRV_DioWritePortByte(DriverHandle,
		(LPT_DioWritePortByte)&ptDioWritePortByte);
	
	ptDioWritePortByte.port  = 1;
	ptDioWritePortByte.mask  = 0xFF;
	ptDioWritePortByte.state = chValue;
	
	DRV_DioWritePortByte(DriverHandle,
		(LPT_DioWritePortByte)&ptDioWritePortByte);
	
	return TRUE;
}

long CEzInterface::MReadSignal()
{
	
	unsigned long input  =0x00;
	//unsigned long xinput =0x00;
	
    if(pFrame1->MBoard.bNoBoard)    //No Board 인 경우 
	{
		input =TestInput;
		
		return input;
	}
	
	
	USHORT      gwValue; 
	PT_DioReadPortByte  ptDioReadPortByte;
    ptDioReadPortByte.port = 0;
    ptDioReadPortByte.value = (USHORT far *)&gwValue;
    DRV_DioReadPortByte(DriverHandle,(LPT_DioReadPortByte)&ptDioReadPortByte);
    input =(long)gwValue;
	return input;
}

void CEzInterface::MWriteSignal(long v)
{
	if(pFrame1->MBoard.bNoBoard)    
		return;

	static      PT_DioWritePortByte ptDioWritePortByte; // DioWritePortByte table
	
	USHORT chValue = (USHORT)v;
	ptDioWritePortByte.port  = 0;
	ptDioWritePortByte.mask  = 0xFF;
	ptDioWritePortByte.state = chValue;
	
	DRV_DioWritePortByte(DriverHandle,
		(LPT_DioWritePortByte)&ptDioWritePortByte);
}

BOOL CEzInterface::AZInitIOCard()
{
	DWORD dwTemp = AxlOpenNoReset(7);

	if(dwTemp != AXT_RT_SUCCESS)
	{
		AfxMessageBox("AxlOpen Fail...");
		return FALSE;
	}

	//	m_hCard = 0;
//	AfxMessageBox("AxlOpen Success!!");
	pFrame1->WriteLog("AxlOpen Success!!");
	m_hCard = 0;

	return TRUE;
}

void CEzInterface::AZCloseIOCard()
{
	if(pFrame1->MBoard.bNoBoard)    return;

	DRV_DeviceClose((LONG far *)&DriverHandle);
}

long CEzInterface::AZReadSignal()
{
	DWORD dwReaded;
	AxdiReadInportDword(m_hCard, 0, &dwReaded);

	return dwReaded;
}

long CEzInterface::AZWriteSignal(long v)
{
	return AxdoWriteOutportDword(m_hCard, 0, v);
}
