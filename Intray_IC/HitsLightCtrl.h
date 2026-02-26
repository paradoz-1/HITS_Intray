// HitsLightCtrl.h: interface for the CHitsLightCtrl class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_HITSLIGHTCTRL_H__6CAAB234_F4F1_4DFC_990B_1462B16DE3ED__INCLUDED_)
#define AFX_HITSLIGHTCTRL_H__6CAAB234_F4F1_4DFC_990B_1462B16DE3ED__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "nComm.h"
//#include "CommInfo.h"
//#include "LFineCont.h"

class CHitsLightCtrl  
{
protected:
	class CCommPort : public CnComm
	{
	public:
		CHitsLightCtrl* m_pCtrl;
		CCommPort() {}
		virtual ~CCommPort() {}
		
		virtual void OnCommClose( DWORD dwRet ) {}
		
		virtual void OnCommReceive( CReceivePacket* pPacket ) 
		{
			m_pCtrl->OnCommReceive( pPacket );
		}
		
		virtual void OnCommDisconnectDevice( DWORD dwRet ) { Close(); TRACE("Disconnet!!!!!!!!!!!!!!"); }
	};

private:
	CHitsLightCtrl();
	~CHitsLightCtrl();

	static CHitsLightCtrl* m_pHitsLightCtrl;

public:

	static CHitsLightCtrl& GetInstance();

	void OnCommReceive( CReceivePacket* pPacket );
	BOOL InitComportConnet( long Comport0, long Comport1 );/*  int CommNoAlign, int CommNoGrindF, int CommNoGrindB );*/
	BOOL LoadLightControlPara();
	int ConvertAToI(CString strValue);
	void AnalisysCommend(int nDataCh1, int nDataCh2, int nDataCh3, CString *strCommend1, CString *strCommend2, CString *strCommend3);

	static void DeleteInstance();

public:
	void Close();
	BOOL SetHitsLight(int nComNo, BOOL bIsOn, int nType);
	BOOL LightOnOff( int nID, BOOL bIsOn );
	
	CCommPort m_ComPortAlign;
	CCommPort m_ComPortMeasureFtTop;
	CCommPort m_ComPortMeasureFtBtm;
	CCommPort m_ComPortMeasureBkTop;
	CCommPort m_ComPortMeasureBkBtm;

	CCommPort m_ComPortFinLT;
	CCommPort m_ComPortPreLT;
	//측면 조명 추가
//	CCommPort m_ComPortMeasureFtSide;
//	CCommPort m_ComPortMeasureBkSide;

// 	LFineCont m_LFineFtSide;
// 	LFineCont m_LFineBkSide;

	CCommPort m_ComPortEncoderCtrl;
	//////////////////////////////////////////////////////////////////////////

	//Light_Comport m_LightComport;

	int m_nComportNo;
	int m_nBaudRate;
	BYTE m_ByteSize;

	CString strTemp;
	CString strCommend;
	CString strCommend1;
	CString strCommend2;
	CString strCommend3;
	CString strMode1;		
	CString strMode2;
	CString strMode3;
	CString strEdge1;
	CString strEdge2;
	CString strEdge3;
	
	CString m_strTrigPitch;

	int nDataCh1;
	int nDataCh2;
	int nDataCh3;
	int nMode1;
	int nEdge1;
	int nMode2;
	int nEdge2;
	int nMode3;
	int nEdge3;

	DWORD dwByteLen;
	
	BYTE* m_btData;

	int m_nCamNo;
};

inline CHitsLightCtrl& CHitsLightCtrl::GetInstance() 
{ 
	if( m_pHitsLightCtrl == NULL )
		m_pHitsLightCtrl = new CHitsLightCtrl;
	return *m_pHitsLightCtrl; 
}

inline void CHitsLightCtrl::DeleteInstance()
{
	if( m_pHitsLightCtrl )
		delete m_pHitsLightCtrl;
	m_pHitsLightCtrl = NULL;
}

#endif // !defined(AFX_HITSLIGHTCTRL_H__6CAAB234_F4F1_4DFC_990B_1462B16DE3ED__INCLUDED_)
