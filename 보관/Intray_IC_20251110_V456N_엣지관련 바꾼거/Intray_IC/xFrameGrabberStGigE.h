//#pragma once
//
//#include "xFrameGrabber.h"
//
//#include <XUtil/xThread.h>
//#include <XUtil/xEvent.h>
//#include <XUtil/xCriticalSection.h>
//
//#ifdef _WIN64
//#define _PT_64_
//#endif
//
////#include <PvDeviceFinderWnd.h>
////#include <PvDevice.h>
////#include <PvGenParameter.h>
////#include <PvBuffer.h>
////#include <PvStream.h>
////#include <PvPipeline.h>
////#include <PvSystem.h>
//
//namespace VisionDevice0 {
//
//	class CxFrameGrabberStGigE : public CxFrameGrabber
//	{
//	private:
//		// No copies do not implement
//		CxFrameGrabberStGigE(const CxFrameGrabberStGigE &rhs);
//		CxFrameGrabberStGigE &operator=(const CxFrameGrabberStGigE &rhs);
//
//	protected:
//		class CBufferAcquisitionThread : protected CxThread
//		{
//		private:
//			virtual int Run() override;
//			CxFrameGrabberStGigE* m_pGrabber;
//			/*CxEvent		m_evtStart;
//			CxEvent		m_evtStarted;
//			CxEvent		m_evtStop;
//			CxEvent		m_evtStopped;
//			CxEvent		m_evtTerminate;*/
//		public:
//			void InitiateShutdown();
//			void WaitForShutdownToComplete();
//
//			void BeginThread();
//
//			BOOL Start();
//			BOOL Stop();
//
//			CBufferAcquisitionThread(CxFrameGrabberStGigE* pGrabber) : 
//				m_pGrabber(pGrabber)/*,
//				m_evtStart(NULL, TRUE, FALSE),
//				m_evtStarted(NULL, TRUE, FALSE),
//				m_evtStop(NULL, TRUE, FALSE),
//				m_evtStopped(NULL, TRUE, FALSE),
//				m_evtTerminate(NULL, TRUE, FALSE)*/
//			{}
//			virtual ~CBufferAcquisitionThread() {}
//		};
////		BOOL				m_bIsLive;
//	//	PvDeviceInfo*		m_pDeviceInfo;
//		//PvDevice			m_Device;
//		//PvStream			m_Stream;
//		//PvPipeline			m_Pipeline;
//
//		int		m_nChannelCount;
//		int		m_nDepth;
//		UINT	m_nWidth;
//		UINT	m_nHeight;
//
//		CBufferAcquisitionThread m_BufferAcqThread;
//
//		virtual void OnGrabFinish( UINT nWidth, UINT nHeight, int nChannel, int nDepth, void * pBuffer );
//
//		BOOL NegotiatePacketSize();
//	public:
//
//	//	BOOL IsLive() const { return m_bIsLive; }
//
//		BOOL Open( LPCTSTR lpszModelName );
//		BOOL IsOpen();
//		BOOL Close();
//		BOOL Grab();
//		BOOL Live();
//		void Idle();
//
//		void TriggerReady();
//
//		//Seup the trigger mode
//		BOOL SetTriggerMode( BOOL bTriggerMode );		//bTriggerMode:  TRUE: Trigger mode  FALSE: Free run mode
//		BOOL SetTriggerSource( int iTriggerSource );	//iTriggerSource:  0: Software  1: Hardware
//
//		static void EnumerateCameras( CStringArray& cameras );
//
//	public:
//		CxFrameGrabberStGigE(void);
//		virtual ~CxFrameGrabberStGigE(void);
//	};
//
//} // VisionDevice