#include "stdafx.h"
//#include "xFrameGrabberStGigE.h"
//#include <XImage/xImageObject.h>
//
//#ifdef _DEBUG
//#undef THIS_FILE
//static char THIS_FILE[]=__FILE__;
//#define new DEBUG_NEW
//#endif
//
//using namespace VisionDevice0;
//
//int CxFrameGrabberStGigE::CBufferAcquisitionThread::Run()
//{
//	return 0;
//}
////	//HANDLE hEvents[3] =
////	//{
////	//	m_evtTerminate.GetEvent(), 
////	//	m_evtStart.GetEvent(),
////	//	m_evtStop.GetEvent()
////	//};
////
////	int nEventIndex;
////	do
////	{
////		//nEventIndex = WaitForMultipleObjects(3, hEvents, FALSE, INFINITE);
////		//nEventIndex -= WAIT_OBJECT_0;
////		nEventIndex = 1;
////		switch (nEventIndex)
////		{
////		case 0:	// terminate
////			/*m_evtTerminate.Reset();*/
////			goto goto_Terminate;
////			break;
////		case 1:
////			if ( m_pGrabber->m_Device.IsConnected() )
////			{
////				PvBuffer *lBuffer = NULL;
////				PvResult  lOperationResult;
////				// Try retrieving a buffer, using default timeout
////				PvResult lResult = m_pGrabber->m_Pipeline.RetrieveNextBuffer( &lBuffer, 0xFFFFFFFF, &lOperationResult );
////				if ( lResult.IsOK() )
////				{
////					if ( lOperationResult.IsOK() && m_pGrabber->m_Pipeline.GetOutputQueueSize()<1 )
////					{
////						/*if (WaitForSingleObject( m_evtStarted.GetEvent(), 0 ) != WAIT_OBJECT_0)
////						{
////							TRACE( _T("CxFrameGrabberStGigE::CBufferAcquisitionThread: Started\n") );
////							m_evtStarted.Set();
////						}*/
////						BYTE* pBuffer = (unsigned char*)lBuffer->GetDataPointer();
////						m_pGrabber->OnGrabFinish(m_pGrabber->m_nWidth, m_pGrabber->m_nHeight, m_pGrabber->m_nChannelCount, m_pGrabber->m_nDepth, pBuffer);
////						if (!m_pGrabber->m_bIsLive)
////						{
////							/*m_evtStart.Reset();
////							m_evtStopped.Set();*/
////						}
////					}
////					else
////					{
////						if(m_pGrabber->m_Pipeline.GetOutputQueueSize()>=1)
////							TRACE( _T("Pipeline.RetrieveNextBuffer Error!\n") );
////						else if(!lOperationResult.IsOK())
////							TRACE( _T("lOperationResult.IsOK()") );
////					}
////					m_pGrabber->m_Pipeline.ReleaseBuffer( lBuffer );
////				}
////				else
////				{
////				}
////			}
////			break;
////		case 2:
////			//m_evtStop.Reset();
////			//m_evtStopped.Set();
////			TRACE( _T("CxFrameGrabberStGigE::CBufferAcquisitionThread: Stopped\n") );
////			break;
////		}
////	} while ( TRUE );
////
////goto_Terminate:
////	TRACE( _T("CxFrameGrabberStGigE::CBufferAcquisitionThread: Exit Thread\n") );
////	return 0;
////}
////
////void CxFrameGrabberStGigE::CBufferAcquisitionThread::InitiateShutdown()
////{
////	//m_evtStart.Reset();
////	//m_evtStop.Set();
////	//m_evtTerminate.Set();
////}
////
////void CxFrameGrabberStGigE::CBufferAcquisitionThread::WaitForShutdownToComplete()
////{
////	InitiateShutdown();
////	/*if ( !Wait( 500 ) )
////	{
////		TRACE( "CxFrameGrabberStGigE::CBufferAcquisitionThread: Force Terminate\r\n" );
////		Terminate();
////	}*/
////	DWORD nExitCode;
////	GetExitCodeThread(m_hThread, &nExitCode);
////	TerminateThread(m_hThread, nExitCode);
////	m_hThread = NULL;
////	/*if (m_hThread != 0)
////	{
////		::CloseHandle(m_hThread);
////		m_hThread = 0;
////	}*/
////}
////
////void CxFrameGrabberStGigE::CBufferAcquisitionThread::BeginThread()
////{
////	//m_evtTerminate.Reset();
////	//m_evtStart.Reset();
////	//m_evtStarted.Reset();
////	//m_evtStop.Reset();
////	//m_evtStopped.Reset();
////	CxThread::Start();
////	::SetThreadPriority( m_hThread, THREAD_PRIORITY_HIGHEST );
////}
////
////BOOL CxFrameGrabberStGigE::CBufferAcquisitionThread::Start()
////{
////	if (m_hThread == NULL)
////		return FALSE;
////
////	//m_evtStarted.Reset();
////	//m_evtStart.Set();
////
////	//if (::WaitForSingleObject(m_evtStarted.GetEvent(), 500) != WAIT_OBJECT_0)
////	//{
////	//	TRACE( _T("CxFrameGrabberStGigE::CBufferAcquisitionThread: Start Failure\n") );
////	//	return FALSE;
////	//}
////	return TRUE;
////}
////
////BOOL CxFrameGrabberStGigE::CBufferAcquisitionThread::Stop()
////{
////	if (m_hThread == NULL)
////		return FALSE;
////
////	//m_evtStart.Reset();
////	//m_evtStopped.Reset();
////	//m_evtStop.Set();
////
////	//if (::WaitForSingleObject(m_evtStopped.GetEvent(), 500) != WAIT_OBJECT_0)
////	//{
////	//	TRACE( _T("CxFrameGrabberStGigE::CBufferAcquisitionThread: Stop Failure\n") );
////	//	return FALSE;
////	//}
////	return TRUE;
////
////}
////
////CxFrameGrabberStGigE::CxFrameGrabberStGigE(void) : m_BufferAcqThread(this), m_Pipeline(&m_Stream)
////{
////	m_pDeviceInfo = NULL;
////	m_nChannelCount = 1;
////	m_nDepth = 8;
////	m_bIsLive = FALSE;
////}
////
////CxFrameGrabberStGigE::~CxFrameGrabberStGigE(void)
////{
////	if(!Close())
////	{
////		m_Stream.Close();
////		m_Device.Disconnect();
////	}
////}
////
////void CxFrameGrabberStGigE::OnGrabFinish( UINT nWidth, UINT nHeight, int nChannel, int nDepth, void * pBuffer )
////{
////	TRACE( _T("CxFrameGrabberStGigE::OnGrabFinish - Warning!\n") );
////}
////
////void CxFrameGrabberStGigE::EnumerateCameras( CStringArray& cameras )
////{
////	cameras.RemoveAll();
////
////	PvResult pvResult;
////	PvDeviceInfo *pDeviceInfo = NULL;
////	PvSystem ISystem;
////
////	ISystem.SetDetectionTimeout( 100 );
////	pvResult = ISystem.Find();
////	if ( pvResult.IsOK() )
////	{
////		PvUInt32 lInterfaceCount = ISystem.GetInterfaceCount();
////
////		for ( PvUInt32 x = 0; x < lInterfaceCount; x++ )
////		{
////			// get pointer to each of interface
////			PvInterface * pInterface = ISystem.GetInterface( x );
////
////			// Get the number of GEV devices that were found using GetDeviceCount.
////			PvUInt32 lDeviceCount = pInterface->GetDeviceCount();
////
////			for ( PvUInt32 y = 0; y < lDeviceCount ; y++ )
////			{
////				pDeviceInfo = pInterface->GetDeviceInfo( y );
////				CString strModelName = (LPCTSTR)pDeviceInfo->GetModel();
////				CString strName = (LPCTSTR)pDeviceInfo->GetUserDefinedName();
////				if ( pDeviceInfo->GetAccessStatus() == PvAccessOpen )
////				{
////					cameras.Add( strModelName );
////				}
////			}
////		}
////	}
////
////}
////
////BOOL CxFrameGrabberStGigE::NegotiatePacketSize()
////{
////	bool lEnabledValue = true;
////	m_Device.GetGenLink()->GetBooleanValue( "AutoNegotiation", lEnabledValue ) ;
////
////	PvInt64 lUserPacketSizeValue = 1476;
////	m_Device.GetGenLink()->GetIntegerValue( "DefaultPacketSize", lUserPacketSizeValue );
////
////	if ( lEnabledValue )
////	{
////		PvInt64 lPacketSizeValue = 0;
////		m_Device.GetGenParameters()->GetIntegerValue( "GevSCPSPacketSize", lPacketSizeValue );
////
////		// Perform automatic packet size negotiation
////		TRACE( _T( "Optimizing streaming packet size...\n" ) );
////		PvResult lResult = m_Device.NegotiatePacketSize( 0, static_cast<PvUInt32>( lPacketSizeValue ) );
////		if ( !lResult.IsOK() )
////		{
////			TRACE( _T( "WARNING: Streaming packet size negotiation failure, using original value of %d bytes!\n" ), lPacketSizeValue );
////			::Sleep( 3000 );
////		}
////	}
////	else
////	{
////		PvResult lResult = m_Device.SetPacketSize( static_cast<PvUInt32>( lUserPacketSizeValue ) );
////		if ( !lResult.IsOK() )
////		{
////			// Last resort...
////			m_Device.SetPacketSize( 576 );
////		}
////
////		CString lNewStr;
////		if ( lResult.IsOK() )
////		{
////			lNewStr.Format( 
////				_T( "A packet of size of %i bytes was configured for streaming. You may experience issues \n" )
////				_T( "if your system configuration cannot support this packet size.\n" ), 
////				lUserPacketSizeValue);
////		}
////		else
////		{                        
////			lNewStr.Format( _T( "WARNING: could not set streaming packet size to %i bytes, using %i bytes!\n" ),
////				lUserPacketSizeValue, 576 );
////		}
////		TRACE( lNewStr );
////		::Sleep( 3000 );
////	}
////
////	//
////	// If more than one channel, propagate packet in effect size to other channels
////	//
////
////	PvInt64 lChannelCount = 0;
////	PvResult lResult = m_Device.GetGenParameters()->GetIntegerValue( "GevStreamChannelCount", lChannelCount );
////	if ( !lResult.IsOK() || ( lChannelCount < 2 ) )
////	{
////		// If we can't read the GevStreamChannelCount or of its less than 2, we are done here
////		return FALSE;
////	}
////
////	PvInt64 lPacketSizeValue = 0;
////	lResult = m_Device.GetGenParameters()->GetIntegerValue( "GevSCPSPacketSize", lPacketSizeValue );
////	if ( !lResult.IsOK() )
////	{
////		TRACE( 
////			_T( "WARNING: Failed to propagate GevSCPSPacketSize on all streaming channels. \n" )
////			_T( "Could not read back streaming channel 0 packet size. \n" ) );
////		::Sleep( 3000 );
////		return FALSE;
////	}
////
////	for ( PvInt64 i = 1; i < lChannelCount; i++ )
////	{
////		lResult = m_Device.SetPacketSize( static_cast<PvUInt32>( lPacketSizeValue ), static_cast<PvUInt32>( i ) );
////		if ( !lResult.IsOK() )
////		{
////			TRACE( _T( "WARNING: Failed to propagate GevSCPSPacketSize on all streaming channels. \n" ) );
////			::Sleep( 3000 );
////			return FALSE;
////		}
////	}
////
////	return TRUE;
////}
////
////BOOL CxFrameGrabberStGigE::Open( LPCTSTR lpszModelName )
////{
////	if (m_pDeviceInfo != NULL)
////		return FALSE;
////
////	PvResult pvResult;
////	PvDeviceInfo *pDeviceInfo = NULL;
////	PvSystem ISystem;
////
////	ISystem.SetDetectionTimeout( 100 );
////	pvResult = ISystem.Find();
////	if ( pvResult.IsOK() )
////	{
////		PvUInt32 lInterfaceCount = ISystem.GetInterfaceCount();
////
////		for ( PvUInt32 x = 0; x < lInterfaceCount; x++ )
////		{
////			// get pointer to each of interface
////			PvInterface * pInterface = ISystem.GetInterface( x );
////
////			// Get the number of GEV devices that were found using GetDeviceCount.
////			PvUInt32 lDeviceCount = pInterface->GetDeviceCount();
////
////			for ( PvUInt32 y = 0; y < lDeviceCount ; y++ )
////			{
////				pDeviceInfo = pInterface->GetDeviceInfo( y );
////				CString strModelName = (LPCTSTR)pDeviceInfo->GetSerialNumber();
////				CString strName = (LPCTSTR)pDeviceInfo->GetUserDefinedName();
////				if (strModelName.CompareNoCase(lpszModelName) == 0)
////				{
////					if ( pDeviceInfo->GetAccessStatus() == PvAccessOpen )
////					{
////						m_pDeviceInfo = pDeviceInfo;
////						goto gotoFoundDevice;
////					}
////					else
////					{
////						switch (pDeviceInfo->GetAccessStatus())
////						{
////						case PvAccessControl:
////							TRACE( _T("Cannot open GigE Camera - Status: AccessControl\n") );
////							break;
////						case PvAccessExclusive:
////							TRACE( _T("Cannot open GigE Camera - Status: AccessExclusive\n") );
////							break;
////						case PvAccessReadOnly:
////							TRACE( _T("Cannot open GigE Camera - Status: AccessReadOnly\n") );
////							break;
////						case PvAccessUnknown:
////							TRACE( _T("Cannot open GigE Camera - Status: AccessUnknown\n") );
////							break;
////						}
////					}
////				}
////			}
////		}
////	}
////gotoFoundDevice:
////	if (!m_pDeviceInfo)
////		return FALSE;
////
////	pvResult = m_Device.Connect( m_pDeviceInfo, PvAccessControl );
////	if ( !pvResult.IsOK() )
////	{
////		Close();
////		return FALSE;
////	}
////
////#ifdef _DEBUG
////	m_Device.GetGenParameters()->SetIntegerValue( "GevHeartbeatTimeout", 200000 );
////#endif
////
////	PvString strDeviceIPAddress = m_pDeviceInfo->GetIPAddress();
////	PvString strLocalIPAddress = m_pDeviceInfo->GetInterface()->GetIPAddress();
////
////	PvInt64 lValue = 0;
////	int nChannel = 0;
////	pvResult = m_Device.GetGenParameters()->GetIntegerValue( "SourceStreamChannel", lValue );
////	if ( pvResult.IsOK() )
////	{
////		nChannel = static_cast<PvUInt16>( lValue );
////	}
////
////	NegotiatePacketSize();
////
////	int nRetry = 0;
////	do
////	{
////		pvResult = m_Stream.Open( strDeviceIPAddress, 0, nChannel, strLocalIPAddress );
////
////		if (pvResult.IsOK())
////			break;
////
////		::Sleep( 1000 );
////
////		nRetry++;
////	} while (nRetry < 3);
////
////
////	if (!pvResult.IsOK())
////	{
////		TRACE( _T("CxFrameGrabberStGigE::Open - Cannot open stream\n") );
////		Close();
////		return FALSE;
////	}
////
////	m_Device.SetStreamDestination( m_Stream.GetLocalIPAddress(), m_Stream.GetLocalPort(), nChannel );
////	m_Stream.GetParameters()->SetIntegerValue("RequestTimeout", 1000);
////
////	PvGenParameterArray *lDeviceParams = m_Device.GetGenLink();
////	PvGenBoolean *LinkRecoveryEnabled = dynamic_cast<PvGenBoolean *>( lDeviceParams->Get( "LinkRecoveryEnabled" ) );
////	PvGenBoolean *StreamRecoveryEnabled = dynamic_cast<PvGenBoolean *>( lDeviceParams->Get( "StreamRecoveryEnabled" ) );
////	LinkRecoveryEnabled->SetValue( true );
////	StreamRecoveryEnabled->SetValue( true );
////
////	PvGenCommand *lStart = dynamic_cast<PvGenCommand *>( m_Device.GetGenParameters()->Get( "AcquisitionStart" ) );
////	ASSERT( lStart != NULL ); // Mandatory parameter
////
////	PvGenCommand *lStop = dynamic_cast<PvGenCommand *>( m_Device.GetGenParameters()->Get( "AcquisitionStop" ) );
////	ASSERT( lStop != NULL ); // Mandatory parameter
////
////	m_BufferAcqThread.BeginThread();
////
////	PvGenInteger *lPayloadSize = dynamic_cast<PvGenInteger *>( m_Device.GetGenParameters()->Get( "PayloadSize" ) );
////
////	// Try reading payload size from device
////	PvInt64 lPayloadSizeValue = 0;
////	if ( lPayloadSize != NULL )
////	{
////		lPayloadSize->GetValue( lPayloadSizeValue );
////	}
////
////	// If payload size is valid, force buffers re-alloc - better than 
////	// adjusting as images are comming in
////	if ( lPayloadSizeValue > 0 )
////	{
////		if( (lPayloadSizeValue%32)!=0 )	
////			lPayloadSizeValue = ( (lPayloadSizeValue/32) + 1 ) * 32;
////		m_Pipeline.SetBufferSize( static_cast<PvUInt32>( lPayloadSizeValue ) );
////	}
////
////	PvGenEnum* EnumPixelCoding = dynamic_cast<PvGenEnum *>( m_Device.GetGenParameters()->GetEnum( "PixelCoding" ) );
////	PvInt64 lPixelCoding;
////	EnumPixelCoding->GetValue( lPixelCoding );
////	if (lPixelCoding == 0)	// B/W
////	{
////		m_Device.GetGenParameters()->SetEnumValue( "PixelFormat", "Mono8" );
////		m_nChannelCount = 1;
////		m_nDepth = 8;
////	}
////	else // Color
////	{
////		m_Device.GetGenParameters()->SetEnumValue( "PixelFormat", "RGB8Packed" );
////		m_Device.GetGenParameters()->SetEnumValue( "BalanceWhiteAuto", "Off" );
////		m_nChannelCount = 3;
////		m_nDepth = 8;
////	}
////
////	PvGenInteger* lGenInterger = NULL;
////	PvInt64 value;
////	lGenInterger = m_Device.GetGenParameters()->GetInteger( "Width"  );
////	lGenInterger->GetValue(value);
////	m_nWidth = (UINT)value;
////
////	lGenInterger = m_Device.GetGenParameters()->GetInteger( "Height" );
////	lGenInterger->GetValue(value);
////	m_nHeight = (UINT)value;
////
////	m_Pipeline.SetBufferCount(8);
////	//m_Pipeline.Reset();
////
////	m_Pipeline.Start();
////
////	return TRUE;
////}
////
////BOOL CxFrameGrabberStGigE::IsOpen()
////{
////	return m_Device.IsConnected() ? TRUE : FALSE;
////}
////
////BOOL CxFrameGrabberStGigE::Close()
////{
////	BOOL bRet = TRUE;
////	Idle();
////
////	if (m_Pipeline.IsStarted())
////	{
////		m_Pipeline.Stop();
////	}
////	else
////	{
////		bRet = FALSE;
////	}
////
////	m_BufferAcqThread.WaitForShutdownToComplete();
////
////	if (m_Device.IsConnected())
////	{
////		m_Device.Disconnect();
////		m_Stream.Close();
////		m_pDeviceInfo = NULL;
////	}
////	else
////	{
////		bRet = FALSE;
////	}
////	return bRet;
////}
////
//////트리거 받기전 세팅 되어 있어야함 1번 Grab 당 1번 세팅 필요
////void CxFrameGrabberStGigE::TriggerReady()
////{
////	PvGenCommand *lResetStats = dynamic_cast<PvGenCommand *>( m_Stream.GetParameters()->Get( "Reset" ) );
////	PvGenCommand *lStart = dynamic_cast<PvGenCommand *>( m_Device.GetGenParameters()->Get( "AcquisitionStart" ) );
////	PvResult lResult = lResetStats->Execute();
////	lResult = PvResult::Code::NOT_INITIALIZED;
////	lResult = lStart->Execute();
////}
////
////BOOL CxFrameGrabberStGigE::SetTriggerMode( BOOL bTriggerMode )
////{
////    PvResult lResult;
////    PvGenEnum* lPvGenEnum = dynamic_cast<PvGenEnum *>(m_Device.GetGenParameters()->Get( "TriggerMode" ) );
////    if( lPvGenEnum==NULL ) return FALSE;
////    if( bTriggerMode ){
////        lResult = lPvGenEnum->SetValue("On");
////    }
////    else
////    {
////        lResult = lPvGenEnum->SetValue("Off");
////    }
////    return (BOOL)lResult.IsOK();
////}
////
////BOOL CxFrameGrabberStGigE::SetTriggerSource( int iTriggerSource )
////{
////    PvGenEnum* lPvGenEnum = dynamic_cast<PvGenEnum *>(m_Device.GetGenParameters()->Get( "TriggerSource" ) );
////    if( lPvGenEnum==NULL ) return FALSE;
////    PvResult lResult = lPvGenEnum->SetValue(iTriggerSource);
////
////    return (BOOL)lResult.IsOK();
////}
////
////
////BOOL CxFrameGrabberStGigE::Grab()
////{
////	if (!IsOpen())
////		return FALSE;
////
////	PvGenEnum *lMode = dynamic_cast<PvGenEnum *>( m_Device.GetGenParameters()->Get( "AcquisitionMode" ) );
////	PvGenCommand *lStart = dynamic_cast<PvGenCommand *>( m_Device.GetGenParameters()->Get( "AcquisitionStart" ) );
////	PvGenInteger *lTLParamsLocked = dynamic_cast<PvGenInteger *>( m_Device.GetGenParameters()->Get( "TLParamsLocked" ) );
////	PvGenInteger *lPayloadSize = dynamic_cast<PvGenInteger *>( m_Device.GetGenParameters()->Get( "PayloadSize" ) );
////	PvGenCommand *lResetStats = dynamic_cast<PvGenCommand *>( m_Stream.GetParameters()->Get( "Reset" ) );
////
////	// Never hurts to start streaming on a fresh pipeline/stream...
////	//m_Pipeline.Reset();
////
////	// Reset stream statistics
////	PvResult lResult = lResetStats->Execute();
////	if (!lResult.IsOK())
////	{
////#ifdef _UNICODE
////		TRACE( _T("CxFrameGrabberStGigE::Grab() - Error:%d %s\n"), lResult.GetCode(), lResult.GetCodeString().GetUnicode() );
////#else
////		TRACE( _T("CxFrameGrabberStGigE::Grab() - Error:%d %s\n"), lResult.GetCode(), lResult.GetCodeString().GetAscii() );
////#endif
////	}
////
////	lResult = PvResult::Code::NOT_INITIALIZED;
////
////	PvString lStr;
////	lMode->GetValue( lStr );
////	CString lModeStr;
////	lModeStr = lStr.GetUnicode();
////	if ( ( lModeStr.Find( _T( "Multi" ) ) >= 0 ) || 
////		( lModeStr.Find( _T( "Single" ) ) >= 0 ) )
////	{
////		// We are streaming, lock the TL parameters
////		if ( lTLParamsLocked != NULL ) 
////		{
////			lTLParamsLocked->SetValue( 1 );
////		}
////
////		lResult = lStart->Execute();
////		if (!lResult.IsOK())
////		{
////#ifdef _UNICODE
////			TRACE( _T("CxFrameGrabberStGigE::Grab() - Error:%d %s\n"), lResult.GetCode(), lResult.GetCodeString().GetUnicode() );
////#else
////			TRACE( _T("CxFrameGrabberStGigE::Grab() - Error:%d %s\n"), lResult.GetCode(), lResult.GetCodeString().GetAscii() );
////#endif
////		}
////
////		// We are done streaming, unlock the TL parameters
////		if ( lTLParamsLocked != NULL ) 
////		{
////			lTLParamsLocked->SetValue( 0 );
////		}
////
////		return m_BufferAcqThread.Start();
////	}
////	else
////	{
////		lResult = lMode->SetValue( "SingleFrame" );
////		if (!lResult.IsOK())
////			return FALSE;
////		// We are streaming, lock the TL parameters
////		if ( lTLParamsLocked != NULL ) 
////		{
////			lTLParamsLocked->SetValue( 1 );
////		}
////
////		lResult = lStart->Execute();
////		if (!lResult.IsOK())
////		{
////#ifdef _UNICODE
////			TRACE( _T("CxFrameGrabberStGigE::Grab() - Error:%d %s\n"), lResult.GetCode(), lResult.GetCodeString().GetUnicode() );
////#else
////			TRACE( _T("CxFrameGrabberStGigE::Grab() - Error:%d %s\n"), lResult.GetCode(), lResult.GetCodeString().GetAscii() );
////#endif
////		}
////
////		// We are done streaming, unlock the TL parameters
////		if ( lTLParamsLocked != NULL ) 
////		{
////			lTLParamsLocked->SetValue( 0 );
////		}
////
////		return m_BufferAcqThread.Start();
////	}
////
////	return FALSE;
////}
////
////BOOL CxFrameGrabberStGigE::Live()
////{
////	if (!IsOpen())
////		return FALSE;
////
////	PvGenEnum *lMode = dynamic_cast<PvGenEnum *>( m_Device.GetGenParameters()->Get( "AcquisitionMode" ) );
////	PvGenCommand *lStart = dynamic_cast<PvGenCommand *>( m_Device.GetGenParameters()->Get( "AcquisitionStart" ) );
////	PvGenInteger *lTLParamsLocked = dynamic_cast<PvGenInteger *>( m_Device.GetGenParameters()->Get( "TLParamsLocked" ) );
////	PvGenInteger *lPayloadSize = dynamic_cast<PvGenInteger *>( m_Device.GetGenParameters()->Get( "PayloadSize" ) );
////	PvGenCommand *lResetStats = dynamic_cast<PvGenCommand *>( m_Stream.GetParameters()->Get( "Reset" ) );
////
////	// Never hurts to start streaming on a fresh pipeline/stream...
////	//m_Pipeline.Reset();
////
////	// Reset stream statistics
////	lResetStats->Execute();
////
////	PvResult lResult = PvResult::Code::NOT_INITIALIZED;
////
////	PvString lStr;
////	lMode->GetValue( lStr );
////	CString lModeStr;
////	lModeStr = lStr.GetUnicode();
////	if ( lModeStr.Find( _T( "Continuous" ) ) >= 0 )
////	{
////		// We are streaming, lock the TL parameters
////		if ( lTLParamsLocked != NULL ) 
////		{
////			lResult = lTLParamsLocked->SetValue( 1 );
////		}
////
////		m_bIsLive = TRUE;
////		//m_Pipeline.Start();
////		lStart->Execute();
////		return m_BufferAcqThread.Start();
////	}
////	else
////	{
////		lResult = lMode->SetValue( "Continuous" );
////		if (!lResult.IsOK())
////			return FALSE;
////		// We are streaming, lock the TL parameters
////		if ( lTLParamsLocked != NULL ) 
////		{
////			lResult = lTLParamsLocked->SetValue( 1 );
////		}
////
////		m_bIsLive = TRUE;
////		//m_Pipeline.Start();
////		lStart->Execute();
////		return m_BufferAcqThread.Start();
////	}
////
////	return FALSE;
////}
////
////void CxFrameGrabberStGigE::Idle()
////{
////	if (m_bIsLive)
////	{
////		PvGenCommand *lStop = dynamic_cast<PvGenCommand *>( m_Device.GetGenParameters()->Get( "AcquisitionStop" ) );
////		lStop->Execute();
////		PvGenInteger *lTLParamsLocked = dynamic_cast<PvGenInteger *>( m_Device.GetGenParameters()->Get( "TLParamsLocked" ) );
////		if ( lTLParamsLocked != NULL ) 
////		{
////			lTLParamsLocked->SetValue( 0 );
////		}
////
////		m_Stream.AbortQueuedBuffers();
////
////		m_bIsLive = FALSE;
////	}
////	m_BufferAcqThread.Stop();
////	//if (m_Pipeline.IsStarted())
////	//{
////	//	m_Pipeline.Stop();
////	//}
////}
