#include "stdafx.h"
#include "GigeCam.h"
#include "hits.h"
 


CGigeCam::CGigeCam(void):
	m_FgGige1(this)
//  m_FgGige2(this)
{
	bStop = FALSE;
	nPreCam = 1;
	nFinCam = 0;
}


CGigeCam::~CGigeCam(void)
{
	//m_FgGige1.Close(0);
	//m_FgGige1.Close(1);
	//m_FgGige2.Close();
}

BOOL CGigeCam::init()
{
// 	CString strMsg;
// 	m_FgGige1.Close(0);
// 	m_FgGige1.Open(0);
// 	if(m_FgGige1.IsOpen(0))
// 		strMsg.Format(_T("StGigE Cam0 : Open... OK"));
// 	else
// 		strMsg.Format(_T("StGigE Cam0 : Open... FAIL"));
// 
// 	pFrame1->WriteLog(strMsg);
// 
// 	m_FgGige1.Close(1);
// 	m_FgGige1.Open(1);
// 	if(m_FgGige1.IsOpen(1))
// 		strMsg.Format(_T("StGigE Cam1 : Open... OK"));
// 	else
// 		strMsg.Format(_T("StGigE Cam1 : Open... FAIL"));
// 
// 	pFrame1->WriteLog(strMsg);

	return TRUE;
}

BOOL CGigeCam::Grab(int CN)
{
	if(CN == 0)
	{
		pFrame1->WriteLog(_T("Grab0 Start"));
		m_FgGige1.Grab(nFinCam);

	}
	else if(CN ==1)
	{
		pFrame1->WriteLog(_T("Grab1 Start"));
		m_FgGige1.Grab(nPreCam);
	}
	return TRUE;
}

BOOL CGigeCam::Live(int CN)
{
	if(CN == 0)
	{
		pFrame1->WriteLog(_T("Grab0 Start"));
		m_FgGige1.Live(nFinCam);

	}
	else if(CN ==1)
	{
		pFrame1->WriteLog(_T("Grab1 Start"));
		m_FgGige1.Live(nPreCam);
	}
	return TRUE;
}

BOOL CGigeCam::Idle(int CN)
{
	if(CN == 0)
	{
		pFrame1->WriteLog(_T("Grab0 Start"));
		m_FgGige1.Idle(nFinCam);

	}
	else if(CN ==1)
	{
		pFrame1->WriteLog(_T("Grab1 Start"));
		m_FgGige1.Idle(nPreCam);
	}
	return TRUE;
}


void CGigeCam::OnGrabFinish0( UINT nWidth, UINT nHeight, int nChannel, void* pBuffer )
{
	//Fin 함수 호출
	if(nFinCam == 0)
	{
		//pFrame1->WriteLog(_T("Grab0 CallBack"));
		//byte* pDstBuf = pFrame1->MBoard.InspImg1;
		//memcpy( pDstBuf, (byte*)pBuffer, (size_t)IMAGE_X_SIZE1*IMAGE_Y_SIZE1 );
		//pImgScrnView1->ImageUpdate();
//		BOOL bGrab = pFrame1->MBoard.ProcessofMatrox1(pBuffer);
//		if( bGrab && (pFrame1->MBoard.Insp1.GetOperationMode() != LIVEMODE) )
			pFrame1->PostMessage( USER_MESSAGE, MARK, 0 );	// LJW : if bGrab is TRUE then Grab Again by postMessage to MainFrm
		
		if(pFrame1->MBoard.Insp1.GetOperationMode() == LIVEMODE)
			pImgScrnView1->ImageUpdate();	// DK
//		pImgScrnView1->Invalidate(false);
		
		pFrame1->FinLiveIs = FALSE;

		return;
	}
	//Pre 함수 호출
	else if(nPreCam == 0)
	{
		//pFrame1->WriteLog(_T("Grab0 CallBack"));
//		byte* pDstBuf = pFrame1->Board.InspImg2;
//		memcpy( pDstBuf, (byte*)pBuffer, (size_t)IMAGE_X_SIZE2*IMAGE_Y_SIZE2 );
//		pImgScrnView2->ImageUpdate();
//		BOOL bGrab = pFrame1->MBoard.ProcessofMatrox2(pBuffer);
//		if( bGrab && (pFrame1->MBoard.Insp2.GetOperationMode() != LIVEMODE) )
			pFrame1->PostMessage( USER_MESSAGE, INLET, 0 );
		if(pFrame1->MBoard.Insp2.GetOperationMode() == LIVEMODE)
			pImgScrnView2->ImageUpdate();	// DK
//		pImgScrnView2->Invalidate(false);

		pFrame1->PreLiveIs = FALSE;

		return;
	}
}


void CGigeCam::OnGrabFinish1( UINT nWidth, UINT nHeight, int nChannel, void* pBuffer )
{
	//Fin 함수 호출
	if(nFinCam == 1)
	{
		//pFrame1->WriteLog(_T("Grab1 CallBack"));
		//byte* pDstBuf = pFrame1->MBoard.InspImg1;
		//memcpy( pDstBuf, (byte*)pBuffer, (size_t)IMAGE_X_SIZE1*IMAGE_Y_SIZE1 );
		//pImgScrnView1->ImageUpdate();
//		BOOL bGrab = pFrame1->MBoard.ProcessofMatrox1(pBuffer);
//		if(bGrab && ( pFrame1->MBoard.Insp1.GetOperationMode() != LIVEMODE ))
			pFrame1->PostMessage( USER_MESSAGE, MARK, 0 );  

		if(pFrame1->MBoard.Insp1.GetOperationMode() == LIVEMODE)
			pImgScrnView1->ImageUpdate();	// DK
//		pImgScrnView1->Invalidate(false);

		pFrame1->FinLiveIs = FALSE;

		return;
	}
	//Pre 함수 호출
	else if(nPreCam == 1)
	{
		//pFrame1->WriteLog(_T("Grab1 CallBack"));
//		byte* pDstBuf = pFrame1->Board.InspImg2;
//		memcpy( pDstBuf, (byte*)pBuffer, (size_t)IMAGE_X_SIZE2*IMAGE_Y_SIZE2 );
//		pImgScrnView2->ImageUpdate();
//		BOOL bGrab = pFrame1->MBoard.ProcessofMatrox2(pBuffer);
//		if(bGrab && ( pFrame1->MBoard.Insp2.GetOperationMode() != LIVEMODE ))
			pFrame1->PostMessage( USER_MESSAGE, INLET, 0 );
		if(pFrame1->MBoard.Insp2.GetOperationMode() == LIVEMODE)
			pImgScrnView2->ImageUpdate();	// DK
//		pImgScrnView2->Invalidate(false);

		pFrame1->PreLiveIs = FALSE;

		return;
	}
}

BOOL CGigeCam::Close(int CN)
{
	m_FgGige1.Close(0);	
	m_FgGige1.Close(1);

	return TRUE;
}