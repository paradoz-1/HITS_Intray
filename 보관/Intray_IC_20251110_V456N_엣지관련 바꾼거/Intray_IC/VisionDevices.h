#pragma once

#include "xFrameGrabberSentechUSB.h"

class IDeviceNotify
{
public:
	enum SerialDevice { SerialDeviceLedCtrl = 0 };		// 씨리얼 통신 하는 디바이스

	virtual void OnGrabFinish0( UINT nWidth, UINT nHeight, int nChannel, void* pBuffer ) = 0;
	virtual void OnGrabFinish1( UINT nWidth, UINT nHeight, int nChannel, void* pBuffer ) = 0;
};

class CFgStGigE0 : public VisionDevice::CFrameGrabberSentech
{
protected:
	IDeviceNotify* m_pNotify;
public:
	CFgStGigE0(IDeviceNotify* pNotify) : m_pNotify(pNotify) {}
	virtual ~CFgStGigE0() {}
	virtual void OnGrabFinish0( UINT nWidth, UINT nHeight, int nChannel, void* pBuffer ) override
	{
		ASSERT( m_pNotify );
		m_pNotify->OnGrabFinish0( nWidth, nHeight, nChannel, (BYTE*) pBuffer );
	}
	virtual void OnGrabFinish1( UINT nWidth, UINT nHeight, int nChannel, void* pBuffer ) override
	{
		ASSERT( m_pNotify );
		m_pNotify->OnGrabFinish1( nWidth, nHeight, nChannel, (BYTE*) pBuffer );
	}
};

class CFgStGigE1 : public VisionDevice::CFrameGrabberSentech
{
protected:
	IDeviceNotify* m_pNotify;
public:
	CFgStGigE1(IDeviceNotify* pNotify) : m_pNotify(pNotify) {}
	virtual ~CFgStGigE1() {}
	virtual void OnGrabFinish1( UINT nWidth, UINT nHeight, int nChannel, void* pBuffer ) override
	{
		ASSERT( m_pNotify );
		m_pNotify->OnGrabFinish1( nWidth, nHeight, nChannel, (BYTE*)pBuffer );
	}
};