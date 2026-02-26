#include "stdafx.h"

#include "xFrameGrabberSentechUSB.h"

#include <XUtil/xUtils.h>

#include "hits.h"


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

using namespace VisionDevice;

CFrameGrabberSentech::CFrameGrabberSentech(void) 
{
	for( int i=0; i<2; ++i )
	{
		m_bOpen[i] = FALSE;
		m_bLive[i] = FALSE;

		m_nSizeX[i] = 0;
		m_nSizeY[i] = 0;
	}
	m_pIStDeviceReleasable = NULL;
}

CFrameGrabberSentech::~CFrameGrabberSentech(void)
{	

	//for( int i=0; i<CameraTypeAreaMax; ++i )
	//{
	//	
	//	if( IsOpen(i) )
	//	{
	//		StTrg_StopTransfer(m_hCamera[i]);
	//		Close(i);
	//	}
	//}
}

//const uint64_t nCountOfImagesToGrab = 10;
//BOOL CFrameGrabberSentech::Open(UINT nInIndex)
//{
//	BOOL bReval = FALSE;
//	try
//	{		
//		// Initialize StApi before using.
//		CStApiAutoInit objStApiAutoInit;
//
//		// Create a system object for device scan and connection.
//		CIStSystemPtr pIStSystem(CreateIStSystem());
//
//		// Create a camera device list object to store all the cameras.
//		CIStDevicePtrArray pIStDeviceList;
//
//		// Create a DataStream list object to store all the data stream object related to the cameras.
//		CIStDataStreamPtrArray pIStDataStreamList;
//
//		// Here we try to connect to all possible device with a do-while loop.
//		for (;;)
//		{
//			IStDeviceReleasable *pIStDeviceReleasable = NULL;
//
//			try
//			{
//				// Create a camera device object and connect to first detected device.
//				pIStDeviceReleasable = pIStSystem->CreateFirstIStDevice();
//			}
//			catch (...)
//			{
//				if (pIStDeviceList.GetSize() == 0)
//				{
//					throw;
//				}
//				else
//				{
//					break;
//				}
//			}
//
//			// Add the camera into device object list for later usage.
//			pIStDeviceList.Register(pIStDeviceReleasable);
//
//			// Create a DataStream object for handling image stream data then add into DataStream list for later usage.
//			pIStDataStreamList.Register(pIStDeviceReleasable->CreateIStDataStream(0));
//		}
//
//		// Start the image acquisition of the host side.
//		pIStDataStreamList.StartAcquisition(nCountOfImagesToGrab);
//
//		// Start the image acquisition of the camera side.
//		pIStDeviceList.AcquisitionStart();
//
//
//		// A while loop for acquiring data and checking status. 
//		// Here we use DataStream list function to check if any cameras in the list is on grabbing.
//		while (pIStDataStreamList.IsGrabbingAny())
//		{
//			// Retrieve data buffer pointer of image data from any camera with a timeout of 5000ms.
//			CIStStreamBufferPtr pIStStreamBuffer(pIStDataStreamList.RetrieveBuffer(5000));
//
//			// Check if the acquired data contains image data.
//			if (pIStStreamBuffer->GetIStStreamBufferInfo()->IsImagePresent())
//			{
//				bReval = TRUE;
//			}
//			else
//			{
//				bReval = FALSE;
//			}
//		}
//
//		// Stop the image acquisition of the camera side.
//		pIStDeviceList.AcquisitionStop();
//
//		// Stop the image acquisition of the host side.
//		pIStDataStreamList.StopAcquisition();
//	}
//    catch (const GenICam::GenericException &e)
//    {
//		CString str = (CString)e.GetDescription();
//		// If any exception occurred, display the description of the error here.
//		//cerr << endl << "An exception occurred." << endl << e.GetDescription() << endl;
//		m_bOpen[nInIndex] = FALSE;
//    }
//	bReval = TRUE;
//	return bReval;
//}

BOOL CFrameGrabberSentech::Open(UINT nInIndex)
{
	BOOL bReval = FALSE;
	try
	{		
		//SetRegistryKey(_T("StApi"));
		const uint32_t nCount = StSystemVendor_Count;
		//const uint32_t nCount = 1;	//Default only
		//const uint32_t nCount = 2;	//Default + Euresys
		for (uint32_t i = StSystemVendor_Default; i < nCount; ++i)
		{
			EStSystemVendor_t eStSystemVendor = (EStSystemVendor_t)i;
			try
			{
				// Create a system object, to get the IStSystemReleasable interface pointer.
				// After the system object is no longer needed, call the IStSystemReleasable::Release(), please discard the system object.
				m_objIStSystemPtrList.Register(CreateIStSystem(eStSystemVendor, StInterfaceType_All));
			}
			catch (const GenICam::GenericException &e)
			{
				if (eStSystemVendor == StSystemVendor_Default)
				{
					e.GetDescription();
				}
			}
		}
		
		IStSystem *pIStSystem = m_objIStSystemPtrList[0];

		IStInterface *pIStInterface = pIStSystem->GetIStInterface(0);
		//pIStInterface->StartEventAcquisitionThread();
		CString strData;
		CString strData2;
		
//	strData = (CString)pIStInterface->GetIStDeviceInfo(0)->GetSerialNumber();

		//CIStSystemPtr pIStSystem(CreateIStSystem());
		m_pIStDevice[nInIndex] = pIStSystem->CreateFirstIStDevice();
	
		strData = strCamName[nInIndex] = (CString)m_pIStDevice[nInIndex]->GetIStDeviceInfo()->GetSerialNumber();

		CString str;
		str =  theApp.MarkPkg.CamSerial1+_T(" ") + theApp.MarkPkg.CamSerial2 +_T(" ")+ strData;

		pFrame1->WriteLog(str);


		if(strData == theApp.MarkPkg.CamSerial1)
		{
			pFrame1->GigeCam.nFinCam = nInIndex;
			pFrame1->WriteLog(_T("Fin Cam Connection"));
		}
		if(strData == theApp.MarkPkg.CamSerial2)
		{
			pFrame1->GigeCam.nPreCam = nInIndex;
			pFrame1->WriteLog(_T("Pre Cam Connection"));
		}
		//m_pIStDevice.Reset(pIStSystem->CreateFirstIStDevice());

		//for (int i = 0; i < 4; i++)
		//{
		//	if (strCamName[nInIndex] == m_stCamData->SN[i])
		//	{
		//		m_stCamData->nRealIndex[i] = nInIndex;// m_stCamData.nViewIndex;
		//		
		//		break;
		//		//
		//		
		//	}
		//}
		

		/*if (m_pIStDevice->GetRemoteIStPort()->GetIStPortInfo()->IsAccessWrite())
		{
			m_pIStDevice->StartEventAcquisitionThread();
		}*/

		




		m_pIStDataStream[nInIndex] = m_pIStDevice[nInIndex]->CreateIStDataStream(0);
		if (m_pIStDataStream[nInIndex] != NULL)
		{
			//Register callback function to receive images.
			if(nInIndex ==0)
				RegisterCallback(m_pIStDataStream[nInIndex], &OnStCallbackCFunction, (void*)this);
			else
				RegisterCallback(m_pIStDataStream[nInIndex], &OnStCallbackCFunction2, (void*)this);
		}
		/*m_pIStDevice->AcquisitionStop();
		m_pIStDataStream->StopAcquisition();

		m_pIStDataStream->StartAcquisition();
		m_pIStDevice->AcquisitionStart();*/
		m_bOpen[nInIndex] = TRUE;

		


	}
    catch (const GenICam::GenericException &e)
    {
		CString str = (CString)e.GetDescription();
		// If any exception occurred, display the description of the error here.
		//cerr << endl << "An exception occurred." << endl << e.GetDescription() << endl;
		m_bOpen[nInIndex] = FALSE;
    }
	bReval = TRUE;
	return bReval;
}

BOOL CFrameGrabberSentech::Live( UINT nIndex )
{	
	m_pIStDevice[nIndex]->AcquisitionStop();
	m_pIStDataStream[nIndex]->StopAcquisition();

	m_pIStDataStream[nIndex]->StartAcquisition();
	m_pIStDevice[nIndex]->AcquisitionStart();

	m_bLive[nIndex] = TRUE;

	return TRUE;
}
void CFrameGrabberSentech::Close( UINT nIndex )
{
	m_bOpen[nIndex] = FALSE;
	//m_pIStDevice[nIndex]->AcquisitionStop();
	//m_pIStDataStream[nIndex]->StopAcquisition();
	//Sleep(2000);
	m_pIStDataStream[nIndex].Reset(NULL);
	m_pIStDevice[nIndex].Reset(NULL);
	
	
	
}

BOOL CFrameGrabberSentech::Grab( UINT nIndex )
{	
	m_pIStDevice[nIndex]->AcquisitionStop();
	m_pIStDataStream[nIndex]->StopAcquisition();
	
	m_pIStDataStream[nIndex]->StartAcquisition(1);
	m_pIStDevice[nIndex]->AcquisitionStart();
	return TRUE;
}


BOOL CFrameGrabberSentech::Idle( UINT nIndex )
{
	if( !m_bLive[nIndex ] )
		return TRUE;
	m_pIStDevice[nIndex]->AcquisitionStop();
	m_pIStDataStream[nIndex]->StopAcquisition();


	m_bLive[nIndex] = FALSE;

	return TRUE;
}

void CFrameGrabberSentech::OnGrabFinish0( UINT nWidth, UINT nHeight, int nChannel, void* pBuffer )
{
		
	TRACE( _T("CxFrameGrabberEuresys::OnGrabFinish - Warning! Index: %dx%d, Channel=%d, Depth=%d, %p\n"), nWidth, nHeight, nChannel, pBuffer );
}
void CFrameGrabberSentech::OnGrabFinish1( UINT nWidth, UINT nHeight, int nChannel, void* pBuffer )
{

	TRACE( _T("CxFrameGrabberEuresys::OnGrabFinish - Warning! Index: %dx%d, Channel=%d, Depth=%d, %p\n"), nWidth, nHeight, nChannel, pBuffer );
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
CString CFrameGrabberSentech::FindSerialNo( TCHAR szCameraID[MAX_PATH] )
{
	CString strSerialNo = _T("");

	BOOL bSave = FALSE;
	for( int i=0; i<MAX_PATH; i++ )
	{
		// szCameraID = "STC-MBCM401U3V(16D8111)"
		// 16D8111 ÃßÃâ

		if( szCameraID[i] == ')' )
			break;

		if( bSave )
			strSerialNo += szCameraID[i];

		if( szCameraID[i] == '(' )
			bSave = TRUE;
	}

	return strSerialNo;
}

BOOL CFrameGrabberSentech::FindCameraIndex( CString strSerialNo, OUT UINT& nIndex )
{
	TCHAR szTemp[MAX_PATH];
	CString strKey, strPath;
	strPath = GetExecuteDirectory() + _T("\\Data\\SerialNo.ini");

// 	[SERIAL_NO]
// 	SN_0=16D8111
// 	SN_1=16D8112
// 	SN_2=16D8113
// 	SN_3=16D8114
// 	SN_4=16D8115
// 	SN_5=16D8116
// 	SN_6=16D8117
// 	SN_7=16D8118

	for(int i=0; i<2; ++i )
	{
		strKey.Format(_T("SN_%d"), i);	
		::GetPrivateProfileString( _T("SERIAL_NO"), strKey, _T(""), szTemp, MAX_PATH, strPath );

		if( strSerialNo == szTemp )
		{
			nIndex = i;
			return TRUE;
		}
	}

	return FALSE;
}

BOOL CFrameGrabberSentech::SetEndCallback( UINT nIndex )
{
	switch (nIndex)
	{
	case 0:
		//RegisterCallback(pIStDataStream, &OnStCallbackCFunction, (UserParam_t)NULL);

	default:
		break;
	}

/*
	switch( nIndex )
	{
	case 0:
		if( !StTrg_SetTransferEndCallback(m_hCamera[nIndex], CxFrameGrabberSentechUSB::StaticTransferEndCallback, this) )	
			return FALSE;
		break;
	case 1:
		if( !StTrg_SetTransferEndCallback(m_hCamera[nIndex], CxFrameGrabberSentechUSB::StaticTransferEndCallback1, this) )	
			return FALSE;
		break;
	case 2:
		if( !StTrg_SetTransferEndCallback(m_hCamera[nIndex], CxFrameGrabberSentechUSB::StaticTransferEndCallback2, this) )	
			return FALSE;
		break;
	case 3:
		if( !StTrg_SetTransferEndCallback(m_hCamera[nIndex], CxFrameGrabberSentechUSB::StaticTransferEndCallback3, this) )	
			return FALSE;
		break;
	case 4:
		if( !StTrg_SetTransferEndCallback(m_hCamera[nIndex], CxFrameGrabberSentechUSB::StaticTransferEndCallback4, this) )	
			return FALSE;
		break;
	case 5:
		if( !StTrg_SetTransferEndCallback(m_hCamera[nIndex], CxFrameGrabberSentechUSB::StaticTransferEndCallback5, this) )	
			return FALSE;
		break;
	case 6:
		if( !StTrg_SetTransferEndCallback(m_hCamera[nIndex], CxFrameGrabberSentechUSB::StaticTransferEndCallback6, this) )	
			return FALSE;
		break;
	case 7:
		if( !StTrg_SetTransferEndCallback(m_hCamera[nIndex], CxFrameGrabberSentechUSB::StaticTransferEndCallback7, this) )	
			return FALSE;
		break;
	default:
		return FALSE;
		break;
	}
*/
	return TRUE;
}
BOOL CFrameGrabberSentech::GrabChange(BOOL bUseSoft,int nIndex)
{
	if (!IsOpen(nIndex))
		return FALSE;

	
/*
	if(bUseSoft)
	{
		//StTrg_StopTransfer(m_hCamera[nIndex]);
		//Sleep(500);
		StTrg_SetTriggerMode2(m_hCamera[nIndex], (DWORD)0, (DWORD)0);
		//StTrg_SetTriggerSource(m_hCamera[nIndex],(DWORD)0,(DWORD)1);
		//Sleep(500);
		
		
	}
	else
	{
		//StTrg_StopTransfer(m_hCamera[nIndex]);
		//Sleep(500);
		StTrg_SetTriggerMode2(m_hCamera[nIndex],(DWORD)0, (DWORD)1);
		StTrg_SetTriggerSource(m_hCamera[nIndex],(DWORD)0,(DWORD)3);
		//Sleep(500);
		StTrg_StartTransfer(m_hCamera[nIndex]);
	}
*/
	return TRUE;
}