// Ocr.cpp: implementation of the COcr class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "hits.h"
#include "Insp2.h"

#include "Ocr.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif



//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

COcr::COcr()
{
	LoadFont();
}


COcr::~COcr()
{
//	AfxMessageBox("COcr");
}


BOOL COcr::SetStdChar(char *pCharStd, int nCharNum)
{
	memset(m_chStdChar, 0x00, sizeof(m_chStdChar));
											
	if( nCharNum > 0 )
		memcpy(m_chStdChar, pCharStd, nCharNum);
	else
		return FALSE;

	return TRUE;
}


BOOL COcr::SetRectOuter(RECT RectOuter)
{	
	m_RectOuter.left	= RectOuter.left;
	m_RectOuter.right	= RectOuter.right;
	m_RectOuter.top		= RectOuter.top;
	m_RectOuter.bottom	= RectOuter.bottom;

	return TRUE;
}


BOOL COcr::GetCharacter(IMG_INFO* pImgInfo, LPRECT pRect, int nCharNum, char *pBuf, int* pScore, int nBufSize, BOOL* pbMatch)
{
	int i;
	int j;
	BOOL bRetVal = TRUE;
	RECT OCRFindRect;
	RECT blobRect;

	OCRFindRect.left = 0;
	OCRFindRect.top = 0;
	OCRFindRect.right = 0;
	OCRFindRect.bottom = 0;

	if( theApp.MarkPkg.RotateImage == 90 )
	{
		blobRect.left	= pRect[0].left - 2;
		blobRect.right	= pRect[0].right +2;
		blobRect.top	= pRect[0].top - 2;
		blobRect.bottom	= pRect[theApp.MarkPkg.InspOcrNum - 1].bottom + 2;
	}
	else if( theApp.MarkPkg.RotateImage == 180 )
	{
		blobRect.left	= pRect[theApp.MarkPkg.InspOcrNum - 1].left - 2;
		blobRect.right	= pRect[0].right +2;
		blobRect.top	= pRect[0].top - 2;
		blobRect.bottom	= pRect[0].bottom + 2;
	}
	else if ( theApp.MarkPkg.RotateImage == 270 )
	{
		blobRect.left	= pRect[0].left - 2;
		blobRect.right	= pRect[0].right +2;
		blobRect.top	= pRect[theApp.MarkPkg.InspOcrNum - 1].top - 2;
		blobRect.bottom	= pRect[0].bottom + 2;
	}
	else
	{
		blobRect.left	= pRect[0].left - 2;
		blobRect.right	= pRect[theApp.MarkPkg.InspOcrNum - 1].right +2;
		blobRect.top	= pRect[0].top - 2;
		blobRect.bottom	= pRect[0].bottom + 2;
	}

	if( blobRect.left <= 0 || blobRect.top <= 0 || blobRect.right <= 0 || blobRect.bottom <= 0 )
		return FALSE;

	ApplyParam();
	EImageBW8& Src = pFrame1->EFind.m_Image[1];
	EROIBW8 ROI(&Src, blobRect.left, blobRect.top, 
					(blobRect.right-blobRect.left), (blobRect.bottom-blobRect.top));		
	UINT32 un32Threshold = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD);	
	m_eOcr.SetThreshold(un32Threshold);

	int nRectWidth, nRectHeight;
	nRectWidth = blobRect.right-blobRect.left;
	nRectHeight = blobRect.bottom-blobRect.top;

	EImageBW8 RotateImg;
	if( theApp.MarkPkg.RotateImage == 90 )
	{
		RotateImg.SetSize(nRectHeight+10, nRectWidth+10);
		ImgScaleRotate(&ROI, nRectWidth/2.0f, nRectHeight/2.0f, (nRectHeight+10)/2.0f, (nRectWidth+10)/2.0f, 1.000f, 1.000f, 90.000f, &RotateImg, 0);
		//RotateImg.Save(_T("d:\\check.bmp")); //Check OK
	}
	else if( theApp.MarkPkg.RotateImage == 180 )
	{
		RotateImg.SetSize(nRectWidth+10, nRectHeight+10);
		ImgScaleRotate(&ROI, nRectWidth/2.0f, nRectHeight/2.0f, (nRectWidth+10)/2.0f, (nRectHeight+10)/2.0f, 1.000f, 1.000f, 180.000f, &RotateImg, 0);
		//RotateImg.Save(_T("d:\\check.bmp")); //Check OK
	}
	else if( theApp.MarkPkg.RotateImage == 270 )
	{
		RotateImg.SetSize(nRectHeight+10, nRectWidth+10);
		ImgScaleRotate(&ROI, nRectWidth/2.0f, nRectHeight/2.0f, (nRectHeight+10)/2.0f, (nRectWidth+10)/2.0f, 1.000f, 1.000f, 270.000f, &RotateImg, 0);
		//RotateImg.Save(_T("d:\\check.bmp")); //Check OK
	}


	BOOL bReFind = FALSE;
	for(i = 0; i < nCharNum; i++)
	{
		if( !pbMatch[i] ) //
		{
			 if( !ReFindCharacter(pImgInfo, pRect, nCharNum, un32Threshold, pbMatch) )
				 return FALSE;
			 bReFind = TRUE;
			 break;
		}
	}

	if( !bReFind ) {
		for(i = 0; i < nCharNum; i++) {
			m_InfoOCR[i].bMatch		= TRUE;
			m_InfoOCR[i].Rect		= pRect[i];
			m_InfoOCR[i].ptCenter.x = pRect[i].left + (pRect[i].right-pRect[i].left)/2;
			m_InfoOCR[i].ptCenter.y = pRect[i].top  + (pRect[i].bottom-pRect[i].top)/2;
		}		
	}
	for(i = 0; i < nCharNum; i++) //ocr machi
	{
		if( m_InfoOCR[i].bMatch )
			SetMask(pImgInfo, m_InfoOCR[i].Rect);		
	}
	RECT RectBlob;
	if( theApp.MarkPkg.RotateImage == 180 )
	{
		RectBlob.left	= m_InfoOCR[theApp.MarkPkg.InspOcrNum - 1].Rect.left	- 10;
		RectBlob.right	= m_InfoOCR[0].Rect.right	+ 10;
		RectBlob.top	= m_InfoOCR[0].Rect.top		- 15;
		RectBlob.bottom = m_InfoOCR[nCharNum - 1].Rect.bottom  + 15;
	}
	else if ( theApp.MarkPkg.RotateImage == 270 )
	{
		RectBlob.left	= m_InfoOCR[0].Rect.left	- 10;
		RectBlob.right	= m_InfoOCR[0].Rect.right	+ 10;
		RectBlob.top	= m_InfoOCR[theApp.MarkPkg.InspOcrNum - 1].Rect.top		- 15;
		RectBlob.bottom = m_InfoOCR[0].Rect.bottom  + 15;
	}
	else
	{
		RectBlob.left	= m_InfoOCR[0].Rect.left	- 10;
		RectBlob.right	= m_InfoOCR[theApp.MarkPkg.InspOcrNum - 1 ].Rect.right	+ 10;
		RectBlob.top	= m_InfoOCR[0].Rect.top		- 15;
		RectBlob.bottom = m_InfoOCR[nCharNum - 1].Rect.bottom  + 15;
	}

	if( RectBlob.right < RectBlob.left )
	{
		RectBlob.right = m_RectOuter.right;
	}

	if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
		pImgScrnView2->BorderRect(RectBlob, F_YELLOW); 
	EROIBW8 ROIBlob(&Src, RectBlob.left, RectBlob.top, RectBlob.right-RectBlob.left, RectBlob.bottom-RectBlob.top);	

	if( !theApp.MarkPkg.RotateImage )
		m_eOcr.Recognize(&ROIBlob, theApp.MarkPkg.InspOcrNum, OCR_ALL_CLASSES, pBuf);
	else
		m_eOcr.Recognize(&RotateImg, theApp.MarkPkg.InspOcrNum, OCR_ALL_CLASSES, pBuf);	
	
	int nCntDebug = 0;
	int	  nErrorCnt = 0;
	int   nCharCnt;
	char  chErr[OCR_NUMBER];
	char  chChar[OCR_NUMBER];
	BOOL bFind = TRUE;
	int nThreshold = (int)(un32Threshold);
	if( strncmp(m_chStdChar, pBuf, nCharNum )) 
	{
		bFind = FALSE;
		for(i = (nThreshold-20); i < (nThreshold+20); i = i+2 )
		{
			m_eOcr.SetThreshold(i);
			memset(pBuf, 0x00, nBufSize);

			if(!theApp.MarkPkg.RotateImage)
				m_eOcr.Recognize(&ROIBlob, nCharNum, OCR_ALL_CLASSES, pBuf);
			else
				m_eOcr.Recognize(&RotateImg, nCharNum, OCR_ALL_CLASSES, pBuf);

			if( !strncmp(m_chStdChar, pBuf, nCharNum) )
			{

				memset(chErr,  0x00, sizeof(chErr));		
				sprintf_s(chErr, "%d", i);
				pImgScrnView2->TextOut( (short)OCRFindRect.left, (short)(OCRFindRect.bottom+10), chErr, F_LIGHTRED, F_LIGHTRED, 2);			

				memset(chChar, 0x00, sizeof(chChar));	
				sprintf_s(chChar, "%c", "S");	
				pImgScrnView2->TextOut( (short)OCRFindRect.left, (short)(OCRFindRect.bottom+15), chChar, F_LIGHTRED, F_LIGHTRED, 6);

				bFind = TRUE;
				break;
			}

		}
	}

	CRect rtReject;
	// 일치 하는 문자가 없을때 패스 조건을 건다. 
	if( !bFind ) 
	{
		nCharCnt = m_eOcr.GetNumChars();
		if( nCharCnt >= MAX_OCR_NUM )
			nCharCnt = MAX_OCR_NUM;

		CString StrpBuf;
		CString StrEpBuf;
		int nChWidth, nChHeight;

		for( int i = 0; i < nCharCnt; i ++ )
		{
			RectBlob.left	= m_InfoOCR[i].Rect.left	- 5;
			RectBlob.right	= m_InfoOCR[i].Rect.right	+ 5;
			RectBlob.top	= m_InfoOCR[i].Rect.top		- 5;
			RectBlob.bottom = m_InfoOCR[i].Rect.bottom  + 5;

			if( RectBlob.left <= 0 || RectBlob.top <= 0 || RectBlob.right <= 0 || RectBlob.bottom <= 0 )
				return FALSE;

				if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
					pImgScrnView2->BorderRect(RectBlob, F_YELLOW);

				if(pFrame1->bABoard)
					pFrame1->Board.Insp2.AutoTeachRect = RectBlob;
				else
					pFrame1->MBoard.Insp2.AutoTeachRect = RectBlob;
			
			SetMask(pImgInfo, RectBlob );	

			EROIBW8 ROIBlob(&Src, RectBlob.left, RectBlob.top, RectBlob.right-RectBlob.left, RectBlob.bottom-RectBlob.top);	
			EImageBW8 RotateChImg;
			UINT32 un32Threshold = ImgAutoThreshold(&ROIBlob, IMG_MIN_RESIDUE_THRESHOLD);	
			m_eOcr.SetThreshold(un32Threshold);	

			if(theApp.MarkPkg.RotateImage == 90)
			{
				nChWidth = RectBlob.right-RectBlob.left;
				nChHeight = RectBlob.bottom-RectBlob.top;
				RotateChImg.SetSize(nChHeight+5, nChWidth+5);
				ImgScaleRotate(&ROIBlob, nChWidth/2.0f, nChHeight/2.0f, (nChHeight+5)/2.0f,(nChWidth+5)/2.0f , 1.000f, 1.000f, 90.000f, &RotateChImg, 0);
				m_eOcr.Recognize(&RotateChImg, 1, OCR_ALL_CLASSES, &pBuf[i]);
				//RotateChImg.Save(_T("D:\\RotateCheck.bmp")); //Check OK
			}
			else if( theApp.MarkPkg.RotateImage == 180 )
			{
				nChWidth = RectBlob.right-RectBlob.left;
				nChHeight = RectBlob.bottom-RectBlob.top;
				RotateChImg.SetSize(nChWidth+5, nChHeight+5);
				ImgScaleRotate(&ROIBlob, nChWidth/2.0f, nChHeight/2.0f, (nChWidth+5)/2.0f,(nChHeight+5)/2.0f , 1.000f, 1.000f, 180.000f, &RotateChImg, 0);
				m_eOcr.Recognize(&RotateChImg, 1, OCR_ALL_CLASSES, &pBuf[i]);
			}
			else if( theApp.MarkPkg.RotateImage == 270 )
			{
				nChWidth = RectBlob.right-RectBlob.left;
				nChHeight = RectBlob.bottom-RectBlob.top;
				RotateChImg.SetSize(nChHeight+5, nChWidth+5);
				ImgScaleRotate(&ROIBlob, nChWidth/2.0f, nChHeight/2.0f, (nChHeight+5)/2.0f,(nChWidth+5)/2.0f , 1.000f, 1.000f, 270.000f, &RotateChImg, 0);
				m_eOcr.Recognize(&RotateChImg, 1, OCR_ALL_CLASSES, &pBuf[i]);
				//RotateChImg.Save(_T("D:\\RotateCheck.bmp")); //Check OK
			}
			else
				m_eOcr.Recognize(&ROIBlob, 1, OCR_ALL_CLASSES, &pBuf[i]);	

			StrpBuf = m_chStdChar[i];
			StrEpBuf = &pBuf[i];
			nThreshold = (int)(un32Threshold);
			if( strncmp(StrpBuf, StrEpBuf, 1) )
			{
				for(j = (nThreshold-20); j < (nThreshold+20); j = j+2 )
				{
					m_eOcr.SetThreshold(j);
					memset(pBuf, 0x00, nBufSize);
					if(!theApp.MarkPkg.RotateImage)
						m_eOcr.Recognize(&ROIBlob, 1, OCR_ALL_CLASSES, &pBuf[i]);
					else
						m_eOcr.Recognize(&RotateChImg, 1, OCR_ALL_CLASSES, &pBuf[i]);

					StrpBuf = m_chStdChar[i];
					StrEpBuf = &pBuf[i];

					if( !strncmp(StrpBuf, StrEpBuf, 1) )
					{
						break;
					}
				}
			}
						
			rtReject.left = m_InfoOCR[i].Rect.left - 1;
			rtReject.top = m_InfoOCR[i].Rect.top - 1;
			rtReject.right = m_InfoOCR[i].Rect.right + 1;
			rtReject.bottom = m_InfoOCR[i].Rect.bottom + 1;

			if( theApp.MarkPkg.UseOCRSelectInsp[i] )
			{
				pImgScrnView2->BorderRect(rtReject, F_BROWN);
				continue;
			}
			
			if( strncmp(StrpBuf, StrEpBuf, 1) )// red
			{				
				if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
					pImgScrnView2->BorderRect(rtReject, F_RED);	// error 시에 박스 그림.....

				if( theApp.MarkPkg.RotateImage != 0 )
				{
					OCRFindRect.left	= pRect[i].left;
					OCRFindRect.right	= pRect[i].right;
					OCRFindRect.top		= pRect[i].top;
					OCRFindRect.bottom	= pRect[i].bottom;
				}
				else
				{
					OCRFindRect.left	= m_eOcr.CharGetTotalOrgX(0);
					OCRFindRect.right	= OCRFindRect.left + m_eOcr.CharGetWidth(0);
					OCRFindRect.top		= m_eOcr.CharGetTotalOrgY(0);
					OCRFindRect.bottom	= OCRFindRect.top + m_eOcr.CharGetHeight(0);
				}
				
				if( (OCRFindRect.left > 0 ) && (OCRFindRect.right < pImgInfo->ImgSizeX-1) 
					&& (OCRFindRect.top > 0 ) && (OCRFindRect.bottom < pImgInfo->ImgSizeY-30) )
				{
					memset(chChar, 0x00, sizeof(chChar));	
					sprintf_s(chChar, "%c", pBuf[i]);	
					if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
					{
						if( theApp.MarkPkg.RotateImage == 90 || theApp.MarkPkg.RotateImage == 270 )
							pImgScrnView2->TextOut( (short)OCRFindRect.left-15, (short)OCRFindRect.top+3, chChar, F_LIGHTRED, F_LIGHTRED, 6);
						else
							pImgScrnView2->TextOut( (short)OCRFindRect.left, (short)OCRFindRect.top-15, chChar, F_LIGHTRED, F_LIGHTRED, 6);
					}
				}
				nErrorCnt++;
				
			}	
			else
			{
				if(theApp.MarkPkg.RotateImage != 0)
				{
					OCRFindRect.left	= pRect[i].left;
					OCRFindRect.right	= pRect[i].right;
					OCRFindRect.top		= pRect[i].top;
					OCRFindRect.bottom	= pRect[i].bottom;
				}
				else
				{
					OCRFindRect.left	= m_eOcr.CharGetTotalOrgX(0);
					OCRFindRect.right	= OCRFindRect.left + m_eOcr.CharGetWidth(0);
					OCRFindRect.top		= m_eOcr.CharGetTotalOrgY(0);
					OCRFindRect.bottom	= OCRFindRect.top + m_eOcr.CharGetHeight(0);
				}

				//dihans_131206 , 각 부분에 m_rcOcrGroupOutter 영역 설정값 넣어줌.
				if( i == 0 )
					m_rcOcrGroupOutter = OCRFindRect;
				else
					MakeOcrGroupOutter(OCRFindRect);
				
				if( (OCRFindRect.left > 0 ) && (OCRFindRect.right < pImgInfo->ImgSizeX-1) 
					&& (OCRFindRect.top > 0 ) && (OCRFindRect.bottom < pImgInfo->ImgSizeY-30) )
				{
					memset(chChar, 0x00, sizeof(chChar));	
					sprintf_s(chChar, "%c", pBuf[i]);	
					if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
					{
						if( theApp.MarkPkg.RotateImage == 90 || theApp.MarkPkg.RotateImage == 270 )
							pImgScrnView2->TextOut( (short)OCRFindRect.left-15, (short)OCRFindRect.top+3, chChar, F_LIGHTGREEN, F_LIGHTGREEN, 6);
						else
							pImgScrnView2->TextOut( (short)OCRFindRect.left, (short)OCRFindRect.top-15, chChar, F_LIGHTGREEN, F_LIGHTGREEN, 6);
					}
				}
			}
		}
		
		if( nErrorCnt == 0 )
			bRetVal = TRUE;
		else
			bRetVal = FALSE;
	}
	else
	{
		bRetVal = TRUE;
		nCharCnt = m_eOcr.GetNumChars();
		if( nCharCnt >= MAX_OCR_NUM )
			nCharCnt = MAX_OCR_NUM;
		for(i = 0; i < nCharCnt; i++) // OCR test
		{
			rtReject.left = m_InfoOCR[i].Rect.left - 1;
			rtReject.top = m_InfoOCR[i].Rect.top - 1;
			rtReject.right = m_InfoOCR[i].Rect.right + 1;
			rtReject.bottom = m_InfoOCR[i].Rect.bottom + 1;

			if( theApp.MarkPkg.RotateImage != 0 )
			{
				OCRFindRect.left	= pRect[i].left ;
				OCRFindRect.right	= pRect[i].right ;
				OCRFindRect.top		= pRect[i].top ;
				OCRFindRect.bottom	= pRect[i].bottom ;
				/*
				// Rotate 90 
				OCRFindRect.left	= pRect[0].left + m_eOcr.CharGetOrgY(i)-10;
				OCRFindRect.right	= OCRFindRect.left + m_eOcr.CharGetHeight(i);
				OCRFindRect.top		= pRect[0].top + m_eOcr.CharGetOrgX(i)-10;
				OCRFindRect.bottom	= OCRFindRect.top + m_eOcr.CharGetWidth(i);
				*/
			}
			else
			{
				OCRFindRect.left	= m_eOcr.CharGetTotalOrgX(i);
				OCRFindRect.right	= OCRFindRect.left + m_eOcr.CharGetWidth(i);
				OCRFindRect.top		= m_eOcr.CharGetTotalOrgY(i);
				OCRFindRect.bottom	= OCRFindRect.top + m_eOcr.CharGetHeight(i);
			}

			//dihans_131206 , 각 부분에 m_rcOcrGroupOutter 영역 설정값 넣어줌.
			if( i == 0 )
				m_rcOcrGroupOutter = OCRFindRect;
			else
				MakeOcrGroupOutter(OCRFindRect);

			if( (OCRFindRect.left > 0 ) && (OCRFindRect.right < pImgInfo->ImgSizeX-1) 
					&& (OCRFindRect.top > 0 ) && (OCRFindRect.bottom < pImgInfo->ImgSizeY-30) )
			{
				memset(chChar, 0x00, sizeof(chChar));	
				sprintf_s(chChar, "%c", pBuf[i]);
				if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
				{
					if( theApp.MarkPkg.RotateImage == 90 || theApp.MarkPkg.RotateImage == 270 )
						pImgScrnView2->TextOut( (short)OCRFindRect.left-10, (short)OCRFindRect.top+2, chChar, F_LIGHTGREEN, F_LIGHTGREEN, 6);
					else
						pImgScrnView2->TextOut( (short)OCRFindRect.left+2, (short)(OCRFindRect.top-10), chChar, F_LIGHTGREEN, F_LIGHTGREEN, 6);
				}
			}
			else
			{

 			}
		}
	}
	return bRetVal;
}


BOOL COcr::SetMask(IMG_INFO *pImgInfo, RECT RectMask)
{
	int i;
	RECT rMask;
	
	for(int mm = 0;mm<1;mm++)
	{
		rMask.left		= RectMask.left		 ;
		rMask.right		= RectMask.right	  ;
		rMask.top		= RectMask.top		 ;
		rMask.bottom	= RectMask.bottom	  ;
		///////////////////////////////////////////////////////////
		//마스크 RECT 에 쓰레기값 들어가서 비전종료되는 문제있음...
		///////////////////////////////////////////////////////////
		if(( rMask.left <= 0) || (rMask.left >= IMAGE_X_SIZE1))    continue;
		if(( rMask.right <= 0) || (rMask.right >= IMAGE_X_SIZE1))    continue;
		if(( rMask.top <= 0) || (rMask.top >= IMAGE_Y_SIZE1))    continue;
		if(( rMask.bottom <= 0) || (rMask.bottom >= IMAGE_Y_SIZE1))    continue;
		////////////////////////////////////////////////////////////
		for(i = rMask.left; i <= rMask.right; i++) {						// Top Side
			pImgScrnView2->SetPixel((short)i, (short)rMask.top, F_LIGHTGREEN);	
			pImgInfo->pImgData[i+rMask.top*pImgInfo->ImgSizeX] = 0;
		}
		
		for(i = rMask.left; i <= rMask.right; i++) {						// Bottom Side
			pImgScrnView2->SetPixel((short)i, (short)rMask.bottom, F_LIGHTGREEN);	
			pImgInfo->pImgData[i+rMask.bottom*pImgInfo->ImgSizeX] = 0;
		}
		
		for(i = rMask.top; i <= rMask.bottom; i++) {						// Left Side
			pImgScrnView2->SetPixel((short)rMask.left, (short)i, F_LIGHTGREEN);
			pImgInfo->pImgData[rMask.left+i*pImgInfo->ImgSizeX] = 0;
		}
		
		for(i = rMask.top; i <= rMask.bottom; i++) {						// Left Side
			pImgScrnView2->SetPixel((short)rMask.right, (short)i, F_LIGHTGREEN);
			pImgInfo->pImgData[rMask.right+i*pImgInfo->ImgSizeX] = 0;
		}
	}

	
	return TRUE;
}


//BOOL COcr::LoadFont()
//{
//	m_eOcr.LoadFont("C:\\HitvWork\\OCRFONT\\hitech.ocr");
//	if(EFailure())
//	{
//		AfxMessageBox( "FAILED LOADING OCR Font -> C:\\HitvWork\\OCRFONT\\hitech.ocr", MB_OK|MB_ICONSTOP );
//	}
//	m_markOcr.LoadFont("C:\\HitvWork\\OCRFONT\\Mark-OCR.ocr");
//	if(EFailure())
//	{
//		AfxMessageBox( "FAILED LOADING OCR Font -> C:\\HitvWork\\OCRFONT\\Mark-OCR.ocr", MB_OK|MB_ICONSTOP );
//	}
//
//	return TRUE;
//}


BOOL COcr::LoadFont()
{
	m_eOcr.LoadFont("C:\\HitvWork\\OCRFONT\\Hynix.ocr");
	m_markOcr.LoadFont("C:\\HitvWork\\OCRFONT\\Mark-OCR.ocr");

	return TRUE;
}

BOOL COcr::FontReLoad()
{
//	m_eOcr.LoadFont("C:\\HitvWork\\OCRFONT\\Hynix_new.ocr");
//	m_markOcr.LoadFont("C:\\HitvWork\\OCRFONT\\Mark-OCR_new.ocr");
	if(pFrame1->nFontType == 2)
	{
		m_eOcr.LoadFont("C:\\HitvWork\\OCRFONT\\Hynix_Apple.ocr");
		if(EFailure())
		{
			//			AfxMessageBox("PRE OCR Font Loading Fail!");
		}
		m_markOcr.LoadFont("C:\\HitvWork\\OCRFONT\\Mark-OCR_Apple.ocr");
		if(EFailure())
		{
			AfxMessageBox("Final OCR Font(Apple) Loading Fail!");
		}
	}
	else if(pFrame1->nFontType == 1)
	{
		m_eOcr.LoadFont("C:\\HitvWork\\OCRFONT\\Hynix_new.ocr");
		if(EFailure())
		{
			//			AfxMessageBox("PRE OCR Font Loading Fail!");
		}
		m_markOcr.LoadFont("C:\\HitvWork\\OCRFONT\\Mark-OCR_new.ocr");
		if(EFailure())
		{
			AfxMessageBox("Final OCR Font(new) Loading Fail!");
		}
	}
	else
	{
		m_eOcr.LoadFont("C:\\HitvWork\\OCRFONT\\Hynix.ocr");
		if(EFailure())
		{
			//			AfxMessageBox("PRE OCR Font Loading Fail!");
		}
		m_markOcr.LoadFont("C:\\HitvWork\\OCRFONT\\Mark-OCR.ocr");
		if(EFailure())
		{
			AfxMessageBox("Final OCR Font(old) Loading Fail!");
		}
	}

	return TRUE;
}


BOOL COcr::ApplyParam()
{
	//dihans_131206 , ApplyParam 수정
	/*
	m_eOcr.SetMinCharWidth(theApp.MarkPkg.nMinOCRCharWidth);
	m_eOcr.SetMaxCharWidth(theApp.MarkPkg.nMaxOCRCharWidth);
	m_eOcr.SetMinCharHeight(theApp.MarkPkg.nMinOCRCharHeight);
	m_eOcr.SetMaxCharHeight(theApp.MarkPkg.nMaxOCRCharHeight);
	m_eOcr.SetCharSpacing(theApp.MarkPkg.OcrSpace);
	m_eOcr.SetNoiseArea(10);  
	//Sets the large chars cutting mode. When TRUE, candidate characters larger 
	//than MaxWidth are split into as many parts as required. When FALSE, large characters are discarded.
	m_eOcr.SetCutLargeChars(true);
	//Sets the RemoveBorder mode. When TRUE, all blobs touching the ROI edges are automatically discarded. 
	//By default, this feature is turned on.
	m_eOcr.SetRemoveBorder(true);
	//OCR_KEEP_OBJECTS  -- after segmentation, keep the blobs as they were found
    //OCR_REPASTE_OBJECTS  -- after segmentation, group together the blobs believed to belong to the same character.
	m_eOcr.SetSegmentationMode(OCR_REPASTE_OBJECTS);
	m_eOcr.SetTextColor(OCR_WHITE_ON_BLACK);
	m_eOcr.SetShiftXTolerance(theApp.MarkPkg.OcrShiftX);
	m_eOcr.SetShiftXTolerance(theApp.MarkPkg.OcrShiftY);
	m_eOcr.SetMatchingMode(OCR_MATCH_NORMALIZED);
    //OCR_MATCH_RMS :: root-mean-square error method is used.
    //OCR_MATCH_STANDARD :: gray-level correlation method is used.
	//OCR_MATCH_NORMALIZED :: normalized gray-level correlation method is used.
	*/

	m_eOcr.SetMinCharWidth(theApp.MarkPkg.nMinOCRCharWidth);
	m_eOcr.SetMaxCharWidth(theApp.MarkPkg.nMaxOCRCharWidth);
	m_eOcr.SetMinCharHeight(theApp.MarkPkg.nMinOCRCharHeight);
	m_eOcr.SetMaxCharHeight(theApp.MarkPkg.nMaxOCRCharHeight);
	m_eOcr.SetCharSpacing(theApp.MarkPkg.OcrSpace);
	m_eOcr.SetNoiseArea(20);  
	m_eOcr.SetCutLargeChars(FALSE);
	m_eOcr.SetRemoveBorder(FALSE);
	m_eOcr.SetSegmentationMode(OCR_REPASTE_OBJECTS);
	m_eOcr.SetTextColor(OCR_WHITE_ON_BLACK);
	m_eOcr.SetShiftXTolerance(theApp.MarkPkg.OcrShiftX);
	m_eOcr.SetShiftXTolerance(theApp.MarkPkg.OcrShiftY);
	m_eOcr.SetMatchingMode(OCR_MATCH_NORMALIZED);

	return TRUE;
}

BOOL COcr::ApplyParam_MarkOCR()
{
	m_markOcr.SetMinCharWidth(theApp.MarkPkg.nMarkOCRMinCharWidth);
	m_markOcr.SetMaxCharWidth(theApp.MarkPkg.nMarkOCRMaxCharWidth);
	m_markOcr.SetMinCharHeight(theApp.MarkPkg.nMarkOCRMinCharHeight);
	m_markOcr.SetMaxCharHeight(theApp.MarkPkg.nMarkOCRMaxCharHeight);
	m_markOcr.SetCharSpacing(theApp.MarkPkg.nMarkOCRCharSpacing);
	m_markOcr.SetNoiseArea(10);  
	m_markOcr.SetCutLargeChars(true);
	m_markOcr.SetRemoveBorder(true);
	m_markOcr.SetSegmentationMode(OCR_REPASTE_OBJECTS);
	m_markOcr.SetTextColor(OCR_WHITE_ON_BLACK);
	m_markOcr.SetShiftXTolerance(theApp.MarkPkg.nMarkOCRCharShiftX);
	m_markOcr.SetShiftXTolerance(theApp.MarkPkg.nMarkOCRCharShiftY);
	m_markOcr.SetMatchingMode(OCR_MATCH_NORMALIZED);

	return TRUE;
}


#include "Segment.h"
BOOL COcr::ReFindCharacter(IMG_INFO *pImgInfo, LPRECT pRect, int nCharNum, int nThreshold, BOOL* pbMatch)
{
	int		i;
	BOOL	bRetVal;
	int		nMatchCnt = 0;

	bRetVal = TRUE;
	memset(m_InfoOCR, 0x00, sizeof(INFO_OCR)*MAX_OCR_NUM);
	for(i = 0; i < nCharNum; i++) {
		if( pbMatch[i] ) {
			nMatchCnt++;
			m_InfoOCR[i].bMatch		= TRUE;
			m_InfoOCR[i].Rect		= pRect[i];
			m_InfoOCR[i].ptCenter.x = pRect[i].left + (pRect[i].right-pRect[i].left)/2;
			m_InfoOCR[i].ptCenter.y = pRect[i].top  + (pRect[i].bottom-pRect[i].top)/2;
		}
		else
			m_InfoOCR[i].bMatch = FALSE;
	}

	if( nMatchCnt >= 2 )	// Rearrange the Character Rectangle 
	{
		int	  nCnt = 0;
		int   nIndex1, nIndex2;
		POINT ptDist1, ptDist2;		
		for(i = 0; i < nCharNum; i++) {
			if( m_InfoOCR[i].bMatch	) {
				if( nCnt == 0 ) {
					nIndex1 = i;
					ptDist1 = m_InfoOCR[i].ptCenter;
				}
				else {
					nIndex2 = i;
					ptDist2 = m_InfoOCR[i].ptCenter;
					break;
				}				
				nCnt++;
			}			
		}

		int nDistW = (ptDist2.x-ptDist1.x)/(nIndex2-nIndex1);
		for(i = 0; i < nCharNum; i++) {
			if( !m_InfoOCR[i].bMatch ) {
				m_InfoOCR[i].bMatch		 = TRUE;
				m_InfoOCR[i].Rect.left   = m_InfoOCR[nIndex1].Rect.left   + nDistW*(i-nIndex1);
				m_InfoOCR[i].Rect.right  = m_InfoOCR[nIndex1].Rect.right  + nDistW*(i-nIndex1);
				m_InfoOCR[i].Rect.top	 = m_InfoOCR[nIndex1].Rect.top;
				m_InfoOCR[i].Rect.bottom = m_InfoOCR[nIndex1].Rect.bottom;						
			}
		}
	}
	else					// Blob
	{	
		int  nScore[OCR_NUMBER];
		char chBuf[OCR_NUMBER];
		memset(chBuf, 0x00, sizeof(chBuf));
		memset(nScore, 0x00, sizeof(nScore));

		if( FindCharRect(pImgInfo, OCR_NUMBER, chBuf, nScore, sizeof(chBuf), FALSE,1) )
			bRetVal = TRUE;
		else
			bRetVal = FALSE;		
	}


	return bRetVal;
}


BOOL COcr::FindCharRect(IMG_INFO *pImgInfo, int nCharNum, char* pBuf, int* pScore, int nBufSize, BOOL bAllFind,int InspDevNum)
{
	int		 i, j ;
	BOOL	 bRetVal;
	LPRECT	 pHigher;
	DWORD	 hcount;
	CSegment MyInspect;

	if( m_RectOuter.left <= 0 || m_RectOuter.top <= 0 || m_RectOuter.right <= 0 || m_RectOuter.bottom <= 0 ) 
		return FALSE;

	ApplyParam();
	EImageBW8& Src = pFrame1->EFind.m_Image[1];
	EROIBW8 ROI(&Src, m_RectOuter.left, m_RectOuter.top, 
					 (m_RectOuter.right-m_RectOuter.left), (m_RectOuter.bottom-m_RectOuter.top));
	
	UINT32 un32Threshold = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD);	
	m_eOcr.SetThreshold(un32Threshold);
//	pImgScrnView2->BorderRect(m_RectOuter, F_BROWN);
	int nStdGV = (int)un32Threshold;
	int nDFSizeX = theApp.MarkPkg.nMinOCRCharWidth;
	int nDFSizeY = theApp.MarkPkg.nMinOCRCharHeight;	


	//dihans_131206 , 기존 Blob 루틴
	bRetVal = MyInspect.Blob(pImgInfo->pImgData, pImgInfo->ImgSizeX, pImgInfo->ImgSizeY, pImgInfo->ImgSizeX, 
		0, nStdGV+theApp.MarkPkg.InspOcrGV, 
		FALSE, 1, m_RectOuter, nDFSizeX, nDFSizeY, FALSE, 110, 1);

	if( bRetVal == -1 ) 
		return FALSE;
	
	pHigher = MyInspect.Select(nDFSizeX, nDFSizeY, &hcount, FALSE, SEG_HIGHER);

	int nRectWidth, nRectHeight;
	nRectWidth = m_RectOuter.right-m_RectOuter.left;
	nRectHeight = m_RectOuter.bottom-m_RectOuter.top;

	EImageBW8 RotateImg;
	RECT RectBlob;
	if(theApp.MarkPkg.RotateImage == 90)
	{
		RotateImg.SetSize(nRectHeight, nRectWidth);
		ImgScaleRotate(&ROI, nRectWidth/2.0f, nRectHeight/2.0f, nRectHeight/2.0f, nRectWidth/2.0f, 1.000f, 1.000f, 90.000f, &RotateImg, 0);
		//RotateImg.Save(_T("d:\\check.bmp")); // Check OK
	}
	else if( theApp.MarkPkg.RotateImage == 180 )
	{
		RotateImg.SetSize(nRectWidth, nRectHeight);
		ImgScaleRotate(&ROI, nRectWidth/2.0f, nRectHeight/2.0f, nRectWidth/2.0f, nRectHeight/2.0f, 1.000f, 1.000f, 180.000f, &RotateImg, 0);
		//RotateImg.Save(_T("d:\\check.bmp")); // Check OK
	}
	else if( theApp.MarkPkg.RotateImage == 270 )
	{
		RotateImg.SetSize(nRectHeight, nRectWidth);
		ImgScaleRotate(&ROI, nRectWidth/2.0f, nRectHeight/2.0f, nRectHeight/2.0f, nRectWidth/2.0f, 1.000f, 1.000f, 270.000f, &RotateImg, 0);
		//RotateImg.Save(_T("d:\\check.bmp")); // Check OK
	}

	if( hcount <= 0 )
	{
		if( pHigher != NULL ) 
		{
			MyInspect.Delete(pHigher);
			pHigher = NULL;
		}
		return FALSE;
	}


	RECT rTmp;
	if( theApp.MarkPkg.RotateImage == 90 )
	{
		// Ver Char : Top Standard Sorting 
		for(i = 0; i < (int)hcount; i++) {
			for(j = i+1; j < (int)hcount; j++) {
				if( pHigher[i].top > pHigher[j].top) { 
					rTmp = pHigher[j];
					pHigher[j] = pHigher[i];
					pHigher[i] = rTmp;
				}
			}
		}
	}
	else if( theApp.MarkPkg.RotateImage == 180 )
	{
		// Hor Char : Right Standard Sorting
		for(i = 0; i < (int)hcount; i++) {
			for(j = i+1; j < (int)hcount; j++) {
				if(pHigher[i].right < pHigher[j].right) {
					rTmp = pHigher[j];
					pHigher[j] = pHigher[i];
					pHigher[i] = rTmp;
				}
			}
		}
	}
	else if ( theApp.MarkPkg.RotateImage == 270 ) 
	{
		// Ver Char : Bottom Standard Sorting 
		for(i = 0; i < (int)hcount; i++) {
			for(j = i+1; j < (int)hcount; j++) {
				if( pHigher[i].bottom > pHigher[j].bottom) { 
					rTmp = pHigher[j];
					pHigher[j] = pHigher[i];
					pHigher[i] = rTmp;
				}
			}
		}
	}
	else
	{
		// Hor Char : Left Standard Sorting 
		for(i = 0; i < (int)hcount; i++) {		
			for(j = i+1; j < (int)hcount; j++) {
				if( pHigher[i].left > pHigher[j].left) {
					rTmp = pHigher[j];
					pHigher[j] = pHigher[i];
					pHigher[i] = rTmp;
				}
			}
		}
	}

	// 프로그램 다운 현상 제거
	if( hcount >= MAX_OCR_NUM )
 		hcount = theApp.MarkPkg.InspOcrNum;

	for(i = 0; i < (int)hcount; i++)
	{
		m_InfoOCR[i].bMatch		= TRUE;
		m_InfoOCR[i].Rect		= pHigher[i];
		m_InfoOCR[i].ptCenter.x = pHigher[i].left + (pHigher[i].right-pHigher[i].left)/2;
		m_InfoOCR[i].ptCenter.y = pHigher[i].top  + (pHigher[i].bottom-pHigher[i].top)/2;	
		//pImgScrnView2->BorderRect(pHigher[i].left, pHigher[i].top, pHigher[i].right, pHigher[i].bottom, F_YELLOW);
		if( bAllFind ) 
		{
			if( m_InfoOCR[i].bMatch )
				SetMask(pImgInfo, m_InfoOCR[i].Rect);
		}
	}

	if( pHigher != NULL ) 
	{
		MyInspect.Delete(pHigher);
		pHigher = NULL;
	}

	if( !bAllFind )
		return TRUE;	//dihans_131205 , 기존 리턴이 이상함.

	if( theApp.MarkPkg.RotateImage == 90 )
	{
		RectBlob.left	= m_InfoOCR[0].Rect.left	- 8;
		RectBlob.right	= m_InfoOCR[0].Rect.right	+ 8;
		RectBlob.top	= m_InfoOCR[0].Rect.top		- 12;
		RectBlob.bottom = m_InfoOCR[theApp.MarkPkg.InspOcrNum - 1].Rect.bottom  + 12;
	}
	else if( theApp.MarkPkg.RotateImage == 180 )
	{
		RectBlob.left	= m_InfoOCR[theApp.MarkPkg.InspOcrNum - 1].Rect.left	- 8;
		RectBlob.right	= m_InfoOCR[0].Rect.right	+ 8;
		RectBlob.top	= m_InfoOCR[0].Rect.top		- 12;
		RectBlob.bottom = m_InfoOCR[0].Rect.bottom  + 12;
	}
	else if( theApp.MarkPkg.RotateImage == 270 )
	{
		RectBlob.left	= m_InfoOCR[0].Rect.left	- 8;
		RectBlob.right	= m_InfoOCR[0].Rect.right	+ 8;
		RectBlob.top	= m_InfoOCR[theApp.MarkPkg.InspOcrNum - 1].Rect.top		- 12;
		RectBlob.bottom = m_InfoOCR[theApp.MarkPkg.InspOcrNum - 1].Rect.bottom  + 12;
	}
	else
	{
		RectBlob.left	= m_InfoOCR[0].Rect.left	- 8;
		RectBlob.right	= m_InfoOCR[theApp.MarkPkg.InspOcrNum - 1].Rect.right	+ 8;
		RectBlob.top	= m_InfoOCR[0].Rect.top		- 12;
		RectBlob.bottom = m_InfoOCR[0].Rect.bottom  + 12;
	}
	
	//  khh   잘못 box 가 쳐질때  항상 캐릭터가 4개가 잡힌다고 생각하면 안된다. 
	if(RectBlob.right < RectBlob.left)
	{
		RectBlob.right = m_RectOuter.right;
	}

	if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
		pImgScrnView2->BorderRect(RectBlob, F_YELLOW);

	int nErrorCnt = 0;
	int   nCharCnt;
	RECT  OCRFindRect;
//	char  chErr[OCR_NUMBER];
	char  chChar[OCR_NUMBER];
	CResultValue ResVal(1);		
	int m_Ocr_OK = 0;
	int nReInspeCnt = 0;
	int nThreshold ;

	EROIBW8 ROIBlob( &Src, m_RectOuter.left, m_RectOuter.top, m_RectOuter.right-m_RectOuter.left, m_RectOuter.bottom-m_RectOuter.top );

	if(!theApp.MarkPkg.RotateImage)
		m_eOcr.Recognize(&ROIBlob, hcount, OCR_ALL_CLASSES, pBuf);	
	else
		m_eOcr.Recognize(&RotateImg, hcount, OCR_ALL_CLASSES, pBuf);	
	

	m_rcOcrGroupOutter = CRect(0,0,0,0);

	if( !strncmp( m_chStdChar, pBuf, nCharNum)) //문장 전체가 정상인 경우
	{
		bRetVal = TRUE;
		
		nCharCnt = m_eOcr.GetNumChars();
		if( nCharCnt >= theApp.MarkPkg.InspOcrNum )
			nCharCnt = theApp.MarkPkg.InspOcrNum;

		for(i = 0; i <  theApp.MarkPkg.InspOcrNum ; i++) 
		{
			if( theApp.MarkPkg.RotateImage != 0)
			{
				OCRFindRect.left	= m_InfoOCR[i].Rect.left;
				OCRFindRect.right	= m_InfoOCR[i].Rect.right;
				OCRFindRect.top		= m_InfoOCR[i].Rect.top;
				OCRFindRect.bottom	= m_InfoOCR[i].Rect.bottom;
			}
			else
			{
				OCRFindRect.left	= m_eOcr.CharGetTotalOrgX(i);
				OCRFindRect.right	= OCRFindRect.left + m_eOcr.CharGetWidth(i);
				OCRFindRect.top		= m_eOcr.CharGetTotalOrgY(i);
				OCRFindRect.bottom	= OCRFindRect.top + m_eOcr.CharGetHeight(i);
			}

			//dihans_131206 , 각 부분에 m_rcOcrGroupOutter 영역 설정값 넣어줌.
			if( i == 0 )
				m_rcOcrGroupOutter = OCRFindRect;
			else
				MakeOcrGroupOutter(OCRFindRect);

			ResVal._lSave.Res		 = 1;
			ResVal._lSave.DevNum	 = InspDevNum;
			ResVal._lSave.Char[i]	 = pBuf[i];
			if( (OCRFindRect.left > 0 ) && (OCRFindRect.right < pImgInfo->ImgSizeX-1) 
				&& (OCRFindRect.top > 0 ) && (OCRFindRect.bottom < pImgInfo->ImgSizeY-30) )
			{
				memset(chChar, 0x00, sizeof(chChar));
				sprintf_s(chChar, "%c", pBuf[i]);
				if ( theApp.MarkPkg.RotateImage == 90 || theApp.MarkPkg.RotateImage == 270 )
					pImgScrnView2->TextOut( (short)OCRFindRect.left-20, (short)OCRFindRect.top, chChar, F_LIGHTGREEN, F_LIGHTGREEN, 6);
				else
					pImgScrnView2->TextOut( (short)OCRFindRect.left, (short)(OCRFindRect.top-15), chChar, F_LIGHTGREEN, F_LIGHTGREEN, 6);
			}
		}
	}
	else
	{
		nCharCnt = m_eOcr.GetNumChars();
	//	if( nCharCnt == 0 ) return FALSE;
		if( nCharCnt >= MAX_OCR_NUM )
			nCharCnt = theApp.MarkPkg.InspOcrNum;

		CRect rtReject;
		CString StrpBuf;
		
		///// First Re-try :: ROI Extension 5 / Set Threshold +5
		for( int i = 0; i < theApp.MarkPkg.InspOcrNum; i++ )
		{
			RECT RectBlob;
			RectBlob.left	= m_InfoOCR[i].Rect.left-5; 
			RectBlob.right	= m_InfoOCR[i].Rect.right +5;
			RectBlob.top	= m_InfoOCR[i].Rect.top	-5;
			RectBlob.bottom = m_InfoOCR[i].Rect.bottom +5 ;
			
			if( RectBlob.left <= 0 || RectBlob.top <= 0 || RectBlob.right <= 0 || RectBlob.bottom <= 0 )
				continue; // return FALSE;

			if( theApp.MarkPkg.UseOCRSelectInsp[i] ) 
			{
				if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
					pImgScrnView2->BorderRect(RectBlob, F_BROWN);
				continue;
			}

			int nRectBlobWidth  = RectBlob.right-RectBlob.left;
			int nRectBlobHeight = RectBlob.bottom-RectBlob.top;
			//
			EROIBW8 ROIBlob(&Src, RectBlob.left, RectBlob.top, nRectBlobWidth, nRectBlobHeight);	
			m_eOcr.SetThreshold(un32Threshold + 5);		

			EImageBW8 RotateRect;
			if( theApp.MarkPkg.RotateImage == 90 )
			{
				RotateRect.SetSize(nRectBlobHeight, nRectBlobWidth);
				ImgScaleRotate(&ROIBlob, nRectBlobWidth/2.0f, nRectBlobHeight/2.0f, nRectBlobHeight/2.0f, nRectBlobWidth/2.0f, 1.000f, 1.000f, 90.000f, &RotateRect, 0);
				//RotateRect.Save(_T("d:\\RectCheck.bmp")); // Check OK
			}
			else if( theApp.MarkPkg.RotateImage == 180 )
			{
				RotateRect.SetSize(nRectBlobWidth, nRectBlobHeight);
				ImgScaleRotate(&ROIBlob, nRectBlobWidth/2.0f, nRectBlobHeight/2.0f, nRectBlobWidth/2.0f, nRectBlobHeight/2.0f, 1.000f, 1.000f, 180.000f, &RotateRect, 0);
				//RotateRect.Save(_T("d:\\RectCheck.bmp")); // Check OK
			}
			else if( theApp.MarkPkg.RotateImage == 270 )
			{
				RotateRect.SetSize(nRectBlobHeight, nRectBlobWidth);
				ImgScaleRotate(&ROIBlob, nRectBlobWidth/2.0f, nRectBlobHeight/2.0f, nRectBlobHeight/2.0f, nRectBlobWidth/2.0f, 1.000f, 1.000f, 270.000f, &RotateRect, 0);
				//RotateRect.Save(_T("d:\\RectCheck.bmp")); // Check OK
			}

			if( !theApp.MarkPkg.RotateImage )
				m_eOcr.Recognize(&ROIBlob, 1, OCR_ALL_CLASSES, pBuf);	
			else
				m_eOcr.Recognize(&RotateRect, 1, OCR_ALL_CLASSES, pBuf);	
		
			StrpBuf = m_chStdChar[i];

			if( !strncmp(StrpBuf, pBuf, 1) )	//정상인 경우
			{
			
				if( theApp.MarkPkg.UseOCRSelectInsp[i] ) 
				{
					if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
						pImgScrnView2->BorderRect(RectBlob, F_BROWN);	
					
					continue;
				}

				if(theApp.MarkPkg.RotateImage != 0)
				{
					OCRFindRect.left	= m_InfoOCR[i].Rect.left -5;
					OCRFindRect.right	= m_InfoOCR[i].Rect.right +5;
					OCRFindRect.top		= m_InfoOCR[i].Rect.top -5;
					OCRFindRect.bottom	= m_InfoOCR[i].Rect.bottom +5;
				}
				else
				{
					OCRFindRect.left	= m_eOcr.CharGetTotalOrgX(0);
					OCRFindRect.right	= OCRFindRect.left + m_eOcr.CharGetWidth(0);
					OCRFindRect.top		= m_eOcr.CharGetTotalOrgY(0);
					OCRFindRect.bottom	= OCRFindRect.top + m_eOcr.CharGetHeight(0);
				}

				//dihans_131206 , 각 부분에 m_rcOcrGroupOutter 영역 설정값 넣어줌.
				if( i == 0 )
					m_rcOcrGroupOutter = OCRFindRect;
				else
					MakeOcrGroupOutter(OCRFindRect);	
				
				if( (OCRFindRect.left > 0 ) && (OCRFindRect.right < pImgInfo->ImgSizeX-1) 
					&& (OCRFindRect.top > 0 ) && (OCRFindRect.bottom < pImgInfo->ImgSizeY-30) )
				{
					memset(chChar, 0x00, sizeof(chChar));	
					sprintf_s(chChar, "%c", pBuf[0]);	

					if( theApp.MarkPkg.RotateImage == 90 ||  theApp.MarkPkg.RotateImage == 270 )
						pImgScrnView2->TextOut( (short)OCRFindRect.left-20, (short)OCRFindRect.top, chChar, F_LIGHTGREEN, F_LIGHTGREEN, 6);
					else
						pImgScrnView2->TextOut( (short)OCRFindRect.left, (short)(OCRFindRect.top-15), chChar, F_LIGHTGREEN, F_LIGHTGREEN, 6);
				}
				
			}
			else
			{

				/////Seceond Re-try :: ROI Extension + 8 / Set Threshold + 8
				RectBlob.left	= m_InfoOCR[i].Rect.left  -8 ;
				RectBlob.top	= m_InfoOCR[i].Rect.top	  +8 ;
				RectBlob.right	= m_InfoOCR[i].Rect.right -8 ;
				RectBlob.bottom = m_InfoOCR[i].Rect.bottom +8;
				SetMask( pImgInfo, RectBlob );	
				{
					m_eOcr.SetThreshold(un32Threshold +8);	
					nThreshold = (int)(un32Threshold +8);

					if ( !theApp.MarkPkg.RotateImage )
						m_eOcr.Recognize(&ROIBlob, 1, OCR_ALL_CLASSES, pBuf);
					else
						m_eOcr.Recognize(&RotateRect, 1, OCR_ALL_CLASSES, pBuf);

					if( strncmp(StrpBuf, pBuf, 1) )
					{
						for(int k = (nThreshold-20); k < (nThreshold+20); k = k++ )
						{						
							m_eOcr.SetThreshold(k);
							memset(pBuf, 0x00, nBufSize);

							if ( !theApp.MarkPkg.RotateImage )
								m_eOcr.Recognize(&ROIBlob, 1, OCR_ALL_CLASSES, pBuf);
							else
								m_eOcr.Recognize(&RotateRect, 1, OCR_ALL_CLASSES, pBuf);

							if( !strncmp(StrpBuf, pBuf, 1) )
							{
								break;
							}
						}

					}

					if( !strncmp(StrpBuf, pBuf, 1) )	//정상인 경우
					{
						
						if( theApp.MarkPkg.UseOCRSelectInsp[i] )
						{
							pImgScrnView2->BorderRect(RectBlob, F_BROWN);
							continue;
						}

						if( theApp.MarkPkg.RotateImage != 0 )
						{
							OCRFindRect.left	= m_InfoOCR[i].Rect.left -8;
							OCRFindRect.right	= m_InfoOCR[i].Rect.right +8;
							OCRFindRect.top		= m_InfoOCR[i].Rect.top -8;
							OCRFindRect.bottom	= m_InfoOCR[i].Rect.bottom +8;
						}
						else
						{
							OCRFindRect.left	= m_eOcr.CharGetTotalOrgX(0);
							OCRFindRect.right	= OCRFindRect.left + m_eOcr.CharGetWidth(0);
							OCRFindRect.top		= m_eOcr.CharGetTotalOrgY(0);
							OCRFindRect.bottom	= OCRFindRect.top + m_eOcr.CharGetHeight(0);
						}

						if( i == 0 )
							m_rcOcrGroupOutter = OCRFindRect;
						else
							MakeOcrGroupOutter(OCRFindRect);
						
						if( (OCRFindRect.left > 0 ) && (OCRFindRect.right < pImgInfo->ImgSizeX-1) 
							&& (OCRFindRect.top > 0 ) && (OCRFindRect.bottom < pImgInfo->ImgSizeY-30) )
						{
							memset(chChar, 0x00, sizeof(chChar));	
							sprintf_s(chChar, "%c", pBuf[0]);	
							if( theApp.MarkPkg.RotateImage == 90 || theApp.MarkPkg.RotateImage == 270)
								pImgScrnView2->TextOut( (short)OCRFindRect.left-20, (short)OCRFindRect.top, chChar, F_LIGHTGREEN, F_LIGHTGREEN, 6);
							else
								pImgScrnView2->TextOut( (short)OCRFindRect.left, (short)(OCRFindRect.top-15), chChar, F_LIGHTGREEN, F_LIGHTGREEN, 6);
						}
						
					}
					else
					{
						///// Exit Re-try :: Error Cnt ++
						nErrorCnt++;
						
						if( theApp.MarkPkg.UseOCRSelectInsp[i] ) 
						{
							if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
							pImgScrnView2->BorderRect(RectBlob, F_BROWN);
							
							continue;
						}
						
						pImgScrnView2->BorderRect(RectBlob, F_RED);

						if(theApp.MarkPkg.RotateImage != 0)
						{
							OCRFindRect.left	= m_InfoOCR[i].Rect.left -8;
							OCRFindRect.right	= m_InfoOCR[i].Rect.right +8;
							OCRFindRect.top		= m_InfoOCR[i].Rect.top -8;
							OCRFindRect.bottom	= m_InfoOCR[i].Rect.bottom +8;
						}
						else
						{
							OCRFindRect.left	= m_eOcr.CharGetTotalOrgX(0);
							OCRFindRect.right	= OCRFindRect.left + m_eOcr.CharGetWidth(0);
							OCRFindRect.top		= m_eOcr.CharGetTotalOrgY(0);
							OCRFindRect.bottom	= OCRFindRect.top + m_eOcr.CharGetHeight(0);
						}
						
						if( (OCRFindRect.left > 0 ) && (OCRFindRect.right < pImgInfo->ImgSizeX-1) 
							&& (OCRFindRect.top > 0 ) && (OCRFindRect.bottom < pImgInfo->ImgSizeY-30) )
						{
			
							memset(chChar, 0x00, sizeof(chChar));	
							sprintf_s(chChar, "%c", pBuf[0]);	

							if( theApp.MarkPkg.RotateImage == 90 || theApp.MarkPkg.RotateImage == 270 )
								pImgScrnView2->TextOut( (short)OCRFindRect.left-20, (short)OCRFindRect.top, chChar, F_LIGHTRED, F_LIGHTRED, 6);
							else
								pImgScrnView2->TextOut( (short)OCRFindRect.left, (short)(OCRFindRect.top-15), chChar, F_LIGHTRED, F_LIGHTRED, 6);
						}
						
					}
				}
			}
		}
	
		if( nErrorCnt == 0 )
			bRetVal = TRUE;
		else
			bRetVal = FALSE;
		
	}

	ResVal.SetData(1, ResVal._lSave);
	return bRetVal;
}


BOOL COcr::Initialize()
{
	memset(m_InfoOCR, 0x00, sizeof(INFO_OCR)*MAX_OCR_NUM);

	return TRUE;
}

BOOL COcr::INS_LoadFont()
{

	CString strLoadFontName;
	CString strNowFileName;
	//	strLoadFontName =pFrame1->FileManager.GetNowFileName();
	for(int i = 0;i<100;i++)
	{
		if(pFrame1->LanInface.JobNo == i)
		{
			strNowFileName.Format("C:\\HitvWork\\OCRFont\\%d.ocr",pFrame1->LanInface.JobNo);
			
			break;
		}
	}
	m_eOcr.LoadFont(strNowFileName);
	
	if(EFailure())
	{
		AfxMessageBox( "FAILED LOADING OCR Font.", MB_OK|MB_ICONSTOP );
	}
	return true;
}

void COcr::MakeOcrGroupOutter(RECT rcRect)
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

RECT COcr::GetOcrGroupOutter()
{
	return m_rcOcrGroupOutter;
}

BOOL COcr::InspMarkOCR(CRect RectOCR, char* pBuf, int n)
{
	ApplyParam_MarkOCR();
	EImageBW8& Src = pFrame1->EFind.m_Image[0];
	EImageBW8 ERotateImg;
	if( theApp.MarkPkg.nMarkRotate == 90 )
	{	
		// Rotate
		ERotateImg.SetSize(IMAGE_Y_SIZE1, IMAGE_X_SIZE1);
		ImgScaleRotate(&Src, IMAGE_X_SIZE1/2.f, IMAGE_X_SIZE1/2.f, IMAGE_X_SIZE1/2.f, IMAGE_X_SIZE1/2.f, 1.000f, 1.000f, 90.000f, &ERotateImg, 0);
	}
	else if( theApp.MarkPkg.nMarkRotate == 180 )
	{
		// Rotate
		ERotateImg.SetSize(IMAGE_X_SIZE1, IMAGE_Y_SIZE1);
		ImgScaleRotate(&Src, IMAGE_X_SIZE1/2.f, IMAGE_Y_SIZE1/2.f, IMAGE_X_SIZE1/2.f, IMAGE_Y_SIZE1/2.f, 1.000f, 1.000f, 180.000f, &ERotateImg, 0);
	}
	else if( theApp.MarkPkg.nMarkRotate == 270 )
	{
		// Rotate
		ERotateImg.SetSize(IMAGE_Y_SIZE1, IMAGE_X_SIZE1);
		ImgScaleRotate(&Src, IMAGE_X_SIZE1/2.f, IMAGE_X_SIZE1/2.f, IMAGE_X_SIZE1/2.f, IMAGE_X_SIZE1/2.f, 1.000f, 1.000f, 270.000f, &ERotateImg, 0);
	}

	//ERotateImg.Save( _T("D:\\2.bmp" ) );
	//EROIBW8 ROI(&Src, RectOCR.left, RectOCR.top,
	//	RectOCR.Width(), RectOCR.Height());		
	EROIBW8 ROI;
	if( theApp.MarkPkg.nMarkRotate != 0 )
		ROI.Attach(&ERotateImg);
	else
		ROI.Attach(&Src);

	ROI.SetPlacement( RectOCR.left, RectOCR.top, RectOCR.Width(), RectOCR.Height() );
	UINT32 un32Threshold = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD);	
	m_markOcr.SetThreshold(un32Threshold);

	//char chartemp[n];

	// 	if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE)
	// 	pImgScrnView1->BorderRect(RectOCR, F_YELLOW);

	//EROIBW8 ROIBlob(&Src, RectOCR.left, RectOCR.top, RectOCR.Width(), RectOCR.Height());	

	m_markOcr.Recognize(&ROI, n, OCR_ALL_CLASSES, pBuf);
	//pImgScrnView1->TextOut( RectOCR.left, RectOCR.top+50, chartemp, F_LIGHTGREEN, F_LIGHTGREEN, 6);

	CRect CharRect[30];

	for(int i=0; i<n; i++)
	{
		CharRect[i].left = RectOCR.left + m_markOcr.CharGetOrgX(i);
		CharRect[i].top = RectOCR.top + m_markOcr.CharGetOrgY(i);
		CharRect[i].right = RectOCR.left + m_markOcr.CharGetOrgX(i) + (m_markOcr.CharGetWidth(i));
		CharRect[i].bottom = RectOCR.top + m_markOcr.CharGetOrgY(i) + (m_markOcr.CharGetHeight(i));

		if( theApp.MarkPkg.nMarkRotate == 90 )
		{
			int nWidth = CharRect[i].Width();			
			int nHeight = CharRect[i].Height();

			// Swap (UmEung)
			int nTemp = CharRect[i].top;
			CharRect[i].top = CharRect[i].left;
			CharRect[i].left = IMAGE_X_SIZE1-CharRect[i].bottom;
			CharRect[i].bottom = CharRect[i].top+nWidth;		
			CharRect[i].right = CharRect[i].left+nHeight;
		}
		else if( theApp.MarkPkg.nMarkRotate == 180 )
		{
			int nWidth = CharRect[i].Width();            
			int nHeight = CharRect[i].Height();

			//// bVerticalMark -> nMarkRotate(0,90,180,270) :: 251027 kms
			// Swap
			CharRect[i].left = IMAGE_X_SIZE1 - CharRect[i].right;
			CharRect[i].top = IMAGE_Y_SIZE1 - CharRect[i].bottom;
			CharRect[i].bottom = CharRect[i].top + nHeight;     
			CharRect[i].right = CharRect[i].left + nWidth;   
		}
		else if( theApp.MarkPkg.nMarkRotate == 270 )
		{
			int nWidth = CharRect[i].Width();         
			int nHeight = CharRect[i].Height();

			//// bVerticalMark -> nMarkRotate(0,90,180,270) :: 251027 kms
			// Swap
			int nTemp = CharRect[i].top; 
			CharRect[i].top = IMAGE_Y_SIZE1 - CharRect[i].right; 
			CharRect[i].left = nTemp; 
			CharRect[i].bottom = CharRect[i].top + nWidth;   
			CharRect[i].right = CharRect[i].left + nHeight;
		}

		if( CharRect[i].left <= 0 || CharRect[i].left >= IMAGE_X_SIZE1 || CharRect[i].right <= 0 || CharRect[i].top >= IMAGE_X_SIZE1
			|| CharRect[i].top <= 0 || CharRect[i].top >= IMAGE_Y_SIZE1 || CharRect[i].bottom <= 0 || CharRect[i].bottom >= IMAGE_Y_SIZE1)
			return FALSE;

		if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
		{
			if( (pFrame1->MarkProc.bWMflag == TRUE) || (pFrame1->MarkProc.bWMflag2 == TRUE) ||
				(pFrame1->MarkProc.bWRflag == TRUE) || (pFrame1->MarkProc.bWRflag2 == TRUE) || (pFrame1->MarkProc.bRWRflag == TRUE))
			{
				if(theApp.MarkPkg.bChkMarkOCRDownChar == FALSE)
				{
					if( (i == theApp.MarkPkg.nMarkLineOCRNum) )
						continue;
				}
				if(theApp.MarkPkg.bChkMarkOCRDownChar == TRUE)
				{
					if( pFrame1->MarkProc.bRWRflag == TRUE )
					{
						if( (i == theApp.MarkPkg.nMarkLineOCRNum) )
							continue;
					}
					if( (i == theApp.MarkPkg.nMarkLineOCRNum+1) )
						continue;
				}
			}
			pImgScrnView1->BorderRect(CharRect[i], F_YELLOW);
			pImgScrnView1->TextOut((short)CharRect[i].left , (short)(CharRect[i].top - m_markOcr.CharGetHeight(i)/3), pBuf[i], F_LIGHTGREEN,F_LIGHTGREEN, 10);
			if( pFrame1->TeachProc.bMarkOCRTeach )
			{
				pFrame1->MarkProc.bWMflag  = FALSE;
				pFrame1->MarkProc.bWRflag  = FALSE;
				pFrame1->MarkProc.bWMflag2 = FALSE;
				pFrame1->MarkProc.bWRflag2 = FALSE;
				pFrame1->MarkProc.bRWRflag = FALSE;
			}

		}
	}


	return TRUE;

}