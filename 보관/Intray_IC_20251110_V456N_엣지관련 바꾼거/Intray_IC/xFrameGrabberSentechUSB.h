#pragma once
#include "xFrameGrabber.h"
//#include <StTrgApi.h>
#include <StApi_TL.h>
#include <StApi_IP.h>
#include <StApi_GUI.h>

using namespace StApi;

namespace VisionDevice
{
class CFrameGrabberSentech : public CxFrameGrabber
{
private:
	// No copies do not implement
	CFrameGrabberSentech(const CFrameGrabberSentech &rhs);
	//CFrameGrabberSentech &operator=(const CFrameGrabberSentech &rhs);

public:
	CFrameGrabberSentech(void);
	virtual ~CFrameGrabberSentech(void);

protected:
	HANDLE m_hCamera[2];

	BOOL m_bLive[2];
	BOOL m_bOpen[2];

	UINT m_nSizeX[2];
	UINT m_nSizeY[2];

	CString FindSerialNo( TCHAR szCameraID[MAX_PATH] );
	BOOL FindCameraIndex( CString strSerialNo, OUT UINT& nIndex );
	BOOL SetEndCallback( UINT nIndex );

	

	CIStDevicePtr m_pIStDevice[4];
	CString strCamName[4];
	StApi::CIStDataStreamPtr m_pIStDataStream[4];
	IStDeviceReleasable *m_pIStDeviceReleasable;
	CStApiAutoInit	m_objStApiAutoInit;
	StApi::CIStSystemPtrArray m_objIStSystemPtrList;
public:
	BOOL Open(UINT nIndex);
	BOOL IsOpen( UINT nIndex ){ return m_bOpen[nIndex]; }
	void Close( UINT nIndex );
	BOOL Grab( UINT nIndex );
	BOOL Live( UINT nIndex );
	BOOL Idle( UINT nIndex );
	BOOL IsLive( UINT nIndex ){ return m_bLive[nIndex]; }
	BOOL GrabChange(BOOL bUseSoft,int nIndex);
	UINT GetSizeX( UINT nIndex ){ return m_nSizeX[nIndex]; }
	UINT GetSizeY( UINT nIndex ){ return m_nSizeY[nIndex]; }

	virtual void OnGrabFinish0( UINT nWidth, UINT nHeight, int nChannel, void* pBuffer );
	virtual void OnGrabFinish1( UINT nWidth, UINT nHeight, int nChannel, void* pBuffer );

	static void CALLBACK OnStCallbackCFunction(StApi::IStCallbackParamBase *pIStCallbackParamBase, void * pvContext)
	{
		

		StApi::IStCallbackParamGenTLEventNewBuffer *pIStCallbackParamGenTLEventNewBuffer = dynamic_cast<StApi::IStCallbackParamGenTLEventNewBuffer*>(pIStCallbackParamBase);
		StApi::IStDataStream *pIStDataStream = pIStCallbackParamGenTLEventNewBuffer->GetIStDataStream();
		StApi::CIStStreamBufferPtr pIStStreamBuffer(pIStDataStream->RetrieveBuffer(0));
		if (pIStStreamBuffer->GetIStStreamBufferInfo()->IsImagePresent())
		{
			try
			{
				StApi::IStImage *pIStImage = pIStStreamBuffer->GetIStImage();
				int nWidth=(int)pIStImage->GetImageWidth();
				int nHeight = (int)pIStImage->GetImageHeight();
				//pIStImage->GetImageBuffer();
				
				((CFrameGrabberSentech*)pvContext)->OnGrabFinish0((UINT)pIStImage->GetImageWidth(), (UINT)pIStImage->GetImageHeight(), 0, pIStImage->GetImageBuffer());
			}
			catch (...)
			{
				;
			}
		}
	}
	static void CALLBACK OnStCallbackCFunction2(StApi::IStCallbackParamBase *pIStCallbackParamBase, void * pvContext)
	{


		StApi::IStCallbackParamGenTLEventNewBuffer *pIStCallbackParamGenTLEventNewBuffer = dynamic_cast<StApi::IStCallbackParamGenTLEventNewBuffer*>(pIStCallbackParamBase);
		StApi::IStDataStream *pIStDataStream = pIStCallbackParamGenTLEventNewBuffer->GetIStDataStream();
		StApi::CIStStreamBufferPtr pIStStreamBuffer(pIStDataStream->RetrieveBuffer(0));
		if (pIStStreamBuffer->GetIStStreamBufferInfo()->IsImagePresent())
		{
			try
			{
				StApi::IStImage *pIStImage = pIStStreamBuffer->GetIStImage();
				int nWidth = (int)pIStImage->GetImageWidth();
				int nHeight = (int)pIStImage->GetImageHeight();
				//pIStImage->GetImageBuffer();
				((CFrameGrabberSentech*)pvContext)->OnGrabFinish1((UINT)pIStImage->GetImageWidth(), (UINT)pIStImage->GetImageHeight(), 1, pIStImage->GetImageBuffer());
			}
			catch (...)
			{
				;
			}
		}
	}

	//
	//static void CALLBACK StaticTransferEndCallback(HANDLE hCamera, DWORD dwFrameNo, DWORD dwWidth, DWORD dwHeight, WORD wColorArray, PBYTE pbyteRaw, PVOID pvContext)
	//{
	//	((CFrameGrabberSentech*)pvContext)->OnGrabFinish((UINT)dwWidth, (UINT)dwHeight, 0, pbyteRaw);
	//};
	//static void CALLBACK StaticTransferEndCallback1(HANDLE hCamera, DWORD dwFrameNo, DWORD dwWidth, DWORD dwHeight, WORD wColorArray, PBYTE pbyteRaw, PVOID pvContext)
	//{
	//	((CFrameGrabberSentech*)pvContext)->OnGrabFinish((UINT)dwWidth, (UINT)dwHeight, 1, pbyteRaw);
	//};
	//static void CALLBACK StaticTransferEndCallback2(HANDLE hCamera, DWORD dwFrameNo, DWORD dwWidth, DWORD dwHeight, WORD wColorArray, PBYTE pbyteRaw, PVOID pvContext)
	//{
	//	((CFrameGrabberSentech*)pvContext)->OnGrabFinish((UINT)dwWidth, (UINT)dwHeight, 2, pbyteRaw);
	//};
	//static void CALLBACK StaticTransferEndCallback3(HANDLE hCamera, DWORD dwFrameNo, DWORD dwWidth, DWORD dwHeight, WORD wColorArray, PBYTE pbyteRaw, PVOID pvContext)
	//{
	//	((CFrameGrabberSentech*)pvContext)->OnGrabFinish((UINT)dwWidth, (UINT)dwHeight, 3, pbyteRaw);
	//};
	//static void CALLBACK StaticTransferEndCallback4(HANDLE hCamera, DWORD dwFrameNo, DWORD dwWidth, DWORD dwHeight, WORD wColorArray, PBYTE pbyteRaw, PVOID pvContext)
	//{
	//	((CFrameGrabberSentech*)pvContext)->OnGrabFinish((UINT)dwWidth, (UINT)dwHeight, 4, pbyteRaw);
	//};
	//static void CALLBACK StaticTransferEndCallback5(HANDLE hCamera, DWORD dwFrameNo, DWORD dwWidth, DWORD dwHeight, WORD wColorArray, PBYTE pbyteRaw, PVOID pvContext)
	//{
	//	((CFrameGrabberSentech*)pvContext)->OnGrabFinish((UINT)dwWidth, (UINT)dwHeight, 5, pbyteRaw);
	//};
	//static void CALLBACK StaticTransferEndCallback6(HANDLE hCamera, DWORD dwFrameNo, DWORD dwWidth, DWORD dwHeight, WORD wColorArray, PBYTE pbyteRaw, PVOID pvContext)
	//{
	//	((CFrameGrabberSentech*)pvContext)->OnGrabFinish((UINT)dwWidth, (UINT)dwHeight, 6, pbyteRaw);
	//};
	//static void CALLBACK StaticTransferEndCallback7(HANDLE hCamera, DWORD dwFrameNo, DWORD dwWidth, DWORD dwHeight, WORD wColorArray, PBYTE pbyteRaw, PVOID pvContext)
	//{
	//	((CFrameGrabberSentech*)pvContext)->OnGrabFinish((UINT)dwWidth, (UINT)dwHeight, 7, pbyteRaw);
	//};
};
}
