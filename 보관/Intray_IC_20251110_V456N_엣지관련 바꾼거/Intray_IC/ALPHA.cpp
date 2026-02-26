// ALPHA.cpp : implementation file
//

#include "stdafx.h"
#include "HITS.h"
#include "ALPHA.h"
#include "HITSDoc.h"
#include "HITSView.h"
#include <malloc.h>
#include "PROF.H"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
/////////////////////////////////////////////////////////////////////////////
// ALPHA
//extern CHITSDoc* pDoc1;
//extern CHITSView* pView1;


BEGIN_MESSAGE_MAP(ALPHA, CWnd)
	//{{AFX_MSG_MAP(ALPHA)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// ALPHA message handlers
					
ALPHA::ALPHA()				
{							
	// ahn - No Board(TRUE), On Board Set(FALSE).
#ifdef _DEBUG
	bNoBoard      = false;
#else 
	bNoBoard      = false; //false; // 20140430 Test
#endif
	
	bRestoreTest  = FALSE;    
				
	m_ImageSizeX1 = 100;
	m_ImageSizeY1 = 100;
	m_ImageSizeX2 = 100;
	m_ImageSizeY2 = 100;
	//m_ImageSizeX3 =100;
	//m_ImageSizeY3 =100;
	//m_ImageSizeX4 =100;
	//m_ImageSizeY4 =100;
	m_PixelSize =1;
		
	for(int i=0; i<NBR_SURFACE; i++)
	{
		m_ImageBuffer1[i] =NULL;
		m_ImageBuffer2[i] =NULL;
		//m_ImageBuffer3[i] =NULL;
		//m_ImageBuffer4[i] =NULL;
							
		m_SurfaceInstance1[i] =NULL;
		m_SurfaceInstance2[i] =NULL;
		//m_SurfaceInstance3[i] =NULL;
		//m_SurfaceInstance4[i] =NULL;
	}
		
	m_ChannelInstance1 =NULL;
	m_ChannelInstance2 =NULL;
	//m_ChannelInstance3 =NULL;
	//m_ChannelInstance4 =NULL;
			
	m_Cam1Filled =false;
    m_Cam2Filled =false;
    m_bCombineStart =false;
			
	bPreVisEvenGrab=false;
	bFinVisEvenGrab=true;
	HorPreGrabNo = VerPreGrabNo=0;
	HorFinGrabNo = VerFinGrabNo=0;
		
	InspImg1 = InspImg2 = NULL;
//	NBRebxImg = NULL; 
	OutStoreImg = InStoreImg = NULL;
	m_pBitmapInfo1 = m_pBitmapInfo2 = NULL;
	m_Pre_EndTray_Check = 0;
	m_Fin_EndTray_Check = 0;
	str.Format("");
			
}
			
			
ALPHA::~ALPHA()
{			

	if(m_pPalette != NULL)   
	{
		delete m_pPalette;
		m_pPalette =NULL;
	}
			
	if(m_pBitmapInfo1 != NULL)
	{
		delete[] (BYTE*)m_pBitmapInfo1;
		m_pBitmapInfo1 =NULL;
	}
			
	if(m_pBitmapInfo2 != NULL)
	{
		delete[] (BYTE*)m_pBitmapInfo2;
		m_pBitmapInfo2 =NULL;
	}
				
			
				
	if(InspImg1 != NULL)
	{
		delete[] InspImg1;
		InspImg1 =NULL;
	}
			
	if(InspImg2 != NULL)
	{
		delete[] InspImg2;
		InspImg2 =NULL;
	}
// 	if(NBRebxImg  != NULL)
// 	{
// 		delete[] NBRebxImg;
// 		NBRebxImg =NULL;
// 	}
	if( OutStoreImg )
	{
		for(int i=0; i<MAXSHUTNUM; i++)
		{
			delete[] OutStoreImg[i];
		}
		delete[] OutStoreImg;
		OutStoreImg =NULL;
	}

	if( InStoreImg )	
	{
		for(int i=0; i<MAXSHUTNUM; i++)
		{
			delete[] InStoreImg[i];
		}
		delete[] InStoreImg;
		InStoreImg =NULL;
	}

				
			
}
			
			
void ALPHA::ErrorDisplay(const char *Msg, int Code)
{			
	CString Txt;
	Txt.Format("\"%s\"Returned value = %d", Msg, Code);
	AfxMessageBox(Txt, MB_ICONERROR | MB_OK);
}			
			
void WINAPI GlobalCallbackFunction1 (PMCCALLBACKINFO CbInfo)
{			
	ALPHA* alpha = (ALPHA*) CbInfo->Context ;
	switch(CbInfo->Signal)
	{
	case MC_SIG_SURFACE_FILLED: 
		if (alpha) alpha->MultiCallBackFunction1 (*CbInfo) ;
		break;
	}
}
			
void WINAPI GlobalCallbackFunction2 (PMCCALLBACKINFO CbInfo)
{
	ALPHA* alpha = (ALPHA*) CbInfo->Context ;
	switch(CbInfo->Signal)
	{
	case MC_SIG_SURFACE_FILLED: 
		if (alpha) alpha->MultiCallBackFunction2 (*CbInfo) ;
		break;
	}
}
			
void WINAPI GlobalCallbackFunction3 (PMCCALLBACKINFO CbInfo)
{
	ALPHA* alpha = (ALPHA*) CbInfo->Context ;
	switch(CbInfo->Signal)
	{
	case MC_SIG_SURFACE_FILLED: 
		if (alpha) alpha->MultiCallBackFunction3 (*CbInfo) ;
		break;
	}
}
			
void WINAPI GlobalCallbackFunction4 (PMCCALLBACKINFO CbInfo)
{
	ALPHA* alpha = (ALPHA*) CbInfo->Context ;
	switch(CbInfo->Signal)
	{
	case MC_SIG_SURFACE_FILLED: 
		if (alpha) alpha->MultiCallBackFunction4 (*CbInfo) ;
		break;
	}
}

/*
//dihans_150610 , 함수 수정	,void ALPHA::Init()		
void ALPHA::Init()
{
	//MilInitial();
 		
	Cam0Exposure=GetProfDbl("C:\\HitvWork\\Exposure.ini","CAM0EXP","Cam0Exp");
	Cam1Exposure=GetProfDbl("C:\\HitvWork\\Exposure.ini","CAM1EXP","Cam1Exp");
			
	Cam0Offset=GetProfDbl("C:\\HitvWork\\IProv.ini","OFFSET","Offset");
	Cam0Gain  =GetProfDbl("C:\\HitvWork\\IProv.ini","GAIN","Gain");
			
	Cam1Offset=GetProfDbl("C:\\HitvWork\\IProv.ini","OFFSET1","Offset1");
	Cam1Gain  =GetProfDbl("C:\\HitvWork\\IProv.ini","GAIN1","Gain1");
			
	m_pPalette =NULL;
				
    MultiInitialize1();
	if(!pFrame1->bABoard)
	{
		pFrame1->MBoard.Init();
	}
	else
	{
		Vision1ArmStatus();
		Vision2ArmStatus();
		//MultiInitialize2();
		//Vision3ArmStatus();
		Insp1.Init();
		Insp2.Init();
		//Insp3.Init();
		//Insp4.Init();
		CreateDisplayPalette();
		
		BitmapInitial1();
		BitmapInitial2();
		//BitmapInitial3();
		//BitmapInitial4();
		
		InspImg1 =new BYTE[ IMAGE_X_SIZE1*IMAGE_Y_SIZE1 ];
		InspImg2 =new BYTE[ IMAGE_X_SIZE2*IMAGE_Y_SIZE2 ];
//		NBRebxImg =new BYTE[ IMAGE_X_SIZE1*IMAGE_Y_SIZE1 ];
		memset(InspImg1, 0, IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
		memset(InspImg2, 0, IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
//		memset(NBRebxImg, 0 , IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
		
		
		
		OutStoreImg =new BYTE*[MAXSHUTNUM];
		for(int i = 0 ; i<MAXSHUTNUM; i++ )
		{
			OutStoreImg[i] =new BYTE[IMAGE_X_SIZE1*IMAGE_Y_SIZE1];
		}
		
		InStoreImg =new BYTE*[MAXSHUTNUM];
		for(i = 0 ; i<MAXSHUTNUM; i++ )
		{
			InStoreImg[i] =new BYTE[IMAGE_X_SIZE2*IMAGE_Y_SIZE2];
		}
	}

 
}
*/


void ALPHA::Init()
{

	Cam0Exposure=(float)GetProfDbl("C:\\HitvWork\\Exposure.ini","CAM0EXP","Cam0Exp");
	Cam1Exposure=(float)GetProfDbl("C:\\HitvWork\\Exposure.ini","CAM1EXP","Cam1Exp");
	
	Cam0Offset=(float)GetProfDbl("C:\\HitvWork\\IProv.ini","OFFSET","Offset");
	Cam0Gain  =(float)GetProfDbl("C:\\HitvWork\\IProv.ini","GAIN","Gain");
	
	Cam1Offset=(float)GetProfDbl("C:\\HitvWork\\IProv.ini","OFFSET1","Offset1");
	Cam1Gain  =(float)GetProfDbl("C:\\HitvWork\\IProv.ini","GAIN1","Gain1");
	
	m_pPalette = NULL;
				

	if(FALSE)// Wconfig.nGrabber == GRABBER_ALPHA2 || Wconfig.nGrabber == GRABBER_HARMONY )
	{
		if( TRUE == MultiInitialize1() )
		{
			if( TRUE == Vision1ArmStatus() )
			{
				if( TRUE == Vision2ArmStatus() )
				{
					if( Wconfig.nGrabber == GRABBER_ALPHA2 )
						pFrame1->WriteLog("Grabber : Alpha2 Initial OK");
					else if( Wconfig.nGrabber == GRABBER_HARMONY )
						pFrame1->WriteLog("Grabber : Harmony Initial OK");
					
					pFrame1->bABoard = TRUE;
					Insp1.Init();
					Insp2.Init();
					CreateDisplayPalette();
					
					BitmapInitial1();
					BitmapInitial2();
					
					InspImg1 = new BYTE[ IMAGE_X_SIZE1*IMAGE_Y_SIZE1 ];
					InspImg2 = new BYTE[ IMAGE_X_SIZE2*IMAGE_Y_SIZE2 ];
					memset(InspImg1, 0, IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
					memset(InspImg2, 0, IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
					
					OutStoreImg = new BYTE*[MAXSHUTNUM];
					for(int i = 0 ; i<MAXSHUTNUM; i++ )
					{
						OutStoreImg[i] = new BYTE[IMAGE_X_SIZE1*IMAGE_Y_SIZE1];
					}
					
					InStoreImg = new BYTE*[MAXSHUTNUM];
					for(int i = 0 ; i < MAXSHUTNUM; i++ )
					{
						InStoreImg[i] = new BYTE[IMAGE_X_SIZE2*IMAGE_Y_SIZE2];
					}
					
				}
			}
			
		}
		else
		{
			Insp1.Init();
			Insp2.Init();
			CreateDisplayPalette();
			
			BitmapInitial1();
			BitmapInitial2();
			
			InspImg1 = new BYTE[ IMAGE_X_SIZE1*IMAGE_Y_SIZE1 ];
			InspImg2 = new BYTE[ IMAGE_X_SIZE2*IMAGE_Y_SIZE2 ];
			memset(InspImg1, 0, IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
			memset(InspImg2, 0, IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
			
			OutStoreImg = new BYTE*[MAXSHUTNUM];
			for(int i = 0 ; i<MAXSHUTNUM; i++ )
			{
				OutStoreImg[i] = new BYTE[IMAGE_X_SIZE1*IMAGE_Y_SIZE1];
			}
			
			InStoreImg = new BYTE*[MAXSHUTNUM];
			for(int i = 0 ; i < MAXSHUTNUM; i++ )
			{
				InStoreImg[i] = new BYTE[IMAGE_X_SIZE2*IMAGE_Y_SIZE2];
			}

		}

	}
	else if( TRUE )//Wconfig.nGrabber == GRABBER_METEOR2 )
	{
		pFrame1->bABoard = FALSE;
		pFrame1->MBoard.Init();
		pFrame1->GigeCam.init();
	}
	else
	{
//		pFrame1->Board.bNoBoard = TRUE;
		pFrame1->bABoard = TRUE;
		pFrame1->MBoard.bNoBoard = TRUE;
		pFrame1->MBoard.Init();
	
		Insp1.Init();
		Insp2.Init();
		CreateDisplayPalette();
		
		BitmapInitial1();
		BitmapInitial2();
		
		InspImg1 = new BYTE[ IMAGE_X_SIZE1*IMAGE_Y_SIZE1 ];
		InspImg2 = new BYTE[ IMAGE_X_SIZE2*IMAGE_Y_SIZE2 ];
		memset(InspImg1, 0, IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
		memset(InspImg2, 0, IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
		
		OutStoreImg = new BYTE*[MAXSHUTNUM];
		for(int i = 0 ; i<MAXSHUTNUM; i++ )
		{
			OutStoreImg[i] = new BYTE[IMAGE_X_SIZE1*IMAGE_Y_SIZE1];
		}
		
		InStoreImg = new BYTE*[MAXSHUTNUM];
		for(int i = 0 ; i < MAXSHUTNUM; i++ )
		{
			InStoreImg[i] = new BYTE[IMAGE_X_SIZE2*IMAGE_Y_SIZE2];
		}

	}

//	char tmp[100];//(char *fname, char *section, char *str, int max, char *keyfmt,...)
//	GetProfStr("C:\\HitvWork\\Exposure.ini","Camera Serial",tmp, 99, "CAMERA SERIAL1");
//	theApp.MarkPkg.CamSerial1.Format("%s", tmp);
//	GetProfStr("C:\\HitvWork\\Exposure.ini","Camera Serial",tmp, 99, "CAMERA SERIAL2");
//	theApp.MarkPkg.CamSerial2.Format("%s", tmp);	
}


void ALPHA::ConvertImage(BYTE* dstImg,int cam)
{
    register int i, j;
	int WIDTH, HEIGHT;
	
	if(cam == 1)    //x-mark
	{
		WIDTH  =IMAGE_X_SIZE2;
		HEIGHT =IMAGE_Y_SIZE2;
		
		for(j=0; j<HEIGHT; j++)
		{
			for( i=0; i<(WIDTH -1); i++)
			{
				if(j +(WIDTH -2 -i) *HEIGHT < (WIDTH -1) *(HEIGHT -1))
					InspImg2[i +j *WIDTH] =dstImg[j +(WIDTH -2 -i) *HEIGHT];
				else 
					InspImg2[i +j *WIDTH] =255;
				
			}
		}
	}
	
////////////////////////////////////////////////////////////////////
	
	if(cam == 0)    
	{
		BYTE TempImg[IMAGE_X_SIZE1*IMAGE_X_SIZE1];
		
		WIDTH  =IMAGE_X_SIZE1;
		HEIGHT =IMAGE_Y_SIZE1;
		
		for(j=0; j<HEIGHT; j++)
		{
			for( i=0; i<(WIDTH -1); i++)
			{
				TempImg[i +j *WIDTH] = dstImg[i +j *WIDTH];							
			}
		}
		return ;
		
		for(j=0; j<HEIGHT; j++)
		{
			for( i=0; i<(WIDTH -1); i++)
			{
				InspImg1[i +j *WIDTH] = 255;							
			}
		}
		
		for(j=0; j<HEIGHT; j++)
		{
			for( i=0; i<(WIDTH -1); i++)
			{
				InspImg1[i +j *WIDTH] = 0;							
			}
		}
		
		for(j=0; j<HEIGHT; j++)
		{
			for( i=0; i<(WIDTH -1); i++)
			{
				InspImg1[i +j *WIDTH] = TempImg[i +j *WIDTH];							
			}
		}
		
		
	}


}


///////////////////////////////////////////////////////////////////////////////////////////////////
// [Marking Inspection ] Outlet Memory Copy 
///////////////////////////////////////////////////////////////////////////////////////////////////
void ALPHA::MultiCallBackFunction1 (MCCALLBACKINFO& CbInfo)
{	
	
	CString strMsg;
	int PkgCol		 = theApp.MarkPkg.PkgCol;
	int PkgRow		 = theApp.MarkPkg.PkgRow;
	int NowShut		 = 0;
	int ShutVerNum	 = 0;
	int m_TrayColNum = theApp.MarkPkg.TrayColNum;
	
	int m_TrayRowNum = theApp.MarkPkg.TrayRowNum;
	
	if(PkgRow <= 0)    PkgRow =1;
	if(PkgCol <= 0)    PkgCol =1;
	
	int HorGrabNum	 = m_TrayColNum/PkgCol;
	if( m_TrayColNum%PkgCol ) 
		HorGrabNum+=1;
	
	int VerGrabNum	 = m_TrayRowNum/PkgRow;

	if( m_TrayRowNum%PkgRow ) 
		Cam0Offset = (float)theApp.MarkPkg.SldFinalOffsetVal;
	Cam0Gain = theApp.MarkPkg.SldFinalGainVal;
									
	memcpy(InspImg1, m_ImageBuffer1[0], IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
							
	EImageBW8 pEOrgGainImg, pEOrgDstImg;
	
	//	pEOrgGainImg.SetSize(IMAGE_X_SIZE1, IMAGE_Y_SIZE1);
	pEOrgGainImg.SetImagePtr(IMAGE_X_SIZE1, IMAGE_Y_SIZE1, InspImg1, 0);
	
	//	pEOrgDstImg.SetSize(IMAGE_X_SIZE1, IMAGE_Y_SIZE1);
	pEOrgDstImg.SetImagePtr(IMAGE_X_SIZE1, IMAGE_Y_SIZE1, InspImg1, 0);
				
				
	ImgGainOffset(&pEOrgGainImg, &pEOrgDstImg, Cam0Gain, Cam0Offset);
	
	if( pFrame1->AutoProc.GetFinAutoMode() )	// Auto Mode인 경우 
	{
		if( Insp1.GrabNo < MAXSHUTNUM )
		{
			NowShut = Insp1.GrabNo;
			
			if( Insp1.GrabNo < (theApp.MarkPkg.ShutTray-1) )
				pFrame1->pio.SignalOutput(_OFINAL_VIS_END_TEST_CLEAR);
			
			if( (NowShut <0 ) || (NowShut > MAXSHUTNUM) )    
				NowShut =0;
			
			if( !bFinVisEvenGrab )
			{
				memcpy(OutStoreImg[NowShut], InspImg1, IMAGE_X_SIZE1 *IMAGE_Y_SIZE1);
				Insp1.AutoRunProc(HorFinGrabNo,VerFinGrabNo);
			}
            else 
			{
				memcpy(OutStoreImg[(VerFinGrabNo+1)*HorGrabNum-HorFinGrabNo-1], InspImg1, IMAGE_X_SIZE1 *IMAGE_Y_SIZE1);
				Insp1.AutoRunProc(HorGrabNum-HorFinGrabNo-1,VerFinGrabNo);
			}
			if( Insp1.GrabNo == (theApp.MarkPkg.ShutTray-1) ) 
			{
				pFrame1->Board.Insp1.DataWrite();
				Sleep(200);
				pFrame1->pio.SignalOutput(_OFINAL_VIS_END_TEST_CLEAR);
				m_Fin_EndTray_Check = 1;
			}
			HorFinGrabNo++;
			pFrame1->pio.SignalOutput(_OFINAL_VIS_BUSY_CLEAR);
			
			if( HorFinGrabNo >= HorGrabNum )
			{
				VerFinGrabNo++;
				HorFinGrabNo	= 0;
				bFinVisEvenGrab = !bFinVisEvenGrab;
            }
			
			Insp1.GrabNo++;	// Inlet Grab Count 증가

			strMsg.Format("NOW-FINAL SHUT NUM is %d!", NowShut);
			pFrame1->DebugDlg.Trace(strMsg);
		}
	}
	
	else    //Manual Mode 인 경우
		Insp1.InspProcVis();
	
}


//
///////////////////////////////////////////////////////////////////////////////////////////////////
// [ PreAlign : Id or OCR ] Inlet Memory Copy
///////////////////////////////////////////////////////////////////////////////////////////////////
void ALPHA::MultiCallBackFunction2 (MCCALLBACKINFO& CbInfo)
{
	/*
				if( !bPreVisEvenGrab )
				Insp2.AutoRunProc(HorPreGrabNo, VerPreGrabNo);
			else
				Insp2.AutoRunProc(HorGrabNum-HorPreGrabNo-1, VerPreGrabNo);
	*/
   	CString strMsg;
	int PkgCol		 = theApp.MarkPkg.PkgCol;
	int PkgRow		 = theApp.MarkPkg.PkgRow;
	int NowShut		 = 0;
	int ShutVerNum	 = 0;
	int m_TrayColNum = theApp.MarkPkg.TrayColNum;
	int m_TrayRowNum = theApp.MarkPkg.TrayRowNum;

	if(PkgRow <= 0)    PkgRow =1;
	if(PkgCol <= 0)    PkgCol =1;

	int HorGrabNum = m_TrayColNum/PkgCol;
	if( m_TrayColNum%PkgCol )
		HorGrabNum+=1;

	int VerGrabNum =m_TrayRowNum/PkgRow;
	if( m_TrayRowNum%PkgRow )
		VerGrabNum+=1;

	memcpy(InspImg2,m_ImageBuffer2[0],IMAGE_X_SIZE2*IMAGE_Y_SIZE2);

//	Cam1Offset = GetProfDbl("C:\\HitvWork\\IProv.ini","OFFSET1","Offset1");
//	Cam1Gain   = GetProfDbl("C:\\HitvWork\\IProv.ini","GAIN1","Gain1");	
	Cam1Offset = (float)theApp.MarkPkg.SldPreOffsetVal;
	Cam1Gain   = theApp.MarkPkg.SldPreGainVal;
													
	EImageBW8 pEOrgGainImg, pEOrgDstImg;
																				
//	pEOrgGainImg.SetSize(IMAGE_X_SIZE2, IMAGE_Y_SIZE2);
	pEOrgGainImg.SetImagePtr(IMAGE_X_SIZE2, IMAGE_Y_SIZE2, InspImg2, 0);
							
//	pEOrgDstImg.SetSize(IMAGE_X_SIZE2, IMAGE_Y_SIZE2);
	pEOrgDstImg.SetImagePtr(IMAGE_X_SIZE2, IMAGE_Y_SIZE2, InspImg2, 0);
	
	ImgGainOffset(&pEOrgGainImg, &pEOrgDstImg, Cam1Gain, Cam1Offset);
    memcpy(Insp2.InspRealImg,InspImg2,IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
	if( pFrame1->AutoProc.GetPreAutoMode() )    // Auto Mode인 경우 
	{
		if( Insp2.GrabNo < MAXSHUTNUM )   
		{
			//////////////////////////////////////////////////
			if(Insp2.GrabNo == 0)
			{
				strMsg.Format("Insp2.GrabNo %d!", Insp2.GrabNo);
				
			}
			//////////////////////////////////////////////////
			NowShut = Insp2.GrabNo;

			if( Insp2.GrabNo < (theApp.MarkPkg.ShutTray-1) )
				pFrame1->pio.SignalOutput(_OPRE_VIS_END_TEST_CLEAR);

			if( ( NowShut < 0 ) || ( NowShut > MAXSHUTNUM ) )
			{
				NowShut = 0;
				//////////////////check 1///////////////////////////
				strMsg.Format("check 1 NowShut = %d!", NowShut);
				pFrame1->DebugDlg.Trace(strMsg);
				///////////////////////////////////////////////////
			}
			if( !bPreVisEvenGrab )
				memcpy(InStoreImg[NowShut], InspImg2, IMAGE_X_SIZE2 *IMAGE_Y_SIZE2);
            else 
				memcpy(InStoreImg[(VerPreGrabNo+1)*HorGrabNum-HorPreGrabNo-1], InspImg2, IMAGE_X_SIZE2 *IMAGE_Y_SIZE2);
						
			//OutputDebugString("[PGM] Alpha AutoRunProc");

			if( !bPreVisEvenGrab )
				Insp2.AutoRunProc(HorPreGrabNo, VerPreGrabNo);
			else
				Insp2.AutoRunProc(HorGrabNum-HorPreGrabNo-1, VerPreGrabNo);
//_OPRE_VIS_END_TEST  
			if( Insp2.GrabNo == ( theApp.MarkPkg.ShutTray - 1 ) ) 
			{
				m_Pre_EndTray_Check  = 1;
				pFrame1->Board.Insp2.DataWrite();
				Sleep(200);
			    pFrame1->pio.SignalOutput(_OPRE_VIS_END_TEST_CLEAR);
			}
			else
			{

			}

			HorPreGrabNo++;
			pFrame1->pio.SignalOutput(_OPRE_VIS_BUSY_CLEAR);

			if( HorPreGrabNo >= HorGrabNum )
			{
				VerPreGrabNo++;
				HorPreGrabNo	= 0;
			    bPreVisEvenGrab	= !bPreVisEvenGrab;
            }

			Insp2.GrabNo++;    // Inlet Grab Count 증가
			strMsg.Format("NOW-PRE SHUT NUM is %d!", NowShut);
			pFrame1->DebugDlg.Trace(strMsg);
		}
	}
	else    // Manual Mode 인 경우 
		Insp2.InspProcVis();
}



void ALPHA::MultiCallBackFunction3 (MCCALLBACKINFO& CbInfo)
{
	//ConvertImage(m_ImageBuffer3[0], 1);    //Image Rotate 
	
   

}


void ALPHA::MultiCallBackFunction4 (MCCALLBACKINFO& CbInfo)
{
}

void _stdcall ALPHA::EndOfTransfer(LPVOID context)
{


}


//Outlet Mark 
void ALPHA::VirtualMultiCallBack1()
{	
	pFrame1->DebugDlg.Trace("CallBack OK^^/)");
	
	CString strMsg;
	int PkgCol		 = theApp.MarkPkg.PkgCol;
	int PkgRow		 = theApp.MarkPkg.PkgRow;
	int NowShut		 = 0;
	int ShutVerNum	 = 0;
	int m_TrayColNum = theApp.MarkPkg.TrayColNum;
	int m_TrayRowNum = theApp.MarkPkg.TrayRowNum;

	if(PkgRow <= 0)    PkgRow =1;
	if(PkgCol <= 0)    PkgCol =1;

	int HorGrabNum	 = m_TrayColNum/PkgCol;
	if( m_TrayColNum%PkgCol ) 
		HorGrabNum+=1;

	int VerGrabNum	 = m_TrayRowNum/PkgRow;
	if( m_TrayRowNum%PkgRow ) 





	if(pFrame1->AutoProc.GetFinAutoMode())    //Auto Mode인 경우 
	{
		if(Insp1.GrabNo < MAXSHUTNUM)   
		{
			NowShut =Insp1.GrabNo;
	
			//ConvertImage(TempInspImg2,1);

			if(Insp1.GrabNo<theApp.MarkPkg.ShutTray-1)
  			   pFrame1->pio.SignalOutput(_OFINAL_VIS_END_TEST_CLEAR);

			if( (NowShut <0 ) || (NowShut > MAXSHUTNUM) )    NowShut =0;

			if(!bFinVisEvenGrab)
				memcpy(OutStoreImg[NowShut], InspImg1, IMAGE_X_SIZE1 *IMAGE_Y_SIZE1);
            else 
				memcpy(OutStoreImg[(VerFinGrabNo+1)*HorGrabNum-HorFinGrabNo-1], InspImg1, IMAGE_X_SIZE1 *IMAGE_Y_SIZE1);
			




			if(!bFinVisEvenGrab)  
				Insp1.AutoRunProc(HorFinGrabNo,VerFinGrabNo);
			else 
				Insp1.AutoRunProc(HorGrabNum-HorFinGrabNo-1,VerFinGrabNo);



			if(Insp1.GrabNo == theApp.MarkPkg.ShutTray-1) 
			{
				pFrame1->Board.Insp1.DataWrite();
				Sleep(10);
			    pFrame1->pio.SignalOutput(_OFINAL_VIS_END_TEST_CLEAR);
			}


			HorFinGrabNo++;
			pFrame1->pio.SignalOutput(_OFINAL_VIS_BUSY_CLEAR);

			if(HorFinGrabNo>=HorGrabNum)
			{
				VerFinGrabNo++;
				HorFinGrabNo=0;
			    bFinVisEvenGrab=!bFinVisEvenGrab;
            }
			Insp1.GrabNo++;    //Inlet Grab Count 증가

			strMsg.Format("NOW-PRE SHUT NUM is %d!", NowShut);
			pFrame1->DebugDlg.Trace(strMsg);
		}
	}

	else    //Manual Mode 인 경우 
	{		
		Insp1.InspProcVis();
	}
	
	
}


//Inlet 
void ALPHA::VirtualMultiCallBack2()
{
CString strMsg;
	int PkgCol =theApp.MarkPkg.PkgCol;
	int PkgRow =theApp.MarkPkg.PkgRow;
	int NowShut =0;
	int ShutVerNum =0;
	int m_TrayColNum =theApp.MarkPkg.TrayColNum;
	int m_TrayRowNum =theApp.MarkPkg.TrayRowNum;

	if(PkgRow <= 0)    PkgRow =1;
	if(PkgCol <= 0)    PkgCol =1;

	int HorGrabNum =m_TrayColNum/PkgCol;
	if(m_TrayColNum%PkgCol) HorGrabNum+=1;

	int VerGrabNum =m_TrayRowNum/PkgRow;
	if(m_TrayRowNum%PkgRow) VerGrabNum+=1;





	if(pFrame1->AutoProc.GetPreAutoMode())    //Auto Mode인 경우 
	{
		
		if(Insp2.GrabNo < MAXSHUTNUM)   
		{
			NowShut =Insp2.GrabNo;

			if(Insp2.GrabNo<theApp.MarkPkg.ShutTray-1)
  			   pFrame1->pio.SignalOutput(_OPRE_VIS_END_TEST_CLEAR);

			//pFrame1->pio.SignalOutput();
			if( (NowShut <0 ) || (NowShut > MAXSHUTNUM) )    NowShut =0;


			if(!bPreVisEvenGrab)
			{
				memcpy(InStoreImg[NowShut], InspImg2, IMAGE_X_SIZE2 *IMAGE_Y_SIZE2);

			}
            else
			{
				memcpy(InStoreImg[(VerPreGrabNo+1)*HorGrabNum-HorPreGrabNo-1], InspImg2, IMAGE_X_SIZE2 *IMAGE_Y_SIZE2);

			}
						

			if(!bPreVisEvenGrab)  Insp2.AutoRunProc(HorPreGrabNo,VerPreGrabNo);
			else Insp2.AutoRunProc(HorGrabNum-HorPreGrabNo-1,VerPreGrabNo);

			if(Insp2.GrabNo == theApp.MarkPkg.ShutTray-1) 
			{
				pFrame1->Board.Insp2.DataWrite();
				Sleep(5);
			    pFrame1->pio.SignalOutput(_OPRE_VIS_END_TEST_CLEAR);
			}


			HorPreGrabNo++;
			pFrame1->pio.SignalOutput(_OPRE_VIS_BUSY_CLEAR);

			if(HorPreGrabNo>=HorGrabNum)
			{
				VerPreGrabNo++;
				HorPreGrabNo=0;
			    bPreVisEvenGrab=!bPreVisEvenGrab;
            }
			Insp2.GrabNo++;    //Inlet Grab Count 증가

			strMsg.Format("NOW-PRE SHUT NUM is %d!", NowShut);
			pFrame1->DebugDlg.Trace(strMsg);
		}
	}
	else    //Manual Mode 인 경우 
	{		

//		MbufGet(MilImage2,InspImg2);
		//ConvertImage(TempInspImg2,1);
		//memcpy(InspImg2, m_ImageBuffer2[0], IMAGE_X_SIZE2 *IMAGE_Y_SIZE2);
		Insp2.InspProcVis();
	}

	
}



void ALPHA::VirtualMultiCallBack3()
{

}


void ALPHA::VirtualMultiCallBack4()
{
	
}


void ALPHA::BitmapInitial1()
{

  // ------------------------------------------------------------------------
  // Domino: Initialize Bitmap Info Header
	// ------------------------------------------------------------------------
    DWORD         dwBitmapInfoSize;
	DWORD         dwLoopI;
	UINT16       *pun16PalColorIndex;

	// Create bitmap info structure for a full frame image
	dwBitmapInfoSize = sizeof(BITMAPINFO) + 255 * sizeof(UINT16);
	m_pBitmapInfo1      = (BITMAPINFO *)new BYTE[dwBitmapInfoSize];

	m_pBitmapInfo1->bmiHeader.biSize          = sizeof(BITMAPINFOHEADER);
	m_pBitmapInfo1->bmiHeader.biPlanes        = 1;
	m_pBitmapInfo1->bmiHeader.biBitCount      = 8;
	m_pBitmapInfo1->bmiHeader.biCompression   = BI_RGB;
	m_pBitmapInfo1->bmiHeader.biXPelsPerMeter = 0;
	m_pBitmapInfo1->bmiHeader.biYPelsPerMeter = 0;
	m_pBitmapInfo1->bmiHeader.biClrUsed       = 0;
	m_pBitmapInfo1->bmiHeader.biClrImportant  = 0;
					
	pun16PalColorIndex = (UINT16*)&m_pBitmapInfo1->bmiColors[0];
	for (dwLoopI = 0 ; dwLoopI < 256 ; dwLoopI++)
    {
		pun16PalColorIndex[dwLoopI] = (UINT16)dwLoopI;
    }

	m_pBitmapInfo1->bmiHeader.biWidth     = IMAGE_X_SIZE1;
	m_pBitmapInfo1->bmiHeader.biHeight    = -(INT32)IMAGE_Y_SIZE1;
	m_pBitmapInfo1->bmiHeader.biSizeImage = IMAGE_X_SIZE1 * IMAGE_Y_SIZE1;
	//UpdateAllViews(NULL, 1);
}


//Inlet:XC-55, Outlet:VCC-870A 
BOOL ALPHA::MultiInitialize1()
{
    if(bNoBoard)  
		return FALSE;

	MCSTATUS Status ;
	Status = McOpenDriver( NULL );
	char pText[128];
	
	if (Status != MC_OK)
	{
	
		ErrorDisplay("Error: McOpenDriver failed.", Status);
		return FALSE ;
	}

	// Set right topology

	CString BOARD_NAME1,CAM_FILENAME1;
	CString BOARD_NAME2,CAM_FILENAME2;
	int PROGRAM_EXPOSURE1,PROGRAM_EXPOSURE2;

	INT32 nBoardCount;
	INT32 nBoardType;
	Status = McGetParamInt(MC_CONFIGURATION, MC_BoardCount, &nBoardCount);
	if (Status != MC_OK)
	{
		ErrorDisplay("Error: MC_BoardCount.", Status);
		return FALSE ;
	}

	Status = McGetParamInt(MC_BOARD,MC_BoardType,&nBoardType);
	if (Status != MC_OK)
	{
		ErrorDisplay("Error: MC_BoardType.", Status);
		return FALSE ;
	}

	if( nBoardType == MC_BoardType_ALPHA_2 )
		Wconfig.nGrabber = GRABBER_ALPHA2;
	else if( nBoardType == MC_BoardType_DOMINO_HARMONY )
		Wconfig.nGrabber = GRABBER_HARMONY;
	else
		return FALSE;
	

	if( Wconfig.nGrabber == GRABBER_ALPHA2 )
	{
		BOARD_NAME1 = "ALPHA_X";
		CAM_FILENAME1 = "XC-HR70_P30RA.cam";//"XC-HR70_P30RA.cam";
		PROGRAM_EXPOSURE1 = 500;

		BOARD_NAME2 = "ALPHA_Y";
		CAM_FILENAME2 = "XC-HR70_P30RA.cam";//"XC-HR70_P30RA.cam";
		PROGRAM_EXPOSURE2 = 500;
	}
	else
	{
		BOARD_NAME1 = "HARMONY";
		CAM_FILENAME1 = "VCC-G20X30T1_P30RM_X.cam";
		PROGRAM_EXPOSURE1 = 500;
		
		BOARD_NAME2 = "HARMONY";
		CAM_FILENAME2 = "VCC-G20X30T1_P30RM_Y.cam";
		PROGRAM_EXPOSURE2 = 500;

	}

	if( Wconfig.nGrabber == GRABBER_ALPHA2 )
		Status = McSetParamInt(MC_CONFIGURATION, MC_DriverIndex, 0);									// 알파 보드 토폴로지
	else
		Status = McSetParamInt(MC_CONFIGURATION, MC_BoardTopology, MC_BoardTopology_1_1);			// 하모니 보드 토폴로지 
	
	
	// Create a channel1
	Status = McCreateNm ( BOARD_NAME1, &m_ChannelInstance1);
	if (Status != MC_OK)
	{

		pFrame1->bABoard = FALSE;
		return FALSE;
		sprintf_s (pText, "Error: McCreateNm Channel %s failed.", BOARD_NAME1);
		ErrorDisplay(pText, Status);

	}
	Status = McCreateNm (BOARD_NAME2, &m_ChannelInstance2);
	if (Status != MC_OK) 
	{
		sprintf_s (pText, "Error: McCreateNm Channel %s failed.", BOARD_NAME2);
		ErrorDisplay(pText, Status);
		return FALSE;
	}

	// Associate a camera file to the 1st channel
	Status = McSetParamStr (m_ChannelInstance1, MC_CamFile, CAM_FILENAME1);
	if (Status != MC_OK) 
	{
		sprintf_s (pText, "Error: McSetParamStr MC_CamFile %s failed.", CAM_FILENAME1);
		ErrorDisplay(pText, Status);
		return FALSE;
	}

	// Associate a camera file to the 1st channel
	Status = McSetParamStr (m_ChannelInstance2, MC_CamFile, CAM_FILENAME2);
	if (Status != MC_OK) 
	{
		pFrame1->bABoard = FALSE; 	
	    
		sprintf_s (pText, "Error: McSetParamStr MC_CamFile %s failed.", CAM_FILENAME2);
		ErrorDisplay(pText, Status);
		return FALSE;
	}

	
	// 하모니 멜로디 심포니보드 이니셜 추가 
	// Create a channel1
	if( McSetParamInt (m_ChannelInstance1, MC_DriverIndex, 0) != MC_OK )
	{
		pFrame1->bABoard = FALSE; 
		return FALSE;
		sprintf_s (pText, "Error: McCreateNm Channel %s failed.", BOARD_NAME1);	
		ErrorDisplay(pText, Status);			
			
	}

	if( Wconfig.nGrabber != GRABBER_ALPHA2 )
	{
		if ( McSetParamInt( m_ChannelInstance1, MC_Connector, MC_Connector_X ) != MC_OK) 
		{		
			pFrame1->bABoard = FALSE; 
			sprintf_s (pText, "Error: McCreateNm Channel %s failed.", BOARD_NAME2);	
			ErrorDisplay(pText, Status);			
			return FALSE;	
		}
	}


	if( McSetParamInt (m_ChannelInstance2, MC_DriverIndex, 0) != MC_OK )
	{
		pFrame1->bABoard = FALSE; 
		sprintf_s (pText, "Error: McCreateNm Channel %s failed.", BOARD_NAME1);	
		ErrorDisplay(pText, Status);			
		return FALSE;	
	}

	if( Wconfig.nGrabber != GRABBER_ALPHA2 )
	{
		if ( McSetParamInt( m_ChannelInstance2, MC_Connector, MC_Connector_Y ) != MC_OK) 
		{		
			pFrame1->bABoard = FALSE; 
			sprintf_s (pText, "Error: McCreateNm Channel %s failed.", BOARD_NAME2 );	
			ErrorDisplay(pText, Status);			
			return FALSE;	
		}	
	}

	// Register callback for channel 1
	Status = McRegisterCallback (m_ChannelInstance1, GlobalCallbackFunction1, this);
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: McRegisterCallback failed.", Status);
		return FALSE;
	}

	// Register callback for channel 1
	Status = McRegisterCallback (m_ChannelInstance2, GlobalCallbackFunction2, this);
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: McRegisterCallback failed.", Status);
		return FALSE;
	}

	// Enable event channel 1
	Status = McSetParamInt(m_ChannelInstance1, MC_SignalEnable + MC_SIG_SURFACE_FILLED, MC_SignalEnable_ON);
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: McSetParamInt MC_SIG_SURFACE_FILLED failed.", Status);
		return FALSE;
	}

	// Enable event channel 1
	Status = McSetParamInt(m_ChannelInstance2, MC_SignalEnable + MC_SIG_SURFACE_FILLED, MC_SignalEnable_ON);
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: McSetParamInt MC_SIG_SURFACE_FILLED failed.", Status);
		return FALSE;
	}

	// Retrieve image parameters Channel 1
	Status = McGetParamInt(m_ChannelInstance1, MC_ImageSizeY, &m_ImageSizeY1);
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: McGetParamInt MC_ImageSizeY failed.", Status);
		return FALSE;
	}

	// Retrieve image parameters Channel 1
	Status = McGetParamInt(m_ChannelInstance2, MC_ImageSizeY, &m_ImageSizeY2);
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: McGetParamInt MC_ImageSizeY failed.", Status);
		return FALSE;
	}


	Status = McGetParamInt(m_ChannelInstance1, MC_ImageSizeX, &m_ImageSizeX1);
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: McGetParamInt MC_ImageSizeX failed.", Status);
		return FALSE;
	}

	Status = McGetParamInt(m_ChannelInstance2, MC_ImageSizeX, &m_ImageSizeX2);
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: McGetParamInt MC_ImageSizeX failed.", Status);
		return FALSE;
	}

	// Create an image buffer for channel 1
	INT32 imageSize ;
	int i ;
	imageSize = m_ImageSizeY1 * m_ImageSizeX1 * 1;
	
	for (i=0; i< NBR_SURFACE; i++)
	{
		m_ImageBuffer1[i] = (PUINT8)VirtualAlloc(NULL, imageSize, MEM_COMMIT, PAGE_READWRITE);
		if (m_ImageBuffer1[i] == NULL) 
		{
			ErrorDisplay("Error: Cannot allocate image buffer.", 0);
			return FALSE;
		}
	

		// Create a surface for channel 1
		Status = McCreate (MC_DEFAULT_SURFACE_HANDLE, &m_SurfaceInstance1[i]);
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: McCreate Surface failed.", Status);
			return FALSE;
		}

		// Set surface parameters
		Status = McSetParamInt(m_SurfaceInstance1[i], MC_SurfaceSize, imageSize);
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: Cannot set surface size.", Status);
			return FALSE;
		}

		Status = McSetParamInt(m_SurfaceInstance1[i], MC_SurfacePitch, m_ImageSizeX1 * m_PixelSize);
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: Cannot set surface pitch.", Status);
			return FALSE;
		}	
		Status = McSetParamInt(m_SurfaceInstance1[i], MC_SurfaceAddr, (INT32)m_ImageBuffer1[i]);
		if (Status != MC_OK) 
		{	
			ErrorDisplay("Error: Cannot set surface buffer.", Status);
			return FALSE;
		}
		// Surface Context Information
		Status = McSetParamInt(m_SurfaceInstance1[i], MC_SurfaceContext, (INT32)m_ImageBuffer1[i]);
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: Cannot set surface context information.", Status);
			return FALSE;
		}

		// Associate surface with channel
		Status = McSetParamInst(m_ChannelInstance1, MC_Cluster+i, m_SurfaceInstance1[i]);
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: Cannot add surface to cluster", Status);
			return FALSE;
		}
	}
	
	imageSize = m_ImageSizeY2 * m_ImageSizeX2 * 1;
	
	for (i=0; i< NBR_SURFACE; i++)
	{
		m_ImageBuffer2[i] = (PUINT8)VirtualAlloc(NULL, imageSize, MEM_COMMIT, PAGE_READWRITE);
		if (m_ImageBuffer2[i] == NULL) 
		{
			ErrorDisplay("Error: Cannot allocate image buffer.", 0);
			return FALSE;
		}
	

		// Create a surface for channel 1
		Status = McCreate (MC_DEFAULT_SURFACE_HANDLE, &m_SurfaceInstance2[i]);
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: McCreate Surface failed.", Status);
			return FALSE;
		}

		// Set surface parameters
		Status = McSetParamInt(m_SurfaceInstance2[i], MC_SurfaceSize, imageSize);
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: Cannot set surface size.", Status);
			return FALSE;
		}

		Status = McSetParamInt(m_SurfaceInstance2[i], MC_SurfacePitch, m_ImageSizeX2 * 1);
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: Cannot set surface pitch.", Status);
			return FALSE;
		}	
		Status = McSetParamInt(m_SurfaceInstance2[i], MC_SurfaceAddr, (INT32)m_ImageBuffer2[i]);
		if (Status != MC_OK) 
		{	
			ErrorDisplay("Error: Cannot set surface buffer.", Status);
			return FALSE;
		}
		// Surface Context Information
		Status = McSetParamInt(m_SurfaceInstance2[i], MC_SurfaceContext, (INT32)m_ImageBuffer2[i]);
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: Cannot set surface context information.", Status);
			return FALSE;
		}

		// Associate surface with channel
		Status = McSetParamInst(m_ChannelInstance2, MC_Cluster+i, m_SurfaceInstance2[i]);
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: Cannot add surface to cluster", Status);
			return FALSE;
		}
	}

	
	// Set Channel 1 to Idle state
	Status = McSetParamInt (m_ChannelInstance1, MC_ChannelState, MC_ChannelState_IDLE); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot put channel in IDLE1 state.", Status);
		return FALSE;
	}

	// Set Channel 1 to Idle state
	Status = McSetParamInt (m_ChannelInstance2, MC_ChannelState, MC_ChannelState_IDLE); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot put channel in IDLE2 state.", Status);
		return FALSE;
	}

	// Set TrigMode
	Status = McSetParamInt (m_ChannelInstance1, MC_TrigMode, MC_TrigMode_SOFT); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot Set TrigMode.", Status);
		return FALSE;
	}


	// Set TrigMode
	Status = McSetParamInt (m_ChannelInstance2, MC_TrigMode, MC_TrigMode_SOFT ); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot Set TrigMode.", Status);
		return FALSE;
	}																																																																				
	
	if( Wconfig.nGrabber == GRABBER_ALPHA2 )
	{
		// Set Exposure
		Status = McSetParamInt (m_ChannelInstance1, MC_Expose_us, (int)Cam0Exposure); 
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: CH1 Cannot Set Expose_us.", (int)Cam0Exposure);
			return FALSE;
		}

			// Set Exposure
		Status = McSetParamInt (m_ChannelInstance2, MC_Expose_us, (int)Cam1Exposure); 
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: CH2 Cannot Set Expose_us.", (int)Cam1Exposure);
			return FALSE;
		}
	}
	else
	{//harmony 일때는 동작 없음...

	}

  // Enable image acquisitions
	Status = McStartAcq();
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: McStartAcq failed.", Status);
		return FALSE;
	}
	
	//McSetParamInt( m_ChannelInstance1, MC_ChannelState, MC_ChannelState_ACTIVE );
	McSetParamInt( m_ChannelInstance1, MC_Offset, 0);
	McSetParamInt( m_ChannelInstance1, MC_StrobeMode, MC_StrobeMode_AUTO);

	McSetParamInt( m_ChannelInstance2, MC_Offset, 0);
	McSetParamInt( m_ChannelInstance2, MC_StrobeMode, MC_StrobeMode_AUTO);

	McSetParamInt( m_ChannelInstance1, MC_SampleTrim, -1);    //Add Special

    return TRUE ;
}

BOOL ALPHA::MultiInitialize2()
{
	/// XC-55 cam #1 : inlet  cam #4 : 3rd vision
    if(bNoBoard)    return FALSE;

	/*
	MCSTATUS Status ;
	Status = McOpenDriver( NULL );
	
	char pText[128];
	
	if (Status != MC_OK)
	{
		ErrorDisplay("Error: McOpenDriver failed.", Status);
//		bNoBoard=true;

		return FALSE ;
	}

	// Set right topology
	McSetParamInt(MC_CONFIGURATION, MC_DriverIndex, 1);
	//McSetParamInt(MC_CONFIGURATION, MC_BoardTopology, MC_BoardTopology_1_1);

	
	// Create a channel1
	Status = McCreateNm (EURESYS_SAMPLE_PROGRAM_MPF_FILENAME3, &m_ChannelInstance3);
	if (Status != MC_OK) 
	{
		sprintf_s (pText, "Error: McCreateNm Channel %s failed.", EURESYS_SAMPLE_PROGRAM_MPF_FILENAME3);
		ErrorDisplay(pText, Status);
		return FALSE;
	}

	Status = McCreateNm (EURESYS_SAMPLE_PROGRAM_MPF_FILENAME4, &m_ChannelInstance4);
	if (Status != MC_OK) 
	{
		sprintf_s (pText, "Error: McCreateNm Channel %s failed.", EURESYS_SAMPLE_PROGRAM_MPF_FILENAME4);
		ErrorDisplay(pText, Status);
		return FALSE;
	}

	// Associate a camera file to the 1st channel
	Status = McSetParamStr (m_ChannelInstance3, MC_CamFile, EURESYS_SAMPLE_PROGRAM_CAM_FILENAME3);
	if (Status != MC_OK) 
	{
		sprintf_s (pText, "Error: McSetParamStr MC_CamFile %s failed.", EURESYS_SAMPLE_PROGRAM_CAM_FILENAME3);
		ErrorDisplay(pText, Status);
		return FALSE;
	}

	// Associate a camera file to the 1st channel
	Status = McSetParamStr (m_ChannelInstance4, MC_CamFile, EURESYS_SAMPLE_PROGRAM_CAM_FILENAME4);
	if (Status != MC_OK) 
	{
		sprintf_s (pText, "Error: McSetParamStr MC_CamFile %s failed.", EURESYS_SAMPLE_PROGRAM_CAM_FILENAME4);
		ErrorDisplay(pText, Status);
		return FALSE;
	}

	// Associate a Alpha board with the channel 1
	Status = McSetParamInt (m_ChannelInstance3, MC_DriverIndex, 1);
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: McSetParamInt MC_DriverIndex failed.", Status);
		return FALSE;
	}

	Status = McSetParamInt (m_ChannelInstance4, MC_DriverIndex, 1);
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: McSetParamInt MC_DriverIndex failed.", Status);
		return FALSE;
	}


	// Register callback for channel 1
	Status = McRegisterCallback (m_ChannelInstance3, GlobalCallbackFunction3, this);
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: McRegisterCallback failed.", Status);
		return FALSE;
	}

	// Register callback for channel 1
	Status = McRegisterCallback (m_ChannelInstance4, GlobalCallbackFunction4, this);
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: McRegisterCallback failed.", Status);
		return FALSE;
	}

	// Enable event channel 1
	Status = McSetParamInt(m_ChannelInstance3, MC_SignalEnable + MC_SIG_SURFACE_FILLED, MC_SignalEnable_ON);
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: McSetParamInt MC_SIG_SURFACE_FILLED failed.", Status);
		return FALSE;
	}

	// Enable event channel 1
	Status = McSetParamInt(m_ChannelInstance4, MC_SignalEnable + MC_SIG_SURFACE_FILLED, MC_SignalEnable_ON);
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: McSetParamInt MC_SIG_SURFACE_FILLED failed.", Status);
		return FALSE;
	}

	// Retrieve image parameters Channel 1
	Status = McGetParamInt(m_ChannelInstance3, MC_ImageSizeY, &m_ImageSizeY3);
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: McGetParamInt MC_ImageSizeY failed.", Status);
		return FALSE;
	}

	// Retrieve image parameters Channel 1
	Status = McGetParamInt(m_ChannelInstance4, MC_ImageSizeY, &m_ImageSizeY4);
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: McGetParamInt MC_ImageSizeY failed.", Status);
		return FALSE;
	}


	Status = McGetParamInt(m_ChannelInstance3, MC_ImageSizeX, &m_ImageSizeX3);
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: McGetParamInt MC_ImageSizeX failed.", Status);
		return FALSE;
	}

	Status = McGetParamInt(m_ChannelInstance4, MC_ImageSizeX, &m_ImageSizeX4);
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: McGetParamInt MC_ImageSizeX failed.", Status);
		return FALSE;
	}

	// Create an image buffer for channel 1
	INT32 imageSize ;
	int i ;
	imageSize = m_ImageSizeY3 * m_ImageSizeX3 * 1;
	
	for (i=0; i< NBR_SURFACE; i++)
	{
		m_ImageBuffer3[i] = (PUINT8)VirtualAlloc(NULL, imageSize, MEM_COMMIT, PAGE_READWRITE);
		if (m_ImageBuffer3[i] == NULL) 
		{
			ErrorDisplay("Error: Cannot allocate image buffer.", 0);
			return FALSE;
		}
	

		// Create a surface for channel 1
		Status = McCreate (MC_DEFAULT_SURFACE_HANDLE, &m_SurfaceInstance3[i]);
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: McCreate Surface failed.", Status);
			return FALSE;
		}

		// Set surface parameters
		Status = McSetParamInt(m_SurfaceInstance3[i], MC_SurfaceSize, imageSize);
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: Cannot set surface size.", Status);
			return FALSE;
		}

		Status = McSetParamInt(m_SurfaceInstance3[i], MC_SurfacePitch, m_ImageSizeX3 * m_PixelSize);
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: Cannot set surface pitch.", Status);
			return FALSE;
		}	
		Status = McSetParamInt(m_SurfaceInstance3[i], MC_SurfaceAddr, (INT32)m_ImageBuffer3[i]);
		if (Status != MC_OK) 
		{	
			ErrorDisplay("Error: Cannot set surface buffer.", Status);
			return FALSE;
		}
		// Surface Context Information
		Status = McSetParamInt(m_SurfaceInstance3[i], MC_SurfaceContext, (INT32)m_ImageBuffer3[i]);
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: Cannot set surface context information.", Status);
			return FALSE;
		}

		// Associate surface with channel
		Status = McSetParamInst(m_ChannelInstance3, MC_Cluster+i, m_SurfaceInstance3[i]);
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: Cannot add surface to cluster", Status);
			return FALSE;
		}
	}
	
	imageSize = m_ImageSizeY4 * m_ImageSizeX4 * 1;
	
	for (i=0; i< NBR_SURFACE; i++)
	{
		m_ImageBuffer4[i] = (PUINT8)VirtualAlloc(NULL, imageSize, MEM_COMMIT, PAGE_READWRITE);
		if (m_ImageBuffer4[i] == NULL) 
		{
			ErrorDisplay("Error: Cannot allocate image buffer.", 0);
			return FALSE;
		}
	

		// Create a surface for channel 1
		Status = McCreate (MC_DEFAULT_SURFACE_HANDLE, &m_SurfaceInstance4[i]);
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: McCreate Surface failed.", Status);
			return FALSE;
		}

		// Set surface parameters
		Status = McSetParamInt(m_SurfaceInstance4[i], MC_SurfaceSize, imageSize);
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: Cannot set surface size.", Status);
			return FALSE;
		}

		Status = McSetParamInt(m_SurfaceInstance4[i], MC_SurfacePitch, m_ImageSizeX4 * 1);
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: Cannot set surface pitch.", Status);
			return FALSE;
		}	
		Status = McSetParamInt(m_SurfaceInstance4[i], MC_SurfaceAddr, (INT32)m_ImageBuffer4[i]);
		if (Status != MC_OK) 
		{	
			ErrorDisplay("Error: Cannot set surface buffer.", Status);
			return FALSE;
		}
		// Surface Context Information
		Status = McSetParamInt(m_SurfaceInstance4[i], MC_SurfaceContext, (INT32)m_ImageBuffer4[i]);
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: Cannot set surface context information.", Status);
			return FALSE;
		}

		// Associate surface with channel
		Status = McSetParamInst(m_ChannelInstance4, MC_Cluster+i, m_SurfaceInstance4[i]);
		if (Status != MC_OK) 
		{
			ErrorDisplay("Error: Cannot add surface to cluster", Status);
			return FALSE;
		}
	}
	
	

	// Set Channel 1 to Idle state
	Status = McSetParamInt (m_ChannelInstance3, MC_ChannelState, MC_ChannelState_IDLE); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot put channel in IDLE state.", Status);
		return FALSE;
	}

	// Set Channel 1 to Idle state
	Status = McSetParamInt (m_ChannelInstance4, MC_ChannelState, MC_ChannelState_IDLE); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot put channel in IDLE state.", Status);
		return FALSE;
	}

	// Set TrigMode
	Status = McSetParamInt (m_ChannelInstance3, MC_TrigMode, MC_TrigMode_COMBINED); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot Set TrigMode.", Status);
		return FALSE;
	}


	// Set TrigMode
	Status = McSetParamInt (m_ChannelInstance4, MC_TrigMode, MC_TrigMode_COMBINED); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot Set TrigMode.", Status);
		return FALSE;
	}

	
	// Set Exposure
	Status = McSetParamInt (m_ChannelInstance3, MC_Expose_us, EURESYS_SAMPLE_PROGRAM_EXPOSURE3); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot Set Expose_us.", Status);
		return FALSE;
	}

		// Set Exposure
	Status = McSetParamInt (m_ChannelInstance4, MC_Expose_us, EURESYS_SAMPLE_PROGRAM_EXPOSURE4); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot Set Expose_us.", Status);
		return FALSE;
	}

    // Enable image acquisitions
	Status = McStartAcq();
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: McStartAcq failed.", Status);
		return FALSE;
	}
	
	McSetParamInt( m_ChannelInstance3, MC_ChannelState, MC_ChannelState_ACTIVE );
	McSetParamInt( m_ChannelInstance3, MC_Offset, 0    );

	//McSetParamInt( m_ChannelInstance4, MC_ChannelState, MC_ChannelState_ACTIVE );
	//McSetParamInt( m_ChannelInstance4, MC_Offset, 0    );
	*/

    return TRUE ;
}



//Gobal CallBack 함수 호출  
void ALPHA::InternalImageRead(int cam)
{
	switch(cam)
	{
	   case 0:    // Outlet Channel Active
		   if(!bNoBoard || (Insp1.GetOperationMode() == LIVEMODE))   
		   {
			   Sleep(20);
			   McSetParamInt(m_ChannelInstance1, MC_ChannelState, MC_ChannelState_IDLE); 
			   McSetParamInt(m_ChannelInstance1, MC_GrabCount, 1); 
			   McSetParamInt(m_ChannelInstance1, MC_ChannelState, MC_ChannelState_ACTIVE); 
			   McSetParamInt(m_ChannelInstance1, MC_SoftTrig, 1);
		   }
		   else    //No Board(Virtual Auto Mode)
		   {
			   if(pFrame1->AutoProc.GetFinAutoMode())    //Auto Mode 이면 
			   {
				   VirtualMultiCallBack1();    //Virtual 함수 호출 
			   }
			   else
			   {
				   Insp1.InspProcVis();
			   }
		   }
		   break;
		   
		   
	   case 1:    // Inlet Channel Active
		   if(!bNoBoard || (Insp2.GetOperationMode() == LIVEMODE))
		   {
			   Sleep(20);
			   McSetParamInt(m_ChannelInstance2, MC_ChannelState, MC_ChannelState_IDLE); 
			   McSetParamInt(m_ChannelInstance2, MC_GrabCount, 1); 
			   McSetParamInt(m_ChannelInstance2, MC_ChannelState, MC_ChannelState_ACTIVE); 
			   McSetParamInt(m_ChannelInstance2, MC_SoftTrig, 1);   
		   }
		   else
		   {
			   if(pFrame1->AutoProc.GetPreAutoMode())
			   {				   
				   VirtualMultiCallBack2();		  
			   }
			   else  
			   {
				   Insp2.InspProcVis();
			   }
		   }
		   break;
		   
	   case 3:
		   break;
		   
	   default:
		   break;
		   
	}
	
}


void ALPHA::Grab(int cam,int OperationMode)
{
	switch(cam)
	{
    case MARK:
		Insp1.SetOperationMode(OperationMode);
		break;
		
	case INLET:
		Insp2.SetOperationMode(OperationMode);
		break;
		
	default:
		break;
		
	}
	
	InternalImageRead(cam);
}


BOOL ALPHA::Vision1ArmStatus()
{
	if(bNoBoard)    
		return false;

	MCSTATUS Status ;

	// Set Channel 1 to Idle state
	Status = McSetParamInt (m_ChannelInstance1, MC_ChannelState, MC_ChannelState_IDLE); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot put channel 1 in IDLE state.", Status);
		return FALSE;
	}
	// Set Channel 1 to Idle state
	Status = McSetParamInt (m_ChannelInstance1, MC_ChannelState, MC_ChannelState_READY); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot put channel 1 in IDLE state.", Status);
		return FALSE;
	}
	
	Status = McSetParamInt (m_ChannelInstance1, MC_GrabCount, 1);
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot set GrabCount.", Status);
		return FALSE;
	}

	Status = McSetParamInt (m_ChannelInstance1, MC_ChannelState, MC_ChannelState_ACTIVE); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot put channel 1 in ACTIVE state.", Status);
			return FALSE;
	}

	return TRUE;
}


BOOL ALPHA::Vision2ArmStatus()
{
	if(bNoBoard)    return false;

	MCSTATUS Status ;

	// Set Channel 1 to Idle state
	Status = McSetParamInt (m_ChannelInstance2, MC_ChannelState, MC_ChannelState_IDLE); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot put channel 2 in IDLE state.", Status);
		return FALSE;
	}
	// Set Channel 1 to Idle state
	Status = McSetParamInt (m_ChannelInstance2, MC_ChannelState, MC_ChannelState_READY); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot put channel 2 in IDLE state.", Status);
		return FALSE;
	}
	
	Status = McSetParamInt (m_ChannelInstance2, MC_GrabCount, 1); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot set GrabCount.", Status);
		return FALSE;
	}

	Status = McSetParamInt (m_ChannelInstance2, MC_ChannelState, MC_ChannelState_ACTIVE); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot put channel 2 in ACTIVE state.", Status);
			return FALSE;
	}

	return TRUE;
}


bool ALPHA::Vision3ArmStatus()
{
	/*
	if(bNoBoard)    return false;

	MCSTATUS Status ;
	// Set Channel 1 to Idle state
	Status = McSetParamInt (m_ChannelInstance3, MC_ChannelState, MC_ChannelState_IDLE); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot put channel 3 in IDLE state.", Status);
		return FALSE;
	}
	// Set Channel 1 to Idle state
	Status = McSetParamInt (m_ChannelInstance3, MC_ChannelState, MC_ChannelState_READY); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot put channel 3 in IDLE state.", Status);
		return FALSE;
	}
	
	Status = McSetParamInt (m_ChannelInstance3, MC_GrabCount, 1); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot set GrabCount.", Status);
		return FALSE;
	}

	Status = McSetParamInt (m_ChannelInstance3, MC_ChannelState, MC_ChannelState_ACTIVE); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot put channel 3 in ACTIVE state.", Status);
			return FALSE;
	}

  */
	
	return true;
}


bool ALPHA::Vision4ArmStatus()
{
	/*
	if(bNoBoard)    return false;

	MCSTATUS Status ;
	// Set Channel 1 to Idle state
	Status = McSetParamInt (m_ChannelInstance4, MC_ChannelState, MC_ChannelState_IDLE); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot put channel 4 in IDLE state.", Status);
		return FALSE;
	}
	// Set Channel 1 to Idle state
	Status = McSetParamInt (m_ChannelInstance4, MC_ChannelState, MC_ChannelState_READY); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot put channel 4 in IDLE state.", Status);
		return FALSE;
	}
	
	Status = McSetParamInt (m_ChannelInstance4, MC_GrabCount, 1); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot set GrabCount.", Status);
		return FALSE;
	}

	Status = McSetParamInt (m_ChannelInstance4, MC_ChannelState, MC_ChannelState_ACTIVE); 
	if (Status != MC_OK) 
	{
		ErrorDisplay("Error: Cannot put channel 4 in ACTIVE state.", Status);
			return FALSE;
	}

    */

	return true;
}


void ALPHA::MilInitial()
{
    /*MappAlloc(M_DEFAULT, &MilApplication); //또는 MappAlloc(M_QUIET, &MilApplication)
	MsysAlloc(M_SYSTEM_VGA, M_DEV0, M_COMPLETE, &MilSystem1);//현재 보드가 Meteor2다
	MsysAlloc(M_SYSTEM_VGA, M_DEV1, M_COMPLETE, &MilSystem2);//현재 보드가 Meteor2다
	MbufAlloc2d(MilSystem1, IMAGE_X_SIZE1,IMAGE_Y_SIZE1, 8L+M_UNSIGNED, M_IMAGE+M_PROC, &MilModelImage1);
	MbufAlloc2d(MilSystem1, IMAGE_X_SIZE1,IMAGE_Y_SIZE1, 8L+M_UNSIGNED, M_IMAGE+M_PROC, &MilTargetImage1);
	MbufAlloc2d(MilSystem2, IMAGE_X_SIZE3,IMAGE_Y_SIZE3, 8L+M_UNSIGNED, M_IMAGE+M_PROC, &MilModelImage2);
	MbufAlloc2d(MilSystem2, IMAGE_X_SIZE3,IMAGE_Y_SIZE3, 8L+M_UNSIGNED, M_IMAGE+M_PROC, &MilTargetImage2);
	MappControl(M_ERROR,M_PRINT_DISABLE);*/
}

void ALPHA::SetExposerVal(int Cam, int ExpoVal)
{

	
}

void ALPHA::SetExposure(int Cam, int Type)
{
/*   if(Cam==0)
   {
		if(Type==FSMALLQCEXP)
			McSetParamInt (m_ChannelInstance1,MC_Expose_us, 62);
		else if(Type==FBIGQCEXP)
            McSetParamInt (m_ChannelInstance1,MC_Expose_us, 1300);
	}
	if(Cam==2)
	{
		if(Type==RSMALLQCEXP)
			McSetParamInt (m_ChannelInstance3, MC_Expose_us,62);
		else if(Type==RBIGQCEXP)
            McSetParamInt (m_ChannelInstance3, MC_Expose_us,1200);
	}
*/


}

void ALPHA::FreeBoardMemory()
{
	MCSTATUS Status ;

	SetProfDbl("C:\\HitvWork\\Exposure.ini","CAM0EXP",Cam0Exposure,10,"Cam0Exp");
	SetProfDbl("C:\\HitvWork\\Exposure.ini","CAM1EXP",Cam1Exposure,10,"Cam1Exp");

	
	SetProfDbl("C:\\HitvWork\\IProv.ini","OFFSET",Cam0Offset,10,"Offset");
	SetProfDbl("C:\\HitvWork\\IProv.ini","GAIN",Cam0Gain,10,"Gain");

	SetProfDbl("C:\\HitvWork\\IProv.ini","OFFSET1",Cam1Offset,10,"Offset1");
	SetProfDbl("C:\\HitvWork\\IProv.ini","GAIN1",Cam1Gain,10,"Gain1");



	Status = McStopAcq();
	if (Status != MC_OK) 
		ErrorDisplay("Error: McStartAcq failed.", Status);


	// Delete Channel Instance 1
	// Delete Channel Instance 2
	
	// Delete Channel Instance 3
	
	
	// Delete Channel Instance 4
	
	// Delete Channel Instance 5
	
	if (m_ChannelInstance1)
	{
		Status = McDelete (m_ChannelInstance1);
		//if (Status != MC_OK) 
		
		//	ErrorDisplay("Error: McDelete m_ChannelInstance1 failed.", Status);

	}
	
	if (m_ChannelInstance2)
	{
		Status = McDelete (m_ChannelInstance2);
		//if (Status != MC_OK) 
		
		//	ErrorDisplay("Error: McDelete m_ChannelInstance1 failed.", Status);

	}

	//if (m_ChannelInstance3)
	//{
	//	Status = McDelete (m_ChannelInstance3);
		//if (Status != MC_OK) 
		
	//	//	ErrorDisplay("Error: McDelete m_ChannelInstance1 failed.", Status);

	//}

	/*if (m_ChannelInstance4)
	//{
		Status = McDelete (m_ChannelInstance4);
		//if (Status != MC_OK) 
		
		//	ErrorDisplay("Error: McDelete m_ChannelInstance1 failed.", Status);

	}*/


	int i;
	for (i=0; i< NBR_SURFACE ; i++)
	{

	// Channel 1
		// Delete Surface Instance
		if (m_SurfaceInstance1[i])
		{
			Status = McDelete(m_SurfaceInstance1[i]);
			if (Status != MC_OK) 
				ErrorDisplay("Error: McDelete m_SurfaceInstance1 failed.", Status);
		}

		// Free allocated memory
		if (m_ImageBuffer1[i]) 
			VirtualFree(m_ImageBuffer1[i], 0, MEM_RELEASE);


	   if (m_SurfaceInstance2[i])
		{
			Status = McDelete(m_SurfaceInstance2[i]);
			if (Status != MC_OK) 
				ErrorDisplay("Error: McDelete m_SurfaceInstance1 failed.", Status);
		}

		// Free allocated memory
		if (m_ImageBuffer2[i]) 
			VirtualFree(m_ImageBuffer2[i], 0, MEM_RELEASE);

	   //if (m_SurfaceInstance3[i])
		//{
		//	Status = McDelete(m_SurfaceInstance3[i]);
		//	if (Status != MC_OK) 
		//		ErrorDisplay("Error: McDelete m_SurfaceInstance1 failed.", Status);
		//}

		// Free allocated memory
		//if (m_ImageBuffer3[i]) 
		//	VirtualFree(m_ImageBuffer3[i], 0, MEM_RELEASE);


	   //if (m_SurfaceInstance4[i])
		//{
		//	Status = McDelete(m_SurfaceInstance4[i]);
		//	if (Status != MC_OK) 
		//		ErrorDisplay("Error: McDelete m_SurfaceInstance1 failed.", Status);
		//}

		// Free allocated memory
		//if (m_ImageBuffer4[i]) 
		//	VirtualFree(m_ImageBuffer4[i], 0, MEM_RELEASE);


	}


	// Terminate communication with the driver
	Status = McCloseDriver ();
	if ( Status != MC_OK )
		ErrorDisplay("Error: McCloseDriver failed.", Status);


}


void ALPHA::SetTriggerMode(bool bIsHard)
{
	if(bIsHard)
	{
	 McSetParamInt (m_ChannelInstance1, MC_TrigMode, MC_TrigMode_HARD ); 
	 McSetParamInt (m_ChannelInstance2, MC_TrigMode, MC_TrigMode_HARD ); 
//	 McSetParamInt (m_ChannelInstance3, MC_TrigMode, MC_TrigMode_HARD ); 
//	 McSetParamInt (m_ChannelInstance4, MC_TrigMode, MC_TrigMode_HARD ); 
	}

	else
	{
     McSetParamInt (m_ChannelInstance1, MC_TrigMode, MC_TrigMode_SOFT ); 
	 McSetParamInt (m_ChannelInstance2, MC_TrigMode, MC_TrigMode_SOFT ); 
//	 McSetParamInt (m_ChannelInstance3, MC_TrigMode, MC_TrigMode_SOFT ); 
//	 McSetParamInt (m_ChannelInstance4, MC_TrigMode, MC_TrigMode_SOFT ); 
	}
}

void ALPHA::Cam0HardTrigWaitReady()
{
	McSetParamInt (m_ChannelInstance1, MC_ChannelState, MC_ChannelState_IDLE); 
	McSetParamInt (m_ChannelInstance1, MC_GrabCount, 1); 
	McSetParamInt (m_ChannelInstance1, MC_ChannelState, MC_ChannelState_ACTIVE); 
	//McSetParamInt(m_ChannelInstance1,MC_SoftTrig,1);//
}

void ALPHA::Cam1HardTrigWaitReady()
{
	McSetParamInt (m_ChannelInstance2, MC_ChannelState, MC_ChannelState_IDLE); 
	McSetParamInt (m_ChannelInstance2, MC_GrabCount, 1); 
	McSetParamInt (m_ChannelInstance2, MC_ChannelState, MC_ChannelState_ACTIVE); 
	//McSetParamInt(m_ChannelInstance1,MC_SoftTrig,1);//
}

void ALPHA::Cam2HardTrigWaitReady()
{
	/*
	McSetParamInt (m_ChannelInstance3, MC_ChannelState, MC_ChannelState_IDLE); 
	McSetParamInt (m_ChannelInstance3, MC_GrabCount, 1); 
	McSetParamInt (m_ChannelInstance3, MC_ChannelState, MC_ChannelState_ACTIVE); 
	*/
	//McSetParamInt(m_ChannelInstance3,MC_SoftTrig,1);//
}

void ALPHA::Cam3HardTrigWaitReady()
{
	/*
	McSetParamInt (m_ChannelInstance4, MC_ChannelState, MC_ChannelState_IDLE); 
	McSetParamInt (m_ChannelInstance4, MC_GrabCount, 1); 
	McSetParamInt (m_ChannelInstance4, MC_ChannelState, MC_ChannelState_ACTIVE); 
	*/
	//McSetParamInt(m_ChannelInstance1,MC_SoftTrig,1);//
}


void ALPHA::AllSystemGrab()
{
	if(bNoBoard)   return;
	
	Grab(0,-1);
	Grab(1,-1);
	
	//Grab(3,-1);
}



void ALPHA::SetOrgOffsetVal(int Cam)
{
	/*
    if(Cam == 0)
		McSetParamInt( m_ChannelInstance2,MC_Offset,0);
	else if(Cam == 1)
		McSetParamInt( m_ChannelInstance4,MC_Offset,0);
	*/
}


void ALPHA::SetOffsetValue(int Cam,int OffsetValue)
{
    if(Cam == 0)
	{
		McSetParamInt( m_ChannelInstance1, MC_Offset, OffsetValue);
	}
	else if(Cam == 1)
	{
		McSetParamInt( m_ChannelInstance2, MC_Offset, OffsetValue);
	}
}


void ALPHA::TriggerSet()
{
/*	
	DOMINOSTATUS DomStatus;
	
    //POSITION pos ;
    //pos = GetFirstViewPosition();
	//CMarktiView *pView=(CMarktiView*)GetNextView(pos);

	m_TriggerInfo00.validFlags = DOMINO_TS_TIMING_VALID | DOMINO_TS_BUFFER_VALID |
		DOMINO_TS_SYNC_VALID | DOMINO_TS_VIDEO_VALID;
	m_TriggerInfo00.hTiming = m_hTiming;
	m_TriggerInfo00.bufferIx = 0;
	m_TriggerInfo00.videoInput = 0;
	m_TriggerInfo00.syncInput = 0;
	//if(MarkPkg.IsRevImg)m_TriggerInfo00.acqFlags = DOMINO_ACQUIRE_TRANSFER|DOMINO_ACQUIRE_LUT;
	m_TriggerInfo00.acqFlags = DOMINO_ACQUIRE_TRANSFER ;
	m_TriggerInfo00.grabCount = 1;
	
	DomStatus = DominoSetChannel(m_hDomino, DOMINO_TRIGGER_IO1, DOMINO_TRIGGER_GOING_LOW,&m_TriggerInfo00);
	if (DomStatus != DOMINO_OK)
	{
		AfxMessageBox("Cannot set channel 0 of DOMINO #0");
	}
	// ------------------------------------------------------------------------
	// Domino: Define channel 0 (Domino 1 camera 3)
	// ------------------------------------------------------------------------
	

	DomStatus = DominoSetChannel(m_hDomino, DOMINO_TRIGGER_IO1, DOMINO_TRIGGER_GOING_LOW,&m_TriggerInfo00);
	if (DomStatus != DOMINO_OK)
	{
		AfxMessageBox("Cannot set channel 0 of DOMINO #0");
	}
	// ------------------------------------------------------------------------
	// Domino : Arm the Acquisition for DOMINO #1 
	// ------------------------------------------------------------------------
	DomStatus = DominoArmChannel (m_hDomino, DOMINO_TRIGGER_IO1);
	if (DomStatus != DOMINO_OK)
	{
		AfxMessageBox("Cannot arm channel 0 of DOMINO #0");
	}
*/
	
	
	
}


CPalette* ALPHA::SetPalette(CPalette* pPalette)
{
	// CG: This function was added by the Palette Support component

	// Call this function when the palette changes.  It will
	// realize the palette in the foreground to cause the screen
	// to repaint correctly.  All calls to CDC::SelectPalette in
	// painting code should select palettes in the background.

	CPalette* pOldPalette =m_pPalette;
	m_pPalette =pPalette;

	OnQueryNewPalette();
	
	return pOldPalette;
}



void ALPHA::CreateDisplayPalette()
{
//	UINT32 i;
	PLOGPALETTE logPalette;

	if( m_pPalette )
	{
		delete m_pPalette;
	}
	
	// Create the palette objects
	m_pPalette =new CPalette();
	
	// Create & fill a palette descriptor
	logPalette = (PLOGPALETTE)_alloca(sizeof(LOGPALETTE) + 256*sizeof(PALETTEENTRY));
	
	// Fill
	logPalette->palNumEntries = 256;
	logPalette->palVersion = 0x300;		// version number defined by Windows (must be 0x300)
	
	for (int i = 0 ; i < 256 ; i++) 
	{
		logPalette->palPalEntry[i].peRed = (BYTE)i;
		logPalette->palPalEntry[i].peGreen = (BYTE)i;
		logPalette->palPalEntry[i].peBlue = (BYTE)i;
		logPalette->palPalEntry[i].peFlags = NULL;
	}
	
	// Create the standard application palette
	m_pPalette->CreatePalette(logPalette);

}



CPalette* ALPHA::GetPalette()
{
	// ------------------------------------------------------------------------
	// Domino : Return the palette pointer 
	// ------------------------------------------------------------------------
	return m_pPalette;
}



void ALPHA::AutoModeCombineBuffer(int index)
{

}


//Outlet Image Combine Buffer  
void ALPHA::CombineBuffer()
{
    int WIDTH =0, HEIGHT =0;
	WIDTH  =IMAGE_X_SIZE1;
	HEIGHT =IMAGE_Y_SIZE1;
	

}

void ALPHA::BitmapInitial2()
{

  // ------------------------------------------------------------------------
  // Domino: Initialize Bitmap Info Header
  // ------------------------------------------------------------------------
    DWORD         dwBitmapInfoSize;
	DWORD         dwLoopI;
	UINT16       *pun16PalColorIndex;

	// Create bitmap info structure for a full frame image
	dwBitmapInfoSize = sizeof(BITMAPINFO) + 255 * sizeof(UINT16);
	m_pBitmapInfo2      = (BITMAPINFO *)new BYTE[dwBitmapInfoSize];

	m_pBitmapInfo2->bmiHeader.biSize          = sizeof(BITMAPINFOHEADER);
	m_pBitmapInfo2->bmiHeader.biPlanes        = 1;
	m_pBitmapInfo2->bmiHeader.biBitCount      = 8;
	m_pBitmapInfo2->bmiHeader.biCompression   = BI_RGB;
	m_pBitmapInfo2->bmiHeader.biXPelsPerMeter = 0;
	m_pBitmapInfo2->bmiHeader.biYPelsPerMeter = 0;
	m_pBitmapInfo2->bmiHeader.biClrUsed       = 0;
	m_pBitmapInfo2->bmiHeader.biClrImportant  = 0;

	pun16PalColorIndex = (UINT16*)&m_pBitmapInfo2->bmiColors[0];
	for (dwLoopI = 0 ; dwLoopI < 256 ; dwLoopI++)
    {
		pun16PalColorIndex[dwLoopI] = (UINT16)dwLoopI;
    }

	m_pBitmapInfo2->bmiHeader.biWidth     = IMAGE_X_SIZE2;
	m_pBitmapInfo2->bmiHeader.biHeight    = -(INT32)IMAGE_Y_SIZE2;
	m_pBitmapInfo2->bmiHeader.biSizeImage = IMAGE_X_SIZE2 * IMAGE_Y_SIZE2;
	//UpdateAllViews(NULL, 1);
}


void ALPHA::BitmapInitial3()
{
     // ------------------------------------------------------------------------
    // Domino: Initialize Bitmap Info Header
	// ------------------------------------------------------------------------
	/*
    DWORD         dwBitmapInfoSize;
	DWORD         dwLoopI;
	UINT16       *pun16PalColorIndex;

	// Create bitmap info structure for a full frame image
	dwBitmapInfoSize = sizeof(BITMAPINFO) + 255 * sizeof(UINT16);
	m_pBitmapInfo3      = (BITMAPINFO *)new BYTE[dwBitmapInfoSize];

	m_pBitmapInfo3->bmiHeader.biSize          = sizeof(BITMAPINFOHEADER);
	m_pBitmapInfo3->bmiHeader.biPlanes        = 1;
	m_pBitmapInfo3->bmiHeader.biBitCount      = 8;
	m_pBitmapInfo3->bmiHeader.biCompression   = BI_RGB;
	m_pBitmapInfo3->bmiHeader.biXPelsPerMeter = 0;
	m_pBitmapInfo3->bmiHeader.biYPelsPerMeter = 0;
	m_pBitmapInfo3->bmiHeader.biClrUsed       = 0;
	m_pBitmapInfo3->bmiHeader.biClrImportant  = 0;

	pun16PalColorIndex = (UINT16*)&m_pBitmapInfo3->bmiColors[0];
	for (dwLoopI = 0 ; dwLoopI < 256 ; dwLoopI++)
    {
		pun16PalColorIndex[dwLoopI] = (UINT16)dwLoopI;
    }

	m_pBitmapInfo3->bmiHeader.biWidth     = IMAGE_X_SIZE3;
	m_pBitmapInfo3->bmiHeader.biHeight    = -(INT32)IMAGE_Y_SIZE3;
	m_pBitmapInfo3->bmiHeader.biSizeImage = IMAGE_X_SIZE3 * IMAGE_Y_SIZE3;
	//UpdateAllViews(NULL, 1);
	*/
}


void ALPHA::BitmapInitial4()
{

	// ------------------------------------------------------------------------
	// Domino: Initialize Bitmap Info Header
	// ------------------------------------------------------------------------
	/*
    DWORD         dwBitmapInfoSize;
	DWORD         dwLoopI;
	UINT16       *pun16PalColorIndex;

	// Create bitmap info structure for a full frame image
	dwBitmapInfoSize = sizeof(BITMAPINFO) + 255 * sizeof(UINT16);
	m_pBitmapInfo4   = (BITMAPINFO *)new BYTE[dwBitmapInfoSize];

	m_pBitmapInfo4->bmiHeader.biSize          = sizeof(BITMAPINFOHEADER);
	m_pBitmapInfo4->bmiHeader.biPlanes        = 1;
	m_pBitmapInfo4->bmiHeader.biBitCount      = 8;
	m_pBitmapInfo4->bmiHeader.biCompression   = BI_RGB;
	m_pBitmapInfo4->bmiHeader.biXPelsPerMeter = 0;
	m_pBitmapInfo4->bmiHeader.biYPelsPerMeter = 0;
	m_pBitmapInfo4->bmiHeader.biClrUsed       = 0;
	m_pBitmapInfo4->bmiHeader.biClrImportant  = 0;

	pun16PalColorIndex = (UINT16*)&m_pBitmapInfo4->bmiColors[0];
	for (dwLoopI = 0 ; dwLoopI < 256 ; dwLoopI++)
    {
		pun16PalColorIndex[dwLoopI] = (UINT16)dwLoopI;
    }

	m_pBitmapInfo4->bmiHeader.biWidth     = IMAGE_X_SIZE4;
	m_pBitmapInfo4->bmiHeader.biHeight    = -(INT32)IMAGE_Y_SIZE4;
	m_pBitmapInfo4->bmiHeader.biSizeImage = IMAGE_X_SIZE4 * IMAGE_Y_SIZE4;
	//UpdateAllViews(NULL, 1);
	*/
}

