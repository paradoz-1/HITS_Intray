// Insp2.cpp : implementation file
//

#include "stdafx.h"
#include "HITS.h"
#include "Insp2.h"


#include "ResultValue.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CString str_BackUp;
extern int m_TestRun;
//#define _ERR_MSG


/////////////////////////////////////////////////////////////////////////////
// CInsp2

CInsp2::CInsp2()
{
	SaveInspNo =0;
	DryCnt      =0;
	InspShutNo  =0;
	GrabNo =0;
	RestoreTest =false;
	m_CntIn = 0;
	m_TestMode = FALSE;

	m_nPreEdgeNgNum = 0;
	ch_x = 0;
	ch_y = 0;
	ch_left = 0;
	ch_top = 0;
	ch_right = 0;
	ch_bottom = 0;
	In_EdgeRect.left = 0;
	In_EdgeRect.top = 0;
	In_EdgeRect.right = 0;
	In_EdgeRect.bottom = 0;

	ResShutNum = 0;

	for(int i=0; i<50; i++)
	{
		for(int j=0; j<10; j++)
		{
			Edge_left[i][j] = 0;
			Edge_top[i][j] = 0;
			Edge_right[i][j] = 0;
			Edge_bottom[i][j] = 0;

			In_EdgeRect_Res[i][j].left = 0;
			In_EdgeRect_Res[i][j].top = 0;
			In_EdgeRect_Res[i][j].right = 0;
			In_EdgeRect_Res[i][j].bottom = 0;
		}
	}

	CRect In_EdgeRect_Res[50][10]; //Edge Rect 저장 (RestoreTest용)

	bEmpChk = FALSE;
	nEmpCount = 0;
	bChkEmpNum = FALSE;
	bJobStart = FALSE;
	PreShutNum = 0;
	bPreEmpInsp = FALSE;
	nPreTrayInspNum = 0;
	bWithOutGrab = FALSE;
	m_nReject = 0;
}

CInsp2::~CInsp2()
{
//	AfxMessageBox("CInsp2");
	//delete[] bFlag;
}


BEGIN_MESSAGE_MAP(CInsp2, CInspMain)
	//{{AFX_MSG_MAP(CInsp2)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()



/////////////////////////////////////////////////////////////////////////////
// CInsp2 message handlers
void CInsp2::Init()
{

	//LoadingFont();
	//m_Ocr.LoadFont("C:\\HitvWork\\OCRFONT\\hitech.ocr");  
	//if(EFailure())
	//{
	//	AfxMessageBox( "FAILED LOADING OCR Font -> C:\\HitvWork\\OCRFONT\\hitech.ocr", MB_OK|MB_ICONSTOP );
	//}


	//m_eOcr.LoadFont("C:\\HitvWork\\OCRFONT\\hitech.ocr");
	//if(EFailure())
	//{
	//	AfxMessageBox( "FAILED LOADING OCR Font -> C:\\HitvWork\\OCRFONT\\hitech.ocr", MB_OK|MB_ICONSTOP );
	//}
	//LoadingFont();
	m_Ocr.LoadFont("C:\\HitvWork\\OCRFONT\\Hynix.ocr");

	
}

///////////////////////////////////////////////////////////////////////////////////////////////////
// [ Inlet "Manual" Inspection Process ]
//	 : Inlet ==> ID Check or OCR Inspection
// ==> AutoRun Process : CInsp2::InletInspection(int HorGrabNo, int VerGrabNo)
///////////////////////////////////////////////////////////////////////////////////////////////////
void CInsp2::InspProcVis()
{
	int PkgCol		 = theApp.MarkPkg.PkgCol;
	int PkgRow		 = theApp.MarkPkg.PkgRow;	
	int m_TrayColNum = theApp.MarkPkg.TrayColNum;
	int m_TrayRowNum = theApp.MarkPkg.TrayRowNum;	
	m_TestMode = TRUE;
	if(PkgCol<=0)  PkgCol=1;
	int HorGrabNum	 = m_TrayColNum/PkgCol;
	if( m_TrayColNum%PkgCol )
		HorGrabNum += 1;
	if(PkgRow<=0)  PkgRow=1;
	int VerGrabNum	 = m_TrayRowNum/PkgRow;
	if( m_TrayRowNum%PkgRow )
		VerGrabNum += 1;
	bool bError1, bError2;
	bError1 = false;
	bError2 = false;
	pImgScrnView2->GraphicReset();
	if( GetOperationMode() == LIVEMODE )
	{			
		pFrame1->TeachProc.Cam1FlagInitial();		
        pImgScrnView2->ImageUpdate();
		pImgScrnView2->Invalidate(false);
		if(pFrame1->bABoard)
		{
			  pFrame1->Board.InternalImageRead(1);
		}
		else
		{
			   pFrame1->MBoard.InternalImageRead(1);	
		}			
	}	
	else if( (GetOperationMode() == TESTMODE) || (GetOperationMode() == CONTINUTESTMODE) )//test mode
	{		
		int stime2 = timeGetTime();

		pImgScrnView2->GraphicReset();
		pImgScrnView2->Invalidate(false);
 		pFrame1->TeachProc.Cam1FlagInitial();
		pImgScrnView2->ImageUpdate();

		//// 1. Image Copy From Image Buffer
		if(pFrame1->bABoard)
		{
			memcpy(InspRealImg,pFrame1->Board.InspImg2,IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
			memcpy(InspRealImg3,pFrame1->Board.InspImg2,IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)	// Run Mark Inspection
			{
				memcpy(InspRealImg,pFrame1->MBoard.InspImg2,IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
				memcpy(InspRealImg3,pFrame1->MBoard.InspImg3,IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
			}
			else	// Pre Edge Inspection
			{
				memcpy(InspRealImg,pFrame1->MBoard.InspImg2,IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
				memcpy(InspRealImg3,pFrame1->MBoard.InspImg3,IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
			}
		}

		pFrame1->EFind.ImageTransfer(1, IMAGE_X_SIZE2, IMAGE_Y_SIZE2, InspRealImg);
		pFrame1->EFind.ImageTransfer(3, IMAGE_X_SIZE2, IMAGE_Y_SIZE2, InspRealImg3);

		IMG_INFO ImgInfo;
		ImgInfo.ImgSizeX = IMAGE_X_SIZE2;
		ImgInfo.ImgSizeY = IMAGE_Y_SIZE2;
		ImgInfo.pImgData = (BYTE*)malloc(ImgInfo.ImgSizeX*ImgInfo.ImgSizeY);
		if(pFrame1->bABoard)
		{
			memcpy(ImgInfo.pImgData, pFrame1->Board.InspImg2, ImgInfo.ImgSizeX*ImgInfo.ImgSizeY);	
		}
		else
		{
			memcpy(ImgInfo.pImgData, pFrame1->MBoard.InspImg2, ImgInfo.ImgSizeX*ImgInfo.ImgSizeY);
		}
		
		int SeaChX = 0;
		int SeaChY = 0;
		int nError = 0;
		int PitchX,PitchY;
		int sx, sy, dx, dy;
		
		PitchX = theApp.MarkPkg.InPkgPitchX;
		PitchY = theApp.MarkPkg.InPkgPitchY;
		int PkgRow, PkgCol;

		PkgRow = theApp.MarkPkg.PkgRow;
		PkgCol = theApp.MarkPkg.PkgCol;

		int nDispX = 0, nDispY = 0;

		BOOL bPreEdgeInsp = FALSE;
		for(int col = 0; col < PkgRow; col++)
		{
			for(int row = 0; row < PkgCol; row++)
			{			
				BOOL bResult = TRUE;
				nDispX = theApp.MarkPkg.InUnitPitchTrack.left +(PitchX*col);
				nDispY = theApp.MarkPkg.InUnitPitchTrack.top +(PitchY*row)-35;
				//----------------------------Empty Pocket 검사 JW--------------------------------------
				if( (pFrame1->AutoTeachDlg.m_bPreEdge==FALSE) && (theApp.MarkPkg.bChkPreEmp == TRUE) )
				{
					BOOL bEmptyPocket = EmptyPocketInspection(col, row);

					if(bEmptyPocket)
					{
						nError++;
						pImgScrnView2->TextOut( nDispX, nDispY, "NG", F_LIGHTRED, F_LIGHTRED, 30);	
						continue;
					}
				}
				//-----------------------------Edge Aling 검사--------------------------------------------
				if( (theApp.MarkPkg.bChkPreEdge == TRUE) && 
					( (bWithOutGrab == FALSE)||(RestoreTest == TRUE)|| (pFrame1->AutoTeachDlg.m_bPreEdge == TRUE) ) )	//170216 , add
				{
					bPreEdgeInsp = InspPreEdge(col,row,0,0);

					if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
					{
						continue;
					}
					if(bPreEdgeInsp == FALSE)
					{
						nError++;
						pImgScrnView2->TextOut( nDispX, nDispY, "NG", F_LIGHTRED, F_LIGHTRED, 30);	
						continue;
					}
				}

				if((pFrame1->AutoTeachDlg.m_bPreEdge==FALSE) && (theApp.MarkPkg.bChkPreUnitID == TRUE))
				{
					if(!InspUnitID(col, row, 0, 0))
					{
						nError++;
						pImgScrnView2->TextOut( nDispX, nDispY, "NG", F_LIGHTRED, F_LIGHTRED, 30);	
						continue;
					}
				}

				///////////////////////////////////////////////////////////////////////////////////
				if( theApp.MarkPkg.ChkPin1Insp ) 
				{
					////////////// Rotate와 관계 없이 같은 col*row 검사 /////////// 230223

// 					if( theApp.MarkPkg.RotateImage != 0 )
// 					{
// 						sx =  theApp.MarkPkg.IdAreaTrack.left	  + (PitchX*col) - SeaChX;
// 						sy =  theApp.MarkPkg.IdAreaTrack.top	  + (PitchY*row) - SeaChY;
// 						dx =  theApp.MarkPkg.IdAreaTrack.Width()  + (SeaChX*2);
// 						dy =  theApp.MarkPkg.IdAreaTrack.Height() + (SeaChY*2);
// 					}
// 					else
// 					{
// 						sx =  theApp.MarkPkg.IdAreaTrack.left	  + (PitchX*row) - SeaChX;
// 						sy =  theApp.MarkPkg.IdAreaTrack.top	  + (PitchY*col) - SeaChY;
// 						dx =  theApp.MarkPkg.IdAreaTrack.Width()  + (SeaChX*2);
// 						dy =  theApp.MarkPkg.IdAreaTrack.Height() + (SeaChY*2);
// 					}
// 
// 					nDispX = theApp.MarkPkg.InUnitPitchTrack.left +(PitchX*col);
// 					nDispY = theApp.MarkPkg.InUnitPitchTrack.top +(PitchX*row) - 35;

					//////////////////////////////////////////////////////////////////////////////

					sx =  theApp.MarkPkg.IdAreaTrack.left	  + (PitchX*col) - SeaChX;
					sy =  theApp.MarkPkg.IdAreaTrack.top	  + (PitchY*row) - SeaChY;
					dx =  theApp.MarkPkg.IdAreaTrack.Width()  + (SeaChX*2);
					dy =  theApp.MarkPkg.IdAreaTrack.Height() + (SeaChY*2);

					nDispX = theApp.MarkPkg.InUnitPitchTrack.left +(PitchX*col);
					nDispY = theApp.MarkPkg.InUnitPitchTrack.top +(PitchX*row) - 35;

					if( !InspId( sx, sy, dx, dy) ) 
					{
						nError++;
						bResult = FALSE;
					}
					else
					{
						bResult = TRUE;
						if(theApp.MarkPkg.bChkInMark)
						{
							if(!InspInMark(col,row,SeaChX,SeaChY))
							{
								nError++;
								bResult = FALSE;
							}
						}
					}
					
					char buf[100];
					memset(buf, 0x00, sizeof(buf));
					sprintf_s(buf,"%.2f", pFrame1->EFind.ResultScore[1][0]);
					pImgScrnView2->TextOut( sx-theApp.MarkPkg.InPkgRangeX-70, sy+30, buf, F_LIGHTRED, F_LIGHTRED, 10, true);

				}
				else
				{		
					InspDevNum = -111; // Manual Mode
					//if( theApp.MarkPkg.RotateImage != 0 )
					//{
					//	sx =  theApp.MarkPkg.OcrAreaTrack.left	   + (PitchX*col) - SeaChX*2;
					//	sy =  theApp.MarkPkg.OcrAreaTrack.top	   + (PitchY*row) - SeaChY*2;
					//	dx =  theApp.MarkPkg.OcrAreaTrack.Width()  + (SeaChX*4);
					//	dy =  theApp.MarkPkg.OcrAreaTrack.Height() + (SeaChY*4);
					//}
					//else
					//{
					//	sx =  theApp.MarkPkg.OcrAreaTrack.left	   + (PitchX*row) - SeaChX*2;
					//	sy =  theApp.MarkPkg.OcrAreaTrack.top	   + (PitchY*col) - SeaChY*2;
					//	dx =  theApp.MarkPkg.OcrAreaTrack.Width()  + (SeaChX*4);
					//	dy =  theApp.MarkPkg.OcrAreaTrack.Height() + (SeaChY*4);		
					//}
	
					//nDispX = theApp.MarkPkg.InUnitPitchTrack.left +(PitchX*row);
					//nDispY = theApp.MarkPkg.InUnitPitchTrack.top +(PitchX*col) - 35;

					//if( !InspOcrTJ(false, &ImgInfo, sx, sy, dx, dy) ) 
					//CRect rcRoi;
					//rcRoi.left = sx;
					//rcRoi.top = sy;
					//rcRoi.right = sx + dx;
					//rcRoi.bottom = sy + dy;
					
					//if( !InspectOcrInArea(rcRoi) )
					//{
					//		nError++; 
					//		bResult = FALSE;
					//}
					//else
					//{
					//	bResult = TRUE;
					//	if(theApp.MarkPkg.bChkInMark)
					//	{
					//		if(!InspInMark(col,row,SeaChX,SeaChY))
					//		{
					//			nError++;
					//			bResult = FALSE;
					//		}
					//	}
					//}
					if(	(RestoreTest == TRUE) || (bWithOutGrab == FALSE) )
						{
							sx =  theApp.MarkPkg.OcrAreaTrack.left	   + (PitchX*col) - SeaChX*2 + Edge_left[ResShutNum][col*2+row];
							sy =  theApp.MarkPkg.OcrAreaTrack.top	   + (PitchY*row) - SeaChY*2 + Edge_top[ResShutNum][col*2+row];
							dx =  theApp.MarkPkg.OcrAreaTrack.Width()  + (SeaChX*4);
							dy =  theApp.MarkPkg.OcrAreaTrack.Height() + (SeaChY*4);
						}
						else
						{
							sx =  theApp.MarkPkg.OcrAreaTrack.left	   + (PitchX*col) - SeaChX;
							sy =  theApp.MarkPkg.OcrAreaTrack.top	   + (PitchY*row) - SeaChY;
							dx =  theApp.MarkPkg.OcrAreaTrack.Width()  + (SeaChX*2);
							dy =  theApp.MarkPkg.OcrAreaTrack.Height() + (SeaChY*2);
						}
						

						// UmEung :: Manual Auto Teach Test
#ifdef _DEBUG
						//150924 , auto teach부분 
						if( pFrame1->AutoTeachDlg.m_ChkPreAutoTeach == TRUE  && theApp.MarkPkg.ChkPin1Insp == FALSE )
						{
							OutputDebugString("[PGM] AutoRunProc - InletAutoTeach()");
							InletAutoTeach(sx, sy, dx, dy);
						}
#endif
						//////////////////////////////////////////////////////////////////////////
						if( !InspOcrTJ(false, &ImgInfo, sx, sy, dx, dy) ) 
						{
								nError++; 
								bResult = FALSE;
						}
						else
						{
							if(theApp.MarkPkg.bChkInMark)
							{
								if(!InspInMark(col,row,SeaChX,SeaChY))
								{
									nError++;
									bResult = FALSE;
								}
							}
						}

				}
				///////////////////////////////////////////////////////////////////////////////////

				if( bResult )
					pImgScrnView2->TextOut( nDispX, nDispY, "OK", F_LIGHTGREEN, F_LIGHTGREEN, 30);	
				else
					pImgScrnView2->TextOut( nDispX, nDispY, "NG", F_LIGHTRED, F_LIGHTRED, 30);	

			}//for row
		}//for col
		
		int etime2 = timeGetTime();

		if( ImgInfo.pImgData != NULL ) {
			free(ImgInfo.pImgData);
			ImgInfo.pImgData = NULL;
		}
		
		
		CString procTime2;
		procTime2.Format("InspTime:%dms", etime2 - stime2);
		pImgScrnView2->pChildFrame->m_InfoBar.UpdateInfoMessage(procTime2);    //Display Inlet Inspection Time
   	    pImgScrnView2->InspTimeDisplay(etime2 - stime2);   

		
		if( nError > 0 )
			pImgScrnView2->ResultDraw(false);
		else
			pImgScrnView2->ResultDraw(true); 

		pImgScrnView2->ImageUpdate();	// DK
		pImgScrnView2->Invalidate(false);
		

		if( GetOperationMode() == CONTINUTESTMODE )
		{
			if(pFrame1->bABoard)
			{
				pFrame1->Board.InternalImageRead(1);	
			}
			else
			{
				pFrame1->MBoard.InternalImageRead(1);
			}

			
		}
		else
			SetOperationMode(-1);
	}
	else if( GetOperationMode() == TEACHMODE )
	{
		SetOperationMode(-1);
	
		pImgScrnView2->GraphicReset();
		pImgScrnView2->ImageUpdate();
		pImgScrnView2->Invalidate(false);
										
		if(pFrame1->bABoard)
		{
			memcpy(InspRealImg,pFrame1->Board.InspImg2,IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
			{
				memcpy(InspRealImg,pFrame1->MBoard.InspImg2,IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
				memcpy(InspRealImg3,pFrame1->MBoard.InspImg3,IMAGE_X_SIZE2*IMAGE_Y_SIZE2);	
			}
			else
			{
				memcpy(InspRealImg,pFrame1->MBoard.InspImg2,IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
				memcpy(InspRealImg3,pFrame1->MBoard.InspImg3,IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
			}
		}

		pFrame1->EFind.ImageTransfer(1, IMAGE_X_SIZE2, IMAGE_Y_SIZE2, InspRealImg);
		pFrame1->EFind.ImageTransfer(3, IMAGE_X_SIZE2, IMAGE_Y_SIZE2, InspRealImg3);


		if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
		{
			if( pFrame1->TeachProc.bInUnitAreaTeach == true )
			{																													
				//pFrame1->TeachProc.bInUnitAreaTeach =true;
				pImgScrnView2->NextTeachPosScroll(theApp.MarkPkg.InUnitPitchTrack);
			}																								
			else if( pFrame1->TeachProc.bIdAreaTeach == true )
			{																										
				//   pFrame1->TeachProc.bIdAreaTeach =true;
				pImgScrnView2->NextTeachPosScroll(theApp.MarkPkg.IdAreaTrack);
			}												
			else if( pFrame1->TeachProc.bInMarkAreaTeach == true )
			{											
				pImgScrnView2->NextTeachPosScroll(theApp.MarkPkg.InMarkAreaTeachTracker);
			}
			else if( pFrame1->TeachProc.bInTHRES == true )
			{																		
				pImgScrnView2->NextTeachPosScroll(theApp.MarkPkg.InTHRESTracker);
			}						
		}
		else
		{
			if(pFrame1->TeachProc.bInUnitEdgeTeach == true)
			{																													
				pImgScrnView2->NextTeachPosScroll(theApp.MarkPkg.InUnitEdgeTrack);
			}

		}
	}			
	else if( GetOperationMode() == OCRCHARSIZEMODE )
	{																										
		//	SetOperationMode(-1);				
		pImgScrnView2->GraphicReset();
		pImgScrnView2->ImageUpdate();
		pImgScrnView2->Invalidate(false);
					

		if(AfxMessageBox("Do you want to Resize OCR Character ?", MB_YESNO) == IDYES)
		{
			pFrame1->TeachProc.bOcrCharSize = true;
			pImgScrnView2->NextTeachPosScroll(theApp.MarkPkg.OcrCharTrack);
		}
		/*
		else 
		{
		    pFrame1->TeachProc.bIdAreaTeach =true;
			pImgScrnView2->NextTeachPosScroll(theApp.MarkPkg.IdAreaTrack);
		}		
		*/
	}
	m_TestMode = FALSE;
}

///////////////////////////////////////////////////////////////////////////////////////////////////
// [ Inlet "AutoRun" Inspection Process ]
//	 : Inlet ==> ID Check or OCR Inspection
// ==> Manual Process : CInsp2::InspProcVis()
///////////////////////////////////////////////////////////////////////////////////////////////////
bool CInsp2::InletInspection(int HorGrabNo, int VerGrabNo)
{ 
	int PkgRow, PkgCol;
	
	PkgRow = theApp.MarkPkg.PkgRow;
	PkgCol = theApp.MarkPkg.PkgCol;

	int m_TrayColNum = theApp.MarkPkg.TrayColNum;
	int m_TrayRowNum = theApp.MarkPkg.TrayRowNum;

	if(PkgCol<=0) PkgCol=1;
	int HorGrabNum	 = m_TrayColNum/PkgCol;
	if( m_TrayColNum%PkgCol )
		HorGrabNum += 1;


	if(PkgRow<=0) PkgRow=1;
	int VerGrabNum	 = m_TrayRowNum/PkgRow;
	if( m_TrayRowNum%PkgRow )
		VerGrabNum += 1;
	
	int SeaChX		 = 0;
	int SeaChY		 = 0;
	int NonInspCol	 = m_TrayColNum%PkgCol;
	int NonInspRow	 = m_TrayRowNum%PkgRow;
	
	int PitchX		 = theApp.MarkPkg.InPkgPitchX;
	int PitchY		 = theApp.MarkPkg.InPkgPitchY;
	int nError		 = 0;
	int sx, sy, dx, dy;

	if( pFrame1->AutoProc.GetPreAutoMode() && !RestoreTest )
	{
	   	CResultValue ResVal(1);
		ResVal.SetWindowData(1, GrabNo);
	}
	
	
	IMG_INFO ImgInfo;
	ImgInfo.ImgSizeX = IMAGE_X_SIZE2;
	ImgInfo.ImgSizeY = IMAGE_Y_SIZE2;
	ImgInfo.pImgData = (BYTE*)malloc(ImgInfo.ImgSizeX*ImgInfo.ImgSizeY);
	if(pFrame1->bABoard)
	{
		memcpy(ImgInfo.pImgData, pFrame1->Board.Insp2.InspRealImg , ImgInfo.ImgSizeX*ImgInfo.ImgSizeY);		
	}
	else
	{
		memcpy(ImgInfo.pImgData, pFrame1->MBoard.Insp2.InspRealImg , ImgInfo.ImgSizeX*ImgInfo.ImgSizeY);		
	}

	//결과 표시용.
	BOOL bResult = FALSE;
	int nDispX = 0, nDispY = 0;

	BOOL bPreEdgeResult = FALSE;
	for(int col = 0; col < PkgCol; col++)
	{
		for(int row = 0; row < PkgRow; row++)
		{	
			bResult = FALSE;

			if(HorGrabNo == HorGrabNum-1) {			// 마지막 Col 인 경우
				if(NonInspCol  !=0) 
					if(col >= NonInspCol)  
						continue;
			}
			
			if(VerGrabNo == VerGrabNum-1) {			// 마지막 Col 인 경우
				if(NonInspRow  !=0) 
					if(row >= NonInspRow)  
						continue;
			}

			//--------------------------------------------------------------Empty Pocket Inspection
			CString strMsg;
			strMsg.Format("bPreEmpInsp = %d, theApp.MarkPkg.bChkPreEmp =%d", (int)bPreEmpInsp, (int)theApp.MarkPkg.bChkPreEmp);
			pFrame1->WriteLog(strMsg);
			if( bPreEmpInsp == TRUE)
			{
				if((theApp.MarkPkg.bChkPreEmp == TRUE))
				{
					// 			CString strMsg;
					// 			strMsg.Format(("[Pre]EmptyPocketInspection Start"));
					// 			pFrame1->WriteLog(strMsg);

					//pFrame1->WriteLog("Pre Emp Insp Start");
					BOOL bEmptyPocket = EmptyPocketInspection(col, row);
					//pFrame1->WriteLog("Pre Emp Insp End");

					// 			strMsg.Format(("[Pre]EmptyPocketInspection End"));
					// 			pFrame1->WriteLog(strMsg);
					if(bEmptyPocket)
					{
						if( (bEmpChk == TRUE) && (theApp.MarkPkg.bChkPartialTray == TRUE) && (m_TestMode == FALSE))
						{
							nEmpCount++;
						}

						if(m_TestRun != 1)
						{
							//	if( pFrame1->AutoTeachDlg.m_ChkPreAutoTeach == FALSE )
							pFrame1->Desc.DlgDesc1.InRej++;
						}
						nError++;
						pFrame1->Chart.DlgChart2.SetError(col+HorGrabNo*PkgCol, row+VerGrabNo*PkgRow, 0, C_MARKSCRATCH);
						ResData[col+HorGrabNo*PkgCol][row+VerGrabNo*PkgRow] = 0;	// Fail
						continue;
					}
				}
			}
			//-----------------------------------------------Edge Data 초기화
			Edge_left[PreShutNum][col+row*2] = 0;
			Edge_top[PreShutNum][col+row*2] = 0;
			Edge_right[PreShutNum][col+row*2] = 0;
			Edge_bottom[PreShutNum][col+row*2] = 0;

			ch_left = 0;
			ch_top = 0;
			ch_right = 0;
			ch_bottom = 0;

			In_EdgeRect.left = 0;
			In_EdgeRect.top = 0;
			In_EdgeRect.right = 0;
			In_EdgeRect.bottom = 0;

			In_EdgeRect_Res[PreShutNum][col+row*2].left = 0;
			In_EdgeRect_Res[PreShutNum][col+row*2].top = 0;
			In_EdgeRect_Res[PreShutNum][col+row*2].right = 0;
			In_EdgeRect_Res[PreShutNum][col+row*2].bottom = 0;



			//170216 , edge 구현-----------------------------------------------------------------------------------|
			if(theApp.MarkPkg.bChkPreEdge == TRUE)
			{
				bPreEdgeResult = InspPreEdge(col,row,0,0);

				if(bPreEdgeResult == FALSE /*&& pFrame1->AutoTeachDlg.m_ChkPreAutoTeach == FALSE*/)
				{
					nError++;
					pFrame1->Chart.DlgChart2.SetError(col+HorGrabNo*PkgCol, row+VerGrabNo*PkgRow, 0, C_NOMARK);
					ResData[col+HorGrabNo*PkgCol][row+VerGrabNo*PkgRow] = 0;	// Fail	
					pFrame1->MBoard.Insp2.m_nPreEdgeNgNum++;
					continue;
				}

			}
			//-----------------------------------------------------------------------------------------------------|
			//181219, Unit ID Check 구현---------------------------------------------------------------------------|
			if(theApp.MarkPkg.bChkPreUnitID == TRUE)
			{
				if(!InspUnitID(col, row, 0, 0))
				{
					nError++;
					pFrame1->Chart.DlgChart2.SetError(col+HorGrabNo*PkgCol, row+VerGrabNo*PkgRow, 0, C_MARKSCRATCH);
					ResData[col+HorGrabNo*PkgCol][row+VerGrabNo*PkgRow] = 0;	// Fail

					continue;
				}
			}
			//-----------------------------------------------------------------------------------------------------|

			
			///////////////////////////////////////////////////////////////////////////////////////
            if( theApp.MarkPkg.ChkPin1Insp )
			{
				sx =  theApp.MarkPkg.IdAreaTrack.left	  + (PitchX*row) - SeaChX;
				sy =  theApp.MarkPkg.IdAreaTrack.top	  + (PitchY*col) - SeaChY;
				dx =  theApp.MarkPkg.IdAreaTrack.Width()  + (SeaChX*2);
				dy =  theApp.MarkPkg.IdAreaTrack.Height() + (SeaChY*2);
				
				nDispX = theApp.MarkPkg.InUnitPitchTrack.left +(PitchX*row);
				nDispY = theApp.MarkPkg.InUnitPitchTrack.top +(PitchY*col) - 35;

                if( !InspId(sx,sy,dx,dy) )
				{

					if(m_TestRun != 1)
					{
						pFrame1->Desc.DlgDesc1.InRej_PIN++;
					}
					nError++;
					pFrame1->Chart.DlgChart2.SetError(col+HorGrabNo*PkgCol, row+VerGrabNo*PkgRow,0,C_MARKSCRATCH);
					ResData[col+HorGrabNo*PkgCol][row+VerGrabNo*PkgRow] = 0;	// Fail
					
					bResult = FALSE;
				}
				else
				{	
					if(theApp.MarkPkg.bChkInMark)
					{         
						if(!InspInMark(col,row,SeaChX,SeaChY))
						{    
							if(m_TestRun != 1)
							{
								/*pFrame1->Desc.DlgDesc1.InRej++;*/						// 마크 검사에서 에러로 발견이 되도 리젝 카운터를 세지 않는다.
							}
							nError++;
							pFrame1->Chart.DlgChart2.SetError(col+HorGrabNo*PkgCol, row+VerGrabNo*PkgRow, 0, C_MARKSCRATCH);
							ResData[col+HorGrabNo*PkgCol][row+VerGrabNo*PkgRow] = 0;	// Fail	

							bResult = FALSE;
						}
						else
						{
							if(m_TestRun != 1)
							{
								pFrame1->Desc.DlgDesc1.InGood++;
							}
							pFrame1->Chart.DlgChart2.SetError(col+HorGrabNo*PkgCol, row+VerGrabNo*PkgRow, 0, C_MARKGOOD);
							ResData[col+HorGrabNo*PkgCol][row+VerGrabNo*PkgRow] = 1;	// Pass	

							bResult = TRUE;
						}
					}	
					else
					{
						pFrame1->Chart.DlgChart2.SetError(col+HorGrabNo*PkgCol, row+VerGrabNo*PkgRow, 0, C_MARKGOOD);
						ResData[col+HorGrabNo*PkgCol][row+VerGrabNo*PkgRow] = 1;	// Pass	

						bResult = TRUE;
					}
				}
			}			
			else
			{
				InspDevNum = (col+HorGrabNo*PkgCol)*m_TrayRowNum +row+VerGrabNo*PkgRow;
				//////////////////////////////////////////////////////////////////////////
				if(theApp.MarkPkg.bChkPreEdge == TRUE)
				{
					sx =  theApp.MarkPkg.OcrAreaTrack.left	   + (PitchX*row) - SeaChX + ch_left;
					sy =  theApp.MarkPkg.OcrAreaTrack.top	   + (PitchY*col) - SeaChY + ch_top;
					dx =  theApp.MarkPkg.OcrAreaTrack.Width()  + (SeaChX*2);
					dy =  theApp.MarkPkg.OcrAreaTrack.Height() + (SeaChY*2);
				}
				else
				{
					sx =  theApp.MarkPkg.OcrAreaTrack.left	   + (PitchX*row) - SeaChX ;
					sy =  theApp.MarkPkg.OcrAreaTrack.top	   + (PitchY*col) - SeaChY;
					dx =  theApp.MarkPkg.OcrAreaTrack.Width()  + (SeaChX*2);
					dy =  theApp.MarkPkg.OcrAreaTrack.Height() + (SeaChY*2);
				}
				//////////////////////////////////////////////////////////////////////////

				AutoTeachRect.left = 0;
				AutoTeachRect.top = 0;
				AutoTeachRect.right = 0;
				AutoTeachRect.bottom = 0;
				
				//dihans_131206 , InspOcrTJ -> InspectOcrInArea 수정하여 새로 사용함.
				//if( !InspOcrTJ(false, &ImgInfo, sx, sy, dx, dy)/*!InspOcr(false, sx, sy, dx, dy) */) 
				CRect rcRoi;
				rcRoi.left = sx;
				rcRoi.top = sy;
				rcRoi.right = sx + dx;
				rcRoi.bottom = sy + dy;

				nDispX = theApp.MarkPkg.InUnitPitchTrack.left +(PitchX*row);
				nDispY = theApp.MarkPkg.InUnitPitchTrack.top +(PitchY*col) - 35;

				if(!InspOcrTJ(false, &ImgInfo, sx, sy, dx, dy))
				{
					if(m_TestRun != 1)
					{
						if( pFrame1->AutoTeachDlg.m_ChkPreAutoTeach == FALSE )
							pFrame1->Desc.DlgDesc1.InRej++;
							m_nReject++;
					}
					nError++;
					pFrame1->Chart.DlgChart2.SetError(col+HorGrabNo*PkgCol, row+VerGrabNo*PkgRow, 0, C_MARKSCRATCH);
					ResData[col+HorGrabNo*PkgCol][row+VerGrabNo*PkgRow] = 0;	// Fail		
				
					bResult = FALSE;
				}
				else 
				{
					//dihans_131130 , Pre-Auto teach 시작점.
					if( pFrame1->AutoTeachDlg.m_ChkPreAutoTeach == TRUE  && theApp.MarkPkg.ChkPin1Insp == FALSE )
					{
						pFrame1->EFind.ImageTransfer(1, IMAGE_X_SIZE2, IMAGE_Y_SIZE2, InspRealImg);    // 수정 
						OutputDebugString("[PGM] AutoRunProc - InletAutoTeach()");
						InletAutoTeach(sx, sy, dx, dy);
					}

					if(theApp.MarkPkg.bChkInMark)
					{
						if(!InspInMark(col,row,SeaChX,SeaChY))
						{
							if(m_TestRun != 1)
							{
								/*pFrame1->Desc.DlgDesc1.InRej++;*/	// 마크 검사에서 에러로 발견이 되도 리젝 카운터를 세지 않는다.
							}
							nError++;
							pFrame1->Chart.DlgChart2.SetError(col+HorGrabNo*PkgCol, row+VerGrabNo*PkgRow, 0, C_MARKSCRATCH);
							ResData[col+HorGrabNo*PkgCol][row+VerGrabNo*PkgRow] = 0;	// Fail	
							
							bResult = FALSE;
						}
						else
						{
							if(m_TestRun != 1)
							{
								pFrame1->Desc.DlgDesc1.InGood++;
							}
							pFrame1->Chart.DlgChart2.SetError(col+HorGrabNo*PkgCol, row+VerGrabNo*PkgRow, 0, C_MARKGOOD);
							ResData[col+HorGrabNo*PkgCol][row+VerGrabNo*PkgRow] = 1;	// Pass	

							bResult = TRUE;
						}
					}
					else
					{
						if(m_TestRun != 1)
						{
							pFrame1->Desc.DlgDesc1.InGood++;
						}
						pFrame1->Chart.DlgChart2.SetError(col+HorGrabNo*PkgCol, row+VerGrabNo*PkgRow, 0, C_MARKGOOD);
						ResData[col+HorGrabNo*PkgCol][row+VerGrabNo*PkgRow] = 1;	// Pass				

						bResult = TRUE;
					}
				}	
			}

			if( bResult )
				pImgScrnView2->TextOut( nDispX, nDispY, "OK", F_LIGHTGREEN, F_LIGHTGREEN, 30);	
			else
				pImgScrnView2->TextOut( nDispX, nDispY, "NG", F_LIGHTRED, F_LIGHTRED, 30);	

		}//for row
	}//for col
	
	if( ImgInfo.pImgData != NULL ) {
		free(ImgInfo.pImgData);
		ImgInfo.pImgData = NULL;
	}

	CResultValue ResVal(1);
	if( pFrame1->AutoProc.GetPreAutoMode() && !RestoreTest )
	{
		ResVal.SetReturnData(1);
		pFrame1->Desc.DlgDesc1.InCountUpdate();
		if( nError > 0 ) {
			m_CntIn = ResVal.SetInletRejImg(m_CntIn);
			return false;
		}
	}

	return true;
}

int CInsp2::GetOperationMode()
{
	return OperationMode;
}


void CInsp2::SetOperationMode(int mode)
{
	OperationMode =mode;
}


void CInsp2::SetFlagInitial()
{
 
}

///////////////////////////////////////////////////////////////////////////////////////////////////
// Inlet AutoMode Inspection Process 
///////////////////////////////////////////////////////////////////////////////////////////////////
void CInsp2::AutoRunProc(int HorGrabNo,int VerGrabNo)
{	
	int stime1 = 0, etime1  = 0;
    int nError = 0, ShutNum = 0;
	
	
	if( pFrame1->DryRunDlg.bOutDryRun )		// Dry Run Mode
	{// Do nothing
	}	
	else									// Auto Run Mode
	{			
		stime1 = timeGetTime();
		
		pImgScrnView2->GraphicReset();
		pImgScrnView2->ImageUpdate();
		
		pFrame1->EFind.ImageTransfer(1, IMAGE_X_SIZE2, IMAGE_Y_SIZE2, InspRealImg);    // 수정 
		pFrame1->EFind.ImageTransfer(3, IMAGE_X_SIZE2, IMAGE_Y_SIZE2, InspRealImg3);    // 수정

		if( !InletInspection(HorGrabNo, VerGrabNo) )
			pImgScrnView2->ResultDraw(false);
		else 
		{
			pImgScrnView2->ResultDraw(true);
		}
		
		etime1 = timeGetTime();
		pImgScrnView2->InspTimeDisplay(etime1 - stime1);    //Inspectin Time of Marking 
	}
	
	
	pImgScrnView2->Invalidate(false);
	
	// pFrame1->Desc.DlgDesc1.OutSCountUpdate();    //Outlet Production Count Update 
	
    
}


void CInsp2::SignalClear()
{
	pFrame1->DebugDlg.Trace("SignalClear()_Insp2");
	GrabNo    =0; 
	InspShutNo =0;
	if(pFrame1->bABoard)
	{
		pFrame1->Board.bPreVisEvenGrab=false;
		pFrame1->Board.HorPreGrabNo=0;
		pFrame1->Board.VerPreGrabNo=0;		
	}
	else
	{
		pFrame1->MBoard.bPreVisEvenGrab=false;
		pFrame1->MBoard.HorPreGrabNo=0;
		pFrame1->MBoard.VerPreGrabNo=0;		
	}

	pFrame1->Chart.DlgChart2.Reset();
	memset(ResData,0,sizeof(ResData));



//	pFrame1->DebugDlg.Trace("IN RESET!");
}


//Inlet 232 Data Complete 
void CInsp2::TimeDelayOk()
{  
	//Trace("Rs232 Send Complete Signal");
	//pFrame1->pio.SignalOutput(_O232_SEND_FINISH);
	//PurgeComm(pFrame1->CommProc.m_CommInfo[1].hDev, PURGE_TXCLEAR);
//	pFrame1->pio.SignalOutput(_OIN_BUSY);
}





//Inlet Inspection Error Display
CString CInsp2::MakeErrMsgFormat(CString serr,int ErrorNo,int ErrorVal)
{
	CString stre, stre1, stre2;

	stre  += serr; 
	stre  += _T("\n"); // 0x0d;    //한 줄 띄우기 
	stre1 = _T("검사 값=");
	stre2.Format("%d", ErrorVal);
	stre1 +=stre2; 
	stre1 += _T("\n"); //0x0d;

	stre  +=stre1;
	
	/*if(ErrorNo == C_ORIENTATION)
	{
		stre1  ="Parameter 설정 값=";
		stre2.Format("%d", theApp.MarkPkg.InHoleMatchRatio);
		stre1 +=stre2; 
		stre  +=stre1;
	}
	else if(ErrorNo == C_PACKAGESIZE)
	{
		stre1  ="Parameter 설정 값=";
		stre2.Format("%d", theApp.MarkPkg.InPkgSizeTol);
		stre1 +=stre2; 
		stre  +=stre1;
	}
	else if(ErrorNo == C_XMARKPREALIGN)
	{
		stre1  ="Default 설정 값=";
		stre2.Format("%d", 75);
		stre1 +=stre2;
		stre  +=stre1;
	}
	*/
	stre += _T("\n"); 0x0d;   
	
	return stre;

}


//OCR Inspection 루틴 
void CInsp2::ConfirmBoxRegion(box* b)
{
   
	
	if(b->x1 <=0)  b->x1 = 1;
	if(b->y1 <=0)  b->y1 = 1;

	if(b->x2 >=IMAGE_X_SIZE2)  b->x2 = IMAGE_X_SIZE1-2;
	if(b->y2 >=IMAGE_Y_SIZE2)  b->y2 = IMAGE_Y_SIZE1-2;


	//if(b->x1//)

	
    //if((b.x2  > IMAGE_X_SIZE1) || (b.x2 < 0))    return false; 
	//if((b.y1  > IMAGE_Y_SIZE1) || (b.y1 < 0))    return false; 
    //if((b.y2  > IMAGE_Y_SIZE1) || (b.y2 < 0))    return false; 
 

}

bool CInsp2::InspId(int x, int y, int dx, int dy)
{
    int AliRangeX,AliRangeY;
	AliRangeX = theApp.MarkPkg.InPkgRangeX;
	AliRangeY = theApp.MarkPkg.InPkgRangeY;

	if( x <= 0 )	x = 1;		    // Inlet 검사 영역을 Overflow 체크 
	if( (x+dx) >= IMAGE_X_SIZE2 )
    {
		x	= 1;    
		dx	= 10;    
	};

	if( y <= 0 )	y = 1;
	if( (y+dy) >= IMAGE_Y_SIZE2 )
    {
		y	= 1;
		dy	= 10;    
	};
    
	pFrame1->EFind.FindModelArray(1, 0, x, y, dx, dy, AliRangeX, AliRangeY, IMAGE_X_SIZE2, IMAGE_Y_SIZE2);
//	pImgScrnView2->BorderRect(x, y, dx, dy, F_YELLOW);
	if( pFrame1->EFind.ResultScore[1][0] < theApp.MarkPkg.Pin1AcceptRaio )
       return false;

	return true;

}

bool CInsp2::BorderAlign(BYTE Th,int x1,int y1,int dx,int dy,box *b)
{
	//int i;
	int vy,vx,x,y;
	BYTE Val;
	bool exit=0;
	BYTE* pImg = InspRealImg;

	vy = y1;
	do{
		if((vy<=0)||(vy>IMAGE_Y_SIZE1))return false;
		Val=0;
//		sum = 0;
		for (int i = x1; i<= x1+dx; i++){
			x =i;	y=vy;
			if(pImg[x+y*IMAGE_X_SIZE2] > Th)Val++;
		}
		if(Val<8)	vy++;
		else {	exit=1; b->y1=vy-1; }
	}while(!exit);

	vy=(int)y1+dy;	exit=0;

	do{
		if(vy >= IMAGE_Y_SIZE1) return false;
		Val=0;
		for (int i = x1; i <= x1+dx; i++)
		{
			x =i;	y=vy;
			if(pImg[x+y*IMAGE_X_SIZE2] > Th){Val++; }
			//pImgScrnView2->SetPixel(x,y,F_LIGHTRED);
		}
		if(Val<8)vy--;
		else {exit=1; b->y2=vy+1; }
	}while(!exit);

	vx=(int)x1;	exit=0;

	do{
		if(vx<=0)return false;
		Val=0;
		for (int i = y1; i<=y1+dy; i++){
			x = vx;    y=i;
			if(pImg[x+y*IMAGE_X_SIZE2] >Th){Val++; }
		}
		if(Val<2)	vx++;
		else {exit=1; b->x1=vx-1; }
	}while(!exit);

	vx=(int)x1+dx;	exit=0;
	do{
		if(vx>=IMAGE_X_SIZE1)return false;
		Val=0;
		for (int i = y1; i<=y1+dy; i++){
			x = vx;    y=i;
			if(pImg[x+y*IMAGE_X_SIZE2] >Th){Val++;}
		}
		if(Val<2)		vx--;
		else {exit=1; b->x2 = vx+1; 	}
	}while(!exit);
	return true;
}



bool CInsp2::ReInspOcr(int ThVal,int x,int y,int dx,int dy)
{
	
	int nOcrNum =0;
	//int Thval =0;
	CString szText;
    int nError=0;
	
	
	EImageBW8& Src =pFrame1->EFind.m_Image[1];
    EROIBW8 ROI(&Src, x, y, dx, dy);

	//un32OCRRecoClasses = OCR_ALL_CLASSES;
    m_Ocr.SetThreshold(ThVal);
	
	
	un32OCRRecoClasses = OCR_ALL_CLASSES;
	memset(m_szOCRRecoText,0,256);
	m_Ocr.Recognize(&ROI, theApp.MarkPkg.InspOcrNum,un32OCRRecoClasses,m_szOCRRecoText);



	int OcrCnt=m_Ocr.GetNumChars();
	if(OcrCnt<=2) return false; 
//	int i;
	int rejcnt =0;
	int RealOCR=0;
	bool bstart=false;
	for(int i=0; i<OcrCnt; i++) 
	{

			if( theApp.MarkPkg.ManualOcrChar[0] == m_szOCRRecoText[i] ) 
			{
				bstart=true;
			}
			if(RealOCR>=4) continue;
			if(!bstart) continue;
			m_rtOcrFindChar[i].left   = x +m_Ocr.CharGetOrgX(i);
			m_rtOcrFindChar[i].top    = y +m_Ocr.CharGetOrgY(i);
			m_rtOcrFindChar[i].right  = x +m_Ocr.CharGetDstX(i);
			m_rtOcrFindChar[i].bottom = y +m_Ocr.CharGetDstY(i);

			if(theApp.MarkPkg.ManualOcrChar[RealOCR] !=m_szOCRRecoText[i])
			{
			    //pImgScrnView2->BorderRect(m_rtOcrFindChar[i], F_LIGHTRED);
			    nError++; 
			}
			/*&else pImgScrnView2->BorderRect(m_rtOcrFindChar[i], F_LIGHTBLUE);
		    pImgScrnView2->TextOut(m_rtOcrFindChar[i].left,m_rtOcrFindChar[i].top-30,
		 	                   m_szOCRRecoText[i],F_LIGHTGREEN,F_LIGHTGREEN,7,true);
			*/

			

			RealOCR++;

		
	}
	if(nError>0) return false;

	return true;
}

bool CInsp2::InspId(int Isteach, int x, int y, int dx, int dy)
{
	return InspId(x, y, dx, dy);
}


CRect CInsp2::GetRealInspArea()
{
	CRect InspRect;
	InspRect.left   = (LONG)(pFrame1->EFind.eResultX[1][0] - theApp.MarkPkg.RealInspDistx1 - 2);
	InspRect.top    = (LONG)(pFrame1->EFind.eResultY[1][0] - theApp.MarkPkg.RealInspDisty1 - 2);
	InspRect.right  = (LONG)(pFrame1->EFind.eResultX[1][0] - theApp.MarkPkg.RealInspDistx2 + 2);
	InspRect.bottom = (LONG)(pFrame1->EFind.eResultY[1][0] - theApp.MarkPkg.RealInspDisty2 + 2);

	box FOcrBox[4];
	float ddx,ddy;
	int sx,sy;

	int nCenterY;
	for(int i = 0; i < 4; i++) 
	{
		sx  = (int)(pFrame1->EFind.eResultX[1][0] - theApp.MarkPkg.OcrDistX[i] - (theApp.MarkPkg.OcrWidth[i]/2));
		sy  = (int)(pFrame1->EFind.eResultY[1][0] - theApp.MarkPkg.OcrDistY[i] - (theApp.MarkPkg.OcrHeight[i]/2));
		ddx = (float)theApp.MarkPkg.OcrWidth[i];
		ddy = (float)theApp.MarkPkg.OcrHeight[i];
		pFrame1->EFind.FindModelArray(1, 2+i, sx, sy, (short)ddx, (short)ddy, 6, 6, IMAGE_X_SIZE2, IMAGE_Y_SIZE2);
		FOcrBox[i].x1 = int(pFrame1->EFind.ResultX[1][2+i]-double(ddx/2.0));
		FOcrBox[i].y1 = int(pFrame1->EFind.ResultY[1][2+i]-double(ddy/2.0));
		FOcrBox[i].x2 = int(pFrame1->EFind.ResultX[1][2+i]+double(ddx/2.0));
		FOcrBox[i].y2 = int(pFrame1->EFind.ResultY[1][2+i]+double(ddy/2.0));


		if( i != 0 )
		{
			int nCurCenterY = FOcrBox[i].y1 + (FOcrBox[i].y2-FOcrBox[i].y1)/2;
			if( abs(nCenterY - nCurCenterY) > 2 )
			{
				FOcrBox[i].y1 = FOcrBox[i-1].y1;
				FOcrBox[i].y2 = FOcrBox[i-1].y2;

				FOcrBox[i].x1 = FOcrBox[i-1].x2;
				FOcrBox[i].x2 = FOcrBox[i].x1 + (FOcrBox[i-1].x2 - FOcrBox[i-1].x1 )-1;
			}

		}
		else
		{
			nCenterY = FOcrBox[i].y1 + ( FOcrBox[i].y2-FOcrBox[i].y1)/2;
		}

	}

	SetOcrOutAreaMask(InspRealImg,FOcrBox[0]);
	SetOcrOutAreaMask(InspRealImg,FOcrBox[1]);
	SetOcrOutAreaMask(InspRealImg,FOcrBox[2]);
	SetOcrOutAreaMask(InspRealImg,FOcrBox[3]);

	return InspRect;
}

void CInsp2::SetOcrOutAreaMask(BYTE* pImg,box b)
{
	int x,y;
	int dx,dy;
 
	x = b.x1-1;
	y = b.y1-1;
	dx = b.x2- b.x1+2;
	dy = b.y2- b.y1+2;
     
	for(int i=x; i<= x+dx; i++)	  
	{
		pImg[y * IMAGE_X_SIZE2 + i]        = 0;
		pImgScrnView2->SetPixel(i,y,F_LIGHTGREEN);	
	}
	for(int i=x; i<= x+dx; i++)	
	{
		pImg[(y + dy) * IMAGE_X_SIZE2 + i] = 0;
		pImgScrnView2->SetPixel(i,y+dy,F_LIGHTGREEN);	
	}
	for(int i=y; i<= y+dy; i++)	
	{
		pImg[i * IMAGE_X_SIZE2 + x]        = 0;
		pImgScrnView2->SetPixel(x,i,F_LIGHTGREEN);	

	}
	for(int i=y; i<= y+dy; i++)
	{
		pImg[i * IMAGE_X_SIZE2+ (x + dx)]  = 0;
		pImgScrnView2->SetPixel(x+dx,i,F_LIGHTGREEN);	
	}

}



#include "Ocr.h"

BOOL CInsp2::InspOcrTJ(int Isteach, IMG_INFO* pImgInfo, int x, int y, int dx, int dy)
{
	int nOcrMaxNum = 0; 
	
	if( pFrame1->LanInface.m_bReadMultiReadOCR == 1 )
	{
		theApp.MarkPkg.ManualOcrChar[0] = pFrame1->LanInface.strOcr.GetAt(0);
	}
	
	for( int xx = 0 ; xx < theApp.MarkPkg.InspOcrNum; xx++ )
	{
		if( pFrame1->LanInface.m_bReadMultiReadOCR == 1  )
		{
			if( xx == theApp.MarkPkg.InspOcrNum - 1 )
				break;
			theApp.MarkPkg.ManualOcrChar[xx + 1] = pFrame1->LanInface.strMultiOcrChar.GetAt(xx);
		}
		else
		{
			theApp.MarkPkg.ManualOcrChar[xx] = pFrame1->LanInface.strOcr.GetAt(xx);//
		}
	}
	
	MyOCR.SetStdChar( theApp.MarkPkg.ManualOcrChar, theApp.MarkPkg.InspOcrNum );
	///////////////////////////////////////////////////////////////////////////////////////////////
	
	BOOL bRetVal = TRUE;
	CResultValue ResVal(1);
	memset(&ResVal._lSave,0,sizeof(ResVal._lSave));

	if( Isteach )
		InspOcr(true, x, y, dx, dy);
	else
	{							
		int		 i;
		int		 sx ,sy, ddx, ddy;
		int		 nScore[OCR_NUMBER];
		char	 chBuf[OCR_NUMBER];
		CRect	 InspRect;
		CString	 strTmp;
						
		memset(chBuf, 0x00, sizeof(chBuf));
		memset(nScore, 0x00, sizeof(nScore));
		int SeaChX = theApp.MarkPkg.InPkgRangeX;
		int SeaChY = theApp.MarkPkg.InPkgRangeY;		
									
		MyOCR.Initialize();						
		pFrame1->EFind.FindModelArray(1, 1, x, y, dx, dy, SeaChX, SeaChY, IMAGE_X_SIZE2, IMAGE_Y_SIZE2); 
		strTmp.Format("1'st %.1f", pFrame1->EFind.ResultScore[1][1]);

		if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
		{
			if(theApp.MarkPkg.RotateImage == 90 || theApp.MarkPkg.RotateImage == 270)
				pImgScrnView2->TextOut( x+dx + 5, y+dy/2 -5, strTmp, F_YELLOW, F_YELLOW, 10, true);	
			else
				pImgScrnView2->TextOut( x+dx + 2, y+dy/2, strTmp, F_YELLOW, F_YELLOW, 10, true);
		}
		
		if( pFrame1->EFind.ResultScore[1][1] >= theApp.MarkPkg.nOcrCharRatio )	// Blob Finding
		{	
			sx  = x - SeaChX;	//pFrame1->EFind.ResultX[1][1] - (dx/2);
			sy  = (int)(pFrame1->EFind.ResultY[1][1] - (dy/2));
			ddx = dx + (SeaChX * 2);
			ddy = dy;
		}
		else
		{
			sx  = x - SeaChX;	//pFrame1->EFind.ResultX[1][1] - (dx/2);
			sy  = y	 - SeaChY;
			ddx = dx + (SeaChX * 2);
			ddy = dy + (SeaChY * 2);
		}
		
		//pImgScrnView2->BorderRect(sx,sy,sx+ddx,sy+ddy, F_YELLOW);
		
		InspRect.left	= sx;
		InspRect.right	= sx + ddx;
		InspRect.top	= sy;
		InspRect.bottom = sy + ddy;
		
		if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
			pImgScrnView2->BorderRect(InspRect, F_MAGENTA);
		
		MyOCR.SetRectOuter(InspRect);	
		if( pFrame1->EFind.ResultScore[1][1] <= theApp.MarkPkg.nOcrCharRatio )	// Blob Finding
		{	
			
			if( MyOCR.FindCharRect(pImgInfo, theApp.MarkPkg.InspOcrNum, chBuf, nScore, sizeof(chBuf), TRUE,InspDevNum)) 
			{   // 여기서 느려지는 경우가 있음.
				if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)	
					pImgScrnView2->TextOut((short)InspRect.left, (short)(InspRect.top-30), "OK", F_LIGHTGREEN, F_LIGHTGREEN, 15, true);

				bRetVal = TRUE;
			}
			else
			{
				if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
					pImgScrnView2->TextOut((short)InspRect.left, (short)(InspRect.top-30), "NG", F_LIGHTRED, F_LIGHTRED, 15, true);

				bRetVal = FALSE;
			}
		}
		else							  				// Pattern Matching
		{			
			BOOL bMatch[OCR_NUMBER];
			RECT RectOCR[OCR_NUMBER];
			RECT OcrRect;
	
			for(i = 0; i < theApp.MarkPkg.InspOcrNum; i++) 
			{
 				sx  = (int)(pFrame1->EFind.ResultX[1][1] - theApp.MarkPkg.OcrDistX[i] - (theApp.MarkPkg.OcrWidth[i]/2));
				sy  = (int)(pFrame1->EFind.ResultY[1][1] - theApp.MarkPkg.OcrDistY[i] - (theApp.MarkPkg.OcrHeight[i]/2));
				ddx = theApp.MarkPkg.OcrWidth[i];
				ddy = theApp.MarkPkg.OcrHeight[i];

				pFrame1->EFind.FindModelArray(1, 2+i, sx, sy, ddx, ddy, 6, 6, IMAGE_X_SIZE2, IMAGE_Y_SIZE2);
				RectOCR[i].left   = int(pFrame1->EFind.ResultX[1][2+i]-double(ddx/2.0));
				RectOCR[i].top	  = int(pFrame1->EFind.ResultY[1][2+i]-double(ddy/2.0));
				RectOCR[i].right  = int(pFrame1->EFind.ResultX[1][2+i]+double(ddx/2.0));
				RectOCR[i].bottom = int(pFrame1->EFind.ResultY[1][2+i]+double(ddy/2.0));
				if( pFrame1->EFind.ResultScore[1][2+i] < theApp.MarkPkg.nOcrCharRatio )				
					bMatch[i] = FALSE;
				else
					bMatch[i] = TRUE;
			}

			if( theApp.MarkPkg.RotateImage == 90 ) //마킹 90도 회전자재 JW
			{
				OcrRect.left	= RectOCR[0].left - 5;
				OcrRect.right	= RectOCR[0].right + 5;
				OcrRect.top		= RectOCR[0].top - 5;	
				OcrRect.bottom	= RectOCR[theApp.MarkPkg.InspOcrNum - 1].bottom + 5;
			}
			else if( theApp.MarkPkg.RotateImage == 180 )
			{
				OcrRect.left	= RectOCR[ theApp.MarkPkg.InspOcrNum - 1 ].left - 5;
				OcrRect.right	= RectOCR[0].right + 5;
				OcrRect.top		= RectOCR[0].top - 5;
				OcrRect.bottom	= RectOCR[0].bottom + 5;
			}
			else if( theApp.MarkPkg.RotateImage == 270 )
			{
				OcrRect.left	= RectOCR[0].left - 5;
				OcrRect.right	= RectOCR[0].right + 5;
				OcrRect.top		= RectOCR[ theApp.MarkPkg.InspOcrNum - 1 ].top - 5;
				OcrRect.bottom	= RectOCR[0].bottom + 5;
			}
			else
			{
				OcrRect.left	= RectOCR[0].left - 5;
				OcrRect.right	= RectOCR[ theApp.MarkPkg.InspOcrNum - 1 ].right + 5;
				OcrRect.top		= RectOCR[0].top - 5;
				OcrRect.bottom	= RectOCR[0].bottom + 5;
			}

			MyOCR.SetRectOuter(OcrRect);
  			if( MyOCR.GetCharacter(pImgInfo, RectOCR, theApp.MarkPkg.InspOcrNum , chBuf, nScore, sizeof(chBuf), bMatch) ) 
			{
				if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
					pImgScrnView2->TextOut((short)InspRect.left, (short)(InspRect.top-30), "OK", F_LIGHTGREEN, F_LIGHTGREEN, 15, true);

				bRetVal = TRUE;
			}
			else 
			{
				if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
					pImgScrnView2->TextOut((short)InspRect.left, (short)(InspRect.top-30), "NG", F_LIGHTRED, F_LIGHTRED, 15, true);

				bRetVal = FALSE;
			}
			ResVal._lSave.Res		 = 1;
			ResVal._lSave.DevNum	 = InspDevNum;
			for(i = 0; i < theApp.MarkPkg.InspOcrNum ; i++) {
				ResVal._lSave.Char[i]	 = chBuf[i];
				ResVal._lSave.ChScore[i] = (float)nScore[i];
			}
			ResVal.SetData(1, ResVal._lSave);
		}
		
	}
	
	return bRetVal;
}




BOOL CInsp2::InspOcrAutoTeach(IMG_INFO* pImgInfo, int x, int y, int dx, int dy)
{
	int nOcrMaxNum = 0; 
	
	if( pFrame1->LanInface.m_bReadMultiReadOCR == 1 )
	{
		theApp.MarkPkg.ManualOcrChar[0] = pFrame1->LanInface.strOcr.GetAt(0);
	}
	
	for( int xx = 0 ; xx < theApp.MarkPkg.InspOcrNum; xx++ )
	{
		if( pFrame1->LanInface.m_bReadMultiReadOCR == 1  )
		{
			if( xx == theApp.MarkPkg.InspOcrNum - 1 )
				break;
			theApp.MarkPkg.ManualOcrChar[xx + 1] = pFrame1->LanInface.strMultiOcrChar.GetAt(xx);
		}
		else
		{
			theApp.MarkPkg.ManualOcrChar[xx] = pFrame1->LanInface.strOcr.GetAt(xx);//
		}
	}
	
	MyOCR.SetStdChar( theApp.MarkPkg.ManualOcrChar, theApp.MarkPkg.InspOcrNum );
	
	BOOL bRetVal = TRUE;
	CResultValue ResVal(1);
	memset(&ResVal._lSave,0,sizeof(ResVal._lSave));

	{							
		int		 sx ,sy, ddx, ddy;
		int		 nScore[OCR_NUMBER];
		char	 chBuf[OCR_NUMBER];
		CRect	 InspRect;
		CString	 strTmp;
						
		memset(chBuf, 0x00, sizeof(chBuf));
		memset(nScore, 0x00, sizeof(nScore));

		if( theApp.MarkPkg.InPkgRangeX < MIN_IN_PKG_RANGE_X )
			theApp.MarkPkg.InPkgRangeX = MIN_IN_PKG_RANGE_X;

		if( theApp.MarkPkg.InPkgRangeY < MIN_IN_PKG_RANGE_Y )
			theApp.MarkPkg.InPkgRangeY = MIN_IN_PKG_RANGE_Y;

		int SeaChX = theApp.MarkPkg.InPkgRangeX;
		int SeaChY = theApp.MarkPkg.InPkgRangeY;		
									
		MyOCR.Initialize();						

		//dihans_131115 , theApp.MarkPkg.nOcrCharRatio 를 고정 값으로 전환 
		float fOcrCharRatio = 20.f;
		
		pFrame1->EFind.FindModelArray(1, 1, x, y, dx, dy, SeaChX, SeaChY, IMAGE_X_SIZE2, IMAGE_Y_SIZE2); 
		strTmp.Format("1'st %d%%", int(pFrame1->EFind.ResultScore[1][1]) );
		pImgScrnView2->TextOut( x+dx + 2, y+dy/2, strTmp, F_YELLOW, F_YELLOW, 10, true);
						
		if( pFrame1->EFind.ResultScore[1][1] < fOcrCharRatio )	// Blob Finding
		{
			pFrame1->EFind.FindModelArray(1, 1, x, y, dx, dy, SeaChX + 10, SeaChY + 10, IMAGE_X_SIZE2, IMAGE_Y_SIZE2); 
			strTmp.Format("1'st %d%%", int(pFrame1->EFind.ResultScore[1][1]) );
			pImgScrnView2->TextOut( x+dx + 2, y+dy/2, strTmp, F_YELLOW, F_YELLOW, 10, true);
			if( pFrame1->EFind.ResultScore[1][1] < fOcrCharRatio )	// Blob Finding
			{
				return FALSE;
			}		
		}
		
		if( pFrame1->EFind.ResultScore[1][1] >= fOcrCharRatio )	// Blob Finding
		{	
			sx  = x - SeaChX;	//pFrame1->EFind.ResultX[1][1] - (dx/2);
			sy  = (int)(pFrame1->EFind.ResultY[1][1] - (dy/2));
			ddx = dx + (SeaChX * 2);
			ddy = dy;

			//pImgScrnView2->BorderRect(sx,sy,sx+ddx,sy+ddy, F_YELLOW);

			InspRect.left	= sx;
			InspRect.right	= sx + ddx;
			InspRect.top	= sy;
			InspRect.bottom = sy + ddy;
			
			pImgScrnView2->BorderRect(InspRect, F_MAGENTA);
			MyOCR.SetRectOuter(InspRect);	

			if( MyOCR.FindCharRect(pImgInfo, theApp.MarkPkg.InspOcrNum, chBuf, nScore, sizeof(chBuf), TRUE,InspDevNum)) 
			{   // 여기서 느려지는 경우가 있음.
				pImgScrnView2->TextOut((short)InspRect.left, (short)(InspRect.top-30), "OK", F_LIGHTGREEN, F_LIGHTGREEN, 15, true);
				bRetVal = TRUE;
			}
			else 
			{
				//pImgScrnView2->TextOut(InspRect.left, InspRect.top-30, "NG", F_LIGHTRED, F_LIGHTRED, 15, true);
				bRetVal = FALSE;
			}
		}
		else 
			return FALSE;

	}
	
	return bRetVal;
}




bool CInsp2::InspOcr(int Isteach, int x, int y, int dx, int dy)
{			
	int nOcrMaxNum = 0;
	nOcrMaxNum = theApp.MarkPkg.InspOcrNum;
	if( pFrame1->LanInface.m_bReadMultiReadOCR )
	{
		theApp.MarkPkg.ManualOcrChar[0] = pFrame1->LanInface.strOcr.GetAt(0);
	}
	
	
	for( int xx = 0 ; xx < nOcrMaxNum ; xx++ )
	{
		if( pFrame1->LanInface.m_bReadMultiReadOCR )
		{
			
			if( xx == theApp.MarkPkg.InspOcrNum - 1 )
				break;				
			theApp.MarkPkg.ManualOcrChar[xx + 1] = pFrame1->LanInface.strMultiOcrChar.GetAt(xx);
		}
		else
			theApp.MarkPkg.ManualOcrChar[xx] = pFrame1->LanInface.strOcr.GetAt(xx);
	}
	
	
    pFrame1->EFind.ImageTransfer(1, IMAGE_X_SIZE2, IMAGE_Y_SIZE2, InspRealImg);
    CResultValue ResVal(1);
	memset(&ResVal._lSave,0,sizeof(ResVal._lSave));
    ESetTraceMode(E_TRACE_SILENT);	
	
	CString szText;
	int nOcrNum = 0; 
	int nError	= 0;
	int Thval	= 0;	
	int hval = 180, lval = 80;
	
	if( x <= 0 )    x = 1;		
	if( (x+dx) >= IMAGE_X_SIZE2 )
    {
		x	= 1;    
		dx	= 10;    
	};
	if( y <= 0 )    y = 1;
	if( (y+dy) >= IMAGE_Y_SIZE2 )
    {
		y	= 1;
		dy	= 10;    
	};
	
//	Thval  = GetOcrThreshold( x, y, dx, dy );
	
	CString strMsg;
	ApplyOcrParams();
	Thval  = GetOcrThreshold(x, y, dx, dy);
	Thval += theApp.MarkPkg.InspOcrGV;
	//if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
	//	pImgScrnView2->BorderRect(x, y,x+dx, y+dy, F_MAGENTA);
	szText.Format("Th:%d", Thval);
	pImgScrnView2->TextOut(x, y+30, szText, F_YELLOW, F_YELLOW, 15);
	
	if( Thval == 0 )    // Threshold 값이 0이면 Fail
	{
		return false;
	}
	
	EImageBW8& Src = pFrame1->EFind.m_Image[1];
	EROIBW8 ROI(&Src, x, y, dx, dy);		
	m_Ocr.SetThreshold(Thval);
	un32OCRRecoClasses = OCR_ALL_CLASSES;//OCR_ALL_CLASSES/*OCR_UPPERCASE*/;
	m_Ocr.Recognize(&ROI, theApp.MarkPkg.InspOcrNum,un32OCRRecoClasses,m_szOCRRecoText);		

	strMsg.Format("[PGM] InspOcrNum : %d", theApp.MarkPkg.InspOcrNum);
//	OutputDebugString(strMsg);
	
	int OcrCnt = m_Ocr.GetNumChars();
	strMsg.Format("[PGM] InspOcr Cnt : %d", OcrCnt);
//	OutputDebugString(strMsg);

	int i; 	
	int rejcnt = 0;
	
	theApp.MarkPkg.OcrCnt= OcrCnt;

	//dihans_131113 , OCR 영역을 받은 영역으로 함.
	/*
	int sx  = theApp.MarkPkg.OcrAreaTrack.left;
	int sy  = theApp.MarkPkg.OcrAreaTrack.top;
	int ddx = theApp.MarkPkg.OcrAreaTrack.Width();
	int ddy = theApp.MarkPkg.OcrAreaTrack.Height();
	*/

	int sx  = x;
	int sy  = y;
	int ddx = dx;
	int ddy = dy;

	//dihans_131127 , make skip
	pFrame1->EFind.MakeModelArray(1, 1, sx, sy, ddx, ddy, IMAGE_X_SIZE2, IMAGE_Y_SIZE2);
	pFrame1->EFind.FindModelArray(1, 1, sx, sy, ddx, ddy, 20, 20, IMAGE_X_SIZE2, IMAGE_Y_SIZE2);

	//if( pFrame1->TeachProc.m_bPreStartPos == FALSE )
	//	SetOcrAreaTrack(sx, sy, ddx, ddy);
	
	for(i = 0; i < OcrCnt; i++) 
	{
		if( theApp.MarkPkg.RotateImage == 180 || theApp.MarkPkg.RotateImage == 270)
		{
			int nRotateidx = OcrCnt - 1 - i; // Reverse Sorting
			m_rtOcrFindChar[i].left		= x + m_Ocr.CharGetOrgX(nRotateidx);
			m_rtOcrFindChar[i].top		= y + m_Ocr.CharGetOrgY(nRotateidx);
			m_rtOcrFindChar[i].right	= x + m_Ocr.CharGetDstX(nRotateidx);
			m_rtOcrFindChar[i].bottom	= y + m_Ocr.CharGetDstY(nRotateidx);
		}
		else
		{
			m_rtOcrFindChar[i].left		= x + m_Ocr.CharGetOrgX(i);
			m_rtOcrFindChar[i].top		= y + m_Ocr.CharGetOrgY(i);
			m_rtOcrFindChar[i].right	= x + m_Ocr.CharGetDstX(i);
			m_rtOcrFindChar[i].bottom	= y + m_Ocr.CharGetDstY(i);
		}
		m_rtOcrFindChar[i].left		-= 1;
		m_rtOcrFindChar[i].top		-= 1;
		m_rtOcrFindChar[i].right	+= 1;
		m_rtOcrFindChar[i].bottom	+= 1;
		pFrame1->EFind.MakeModelArray(1, 2+i, (short)m_rtOcrFindChar[i].left, (short)m_rtOcrFindChar[i].top,
			m_rtOcrFindChar[i].Width(),	m_rtOcrFindChar[i].Height(),
			IMAGE_X_SIZE2,IMAGE_Y_SIZE2);			
		pFrame1->EFind.FindModelArray(1, 2+i, (short)m_rtOcrFindChar[i].left, (short)m_rtOcrFindChar[i].top,
			m_rtOcrFindChar[i].Width(),	m_rtOcrFindChar[i].Height(),
			10, 10, IMAGE_X_SIZE2, IMAGE_Y_SIZE2);
		pImgScrnView2->BorderRect(m_rtOcrFindChar[i], F_LIGHTGREEN);

		theApp.MarkPkg.OcrDistX[i]		= (int)(pFrame1->EFind.ResultX[1][1] - pFrame1->EFind.ResultX[1][2+i]);
		theApp.MarkPkg.OcrDistY[i]		= (int)(pFrame1->EFind.ResultY[1][1] - pFrame1->EFind.ResultY[1][2+i]);
		theApp.MarkPkg.OcrWidth[i]		= m_rtOcrFindChar[i].Width();
		theApp.MarkPkg.OcrHeight[i]		= m_rtOcrFindChar[i].Height();
	}
	
	theApp.MarkPkg.RealInspArea.y1 = 0;
	theApp.MarkPkg.RealInspArea.x1 = 0;
	theApp.MarkPkg.RealInspArea.x2 = 0;
	theApp.MarkPkg.RealInspArea.y2 = 0;
																											
	theApp.MarkPkg.RealInspArea.x1 = m_rtOcrFindChar[0].left;
	theApp.MarkPkg.RealInspArea.y1 = m_rtOcrFindChar[0].top;
	theApp.MarkPkg.RealInspArea.x2 = m_rtOcrFindChar[OcrCnt - 1].right;
	theApp.MarkPkg.RealInspArea.y2 = m_rtOcrFindChar[OcrCnt - 1].bottom;
																																		
	theApp.MarkPkg.RealInspDistx1  = (float)(pFrame1->EFind.ResultX[1][1] - theApp.MarkPkg.RealInspArea.x1);
	theApp.MarkPkg.RealInspDisty1  = (float)(pFrame1->EFind.ResultY[1][1] - theApp.MarkPkg.RealInspArea.y1);
	theApp.MarkPkg.RealInspDistx2  = (float)(pFrame1->EFind.ResultX[1][1] - theApp.MarkPkg.RealInspArea.x2);
	theApp.MarkPkg.RealInspDisty2  = (float)(pFrame1->EFind.ResultY[1][1] - theApp.MarkPkg.RealInspArea.y2);
					
	if( nError > 0 )
		return false;
	
    return true;
}




// OCR Threshold 값 연산하는 루틴 
BYTE CInsp2::GetOcrThreshold(int x,int y,int dx,int dy)
{
	if(x <= 0)    x =1;
	if(x +dx >= IMAGE_X_SIZE2)    return 0;
	if(y <= 0)    y =1;
	if(y +dy >= IMAGE_Y_SIZE2)    return 0;
	
	// eVision Lib를 이용한 Auto Threshold 구하기 
	EImageBW8& Src = pFrame1->EFind.m_Image[1];
	
	EROIBW8 ROI(&Src, x, y, dx, dy);
	UINT32 un32Threshold =0;
	
//	ROI.Save("c:\\00.bmp",E_FILE_FORMAT_AUTO);

	un32Threshold =ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD);

	return (BYTE)un32Threshold;
}


void CInsp2::ApplyOcrParams()
{
	//PRE-VISION
	m_eOcr.SetMatchingMode(OCR_MATCH_NORMALIZED);

    m_eOcr.SetMinCharWidth(theApp.MarkPkg.nMinOCRCharWidth);
	m_eOcr.SetMaxCharWidth(theApp.MarkPkg.nMaxOCRCharWidth);
	m_eOcr.SetMinCharHeight(theApp.MarkPkg.nMinOCRCharHeight);
	m_eOcr.SetMaxCharHeight(theApp.MarkPkg.nMaxOCRCharHeight);
	
	m_eOcr.SetCharSpacing(theApp.MarkPkg.OcrSpace);
	m_eOcr.SetNoiseArea(20);
	m_eOcr.SetCutLargeChars(TRUE);
	m_eOcr.SetRemoveBorder(TRUE);
	
	//dihans_140415 , 수정
	//m_eOcr.SetSegmentationMode(OCR_KEEP_OBJECTS);	//OCR_REPASTE_OBJECTS);
	m_eOcr.SetSegmentationMode(OCR_REPASTE_OBJECTS);	//OCR_REPASTE_OBJECTS);
	
	
	m_eOcr.SetTextColor(OCR_WHITE_ON_BLACK);
	m_eOcr.SetShiftXTolerance(theApp.MarkPkg.OcrShiftX);
	m_eOcr.SetShiftXTolerance(theApp.MarkPkg.OcrShiftY);
	

	//////////////////////////////////////////////////////
	m_Ocr.SetMatchingMode(OCR_MATCH_NORMALIZED);
	
    m_Ocr.SetMinCharWidth(theApp.MarkPkg.nMinOCRCharWidth);
	m_Ocr.SetMaxCharWidth(theApp.MarkPkg.nMaxOCRCharWidth);
	m_Ocr.SetMinCharHeight(theApp.MarkPkg.nMinOCRCharHeight);
	m_Ocr.SetMaxCharHeight(theApp.MarkPkg.nMaxOCRCharHeight);
	
	m_Ocr.SetCharSpacing(theApp.MarkPkg.OcrSpace);
	m_Ocr.SetNoiseArea(20);
	m_Ocr.SetCutLargeChars(TRUE);
	m_Ocr.SetRemoveBorder(TRUE);
	m_Ocr.SetSegmentationMode(OCR_KEEP_OBJECTS);	//OCR_REPASTE_OBJECTS); , OCR_KEEP_OBJECTS
	m_Ocr.SetTextColor(OCR_WHITE_ON_BLACK);
	m_Ocr.SetShiftXTolerance(theApp.MarkPkg.OcrShiftX);
	m_Ocr.SetShiftXTolerance(theApp.MarkPkg.OcrShiftY);

}


//void CInsp2::LoadingFont()
//{
//	CString strLoadFontName;
//	CString strNowFileName;
//	//	strLoadFontName =pFrame1->FileManager.GetNowFileName();
//	strNowFileName ="C:\\HitvWork\\OCRFont\\hitech.ocr";
//	/*
//	if(theApp.MarkPkg.bOCRTeachModeIsAuto)
//	strNowFileName ="C:\\HitvWork\\OCRFont\\HIT-HYNIX-FONT.ocr";
//	else
//	strNowFileName.Format("C:\\HitvWork\\OCRFont\\%s.ocr",strLoadFontName);
//	*/
//	
//	m_Ocr.LoadFont(strNowFileName);
//	if(EFailure())
//	{
//		AfxMessageBox( "FAILED LOADING OCR Font.", MB_OK|MB_ICONSTOP );
//	}
//}

void CInsp2::LoadingFont()
{
	CString strLoadFontName;
	CString strNowFileName;
	//	strLoadFontName =pFrame1->FileManager.GetNowFileName();
	strNowFileName ="C:\\HitvWork\\OCRFont\\Hynix.ocr";
	/*
	if(theApp.MarkPkg.bOCRTeachModeIsAuto)
	strNowFileName ="C:\\HitvWork\\OCRFont\\HIT-HYNIX-FONT.ocr";
	else
	strNowFileName.Format("C:\\HitvWork\\OCRFont\\%s.ocr",strLoadFontName);
	*/
	
	m_Ocr.LoadFont(strNowFileName);
	if(EFailure())
	{
		AfxMessageBox( "OCR Font를 로딩하지 못하였습니다.", MB_OK|MB_ICONSTOP );
	}
}




// Result Write for Pre Vision
void CInsp2::DataWrite()
{
	int Col =theApp.MarkPkg.TrayColNum;
	int Row =theApp.MarkPkg.TrayRowNum;
	int DefCnt=0;
	int DefPosCnt=1;
	int DefData[1000];
	memset(DefData,0,1000);
	for(int c=0; c<Col; c++)
	{
		for(int r=0; r<Row; r++)
		{
			if(ResData[c][r] ==0) 
			{
				DefData[DefCnt] =DefPosCnt;
				DefCnt++;
			}
			DefPosCnt++;
		}
	}
	// DefData[0] =1;
	// DefCnt=1;
	pFrame1->LanInface.WritePreVisData(DefData,DefCnt);
}


float CInsp2::ScoreArrange(float Confidence)
{	
#define		HYNIX_SCORE		50

	float fScoreChange;
	
	fScoreChange = Confidence;
	if( fScoreChange < 0 )
		fScoreChange = 0.0f;
	else
	{
		while( 1 )
		{
			if( fScoreChange < HYNIX_SCORE )
				fScoreChange = fScoreChange + 4;
			
			if( fScoreChange > HYNIX_SCORE )
				break;
		}
	}

	return fScoreChange;	
}

bool CInsp2::InspInMark(int ni,int nj,int nRangeX,int nRangeY)
{

	UINT32 un32Threshold = 0;
	int	PitchX = theApp.MarkPkg.InPkgPitchX;
	int	PitchY = theApp.MarkPkg.InPkgPitchY;
	EImageBW8& Src = pFrame1->EFind.m_Image[1];
	int nLeft,nTop,nRight,nBottom,dx,dy,dimension,per,bkPer;

	int cnt=0,i,j;
	int bkCnt = 0;

	//if( theApp.MarkPkg.RotateImage != 0 )
 //	{
	//	nLeft =  theApp.MarkPkg.InMarkAreaTeachTracker.left	  + (PitchX*ni) - nRangeX;
	//	nTop =  theApp.MarkPkg.InMarkAreaTeachTracker.top	  + (PitchY*nj) - nRangeY;
	//	nRight =  theApp.MarkPkg.InMarkAreaTeachTracker.right	  + (PitchX*ni) - nRangeX;
	//	nBottom =  theApp.MarkPkg.InMarkAreaTeachTracker.bottom	  + (PitchY*nj) - nRangeY;
	//}
	//else
	//{
	//	nLeft =  theApp.MarkPkg.InMarkAreaTeachTracker.left	  + (PitchX*nj) - nRangeX;
	//	nTop =  theApp.MarkPkg.InMarkAreaTeachTracker.top	  + (PitchY*ni) - nRangeY;
	//	nRight =  theApp.MarkPkg.InMarkAreaTeachTracker.right	  + (PitchX*nj) - nRangeX;
	//	nBottom =  theApp.MarkPkg.InMarkAreaTeachTracker.bottom	  + (PitchY*ni) - nRangeY;
	//}

	//dihans_140215 , 통신으로 부터 받은 ToVi.txt 에 검사 스킵 커맨드가 있으면 리턴함.
	CString strMsg;
	//if( TRUE == pFrame1->LanInface.IsInMarkSkip() )
	//{
	//	strMsg.Format("In Mark Skip");
	//	pImgScrnView2->TextOut(nLeft+10, nTop+10, (LPCTSTR)strMsg, F_LIGHTGREEN, F_LIGHTGREEN, 25, F_LIGHTGREEN);
	//	return true;
	//}

	//dx =  theApp.MarkPkg.InMarkAreaTeachTracker.right - theApp.MarkPkg.InMarkAreaTeachTracker.left + (nRangeX*2);
	//dy =  theApp.MarkPkg.InMarkAreaTeachTracker.bottom - theApp.MarkPkg.InMarkAreaTeachTracker.top  + (nRangeY*2);
	//dimension = (dx) * (dy);

	if(m_TestMode)
	{
		if( (pFrame1->bABoard) || (bWithOutGrab == TRUE))
		{

				nLeft = theApp.MarkPkg.INUnitAreaBox[0].x1 + (PitchX*ni) + theApp.MarkPkg.nPreMarkLeftDist;
				nTop =  theApp.MarkPkg.INUnitAreaBox[0].y1 + (PitchY*nj) + theApp.MarkPkg.nPreMarkTopDist;
				nRight = theApp.MarkPkg.INUnitAreaBox[0].x2 + (PitchX*ni) - theApp.MarkPkg.nPreMarkRightDist;
				nBottom = theApp.MarkPkg.INUnitAreaBox[0].y2 + (PitchY*nj) - theApp.MarkPkg.nPreMarkBottomDist;
		}
		else
		{
			if(theApp.MarkPkg.bChkPreEdge == TRUE)
			{
				nLeft = In_EdgeRect.left + theApp.MarkPkg.nPreMarkLeftDist;
				nTop = In_EdgeRect.top + theApp.MarkPkg.nPreMarkTopDist;
				nRight = In_EdgeRect.right - theApp.MarkPkg.nPreMarkRightDist;
				nBottom = In_EdgeRect.bottom - theApp.MarkPkg.nPreMarkBottomDist;
			}
			else
			{
				nLeft = theApp.MarkPkg.INUnitAreaBox[0].x1 + (PitchX*ni) + theApp.MarkPkg.nPreMarkLeftDist;
				nTop =  theApp.MarkPkg.INUnitAreaBox[0].y1 + (PitchY*nj) + theApp.MarkPkg.nPreMarkTopDist;
				nRight = theApp.MarkPkg.INUnitAreaBox[0].x2 + (PitchX*ni) - theApp.MarkPkg.nPreMarkRightDist;
				nBottom = theApp.MarkPkg.INUnitAreaBox[0].y2 + (PitchY*nj) - theApp.MarkPkg.nPreMarkBottomDist;
			}
		}
	}
	else
	{
		if(theApp.MarkPkg.bChkPreEdge == TRUE)
		{
			nLeft = In_EdgeRect.left + theApp.MarkPkg.nPreMarkLeftDist;
			nTop = In_EdgeRect.top + theApp.MarkPkg.nPreMarkTopDist;
			nRight = In_EdgeRect.right - theApp.MarkPkg.nPreMarkRightDist;
			nBottom = In_EdgeRect.bottom - theApp.MarkPkg.nPreMarkBottomDist;
		}
		else
		{
			nLeft = theApp.MarkPkg.INUnitAreaBox[0].x1 + (PitchX*nj) + theApp.MarkPkg.nPreMarkLeftDist;
			nTop =  theApp.MarkPkg.INUnitAreaBox[0].y1 + (PitchY*ni) + theApp.MarkPkg.nPreMarkTopDist;
			nRight = theApp.MarkPkg.INUnitAreaBox[0].x2 + (PitchX*nj) - theApp.MarkPkg.nPreMarkRightDist;
			nBottom = theApp.MarkPkg.INUnitAreaBox[0].y2 + (PitchY*ni) - theApp.MarkPkg.nPreMarkBottomDist;
		}
	}


	dx = nRight - nLeft;
	dy = nBottom - nTop;
	dimension = (dx) * (dy);
    
	for( i= nLeft; i< nLeft + dx; i++)	
	{
		for( j= nTop; j< nTop + dy; j++) 
		{
			if(nLeft<0 || nTop<0 ) continue;
			if(nRight>IMAGE_X_SIZE2 ||nBottom>IMAGE_Y_SIZE2) continue;
			if(pFrame1->bABoard)
			{
				if(pFrame1->Board.InspImg2[i +j*IMAGE_X_SIZE2] > theApp.MarkPkg.nInMarkOffset )
				{
					cnt++;
					pImgScrnView2->SetPixel(i,j,F_WHITE);
				}
				if(pFrame1->Board.InspImg2[i +j*IMAGE_X_SIZE2] < theApp.MarkPkg.nInMarkOffset)
				{
					bkCnt++;
					
				}				
			}
			else
			{
				if(pFrame1->MBoard.InspImg2[i +j*IMAGE_X_SIZE2] > theApp.MarkPkg.nInMarkOffset )
				{
					cnt++;
					pImgScrnView2->SetPixel(i,j,F_WHITE);
				}
				if(pFrame1->MBoard.InspImg2[i +j*IMAGE_X_SIZE2] < theApp.MarkPkg.nInMarkOffset)
				{
					bkCnt++;
					
				}				
			}
		
		}
	}
 	if(dimension==0) 
	{
		return false;
	}

	if(cnt == 0)
	{
		per = 0;
	}
	else 
	{
		per = (cnt*100)/dimension;
	}
	
	if(bkCnt == 0)
	{
		bkPer = 0;
	}
	else 
	{
		bkPer = (bkCnt*100)/dimension;
	}
	CString strThreshold;	
	if(cnt > theApp.MarkPkg.nInMarkRatio)
	{
		strThreshold.Format("Num = %d", cnt);
		pImgScrnView2->TextOut(nLeft+10, nTop+10, (LPCTSTR)strThreshold, F_RED, F_RED, 15, FW_HEAVY);
		for(int m = 0;m<2;m++)
		{
			pImgScrnView2->BorderRect(nLeft - m, nTop - m, nLeft + dx + m, nTop + dy + m, F_RED);
		}
		return false;
	}
	else
	{
		strThreshold.Format("Num = %d", cnt);
		pImgScrnView2->TextOut(nLeft+10, nTop+10, (LPCTSTR)strThreshold, F_LIGHTGREEN, F_LIGHTGREEN, 15, FW_HEAVY);
		for(int m = 0;m<2;m++)
		{
			pImgScrnView2->BorderRect(nLeft - m, nTop - m, nLeft + dx + m, nTop + dy + m, F_LIGHTGREEN);
		}
	}
	return true;
}


//BOOL CInsp2::SetPreOcrAutoTeach(CRect rcRect,CRect& rcReturn)
//{
//	CString strMsg;
//	CRect rcTemp;
//	rcTemp = rcRect;
//	int nX = 0;
//	int nY = 0;
//	int nDx = 0;
//	int nDy = 0;
//	
//	EImageBW8& Src = pFrame1->EFind.m_Image[1];
//	
//	EImageBW8 eImg;
//	EROIBW8 eRoi;	
//	
//	eRoi.Attach(&Src);
//
//	CRect rcArea;
//	//dihans_150624 , OCR 오토티칭 영역 재설정.
//	/*
//	rcArea.left = m_rcOcrGroupOutter.left;
//	rcArea.top = m_rcOcrGroupOutter.top;
//	rcArea.right = m_rcOcrGroupOutter.right;
//	rcArea.bottom = m_rcOcrGroupOutter.bottom;
//	rcArea.InflateRect(15,15);
//	*/
//	rcArea = rcRect;
//
//	eRoi.SetPlacement(rcArea.left,rcArea.top,rcArea.Width(),rcArea.Height());
//	pImgScrnView2->BorderRect((short)rcArea.left, (short)rcArea.top,(short)rcArea.right, (short)rcArea.bottom, F_MAGENTA);
//	pFrame1->EFind.MakeModelArray(1, 1, (short)rcArea.left, (short)rcArea.top, rcArea.Width(), rcArea.Height(), IMAGE_X_SIZE2, IMAGE_Y_SIZE2);
//
//	pFrame1->Board.Insp2.SetOcrRefImage(rcArea); 
//	
//	rcReturn = rcArea;
//	eRoi.Detach();
//
////	OutputDebugString("[PGM] SetPreOcrAutoTeach End");
//	return TRUE;
//}

BOOL CInsp2::SetPreOcrAutoTeach(CRect rcRect,CRect& rcOutter)
{
	CRect rcTemp;
	rcTemp = rcRect;
	int nX = 0;
	int nY = 0;
	int nDx = 0;
	int nDy = 0;

	//rcTemp.InflateRect(10,5);
	pImgScrnView2->BorderRect(rcTemp.left, rcTemp.top,rcTemp.right, rcTemp.bottom, F_MAGENTA);

	EImageBW8& Src = pFrame1->EFind.m_Image[1];
	
	EImageBW8 eImg;
	EROIBW8 eRoi;	//(&Src,rcTemp.left,rcTemp.top,rcTemp.Width(),rcTemp.Height());

	eRoi.Attach(&Src);
	eRoi.SetPlacement(rcTemp.left,rcTemp.top,rcTemp.Width(),rcTemp.Height());

	eImg.SetSize(rcTemp.Width(),rcTemp.Height());
	
	ImgOper(IMG_COPY,&eRoi,&eImg);
	//eImg.Draw(pFrame1->GetDC()->m_hDC,1.f,1.f);
	
	int nGv = ImgAutoThreshold(&eImg,IMG_MIN_RESIDUE_THRESHOLD) + 10;
	//int nGv = ImgAutoThreshold(&eImg,IMG_RELATIVE_THRESHOLD, 0.80f);

	//상위 10%를 가져와서 어두우면 건너뜀...
	if( nGv < 40 )
	{
		CString strTemp;
		strTemp.Format(_T("[CInsp2 :: SetPreOcrAutoTeach] Font GV Low.. AutoTeach Pass : %d < 40"), nGv );
		pFrame1->WriteLog(strTemp);	
		return FALSE;
	}

	//int nCount = FindBlobObject(eImg,230,m_arBlob,1,20,10,180);
	int nCount = FindBlobObject(eImg,nGv,m_arBlob,1,theApp.MarkPkg.nMinOCRCharWidth,theApp.MarkPkg.nMinOCRCharHeight,10);
	
	CRect rcBlob(0,0,0,0);
	CString strData1;

	if( nCount > 0 )
	{
		if( theApp.MarkPkg.RotateImage == 90  )
			std::partial_sort( m_arBlob.begin(), m_arBlob.end(),m_arBlob.end(), comp_less_top() );
		else if ( theApp.MarkPkg.RotateImage == 180 )
			std::partial_sort( m_arBlob.begin(), m_arBlob.end(),m_arBlob.end(), comp_less_right() );
		else if ( theApp.MarkPkg.RotateImage == 270 )
			std::partial_sort( m_arBlob.begin(), m_arBlob.end(),m_arBlob.end(), comp_less_bottom() );
		else
			std::partial_sort( m_arBlob.begin(), m_arBlob.end(),m_arBlob.end(), comp_less_left() );

		for( int m = 0 ; m < m_arBlob.size() ;m++ )
		{
			pImgScrnView2->BorderRect(rcTemp.left + m_arBlob[m].x, 
									rcTemp.top + m_arBlob[m].y, 
									rcTemp.left + m_arBlob[m].x+m_arBlob[m].width,
									rcTemp.top + m_arBlob[m].y+m_arBlob[m].height, F_LIGHTRED);
			
			if( m == 0 )
			{
				rcBlob.left = m_arBlob[m].x;
				rcBlob.top = m_arBlob[m].y;
				rcBlob.right = m_arBlob[m].x + m_arBlob[m].width;
				rcBlob.bottom = m_arBlob[m].y + m_arBlob[m].height;
			}
			else
			{
				if( rcBlob.left > m_arBlob[m].x )
					rcBlob.left = m_arBlob[m].x;
				
				if( rcBlob.top > m_arBlob[m].y )
					rcBlob.top = m_arBlob[m].y;
				
				if( rcBlob.right < m_arBlob[m].x + m_arBlob[m].width)
					rcBlob.right = m_arBlob[m].x + m_arBlob[m].width;
				
				if( rcBlob.bottom < m_arBlob[m].y + m_arBlob[m].height )
					rcBlob.bottom = m_arBlob[m].y + m_arBlob[m].height;
			}

			//검사 갯수 이상 일때 break;
			if( m >= theApp.MarkPkg.InspOcrNum - 1 )
				break;
		}
	}
	else 
	{
		return FALSE;
	}

	CRect rcArea;
	rcArea.left = rcTemp.left + rcBlob.left;
	rcArea.top = rcTemp.top + rcBlob.top;
	rcArea.right = rcTemp.left + rcBlob.left + rcBlob.Width() + 1;
	rcArea.bottom = rcTemp.top + rcBlob.top + rcBlob.Height() + 1;

	rcArea.InflateRect(3,3);

	rcOutter = rcArea;

	pImgScrnView2->BorderRect(rcArea.left, rcArea.top,rcArea.right, rcArea.bottom, F_MAGENTA);

	//InspOcr(true, rcArea.left,rcArea.top,rcArea.Width(),rcArea.Height());
	//pFrame1->Board.Insp2.SetOcrRefImage(rcArea); 

	//ErrMessage("Pre : OCR auto teach - ok",1);
	//pFrame1->AutoTeachDlg.SetCheckPreAuto(false);

	return TRUE;
}


LONG CInsp2::FindBlobObject(EImageBW8& eImgBlob,BYTE thresh,BLOB_ARRAY& ptArray,int nType,int nSizeX,int nSizeY,int nArea)
{
    //EImageBW8& Src = m_eImgBlob;
	int Orgx,Orgy;
	
    //EROIBW8 ROI(&Src, r.left, r.top, r.Width(),r.Height());
	ECodedImage eCodedImage;
	CString strMsg;
	
	if(nType == 0)
	{//black
		eCodedImage.SetWhiteClass(0);
		eCodedImage.SetBlackClass(1);
	}
	else
	{//white
		eCodedImage.SetWhiteClass(1);
		eCodedImage.SetBlackClass(0);
	}
	
	eCodedImage.SetThreshold(thresh);
	eCodedImage.SetConnexity(OBJ_CONNEXITY_8);
	
	//eCodedImage.BuildObjects(&ROI);
	eCodedImage.BuildObjects(&eImgBlob);
	int nCount = eCodedImage.GetNumSelectedObjects();
	if( nCount <= 0 )
		return 0;
	
	Orgx = 0; Orgy=0;
	//eCodedImage.SelectObjectsUsingPosition(&ROI, OBJ_INSERT_IN);
	//eCodedImage.AnalyseObjects(OBJ_AREA, OBJ_CONTOUR_X,OBJ_CONTOUR_Y, OBJ_LIMIT_WIDTH, OBJ_LIMIT_HEIGHT, OBJ_ELLIPSE_ANGLE);
	//eCodedImage.SelectAllObjects();
	
	eCodedImage.AnalyseObjects(OBJ_AREA, OBJ_CONTOUR_X,OBJ_CONTOUR_Y, OBJ_LIMIT_WIDTH, OBJ_LIMIT_HEIGHT, OBJ_ELLIPSE_ANGLE);
	eCodedImage.SelectObjectsUsingFeature(OBJ_AREA, (INT32)5, (INT32)3000000, OBJ_REMOVE_OUT_OF_RANGE);
	
	//eCodedImage.SortObjectsUsingFeature(OBJ_AREA, OBJ_SORT_DESCENDING);
	////////////////////////////////////
	
	EListItem* pObject;
	
    FLOAT32 cx,cy; 
	FLOAT32 Width,Height;
	FLOAT32 Area;
	
	pObject = eCodedImage.GetFirstObjPtr();
	
    ptArray.clear();
	BLOB_OBJECT Blob;
	LONG blobcnt=0;
	BOOL bSelected = FALSE;
	int nNum = 0;
	
	for (INT32 n32Count= 0; n32Count < nCount; n32Count++)
	{ 
		eCodedImage.IsObjectSelected(n32Count,bSelected);
		
		if( !bSelected )
		{
			pObject = eCodedImage.GetNextObjPtr(pObject);
			continue;
		}
		
		eCodedImage.GetObjectFeature(OBJ_LIMIT_WIDTH,   n32Count,Width);
		eCodedImage.GetObjectFeature(OBJ_LIMIT_HEIGHT,  n32Count,Height);
		eCodedImage.GetObjectFeature(OBJ_AREA,  n32Count,Area);
		
		if( (Width < nSizeX || Height < nSizeY) )// || Area < nArea )
		{
			pObject = eCodedImage.GetNextObjPtr(pObject);
			continue;
		}
		
		eCodedImage.GetObjectFeature(OBJ_LIMIT_CENTER_X,n32Count,cx);
		eCodedImage.GetObjectFeature(OBJ_LIMIT_CENTER_Y,n32Count,cy);
		eCodedImage.GetObjectFeature(OBJ_AREA,n32Count,nNum);
		
		Blob.x      = Orgx + cx - (int)(Width / 2.0);
		Blob.y      = Orgy + cy - (int)(Height / 2.0);
		Blob.width  = Width;
		Blob.height = Height;
		Blob.nArea  = (int)Area;
		ptArray.push_back( Blob ); 
		
		strMsg.Format("[PGM] Index : %d [Width : %.2f, Height : %.2f]",blobcnt,Blob.width, Blob.height);
		
		pObject= eCodedImage.GetNextObjPtr(pObject);
		blobcnt++;
		
	}
	
	return blobcnt;
}


void CInsp2::SetOcrRefImage(CRect rcRect)
{
	
	BYTE* ReferImg =new BYTE[IMAGE_X_SIZE2 *IMAGE_Y_SIZE2];
	memset(ReferImg, 0, IMAGE_X_SIZE2 *IMAGE_Y_SIZE2);
	if(pFrame1->bABoard)
	{
		memcpy(ReferImg,pFrame1->Board.InspImg2,IMAGE_X_SIZE2 *IMAGE_Y_SIZE2);		
	}
	else
	{
		memcpy(ReferImg,pFrame1->MBoard.InspImg2,IMAGE_X_SIZE2 *IMAGE_Y_SIZE2);
	}
	
	box Refb;
	Refb.x1 =rcRect.left;
	Refb.y1 =rcRect.top ;
	Refb.x2 =rcRect.right ;
	Refb.y2 =rcRect.bottom ;
	
	Refb.x2 -=((Refb.x2 -Refb.x1) %4);
	Refb.y2 -=((Refb.y2 -Refb.y1) %4);		
	
	pFrame1->TeachProc.BuildOcrReferImg( ReferImg, Refb);
	pFrame1->OcrRefer.ReBuildMarkReferImg(Refb, ReferImg);
	
	if(ReferImg != NULL)
	{
		delete[] ReferImg;
		ReferImg =NULL;
	}
}


BOOL CInsp2::InletAutoTeach()
{
	int sx = 0,sy = 0, dx = 0, dy = 0, ddx = 0, ddy = 0;

	if( theApp.MarkPkg.InPkgRangeX < MIN_IN_PKG_RANGE_X )
		theApp.MarkPkg.InPkgRangeX = MIN_IN_PKG_RANGE_X;
	
	if( theApp.MarkPkg.InPkgRangeY < MIN_IN_PKG_RANGE_Y )
		theApp.MarkPkg.InPkgRangeY = MIN_IN_PKG_RANGE_Y;

	int SeaChX		 = theApp.MarkPkg.InPkgRangeX;
	int SeaChY		 = theApp.MarkPkg.InPkgRangeY;
	int PitchX		 = theApp.MarkPkg.InPkgPitchX;
	int PitchY		 = theApp.MarkPkg.InPkgPitchY;

	int nInc = 0;
	BOOL bResult = FALSE, bBreak = FALSE;
	CString strTemp;
	CRect rcOcr;

	int nNum = 0;
	CString strMsg;

	for(int col = 0; col < theApp.MarkPkg.PkgCol; col++)
	{
		for(int row = 0; row < theApp.MarkPkg.PkgRow; row++)
		{	

			sx =  theApp.MarkPkg.OcrAreaTrack.left	   + (PitchX*row) - SeaChX;
			sy =  theApp.MarkPkg.OcrAreaTrack.top	   + (PitchY*col) - SeaChY;
			dx =  theApp.MarkPkg.OcrAreaTrack.Width()  + (SeaChX*2);
			dy =  theApp.MarkPkg.OcrAreaTrack.Height() + (SeaChY*2);		
			
			
// 			pFrame1->EFind.FindModelArray(1, 1, sx, sy, dx, dy, 0, 0, IMAGE_X_SIZE2, IMAGE_Y_SIZE2); 
// 			strTemp.Format("1'st %d%%", int(pFrame1->EFind.ResultScore[1][1]) );
// 			pImgScrnView2->TextOut( sx + dx + 2, sy+dy/2, strTemp, F_YELLOW, F_YELLOW, 10, true);
// 			
// 			//dihans_131115 , theApp.MarkPkg.nOcrCharRatio를 고정값으로 전환
// 			float fOcrCharRatio = 25.f;
// 			if( pFrame1->EFind.ResultScore[1][1] < fOcrCharRatio )	// Blob Finding
// 			{	
// 				pFrame1->EFind.FindModelArray(1, 1, sx, sy, dx, dy, 10, 10, IMAGE_X_SIZE2, IMAGE_Y_SIZE2); 
// 				strTemp.Format("1'st %d%%", int(pFrame1->EFind.ResultScore[1][1]) );
// 				pImgScrnView2->TextOut( sx + dx + 2, sy+dy/2, strTemp, F_YELLOW, F_LIGHTBLUE, 10, true);
// 
// 				if( pFrame1->EFind.ResultScore[1][1] < fOcrCharRatio )	// Blob Finding
// 				{	
// 					continue;
// 				}
// 			}
// 
// 			if( pFrame1->EFind.ResultScore[1][1] >= fOcrCharRatio )	// Blob Finding
// 			{	
// 				rcOcr.left  = sx;
// 				rcOcr.top  = pFrame1->EFind.ResultY[1][1] - (theApp.MarkPkg.OcrAreaTrack.Height()/2);
// 				rcOcr.right = sx + dx;
// 				rcOcr.bottom = rcOcr.top+theApp.MarkPkg.OcrAreaTrack.Height();
// 
// 				//pImgScrnView2->BorderRect(rcOcr, F_LIGHTGREEN);
// 			}
			

			CRect rcResult;
			CRect rcModel;
			rcOcr.left = sx;
			rcOcr.top = sy;
			rcOcr.right = sx + dx;
			rcOcr.bottom = sy + dy;

			bResult = SetPreOcrAutoTeach(rcOcr,rcResult);
			
			if( bResult == FALSE )
			{
				continue;
			}
			else
			{
				
				CString strTemp;
				strTemp.Format("[PGM] OCR Auto Teach %d , %d",col,row);
				pFrame1->AutoTeachDlg.SetCheckPreAuto(false);
				rcResult.InflateRect(20,20);

				rcModel = rcResult;

				//pFrame1->EFind.ImageTransfer(1, IMAGE_X_SIZE2, IMAGE_Y_SIZE2, InspRealImg);    //실제 검사시
				pFrame1->EFind.MakeModelArray(1, 1, (short)rcModel.left, (short)rcModel.top, rcModel.Width(), rcModel.Height(), IMAGE_X_SIZE2, IMAGE_Y_SIZE2);

				SetOcrAreaTrack(rcResult.left,rcResult.top,rcResult.Width(),rcResult.Height());

				bBreak = TRUE;
				break;
			}

			nNum++;
		}

		if( bBreak == TRUE )
			break;
	}

	CString m_szSendStr;
	m_szSendStr.Format("!ATH%%003%%MOK");
	pImgScrnView1->m_pNetWallTalk->SendData((BYTE*)(LPCTSTR)m_szSendStr, strlen((LPCTSTR)m_szSendStr));

	return TRUE;
}


BOOL CInsp2::InletAutoTeach(int nCol, int nRow)
{
	CString strMsg;
	int sx = 0,sy = 0, dx = 0, dy = 0, ddx = 0, ddy = 0;

	if( theApp.MarkPkg.InPkgRangeX < MIN_IN_PKG_RANGE_X )
		theApp.MarkPkg.InPkgRangeX = MIN_IN_PKG_RANGE_X;
	
	if( theApp.MarkPkg.InPkgRangeY < MIN_IN_PKG_RANGE_Y )
		theApp.MarkPkg.InPkgRangeY = MIN_IN_PKG_RANGE_Y;

	int SeaChX		 = theApp.MarkPkg.InPkgRangeX;
	int SeaChY		 = theApp.MarkPkg.InPkgRangeY;
	int PitchX		 = theApp.MarkPkg.InPkgPitchX;
	int PitchY		 = theApp.MarkPkg.InPkgPitchY;

	int nInc = 0;
	BOOL bResult = FALSE, bBreak = FALSE;
	CString strTemp;
	CRect rcOcr;

	int nNum = 0;
	int col = nCol;
	int row = nRow;

	CRect rcRect = m_rcOcrGroupOutter;
	sx =  rcRect.left;
	sy =  rcRect.top;
	dx =  rcRect.right - rcRect.left;
	dy =  rcRect.bottom - rcRect.top;

	CRect rcResult;
	CRect rcModel;
	
	//dihans_150624 , OCR 오토티칭 영역을 메뉴얼 티칭 했던 영역으로 수정함.
	/*
	rcOcr.left = sx;
	rcOcr.top = sy;
	rcOcr.right = sx + dx;
	rcOcr.bottom = sy + dy;

	rcOcr.InflateRect(20,20);
	*/

	rcOcr.left = (LONG)(pFrame1->EFind.ResultX[1][1] - (theApp.MarkPkg.OcrAreaTrack.Width() / 2));
	rcOcr.top = (LONG)(pFrame1->EFind.ResultY[1][1] - (theApp.MarkPkg.OcrAreaTrack.Height() / 2));
	rcOcr.right = rcOcr.left + theApp.MarkPkg.OcrAreaTrack.Width();
	rcOcr.bottom = rcOcr.top + theApp.MarkPkg.OcrAreaTrack.Height();

	pImgScrnView2->BorderRect(rcOcr, F_LIGHTCYAN);

	bResult = SetPreOcrAutoTeach(rcOcr,rcResult);
	
	if( bResult == FALSE )
	{
		return FALSE;
	}
	else
	{
		
		CString strTemp;
		strTemp.Format("[PGM] OCR Auto Teach %d , %d",col,row);
		pFrame1->AutoTeachDlg.SetCheckPreAuto(false);
		//rcResult.InflateRect(10,10);

		rcModel = rcResult;

		pFrame1->EFind.MakeModelArray(1, 1, (short)rcModel.left,(short)rcModel.top,rcModel.Width(),rcModel.Height(), IMAGE_X_SIZE2, IMAGE_Y_SIZE2);

		//SetOcrAreaTrack(rcResult.left,rcResult.top,rcResult.Width(),rcResult.Height(),nCol,nRow);		//dihans_150624 , OCR 트래커에 넣어주는 부분 뺌..
	}

	CString m_szSendStr;
	m_szSendStr.Format("!ATH%%003%%MOK");
	pImgScrnView1->m_pNetWallTalk->SendData((BYTE*)(LPCTSTR)m_szSendStr, strlen((LPCTSTR)m_szSendStr));

	return TRUE;
}


void CInsp2::SetOcrAreaTrack(int nX, int nY, int nWidth, int nHeight)
{
	int nCol = 0;
	int nRow = 0;
	int nMarkRight = theApp.MarkPkg.InMarkAreaTeachTracker.right;
	int nMarkBottom = theApp.MarkPkg.InMarkAreaTeachTracker.bottom;
	int nPosX0 = nX + nWidth;
	int nPosY0 = nY + nHeight;
	pImgScrnView2->CrossDraw(nPosX0,nPosY0,20, F_YELLOW);
	int nPosX1 = 0;
	int nPosY1 = 0;
	CString strMsg;
	
	float fDist = 100000.f;
	float fTemp = 0.f;
	for(int col = 0; col < theApp.MarkPkg.PkgCol; col++)
	{
		for(int row = 0; row < theApp.MarkPkg.PkgRow; row++)
		{	
			nPosX1 = nMarkRight + (theApp.MarkPkg.InPkgPitchX*row);
			nPosY1 = nMarkBottom + (theApp.MarkPkg.InPkgPitchY*col);
			
			fTemp = (float)sqrt( (abs(nPosX0 - nPosX1)*abs(nPosX0 - nPosX1)) + (abs(nPosY0 - nPosY1)*abs(nPosY0 - nPosY1)) );
			if( fTemp < fDist )
			{
				fDist = fTemp;
				nCol = col;
				nRow = row;
				strMsg.Format("col : %d, row : %d",col,row);
			}

		}
	}

	//좌상이 기준이므로 뺌.
	theApp.MarkPkg.OcrAreaTrack.left = nX - (theApp.MarkPkg.InPkgPitchX*nRow);
	theApp.MarkPkg.OcrAreaTrack.top = nY - (theApp.MarkPkg.InPkgPitchY*nCol);
	theApp.MarkPkg.OcrAreaTrack.right = theApp.MarkPkg.OcrAreaTrack.left + nWidth;
	theApp.MarkPkg.OcrAreaTrack.bottom = theApp.MarkPkg.OcrAreaTrack.top + nHeight;

	pImgScrnView2->BorderRect(theApp.MarkPkg.OcrAreaTrack, F_LIGHTBLUE);
	
}

void CInsp2::SetOcrAreaTrack(int nX, int nY, int nWidth, int nHeight,int nCol,int nRow)
{
	int nTempCol = 0;
	int nTempRow = 0;
	int nMarkRight = theApp.MarkPkg.InMarkAreaTeachTracker.right;
	int nMarkBottom = theApp.MarkPkg.InMarkAreaTeachTracker.bottom;
	int nPosX0 = nX + nWidth;
	int nPosY0 = nY + nHeight;
	pImgScrnView2->CrossDraw(nPosX0,nPosY0,20, F_YELLOW);
	int nPosX1 = 0;
	int nPosY1 = 0;
	CString strMsg;
	
	float fDist = 100000.f;
	float fTemp = 0.f;
	nPosX1 = nMarkRight + (theApp.MarkPkg.InPkgPitchX*nRow);
	nPosY1 = nMarkBottom + (theApp.MarkPkg.InPkgPitchY*nCol);
	
	/*
	fTemp = sqrt( (abs(nPosX0 - nPosX1)*abs(nPosX0 - nPosX1)) + (abs(nPosY0 - nPosY1)*abs(nPosY0 - nPosY1)) );
	if( fTemp < fDist )
	{
		fDist = fTemp;
		nCol = col;
		nRow = row;
		strMsg.Format("col : %d, row : %d",col,row);
	}
	*/
	
	//좌상이 기준이므로 뺌.
	theApp.MarkPkg.OcrAreaTrack.left = nX - (theApp.MarkPkg.InPkgPitchX*nRow);
	theApp.MarkPkg.OcrAreaTrack.top = nY - (theApp.MarkPkg.InPkgPitchY*nCol);
	theApp.MarkPkg.OcrAreaTrack.right = theApp.MarkPkg.OcrAreaTrack.left + nWidth;
	theApp.MarkPkg.OcrAreaTrack.bottom = theApp.MarkPkg.OcrAreaTrack.top + nHeight;
	
	pImgScrnView2->BorderRect(theApp.MarkPkg.OcrAreaTrack, F_LIGHTBLUE);
	
}


/*
BOOL CInsp2::InspectOcrInArea(CRect rcRect)
{

	int nX = rcRect.left;
	int nY = rcRect.top;
	int nDx = rcRect.Width();
	int nDy = rcRect.Height();
	int sx,sy,ddx,ddy;
	int nRangeX = theApp.MarkPkg.InPkgRangeX;
	int nRangeY = theApp.MarkPkg.InPkgRangeY;

	//pImgScrnView2->BorderRect(rcRect, F_LIGHTGREEN);
	CRect rcModelArea;
	rcModelArea = rcRect;
	rcModelArea.InflateRect(nRangeX,nRangeY);
	pFrame1->EFind.FindModelArray(1, 1, rcModelArea.left,rcModelArea.top,rcModelArea.Width(),rcModelArea.Height(), 0,0, IMAGE_X_SIZE2, IMAGE_Y_SIZE2); 

	CRect rcRoi;
	if( pFrame1->EFind.ResultScore[1][1] >= theApp.MarkPkg.nOcrCharRatio )	// Blob Finding
	{	
		sx  = rcModelArea.left;
		sy  = pFrame1->EFind.ResultY[1][1] - (rcRect.Height() / 2);
		ddx = rcModelArea.Width();
		ddy = rcRect.Height();

		rcRoi.left	= sx;
		rcRoi.right	= sx + ddx;
		rcRoi.top	= sy;
		rcRoi.bottom = sy + ddy;

		rcRoi.InflateRect(0,10);
	
	}
	else
	{
		sx  = rcModelArea.left;
		sy  = rcModelArea.top;
		ddx = rcModelArea.Width();
		ddy = rcModelArea.Height();

		rcRoi.left	= sx;
		rcRoi.right	= sx + ddx;
		rcRoi.top	= sy;
		rcRoi.bottom = sy + ddy;
	}

	pImgScrnView2->BorderRect(rcRoi, F_MAGENTA);

	EImageBW8& Src = pFrame1->EFind.m_Image[1];
	ApplyOcrParams();

	EROIBW8 eRoi;
	eRoi.Attach(&Src);
	eRoi.SetPlacement(rcRoi.left,rcRoi.top,rcRoi.Width(),rcRoi.Height());

	UINT32 un32Class = OCR_ALL_CLASSES;//OCR_DIGIT | OCR_UPPERCASE;	//OCR_ALL_CLASSES;
	memset(m_szOCRRecoText,0,256);

	UINT32 un32Threshold = ImgAutoThreshold(&eRoi, IMG_MIN_RESIDUE_THRESHOLD);
	int nLimit = 17;
	int nOcrCnt = 0;
	int nError = 0;
	BOOL bResult = FALSE;
	CRect rcChar;

	//first
	m_eOcr.SetThreshold(un32Threshold);
	m_eOcr.Recognize(&eRoi, OCR_NUMBER,un32Class,m_szOCRRecoText);
	
	nOcrCnt = m_eOcr.GetNumChars();
	
	if( nOcrCnt >= theApp.MarkPkg.InspOcrNum )
	{
		nError = 0;
		m_rcOcrGroupOutter = CRect(0,0,0,0);
		for(int j = 0; j < theApp.MarkPkg.InspOcrNum; j++) 
		{
			rcChar.left   = rcRoi.left + m_eOcr.CharGetOrgX(j);
			rcChar.top    = rcRoi.top + m_eOcr.CharGetOrgY(j);
			rcChar.right  = rcRoi.left + m_eOcr.CharGetDstX(j);
			rcChar.bottom = rcRoi.top + m_eOcr.CharGetDstY(j);
			pImgScrnView2->BorderRect(rcChar, F_LIGHTGREEN);

			if(theApp.MarkPkg.ManualOcrChar[j] != m_szOCRRecoText[j])
			{
				nError++;
			}
			else
			{
				pImgScrnView2->TextOut( rcChar.left, rcChar.top - 30, theApp.MarkPkg.ManualOcrChar[j], F_LIGHTGREEN, F_LIGHTGREEN, 20);			
				
				if( j == 0 )
					m_rcOcrGroupOutter = rcChar;
				else
					MakeOcrGroupOutter(rcChar);		//오토 티칭시 사용 할 영역 만들기
			}
			
		}

		if( nError == 0 )
		{
			return TRUE;
		}

	}	
	
	int nGv = 0;
	//OCR은 threshold에 민감하기 때문에 실패시 threshold를 바꾸어 주며 검사함.
	for( int i = un32Threshold - nLimit; i < un32Threshold + nLimit; i += 3 )
	{
		nGv = i;
		if( nGv <= 0 || nGv >= 255 )
			nGv = 1;

		m_eOcr.SetThreshold(nGv);
		m_eOcr.Recognize(&eRoi, OCR_NUMBER,un32Class,m_szOCRRecoText);
		
		nOcrCnt = m_eOcr.GetNumChars();
		
		if( nOcrCnt < theApp.MarkPkg.InspOcrNum )
			continue;

		nError = 0;
		m_rcOcrGroupOutter = CRect(0,0,0,0);
		for(int j = 0; j < theApp.MarkPkg.InspOcrNum; j++) 
		{
			rcChar.left   = rcRoi.left + m_eOcr.CharGetOrgX(j);
			rcChar.top    = rcRoi.top + m_eOcr.CharGetOrgY(j);
			rcChar.right  = rcRoi.left + m_eOcr.CharGetDstX(j);
			rcChar.bottom = rcRoi.top + m_eOcr.CharGetDstY(j);
			pImgScrnView2->BorderRect(rcChar, F_LIGHTGREEN);

			if(theApp.MarkPkg.ManualOcrChar[j] != m_szOCRRecoText[j])
			{
				nError++; 
			}
			else
			{
				pImgScrnView2->TextOut( rcChar.left, rcChar.top - 30, theApp.MarkPkg.ManualOcrChar[j], F_LIGHTGREEN, F_LIGHTGREEN, 20);	

				if( j == 0 )
					m_rcOcrGroupOutter = rcChar;
				else
					MakeOcrGroupOutter(rcChar);
			}

		}

		if( nError == 0 )
		{
			bResult = TRUE;
			break;
		}
	}
	
	if( bResult == FALSE )
		return FALSE;

	return TRUE;
}
*/


BOOL CInsp2::InspectOcrInArea(CRect rcRect)
{

	memset(theApp.MarkPkg.ManualOcrChar,0,sizeof(char)*100);
	if( pFrame1->LanInface.m_bReadMultiReadOCR == 1 )
	{
		theApp.MarkPkg.ManualOcrChar[0] = pFrame1->LanInface.strOcr.GetAt(0);
	}
	
	for( int xx = 0 ; xx < theApp.MarkPkg.InspOcrNum; xx++ )
	{
		if( pFrame1->LanInface.m_bReadMultiReadOCR == 1  )
		{
			if( xx == theApp.MarkPkg.InspOcrNum - 1 )
				break;
			theApp.MarkPkg.ManualOcrChar[xx + 1] = pFrame1->LanInface.strMultiOcrChar.GetAt(xx);
		}
		else
		{
//			theApp.MarkPkg.ManualOcrChar[xx] = pFrame1->LanInface.strOcr.GetAt(xx);
		}
	}


	int nX = rcRect.left;
	int nY = rcRect.top;
	int nDx = rcRect.Width();
	int nDy = rcRect.Height();
	int sx,sy,ddx,ddy;
	int nRangeX = theApp.MarkPkg.InPkgRangeX;
	int nRangeY = theApp.MarkPkg.InPkgRangeY;

	CRect rcModelArea;
	rcModelArea = rcRect;
	rcModelArea.InflateRect(nRangeX,nRangeY);
	pFrame1->EFind.FindModelArray(1, 1, (short)rcModelArea.left,(short)rcModelArea.top,rcModelArea.Width(),rcModelArea.Height(), 0,0, IMAGE_X_SIZE2, IMAGE_Y_SIZE2, (float)theApp.MarkPkg.nOcrCharRatio); 

	CRect rcRoi;
	CString strMsg;
	FLOAT32 fAngle = 0.f;

	if( pFrame1->EFind.ResultScore[1][1] >= theApp.MarkPkg.nOcrCharRatio )	// Blob Finding
	{
		sx  = (int)(pFrame1->EFind.ResultX[1][1] - (rcRect.Width() / 2));
		sy  = (int)(pFrame1->EFind.ResultY[1][1] - (rcRect.Height() / 2));
		ddx = rcRect.Width();
		ddy = rcRect.Height();
		
		//dihans_150723 , 영역을 x는 처음 부터 끝으로 바꿈..
		/*
		rcRoi.left	= sx;
		rcRoi.right	= sx + ddx;
		rcRoi.top	= sy;
		rcRoi.bottom = sy + ddy;
		//rcRoi.InflateRect(theApp.MarkPkg.nMaxOCRCharWidth/2,5);
		*/
		rcRoi.left	= rcModelArea.left;
		rcRoi.right	= rcModelArea.right;
		rcRoi.top	= sy;
		rcRoi.bottom = sy + ddy;

	}
	else
	{
		sx  = rcModelArea.left;
		sy  = rcModelArea.top;
		ddx = rcModelArea.Width();
		ddy = rcModelArea.Height();

		rcRoi.left	= sx;
		rcRoi.right	= sx + ddx;// + theApp.MarkPkg.nMaxOCRCharWidth;
		rcRoi.top	= sy;
		rcRoi.bottom = sy + ddy;
		
		strMsg.Format("[PGM] Pre-Align Ratio Error : %.2f",pFrame1->EFind.ResultScore[1][1]);
		OutputDebugString(strMsg);
		return FALSE;		//OCR 1차 매칭에서 fail시 바로 리턴 , dihans_150611
	}

	fAngle = (float)pFrame1->EFind.ResultAngle[1][1]; 
	if( fabs(fAngle) > Wconfig.fPreAngle )
	{
		strMsg.Format("Angle : %.2f",fAngle);
		pImgScrnView2->TextOut( (short)rcRoi.left, (short)(rcRoi.top - 20), strMsg, F_LIGHTRED, F_LIGHTRED, 6);	
		pFrame1->WriteLog(strMsg);
		return FALSE;
	}

	if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
		pImgScrnView2->BorderRect(rcRoi, F_MAGENTA);

	EImageBW8& Src = pFrame1->EFind.m_Image[1];
	ApplyOcrParams();

	EROIBW8 eRoi;
	eRoi.Attach(&Src);
	eRoi.SetPlacement(rcRoi.left,rcRoi.top,rcRoi.Width(),rcRoi.Height());

	UINT32 un32Class = OCR_ALL_CLASSES;//OCR_DIGIT | OCR_UPPERCASE;	//OCR_ALL_CLASSES;
	memset(m_szOCRRecoText,0,256);

	//UINT32 un32Threshold = ImgAutoThreshold(&eRoi, IMG_MIN_RESIDUE_THRESHOLD);
	UINT32 un32Threshold = ImgAutoThreshold(&eRoi, IMG_MIN_RESIDUE_THRESHOLD) + 2;

	int nLimit = 18;
	int nOcrCnt = 0;
	int nError = 0;
	BOOL bResult = FALSE;
	CRect rcChar;

	//first
	memset(m_szOCRRecoText,0,sizeof(char) * 256);
	m_eOcr.SetThreshold(un32Threshold);
	//m_eOcr.Recognize(&eRoi, OCR_NUMBER,un32Class,m_szOCRRecoText);
	m_eOcr.Recognize(&eRoi, 12,un32Class,m_szOCRRecoText);	//dihans_150623 , Full OCR 일경우 앞의 Dot를 포함하게 될수 있으므로 갯수를 늘려줌.
	
	nOcrCnt = m_eOcr.GetNumChars();
	
	CString strRec,strTarget;
	strTarget.Format("%s",theApp.MarkPkg.ManualOcrChar);
	strRec.Format("%s",m_szOCRRecoText);
		
	int nCharCode[16];
	memset(nCharCode,0,sizeof(int)*16);

	char chTemp;
	for(int ii = 0; ii < strTarget.GetLength(); ii++)
	{
		if( ii >= 16 )
			break;

		chTemp = strTarget.GetAt(ii);
		nCharCode[ii] = GetCharCode(chTemp);
	}

	m_strOcr1stInsp = "";
	m_vcCharRatio.clear();
	float fCharRatio = 0.f;

	m_strOcr1stInsp = strRec;

	int nPos = 0;
	int j = 0;
	
	if( nOcrCnt >= theApp.MarkPkg.InspOcrNum )
	{
		nError = 0;
		m_rcOcrGroupOutter = CRect(0,0,0,0);
		for(j = 0; j < nOcrCnt; j++) 
		{
			rcChar.left   = rcRoi.left + m_eOcr.CharGetOrgX(j);
			rcChar.top    = rcRoi.top + m_eOcr.CharGetOrgY(j);
			rcChar.right  = rcRoi.left + m_eOcr.CharGetDstX(j);
			rcChar.bottom = rcRoi.top + m_eOcr.CharGetDstY(j);
			if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
				pImgScrnView2->BorderRect(rcChar, F_LIGHTBLUE);
		}

		nPos = strRec.Find(strTarget,0);
		
		//if( nPos >= 0 )
		if( nPos == 0 || nPos == 1)
		{
			bResult = TRUE;

			int k = 0;
			for(j = nPos, k = 0; j < nPos + theApp.MarkPkg.InspOcrNum; j++,k++) 
			{
				rcChar.left   = rcRoi.left + m_eOcr.CharGetOrgX(j);
				rcChar.top    = rcRoi.top + m_eOcr.CharGetOrgY(j);
				rcChar.right  = rcRoi.left + m_eOcr.CharGetDstX(j);
				rcChar.bottom = rcRoi.top + m_eOcr.CharGetDstY(j);

				//pImgScrnView2->TextOut( rcChar.left, rcChar.top - 20, theApp.MarkPkg.ManualOcrChar[k], F_LIGHTGREEN, F_LIGHTGREEN, 6);	
				if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
					pImgScrnView2->BorderRect(rcChar, F_LIGHTGREEN);

				if( j == nPos )
					m_rcOcrGroupOutter = rcChar;
				else
					MakeOcrGroupOutter(rcChar);

				/*
				//문자 매칭률 
				fCharRatio = 100 - m_eOcr.GetFirstCharDistance(j) * 100;
				m_vcCharRatio.push_back(fCharRatio);
				*/

				chTemp = strRec.GetAt(j);
				if( GetCharCode(chTemp) != nCharCode[k] )
				{
					bResult = FALSE;
					break;
				}
				
			}

			if( bResult == TRUE )
			{
				pImgScrnView2->TextOut( (short)rcRoi.left, (short)(rcRoi.top - 20), strTarget, F_LIGHTGREEN, F_LIGHTGREEN, 6);	
				m_nPreAutoTeachGv = un32Threshold;

				return TRUE;
			}

		}
		else
		{
			//return FALSE;
		}


	}	
	//else
	//	return FALSE;
	
	int nGv = 0;
	//OCR은 threshold에 민감하기 때문에 실패시 threshold를 바꾸어 주며 검사함. 
	//for( int i = un32Threshold - nLimit; i < un32Threshold + nLimit; i += 2 )	
	for( int i = (int)(un32Threshold - nLimit); i < (int)(un32Threshold + nLimit); i += 2 )	
	{
		nGv = i;
		if( nGv <= 0 || nGv >= 255 )
			nGv = 1;

		memset(m_szOCRRecoText,0,sizeof(char) * 256);
		m_eOcr.SetThreshold(nGv);
		m_eOcr.Recognize(&eRoi, 12,un32Class,m_szOCRRecoText);
		
		nOcrCnt = m_eOcr.GetNumChars();
		
		if( nOcrCnt < theApp.MarkPkg.InspOcrNum )
			continue;

		nError = 0;
		m_rcOcrGroupOutter = CRect(0,0,0,0);
		strTarget.Format("%s",theApp.MarkPkg.ManualOcrChar);
		strRec.Format("%s",m_szOCRRecoText);


		nError = 0;
		m_rcOcrGroupOutter = CRect(0,0,0,0);
		for(j = 0; j < nOcrCnt; j++) 
		{
			rcChar.left   = rcRoi.left + m_eOcr.CharGetOrgX(j);
			rcChar.top    = rcRoi.top + m_eOcr.CharGetOrgY(j);
			rcChar.right  = rcRoi.left + m_eOcr.CharGetDstX(j);
			rcChar.bottom = rcRoi.top + m_eOcr.CharGetDstY(j);
			if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
				pImgScrnView2->BorderRect(rcChar, F_LIGHTBLUE);
		}
		
		nPos = strRec.Find(strTarget,0);
			
		if( nPos == 0 || nPos == 1 )
		{
			bResult = TRUE;

			int k = 0;
			for(j = nPos,k = 0; j < nPos + theApp.MarkPkg.InspOcrNum; j++,k++) 
			{
				rcChar.left   = rcRoi.left + m_eOcr.CharGetOrgX(j);
				rcChar.top    = rcRoi.top + m_eOcr.CharGetOrgY(j);
				rcChar.right  = rcRoi.left + m_eOcr.CharGetDstX(j);
				rcChar.bottom = rcRoi.top + m_eOcr.CharGetDstY(j);
				
				//pImgScrnView2->TextOut( rcChar.left, rcChar.top - 20, theApp.MarkPkg.ManualOcrChar[k], F_LIGHTGREEN, F_LIGHTGREEN, 6);	
				if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
					pImgScrnView2->BorderRect(rcChar, F_LIGHTGREEN);

				if( j == nPos )
					m_rcOcrGroupOutter = rcChar;
				else
					MakeOcrGroupOutter(rcChar);
				
				/*
				//문자 매칭률 
				fCharRatio = 100 - m_eOcr.GetFirstCharDistance(j) * 100;
				m_vcCharRatio.push_back(fCharRatio);
				*/

				chTemp = strRec.GetAt(j);
				if( GetCharCode(chTemp) != nCharCode[k] )
				{
					bResult = FALSE;
					break;
				}

			}

			if( bResult == TRUE )
			{
				pImgScrnView2->TextOut( (short)rcRoi.left, (short)(rcRoi.top - 20), strTarget, F_LIGHTGREEN, F_LIGHTGREEN, 6);	
				m_nPreAutoTeachGv = nGv;
				bResult = TRUE;

				break;
			}

		}

	}
	
	if( bResult == FALSE )
	{
		pImgScrnView2->TextOut( (short)rcRoi.left, (short)(rcRoi.top - 20), m_strOcr1stInsp, F_LIGHTRED, F_LIGHTRED, 6);	
		return FALSE;
	}

	return TRUE;
}




void CInsp2::MakeOcrGroupOutter(CRect rcRect)
{
	if( m_rcOcrGroupOutter.left > rcRect.left )
		m_rcOcrGroupOutter.left = rcRect.left;
	
	if( m_rcOcrGroupOutter.top > rcRect.top )
		m_rcOcrGroupOutter.top = rcRect.top;
	
	if( m_rcOcrGroupOutter.right < rcRect.right )
		m_rcOcrGroupOutter.right = rcRect.right;
	
	if( m_rcOcrGroupOutter.bottom < rcRect.bottom )
		m_rcOcrGroupOutter.bottom = rcRect.bottom;
	
}

int CInsp2::GetCharCode(char chBuff)
{
	int nCharCode = CHAR_CODE_NONE;
	if( chBuff >= 0x41 && chBuff <= 0x5a )
		nCharCode = CHAR_CODE_UPPER;	//UPPER_CASE
	else if( chBuff >= 0x30 && chBuff <= 0x39 )
		nCharCode = CHAR_CODE_DIGIT; //DIGIT

	return nCharCode;
}

BOOL CInsp2::InspUnitID(int ni,int nj,int nRangeX,int nRangeY)
{
	UINT32 un32Threshold = 0;
	int	PitchX = theApp.MarkPkg.InPkgPitchX;
	int	PitchY = theApp.MarkPkg.InPkgPitchY;
	EImageBW8& Src = pFrame1->EFind.m_Image[1];
	int nLeft,nTop,nRight,nBottom,dx,dy,dimension,per,bkPer;

	int cnt=0,i,j;
	int bkCnt = 0;

	if(m_TestMode)
	{
		if( (pFrame1->bABoard) || (bWithOutGrab == TRUE) )
		{
// 			if(RestoreTest == TRUE && theApp.MarkPkg.bChkPreEdge == TRUE)
// 			{
// 				nLeft = In_EdgeRect_Res[ResShutNum][ni*2+nj].left + theApp.MarkPkg.nPreUnitIDLeftDist;
// 				nTop = In_EdgeRect_Res[ResShutNum][ni*2+nj].top + theApp.MarkPkg.nPreUnitIDTopDist;
// 				nRight = In_EdgeRect_Res[ResShutNum][ni*2+nj].right - theApp.MarkPkg.nPreUnitIDRightDist;
// 				nBottom = In_EdgeRect_Res[ResShutNum][ni*2+nj].bottom - theApp.MarkPkg.nPreUnitIDBottomDist;
// 			}
// 			else
// 			{
				nLeft = theApp.MarkPkg.INUnitAreaBox[0].x1 + (PitchX*ni) + theApp.MarkPkg.nPreUnitIDLeftDist;
				nTop =  theApp.MarkPkg.INUnitAreaBox[0].y1 + (PitchY*nj) + theApp.MarkPkg.nPreUnitIDTopDist;
				nRight = theApp.MarkPkg.INUnitAreaBox[0].x2 + (PitchX*ni) - theApp.MarkPkg.nPreUnitIDRightDist;
				nBottom = theApp.MarkPkg.INUnitAreaBox[0].y2 + (PitchY*nj) - theApp.MarkPkg.nPreUnitIDBottomDist;
//			}
		}
		else
		{
			if(theApp.MarkPkg.bChkPreEdge == TRUE)
			{
				nLeft = In_EdgeRect.left + theApp.MarkPkg.nPreUnitIDLeftDist;
				nTop = In_EdgeRect.top + theApp.MarkPkg.nPreUnitIDTopDist;
				nRight = In_EdgeRect.right - theApp.MarkPkg.nPreUnitIDRightDist;
				nBottom = In_EdgeRect.bottom - theApp.MarkPkg.nPreUnitIDBottomDist;
			}
			else
			{
				nLeft = theApp.MarkPkg.INUnitAreaBox[0].x1 + (PitchX*ni) + theApp.MarkPkg.nPreUnitIDLeftDist;
				nTop =  theApp.MarkPkg.INUnitAreaBox[0].y1 + (PitchY*nj) + theApp.MarkPkg.nPreUnitIDTopDist;
				nRight = theApp.MarkPkg.INUnitAreaBox[0].x2 + (PitchX*ni) - theApp.MarkPkg.nPreUnitIDRightDist;
				nBottom = theApp.MarkPkg.INUnitAreaBox[0].y2 + (PitchY*nj) - theApp.MarkPkg.nPreUnitIDBottomDist;
			}
		}
	}
	else
	{
		if(theApp.MarkPkg.bChkPreEdge == TRUE)
		{
			nLeft = In_EdgeRect.left + theApp.MarkPkg.nPreUnitIDLeftDist;
			nTop = In_EdgeRect.top + theApp.MarkPkg.nPreUnitIDTopDist;
			nRight = In_EdgeRect.right - theApp.MarkPkg.nPreUnitIDRightDist;
			nBottom = In_EdgeRect.bottom - theApp.MarkPkg.nPreUnitIDBottomDist;
		}
		else
		{
			nLeft = theApp.MarkPkg.INUnitAreaBox[0].x1 + (PitchX*nj) + theApp.MarkPkg.nPreUnitIDLeftDist;
			nTop =  theApp.MarkPkg.INUnitAreaBox[0].y1 + (PitchY*ni) + theApp.MarkPkg.nPreUnitIDTopDist;
			nRight = theApp.MarkPkg.INUnitAreaBox[0].x2 + (PitchX*nj) - theApp.MarkPkg.nPreUnitIDRightDist;
			nBottom = theApp.MarkPkg.INUnitAreaBox[0].y2 + (PitchY*ni) - theApp.MarkPkg.nPreUnitIDBottomDist;
		}
	}

	dx =  nRight- nLeft;
	dy =  nBottom - nTop;
	dimension = (dx) * (dy);

	for( i= nLeft; i< nLeft + dx; i++)	
	{
		for( j= nTop; j< nTop + dy; j++) 
		{
			if(nLeft<0 || nTop<0 ) continue;
			if(nRight>IMAGE_X_SIZE2 ||nBottom>IMAGE_Y_SIZE2) continue;
			if(pFrame1->bABoard)
			{
				if(pFrame1->Board.InspImg2[i +j*IMAGE_X_SIZE2] > theApp.MarkPkg.nInUnitOffset )
				{
					cnt++;
//					pImgScrnView2->SetPixel(i,j,F_WHITE);
				}
				if(pFrame1->Board.InspImg2[i +j*IMAGE_X_SIZE2] < theApp.MarkPkg.nInUnitOffset)
				{
					bkCnt++;
					
				}				
			}
			else
			{
				if(pFrame1->MBoard.InspImg2[i +j*IMAGE_X_SIZE2] > theApp.MarkPkg.nInUnitOffset )
				{
					cnt++;
//					pImgScrnView2->SetPixel(i,j,F_WHITE);
				}
				if(pFrame1->MBoard.InspImg2[i +j*IMAGE_X_SIZE2] < theApp.MarkPkg.nInUnitOffset)
				{
					bkCnt++;
					
				}				
			}
		
		}
	}
 	if(dimension==0) 
	{
		return false;
	}

	if(cnt == 0)
	{
		per = 0;
	}
	else 
	{
		per = (cnt*100)/dimension;
	}
	
	if(bkCnt == 0)
	{
		bkPer = 0;
	}
	else 
	{
		bkPer = (bkCnt*100)/dimension;
	}
	CString strThreshold;	

	if(per > (theApp.MarkPkg.nInUnitRatio))
	{
		strThreshold.Format("GV COUNT = %d", cnt);
		if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
		pImgScrnView2->TextOut(nRight+5, nTop, (LPCTSTR)strThreshold, F_LIGHTGREEN, F_LIGHTGREEN, 7, FW_HEAVY);

		for(int m = 0;m<2;m++)
		{
			if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
			{
				pImgScrnView2->BorderRect(nLeft - m, nTop - m, nLeft + dx + m, nTop + dy + m, F_LIGHTGREEN);
			}
		}
		return true;
	}
	else
	{
		strThreshold.Format("GV COUNT = %d", cnt);
		if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
		pImgScrnView2->TextOut(nRight+5, nTop, (LPCTSTR)strThreshold, F_RED, F_RED, 7, FW_HEAVY);

		for(int m = 0;m<2;m++)
		{
			if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
			{
				pImgScrnView2->BorderRect(nLeft - m, nTop - m, nLeft + dx + m, nTop + dy + m, F_RED);
			}
		}
	}

	return false;
}

BOOL CInsp2::EmptyPocketInspection(int col, int row)
{
	int	PitchX = theApp.MarkPkg.InPkgPitchX;
	int	PitchY = theApp.MarkPkg.InPkgPitchY;
	EImageBW8& Src = pFrame1->EFind.m_Image[1];

	int temp;
	temp = col;
	col = row;
	row = temp;

// 	 			CString temp;
// 	 			temp.Format("%d, %d, %d, %d", col, row, ch_x ,ch_y);
// 	 			AfxMessageBox(temp);

	//------------------------------------------------------------Empty Pocket Inspection
				CRect EmptyPocketTrack_Inv;
				EmptyPocketTrack_Inv.left = theApp.MarkPkg.InUnitPitchTrack.left + theApp.MarkPkg.nPreEmpLeftDist;
				EmptyPocketTrack_Inv.top = theApp.MarkPkg.InUnitPitchTrack.top + theApp.MarkPkg.nPreEmpBottomDist;
				EmptyPocketTrack_Inv.right = theApp.MarkPkg.InUnitPitchTrack.right - theApp.MarkPkg.nPreEmpRightDist;
				EmptyPocketTrack_Inv.bottom = theApp.MarkPkg.InUnitPitchTrack.top + theApp.MarkPkg.nPreEmpTopDist;

				CRect EPinsp;
				CRect disp_rect;
				CRect EPinsp_Inv;
				
				if(!m_TestMode)
				{
					if( RestoreTest == TRUE )
					{
						EPinsp.left = theApp.MarkPkg.InUnitPitchTrack.left + theApp.MarkPkg.nPreEmpLeftDist + (PitchX*col);
						EPinsp.top = theApp.MarkPkg.InUnitPitchTrack.bottom - theApp.MarkPkg.nPreEmpTopDist + (PitchY*row);
						EPinsp.right = theApp.MarkPkg.InUnitPitchTrack.right - theApp.MarkPkg.nPreEmpRightDist + (PitchX*col);
						EPinsp.bottom = theApp.MarkPkg.InUnitPitchTrack.bottom - theApp.MarkPkg.nPreEmpBottomDist + (PitchY*row);
						//Top, Bottom모두 Bottom Track기준 얼마나 올라갔는지로 변경
						
						
						EPinsp_Inv.left = EmptyPocketTrack_Inv.left + (PitchX*col);
						EPinsp_Inv.top = EmptyPocketTrack_Inv.top + (PitchX*row);
						EPinsp_Inv.right = EmptyPocketTrack_Inv.right + (PitchX*col);
						EPinsp_Inv.bottom = EmptyPocketTrack_Inv.bottom + (PitchX*row);
						
						disp_rect.left = theApp.MarkPkg.InUnitPitchTrack.left+ (PitchX*col);
						disp_rect.top = theApp.MarkPkg.InUnitPitchTrack.top+ (PitchY*row);
						disp_rect.right = theApp.MarkPkg.InUnitPitchTrack.right+ (PitchX*col);
						disp_rect.bottom = theApp.MarkPkg.InUnitPitchTrack.bottom+ (PitchY*row);
					}
					else
					{
						EPinsp.left = theApp.MarkPkg.InUnitPitchTrack.left + theApp.MarkPkg.nPreEmpLeftDist + (PitchX*col);
						EPinsp.top = theApp.MarkPkg.InUnitPitchTrack.bottom - theApp.MarkPkg.nPreEmpTopDist + (PitchY*row);
						EPinsp.right = theApp.MarkPkg.InUnitPitchTrack.right - theApp.MarkPkg.nPreEmpRightDist + (PitchX*col);
						EPinsp.bottom = theApp.MarkPkg.InUnitPitchTrack.bottom - theApp.MarkPkg.nPreEmpBottomDist + (PitchY*row);
					
					
						EPinsp_Inv.left = EmptyPocketTrack_Inv.left + (PitchX*col);
						EPinsp_Inv.top = EmptyPocketTrack_Inv.top + (PitchX*row);
						EPinsp_Inv.right = EmptyPocketTrack_Inv.right + (PitchX*col);
						EPinsp_Inv.bottom = EmptyPocketTrack_Inv.bottom + (PitchX*row);
					
						disp_rect.left = theApp.MarkPkg.InUnitPitchTrack.left+ (PitchX*col);
						disp_rect.top = theApp.MarkPkg.InUnitPitchTrack.top+ (PitchY*row);
						disp_rect.right = theApp.MarkPkg.InUnitPitchTrack.right+ (PitchX*col);
						disp_rect.bottom = theApp.MarkPkg.InUnitPitchTrack.bottom+ (PitchY*row);
					}
					
					
				}
				else
				{
					if(theApp.MarkPkg.bChkPreEdge == FALSE)
					{
						EPinsp.left = theApp.MarkPkg.InUnitPitchTrack.left + theApp.MarkPkg.nPreEmpLeftDist + (PitchX*row);
						EPinsp.top = theApp.MarkPkg.InUnitPitchTrack.bottom - theApp.MarkPkg.nPreEmpTopDist + (PitchY*col);
						EPinsp.right = theApp.MarkPkg.InUnitPitchTrack.right - theApp.MarkPkg.nPreEmpRightDist + (PitchX*row);
						EPinsp.bottom = theApp.MarkPkg.InUnitPitchTrack.bottom - theApp.MarkPkg.nPreEmpBottomDist + (PitchY*col);
						
						EPinsp_Inv.left = EmptyPocketTrack_Inv.left + (PitchX*row);
						EPinsp_Inv.top = EmptyPocketTrack_Inv.top + (PitchX*col);
						EPinsp_Inv.right = EmptyPocketTrack_Inv.right + (PitchX*row);
						EPinsp_Inv.bottom = EmptyPocketTrack_Inv.bottom + (PitchX*col);
						
						disp_rect.left = theApp.MarkPkg.InUnitPitchTrack.left+ (PitchX*row);
						disp_rect.top = theApp.MarkPkg.InUnitPitchTrack.top+ (PitchY*col);
						disp_rect.right = theApp.MarkPkg.InUnitPitchTrack.right+ (PitchX*row);
						disp_rect.bottom = theApp.MarkPkg.InUnitPitchTrack.bottom+ (PitchY*col);
					}
					else
					{
						EPinsp.left = theApp.MarkPkg.InUnitPitchTrack.left + theApp.MarkPkg.nPreEmpLeftDist + (PitchX*row);
						EPinsp.top = theApp.MarkPkg.InUnitPitchTrack.bottom - theApp.MarkPkg.nPreEmpTopDist + (PitchY*col);
						EPinsp.right = theApp.MarkPkg.InUnitPitchTrack.right - theApp.MarkPkg.nPreEmpRightDist + (PitchX*row);
						EPinsp.bottom = theApp.MarkPkg.InUnitPitchTrack.bottom - theApp.MarkPkg.nPreEmpBottomDist + (PitchY*col);
					
						EPinsp_Inv.left = EmptyPocketTrack_Inv.left + (PitchX*row);
						EPinsp_Inv.top = EmptyPocketTrack_Inv.top + (PitchX*col);
						EPinsp_Inv.right = EmptyPocketTrack_Inv.right + (PitchX*row);
						EPinsp_Inv.bottom = EmptyPocketTrack_Inv.bottom + (PitchX*col);

						disp_rect.left = theApp.MarkPkg.InUnitPitchTrack.left+ (PitchX*row);
						disp_rect.top = theApp.MarkPkg.InUnitPitchTrack.top+ (PitchY*col);
						disp_rect.right = theApp.MarkPkg.InUnitPitchTrack.right+ (PitchX*row);
						disp_rect.bottom = theApp.MarkPkg.InUnitPitchTrack.bottom+ (PitchY*col);
					}
				}
				CString strMsg;
				//EPinsp 예외처리
				if(EPinsp.left > IMAGE_X_SIZE2 || EPinsp.left < 0)
				{
					strMsg.Format("EPinsp.left Error, EPinsp( %d, %d, %d, %d) ", EPinsp.left, EPinsp.top, EPinsp.right, EPinsp.bottom);
					pFrame1->WriteLog(strMsg);
					return FALSE;
				}
				if(EPinsp.right > IMAGE_X_SIZE2 || EPinsp.right < 0)
				{
					strMsg.Format("EPinsp.right Error, EPinsp( %d, %d, %d, %d) ", EPinsp.left, EPinsp.top, EPinsp.right, EPinsp.bottom);
					pFrame1->WriteLog(strMsg);
					return FALSE;
				}
				if(EPinsp.top > IMAGE_Y_SIZE2 || EPinsp.top < 0)
				{
					strMsg.Format("EPinsp.top Error, EPinsp( %d, %d, %d, %d) ", EPinsp.left, EPinsp.top, EPinsp.right, EPinsp.bottom);
					pFrame1->WriteLog(strMsg);
					return FALSE;
				}
				if(EPinsp.bottom > IMAGE_Y_SIZE2 || EPinsp.bottom < 0)
				{
					strMsg.Format("EPinsp.bottom Error, EPinsp( %d, %d, %d, %d) ", EPinsp.left, EPinsp.top, EPinsp.right, EPinsp.bottom);
					pFrame1->WriteLog(strMsg);
					return FALSE;
				}
				
				//EPinsp_inv (ocr 반전 검사 박스) 예외처리
				/*
				if(EPinsp_Inv.left > IMAGE_X_SIZE2 || EPinsp_Inv.left < 0)
				{
					strMsg.Format("EPinsp_Inv.left Error, EPinsp_Inv( %d, %d, %d, %d) ", EPinsp_Inv.left, EPinsp_Inv.top, EPinsp_Inv.right, EPinsp_Inv.bottom);
					pFrame1->WriteLog(strMsg);
					return FALSE;
				}
				if(EPinsp_Inv.right > IMAGE_X_SIZE2 || EPinsp_Inv.right < 0)
				{
					strMsg.Format("EPinsp_Inv.right Error, EPinsp_Inv( %d, %d, %d, %d) ", EPinsp_Inv.left, EPinsp_Inv.top, EPinsp_Inv.right, EPinsp_Inv.bottom);
					pFrame1->WriteLog(strMsg);
					return FALSE;
				}
				if(EPinsp_Inv.top > IMAGE_Y_SIZE2 || EPinsp_Inv.top < 0)
				{
					strMsg.Format("EPinsp_Inv.top Error, EPinsp_Inv( %d, %d, %d, %d) ", EPinsp_Inv.left, EPinsp_Inv.top, EPinsp_Inv.right, EPinsp_Inv.bottom);
					pFrame1->WriteLog(strMsg);
					return FALSE;
				}
				if(EPinsp_Inv.bottom > IMAGE_Y_SIZE2 || EPinsp_Inv.bottom < 0)
				{
					strMsg.Format("EPinsp_Inv.bottom Error, EPinsp_Inv( %d, %d, %d, %d) ", EPinsp_Inv.left, EPinsp_Inv.top, EPinsp_Inv.right, EPinsp_Inv.bottom);
					pFrame1->WriteLog(strMsg);
					return FALSE;
				}
				*/

				//disp_rect 예외처리
				if(disp_rect.left > IMAGE_X_SIZE2 || disp_rect.left < 0)
				{
					strMsg.Format("disp_rect.left Error, disp_rect( %d, %d, %d, %d) ", disp_rect.left, disp_rect.top, disp_rect.right, disp_rect.bottom);
					pFrame1->WriteLog(strMsg);
					return FALSE;
				}
				if(disp_rect.right > IMAGE_X_SIZE2 || disp_rect.right < 0)
				{
					strMsg.Format("disp_rect.right Error, disp_rect( %d, %d, %d, %d) ", disp_rect.left, disp_rect.top, disp_rect.right, disp_rect.bottom);
					pFrame1->WriteLog(strMsg);
					return FALSE;
				}
				if(disp_rect.top > IMAGE_Y_SIZE2 || disp_rect.top < 0)
				{
					strMsg.Format("disp_rect.top Error, disp_rect( %d, %d, %d, %d) ", disp_rect.left, disp_rect.top, disp_rect.right, disp_rect.bottom);
					pFrame1->WriteLog(strMsg);
					return FALSE;
				}
				if(disp_rect.bottom > IMAGE_Y_SIZE2 || disp_rect.bottom < 0)
				{
					strMsg.Format("disp_rect.bottom Error, disp_rect( %d, %d, %d, %d) ", disp_rect.left, disp_rect.top, disp_rect.right, disp_rect.bottom);
					pFrame1->WriteLog(strMsg);
					return FALSE;
				}
				
				int Gray_Total = 0;
				int Gray_Total2 = 0;
				int Gray_Count = (EPinsp.right - EPinsp.left) * (EPinsp.bottom - EPinsp.top);
				int Gray_Count2 = (EPinsp_Inv.right - EPinsp_Inv.left) * (EPinsp_Inv.bottom - EPinsp_Inv.top);
				int T_Gray_Count = 0;
				int T_Gray_Count2 = 0;
			
				int gv[256];
				memset(gv, 0, sizeof(gv));
				for(int w = EPinsp.left; w < EPinsp.right; w++)
				{
					for( int h = EPinsp.top; h < EPinsp.bottom; h++)	
					{
						if(pFrame1->bABoard)
							gv[pFrame1->Board.InspImg2[w +h*IMAGE_X_SIZE2]]++;
						else
							gv[pFrame1->MBoard.InspImg2[w +h*IMAGE_X_SIZE2]]++;
					}
				}
				
				int cnt = 0;
				int TotalGv = 0;
				int avgGv = 0;
				int efCnt = (int)(EPinsp.Width()*EPinsp.Height()*0.2);
				for(int w = 255; w>=0; w--)
				{
					if( cnt < efCnt )
					{
						if( (cnt + gv[w]) > efCnt)
						{
							TotalGv += w*(efCnt - cnt);
							cnt +=efCnt - cnt;
						}
						else
						{
							TotalGv += w*gv[w];
							cnt += gv[w];
						}
					}
					else
					{
						if((TotalGv==0)||(cnt==0))
							return FALSE;

						avgGv = TotalGv/cnt;
						break;
					}
					
				}
				int nThres = 0;
				if(avgGv < theApp.MarkPkg.nPreEdgePara10)	
					nThres = theApp.MarkPkg.nPreEdgePara10;
				else
					nThres = avgGv;

				if( pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
				pImgScrnView2->BorderRect(EPinsp, F_LIGHTBLUE);

				BYTE* TempInspImg =new BYTE[IMAGE_X_SIZE2*IMAGE_Y_SIZE2];
				OBJINFO objinfo;
				int EFObject = 0;
				int OBLimit = 0;

				if(theApp.MarkPkg.nPreEmptyCount > 10)
					OBLimit = 5;
				else
					OBLimit = theApp.MarkPkg.nPreEmptyCount;
				

				if(pFrame1->bABoard)
				{
					memcpy(TempInspImg, pFrame1->Board.InspImg2, IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
				}
				else
				{
					memcpy(TempInspImg, pFrame1->MBoard.InspImg2, IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
				}
				int ObjCnt = pFrame1->MarkProc.Obj.EmpRegionChain(TempInspImg, NULL, EPinsp.left, EPinsp.top, EPinsp.Width(), EPinsp.Height(), 
																										IMAGE_X_SIZE2, IMAGE_Y_SIZE2, nThres, &objinfo);
				if(TempInspImg != NULL)
				{
					delete[] TempInspImg;
					TempInspImg =NULL;
				}

				if(ObjCnt < 0 || ObjCnt > 200)
					return TRUE;

				for(int i=0, j=0; j<ObjCnt; j++)
				{
					if(ObjCnt <= 0)
					{
						EFObject = 0;
						break;
					}

					if( pFrame1->nFontType == 2 )
					{
						if( (objinfo.width[j] > 3) && (objinfo.height[j] > 5) && (objinfo.width[j] < 35) && (objinfo.height[j] < 35) )
						{
							EFObject++;
						}
					}
					else
					{
						if( (objinfo.width[j] > 4) && (objinfo.height[j] > 15) && (objinfo.width[j] < 46) && (objinfo.height[j] < 46) )
						{
							EFObject++;
							// 							pImgScrnView2->BorderRect(objinfo.cx[j]-(objinfo.width[j]/2), objinfo.cy[j] -(objinfo.height[j]/2),
							// 													  objinfo.cx[j]+(objinfo.width[j]/2), objinfo.cy[j] +(objinfo.height[j]/2), F_LIGHTGREEN);	
						}	
					}			
				}

				if( EFObject >= OBLimit )
				{
					if( pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
					{
						CString EPStr;
						EPStr.Format("Exist Pocket %d", EFObject);
						pImgScrnView2->TextOut( (short)(disp_rect.left+50), (short)(disp_rect.top-50), EPStr, F_LIGHTGREEN, F_LIGHTGREEN, 15);
						EPStr.Format("%d", nThres);
						pImgScrnView2->TextOut( (short)(EPinsp.right+1), (short)EPinsp.top, EPStr, F_LIGHTGRAY, F_LIGHTGRAY, 7);
						
					}
					return false;
				}
				else
				{
					if( pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
					{
						CString EPStr;
						EPStr.Format("Empty Pocket %d", EFObject);
						pImgScrnView2->TextOut( (short)(disp_rect.left+50), (short)(disp_rect.top-50), EPStr, F_LIGHTRED, F_LIGHTRED, 15);
						EPStr.Format("%d", nThres);
						pImgScrnView2->TextOut( (short)(EPinsp.right+1), (short)EPinsp.top, EPStr, F_LIGHTGRAY, F_LIGHTGRAY, 7);
					}
					return true;
				}
// 				else
// 				{
// 					BYTE* TempInspImg2 =new BYTE[IMAGE_X_SIZE2*IMAGE_Y_SIZE2];
// 					OBJINFO objinfo2;
// 					EFObject = 0;
// 					
// 					if(pFrame1->bABoard)
// 					{
// 						memcpy(TempInspImg2, pFrame1->Board.InspImg2, IMAGE_X_SIZE2*IMAGE_Y_SIZE2);	
// 					}
// 					else
// 					{
// 						memcpy(TempInspImg2, pFrame1->MBoard.InspImg2, IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
// 					}
// 					
// 					int ObjCnt2 = pFrame1->MarkProc.Obj.EmpRegionChain(TempInspImg2, NULL, EPinsp_Inv.left, EPinsp_Inv.top, EPinsp_Inv.Width(), EPinsp_Inv.Height(), 
// 																												IMAGE_X_SIZE2, IMAGE_Y_SIZE2, 0, &objinfo2);
// 
// 					if(TempInspImg2 != NULL)
// 					{
// 						delete[] TempInspImg2;
// 						TempInspImg2 =NULL;
// 					}
// 					
// 					
// 					for(int i=0, j=0; j<ObjCnt2; j++)
// 					{
// 						if( (objinfo2.width[j] > 4) && (objinfo2.height[j] > 25) && (objinfo2.width[j] < 40) && (objinfo2.height[j] < 40) )
// 						{
// 							EFObject++;
// // 							pImgScrnView2->BorderRect(objinfo2.cx[j]-(objinfo2.width[j]/2), objinfo2.cy[j] -(objinfo2.height[j]/2),
// // 												  objinfo2.cx[j]+(objinfo2.width[j]/2), objinfo2.cy[j] +(objinfo2.height[j]/2), F_LIGHTGREEN);	
// 						}
// 						
// 					}
// 
// 					if( EFObject > theApp.MarkPkg.nPreEmptyCount )
// 					{
// 						if( pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
// 						{
// 							CString EPStr;
// 							EPStr.Format("Exist Pocket %d", EFObject);
// 							pImgScrnView2->TextOut(disp_rect.left+50, disp_rect.top-50, EPStr, F_LIGHTGREEN, F_LIGHTGREEN, 15);
// 						}
// 						return false;
// 					}
// 					else
// 					{	
// 						if( pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
// 						{
// 							pImgScrnView2->BorderRect(EPinsp_Inv, F_LIGHTRED);
// 							CString EPStr;
// 							EPStr.Format("Empty Pocket %d", EFObject);
// 							pImgScrnView2->TextOut(disp_rect.left+50, disp_rect.top-50, EPStr, F_LIGHTRED, F_LIGHTRED, 15);
// 						}
//  						return true;
// 					}
// 					
// 				}

				
				
				
				
				
// 				if( T_Gray_Count < theApp.MarkPkg.nPreEmptyCount )
// 				{
// 					
// 
// 					for( int ii = EPinsp_Inv.left; ii < EPinsp_Inv.right; ii++)	
// 						{
// 							for( int jj= EPinsp_Inv.top; jj< EPinsp_Inv.bottom; jj++) 
// 							{
// 								if(pFrame1->bABoard)
// 								{
// 									Gray_Total2 += pFrame1->Board.InspImg2[ii +jj*IMAGE_X_SIZE2]; //디스플레이용 jW
// 								
// 									if( pFrame1->Board.InspImg2[ii +jj*IMAGE_X_SIZE2] > theApp.MarkPkg.nPreEdgePara10)
// 									T_Gray_Count2++;
// 								}
// 								else 
// 								{
// 									Gray_Total2 += pFrame1->MBoard.InspImg3[ii +jj*IMAGE_X_SIZE2]; //디스플레이용 jW
// 									
// 									if( pFrame1->MBoard.InspImg2[ii +jj*IMAGE_X_SIZE2] > theApp.MarkPkg.nPreEdgePara10)
// 									T_Gray_Count2++;
// 								}
// 							}
// 						}
// 					if( T_Gray_Count2 < theApp.MarkPkg.nPreEmptyCount )
// 					{
// 						if( pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
// 						{
// 							pImgScrnView2->BorderRect(EPinsp_Inv, F_LIGHTRED);
// 							CString EPStr;
// 							EPStr.Format("Empty Pocket %d", T_Gray_Count);
// 							pImgScrnView2->TextOut(disp_rect.left+50, disp_rect.top-50, EPStr, F_LIGHTRED, F_LIGHTRED, 15);
// 						}
// 						return true;
// 					}
// 					else
// 					{
// 						if( pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
// 						{
// 							pImgScrnView2->BorderRect(EPinsp_Inv, F_LIGHTRED);
// 							CString EPStr;
// 							EPStr.Format("Exist Pocket %d", T_Gray_Count);
// 							pImgScrnView2->TextOut(disp_rect.left+50, disp_rect.top-50, EPStr, F_LIGHTGREEN, F_LIGHTGREEN, 15);
// 						}
// 						return false;
// 					}
// 				}
// 				else
// 				{
// 					if( pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
// 					{
// 						CString EPStr;
// 						EPStr.Format("Exist Pocket %d", T_Gray_Count);
// 						pImgScrnView2->TextOut(disp_rect.left+50, disp_rect.top-50, EPStr, F_LIGHTGREEN, F_LIGHTGREEN, 15);
// 					}
// 					return false;
// 				}
			

}

BOOL CInsp2::InspPreEdge(int ni,int nj,int nRangeX,int nRangeY)
{

	//현재 에지 이미지는 Insp2.InspImg3임.
	int	PitchX = theApp.MarkPkg.InPkgPitchX;
	int	PitchY = theApp.MarkPkg.InPkgPitchY;

	//pFrame1->EFind.ImageTransfer(1, IMAGE_X_SIZE2, IMAGE_Y_SIZE2, InspRealImg3);  //20170914 test

	EImageBW8& Src = pFrame1->EFind.m_Image[3];
	CRect rcInsp;

	ch_left = 0;
	ch_top = 0;
	ch_right = 0;
	ch_bottom = 0;

	In_EdgeRect.left = 0;
	In_EdgeRect.top = 0;
	In_EdgeRect.right = 0;
	In_EdgeRect.bottom = 0;

	if(m_TestMode == FALSE)
	{
		Edge_left[PreShutNum][nj*2+ni] = 0;
		Edge_top[PreShutNum][nj*2+ni] = 0;
		Edge_right[PreShutNum][nj*2+ni] = 0;
		Edge_bottom[PreShutNum][nj*2+ni] = 0;

		In_EdgeRect_Res[PreShutNum][nj*2+ni].left = 0;
		In_EdgeRect_Res[PreShutNum][nj*2+ni].top = 0;
		In_EdgeRect_Res[PreShutNum][nj*2+ni].right = 0;
		In_EdgeRect_Res[PreShutNum][nj*2+ni].bottom = 0;

	}

	//int cnt = 0,i,j;
	int bkCnt = 0;
	BOOL bRet = TRUE;

	int EdgeCol = 0;

	if(m_TestMode)
	{
		rcInsp.left =  theApp.MarkPkg.InUnitEdgeTrack.left	  + (PitchX*ni) - nRangeX + ch_x;
		rcInsp.top =  theApp.MarkPkg.InUnitEdgeTrack.top	  + (PitchY*nj) - nRangeY + ch_y;
		rcInsp.right =  theApp.MarkPkg.InUnitEdgeTrack.right	  + (PitchX*ni) - nRangeX + ch_x;
		rcInsp.bottom =  theApp.MarkPkg.InUnitEdgeTrack.bottom	  + (PitchY*nj) - nRangeY + ch_y;
		if (ni == 2)
		{
			EdgeCol = theApp.MarkPkg.nPreEdgeCol0;
		}
		if (ni == 1)
		{
			EdgeCol = theApp.MarkPkg.nPreEdgeCol1;
		}
		if (ni == 0)
		{
			EdgeCol = theApp.MarkPkg.nPreEdgeCol2;
		}
	}
	else
	{
		rcInsp.left =  theApp.MarkPkg.InUnitEdgeTrack.left	  + (PitchX*nj) - nRangeX + ch_x;
		rcInsp.top =  theApp.MarkPkg.InUnitEdgeTrack.top	  + (PitchY*ni) - nRangeY + ch_y;
		rcInsp.right =  theApp.MarkPkg.InUnitEdgeTrack.right	  + (PitchX*nj) - nRangeX + ch_x;
		rcInsp.bottom =  theApp.MarkPkg.InUnitEdgeTrack.bottom	  + (PitchY*ni) - nRangeY + ch_y;
		if (nj == 2)
		{
			EdgeCol = theApp.MarkPkg.nPreEdgeCol0;
		}
		if (nj == 1)
		{
			EdgeCol = theApp.MarkPkg.nPreEdgeCol1;
		}
		if (nj == 0)
		{
			EdgeCol = theApp.MarkPkg.nPreEdgeCol2;
		}
	}

	// 	CRect edgebox1;
	// 	edgebox1.SetRect(rcInsp.left-15, rcInsp.top +theApp.MarkPkg.nPreEdgePara1, rcInsp.left +15 ,rcInsp.top +20 +theApp.MarkPkg.nPreEdgePara1 );
	// 	CRect edgebox2;
	// 	edgebox2.SetRect(rcInsp.left +theApp.MarkPkg.nPreEdgePara2, rcInsp.top-15, rcInsp.left +20 +theApp.MarkPkg.nPreEdgePara2 ,rcInsp.top +15);
	// 
	// 	CRect edgebox3;
	// 	edgebox3.SetRect(rcInsp.right-20 -theApp.MarkPkg.nPreEdgePara3, rcInsp.top-15, rcInsp.right -theApp.MarkPkg.nPreEdgePara3 ,rcInsp.top +15);
	// 	CRect edgebox4;
	// 	edgebox4.SetRect(rcInsp.right-15, rcInsp.top +theApp.MarkPkg.nPreEdgePara4, rcInsp.right +15 ,rcInsp.top +20 +theApp.MarkPkg.nPreEdgePara4);
	// 
	// 	CRect edgebox5;
	// 	edgebox5.SetRect(rcInsp.right-15, rcInsp.bottom -20 -theApp.MarkPkg.nPreEdgePara5, rcInsp.right +15 ,rcInsp.bottom -theApp.MarkPkg.nPreEdgePara5);
	// 	CRect edgebox6;
	// 	edgebox6.SetRect(rcInsp.right -20 -theApp.MarkPkg.nPreEdgePara6, rcInsp.bottom-15, rcInsp.right -theApp.MarkPkg.nPreEdgePara6 ,rcInsp.bottom +15);
	// 
	// 	CRect edgebox7;
	// 	edgebox7.SetRect(rcInsp.left +theApp.MarkPkg.nPreEdgePara7, rcInsp.bottom-15, rcInsp.left +20 +theApp.MarkPkg.nPreEdgePara7 ,rcInsp.bottom +15);
	// 	CRect edgebox8;
	// 	edgebox8.SetRect(rcInsp.left-15 , rcInsp.bottom-20 -theApp.MarkPkg.nPreEdgePara8, rcInsp.left +15 ,rcInsp.bottom -theApp.MarkPkg.nPreEdgePara8);

	// 	float ed_rate1;
	// 	float ed_rate2;
	// 	
	// 	ed_rate1 = 1 + (theApp.MarkPkg.nPreEdgePara1 * 0.1);
	// 	ed_rate2 = 1 + (theApp.MarkPkg.nPreEdgePara2 * 0.1);

	int cx = rcInsp.left + rcInsp.Width()/2;
	int cy = rcInsp.top + rcInsp.Height()/2;

	CRect edgebox1;
	edgebox1.SetRect(rcInsp.left-theApp.MarkPkg.nPreEdgeLength2/2, cy-theApp.MarkPkg.nPreEdgePara4/2-theApp.MarkPkg.nPreEdgePara2/2-EdgeCol, 
		rcInsp.left+theApp.MarkPkg.nPreEdgeLength2/2, cy-theApp.MarkPkg.nPreEdgePara4/2+theApp.MarkPkg.nPreEdgePara2/2-EdgeCol);

	CRect edgebox2;
	edgebox2.SetRect(cx-theApp.MarkPkg.nPreEdgePara3/2-theApp.MarkPkg.nPreEdgePara2/2, rcInsp.top-theApp.MarkPkg.nPreEdgePara1/2-EdgeCol, 
		cx-theApp.MarkPkg.nPreEdgePara3/2+theApp.MarkPkg.nPreEdgePara2/2, rcInsp.top+theApp.MarkPkg.nPreEdgePara1/2-EdgeCol);

	CRect edgebox3;
	edgebox3.SetRect(cx+theApp.MarkPkg.nPreEdgePara3/2-theApp.MarkPkg.nPreEdgePara2/2, rcInsp.top-theApp.MarkPkg.nPreEdgePara1/2-EdgeCol, 
		cx+theApp.MarkPkg.nPreEdgePara3/2+theApp.MarkPkg.nPreEdgePara2/2, rcInsp.top+theApp.MarkPkg.nPreEdgePara1/2-EdgeCol);

	CRect edgebox4;
	edgebox4.SetRect(rcInsp.right-theApp.MarkPkg.nPreEdgeLength2/2, cy-theApp.MarkPkg.nPreEdgePara4/2-theApp.MarkPkg.nPreEdgePara2/2-EdgeCol, 
		rcInsp.right+theApp.MarkPkg.nPreEdgeLength2/2, cy-theApp.MarkPkg.nPreEdgePara4/2+theApp.MarkPkg.nPreEdgePara2/2-EdgeCol);

	CRect edgebox5;
	edgebox5.SetRect(rcInsp.right-theApp.MarkPkg.nPreEdgeLength2/2, cy+theApp.MarkPkg.nPreEdgePara4/2-theApp.MarkPkg.nPreEdgePara2/2-EdgeCol, 
		rcInsp.right+theApp.MarkPkg.nPreEdgeLength2/2, cy+theApp.MarkPkg.nPreEdgePara4/2+theApp.MarkPkg.nPreEdgePara2/2-EdgeCol);

	CRect edgebox6;
	edgebox6.SetRect(cx-theApp.MarkPkg.nPreEdgePara3/2-theApp.MarkPkg.nPreEdgePara2/2, rcInsp.bottom-theApp.MarkPkg.nPreEdgePara1/2-EdgeCol, 
		cx-theApp.MarkPkg.nPreEdgePara3/2+theApp.MarkPkg.nPreEdgePara2/2, rcInsp.bottom+theApp.MarkPkg.nPreEdgePara1/2-EdgeCol);

	CRect edgebox7;
	edgebox7.SetRect(cx+theApp.MarkPkg.nPreEdgePara3/2-theApp.MarkPkg.nPreEdgePara2/2, rcInsp.bottom-theApp.MarkPkg.nPreEdgePara1/2-EdgeCol, 
		cx+theApp.MarkPkg.nPreEdgePara3/2+theApp.MarkPkg.nPreEdgePara2/2, rcInsp.bottom+theApp.MarkPkg.nPreEdgePara1/2-EdgeCol);

	CRect edgebox8;
	edgebox8.SetRect(rcInsp.left-theApp.MarkPkg.nPreEdgeLength2/2, cy+theApp.MarkPkg.nPreEdgePara4/2-theApp.MarkPkg.nPreEdgePara2/2-EdgeCol, 
		rcInsp.left+theApp.MarkPkg.nPreEdgeLength2/2, cy+theApp.MarkPkg.nPreEdgePara4/2+theApp.MarkPkg.nPreEdgePara2/2-EdgeCol);

	//예외검사 후 박스 그리기
	if(edgebox1.left < 0 || edgebox1.right < 0 || edgebox1.left > IMAGE_X_SIZE2 || edgebox1.right > IMAGE_X_SIZE2 ||
		edgebox1.top < 0 || edgebox1.bottom < 0 || edgebox1.top > IMAGE_Y_SIZE2 || edgebox1.bottom > IMAGE_Y_SIZE2)
	{
		//AfxMessageBox("edgebox1 size가 이미지 영역을 벗어납니다");
		return FALSE;
	}
	// 	else if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
	//  	pImgScrnView2->BorderRect(edgebox1, F_LIGHTBLUE);


	if(edgebox2.left < 0 || edgebox2.right < 0 || edgebox2.left > IMAGE_X_SIZE2 || edgebox2.right > IMAGE_X_SIZE2 ||
		edgebox2.top < 0 || edgebox2.bottom < 0 || edgebox2.top > IMAGE_Y_SIZE2 || edgebox2.bottom > IMAGE_Y_SIZE2)
	{
		//AfxMessageBox("edgebox2 size가 이미지 영역을 벗어납니다");
		return FALSE;
	}
	// 	else if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
	// 	pImgScrnView2->BorderRect(edgebox2, F_LIGHTBLUE);


	if(edgebox3.left < 0 || edgebox3.right < 0 || edgebox3.left > IMAGE_X_SIZE2 || edgebox3.right > IMAGE_X_SIZE2 ||
		edgebox3.top < 0 || edgebox3.bottom < 0 || edgebox3.top > IMAGE_Y_SIZE2 || edgebox3.bottom > IMAGE_Y_SIZE2)
	{
		//AfxMessageBox("edgebox3 size가 이미지 영역을 벗어납니다");
		return FALSE;
	}
	// 	else if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
	// 	pImgScrnView2->BorderRect(edgebox3, F_LIGHTBLUE);

	if(edgebox4.left < 0 || edgebox4.right < 0 || edgebox4.left > IMAGE_X_SIZE2 || edgebox4.right > IMAGE_X_SIZE2 ||
		edgebox4.top < 0 || edgebox4.bottom < 0 || edgebox4.top > IMAGE_Y_SIZE2 || edgebox4.bottom > IMAGE_Y_SIZE2)
	{
		//AfxMessageBox("edgebox4 size가 이미지 영역을 벗어납니다");
		return FALSE;
	}
	// 	else if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
	//  	pImgScrnView2->BorderRect(edgebox4, F_LIGHTBLUE);

	if(edgebox5.left < 0 || edgebox5.right < 0 || edgebox5.left > IMAGE_X_SIZE2 || edgebox5.right > IMAGE_X_SIZE2 ||
		edgebox5.top < 0 || edgebox5.bottom < 0 || edgebox5.top > IMAGE_Y_SIZE2 || edgebox5.bottom > IMAGE_Y_SIZE2)
	{
		//AfxMessageBox("edgebox5 size가 이미지 영역을 벗어납니다");
		return FALSE;
	}
	// 	else if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
	// 	pImgScrnView2->BorderRect(edgebox5, F_LIGHTBLUE);

	if(edgebox6.left < 0 || edgebox6.right < 0 || edgebox6.left > IMAGE_X_SIZE2 || edgebox6.right > IMAGE_X_SIZE2 ||
		edgebox6.top < 0 || edgebox6.bottom < 0 || edgebox6.top > IMAGE_Y_SIZE2 || edgebox6.bottom > IMAGE_Y_SIZE2)
	{
		//AfxMessageBox("edgebox6 size가 이미지 영역을 벗어납니다");
		return FALSE;
	}
	// 	else if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
	// 	pImgScrnView2->BorderRect(edgebox6, F_LIGHTBLUE);

	if(edgebox7.left < 0 || edgebox7.right < 0 || edgebox7.left > IMAGE_X_SIZE2 || edgebox7.right > IMAGE_X_SIZE2 ||
		edgebox7.top < 0 || edgebox7.bottom < 0 || edgebox7.top > IMAGE_Y_SIZE2 || edgebox7.bottom > IMAGE_Y_SIZE2)
	{
		//AfxMessageBox("edgebox7 size가 이미지 영역을 벗어납니다");
		return FALSE;
	}
	// 	else if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
	// 	pImgScrnView2->BorderRect(edgebox7, F_LIGHTBLUE);

	if(edgebox8.left < 0 || edgebox8.right < 0 || edgebox8.left > IMAGE_X_SIZE2 || edgebox8.right > IMAGE_X_SIZE2 ||
		edgebox8.top < 0 || edgebox8.bottom < 0 || edgebox8.top > IMAGE_Y_SIZE2 || edgebox8.bottom > IMAGE_Y_SIZE2)
	{
		//AfxMessageBox("edgebox8 size가 이미지 영역을 벗어납니다");
		return FALSE;
	}
	// 	else if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
	// 	pImgScrnView2->BorderRect(edgebox8, F_LIGHTBLUE);


	int Gray_Total1 = 0;
	int Gray_Total2 = 0;
	int Gray_Avg1 = 0;
	int Gray_Avg2 = 0;
	int nEdge1, nEdge2, nEdge3, nEdge4, nEdge5, nEdge6, nEdge7, nEdge8 = 0;
	int Range = theApp.MarkPkg.nPreEdgeRange;
	int nThres = 0;
	int nAddThres = 20;

	//-----------------------------------------------------------------------------------------------nEdge2
	EROIBW8 ROI(&Src,edgebox2.left, edgebox2.top , edgebox2.Width(), edgebox2.Height());
	nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
	if (nThres >= 255)
		nThres = 255;

	nEdge2 = EdgeBoxInsp(edgebox2,1,0,nThres);

	if( nEdge2 == -1 || nEdge2 > rcInsp.top+Range || nEdge2 < rcInsp.top-Range )
	{
		if(nEdge2 != -1)
			pImgScrnView2->CrossDraw( (short)(edgebox2.right-(edgebox2.Width()/2)),nEdge2, 1, F_LIGHTRED);
		nEdge2 = EdgeBoxInsp(edgebox2,1,-2,nThres);
		if( nEdge2 == -1 || nEdge2 > rcInsp.top+Range || nEdge2 < rcInsp.top-Range )
		{
			if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
			{
				pImgScrnView2->BorderRect(edgebox2, F_LIGHTRED);
				if(nEdge2 != -1)
					pImgScrnView2->CrossDraw( (short)(edgebox2.right-(edgebox2.Width()/2)),nEdge2, 1, F_LIGHTRED);
			}
			bRet = FALSE;
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
			{
				pImgScrnView2->BorderRect(edgebox2, F_LIGHTBLUE);
				pImgScrnView2->CrossDraw( (short)(edgebox2.right-(edgebox2.Width()/2)),nEdge2, 3, F_LIGHTGREEN);
			}
		}
	}
	else
	{
		if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
		{
			pImgScrnView2->BorderRect(edgebox2, F_LIGHTBLUE);
			pImgScrnView2->CrossDraw( (short)(edgebox2.right-(edgebox2.Width()/2)),nEdge2, 3, F_LIGHTGREEN);
		}
	}
	//---------------------------------------------------------------------------------------------------------
	//---------------------------------------------------------------------------------------------------------nEdge3
	ROI.SetPlacement(edgebox3.left, edgebox3.top , edgebox3.Width(), edgebox3.Height());
	nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
	if (nThres >= 255)
		nThres = 255;

	nEdge3 = EdgeBoxInsp(edgebox3,1,0, nThres);

	if( nEdge3 == -1 || nEdge3 > rcInsp.top+Range || nEdge3 < rcInsp.top-Range )
	{
		if(nEdge3 != -1)
			pImgScrnView2->CrossDraw( (short)(edgebox3.right-(edgebox3.Width()/2)),nEdge3, 1, F_LIGHTRED);
		nEdge3 = EdgeBoxInsp(edgebox3,1,-2,nThres);
		if( nEdge3 == -1 || nEdge3 > rcInsp.top+Range || nEdge3 < rcInsp.top-Range )
		{
			if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
			{
				pImgScrnView2->BorderRect(edgebox3, F_LIGHTRED);
				if(nEdge3 != -1)
					pImgScrnView2->CrossDraw( (short)(edgebox3.right-(edgebox3.Width()/2)),nEdge3, 1, F_LIGHTRED);
			}
			bRet = FALSE;
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
			{
				pImgScrnView2->BorderRect(edgebox3, F_LIGHTBLUE);
				pImgScrnView2->CrossDraw( (short)(edgebox3.right-(edgebox3.Width()/2)),nEdge3, 3, F_LIGHTGREEN);
			}
		}
	}
	else
	{
		if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
		{
			pImgScrnView2->BorderRect(edgebox3, F_LIGHTBLUE);
			pImgScrnView2->CrossDraw( (short)(edgebox3.right-(edgebox3.Width()/2)),nEdge3, 3, F_LIGHTGREEN);
		}
	}
	//---------------------------------------------------------------------------------------------------------
	//---------------------------------------------------------------------------------------------------------nEdge6
	ROI.SetPlacement(edgebox6.left, edgebox6.top , edgebox6.Width(), edgebox6.Height());
	nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
	if (nThres >= 255)
		nThres = 255;

	nEdge6 = EdgeBoxInsp(edgebox6,3,0, nThres);

	if( nEdge6 == -1 || nEdge6 > rcInsp.bottom+Range || nEdge6 < rcInsp.bottom-Range )
	{
		if(nEdge6 != -1)
			pImgScrnView2->CrossDraw( (short)(edgebox6.right-(edgebox6.Width()/2)),nEdge6+1, 1, F_LIGHTRED);
		nEdge6 = EdgeBoxInsp(edgebox6,3,2,nThres);

		if( nEdge6 == -1 || nEdge6 > rcInsp.bottom+Range || nEdge6 < rcInsp.bottom-Range )
		{
			if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
			{
				pImgScrnView2->BorderRect(edgebox6, F_LIGHTRED);
				if(nEdge6 != -1)
					pImgScrnView2->CrossDraw( (short)(edgebox6.right-(edgebox6.Width()/2)),nEdge6+1, 1, F_LIGHTRED);
			}
			bRet = FALSE;
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
			{
				pImgScrnView2->BorderRect(edgebox6, F_LIGHTBLUE);
				pImgScrnView2->CrossDraw( (short)(edgebox6.right-(edgebox6.Width()/2)),nEdge6+1, 3, F_LIGHTGREEN);
			}
		}
	}	
	else
	{
		if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
		{
			pImgScrnView2->BorderRect(edgebox6, F_LIGHTBLUE);
			pImgScrnView2->CrossDraw( (short)(edgebox6.right-(edgebox6.Width()/2)),nEdge6+1, 3, F_LIGHTGREEN);
		}
	}
	//---------------------------------------------------------------------------------------------------------
	//---------------------------------------------------------------------------------------------------------nEdge7

	ROI.SetPlacement(edgebox7.left, edgebox7.top , edgebox7.Width(), edgebox7.Height());
	nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
	if (nThres >= 255)
		nThres = 255;

	nEdge7 = EdgeBoxInsp(edgebox7,3,0, nThres);

	if( nEdge7 == -1 || nEdge7 > rcInsp.bottom+Range || nEdge7 < rcInsp.bottom-Range )
	{
		if(nEdge7 != -1)
			pImgScrnView2->CrossDraw( (short)(edgebox7.right-(edgebox7.Width()/2)),nEdge7+1, 1, F_LIGHTRED);
		nEdge7 = EdgeBoxInsp(edgebox7,3,2,nThres);
		if( nEdge7 == -1 || nEdge7 > rcInsp.bottom+Range || nEdge7 < rcInsp.bottom-Range )
		{
			if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
			{
				pImgScrnView2->BorderRect(edgebox7, F_LIGHTRED);
				if(nEdge7 != -1)
					pImgScrnView2->CrossDraw( (short)(edgebox7.right-(edgebox7.Width()/2)),nEdge7+1, 1, F_LIGHTRED);
			}
			bRet = FALSE;
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
			{
				pImgScrnView2->BorderRect(edgebox7, F_LIGHTBLUE);
				pImgScrnView2->CrossDraw( (short)(edgebox7.right-(edgebox7.Width()/2)),nEdge7+1, 3, F_LIGHTGREEN);
			}
		}
	}
	else
	{
		if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
		{
			pImgScrnView2->BorderRect(edgebox7, F_LIGHTBLUE);
			pImgScrnView2->CrossDraw( (short)(edgebox7.right-(edgebox7.Width()/2)),nEdge7+1, 3, F_LIGHTGREEN);
		}
	}
	//---------------------------------------------------------------------------------------------------------
	int gap;

	if( (abs(edgebox1.top - nEdge2) < 70) && (abs(edgebox2.right - edgebox1.right) < 70) )
	{
		gap = 15;
		//-----------------------------------------------------------------------------------------------------Edge1
		if( nEdge2 > 1 && nEdge2 < IMAGE_Y_SIZE1-1)
		{	
			edgebox1.top = nEdge2 + 10;
			edgebox1.bottom = nEdge2 + 35;
		}

		ROI.SetPlacement(edgebox1.left, edgebox1.top , edgebox1.Width(), edgebox1.Height());
		nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
		if (nThres >= 255)
			nThres = 255;

		nEdge1 = EdgeBoxInsp(edgebox1,0,0,nThres);

		if( nEdge1 == -1 ||  nEdge1 > rcInsp.left+Range || nEdge1 < rcInsp.left-Range)
		{
			if(nEdge1 != -1)
				pImgScrnView2->CrossDraw(nEdge1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 1, F_LIGHTRED);
			nEdge1 = EdgeBoxInsp(edgebox1,0,-1,nThres);
			if( nEdge1 == -1 ||  nEdge1 > rcInsp.left+Range || nEdge1 < rcInsp.left-Range)
			{
				if(nEdge1 != -1)
					pImgScrnView2->CrossDraw(nEdge1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 1, F_LIGHTRED);
				nEdge1 = EdgeBoxInsp(edgebox1,0,-2,nThres);
				if( nEdge1 == -1 ||  nEdge1 > rcInsp.left+Range || nEdge1 < rcInsp.left-Range)
				{
					if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
					{
						pImgScrnView2->BorderRect(edgebox1, F_LIGHTRED);
						if(nEdge1 != -1)
							pImgScrnView2->CrossDraw(nEdge1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 1, F_LIGHTRED);
					}
					bRet = FALSE;
				}
				else
				{
					if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
					{
						pImgScrnView2->BorderRect(edgebox1, F_LIGHTBLUE);
						pImgScrnView2->CrossDraw(nEdge1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 3, F_LIGHTGREEN);
					}
				}
			}
			else
			{
				if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
				{
					pImgScrnView2->BorderRect(edgebox1, F_LIGHTBLUE);
					pImgScrnView2->CrossDraw(nEdge1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 3, F_LIGHTGREEN);
				}
			}
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
			{
				pImgScrnView2->BorderRect(edgebox1, F_LIGHTBLUE);
				pImgScrnView2->CrossDraw(nEdge1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 3, F_LIGHTGREEN);
			}
		}
		//--------------------------------------------------------------------------------------------------------------------
		//--------------------------------------------------------------------------------------------------------------------Edge4
		if( nEdge3 > 1 && nEdge3 < IMAGE_Y_SIZE1-1)
		{
			edgebox4.top = nEdge3 + 10;
			edgebox4.bottom = nEdge3 + 35;
		}

		ROI.SetPlacement(edgebox4.left, edgebox4.top , edgebox4.Width(), edgebox4.Height());
		nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
		if (nThres >= 255)
			nThres = 255;

		nEdge4 = EdgeBoxInsp(edgebox4,2,0,nThres);

		if( nEdge4 == -1 || nEdge4 > rcInsp.right+Range || nEdge4 < rcInsp.right-Range)
		{
			if( nEdge4 != -1)
				pImgScrnView2->CrossDraw(nEdge4+1, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 1, F_LIGHTRED);
			nEdge4 = EdgeBoxInsp(edgebox4,2,1,nThres);
			if( nEdge4 == -1 || nEdge4 > rcInsp.right+Range || nEdge4 < rcInsp.right-Range)
			{
				if( nEdge4 != -1)
					pImgScrnView2->CrossDraw(nEdge4+1, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 1, F_LIGHTRED);
				nEdge4 = EdgeBoxInsp(edgebox4,2,2,nThres);
				if( nEdge4 == -1 || nEdge4 > rcInsp.right+Range || nEdge4 < rcInsp.right-Range)
				{
					if( nEdge4 != -1)
						pImgScrnView2->CrossDraw(nEdge4+1, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 1, F_LIGHTRED);
					if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
					{
						pImgScrnView2->BorderRect(edgebox4, F_LIGHTRED);
						if( nEdge4 != -1)
							pImgScrnView2->CrossDraw(nEdge4+1, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 1, F_LIGHTRED);
					}
					bRet = FALSE;
				}
				else
				{
					if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
					{
						pImgScrnView2->BorderRect(edgebox4, F_LIGHTBLUE);
						pImgScrnView2->CrossDraw(nEdge4+1, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 3, F_LIGHTGREEN);
					}
				}
			}
			else
			{
				if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
				{
					pImgScrnView2->BorderRect(edgebox4, F_LIGHTBLUE);
					pImgScrnView2->CrossDraw(nEdge4+1, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 3, F_LIGHTGREEN);
				}
			}
		}	
		else
		{
			if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
			{
				pImgScrnView2->BorderRect(edgebox4, F_LIGHTBLUE);
				pImgScrnView2->CrossDraw(nEdge4+1, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 3, F_LIGHTGREEN);
			}
		}
		//--------------------------------------------------------------------------------------------------------------------
		//--------------------------------------------------------------------------------------------------------------------Edge5
		if( nEdge7 > 1 && nEdge7 < IMAGE_Y_SIZE1-1)
		{
			edgebox5.top = nEdge7 - 35;
			edgebox5.bottom = nEdge7 - 10;
		}

		ROI.SetPlacement(edgebox5.left, edgebox5.top , edgebox5.Width(), edgebox5.Height());
		nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
		if (nThres >= 255)
			nThres = 255;

		nEdge5 = EdgeBoxInsp(edgebox5,2,0,nThres);

		if( nEdge5 == -1 || nEdge5 > rcInsp.right+Range || nEdge5 < rcInsp.right-Range)
		{
			if(nEdge5 != -1)
				pImgScrnView2->CrossDraw(nEdge5+1, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 1, F_LIGHTRED);
			nEdge5 = EdgeBoxInsp(edgebox5,2,1,nThres);
			if( nEdge5 == -1 || nEdge5 > rcInsp.right+Range || nEdge5 < rcInsp.right-Range)
			{
				if(nEdge5 != -1)
					pImgScrnView2->CrossDraw(nEdge5+1, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 1, F_LIGHTRED);
				nEdge5 = EdgeBoxInsp(edgebox5,2,2,nThres);
				if( nEdge5 == -1 || nEdge5 > rcInsp.right+Range || nEdge5 < rcInsp.right-Range)
				{
					if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
					{
						pImgScrnView2->BorderRect(edgebox5, F_LIGHTRED);
						if(nEdge5 != -1)
							pImgScrnView2->CrossDraw(nEdge5+1, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 1, F_LIGHTRED);
					}
					bRet = FALSE;
				}
				else
				{
					if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
					{
						pImgScrnView2->BorderRect(edgebox5, F_LIGHTBLUE);
						pImgScrnView2->CrossDraw(nEdge5+1, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 3, F_LIGHTGREEN);
					}
				}
			}
			else
			{
				if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
				{
					pImgScrnView2->BorderRect(edgebox5, F_LIGHTBLUE);
					pImgScrnView2->CrossDraw(nEdge5+1, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 3, F_LIGHTGREEN);
				}
			}
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
			{
				pImgScrnView2->BorderRect(edgebox5, F_LIGHTBLUE);
				pImgScrnView2->CrossDraw(nEdge5+1, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 3, F_LIGHTGREEN);
			}
		}
		//--------------------------------------------------------------------------------------------------------------------
		//--------------------------------------------------------------------------------------------------------------------Edge8
		if( nEdge6 > 1 && nEdge6 < IMAGE_Y_SIZE1-1)
		{
			edgebox8.top = nEdge6 - 35;
			edgebox8.bottom = nEdge6 - 10;
		}

		ROI.SetPlacement(edgebox8.left, edgebox8.top , edgebox8.Width(), edgebox8.Height());
		nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
		if (nThres >= 255)
			nThres = 255;

		nEdge8 = EdgeBoxInsp(edgebox8,0,0,nThres);

		if( nEdge8 == -1 ||  nEdge8 > rcInsp.left+Range || nEdge8 < rcInsp.left-Range)
		{
			if(nEdge8 != -1)
				nEdge8 = EdgeBoxInsp(edgebox8,0,-1,nThres);
			if( nEdge8 == -1 ||  nEdge8 > rcInsp.left+Range || nEdge8 < rcInsp.left-Range)
			{
				if(nEdge8 != -1)
					pImgScrnView2->CrossDraw(nEdge8, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 1, F_LIGHTRED);
				nEdge8 = EdgeBoxInsp(edgebox8,0,-2,nThres);
				if( nEdge8 == -1 ||  nEdge8 > rcInsp.left+Range || nEdge8 < rcInsp.left-Range)
				{
					if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
					{
						pImgScrnView2->BorderRect(edgebox8, F_LIGHTRED);
						if(nEdge8 != -1)
							pImgScrnView2->CrossDraw(nEdge8, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 1, F_LIGHTRED);
					}
					bRet = FALSE;
				}
				else
				{
					if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
					{
						pImgScrnView2->BorderRect(edgebox8, F_LIGHTBLUE);
						pImgScrnView2->CrossDraw(nEdge8, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 3, F_LIGHTGREEN);
					}
				}
			}
			else
			{
				if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
				{
					pImgScrnView2->BorderRect(edgebox8, F_LIGHTBLUE);
					pImgScrnView2->CrossDraw(nEdge8, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 3, F_LIGHTGREEN);
				}
			}
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
			{
				pImgScrnView2->BorderRect(edgebox8, F_LIGHTBLUE);
				pImgScrnView2->CrossDraw(nEdge8, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 3, F_LIGHTGREEN);
			}
		}
		//--------------------------------------------------------------------------------------------------------------------
	}
	else
	{
		gap = 20;
		//--------------------------------------------------------------------------------------------------------------------nEdge1
		ROI.SetPlacement(edgebox1.left, edgebox1.top , edgebox1.Width(), edgebox1.Height());
		nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
		if (nThres >= 255)
			nThres = 255;

		nEdge1 = EdgeBoxInsp(edgebox1,0,0,nThres);

		if( nEdge1 == -1 ||  nEdge1 > rcInsp.left+Range || nEdge1 < rcInsp.left-Range)
		{
			if(nEdge1 != -1)
				pImgScrnView2->CrossDraw(nEdge1-1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 1, F_LIGHTRED);
			edgebox1.top += 20;
			edgebox1.bottom += 20;
			nEdge1 = EdgeBoxInsp(edgebox1,0,0,nThres);
			if( nEdge1 == -1 ||  nEdge1 > rcInsp.left+Range || nEdge1 < rcInsp.left-Range)
			{
				if(nEdge1 != -1)
					pImgScrnView2->CrossDraw(nEdge1-1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 1, F_LIGHTRED);
				edgebox1.top -= 20;
				edgebox1.bottom -= 20;
				nEdge1 = EdgeBoxInsp(edgebox1,0,-2,nThres);
				if( nEdge1 == -1 ||  nEdge1 > rcInsp.left+Range || nEdge1 < rcInsp.left-Range)
				{
					if(nEdge1 != -1)
						pImgScrnView2->CrossDraw(nEdge1-1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 1, F_LIGHTRED);
					edgebox1.top += 20;
					edgebox1.bottom += 20;
					nEdge1 = EdgeBoxInsp(edgebox1,0,-2,nThres);
					if( nEdge1 == -1 ||  nEdge1 > rcInsp.left+Range || nEdge1 < rcInsp.left-Range)
					{
						if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
						{
							pImgScrnView2->BorderRect(edgebox1, F_LIGHTRED);
							if(nEdge1 != -1)
								pImgScrnView2->CrossDraw(nEdge1-1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 1, F_LIGHTRED);
						}
						bRet = FALSE;
					}
					else
					{
						if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
						{
							pImgScrnView2->BorderRect(edgebox1, F_LIGHTBLUE);
							pImgScrnView2->CrossDraw(nEdge1-1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 3, F_LIGHTGREEN);
						}
					}
				}
				else
				{
					if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
					{
						pImgScrnView2->BorderRect(edgebox1, F_LIGHTBLUE);
						pImgScrnView2->CrossDraw(nEdge1-1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 3, F_LIGHTGREEN);
					}
				}
			}
			else
			{
				if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
				{
					pImgScrnView2->BorderRect(edgebox1, F_LIGHTBLUE);
					pImgScrnView2->CrossDraw(nEdge1-1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 3, F_LIGHTGREEN);
				}
			}
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
			{
				pImgScrnView2->BorderRect(edgebox1, F_LIGHTBLUE);
				pImgScrnView2->CrossDraw(nEdge1-1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 3, F_LIGHTGREEN);
			}
		}
		//--------------------------------------------------------------------------------------------------------nEdge4
		ROI.SetPlacement(edgebox4.left, edgebox4.top , edgebox4.Width(), edgebox4.Height());
		nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
		if (nThres >= 255)
			nThres = 255;

		nEdge4 = EdgeBoxInsp(edgebox4,2,0,nThres);

		if( nEdge4 == -1 || nEdge4 > rcInsp.right+Range || nEdge4 < rcInsp.right-Range)
		{
			if( nEdge4 != -1)
				pImgScrnView2->CrossDraw(nEdge4+2, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 1, F_LIGHTRED);
			edgebox4.top += 20;
			edgebox4.bottom += 20;
			nEdge4 = EdgeBoxInsp(edgebox4,2,0,nThres);
			if( nEdge4 == -1 || nEdge4 > rcInsp.right+Range || nEdge4 < rcInsp.right-Range)
			{
				if( nEdge4 != -1)
					pImgScrnView2->CrossDraw(nEdge4+2, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 1, F_LIGHTRED);
				edgebox4.top -= 20;
				edgebox4.bottom -= 20;
				nEdge4 = EdgeBoxInsp(edgebox4,2,2,nThres);
				if( nEdge4 == -1 || nEdge4 > rcInsp.right+Range || nEdge4 < rcInsp.right-Range)
				{
					if( nEdge4 != -1)
						pImgScrnView2->CrossDraw(nEdge4+2, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 1, F_LIGHTRED);
					edgebox4.top += 20;
					edgebox4.bottom += 20;
					nEdge4 = EdgeBoxInsp(edgebox4,2,2,nThres);
					if( nEdge4 == -1 || nEdge4 > rcInsp.right+Range || nEdge4 < rcInsp.right-Range)
					{
						if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
						{
							pImgScrnView2->BorderRect(edgebox4, F_LIGHTRED);
							if( nEdge4 != -1)
								pImgScrnView2->CrossDraw(nEdge4+2, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 1, F_LIGHTRED);
						}
						bRet = FALSE;
					}
					else
					{
						if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
						{
							pImgScrnView2->BorderRect(edgebox4, F_LIGHTBLUE);
							pImgScrnView2->CrossDraw(nEdge4+2, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 3, F_LIGHTGREEN);
						}
					}
				}
				else
				{
					if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
					{
						pImgScrnView2->BorderRect(edgebox4, F_LIGHTBLUE);
						pImgScrnView2->CrossDraw(nEdge4+2, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 3, F_LIGHTGREEN);
					}
				}
			}
			else
			{
				if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
				{
					pImgScrnView2->BorderRect(edgebox4, F_LIGHTBLUE);
					pImgScrnView2->CrossDraw(nEdge4+2, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 3, F_LIGHTGREEN);
				}
			}
		}	
		else
		{
			if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
			{
				pImgScrnView2->BorderRect(edgebox4, F_LIGHTBLUE);
				pImgScrnView2->CrossDraw(nEdge4+2, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 3, F_LIGHTGREEN);
			}
		}
		//------------------------------------------------------------------------------------------------------nEdge5
		ROI.SetPlacement(edgebox5.left, edgebox5.top , edgebox5.Width(), edgebox5.Height());
		nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
		if (nThres >= 255)
			nThres = 255;

		nEdge5 = EdgeBoxInsp(edgebox5,2,0,nThres);

		if( nEdge5 == -1 || nEdge5 > rcInsp.right+Range || nEdge5 < rcInsp.right-Range)
		{
			if(nEdge5 != -1)
				pImgScrnView2->CrossDraw(nEdge5+2, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 1, F_LIGHTRED);
			edgebox5.top -= 20;
			edgebox5.bottom -= 20;
			nEdge5 = EdgeBoxInsp(edgebox5,2,0,nThres);
			if( nEdge5 == -1 || nEdge5 > rcInsp.right+Range || nEdge5 < rcInsp.right-Range)
			{
				if(nEdge5 != -1)
					pImgScrnView2->CrossDraw(nEdge5+2, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 1, F_LIGHTRED);
				edgebox5.top += 20;
				edgebox5.bottom += 20;
				nEdge5 = EdgeBoxInsp(edgebox5,2,2,nThres);
				if( nEdge5 == -1 || nEdge5 > rcInsp.right+Range || nEdge5 < rcInsp.right-Range)
				{
					if(nEdge5 != -1)
						pImgScrnView2->CrossDraw(nEdge5+2, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 1, F_LIGHTRED);
					edgebox4.top -= 20;
					edgebox4.bottom -= 20;
					nEdge5 = EdgeBoxInsp(edgebox5,2,2,nThres);
					if( nEdge5 == -1 || nEdge5 > rcInsp.right+Range || nEdge5 < rcInsp.right-Range)
					{
						if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
						{
							pImgScrnView2->BorderRect(edgebox5, F_LIGHTRED);
							if(nEdge5 != -1)
								pImgScrnView2->CrossDraw(nEdge5+2, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 1, F_LIGHTRED);
						}
						bRet = FALSE;
					}
					else
					{
						if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
						{
							pImgScrnView2->BorderRect(edgebox5, F_LIGHTBLUE);
							pImgScrnView2->CrossDraw(nEdge5+2,(short)(edgebox5.bottom-(edgebox5.Height()/2)), 3, F_LIGHTGREEN);
						}
					}
				}
				else
				{
					if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
					{
						pImgScrnView2->BorderRect(edgebox5, F_LIGHTBLUE);
						pImgScrnView2->CrossDraw(nEdge5+2, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 3, F_LIGHTGREEN);
					}
				}
			}
			else
			{
				if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
				{
					pImgScrnView2->BorderRect(edgebox5, F_LIGHTBLUE);
					pImgScrnView2->CrossDraw(nEdge5+2, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 3, F_LIGHTGREEN);
				}
			}
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
			{
				pImgScrnView2->BorderRect(edgebox5, F_LIGHTBLUE);
				pImgScrnView2->CrossDraw(nEdge5+2, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 3, F_LIGHTGREEN);
			}
		}
		//----------------------------------------------------------------------------------------------------nEdge8
		ROI.SetPlacement(edgebox8.left, edgebox8.top , edgebox8.Width(), edgebox8.Height());
		nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
		if (nThres >= 255)
			nThres = 255;

		nEdge8 = EdgeBoxInsp(edgebox8,0,0,nThres);

		if( nEdge8 == -1 ||  nEdge8 > rcInsp.left+Range || nEdge8 < rcInsp.left-Range)
		{
			if(nEdge8 != -1)
				pImgScrnView2->CrossDraw(nEdge8-1, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 1, F_LIGHTRED);
			edgebox8.top -= 20;
			edgebox8.bottom -= 20;
			nEdge8 = EdgeBoxInsp(edgebox8,0,0,nThres);
			if( nEdge8 == -1 ||  nEdge8 > rcInsp.left+Range || nEdge8 < rcInsp.left-Range)
			{
				if(nEdge8 != -1)
					pImgScrnView2->CrossDraw(nEdge8-1, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 1, F_LIGHTRED);
				edgebox8.top += 20;
				edgebox8.bottom += 20;
				nEdge8 = EdgeBoxInsp(edgebox8,0,-2,nThres);
				if( nEdge8 == -1 ||  nEdge8 > rcInsp.left+Range || nEdge8 < rcInsp.left-Range)
				{
					if(nEdge8 != -1)
						pImgScrnView2->CrossDraw(nEdge8-1, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 1, F_LIGHTRED);
					edgebox8.top -= 20;
					edgebox8.bottom -= 20;
					nEdge8 = EdgeBoxInsp(edgebox8,0,-2,nThres);
					if( nEdge8 == -1 ||  nEdge8 > rcInsp.left+Range || nEdge8 < rcInsp.left-Range)
					{
						if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
						{
							pImgScrnView2->BorderRect(edgebox8, F_LIGHTRED);
							if(nEdge8 != -1)
								pImgScrnView2->CrossDraw(nEdge8-1, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 1, F_LIGHTRED);
						}
						bRet = FALSE;
					}
					else
					{
						if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
						{
							pImgScrnView2->BorderRect(edgebox8, F_LIGHTBLUE);
							pImgScrnView2->CrossDraw(nEdge8-1, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 3, F_LIGHTGREEN);
						}
					}
				}
				else
				{
					if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
					{
						pImgScrnView2->BorderRect(edgebox8, F_LIGHTBLUE);
						pImgScrnView2->CrossDraw(nEdge8-1, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 3, F_LIGHTGREEN);
					}
				}
			}
			else
			{
				if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
				{
					pImgScrnView2->BorderRect(edgebox8, F_LIGHTBLUE);
					pImgScrnView2->CrossDraw(nEdge8-1, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 3, F_LIGHTGREEN);
				}
			}
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
			{
				pImgScrnView2->BorderRect(edgebox8, F_LIGHTBLUE);
				pImgScrnView2->CrossDraw(nEdge8-1, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 3, F_LIGHTGREEN);
			}
		}

	}

	if( abs(nEdge1-nEdge8) > gap || abs(nEdge2-nEdge3) > gap || abs(nEdge4-nEdge5) > gap || abs(nEdge6-nEdge7) > gap )
		bRet = FALSE;

	if(bRet == TRUE && pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
		pImgScrnView2->TextOut(	(short)(rcInsp.left+10), (short)(rcInsp.top+10), "OK", F_LIGHTGREEN, F_LIGHTGREEN, 30);
	else if(bRet == FALSE && pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
		pImgScrnView2->TextOut(	(short)(rcInsp.left+10), (short)(rcInsp.top+10), "NG", F_LIGHTRED, F_LIGHTRED, 30);


	ch_left = nEdge1 - (rcInsp.left-ch_x);
	ch_top = nEdge3 - (rcInsp.top-ch_y);
	ch_right = nEdge5 - (rcInsp.right-ch_x);
	ch_bottom = nEdge7 - (rcInsp.bottom-ch_y);

	In_EdgeRect.left = (nEdge1+nEdge8)/2;
	In_EdgeRect.top = (nEdge2+nEdge3)/2;
	In_EdgeRect.right = (nEdge4+nEdge5)/2;
	In_EdgeRect.bottom = (nEdge6+nEdge7)/2;

	if(m_TestMode == FALSE)
	{
		Edge_left[PreShutNum][nj*2+ni] = nEdge1 - (rcInsp.left-ch_x);
		Edge_top[PreShutNum][nj*2+ni] = nEdge3 - (rcInsp.top-ch_y);
		Edge_right[PreShutNum][nj*2+ni] = nEdge5 - (rcInsp.right-ch_x);
		Edge_bottom[PreShutNum][nj*2+ni] = nEdge7 - (rcInsp.bottom-ch_y);

		In_EdgeRect_Res[PreShutNum][nj*2+ni].left = (nEdge1+nEdge8)/2;
		In_EdgeRect_Res[PreShutNum][nj*2+ni].top = (nEdge2+nEdge3)/2;
		In_EdgeRect_Res[PreShutNum][nj*2+ni].right = (nEdge4+nEdge5)/2;
		In_EdgeRect_Res[PreShutNum][nj*2+ni].bottom = (nEdge6+nEdge7)/2;
	}



	// 	if(bEdge == TRUE)
	// 	AfxMessageBox("엣지");
	// 	else
	// 	AfxMessageBox("엣지없음");



	// 
	// 	EROIBW8 eRoi;
	// 	eRoi.Attach(&Src);
	// 	eRoi.SetPlacement(rcInsp.left,rcInsp.top,rcInsp.Width(),rcInsp.Height());
	// 
	// 	//구현
	// 	// Buffer
	// 	CvSize sizezCvImg;
	// 
	// 	IplImage* SRCcvimg;
	// 	sizezCvImg.width = eRoi.GetWidth();
	// 	sizezCvImg.height = eRoi.GetHeight();
	// 	SRCcvimg = cvCreateImageHeader(sizezCvImg, IPL_DEPTH_8U, 1);
	// 	cvSetData( SRCcvimg, (char *)eRoi.GetImagePtr(), eRoi.GetRowPitch());
	// 
	// 	IplImage* COLORRSTcvimg = cvCreateImage(cvGetSize(SRCcvimg), IPL_DEPTH_8U, 3);
	// 	cvCvtColor(SRCcvimg, COLORRSTcvimg, CV_GRAY2BGR);
	// 	
	// 	sizezCvImg.width = rcInsp.Width();
	// 	sizezCvImg.height = rcInsp.Height();
	// 
	// 	IplImage* INPcvimg;
	// 	INPcvimg = cvCreateImageHeader(sizezCvImg, IPL_DEPTH_8U, 1);
	// 	cvSetData( INPcvimg, (char *)eRoi.GetImagePtr(), eRoi.GetRowPitch());
	// 	
	// 	sizezCvImg.width = eRoi.GetWidth();
	// 	sizezCvImg.height = eRoi.GetHeight();
	// 	IplImage* TMPcvimg = cvCreateImage(sizezCvImg, IPL_DEPTH_8U, 1);
	// 	IplImage* COLORTMPcvimg = cvCreateImage(sizezCvImg, IPL_DEPTH_8U, 3);
	// 	cvCopy(SRCcvimg, TMPcvimg);
	// 	cvCvtColor(SRCcvimg, COLORTMPcvimg, CV_GRAY2BGR);
	// 
	// 	//IplImage* DCTcvimg = DCT_Mod1(TMPcvimg,5,10,0);//DCT_Mod1_Main(TMPcvimg, 5, 10, 0, 1);
	// 	IplImage* DCTcvimg = DCT_Mod1(TMPcvimg,theApp.MarkPkg.nPreEdgeLowLimit,
	// 									theApp.MarkPkg.nPreEdgeHighLimit,theApp.MarkPkg.nPreEdgeInverse);
	// 	cvResize(DCTcvimg, TMPcvimg);
	// 	
	// 	int DarkPixelsCnt = 0;
	// 	
	// 	CvScalar arCvScala;
	// 	arCvScala.val[0] = 0; arCvScala.val[1] = 0; arCvScala.val[2] = 180;
	// 	for (int mm = 0; mm < TMPcvimg->width; mm++)
	// 		for (int nn = 0; nn < TMPcvimg->height; nn++)
	// 		{
	// 			if (cvGetReal2D(TMPcvimg, nn, mm) < theApp.MarkPkg.nPreEdgethreshold/*180*//*220*/)
	// 			{
	// 				DarkPixelsCnt++;
	// 				cvSet2D(COLORTMPcvimg, nn, mm, arCvScala);
	// 			}
	// 		}
	// 		
	// 		CvFont font;
	// 		cvInitFont(&font, CV_FONT_HERSHEY_SIMPLEX, 1.5, 1.5, 0, 3, CV_AA);

	// 		if (theApp.MarkPkg.nPreEdgeCriteria < DarkPixelsCnt)
	// 		{
	// 			pImgScrnView2->TextOut(	(short)rcInsp.left, (short)rcInsp.top+10, 
	// 									"NG", F_LIGHTRED, F_LIGHTRED, 30);
	// 			bRet = FALSE;
	// 		}
	// 		else
	// 		{
	// 			pImgScrnView2->TextOut(	(short)rcInsp.left, (short)rcInsp.top+10, 
	// 									"OK", F_LIGHTGREEN, F_LIGHTGREEN, 30);
	// 			bRet = TRUE;
	// 		}

	///////////////////
	// 	eRoi.Detach();
	// 
	// 	cvReleaseImage(&DCTcvimg);
	// 	cvReleaseImage(&COLORTMPcvimg);
	// 	//cvReleaseImage(&INPcvimg);			//
	// 	cvReleaseImage(&TMPcvimg);
	// 	cvReleaseImage(&COLORRSTcvimg);
	// 	//cvReleaseImage(&SRCcvimg);			//
	// 
	// 	//pFrame1->EFind.ImageTransfer(1, IMAGE_X_SIZE2, IMAGE_Y_SIZE2, InspRealImg); // 20170914  test

	return bRet;
}

int CInsp2::EdgeBoxInsp(CRect box, int type, int Range, int nThres)
{
	int Gray_Value = 0;
	int Gray_Total1 = 0;
	int Gray_Total2 = 0;
	int Gray_Total3 = 0;
	int Gray_Avg1 = 0;
	int Gray_Avg2 = 0;
	int Gray_Avg3 = 0;
	int nEdge = -1;
	int nEdgeVal = 0;

	if(theApp.MarkPkg.nPreEdgePara9 < 50)
		nEdgeVal = 50;
	else
		nEdgeVal = theApp.MarkPkg.nPreEdgePara9;

	if(box.left == box.right || box.bottom == box.top)
	{


		if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
			pImgScrnView2->BorderRect(box, F_LIGHTRED);
		//AfxMessageBox("Edgebox 크기오류")

		return nEdge;
	}

	switch(type)
	{
	case 0:
		{
			for(int i = box.right; i >= box.left+2; i--)
			{
				for( int j = box.top; j <= box.bottom; j++)	
				{
					if(pFrame1->bABoard)
						Gray_Value = pFrame1->Board.InspImg2[i +j*IMAGE_X_SIZE2];
					else
						Gray_Value = pFrame1->MBoard.InspImg3[i +j*IMAGE_X_SIZE2];

					if( Gray_Value >= nThres)
						Gray_Total1 += 255;
				}

				Gray_Avg1 = Gray_Total1/(box.bottom-box.top);
				Gray_Total1 = 0;

				for( int k = box.top; k <= box.bottom; k++)	
				{
					if(pFrame1->bABoard)
						Gray_Value = pFrame1->Board.InspImg2[i-2+Range +k*IMAGE_X_SIZE2];
					else
						Gray_Value = pFrame1->MBoard.InspImg3[i-2+Range +k*IMAGE_X_SIZE2];

					if( Gray_Value >= nThres )
						Gray_Total2 += 255;
				}

				Gray_Avg2 = Gray_Total2/(box.bottom-box.top);
				Gray_Total2 = 0;

				if( (Gray_Avg1-Gray_Avg2) < 10-nEdgeVal)
					continue;

				if((Gray_Avg1-Gray_Avg2) > nEdgeVal)
				{
					for( int k = box.top; k <= box.bottom; k++)	
					{
						if(pFrame1->bABoard)
							Gray_Value = pFrame1->Board.InspImg2[i-3+Range +k*IMAGE_X_SIZE2];
						else
							Gray_Value = pFrame1->MBoard.InspImg3[i-3+Range +k*IMAGE_X_SIZE2];

						if( Gray_Value >= nThres )
							Gray_Total3 += 255;
					}

					Gray_Avg3 = Gray_Total3/(box.bottom-box.top);
					Gray_Total3 = 0;

					if((Gray_Avg1-Gray_Avg3) > nEdgeVal)
					{
						// 					if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
						// 					pImgScrnView2->CrossDraw(i-1,box.bottom-(box.Height()/2), 3, F_LIGHTGREEN);

						nEdge = i-1;
						break;
					}
				}
			}
		}
		break;
	case 1:
		{
			for(int i = box.bottom; i >= box.top+2; i--)
			{
				for( int j = box.left; j <= box.right; j++)	
				{
					if(pFrame1->bABoard)
						Gray_Value = pFrame1->Board.InspImg2[j +i*IMAGE_X_SIZE2];
					else
						Gray_Value = pFrame1->MBoard.InspImg3[j +i*IMAGE_X_SIZE2];

					if( Gray_Value >= nThres )
						Gray_Total1 += 255;
				}

				Gray_Avg1 = Gray_Total1/(box.right-box.left);
				Gray_Total1 = 0;


				for( int k = box.left; k <= box.right; k++)	
				{
					if(pFrame1->bABoard)
						Gray_Value = pFrame1->Board.InspImg2[k +(i-2+Range)*IMAGE_X_SIZE2];
					else
						Gray_Value = pFrame1->MBoard.InspImg3[k +(i-2+Range)*IMAGE_X_SIZE2];

					if( Gray_Value >= nThres )
						Gray_Total2 += 255;
				}

				Gray_Avg2 = Gray_Total2/(box.right-box.left);
				Gray_Total2 = 0;

				if( (Gray_Avg1-Gray_Avg2) < 10-nEdgeVal)
					continue;

				if((Gray_Avg1-Gray_Avg2) > nEdgeVal)
				{
					for( int k = box.left; k <= box.right; k++)	
					{
						if(pFrame1->bABoard)
							Gray_Value = pFrame1->Board.InspImg2[k +(i-3+Range)*IMAGE_X_SIZE2];
						else
							Gray_Value = pFrame1->MBoard.InspImg3[k +(i-3+Range)*IMAGE_X_SIZE2];

						if( Gray_Value >= nThres )
							Gray_Total3 += 255;
					}
					Gray_Avg3 = Gray_Total3/(box.right-box.left);
					Gray_Total3 = 0;

					if((Gray_Avg1-Gray_Avg3) > nEdgeVal)
					{
						// 					if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
						// 					pImgScrnView2->CrossDraw(box.right-(box.Width()/2),i-1, 3, F_LIGHTGREEN);

						nEdge = i-1;	
						break;
					}
				}
			}
		}
		break;
	case 2:
		{
			for(int i = box.left; i <= box.right-2; i++)
			{
				for( int j = box.top; j <= box.bottom; j++)	
				{
					if(pFrame1->bABoard)
						Gray_Value = pFrame1->Board.InspImg2[i +j*IMAGE_X_SIZE2];
					else
						Gray_Value = pFrame1->MBoard.InspImg3[i +j*IMAGE_X_SIZE2];

					if( Gray_Value >= nThres )
						Gray_Total1 += 255;
				}

				Gray_Avg1 = Gray_Total1/(box.bottom-box.top);
				Gray_Total1 = 0;

				for( int k = box.top; k <= box.bottom; k++)	
				{
					if(pFrame1->bABoard)
						Gray_Value = pFrame1->Board.InspImg2[i+2+Range +k*IMAGE_X_SIZE2];
					else
						Gray_Value = pFrame1->MBoard.InspImg3[i+2+Range +k*IMAGE_X_SIZE2];

					if( Gray_Value >= nThres )
						Gray_Total2 += 255;
				}

				Gray_Avg2 = Gray_Total2/(box.bottom-box.top);
				Gray_Total2 = 0;

				if( (Gray_Avg1-Gray_Avg2) < 10-nEdgeVal)
					continue;

				if((Gray_Avg1-Gray_Avg2) > nEdgeVal)
				{
					for( int k = box.top; k <= box.bottom; k++)	
					{
						if(pFrame1->bABoard)
							Gray_Value = pFrame1->Board.InspImg2[i+3+Range +k*IMAGE_X_SIZE2];
						else
							Gray_Value = pFrame1->MBoard.InspImg3[i+3+Range +k*IMAGE_X_SIZE2];

						if( Gray_Value >= nThres )
							Gray_Total3 += 255;
					}

					Gray_Avg3 = Gray_Total3/(box.bottom-box.top);
					Gray_Total3 = 0;

					if((Gray_Avg1-Gray_Avg3) > nEdgeVal)
					{
						// 					if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
						// 					pImgScrnView2->CrossDraw(i+2,box.bottom-(box.Height()/2), 3, F_LIGHTGREEN);

						nEdge = i+1;	
						break;
					}
				}
			}
		}
		break;
	case 3:
		{
			for(int i = box.top; i <= box.bottom-2; i++)
			{
				for( int j = box.left; j <= box.right; j++)	
				{
					if(pFrame1->bABoard)
						Gray_Value = pFrame1->Board.InspImg2[j +i*IMAGE_X_SIZE2];
					else
						Gray_Value = pFrame1->MBoard.InspImg3[j +i*IMAGE_X_SIZE2];

					if( Gray_Value >= nThres )
						Gray_Total1 += 255;
				}

				Gray_Avg1 = Gray_Total1/(box.right-box.left);
				Gray_Total1 = 0;

				for( int k = box.left; k <= box.right; k++)	
				{
					if(pFrame1->bABoard)
						Gray_Value = pFrame1->Board.InspImg2[k +(i+2+Range)*IMAGE_X_SIZE2];
					else
						Gray_Value = pFrame1->MBoard.InspImg3[k +(i+2+Range)*IMAGE_X_SIZE2];

					if( Gray_Value >= nThres )
						Gray_Total2 += 255;
				}

				Gray_Avg2 = Gray_Total2/(box.right-box.left);
				Gray_Total2 = 0;

				if( (Gray_Avg1-Gray_Avg2) < 10-nEdgeVal)
					continue;

				if((Gray_Avg1-Gray_Avg2) > nEdgeVal)
				{
					for( int k = box.left; k <= box.right; k++)	
					{
						if(pFrame1->bABoard)
							Gray_Value = pFrame1->Board.InspImg2[k +(i+3+Range)*IMAGE_X_SIZE2];
						else
							Gray_Value = pFrame1->MBoard.InspImg3[k +(i+3+Range)*IMAGE_X_SIZE2];

						if( Gray_Value >= nThres )
							Gray_Total3 += 255;
					}

					Gray_Avg3 = Gray_Total3/(box.right-box.left);
					Gray_Total3 = 0;

					if((Gray_Avg1-Gray_Avg3) > nEdgeVal)
					{
						// 					if(pFrame1->AutoTeachDlg.m_bPreEdge == TRUE)
						// 					pImgScrnView2->CrossDraw(box.right-(box.Width()/2),i+2, 3, F_LIGHTGREEN);

						nEdge = i+1;	
						break;
					}
				}
			}
			break;
		}
	}


	return nEdge;
}

void CInsp2::InRejTempReset()
{
	m_nReject = 0;
}

BOOL CInsp2::SetPreOcrAutoTeach2(CRect rcRect)
{
	CRect rcTemp;
	rcTemp = rcRect;
	int nX = 0;
	int nY = 0;
	int nDx = 0;
	int nDy = 0;
	
	if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
	pImgScrnView2->BorderRect(rcRect.left, rcRect.top,rcRect.right, rcRect.bottom, F_MAGENTA);
	
	EImageBW8& Src = pFrame1->EFind.m_Image[1];
	
	EImageBW8 eImg;
	EROIBW8 eRoi;	
	
	eRoi.Attach(&Src);
	eRoi.SetPlacement(rcRect.left,rcRect.top,rcRect.Width(),rcRect.Height());
	
	CString strTemp;
	int nOffset = 25;
	pFrame1->EFind.FindModelArray(1, 1, rcRect.left,rcRect.top,rcRect.Width(),rcRect.Height(), nOffset, nOffset, IMAGE_X_SIZE2, IMAGE_Y_SIZE2); 
	strTemp.Format("Model %d%%", int(pFrame1->EFind.ResultScore[1][1]) );

	if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
	pImgScrnView2->TextOut( rcRect.left, rcRect.bottom+10, strTemp, F_LIGHTGREEN, F_LIGHTGREEN, 6);

	rcTemp.left = pFrame1->EFind.ResultX[1][1] - (rcRect.Width() / 2);
	rcTemp.top = pFrame1->EFind.ResultY[1][1] - (rcRect.Height() / 2);
	rcTemp.right = rcTemp.left + rcRect.Width();
	rcTemp.bottom = rcTemp.top + rcRect.Height();

	if( pFrame1->EFind.ResultScore[1][1] < 60 )
	{
		if(pFrame1->EFind.ResultScore[1][1] >= 40)
		{
			if( (AutoTeachRect.left <= 0) && (AutoTeachRect.left >= IMAGE_X_SIZE2) && (AutoTeachRect.right <= 0) && (AutoTeachRect.right >= IMAGE_X_SIZE2)
				&& (AutoTeachRect.top <= 0) && (AutoTeachRect.top >= IMAGE_Y_SIZE2) && (AutoTeachRect.bottom <= 0) && (AutoTeachRect.bottom >= IMAGE_Y_SIZE2) )
			{
				strTemp.Format("[CInsp2 :: SetPreOcrAutoTeach2] Pre-AutoTeach Matching Score %1.f > 40. but, AutoTeachRect Size Error",pFrame1->EFind.ResultScore[1][1]);
				pFrame1->WriteLog(strTemp);
				return FALSE;
			}
			rcTemp = AutoTeachRect;
		}
		else
		{
			strTemp.Format("[CInsp2 :: SetPreOcrAutoTeach2] Pre-AutoTeach Matching Score Fail, %1.f < 40",pFrame1->EFind.ResultScore[1][1]);
			pFrame1->WriteLog(strTemp);
			return FALSE;
		}
	}

	if(rcTemp.left < 0 || rcTemp.left > IMAGE_X_SIZE2 || rcTemp.right <0 || rcTemp.right > IMAGE_X_SIZE2)
		return FALSE;
	if(rcTemp.top < 0 || rcTemp.top > IMAGE_Y_SIZE2 || rcTemp.bottom <0 || rcTemp.bottom > IMAGE_X_SIZE2)
		return FALSE;
	
	if( theApp.MarkPkg.RotateImage == 90 || theApp.MarkPkg.RotateImage == 270 )
		rcTemp.InflateRect(0,theApp.MarkPkg.nMaxOCRCharHeight);
	else
		rcTemp.InflateRect(theApp.MarkPkg.nMaxOCRCharWidth,0);
	
	CRect rcOutter;
	BOOL bRet = SetPreOcrAutoTeach(rcTemp,rcOutter);

	if( bRet == FALSE )
		return FALSE;

	//pFrame1->EFind.MakeModelArray(1,1,rcTemp.left,rcTemp.top,rcTemp.Width(),rcTemp.Height(),IMAGE_X_SIZE2,IMAGE_Y_SIZE2);
	pFrame1->EFind.MakeModelArray(1,1,rcOutter.left,rcOutter.top,rcOutter.Width(),rcOutter.Height(),IMAGE_X_SIZE2,IMAGE_Y_SIZE2);
	
	InspOcr(true, rcOutter.left,rcOutter.top,rcOutter.Width(),rcOutter.Height());
	pFrame1->Board.Insp2.SetOcrRefImage(rcOutter); 
	
	ErrMessage("Pre : OCR auto teach - ok",1);
	pFrame1->AutoTeachDlg.SetCheckPreAuto(false);

	return TRUE;
}

BOOL CInsp2::InletAutoTeach( int sx, int sy, int dx, int dy)
{
	/*int sx = 0,sy = 0, dx = 0, dy = 0;*/

// 	int SeaChX		 = 0;
// 	int SeaChY		 = 0;
// 	int PitchX		 = theApp.MarkPkg.InPkgPitchX;
// 	int PitchY		 = theApp.MarkPkg.InPkgPitchY;

	int nInc = 0;
	BOOL bResult = FALSE, bBreak = FALSE;

	int nNum = 0;
	CString strMsg;
// 	for(int col = 0; col < theApp.MarkPkg.PkgCol; col++)
// 	{
// 		for(int row = 0; row < theApp.MarkPkg.PkgRow; row++)
// 		{	
// 			if(theApp.MarkPkg.bChkPreEdge == FALSE || m_TestMode == TRUE)
// 			{
// 				sx =  theApp.MarkPkg.OcrAreaTrack.left	   + (PitchX*row) - SeaChX;
// 				sy =  theApp.MarkPkg.OcrAreaTrack.top	   + (PitchY*col) - SeaChY;
// 				dx =  theApp.MarkPkg.OcrAreaTrack.Width()  + (SeaChX*2);
// 				dy =  theApp.MarkPkg.OcrAreaTrack.Height() + (SeaChY*2);
// 			}
// 			else
// 			{
// 				sx =  theApp.MarkPkg.OcrAreaTrack.left	   + (PitchX*row) - SeaChX + ch_left;
// 				sy =  theApp.MarkPkg.OcrAreaTrack.top	   + (PitchY*col) - SeaChY + ch_right;
// 				dx =  theApp.MarkPkg.OcrAreaTrack.Width()  + (SeaChX*2);
// 				dy =  theApp.MarkPkg.OcrAreaTrack.Height() + (SeaChY*2);
// 			}
			
			CRect rcOcr;
			rcOcr.left = sx;
			rcOcr.top = sy;
			rcOcr.right = sx + dx;
			rcOcr.bottom = sy + dy;
			
			//bResult = SetPreOcrAutoTeach(rcOcr);
			bResult = SetPreOcrAutoTeach2(rcOcr);

			if( bResult == FALSE )
			{
				//ErrMessage("Pre : OCR auto teach - fail",1);
				//pFrame1->AutoTeachDlg.SetCheckPreAuto(false);
				//continue;
				return FALSE;
				
			}

			if( bResult == TRUE )
			{
				CString strTemp;
				strTemp.Format("[PGM] OCR Auto Teach %d , %d",sx,sy);
				pFrame1->AutoTeachDlg.SetCheckPreAuto(false);

// 				bBreak = TRUE;
// 				break;
			}

//			nNum++;
//		}

// 		if( bBreak == TRUE )
// 			break;
//	}

	CString m_szSendStr;


	m_szSendStr.Format("!ATH%%003%%MOK");
	pImgScrnView1->m_pNetWallTalk->SendData((BYTE*)(LPCTSTR)m_szSendStr, strlen((LPCTSTR)m_szSendStr));
//	pFrame1->pio.SignalOutput(_OPRE_VIS_READY_CLEAR);
//	Sleeping(300);
//	pFrame1->pio.SignalOutput(_OPRE_VIS_READY);					


	return TRUE;
}

BOOL CInsp2::LoadFont()
{
	if(pFrame1->nFontType == 2)
	{
		m_Ocr.LoadFont("C:\\HitvWork\\OCRFONT\\Hynix_Apple.ocr");
		if( EFailure() )
			AfxMessageBox("Pre OCR Font(apple) Load Fail!!");
	}
	else if(pFrame1->nFontType == 1)
	{
		m_Ocr.LoadFont("C:\\HitvWork\\OCRFONT\\Hynix_new.ocr");
		if( EFailure() )
			AfxMessageBox("Pre OCR Font(new) Load Fail!!");
	}
	else
	{
		m_Ocr.LoadFont("C:\\HitvWork\\OCRFONT\\Hynix.ocr");
		if( EFailure() )
			AfxMessageBox("Pre OCR Font(old) Load Fail!!");
	}
	return TRUE;
}