// EasyFind.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "Proc.h"
#pragma pack(push, 8)
#include "EasyFind.h"
#pragma pack(pop, 8)
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEasyFind
#define USE_MATCH 

CEasyFind::CEasyFind()
{
	ESetTraceMode(E_TRACE_SILENT);

	m_Find = NULL;

}

CEasyFind::~CEasyFind()
{
	//for ( int i=0 ; i < 1; i++)
	//{
	//	for (int j=0 ; j<2; j++)
	//	{
	//		delete []m_Find[i][j];
	//	}
	//}
/*
	for( int i = 0; i< 2; i++)
	{
		delete[] m_Find[i];
	}

	delete [] m_Find;*/
	//for( int i=0 ; i<2 ; i++ )
	//{
	//	for( int x = 0 ; x<2 ; x++ )
	//	{
	//		delete &m_Find[i][x];
	//	}
	//}
/*	delete[] m_Find;

	for( i = 0 ; i<2; i++ )
		delete[] m_Find[i];

	m_Find = NULL;
*/ 
//	free(m_Find);

}


BEGIN_MESSAGE_MAP(CEasyFind, CProc)
	//{{AFX_MSG_MAP(CEasyFind)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


void CEasyFind::ImageTransfer(int Cam,int ImgSizeX,int ImgSizeY, BYTE *Img)
{
	m_Image[Cam].SetImagePtr(ImgSizeX, ImgSizeY, Img, 0);
//	m_Image[Cam].Save("c:\\Imgtransfer.bmp",E_FILE_FORMAT_AUTO);	//dihans_지울것
}


void CEasyFind:: MakeModelArray(int CamNo,int ModelNo,short x,short y,short dx,short dy, int ImgXsize, int ImgYsize)
{
	/*
	if((x < 0) || (x > ImgXsize)) x =1;
	if((y < 0) || (y > ImgYsize)) y =1;
	*/

	if( (x < 0) || (x + dx > ImgXsize - 1 ) || (y < 0) || (y + dy > ImgYsize - 1) || 
		(x + dx < 0) || (y + dy < 0) || CamNo < 0 || CamNo >= 2 || ModelNo < 0 || ModelNo >= 20 )
	{
		CString strMsg;
		strMsg.Format("[Error] MakeModelArray ROI : (Cam%d)(Model%d)%d,%d,%d,%d", CamNo,ModelNo,x,y,x+dx,y+dy);
		pFrame1->WriteLog(strMsg);
		return;
	}


	ESetTraceMode(E_TRACE_SILENT);
	
	EImageBW8& Src =m_Image[CamNo];
	EROIBW8 ROI(&Src, x, y, dx, dy);

#ifdef USE_MATCH
	//if(CamNo==0 && (ModelNo ==0 || ModelNo ==1))
	//    m_Match[CamNo][ModelNo].SetDontCareThreshold(60);
// 	m_Match[CamNo][ModelNo].SetFilteringMode(MCH_UNIFORM);
// 	m_Match[CamNo][ModelNo].SetMinReducedArea(64);

	if( CamNo == 1 )
		m_Match[CamNo][ModelNo].SetMinReducedArea(64);

	EMatch &Match = m_Match[CamNo][ModelNo];

//	Match.SetFilteringMode(MCH_LOWPASS);

	//dihans_131116 , Match MakeModelArray , 수정
	Match.LearnPattern(&ROI);

	if( CamNo == 0 && ModelNo == 0 )
	{	
		/*
		CString strMsg;
		strMsg.Format("[PGM] Model Area : %d, %d, %d, %d",x,y,dx,dy);
		OutputDebugString(strMsg);
		Src.Save("c:\\hitvwork\\last-src.bmp",E_FILE_FORMAT_AUTO);
		strMsg.Format("c:\\hitvwork\\last-roi.bmp",E_FILE_FORMAT_AUTO);
		ROI.Save(strMsg,E_FILE_FORMAT_AUTO);
		Match.Save("c:\\hitvwork\\last.mch");
		*/
	}


	//m_Match[CamNo][ModelNo].LearnPattern(&ROI);

#else
	if( CamNo >= 2 || CamNo < 0 || ModelNo >= 2 || ModelNo < 0 )
		ASSERT(FALSE);
	EFind Find = m_Find[CamNo][ModelNo];
	
	Find.Learn(&ROI);
	
	if (EFailure()) 
	{
		//AfxMessageBox(" EasyFind Learn error");
		return;
	}

#endif

}
void CEasyFind:: eMakeModelArray(int CamNo,int ModelNo,short x,short y,short dx,short dy, int ImgXsize, int ImgYsize)
{
	if((x < 0) || (x > ImgXsize)) x =1;
	if((y < 0) || (y > ImgYsize)) y =1;

	ESetTraceMode(E_TRACE_SILENT);
	
	EImageBW8& Src =m_Image[CamNo];
	EROIBW8 ROI(&Src, x, y, dx, dy);

	if( CamNo >= 2 || CamNo < 0 || ModelNo >= 2 || ModelNo < 0 )
		ASSERT(FALSE);
//	EFind Find = m_Find[CamNo][ModelNo];
	EFind &Find = (*m_Find)[CamNo][ModelNo];
	//EFind Find = m_Find[CamNo][ModelNo];
	Find.SetMaxFeaturePoints(256);

	Find.Learn(&ROI);
	
	if( EFailure() ) 
		return;
}


// DK
bool CEasyFind::CheckBlank(int CamNo, box b)
{
	bool bResult = true;

	m_Cs.Lock();

	ESetTraceMode(E_TRACE_SILENT);	
	EImageBW8& Src = m_Image[CamNo];

	int nMargin = 25;
	CRect rcUnit, rcLayOut;
	rcUnit.left = b.x1;
	rcUnit.top = b.y1;
	rcUnit.right = b.x2;
	rcUnit.bottom = b.y2;
	rcUnit.NormalizeRect();
	rcLayOut = rcUnit;
	rcUnit.DeflateRect(nMargin, nMargin, nMargin, nMargin);

	pImgScrnView1->BorderRect(rcUnit, C_MARKGOOD_COLOR);

	EROIBW8 eROI(&Src, rcUnit.left, rcUnit.top, rcUnit.Width(), rcUnit.Height());

	int nThLow = 30;
	int nThHigh = 200;

	int nCntBelow = 0;
	int nCntBetween = 0;
	int nCntAbove = 0;

	int nCntW[4];
	char buf[100];

	bool bSideResult = true;

	CRect rcSide[4];
	rcSide[0] = rcLayOut;
	rcSide[0].bottom = rcSide[0].top;
	rcSide[0].top = rcSide[0].bottom - nMargin;
	rcSide[0].DeflateRect( rcSide[0].Width()/4, 0, rcSide[0].Width()/4, 0 );

	eROI.SetPlacement(rcSide[0].left, rcSide[0].top, rcSide[0].Width(), rcSide[0].Height());
	ImgPixelCount(&eROI, nThLow, nThHigh, nCntBelow, nCntBetween, nCntW[0]);
	pImgScrnView1->BorderRect(rcSide[0], C_MARKGOOD_COLOR);
	sprintf_s(buf,"T:%d",nCntW[0]);
	pImgScrnView1->TextOut( (short)(rcSide[0].left+int(rcUnit.Width()/2)), (short)(rcSide[0].top) , buf, F_WHITE, F_WHITE, 15);

	rcSide[1] = rcLayOut;
	rcSide[1].left = rcSide[1].right;
	rcSide[1].right = rcSide[1].left + nMargin;
	rcSide[1].DeflateRect( 0, rcSide[1].Height()/4, 0, rcSide[1].Height()/4 );

	eROI.SetPlacement(rcSide[1].left, rcSide[1].top, rcSide[1].Width(), rcSide[1].Height());
	ImgPixelCount(&eROI, nThLow, nThHigh, nCntBelow, nCntBetween, nCntW[1]);
	pImgScrnView1->BorderRect(rcSide[1], C_MARKGOOD_COLOR);
	sprintf_s(buf,"R:%d",nCntW[1]);
	pImgScrnView1->TextOut( (short)(rcSide[1].left+5), (short)(rcSide[1].top+rcSide[1].Height()/2) , buf, F_WHITE, F_WHITE, 15);

	rcSide[2] = rcLayOut;
	rcSide[2].top = rcSide[2].bottom;
	rcSide[2].bottom = rcSide[2].top + nMargin;
	rcSide[2].DeflateRect( rcSide[2].Width()/4, 0, rcSide[2].Width()/4, 0 );

	eROI.SetPlacement(rcSide[2].left, rcSide[2].top, rcSide[2].Width(), rcSide[2].Height());
	ImgPixelCount(&eROI, nThLow, nThHigh, nCntBelow, nCntBetween, nCntW[2]);
	pImgScrnView1->BorderRect(rcSide[2], C_MARKGOOD_COLOR);
	sprintf_s(buf,"B:%d",nCntW[2]);
	pImgScrnView1->TextOut( (short)(rcSide[2].left+int(rcUnit.Width()/2)), (short)(rcSide[2].top) , buf, F_WHITE, F_WHITE, 15);

	rcSide[3] = rcLayOut;
	rcSide[3].right = rcSide[3].left;
	rcSide[3].left = rcSide[3].right - nMargin;
	rcSide[3].DeflateRect( 0, rcSide[3].Height()/4, 0, rcSide[3].Height()/4 );

	eROI.SetPlacement(rcSide[3].left, rcSide[3].top, rcSide[3].Width(), rcSide[3].Height());
	ImgPixelCount(&eROI, nThLow, nThHigh, nCntBelow, nCntBetween, nCntW[3]);
	pImgScrnView1->BorderRect(rcSide[3], C_MARKGOOD_COLOR);
	sprintf_s(buf,"L:%d",nCntW[3]);
	pImgScrnView1->TextOut( (short)(rcSide[3].left), (short)(rcSide[3].top+rcSide[1].Height()/2) , buf, F_WHITE, F_WHITE, 15);

	////
	nThHigh = 170;
	eROI.SetPlacement(rcUnit.left, rcUnit.top, rcUnit.Width(), rcUnit.Height());
	ImgPixelCount(&eROI, nThLow, nThHigh, nCntBelow, nCntBetween, nCntAbove);	// this not use, has many overkill

	int nSumSideWhite = nCntW[1] + nCntW[2] + nCntW[3] + nCntW[0];

	if( /*nCntBelow > 3000 ||*/ (nCntW[0] > 100 || nCntW[1] > 100 || nCntW[2] > 100 || nCntW[3] > 100)  &&  nSumSideWhite > 250)
		bResult = false;

	
	sprintf_s(buf,"Black in Unit Area : %d",nCntBelow);
	if(bResult)
		pImgScrnView1->TextOut( (short)(rcUnit.left+5), (short)(rcUnit.top-100) , buf, F_LIGHTGREEN, F_LIGHTGREEN, 15);
	else
		pImgScrnView1->TextOut( (short)(rcUnit.left+5), (short)(rcUnit.top-100) , buf, F_LIGHTRED, F_LIGHTRED, 15);

	m_Cs.Unlock();

	return bResult;
}


void CEasyFind::FindModelArray(int CamNo,int ModelNo,short x1,short y1,short dx,short dy,int AliMaginX,int AliMaginY, int ImgXsize, int ImgYsize,float Angle)
{
	m_Cs.Lock();	//dihans_140402 , 인렛 - 아웃렛 같이 들어 올 수 있어서 

   	char buf[100];
	double x =0.0, y =0.0, Score =0.0;     
	int sx =0, sy =0, ddx =0, ddy =0;
	
	ResultX[CamNo][ModelNo]     =0.0;	
	ResultY[CamNo][ModelNo]     =0.0;
	ResultScore[CamNo][ModelNo] =0.0;
	
	sx	= x1 - AliMaginX;
	sy	= y1 - AliMaginY;
	ddx = dx + (AliMaginX*2);
	ddy = dy + (AliMaginY*2);

	//dihans_150801 , 영역 체크 추가
	if( FALSE == IsValidArea(CamNo,sx,sy,sx+ddx,sy+ddy) )
	{
		///////:: Mornitoring :: 250527 kms
		CString strMsg;
		strMsg.Format(_T("[ CEasyFind::IsValidArea ] IsValidArea Size Over [nCamNo[%d] = %d,%d,%d,%d]"), CamNo, sx, sy, sx+ddx, sy+ddy);
		pFrame1->WriteLog(strMsg);
		m_Cs.Unlock();
		return;
	}

	if( ModelNo >= 21 )
	{
		m_Cs.Unlock();
		return;
	}
	
	if( sx < 1 )    sx = 1;
    if( sy < 1 )    sy = 1;
	if( (sx+ddx) > ImgXsize )    ddx = ImgXsize-sx-1;
	if( (sy+ddy) > ImgYsize )    ddy = ImgYsize-sy-1;
	
	ESetTraceMode(E_TRACE_SILENT);	
	EImageBW8& Src = m_Image[CamNo];

	if( ddx <= 0 ) ddx = 100; 
	if( ddy <= 0 ) ddy = 100;

	box		boxDraw;
	boxDraw.x1 = sx;
	boxDraw.x2 = sx + ddx;
	boxDraw.y1 = sy;
	boxDraw.y2 = sy + ddy;
//	pImgScrnView1->BorderRect(boxDraw, F_ORANGE);

	EROIBW8 ROI(&Src, sx, sy, ddx, ddy);
//	Src.Save("d:\\org.bmp",E_FILE_FORMAT_AUTO);
//	ROI.Save("d:\\roi.bmp",E_FILE_FORMAT_AUTO);
	if( CamNo == MARK )
	{
		//if( (pFrame1->AutoTeachDlg.m_bFinEdge == FALSE) && (pFrame1->AutoTeachDlg.m_bFinCrack == FALSE) )
		//	pImgScrnView1->BorderRect(sx, sy, sx+ddx, sy+ddy, F_YELLOW);
	}
	else if(CamNo == INLET) 
	{		
		//if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
		//	//pImgScrnView2->BorderRect(sx, sy, sx+ddx, sy+ddy, F_LIGHTGREEN); // 251014 :: kms
	}
	
	
#ifdef USE_MATCH

	m_Match[CamNo][ModelNo].SetContrastMode(MCH_CONTRAST_NORMAL);//(MCH_CONTRAST_ANY);			// MCH_CONTRAST_NORMAL
	m_Match[CamNo][ModelNo].SetCorrelationMode(E_MATCH_NORMALIZED);//E_MATCH_NORMALIZED); 	
	m_Match[CamNo][ModelNo].SetInterpolate(TRUE);						// Subpixel Matching
	m_Match[CamNo][ModelNo].SetMinScore(0.2f);							// 허용되는 Matching Score
	m_Match[CamNo][ModelNo].SetMinAngle(-Angle);						// 허용 각도 
	m_Match[CamNo][ModelNo].SetMaxAngle(Angle);							// 허용 각도

	int nInitNum = 3;
	if(ModelNo == 2)   // angle  구하는 match 
	{
		m_Match[CamNo][ModelNo].SetMaxInitialPositions(0);					// Matching Ratio를 향상 시킨다.(검사 시간은 증가)
		m_Match[CamNo][ModelNo].SetMinScale((FLOAT32)(90.00f / 100));    // size 적용 
		m_Match[CamNo][ModelNo].SetMaxScale((FLOAT32)(110.00f / 100));
	}
	else
	{
		m_Match[CamNo][ModelNo].SetMaxInitialPositions(0);					// Matching Ratio를 향상 시킨다.(검사 시간은 증가)
	}

	m_Match[CamNo][ModelNo].SetMaxPositions(nInitNum);
	m_Match[CamNo][ModelNo].Match(&ROI);
   
	double dlScore = 0.f;
	double dlPosX = 0.f;
	double dlPosY = 0.f;
	double dlAngle = 0.f;
	int nPosition = 0;
	double dlTempScore = 0.f;
	EMatchPosition* ePosition;

	int nNum = m_Match[CamNo][ModelNo].GetNumPositions();
	//for(int i = 0; i < nInitNum; i++)
	for(int i = 0; i < nNum; i++)
	{
		ePosition = m_Match[CamNo][ModelNo].GetPosition(i);
		dlTempScore = (double)(ePosition->m_f32Score * 100.0f);	
		if(dlScore <= dlTempScore)
		{
			dlScore = dlTempScore;
			dlPosX = ePosition->m_f32CenterX + sx;
			dlPosY = ePosition->m_f32CenterY + sy;
			dlAngle = ePosition->m_f32Angle;
		}
	}

//	if( dlScore > 4. )
//	{
//		ROI.Save(_T("D:\\ROI.bmp"));
//
//		
//		EGenericROI* eRoi;
//		EImageBW8 eImg;
//		eRoi = m_Match[CamNo][ModelNo].CreatePatternCopy();
//
//		int nWidth = eRoi->GetWidth();
//		int nHeight = eRoi->GetHeight();
//		eImg.SetSize(nWidth,nHeight);
//		eImg.SetImagePtr(eRoi->GetImagePtr(0,0));
//		eImg.Save("D:\\match.bmp",E_FILE_FORMAT_AUTO);
//	}

	ResultScore[CamNo][ModelNo] = dlScore;//(double)(m_MatchPos[CamNo][ModelNo]->m_f32Score * 100.0f);	
	ResultX[CamNo][ModelNo]		= dlPosX;//(double)(m_MatchPos[CamNo][ModelNo]->m_f32CenterX + sx);
	ResultY[CamNo][ModelNo]		= dlPosY;//(double)(m_MatchPos[CamNo][ModelNo]->m_f32CenterY + sy);
	ResultAngle[CamNo][ModelNo] = dlAngle;//(double)m_MatchPos[CamNo][ModelNo]->m_f32Angle; 

    
	if( CamNo == MARK )
	{
		pImgScrnView1->CrossDraw( (short)((short)dlPosX+0.5), (short)((short)dlPosY+0.5), 10, F_LIGHTGREEN);	
	}
	else if(CamNo == INLET) 
	{		
		pImgScrnView2->CrossDraw( (short)((short)dlPosX+0.5), (short)((short)dlPosY+0.5), 10, F_LIGHTGREEN);	
	}	
#else
//	EFind &Find = *m_Find[CamNo][ModelNo];
	if( CamNo >= 2 || CamNo < 0 || ModelNo >= 2 || ModelNo < 0 )
		ASSERT(FALSE);
	EFind &Find = m_Find[CamNo][ModelNo];

	if( !Find.GetLearnt() )
	{
		m_Cs.Unlock();
		return;
	}

	Find.SetContrastMode(FND_CONTRAST_ANY);
	Find.SetAngleTolerance(4.f);
	Find.SetScaleTolerance(0.06f);
	Find.SetInterpolate(true);
	Find.SetMinScore(0.6f);

	Find.Find(&ROI);

	ResultScore[CamNo][ModelNo] = Find.GetScore() *100.0;
	if(ResultScore[CamNo][ModelNo] == -100.0)    
		ResultScore[CamNo][ModelNo] = 0.0;	
	ResultX[CamNo][ModelNo] = Find.GetCenterX();
	ResultY[CamNo][ModelNo] = Find.GetCenterY();
	
#endif

	if( CamNo == MARK )
	{
		if( (pFrame1->AutoTeachDlg.m_bFinEdge == FALSE) && (pFrame1->AutoTeachDlg.m_bFinCrack == FALSE) )
			pImgScrnView1->CrossDraw( (short)((short)ResultX[CamNo][ModelNo] +0.5), (short)((short)ResultY[CamNo][ModelNo] +0.5), 10, F_LIGHTGREEN);		
//		pImgScrnView1->BorderRect(
//									(ResultX[CamNo][ModelNo] - ddx/2) + 0.5,
//									(ResultY[CamNo][ModelNo] - ddy/2) + 0.5,
//									(ResultX[CamNo][ModelNo] + ddx/2) + 0.5,
//									(ResultY[CamNo][ModelNo] + ddy/2) + 0.5, 
//									F_LIGHTGREEN
//								  );			
		sprintf_s(buf,"%.2f",ResultScore[CamNo][ModelNo]);
									
		//Juns////////////////////////////////////////////////////////////////////
		//	매칭을 마킹 영역을 찾아서 박스를 그리는 영역 - 한두픽셀 정도는
		//	차이가 나는 것 같다. 거리 영역를 제대로 못 찾는듯 하다.
		//////////////////////////////////////////////////////////////////////////
		theApp.MarkPkg.MatchBox.left	= (LONG)ResultX[ CamNo ][ ModelNo ] - dx / 2 + 2;
		theApp.MarkPkg.MatchBox.top		= (LONG)ResultY[ CamNo ][ ModelNo ] - dy / 2 + 2;
		theApp.MarkPkg.MatchBox.right	= (LONG)ResultX[ CamNo ][ ModelNo ] + dx / 2 + 2;
		theApp.MarkPkg.MatchBox.bottom	= (LONG)ResultY[ CamNo ][ ModelNo ] + dy / 2 + 2; 
		// 여기서 마킹 인스펙션 박스를 잡음.

		/*
		pImgScrnView1->TextOut(
									(short)ResultX[CamNo][ModelNo], (short)ResultY[CamNo][ModelNo], 
									buf, F_LIGHTGREEN, F_LIGHTGREEN, 20
							  );
		*/
		//dihans-061204
//		if(pFrame1->nOperationLevel == 3)
//		if(pFrame1->MarkProc.bFindConfirm) pImgScrnView1->TextOut((short)sx, sy , buf, F_LIGHTGREEN, F_LIGHTGREEN, 15);

	}//IntersectRect
	else if( CamNo == INLET )
	{
		if( theApp.MarkPkg.ChkPin1Insp )
		{
			pImgScrnView2->BorderRect( (short)((ResultX[CamNo][ModelNo] - dx/2) + 0.5), (short)((ResultY[CamNo][ModelNo] - dy/2) + 0.5),
									   (short)((ResultX[CamNo][ModelNo] + dx/2) + 0.5), (short)((ResultY[CamNo][ModelNo] + dy/2) + 0.5), 
										F_LIGHTGREEN);	

			pImgScrnView2->CrossDraw((short)(ResultX[CamNo][ModelNo] +0.5), (short)(ResultY[CamNo][ModelNo] +0.5), 10, F_LIGHTGREEN);
			sprintf_s(buf, "%.f",ResultScore[CamNo][ModelNo]);

			if( ResultScore[CamNo][ModelNo] < theApp.MarkPkg.Pin1AcceptRaio )
				pImgScrnView2->TextOut(	(short)(ResultX[CamNo][ModelNo]-30), (short)(ResultY[CamNo][ModelNo]-35), 
									buf, F_LIGHTRED, F_LIGHTRED, 15);
			else
				pImgScrnView2->TextOut(	(short)(ResultX[CamNo][ModelNo]-30), (short)(ResultY[CamNo][ModelNo]-35), 
									buf, F_LIGHTGREEN, F_LIGHTGREEN, 15);
		}
	}


	m_Cs.Unlock();
}


void CEasyFind::eFindModelArray(int CamNo,int ModelNo,short x1,short y1,short dx,short dy,int AliMaginX,int AliMaginY, int ImgXsize, int ImgYsize,float Angle)
{
   	char buf[100];
	double x =0.0, y =0.0, Score =0.0;     
	int sx =0, sy =0, ddx =0, ddy =0;
	
	ResultX[CamNo][ModelNo]     =0.0;	
	ResultY[CamNo][ModelNo]     =0.0;
	ResultScore[CamNo][ModelNo] =0.0;
	
	sx =x1 -AliMaginX;
	sy =y1 -AliMaginY;
	ddx =dx +(AliMaginX *2);
	ddy =dy +(AliMaginY *2);
	
	if(sx < 1)    sx =1;    if(sy < 1)    sy =1;
	if((sx +ddx) > ImgXsize)    ddx =ImgXsize -sx -1;
	if((sy +ddy) > ImgYsize)    ddy =ImgYsize -sy -1;
	
	ESetTraceMode(E_TRACE_SILENT);
	
	EImageBW8& Src =m_Image[CamNo];
	if(ddx<=0) ddx=100; 
	if(ddy<=0) ddy=100;
	EImageBW8 ETempImg; 

	EROIBW8 ROI(&Src, sx, sy, ddx, ddy);
	

	pImgScrnView2->BorderRect(sx, sy, sx +ddx, sy +ddy, F_LIGHTGREEN);

	if( CamNo >= 2 || CamNo < 0 || ModelNo >= 2 || ModelNo < 0 )
		ASSERT(FALSE);
	EFind &Find =(*m_Find)[CamNo][ModelNo];
	//EFind Find =m_Find[CamNo][ModelNo];
	if (!Find.GetLearnt())
	{
	
		return;
	}
	Find.SetContrastMode(FND_CONTRAST_ANY);
	Find.SetAngleTolerance(2.f);
	Find.SetScaleTolerance(0.2f);
	Find.SetInterpolate(true);
	Find.SetMinScore(0.4f);
	Find.Find(&ROI);
	eResultScore[CamNo][ModelNo] =Find.GetScore() *100.0;
	if(eResultScore[CamNo][ModelNo] == -100.0)    
		eResultScore[CamNo][ModelNo] =0.0;
	
	eResultX[CamNo][ModelNo] =Find.GetCenterX();
	eResultY[CamNo][ModelNo] =Find.GetCenterY();
	 
	pImgScrnView2->CrossDraw((short)(eResultX[CamNo][ModelNo] +0.5), (short)(eResultY[CamNo][ModelNo] +0.5), 10, F_LIGHTGREEN);
	pImgScrnView2->BorderRect( (short)((eResultX[CamNo][ModelNo] -dx/2) +0.5),
		(short)((eResultY[CamNo][ModelNo] -dy/2) +0.5),
		(short)((eResultX[CamNo][ModelNo] +dx/2) +0.5),
		(short)((eResultY[CamNo][ModelNo] +dy/2) +0.5), F_LIGHTGREEN);
	
	sprintf_s(buf,"%.2f",eResultScore[CamNo][ModelNo]);
	pImgScrnView2->TextOut((short)eResultX[CamNo][ModelNo], (short)eResultY[CamNo][ModelNo], buf, F_LIGHTGREEN, F_LIGHTGREEN, 20);
}



/////////////////////////////////////////////////////////////////////////////
// CEasyFind message handlers

void CEasyFind::Init()
{
/*	int i=0;
	//RestoreToolDefalutModel();
	m_Find =  new EFind*[2];

	for( i = 0 ; i<2; i++ ){
		m_Find[i] = new EFind[2];
		//memset(m_Find[i], 0, sizeof(EFind)*2);   
	}
*/
	//for( i=0 ; i<1 ; i++ )
	//{
	//	m_Find[i] = new EFind*[2];
	//	for( int j = 0 ; j<2 ; j++ )
	//	{
	//		m_Find[i][j] = new EFind[20]; //check
	//	}
	//}

	//m_Find =  new EFind*[];
	//for(int i = 0 ; i<2; i++ )
	//	m_Find[i] = new EFind[2];

	//for(int i=0 ; i<2 ; i++ )
	//{
	//	for( int x = 0 ; x<2 ; x++ )
	//	{
	//		m_Find[i][x] = new EFind[];//Check
	//	}
	//}

	m_Find =  new EFind**[2];
	for(int i = 0 ; i<2; i++ )
		m_Find[i] = new EFind*[2];

	for(int i=0 ; i<2 ; i++ )
	{
		for( int x = 0 ; x<2 ; x++ )
		{
			m_Find[i][x] = new EFind[];
		}
	}

	for(int i=0; i<2; i++)
	{
		for(int j=0; j<4; j++)
		{
			ResultX[i][j]     =0;
			ResultY[i][j]     =0;
			ResultScore[i][j] =0;
		}
	}
	
	//ESetAngleUnit(E_ANGLE_UNIT_RADIANS);    //Angle 값이 Radians 단위로 넘어오기 때문에(0~2PI) 
	ESetAngleUnit(E_ANGLE_UNIT_DEGREES);      //Angle 값이 Degrees 단위로 넘어오기 때문에(0~360)

	//RestoreToolDefalutModel();
}


void CEasyFind::RestoreModels(char *model)
{
	ESetTraceMode(E_TRACE_SILENT);
    char buf[255];
	CFileFind finder;
	BOOL bResult;
	int k = 0;
	for( k=0; k<2; k++ )
	{
  	   for( int m=0; m<20; m++ )
	   {
		   sprintf_s(buf, "C:\\HitvWork\\Model\\%s%d%d.mch", model,k,m);
		   //Match 파일이 없는 경우 프로그램이 다운되는 현상을 막기위해 사용 
		   bResult =finder.FindFile(buf);
		   
		   if(!bResult)
		   {
			   AfxMessageBox(buf);	   
			   pFrame1->FileManager.m_bNoMatchFile =true;
			   
			   return;
		   }
		 
		   pFrame1->FileManager.m_bNoMatchFile =false;
		   m_Match[k][m].Load(buf);	    
	       
			   
		   if (EFailure())
		   {
			   pFrame1->DebugDlg.Trace(EGetErrorText());
			   return;
		   }	  
	   }
	}
	
	for( int xx = 0 ; xx< 50; xx++ )
	{
		sprintf_s(buf, "C:\\HitvWork\\NBModel\\%s%d.mch", model, xx);
		bResult =finder.FindFile(buf);
		if(!bResult)
		{
			AfxMessageBox("Model File not Found!");
			pFrame1->FileManager.m_bNoMatchFile =true;
			return;
		}
		m_NBMatch[xx].Load(buf);
		if(EFailure())
		{
			pFrame1->DebugDlg.Trace(EGetErrorText());
			return;
		}	
	}

//	for( k=0; k<2; k++)
//	{
//  	   for(int m=0; m<2; m++)
//	   {
//		   sprintf_s(buf, "C:\\HitvWork\\Model\\%s%d%d.fnd", model,k,m);
//		   //Match 파일이 없는 경우 프로그램이 다운되는 현상을 막기위해 사용 
//		   bResult =finder.FindFile(buf);
//		   if(!bResult)
//		   {
//			   AfxMessageBox("Model File not Found!");
//			   AfxMessageBox(buf);
//			   pFrame1->FileManager.m_bNoMatchFile =true;
//			   
//			   return;
//		   }
//		 
//		   pFrame1->FileManager.m_bNoMatchFile =false;
//		   
//		   (*(*(m_Find+k))[m]).Load(buf);	    
////		   (*(*(m_Find+k))[m]).Load(buf);	    
//		   if (EFailure())
//		   {
//			   pFrame1->DebugDlg.Trace(EGetErrorText());
//			//   return;
//		   }	  
//	   }
//	}
}

void CEasyFind::SaveModels(char *model)
{
	char buf[255];

    for(int k=0; k<2; k++)
	{
		for(int m=0; m<20; m++)
		{
			sprintf_s(buf, "C:\\HitvWork\\Model\\%s%d%d.mch", model,k,m);
			m_Match[k][m].Save(buf);
		}
	}
	for(int xx = 0 ; xx< 50 ; xx++ )
	{
		sprintf_s(buf, "C:\\HitvWork\\NBModel\\%s%d.mch", model, xx);
		m_NBMatch[ xx ].Save(buf);
	}
	//for(int k=0; k<2; k++)
	//{
	//	for(int m=0; m<2; m++)
	//	{
	//		sprintf_s(buf, "C:\\HitvWork\\Model\\%s%d%d.fnd", model,k,m);
	//		(*m_Find[k][m]).Save(buf);
	//		//(*m_Find[k][m]).Save(buf);
	//		//(*(*(m_Find+k))[m]).Save(buf);
	//	}
	//}
	
}

void CEasyFind::SaveToolDefalutModel()
{


	//theApp.SaveDefModelPos();
	
}

void CEasyFind::RestoreToolDefalutModel()
{


	
}

void CEasyFind::ReNameFile(const char* oldmodel, const char* newmodel)
{
    char oldbuf[255];
	char newbuf[255];

	int i=0; int m=0;
	//CFileFind file;
	memset(oldbuf,0,255);
	memset(newbuf,0,255);

    for(int k=0; k<2; k++)
	{
  	   for(int m=0; m<20; m++)
	   {
		   
		   sprintf_s(oldbuf, "C:\\HitvWork\\Model\\%s%d%d.mch", oldmodel,k,m);
		   sprintf_s(newbuf, "C:\\HitvWork\\Model\\%s%d%d.mch", newmodel,k,m);
		   m_Match[k][m].Load(oldbuf);
		   m_Match[k][m].Save(newbuf);
	   }
	}
	for( int xx = 0; xx< 50 ; xx++ )
	{
		sprintf_s(oldbuf, "C:\\HitvWork\\NBModel\\%s%d.mch", oldmodel,xx);
		sprintf_s(newbuf, "C:\\HitvWork\\NBModel\\%s%d.mch", newmodel,xx);
		m_NBMatch[ xx ].Load(oldbuf);
		m_NBMatch[ xx ].Save(newbuf);
	}
}

void CEasyFind::NBMakeModelArray( int ModelNo, short x, short y, short dx, short dy, int ImgXsize, int ImgYsize)
{
	if( ModelNo >= 50 )
		return;

	if((x < 0) || (x > ImgXsize)) x =1;
	if((y < 0) || (y > ImgYsize)) y =1;
	EImageBW8& Src =m_Image[0];
	EROIBW8 ROI(&Src, x, y, dx, dy);
	EMatch &Match =m_NBMatch[ ModelNo ];
	Match.SetMinReducedArea(48);
	Match.LearnPattern(&ROI);
}

void CEasyFind::NBFindModelArray( int ModelNo, short x1, short y1, short dx, short dy, int AliMaginX, int AliMaginY, int ImgXsize, int ImgYsize)
{
	//if( ModelNo >= 50 )
	//	return;

	double x =0.0, y =0.0, Score =0.0;     
	int sx =0, sy =0, ddx =0, ddy =0;
	NBResultX[ ModelNo ] =0.0;	
	NBResultY[ ModelNo ] =0.0;
	NBResultScore[ ModelNo ] =0.0;
	sx =x1 -AliMaginX;
	sy =y1 -AliMaginY;
	ddx =dx +(AliMaginX*2);
	ddy =dy +(AliMaginY*2);
	if(sx < 1)    sx =1; 
	if(sy < 1)    sy =1;
	if((sx +ddx) > ImgXsize)    ddx =ImgXsize-1 -sx;
	if((sy +ddy) > ImgYsize)    ddy =ImgYsize-1 -sy;

	if( FALSE == IsValidArea(0,sx,sy,sx+ddx,sy+ddy) )
		return;

	if( ModelNo >= 50 )
	{
		CString strMsg;
		strMsg.Format("NBModel number over(50), %d",ModelNo);
		pFrame1->WriteLog(strMsg);
		return;
	}

	ESetTraceMode(E_TRACE_SILENT);
	EImageBW8& Src =m_Image[ MARK ];
	EROIBW8 ROI(&Src, sx, sy, ddx, ddy);
	
	/*
	//m_NBMatch[ ModelNo ].SetContrastMode(MCH_CONTRAST_ANY);    
	int nMaxPos = 3;	//dihans_140605 , add
	m_NBMatch[ ModelNo ].SetContrastMode(MCH_CONTRAST_NORMAL);		//dihans_140605 , any -> normal    
	m_NBMatch[ ModelNo ].SetCorrelationMode(E_MATCH_NORMALIZED);
	m_NBMatch[ ModelNo ].SetInterpolate(true);
	m_NBMatch[ ModelNo ].SetMinScore((FLOAT32)0.4f); 
	m_NBMatch[ ModelNo ].SetMinAngle((FLOAT32)-4.0f);
	m_NBMatch[ ModelNo ].SetMaxAngle((FLOAT32)4.0f);
	m_NBMatch[ ModelNo ].SetMaxInitialPositions(nMaxPos); 
	m_NBMatch[ ModelNo ].SetMinScale((FLOAT32)(70.00f / 100));    // size 적용 
	m_NBMatch[ ModelNo ].SetMaxScale((FLOAT32)(150.00f / 100));
	m_NBMatch[ ModelNo ].Match(&ROI);
	*/
	int nMaxPos = 3;	//dihans_140605 , add
	m_NBMatch[ ModelNo ].SetContrastMode(MCH_CONTRAST_NORMAL);		//dihans_140605 , any -> normal    
	m_NBMatch[ ModelNo ].SetCorrelationMode(E_MATCH_NORMALIZED);
	m_NBMatch[ ModelNo ].SetInterpolate(true);
	m_NBMatch[ ModelNo ].SetMinScore((FLOAT32)0.4f); 
	m_NBMatch[ ModelNo ].SetMinAngle((FLOAT32)-4.0f);
	m_NBMatch[ ModelNo ].SetMaxAngle((FLOAT32)4.0f);
	m_NBMatch[ ModelNo ].SetMaxInitialPositions(8); 
	//m_NBMatch[ ModelNo ].SetMaxPositions(nMaxPos);
	//m_NBMatch[ ModelNo ].SetFinalReduction(0);

	m_NBMatch[ ModelNo ].SetMinScale((FLOAT32)(70.00f / 100));    // size 적용 
	m_NBMatch[ ModelNo ].SetMaxScale((FLOAT32)(150.00f / 100));
	m_NBMatch[ ModelNo ].Match(&ROI);

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
	double dlScore = 0.f;
	double dlPosX = 0.f;
	double dlPosY = 0.f;
	double dlAngle = 0.f;
	int nPosition = 0;
	double dlTempScore = 0.f;
	EMatchPosition* ePosition;

	int nNum = m_NBMatch[ ModelNo ].GetNumPositions();
	
	for(int i = 0; i < nNum; i++)
	{
		ePosition = m_NBMatch[ ModelNo ].GetPosition(i);
		dlTempScore = (double)(ePosition->m_f32Score * 100.0f);	
		if(dlScore <= dlTempScore)
		{
			dlScore = dlTempScore;
			dlPosX = ePosition->m_f32CenterX + (double)sx;
			dlPosY = ePosition->m_f32CenterY + (double)sy;
		}
	}
	NBResultScore[ ModelNo ]    = dlScore;
	NBResultX[ ModelNo ]		= dlPosX;
	NBResultY[ ModelNo ]		= dlPosY;

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

// 	m_NBMatchPos[ ModelNo ] =m_NBMatch[ ModelNo ].GetPosition(0);
// 	NBResultScore[ ModelNo ] =(double)m_NBMatchPos[ ModelNo ]->m_f32Score *100.0;
// 	NBResultX[ ModelNo ] =(double)m_NBMatchPos[ ModelNo ]->m_f32CenterX +(double)sx;
// 	NBResultY[ ModelNo ] =(double)m_NBMatchPos[ ModelNo ]->m_f32CenterY +(double)sy;

	if( (pFrame1->AutoTeachDlg.m_bFinEdge == FALSE) && (pFrame1->AutoTeachDlg.m_bFinCrack == FALSE) )
	{
		if(pFrame1->MarkProc.bTeaching == TRUE)
		{
			pImgScrnView1->CrossDraw((short)(NBResultX[ ModelNo ] +0.5), (short)(NBResultY[ ModelNo ] +0.5), 15, F_LIGHTGREEN);
			pImgScrnView1->BorderRect((short)((NBResultX[ ModelNo ] -dx /2) +0.5),
			(short)((NBResultY[ ModelNo ] -dy/ 2) +0.5),
			(short)((NBResultX[ ModelNo ] +dx /2) +0.5),
			(short)((NBResultY[ ModelNo ] +dy /2) +0.5), F_LIGHTBLUE);

			pFrame1->MarkProc.bTeaching = FALSE;
		}
	}
}

BOOL CEasyFind::IsValidArea(int nCamNo, short x1, short y1, short x2, short y2)
{
	if(nCamNo == 0 )
	{
		if( x1 <= 0 || y1 <= 0 || x1 > IMAGE_X_SIZE1 - 1 || y1 > IMAGE_Y_SIZE1 - 1|| 
			x2 <= 0 || y2 <= 0 || x2 > IMAGE_X_SIZE1 - 1 || y2 > IMAGE_Y_SIZE1 - 1 )
			return FALSE;
	}
	else if( nCamNo == 1 )
	{
		if( x1 <= 0 || y1 <= 0 || x1 > IMAGE_X_SIZE2 - 1 || y1 > IMAGE_Y_SIZE2 - 1 || 
			x2 <= 0 || y2 <= 0 || x2 > IMAGE_X_SIZE2 - 1 || y2 > IMAGE_Y_SIZE2 - 1 )
			return FALSE;

	}
	else
	{
		return FALSE;
	}
	

	return TRUE;

}