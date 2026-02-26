// IoPStatus.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "IoPStatus.h"
#include "ResultValue.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CIoPStatus



extern bool bTrayStart;
extern "C"
{
	//#include "Tpinface.h"
}

CIoPStatus::CIoPStatus()
{
	//Trigger
    bV1EdgeStatus  =false;
	bV2EdgeStatus  =false;
	bV3EdgeStatus  =false;

	bV1ResetStatus =false;
	bV2ResetStatus =false;


	bV1EndResetStatus=false;
	bV2EndResetStatus=false;



	bV2SelectiveStatus = false;
	
	bIoReadStatus =false;   
	bV2232EdgeStatus =false;
	
	bFinalDataWrieOk =false;
	bPreDataWrieOk=false;


	// Jun's Lot End 신호

	bLotEndStatus = false;

}

CIoPStatus::~CIoPStatus()
{
//	AfxMessageBox("CIoPStatus");
}


BEGIN_MESSAGE_MAP(CIoPStatus, CWnd)
	//{{AFX_MSG_MAP(CIoPStatus)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
/////////////////////////////////////////////////////////////////////////////
// CIoPStatus message handlers

void CIoPStatus::GetChkIoInpStatus()
{
	long temp = 0;
    
	///////////////
	// Auto Mode //bool
	///////////////
	if( pFrame1->AutoProc.GetFinAutoMode() || pFrame1->AutoProc.GetPreAutoMode() )
	{
		if( !bIoReadStatus )
		{
			bIoReadStatus = true;	
			if(pFrame1->bABoard)
			{
				temp = pFrame1->IoInface.ReadSignal();			
			}
			else 
			{
//#ifndef SOLIOS_M
//			temp = pFrame1->IoInface.MReadSignal();			
//#else
//			temp = pFrame1->IoInface.ReadSignal();			
//#endif

// 				if( pFrame1->IoInface.m_nIoType == IO_TYPE_ADVANTECH )
// 					temp = pFrame1->IoInface.MReadSignal();
// 				else
// 					temp = pFrame1->IoInface.ReadSignal();		

				temp = pFrame1->IoInface.AZReadSignal();
			}
			
            if ( temp < 0 )
				temp = 0; // 쓰레기 값 들어가서 P/G 켤 때 마다 Grab 진행됨 :: 250708 KMS

			if( (temp & _IFINAL_TEST_START) )    // Outlet Start 
			{
				if( !bV1EdgeStatus )
				{
					
					
					//ErrMessage("IN : TEST START",1); //MO
					bV1EdgeStatus = true;
					pFrame1->pio.SignalOutput(_OFINAL_VIS_BUSY);
					//ErrMessage("OUT : BUSY", 1); //MO
					pFrame1->pio.SignalOutput(_OFINAL_VIS_END_TEST);
					//ErrMessage("OUT : END_TEST", 1); //MO
					if(pFrame1->bABoard)
					{
						pFrame1->Board.InternalImageRead(0);
					}
					else
					{
						pFrame1->MBoard.InternalImageRead(0);
					}
					
				}
			}
			else
				bV1EdgeStatus = false;

			
			if( (temp & _IPRE_TEST_START) )    //Inlet Start 
			{
				if( !bV2EdgeStatus )
				{
					bV2EdgeStatus =true;
					//ErrMessage("IN : TEST START", 0); //MO
					pFrame1->pio.SignalOutput(_OPRE_VIS_BUSY);		// BUSY Off
					//ErrMessage("OUT : BUSY", 0); //MO
					pFrame1->pio.SignalOutput(_OPRE_VIS_END_TEST);	// End Off
					//ErrMessage("OUT : END_TEST", 0); //MO
					if(pFrame1->bABoard)
					{
						pFrame1->Board.InternalImageRead(1);
					}
					else
					{
						pFrame1->MBoard.InternalImageRead(1);
					}
							
				}
			}
			else
				bV2EdgeStatus =false;


			if( (temp & _IFINAL_TRAY_START) || (temp & _IFINAL_DATA_RESET) )    // Outlet Strip Start Signal
			{
				if( !bV1ResetStatus )
				{
					if(temp & _IFINAL_TRAY_START)
					{
						//ErrMessage("IN : TRAY_START", 1); //MO
						pFrame1->Desc.DlgDesc1.Dummy_OutCountUpdate();
						pFrame1->Desc.DlgDesc1.Dummy_OutDescCountUpdate();
					}
					if(temp & _IFINAL_DATA_RESET)
					{
						//ErrMessage("IN : DATA_RESET", 1); //MO
						pFrame1->Desc.DlgDesc1.Rev_Dummy_OutCountUpdate();
						pFrame1->Desc.DlgDesc1.Rev_Dummy_OutDescCountUpdate();
					}
					bV1ResetStatus = true;
					pFrame1->DebugDlg.Trace("Final Tray Start");				
    				pFrame1->pio.SignalOutput(_OFINAL_VIS_END_TEST_CLEAR);
					//ErrMessage("OUT : TEST_CLEAR", 1); //MO
					if(pFrame1->bABoard)
					{
						pFrame1->Board.Insp1.SignalClear();
					}
					else
					{
						pFrame1->MBoard.Insp1.SignalClear();
					}
				
				}
			}
			else
				bV1ResetStatus = false;

			if( temp & _IFINAL_TRAY_END )    // Outlet Strip Start Signal 
			{
				if( !bV1EndResetStatus )
				{
					//ErrMessage("IN : TRAY_END", 1); //MO
					bV1EndResetStatus = true;
					
					pFrame1->DebugDlg.Trace("Final Tray End");
					if(pFrame1->bABoard)
					{
						if(pFrame1->Board.m_Fin_EndTray_Check)
						{
							pFrame1->pio.SignalOutput(_OFINAL_VIS_END_TEST);
							//ErrMessage("OUT : END_TEST", 1); //MO
						}
						
						pFrame1->Board.m_Fin_EndTray_Check = 0;						
					}
					else
					{
						if(pFrame1->MBoard.m_Fin_EndTray_Check)
						{
							pFrame1->pio.SignalOutput(_OFINAL_VIS_END_TEST);
							//ErrMessage("OUT : END_TEST", 1); //MO
						}
						
						pFrame1->MBoard.m_Fin_EndTray_Check = 0;					
					}

				}
			}
			else
				bV1EndResetStatus = false;
  
			if( (temp & _IPRE_TRAY_START)  ||  (temp & _IPRE_DATA_RESET) )   //Inlet Strip Start Signal 
			{
				if( !bV2ResetStatus )
				{
					if(temp & _IPRE_TRAY_START)
					{
						//ErrMessage("IN : TRAY_START", 0); //MO
						pFrame1->Desc.DlgDesc1.Dummy_InCountUpdate();
					}
					if(temp & _IPRE_DATA_RESET)
					{
						//ErrMessage("IN : DATA_RESET", 0); //MO
						pFrame1->Desc.DlgDesc1.Rev_Dummy_InCountUpdate();
					}
					bV2ResetStatus = true;
					pFrame1->DebugDlg.Trace("Pre Tray Start");
					pFrame1->pio.SignalOutput(_OPRE_VIS_END_TEST_CLEAR);
					//ErrMessage("OUT : TEST_CLEAR", 0); //MO
					if(pFrame1->bABoard)
					{
						pFrame1->Board.Insp2.SignalClear();	
					}
					else
					{
						pFrame1->MBoard.Insp2.SignalClear();
					}
					
					CResultValue ResVal(1); 
					ResVal.SetStartText(1);
				}
			}
			else
				bV2ResetStatus = false;

			if( temp & _IPRE_TRAY_END )    // Inlet Strip Start Signal 
			{
				if( !bV2EndResetStatus )
				{
					bV2EndResetStatus =true;
					//ErrMessage("IN : TRAY_END", 0); //MO
					pFrame1->DebugDlg.Trace("Pre Tray End");
					if(pFrame1->bABoard)
					{
						if(pFrame1->Board.m_Pre_EndTray_Check)
						{
							pFrame1->pio.SignalOutput(_OPRE_VIS_END_TEST);
							OutputDebugString("[PGM] IN : _IPRE_TRAY_END , OUT : _OPRE_VIS_END_TEST");
						}
						
						pFrame1->Board.m_Pre_EndTray_Check = 0;						
					}
					else
					{
						if(pFrame1->MBoard.m_Pre_EndTray_Check)
						{
							//dihans_140811 , 시그널 파악 위해 스킵함. 반드시 스킵 풀어 줄것..
							pFrame1->pio.SignalOutput(_OPRE_VIS_END_TEST);
							OutputDebugString("[PGM] IN : _IPRE_TRAY_END , OUT : _OPRE_VIS_END_TEST");
							
						}
						
						pFrame1->MBoard.m_Pre_EndTray_Check = 0;						
					}

				}
			}
			else
				bV2EndResetStatus =false;

			if( temp & _I_LOT_END )	// Jun's Lot End 신호
			{
			
				if( !bLotEndStatus )
				{
					bLotEndStatus = true;
					//ErrMessage("IN : _LOT_END", 0); //MO
					//pFrame1->DebugDlg.Trace("Lot End");
				//	pFrame1->pio.SignalOutput(_O_LOT_END);

//					pFrame1->AutoProc.PreAutoRunStop();
//					pFrame1->AutoProc.FinAutoRunStop();
				}
			}
			else
				bLotEndStatus = false;
				
			bIoReadStatus=false;
		}
	}
	
}
