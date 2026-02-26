#pragma once
#include "afxwin.h"
#include "xFrameGrabberSentechUSB.h"
#include "VisionDevices.h"
//#include "Control\UIExt\xSingletoneObject.h"
enum GrabStatus {	
	GrabStatusIdle = 0,
	GrabStatusGrab, 
	GrabStatusLive,
	GrabStatusAutoRun };
class CGigeCam :
	public CWnd ,public IDeviceNotify
{
public:
	CGigeCam(void);
	~CGigeCam(void);
public:
	CFgStGigE0 m_FgGige1;
//	CFgStGigE1 m_FgGige2;
	GrabStatus	m_GrabStatus[2];// 카메라 상태
	BOOL		m_bIsCameraConnected[2];// (논리적으로) 카메라 연결 여부(플래그)
	int nPreCam;
	int nFinCam;
public:
	BOOL		init();
	virtual void OnGrabFinish0( UINT nWidth, UINT nHeight, int nChannel, void* pBuffer ) override;
	virtual void OnGrabFinish1( UINT nWidth, UINT nHeight, int nChannel, void* pBuffer ) override;

	BOOL bStop;


	// 시리얼 장치 접속 해제 이벤트
//	virtual void OnDisconnectSerialDevice( SerialDevice device, DWORD dwError) override;
	BOOL Grab(int CN);
	BOOL Live(int CN);
	BOOL Idle(int CN);
	BOOL Close(int CN = 0);
	
};

