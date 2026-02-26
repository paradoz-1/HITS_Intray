// HitsLightCtrl.cpp: implementation of the CHitsLightCtrl class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "HitsLightCtrl.h"
#include "HITS.h"
#include "HITSDoc.h"
#include "HITSView.h"
//#include "MainFrm.h"

//#include "MainFrm.h"
// #include "HGISView.h"	
// #include "HGISDoc.h"

//#include "UtilWin32/xUtils.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

/*
#define COM_ALIGN		1
#define COM_GRIND_FRONT	2
#define COM_GRIND_BACK	3
*/


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

//static BOOL bInit = FALSE;

CHitsLightCtrl* CHitsLightCtrl::m_pHitsLightCtrl = NULL;
CHitsLightCtrl::CHitsLightCtrl()
{
	nDataCh1 = 0;
	nDataCh2 = 0;
	nDataCh3 = 0;

	nMode1 = 0;
	nEdge1 = 0;
	nMode2 = 0;
	nEdge2 = 0;
	nMode3 = 0;
	nEdge3 = 0;
	
	strMode1 = _T("S");
	strEdge1 = _T("R");
	strMode2 = _T("S");
	strEdge2 = _T("R");
	strMode3 = _T("S");
	strEdge3 = _T("R");

	dwByteLen = 18;

// 	if( !LoadLightControlPara() ) 
// 		return;

//  #ifdef _DEBUG
//  #else
// 	if( (theApp.MarkPkg.nFinLTPort >=0) && (theApp.MarkPkg.nPreLTPort >= 0) )
// 	{
// 		InitComportConnet( theApp.MarkPkg.nFinLTPort, theApp.MarkPkg.nPreLTPort );
// 	}
//  #endif

	m_nCamNo = 0;
}

CHitsLightCtrl::~CHitsLightCtrl()
{
	LightOnOff( 0, FALSE );

	//if( m_ComPortAlign.IsOpen() )	m_ComPortAlign.Close();
	//////////////////////////////////////////////////////////////////////////

}

void CHitsLightCtrl::OnCommReceive( CReceivePacket* pPacket ) 
{
	
}

BOOL CHitsLightCtrl::InitComportConnet( long Comport0, long Comport1 /*int CommNoAlign, int CommNoGrindF, int CommNoGrindB*/ )
{
	BOOL bConnection = TRUE;

	m_nBaudRate		= 57600;
	m_ByteSize		= 8;

	//Final
	m_ComPortFinLT.Create( Comport0, m_nBaudRate, m_ByteSize, ONESTOPBIT, NOPARITY );
	
	if(!m_ComPortFinLT.Open())
	{
		strTemp.Format( "Error :: Light Controller Connection Error!! [ Final - COM %d ]", Comport0 );
		AfxMessageBox(strTemp, MB_OK|MB_ICONERROR);
		bConnection = FALSE;
	}
	//Pre
	m_ComPortPreLT.Create( Comport1, m_nBaudRate, m_ByteSize, ONESTOPBIT, NOPARITY );
	
	if(!m_ComPortPreLT.Open())
	{
		strTemp.Format( "Error :: Light Controller Connection Error!! [ Pre - COM %d ]", Comport1 );
		AfxMessageBox(strTemp, MB_OK|MB_ICONERROR);
		bConnection = FALSE;
	}

	if( !bConnection )
		return FALSE;

	return TRUE;
}

BOOL CHitsLightCtrl::LoadLightControlPara()
{
// 	BOOL bFile = FALSE;
// 
// 	CIniEx iniFile;
// 	static const CString strLightComportPath = "c:\\hitvwork\\system\\LightComport.ini";
// 
// 	if( !(iniFile.Open(strLightComportPath,FALSE,TRUE,TRUE,FALSE)) ) 
// 	{
// 		AfxMessageBox(" Error : c:\\hitvwork\\system\\LightComport.ini Flie Not exist!!");
// 		return FALSE;
// 	}
// 	else
// 	{
// 		CString strKey;
// 		CString strTemp;
// 		CString strSection;
// 
// 		strSection = "light_comport";
// 		m_LightComport.nLightAlign = ConvertAToI(iniFile.GetValue(strSection,"align","20"));
// 		if(m_LightComport.nLightAlign < 0 || m_LightComport.nLightAlign > 20) m_LightComport.nLightAlign = 20;
// 
// 		m_LightComport.nLightMeasureFtTop = ConvertAToI(iniFile.GetValue(strSection,"measure_front_top","20"));
// 		if(m_LightComport.nLightMeasureFtTop < 0 || m_LightComport.nLightMeasureFtTop > 20) m_LightComport.nLightMeasureFtTop = 20;
// 
// 		m_LightComport.nLightMeasureFtBtm = ConvertAToI(iniFile.GetValue(strSection,"measure_front_btm","20"));
// 		if(m_LightComport.nLightMeasureFtBtm < 0 || m_LightComport.nLightMeasureFtBtm > 20) m_LightComport.nLightMeasureFtBtm = 20;
// 
// 		m_LightComport.nLightMeasureBkTop = ConvertAToI(iniFile.GetValue(strSection,"measure_back_top","20"));
// 		if(m_LightComport.nLightMeasureBkTop < 0 || m_LightComport.nLightMeasureBkTop > 20) m_LightComport.nLightMeasureBkTop = 20;
// 		
// 		m_LightComport.nLightMeasureBkBtm = ConvertAToI(iniFile.GetValue(strSection,"measure_back_btm","20"));
// 		if(m_LightComport.nLightMeasureBkBtm < 0 || m_LightComport.nLightMeasureBkBtm > 20) m_LightComport.nLightMeasureBkBtm = 20;
// 
// 		//측면 조명 추가
// // 		m_LightComport.nLightMeasureFtSide = ConvertAToI(iniFile.GetValue(strSection,"measure_front_Side","20"));
// // 		if(m_LightComport.nLightMeasureFtSide < 0 || m_LightComport.nLightMeasureFtSide > 20) m_LightComport.nLightMeasureFtSide = 20;
// // 		
// // 		m_LightComport.nLightMeasureBkSide = ConvertAToI(iniFile.GetValue(strSection,"measure_back_Side","20"));
// // 		if(m_LightComport.nLightMeasureBkSide < 0 || m_LightComport.nLightMeasureBkSide > 20) m_LightComport.nLightMeasureBkSide = 20;
// 
// 		m_LightComport.nEncoderCtrl = ConvertAToI(iniFile.GetValue(strSection,"Encoder_Ctrl","1"));
// 		if(m_LightComport.nEncoderCtrl < 0 || m_LightComport.nEncoderCtrl > 20) m_LightComport.nEncoderCtrl = 1;
// 
// 		//////////////////////////////////////////////////////////////////////////
// 
// 		m_LightComport.nBaudRate = ConvertAToI(iniFile.GetValue(strSection,"BaudRate","57600"));
// 		if(m_LightComport.nBaudRate <= 0 ) m_LightComport.nBaudRate = 57600;
// 
// 	}


	return TRUE;

}

int CHitsLightCtrl::ConvertAToI(CString strValue)
{
	return atoi((LPSTR)(LPCTSTR)strValue);
}

CString strTempCommend1, strTempCommend2, strTempCommend3;
void CHitsLightCtrl::AnalisysCommend(int nDataCh1, int nDataCh2, int nDataCh3, CString *strCommend1, CString *strCommend2, CString *strCommend3)
{
	CString strTempCommend1, strTempCommend2, strTempCommend3;

	m_strTrigPitch.Format( _T("") );

// 	if( m_nCamNo == SET_LIGHT_ALIGN )
// 	{
// 		strMode1 = strMode2 = strMode3 = _T("N");
// 	}
// 	else
// 	{
// 		if( pDoc->m_nCamModeMeasure == CM_MEASURE_HARD || pDoc->m_nCamModeMeasure == CM_MEASURE_SGRAB || pDoc->m_nCamModeMeasure == CM_MEASURE_LIVE )
// 			strMode1 = strMode2 = strMode3 = _T("N");
// 		else												
// 			strMode1 = strMode2 = strMode3 = _T("S");
// 	}
	
	strMode1 = strMode2 = strMode3 = _T("S");
	strEdge1 = strEdge2 = strEdge3 = _T("R");


	if( nDataCh1 < 0 )								strTempCommend1.Format( "00%d", 0 );
	else if( nDataCh1 >= 0 && nDataCh1 < 10 )		strTempCommend1.Format( "00%d", nDataCh1 );
	else if( nDataCh1 >= 10 && nDataCh1 < 100 )		strTempCommend1.Format( "0%d", nDataCh1 );
	else if( nDataCh1 <= 255 && nDataCh1 >= 100 ) 	strTempCommend1.Format( "%d", nDataCh1 );
	else if( nDataCh1 > 255 ) 						{ strTempCommend1.Format( "%d", 255 ); nDataCh1 = 255; }
	if( nDataCh2 < 0 )								strTempCommend2.Format( "00%d", 0 );
	else if( nDataCh2 >= 0 && nDataCh2 < 10 )		strTempCommend2.Format( "00%d", nDataCh2 );
	else if( nDataCh2 >= 10 && nDataCh2 < 100 ) 	strTempCommend2.Format( "0%d", nDataCh2 );
	else if( nDataCh2 <= 255 && nDataCh2 >= 100 ) 	strTempCommend2.Format( "%d", nDataCh2 );
	else if( nDataCh2 > 255 ) 						{ strTempCommend2.Format( "%d", 255 ); nDataCh2 = 255; }

	if( nDataCh3 < 0 )								strTempCommend3.Format( "00%d", 0 );
	else if( nDataCh3 >= 0 && nDataCh3 < 10 )		strTempCommend3.Format( "00%d", nDataCh3 );
	else if( nDataCh3 >= 10 && nDataCh3 < 100 ) 	strTempCommend3.Format( "0%d", nDataCh3 );
	else if( nDataCh3 <= 255 && nDataCh3 >= 100 ) 	strTempCommend3.Format( "%d", nDataCh3 );
	else if( nDataCh3 > 255 ) 						{ strTempCommend3.Format( "%d", 255 ); nDataCh3 = 255; }

// 	if( m_nCamNo == 0 )	m_strTrigPitch.Format( _T("") );
// 	else								
// 	{
// 		if( nTrigPitch < 10 )		m_strTrigPitch.Format( _T("T00%d"), nTrigPitch );
// 		else if( nTrigPitch < 100 )	m_strTrigPitch.Format( _T("T0%d"), nTrigPitch );
// 		else						m_strTrigPitch.Format( _T("T%d"), nTrigPitch );
// 	}

	*strCommend1 = strMode1 + strEdge1 + strTempCommend1;
	*strCommend2 = strMode2 + strEdge2 + strTempCommend2;
	*strCommend3 = strMode3 + strEdge3 + strTempCommend3;
}

BOOL CHitsLightCtrl::SetHitsLight(int nComNo, BOOL bIsOn, int nType)
{
/** nComno = Comport No, bIsOn = TURE : ON / FALSE : OFF **/
	
	//int nTrigPitch = pDoc->recipeStruct.GrabCount.TrigPitch;

	//Align
	//int nDataAlignFt		= pDoc->recipeStruct.frontLocation.align.top;	
	//int nDataAlignBk		= pDoc->recipeStruct.backLocation.align.top;

	if( (theApp.MarkPkg.nFinEdgeLTVal<0) || (theApp.MarkPkg.nPreEdgeLTVal<0) )
	{
		AfxMessageBox("Light 값을 설정하세요");
		return FALSE;
	}
	
	int FinTopLightVal = 0; 
	if(nType == Grab_Crack)
		FinTopLightVal = theApp.MarkPkg.nFinCrackLTVal + pFrame1->Edge_Fin_Light_M;
	else
		FinTopLightVal = theApp.MarkPkg.nFinEdgeLTVal + pFrame1->Edge_Fin_Light_M;

	int FinLightVal = theApp.MarkPkg.nFinLTVal + pFrame1->Fin_Light_M;
	int PreEdgeLightVal = theApp.MarkPkg.nPreEdgeLTVal + pFrame1->Edge_Pre_Light_M;
	int PreLightVal = theApp.MarkPkg.nPreLTVal + pFrame1->Pre_Light_M;
	
	if(FinTopLightVal>255) FinTopLightVal=255;
	if(FinLightVal>255) FinLightVal=255;
	if(PreEdgeLightVal>255) PreEdgeLightVal=255;
	if(PreLightVal>255) PreLightVal=255;
	if(FinTopLightVal<0) FinTopLightVal=0;
	if(FinLightVal<0) FinLightVal=0;
	if(PreEdgeLightVal<0) PreEdgeLightVal=0;
	if(PreLightVal<0) PreLightVal=0;

	if(bIsOn) //Light On
	{
		switch( nComNo )
		{
		case 0:			
			AnalisysCommend( FinTopLightVal, FinLightVal, 0, &strCommend1, &strCommend2, &strCommend3 );
			
			strCommend = _T("<") + strCommend1 + strCommend2 + strCommend3 + _T(">");
			m_btData = (BYTE*)(LPSTR)(LPCTSTR)strCommend;
			
			m_ComPortFinLT.WriteCommBlock( m_btData ,dwByteLen );

// 			strTemp.Format( ("R00D%05dE"), pDoc->recipeStruct.GrabCount.TrigPitch );
// 			CHitsLightCtrl::GetInstance().m_ComPortEncoderCtrl.WriteCommBlock( (BYTE*)(LPSTR)(LPCTSTR)strTemp, 10 );

			break;
		case 1:
			AnalisysCommend( PreEdgeLightVal, PreLightVal, 0, &strCommend1, &strCommend2, &strCommend3 );
			
			strCommend = _T("<") + strCommend1 + strCommend2 + strCommend3 + _T(">");
			m_btData = (BYTE*)(LPSTR)(LPCTSTR)strCommend;
			
			m_ComPortPreLT.WriteCommBlock( m_btData ,dwByteLen );

			break;
		}
	}
	else
	{
		strCommend = _T("<SR000SR000SR000>");
		m_btData = (BYTE*)(LPSTR)(LPCTSTR)strCommend;

		switch( nComNo )
		{
			case 0:
				m_ComPortFinLT.WriteCommBlock( m_btData ,dwByteLen );
				break;
			case 1:
				m_ComPortFinLT.WriteCommBlock( m_btData ,dwByteLen );
				break;
		}
	}
	return TRUE;
}

BOOL CHitsLightCtrl::LightOnOff( int nID, BOOL bIsOn )
{
	switch( nID )
	{
	case 0:
		SetHitsLight( 0, bIsOn, Grab_Default );
	case 1:
		SetHitsLight( 1, bIsOn, Grab_Default );
	}

	return TRUE;
}

void CHitsLightCtrl::Close()
{
	LightOnOff( 0, FALSE );

	m_ComPortFinLT.Destroy();
	m_ComPortPreLT.Destroy();

	//측면 조명 추가
//	m_ComPortMeasureFtSide.Destroy();
//	m_ComPortMeasureBkSide.Destroy();
	//////////////////////////////////////////////////////////////////////////

	int nLength = 0;
	
	nLength = strCommend.GetLength();
	if(nLength > 0)
		strCommend.Empty();
	
	nLength = strCommend1.GetLength();
	if(nLength > 0)
		strCommend1.Empty();
	
	nLength = strCommend2.GetLength();
	if(nLength > 0)
		strCommend2.Empty();
	
	nLength = strCommend3.GetLength();
	if(nLength > 0)
		strCommend3.Empty();
	
	nLength = strMode1.GetLength();
	if(nLength > 0)
		strMode1.Empty();		
	
	nLength = strMode2.GetLength();
	if(nLength > 0)
		strMode2.Empty();
	
	nLength = strMode3.GetLength();
	if(nLength > 0)
		strMode3.Empty();
	
	nLength = strEdge1.GetLength();
	if(nLength > 0)
		strEdge1.Empty();
	
	nLength = strEdge2.GetLength();
	if(nLength > 0)
		strEdge2.Empty();
	
	nLength = strEdge3.GetLength();
	if(nLength > 0)
		strEdge3.Empty();
}
