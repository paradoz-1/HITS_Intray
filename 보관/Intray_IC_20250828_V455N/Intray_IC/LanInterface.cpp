// LanInterface.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "LanInterface.h"
#include <cstring>
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern DWORD WatchProc(LPVOID lpData);
CString Total_LotName = "";
CString ex_LotDevice = "";
CString ex_LotWorker = "";
int m_nFocus =0;
int m_File_Remove = 0;
int m_nFocusold =0;
CString str_BackUp;
CString m_JANGBINUM;

extern CString ex_Device_Name;
CString m_HITSStartTime;
CString	ex_ServerName = _T("");
CString	ex_FolderName = _T("");
/////////////////////////////////////////////////////////////////////////////
// CLanInterface

CLanInterface::CLanInterface()
{
	JobNo=0;
	//DevType="";
	ColofTray=1;
	RowofTray=1;
	RejImgCount = 0;
	OutRejImgCount = 0;
	strLot="TEST";
	strLotCmp = 0;
	OldJobNo=0;
	m_babo_Juns = 0;
	m_pFileFind = NULL;
	m_pConnection = NULL;
	m_Ftp_PASS = _T("");
	m_ftp_ID = _T("");
//	m_LotChange = false;
//	M_sServer_F_Name = _T("");
//	SetTimer( 0,500 ,NULL);

	m_strToviPath = Wconfig.strToviPath; 
	m_strErrorDataPath = Wconfig.strErrorDataPath;

	m_bFileLoadOnce = FALSE;
	m_bInMarkSkip = FALSE;

}

CLanInterface::~CLanInterface()
{
}


BEGIN_MESSAGE_MAP(CLanInterface, CWnd)
	//{{AFX_MSG_MAP(CLanInterface)
	ON_WM_TIMER()
	//}}AFX_MSG_MAP
	ON_WM_CREATE()
END_MESSAGE_MAP()
/////////////////////////////////////////////////////////////////////////////
// CLanInterface message handlers

CTime	time_old_Lot = CTime::GetCurrentTime();
extern bool m_LotChange ;
void CLanInterface::ReadJobFile()
{
    CFile file;
	CFileException e;
	CString strPathName,strTemp;

	//strPathName.Format("C:\\From Marking\\Tovi.txt");
	//dihans_ 통신 파일 패스 변경
	CString strMsg;
	
	strPathName = m_strToviPath;
	
	CFileFind fFind;
	
	if(pFrame1->Board.bNoBoard)    
		//return; //check

	if( FALSE == fFind.FindFile(strPathName) ) // 여기 문제 있음.
	{
		strMsg.Format("%s File does not exist. Using default folder.",strPathName);
		AfxMessageBox(strMsg);
		strPathName.Format("C:\\From Marking\\Tovi.txt");
		if( FALSE == fFind.FindFile(strPathName) )
		{
			strMsg.Format("%s File does not exist. Check file name or route.",strPathName);
			AfxMessageBox(strMsg);
		}
		else
		{
			m_strToviPath = strPathName;
		}
		
	}
	
	
	char *pFile;
	pFile = NULL;

	if (!file.Open(strPathName, CFile::modeReadWrite, &e ))
	{
	//	file.Close();
		return;
	}
	DWORD nLength = (DWORD)(file.GetLength());
	CString strFile;
	LPTSTR lpBuffer = strFile.GetBuffer( nLength );
	file.Read( lpBuffer, sizeof( char )* nLength );
	//////////////////////////////////////////////////////////////////////////
	CFileStatus status;
	if(!file.GetStatus(strPathName,status)) return ;
	time_Lot = status.m_mtime;
	if(time_Lot != time_old_Lot)
	{
		m_LotChange = TRUE;
		//--------------------------------------- 매 Lot 첫 Tray 첫 자재 MarkOCR검사 
		pFrame1->MarkProc.bMarkOCR = FALSE;
		pFrame1->MarkProc.OCRInspCnt = 0;
		//---------------------------------------

		//------------------------------------------ Empty Pocket 수량파악 ( Pre-Vision Interlock)
		if(pFrame1->bABoard)
		{	
			//------------------------------------- Empty.txt 초기화
			pFrame1->Board.Insp2.bJobStart = TRUE;
			pFrame1->LanInface.WritePreEmpty();
			pFrame1->LanInface.WriteFinalOcrRead(); //OCR Read.txt도 초기화
			pFrame1->Board.Insp2.bJobStart = FALSE;
			//-------------------------------------
			if(!pFrame1->m_bProgramStart)
			{
				if(theApp.MarkPkg.bChkPartialTray == TRUE)
				{
					pFrame1->Board.Insp2.nEmpCount = 0;
					pFrame1->Board.Insp2.nPreTrayInspNum = 0;
					pFrame1->Board.Insp2.bEmpChk = TRUE;
				}
				pFrame1->AutoTeachDlg.SetCheckPreAuto(true);
				pFrame1->AutoTeachDlg.SetCheckFinalAuto(true);
			}
			else
			{
				pFrame1->m_bProgramStart = FALSE;
			}
			pFrame1->Board.Insp2.bPreEmpInsp = TRUE;
			pFrame1->MarkProc.bFinEmpInsp = TRUE;
		}
		else
		{
			//------------------------------------------
			pFrame1->MBoard.Insp2.bJobStart = TRUE;
			pFrame1->LanInface.WritePreEmpty();
			pFrame1->LanInface.WriteFinalOcrRead();
			pFrame1->MBoard.Insp2.bJobStart = FALSE;
			//------------------------------------------
			if(!pFrame1->m_bProgramStart)
			{
				if(theApp.MarkPkg.bChkPartialTray == TRUE)
				{
					pFrame1->MBoard.Insp2.nEmpCount = 0;
					pFrame1->MBoard.Insp2.nPreTrayInspNum = 0;
					pFrame1->MBoard.Insp2.bEmpChk = TRUE;
					pFrame1->WriteLog("[EmpTest] bEmpChk On");
				}
				pFrame1->AutoTeachDlg.SetCheckPreAuto(true);
				pFrame1->AutoTeachDlg.SetCheckFinalAuto(true);
			}
			else
			{
				pFrame1->m_bProgramStart = FALSE;
			}
			pFrame1->MBoard.Insp2.bPreEmpInsp = TRUE;
			pFrame1->MarkProc.bFinEmpInsp = TRUE;
		}
		//------------------------------------------
	}
	file.Close();
	FindJobNo((LPSTR)(LPCTSTR)strFile, nLength);			// Read the "Job Number"
	FindDeviceType((LPSTR)(LPCTSTR)strFile, nLength);		// Read the "Lob Number" and the "OCR Character"

	//OCR Check
	int bRet = TRUE;
	if(pFrame1->nFontType == 2)
		pFrame1->pErrShoot.m_LbFontType.SetText("Apple Font");
	else if(pFrame1->nFontType == 1)
		pFrame1->pErrShoot.m_LbFontType.SetText("New Font");
	else
		pFrame1->pErrShoot.m_LbFontType.SetText("Old Font");

	if(pFrame1->nFontType != pFrame1->nFontOld)
	{
		if(pFrame1->bABoard)
		{
			pFrame1->Board.Insp2.LoadFont();
			bRet = pFrame1->Board.Insp2.MyOCR.FontReLoad();
		}
		else
		{
			pFrame1->MBoard.Insp2.LoadFont();
			bRet = pFrame1->MBoard.Insp2.MyOCR.FontReLoad();
		}
		bRet = pFrame1->MarkProc.MarkOCR.FontReLoad();	
	}
	
	FindInMarkSkip(strFile);
	strFile.ReleaseBuffer();
}

void CLanInterface::FindInMarkSkip(CString strBuff)
{
	int nPos = 0;
	int nNum = 1;
	CString strChar = strBuff;
	CString strRead;
	strChar.Format("%s",strBuff);
	int nLength = strChar.GetLength();
	if( nLength > 512 || Wconfig.nInMarkSkipPos <= 0 )
	{
		m_bInMarkSkip = FALSE;
		return;
	}

	nNum = 0;
	for( int i = 0; i < nLength; i++ )
	{
		nPos = strChar.Find(",",i);
		if( nPos == -1 )
		{//마지막 일때....
			strRead = strChar.Left(nLength - 1);
			if( -1 != strRead.Find(Wconfig.strInMarkSkipChar) )
				m_bInMarkSkip = TRUE;
			else
				m_bInMarkSkip = FALSE;
			return;
		}
		
		if( nNum != Wconfig.nInMarkSkipPos -1 )
		{
			strChar = strChar.Right(strChar.GetLength() - 1 - nPos);
			nNum++;
			i = 0;
			nLength = strChar.GetLength();

			if( nNum >= Wconfig.nInMarkSkipPos - 1 && nLength < Wconfig.strInMarkSkipChar.GetLength() )
			{
				m_bInMarkSkip = FALSE;
				return;
			}

			continue;
		}
		else
		{
			strRead = strChar.Left(nPos);
			if( strRead == Wconfig.strInMarkSkipChar )
				m_bInMarkSkip = TRUE;
			else
				m_bInMarkSkip = FALSE;

			return;
		}
	}

}

void CLanInterface::FindJobOcr(char* pFile,int nLength)
{
}

CString Total_LotName_Old = _T("");
int ex_LotCol ;
int ex_LotRow ;
void CLanInterface::FindJobNo(char* pFile,int nLength)
{

	char buf[2];
	memset(buf,0,2);
	char Lotbuf[100];	memset(Lotbuf, 0, 100);	
	//memcpy

	///////////////////////////////////////////////////////////////////////////////////////////////
	// JC#19,19,08,20,B37297,7EBJ490RQY5N,N7EB
	//	==> JC#19 : 잡 번호는 반드시 JC# 다음의 두자리 정수이다.
	///////////////////////////////////////////////////////////////////////////////////////////////
	//JC#31,31,08,20,BAA44205,aafasdjRA,MAEB,7918
	for(int i = 0; i < nLength; i++)
	{
		if( (pFile[i]=='J') && (pFile[i+1] == 'C') && (pFile[i+2]=='#') ) 
		{
			buf[0] = pFile[i+3];
			buf[1] = pFile[i+4];

			break;
		}
	}

	

	bool bexit;
	char LotCol[30];	memset(LotCol, 0, 30);	
	char LotRow[30];	memset(LotRow, 0, 30);	
	int scnt	= 0;
	bexit	= false;
	for(int i = 0; i < nLength; i++)
	{
		if( bexit ) 
			break;
		
		if( (pFile[i]=='J') && (pFile[i+1] == 'C') && (pFile[i+2] == '#') && (pFile[i+5] == ',') )
		{
			for(int m = i+6; m < nLength; m++)
			{				
				if( bexit )
					break;
				
				if( pFile[m] == ',')
					scnt++;
				if( scnt == 1 ) 
				{
					for(int k = m+1, n=0; k < nLength; k++, n++)
					{
						if( pFile[k] == ',')
						{
							bexit = true;
							break;							
						}
						
						LotCol[n] = pFile[k];  						
					}
				}
	
				
			}
		}
	}
	scnt	= 0;
	bexit	= false;
	for(int i = 0; i < nLength; i++)
	{
		if( bexit ) 
			break;
		
		if( (pFile[i]=='J') && (pFile[i+1] == 'C') && (pFile[i+2] == '#') && (pFile[i+5] == ',') )
		{
			for(int m = i+6; m < nLength; m++)
			{				
				if( bexit )
					break;
				
				if( pFile[m] == ',')
					scnt++;

				if( scnt == 2 ) 
				{
					for(int k = m+1, n=0; k < nLength; k++, n++)
					{
						if( pFile[k] == ',')
						{
							bexit = true;
							break;							
						}
						
						LotRow[n] = pFile[k];  						
					}
				}				
				
			}
		}
	}	
/////////////////////////////////////////////////////////////////////////

	for(int j = 0; j < nLength; j++)
	{
		if(pFile[j] ==   0x0d) 
		{
			break;
		}
		Lotbuf[j] = pFile[j];
	}
	
	Total_LotName = Lotbuf;	
	if(m_babo_Juns == 1)
	{
		Total_LotName_Old =Total_LotName;
	}

    ex_LotCol = atoi(LotCol);
	ex_LotRow = atoi(LotRow);
    JobNo = atoi(buf);


}


CString oldstrJob="";
CString	ex_LotDevice_Old ;
CString	ex_LotWorker_Old ;
extern int m_TestRun;
void CLanInterface::FindDeviceType(char* pFile,int nLength)
{
	//////////////////////////////////////////////////////////////////////////
	CString strTotal;
	strTotal.Empty();
	for( int nL=0; nL<nLength-1; ++nL )
	{
		strTotal += pFile[nL];
	}

	BOOL bLogging = FALSE;
	if( strTotal != pFrame1->m_strToVILogging )
	{
		pFrame1->m_strToVILogging = strTotal;
		bLogging = TRUE;

		CString strMsg;
		strMsg.Format("[ToVi] Total Data :: [%s]", strTotal );
		pFrame1->WriteLog(strMsg);
	}

	int scnt;
	bool bexit;
//	char Old_Total_pFile[100]; memset(Old_Total_pFile,0,100); 
	char Lotbuf[100];	memset(Lotbuf, 0, 100);	
	char LotWorker[100]; memset(LotWorker,0,100);
	char Ocrbuf[100];	memset(Ocrbuf, 0, 100);
	char MarkOcrbuf[100];	memset(MarkOcrbuf, 0, 100);
	char LotDevice[100];	memset(LotDevice, 0, 100);
	char MultiReadOCRBuf[100];	memset(MultiReadOCRBuf, 0, 100);
	BOOL bIsSpace = FALSE;
	//////////////////////////////////////////////////////////////////////////////
	// 리젝 데이터들의 폴더 이름 선언
	//////////////////////////////////////////////////////////////////////////////
	CString Cam[2] = {"D:\\REJIMAGE\\FINALVISION", "D:\\REJIMAGE\\PREVISION"};
	int cntDel = 0;
	
	///////////////////////////////////////////////////////////////////////////////////////////////
	// JC#31,31,08,20,B44205,AEB0813GMYRA,MAEB,7918
	//	==> 7EBJ490RQY5N : Lot Number
	///////////////////////////////////////////////////////////////////////////////////////////////	
	// [#1]
	scnt	= 0;
	bexit	= false;
	for(int i = 0; i < nLength; i++)
	{
		if( bexit ) 
			break;
		
		if( (pFile[i]=='J') && (pFile[i+1] == 'C') && (pFile[i+2] == '#') && (pFile[i+5] == ',') )
		{
			for(int m = i+6; m < nLength; m++)
			{				
				if( bexit )
					break;
				
				if( pFile[m] == ',')
					scnt++;
				if( scnt == 4 ) 
				{
					for(int k = m+1, n=0; k < nLength; k++, n++)
					{
						if( pFile[k] == ' ')
						{
							bIsSpace = TRUE;
						}
						if( pFile[k] == ',')
						{
							bexit = true;
							break;							
						}
						if( !bIsSpace )
						{
							MultiReadOCRBuf[n] = pFile[k];
						}					
						Lotbuf[n] = pFile[k];  						
					}
				}
			}
		}
	}
	///////////////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////////////
	// [#2]
	scnt	= 0;
	bexit	= false;
	for(int i = 0; i < nLength; i++)
	{
		if( bexit ) 
			break;

		if( (pFile[i]=='J') && (pFile[i+1] == 'C') && (pFile[i+2] == '#') && (pFile[i+5] == ',') )
		{
			for(int m = i+6; m < nLength; m++)
			{				
				if( bexit )
					break;
				
				if( pFile[m] == ',')
					scnt++;
				
				
				
				if( scnt == 3 ) 
				{
					for(int k = m+1, n=0; k < nLength; k++, n++)
					{
						if( pFile[k] == ',')
						{
							bexit = true;
							break;							
						}
						
						LotWorker[n] = pFile[k];  						
					}
				}
				
			}
		}
	}
	///////////////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////////////
	// [#3]
	scnt	= 0;
	bexit	= false;
	for(int i = 0; i < nLength; i++)
	{
		if( bexit ) 
			break;
		
		if( (pFile[i]=='J') && (pFile[i+1] == 'C') && (pFile[i+2] == '#') && (pFile[i+5] == ',') )
		{
			for(int m = i+6; m < nLength; m++)
			{				
				if( bexit )
					break;
				
				if( pFile[m] == ',')
					scnt++;
				
		
				
				if( scnt == 6 ) 
				{
					for(int k = m+1, n=0; k < nLength; k++, n++)
					{
						if( pFile[k] == ',')
						{
							bexit = true;
							break;							
						}

						LotDevice[n] = pFile[k];  						
					}
				}
			}
		}
	}	
 	///////////////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////////////
	// [#4]
	scnt	= 0;
	bexit	= false;
	for(int i = 0; i < nLength; i++ )
	{
		if( bexit )
			break;

		if( (pFile[i] == 'J') && (pFile[i+1] == 'C') &&	(pFile[i+2] == '#') && (pFile[i+5]==',') )
		{
			for(int m = i+6; m < nLength; m++)
			{				
				if( bexit )
					break;

				if( pFile[m] == ',')
					scnt++;
				
				if( scnt == 5 ) 
				{
					for(int k = m+1, n=0; k < nLength; k++, n++)
					{
					//	if( pFile[k] == 0x0d )
						if( pFile[k] == ',' )
						{
							bexit = true;
							break;							
						}
						Ocrbuf[n] = pFile[k];  	  						
					}
				}
			}		
		}
	}
	//////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////
	// [#5]

    //////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////
	// [#6]

	scnt	= 0;
	bexit	= false;
	
	for(int i = 0; i < nLength; i++)
	{
		if( bexit ) 
			break;
		if( (pFile[i]=='J') && (pFile[i+1] == 'C') && (pFile[i+2] == '#') && (pFile[i+5] == ',') )
		{
			for(int m = i+6; m < nLength; m++)
			{				
				if( bexit )
					break;

				if( pFile[m] == ',')
					scnt++;

				if( scnt == 7 ) 
				{
					for(int k = m+1, n=0; k < nLength; k++, n++)
					{
						if( pFile[k] == 0x0d || pFile[k] == ',')
						{
							bexit = true;
							break;							
						}
						//NEWBAK OCR CHAR NUMBER MODIFY
						if( theApp.stOCRMENUALNUM.bOcrMenualNum != true)
						{
							if(pFile[k] == 'Y')
							{
								m_bReadMultiReadOCR = 1;
							}
							else
								m_bReadMultiReadOCR = 0;
						}
						else 
						{
							if( theApp.stOCRMENUALNUM.bOcr_4_8 == true )
								m_bReadMultiReadOCR = 1;
							else 
								m_bReadMultiReadOCR = 0;
						}

					}
				}
			}
		}
	}
	
	///////////////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////////////
	// [#7]
	scnt	= 0;
	bexit	= false;
	int MarkOcrNum = 0;
	
	for(int i = 0; i < nLength; i++ )
	{
		if( bexit )
			break;
		
		if( (pFile[i] == 'J') && (pFile[i+1] == 'C') &&	(pFile[i+2] == '#') && (pFile[i+5]==',') )
		{
			for(int m = i+6; m < nLength; m++)
			{				
				if( bexit )
					break;
				
				if( pFile[m] == ',')
					scnt++;
				
				if( scnt == 8 ) 
				{
					for(int k = m+1, n=0; k < nLength; k++, n++)
					{
						//	if( pFile[k] == 0x0d )
						if( pFile[k] == ',' )
						{
							bexit = true;
							break;							
						}
						MarkOcrbuf[n] = pFile[k]; 
						MarkOcrNum++;
					}
				}
			}		
		}
	}
		///////////////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////////////
	// [#8]
	scnt	= 0;
	bexit	= false;
	
	for(int i = 0; i < nLength; i++ )
	{
		if( bexit )
			break;
		
		if( (pFile[i] == 'J') && (pFile[i+1] == 'C') &&	(pFile[i+2] == '#') && (pFile[i+5]==',') )
		{
			for(int m = i+6; m < nLength; m++)
			{				
				if( bexit )
					break;
				
				if( pFile[m] == ',')
					scnt++;
				
				if( scnt == 9 ) 
				{
					for(int k = m+1, n=0; k < nLength; k++, n++)
					{
						//	if( pFile[k] == 0x0d )
						if( pFile[k] == ',' )
						{
							bexit = true;
							break;							
						}
						pFrame1->nFontOld = pFrame1->nFontType;
						if(pFile[k] == 'A')
							pFrame1->nFontType = 2;	
						else if(pFile[k] == 'Y')
							pFrame1->nFontType = 1;	
						else
							pFrame1->nFontType = 0;
					
					}
				}
			}		
		}
	}

	ex_LotDevice = LotDevice;

	
	ex_LotWorker = LotWorker;	
	strLot = Lotbuf;
	m_babo_Juns = 0;

	if(strLot != oldstrJob)
	{
		if(strLotCmp == 1)
		{   
			m_TestRun  = 0;	
		}
		else if(strLotCmp == 0)
		{
			strLotCmp = 1;
		}
		m_babo_Juns = 1;		
		ex_LotDevice_Old = ex_LotDevice ;
		ex_LotWorker_Old = ex_LotWorker ;
		oldstrJob		= strLot;

		RejImgCount		= 0;
		OutRejImgCount	= 0;

		if(theApp.MarkPkg.ElimateDay <= 0 ||
			theApp.MarkPkg.ElimateDay > 10000)
			theApp.MarkPkg.ElimateDay = 1000;
		pImgScrnView2->ImageUpdate();
	}
	strOcr = Ocrbuf;
	CString strOcr2;
	strOcr2 = MarkOcrbuf;
	strMultiOcrChar =  MultiReadOCRBuf;
	
	if( m_bReadMultiReadOCR == 1 )
	{
		if( !bIsSpace )
		{
			theApp.MarkPkg.InspOcrNum = strMultiOcrChar.GetLength() - 2;
		}
		else
		{
			theApp.MarkPkg.InspOcrNum = strMultiOcrChar.GetLength() + 1;
		}
		// 자리수 제한  ( SetStdChar() 루틴에서 짤림 현상 발생 )
		if( theApp.MarkPkg.InspOcrNum >= MAX_OCR_NUM )
			theApp.MarkPkg.InspOcrNum = MAX_OCR_NUM;
	}
	else
	{

		if(strOcr.GetLength() != 4)
			theApp.MarkPkg.InspOcrNum = strOcr.GetLength();
		else
			theApp.MarkPkg.InspOcrNum = 4;
	}


	CString strCaption;
	CString strCaption2;
	
	CString strParsing1;
	CString strParsing2;
	CString strParsing3;

	//////////////////////////////////////////////////////////////////////////
	if( pFrame1->LanInface.m_bReadMultiReadOCR == 1 )
	{
		strCaption += 	theApp.MarkPkg.ManualOcrChar[0] = strOcr.GetAt(0);
	}
	for( int xx = 0 ; xx < theApp.MarkPkg.InspOcrNum ; xx++ )
	{
		if( m_bReadMultiReadOCR == 1 )
		{
			if( xx == theApp.MarkPkg.InspOcrNum - 1 )
				break;
			strCaption += 	theApp.MarkPkg.ManualOcrChar[xx + 1] = strMultiOcrChar.GetAt(xx);
		}
		else
		{
			strCaption += 	theApp.MarkPkg.ManualOcrChar[xx] = strOcr.GetAt(xx);
		}
	}

	pFrame1->m_DlgOcrDataInfo.SetOcrDisplayData( strCaption );	
	pFrame1->m_ocr.Format("%s", strCaption);

	if( bLogging )
	{
		CString strMsg;
		strMsg.Format("[ToVi] SetOcrDisplayData :: [%s]", strCaption);
		pFrame1->WriteLog(strMsg);
	}

	if(theApp.MarkPkg.nMarkLineOCRNum < 1)
		return;
	
	for(int xx = 0 ; xx <MarkOcrNum ; xx++ )
	{
		if(xx < theApp.MarkPkg.nMarkLineOCRNum)
			strParsing1 += strOcr2.GetAt(xx);
		else if( (xx >= theApp.MarkPkg.nMarkLineOCRNum) && (xx < theApp.MarkPkg.nMarkLineOCRNum+3) )
			strParsing2 += strOcr2.GetAt(xx);
		else 
			strParsing3 += strOcr2.GetAt(xx);
		
		strCaption2 += strOcr2.GetAt(xx);
	}
	
	pFrame1->m_DlgMarkOcrDataInfo.SetMarkOcrDisplayData( strParsing1 + _T("\n") + strParsing2+ _T(" ") + strParsing3 );	// Mark OCR check
	pFrame1->m_MarkOCR.Format("%s", strCaption2);

	if( bLogging )
	{
		CString strMsg;
		strMsg.Format("[ToVi] SetMarkOcrDisplayData :: [%s][%s][%s]", strParsing1, strParsing2, strParsing3);
		pFrame1->WriteLog(strMsg);
	}
}


#define _FIXNUM 11

void CLanInterface::MakeResHeader(char* pFile,int DefectCnt)
{
	char chJobNo[2],TempJobNo[4]; 
	char chDefCnt[3],TempDecCnt[3];
    memset(chJobNo   ,0,2);
	memset(TempJobNo ,0,4);
	memset(chDefCnt  ,0,3);
	memset(TempDecCnt,0,3);

	_itoa(JobNo,TempJobNo,10);
    if(JobNo<=9) 
	{
		chJobNo[0] = '0'; 
		chJobNo[1] = TempJobNo[0]; 
	}
	else 
	{
		chJobNo[0] = TempJobNo[0]; 
		chJobNo[1] = TempJobNo[1]; 
	}

	if(DefectCnt > 999)		// Error Exception
		DefectCnt = 999;
	if(DefectCnt < 0)
		DefectCnt = 0;

	_itoa(DefectCnt,TempDecCnt,10);
    if(DefectCnt<=9) 
	{
		chDefCnt[0] = '0';
		chDefCnt[1] = '0';
		chDefCnt[2] = TempDecCnt[0]; 
	}
	else if(DefectCnt<=99) 
	{
		chDefCnt[0] = '0';
		chDefCnt[1] = TempDecCnt[0];
		chDefCnt[2] = TempDecCnt[1]; 
	}
	else
	{
		chDefCnt[0] = TempDecCnt[0];
		chDefCnt[1] = TempDecCnt[1];
		chDefCnt[2] = TempDecCnt[2]; 
	}

	pFile[0] = 'I';	        pFile[1] = 'R';         pFile[2] = '#';
	pFile[3] = chJobNo[0];	pFile[4] = chJobNo[1];  pFile[5] =',';
	pFile[6] = chDefCnt[0]; pFile[7] = chDefCnt[1]; pFile[8] = chDefCnt[2]; 
	pFile[9] = ',';
}

void CLanInterface::MakeDefPosdata(char* buf,int data,int DefectCnt)
{
    char Temp[6];
	memset(Temp,0,6);
	_itoa(data,Temp,10);

    if(data<=9) 
	{
		buf[0] = '0';
		buf[1] = '0';
		buf[2] = Temp[0]; 
	}

	else if(data<=99) 
	{
		buf[0] = '0';
		buf[1] = Temp[0];
		buf[2] = Temp[1]; 
	}
	else
	{
		buf[0] = Temp[0];
		buf[1] = Temp[1];
		buf[2] = Temp[2]; 
	}

}
void CLanInterface::MakeResData(char* pFile,int* ResData,int DefectCnt)
{
   
	  char Posdata[3];
	  memset(Posdata,0,3);
      for(int m=0; m<DefectCnt; m++)
	  {
		  MakeDefPosdata(Posdata,ResData[m],DefectCnt);
		  pFile[_FIXNUM-1 +m*3]  = Posdata[0];
		  pFile[_FIXNUM-1+1+m*3] = Posdata[1];
		  pFile[_FIXNUM-1+2+m*3] = Posdata[2];
	  }
}

void CLanInterface::WriteFinalVisData(int  *ResData ,int DefectCnt)
{
    CFile file;
	CFileException e;
	CString strPathName,strTemp;
	
	//dihans_ 통신 파일 패스 변경
	//strPathName.Format("C:\\To handler\\FvData.txt");	
	CString strMsg;
	strPathName = Wconfig.strFvDataPath;
	CFileFind fFind;

	char *pFile;
	pFile = NULL;
	pFile = new char[_FIXNUM+DefectCnt*3];				
	memset(pFile,0,sizeof(char) * _FIXNUM+DefectCnt*3);			
    MakeResHeader(pFile,DefectCnt);			
	MakeResData(pFile,ResData,DefectCnt);			
	pFile[_FIXNUM+DefectCnt*3 -1] = 0x0d;			
    HANDLE hFile;
	DWORD  Dwdatasu;
//	if(hFile != CreateFile(strPathName.operator LPCTSTR(),GENERIC_WRITE ,(DWORD)0,NULL,CREATE_ALWAYS ,(DWORD)0,NULL))
	hFile = CreateFile(strPathName.operator LPCTSTR(),GENERIC_WRITE ,(DWORD)0,NULL,CREATE_ALWAYS ,FILE_ATTRIBUTE_NORMAL,NULL);
	if(INVALID_HANDLE_VALUE == hFile)
		return;
	if(FALSE == WriteFile(hFile,pFile,_FIXNUM+DefectCnt*3,&Dwdatasu,NULL))
	{
		CloseHandle(hFile);
		return; 
	}
	delete[] pFile;
	CloseHandle(hFile);
	pFile =NULL;
}


void CLanInterface::WritePreVisData(int *ResData,int DefectCnt)
{
    CFile file;
	CFileException e;
	CString strPathName,strTemp;
	
	strPathName.Format("C:\\To handler\\PvData.txt");

//	pFrame1->WriteLog("pvdata Write");

	//dihans_ 통신 파일 패스 변경
	CString strMsg;
//	strPathName = Wconfig.strPvDataPath;
	CFileFind fFind;
	
	char *pFile;
	pFile = NULL;

	pFile = new char[_FIXNUM+DefectCnt*3];
	memset(pFile,0,sizeof(char) * _FIXNUM+DefectCnt*3);
    MakeResHeader(pFile,DefectCnt);
	MakeResData(pFile,ResData,DefectCnt);
	pFile[_FIXNUM+DefectCnt*3 -1] = 0x0d;
	//file.Write(pFile, sizeof(char) * _FIXNUM+DefectCnt*3);
    HANDLE hFile;
	DWORD  Dwdatasu;
	hFile=CreateFile(strPathName.operator LPCTSTR(),GENERIC_WRITE ,(DWORD)0,NULL,CREATE_ALWAYS ,FILE_ATTRIBUTE_NORMAL,NULL);
	if(INVALID_HANDLE_VALUE == hFile)
		return;
	if(FALSE == WriteFile(hFile,pFile,_FIXNUM+DefectCnt*3,&Dwdatasu,NULL))
	{
		CloseHandle(hFile);
		return;
	}
	CloseHandle(hFile);
	delete[] pFile;
	pFile =NULL;

		//dihans_170216 , PvDataEdge.txt 쓰기
	strPathName.Format("C:\\To handler\\PvDataEdge.txt");
	pFile = new char[1];
	if(pFrame1->MBoard.Insp2.m_nPreEdgeNgNum > 0)
		pFile[0] = '1';
	else
		pFile[0] = '0';

   	hFile=CreateFile(strPathName.operator LPCTSTR(),GENERIC_WRITE ,(DWORD)0,NULL,CREATE_ALWAYS ,FILE_ATTRIBUTE_NORMAL,NULL);
	if(INVALID_HANDLE_VALUE == hFile)
		return;
	if(FALSE == WriteFile(hFile,pFile,1,&Dwdatasu,NULL))
	{
		CloseHandle(hFile);
		delete[] pFile;	
		pFrame1->WriteLog("Pre-vision data write fail...");
		return;
	}
	CloseHandle(hFile);
	delete[] pFile;
	pFile = NULL;

	pFrame1->WriteLog("Pre-vision data write success...");


}

//////////////////////////////////////////////////////////////////////////////////
//	removeDir:
//	간단한 삭제 루틴
//	입력된 폴더 하위의 모든 파일을 삭제한다.
//	파일이 아닌 폴더를 찾았을 경우 하위 폴더명으로 스스로를 재귀호출하여
//	파일이 나올때까지 검색하여 삭제한다.
//////////////////////////////////////////////////////////////////////////////////
void CLanInterface::removeDir(CString strDir)
{
// 	CFileFind finder;
//     BOOL bWorking = TRUE;
// 	CString strDirFile = strDir + CString("\\*.*");
// 
//     bWorking = finder.FindFile(strDirFile);
// 	
//     while( bWorking )
//     {
//         bWorking = finder.FindNextFile();
// 
//         if( finder.IsDots() || ( finder.GetFileName() == "ManualCheck" ) ) 
//             continue;
//         if( finder.IsDirectory() )
//             removeDir(finder.GetFilePath());
//         else
// 			::DeleteFile(finder.GetFilePath());			
// 		
//     }
// 	
//     finder.Close();
// 	
//	::RemoveDirectory(strDir); 
	
}

int CLanInterface::countFolder(CString strPath)
{
	CFileFind findedfile;
	CString currFile;

	BOOL Is_Remain = FALSE;
	int cnt = 0;

	strPath += "\\*.*";

	Is_Remain = findedfile.FindFile(strPath);

	while(Is_Remain)
	{
		Is_Remain = findedfile.FindNextFile();
		currFile = findedfile.GetFileName();
		
		if(findedfile.IsDots() || currFile == "ManualCheck")
			continue;
		if(findedfile.IsDirectory())
			cnt++;
	}
	return cnt;
}

void CLanInterface::searchOldFolder(CString strPath)
{
	CFileFind findedfile;
	CFileStatus cmp_status,cmp_status_A, tmp_status, status;
	CTime t = CTime::GetCurrentTime();
	CTime result_t;
	CTimeSpan elapseTime;
	//int aa,bb,cc,;
	int cur_D = 0,cur_M = 0,cur_Y = 0;
	int minus_D = 0,minus_M = 0, minus_Y = 0;
	CString currFilePath = strPath;
	BOOL Is_remain = FALSE, is_cmp = TRUE;

	cmp_status.m_ctime = 0, status.m_ctime = 0;
	currFilePath += "\\*.*";

	Is_remain = findedfile.FindFile(currFilePath);

	while(Is_remain)
	{
		Is_remain = findedfile.FindNextFile();
																													
		if( ( findedfile.GetFileName() == "." ) || ( findedfile.GetFileName() == ".." ) )
			continue;
		
		if( findedfile.IsDirectory()){
			currFilePath = strPath;
			currFilePath += "\\";
			currFilePath += findedfile.GetFileName();
			
			CFile::GetStatus(currFilePath, status);
		//	if(is_cmp == TRUE)
			{
				cmp_status = status;
				is_cmp = FALSE;
			}
// 			aa = cmp_status.m_mtime.GetDay();
// 			bb = cmp_status.m_mtime.GetMonth();
// 			cc = cmp_status.m_mtime.GetYear();


// 			elapseTime =  t - cmp_status.m_mtime ;
// 
// 			if(theApp.MarkPkg.ElimateDay <  elapseTime.GetDays())
// 			{
// 				cmp_status_A = cmp_status;
// 				removeDir(cmp_status_A.m_szFullName);
// 			}
// 			else
// 			{
// 					
// 			}

		}
		
	}



}

CString CLanInterface::GetLocalIP()
{
	WORD wVersionRequested;
	WSADATA wsaData;
	char name[255];
	CString ip;
	PHOSTENT hostinfo;
	wVersionRequested = MAKEWORD(2,0);

	if(WSAStartup(wVersionRequested,&wsaData) == 0)
	{
	    
		if(gethostname(name,sizeof(name)) == 0)
		{
			if((hostinfo = gethostbyname(name)) != NULL)
			{

				ip = inet_ntoa(*(struct in_addr *)*hostinfo->h_addr_list);
			}
		}

		WSACleanup();
	}
	return ip;
}

/*
void CLanInterface::Auto_Send_Yield()
{
    CTime time(CTime::GetCurrentTime());
	CString MKNO;
	CString ip_address;
	CString  szCam[2];
	CString M_sFolder;
	CString M_sServer_F_Name; 
	int ex_OutLet_Add = 0;
	M_sFolder = szCam[1];	
	M_sFolder.Format("c:\\HitvWork\\");
	if(!SetCurrentDirectory(M_sFolder))
	{     
		CreateDirectory( M_sFolder, NULL );	
	}	
	ip_address = GetLocalIP();
	int EMPTY_RESULT = 0;
	EMPTY_RESULT = EmptyTrayNum();//9f

     
	if(EMPTY_RESULT == (theApp.MarkPkg.TrayColNum * theApp.MarkPkg.TrayRowNum))
	{
		EMPTY_RESULT = 0;
	}

	M_sFolder += "MCSTATUS_[";
	M_sFolder += m_JANGBINUM;
	M_sFolder += "].txt";
	M_sServer_F_Name =M_sFolder.Mid(12,M_sFolder.GetLength());
//	m_HereTxt = sFolder;

	errno_t err;
	FILE * LogFilePtr;
	err = fopen_s(&LogFilePtr, M_sFolder, "w");
	if(  err =! 0) 
	{
		pFrame1->WriteLog(_T("File Open Faill(Auto_Send_Yield)"));
		return;
	}
	

	fseek(LogFilePtr, 0, SEEK_END);
	fprintf(LogFilePtr, "%s",(LPCSTR)m_JANGBINUM);
	fprintf(LogFilePtr, ",%s",(LPCSTR)m_HITSStartTime);	
	fprintf(LogFilePtr, ",%s",(LPCSTR)time.Format("20%y-%m-%d %H:%M:%S"));	
	fprintf(LogFilePtr, ",%s",(LPCSTR)ex_LotWorker_Old);
	fprintf(LogFilePtr, ",%s",(LPCSTR)oldstrJob);	
	fprintf(LogFilePtr, ",%s",(LPCSTR)ex_Device_Name);
	fprintf(LogFilePtr, ",%s",(LPCSTR)ex_LotDevice_Old);	
	fprintf(LogFilePtr, ",%s",(LPCSTR)ip_address);				
													
	if(theApp.MarkPkg.ChkPin1Insp == 1)			
	{											
		if((pFrame1->Desc.DlgDesc1.Align - EMPTY_RESULT -(pFrame1->Desc.DlgDesc1.InRej_PIN-EMPTY_RESULT)) >= 0)
		{              
			ex_OutLet_Add = pFrame1->Desc.DlgDesc1.InRej_PIN-EMPTY_RESULT;
		}
		else 
		{
			ex_OutLet_Add = 0;
		}

		fprintf(LogFilePtr, ",%d,%d,%d,0,%d,%d,%d,0,%d,%d,%d,%d\n",
		    pFrame1->Desc.DlgDesc1.InRej_PIN + pFrame1->Desc.DlgDesc1.InRej-EMPTY_RESULT,  //PreTotal       1
			pFrame1->Desc.DlgDesc1.InRej,                                                  //OCR            3
			pFrame1->Desc.DlgDesc1.InRej_PIN-EMPTY_RESULT,                                 //Pin            2
		    pFrame1->Desc.DlgDesc1.OutRej - EMPTY_RESULT- ex_OutLet_Add,                                  //FinalTotal     5
			pFrame1->Desc.DlgDesc1.Align - EMPTY_RESULT - ex_OutLet_Add,                                   //M_Align        6
			pFrame1->Desc.DlgDesc1.Broken,                                                 //Broken         7
			pFrame1->Desc.DlgDesc1.Scratch,	                                               //Scratch        9 
			pFrame1->Desc.DlgDesc1.OverPrint,                                              //OverPrint      10
            pFrame1->Desc.DlgDesc1.MarkPos,                                                //Mark Pos       11
			pFrame1->Desc.DlgDesc1.MarkAngle  	                                           //MarkAngle      12
			);
	}
	else 
	{
		if((pFrame1->Desc.DlgDesc1.Align - EMPTY_RESULT -(pFrame1->Desc.DlgDesc1.InRej-EMPTY_RESULT)) > 0)
		{
			ex_OutLet_Add = pFrame1->Desc.DlgDesc1.InRej-EMPTY_RESULT;
		}
		else 
		{
			ex_OutLet_Add = 0;
		}
		fprintf(LogFilePtr, ",%d,%d,%d,0,%d,%d,%d,0,%d,%d,%d,%d\n",
		    pFrame1->Desc.DlgDesc1.InRej_PIN + pFrame1->Desc.DlgDesc1.InRej-EMPTY_RESULT,  //PreTotal       1
			pFrame1->Desc.DlgDesc1.InRej-EMPTY_RESULT,                                     //OCR            3
			pFrame1->Desc.DlgDesc1.InRej_PIN,                                               //Pin            2
		    pFrame1->Desc.DlgDesc1.OutRej - EMPTY_RESULT-ex_OutLet_Add,                     //FinalTotal     5
			pFrame1->Desc.DlgDesc1.Align - EMPTY_RESULT -ex_OutLet_Add,	//M_Align        6		
			pFrame1->Desc.DlgDesc1.Broken,                                                 //Broken         7
			pFrame1->Desc.DlgDesc1.Scratch,	                                               //Scratch        9 
			pFrame1->Desc.DlgDesc1.OverPrint,                                              //OverPrint      10
            pFrame1->Desc.DlgDesc1.MarkPos,                                                //Mark Pos       11
			pFrame1->Desc.DlgDesc1.MarkAngle	                                           //MarkAngle      12
			);
	}
	fclose(LogFilePtr);		                                                               
//	SetTimer(0,1000,NULL);
	SendGPD(M_sFolder,M_sServer_F_Name);
}
*/

void CLanInterface::Auto_Send_Yield()
{
	CTime time(CTime::GetCurrentTime());

// 	CString strTemp;
// 	strTemp.Format("%s",(LPCSTR)time.Format("20%y-%m-%d %H:%M:%S"));

	CString MKNO;
	CString ip_address;
	CString  szCam[2];
	CString M_sFolder;
	CString M_sServer_F_Name; 
	int ex_OutLet_Add = 0;
	M_sFolder = szCam[1];	
	M_sFolder.Format("c:\\HitvWork\\");
	if(!SetCurrentDirectory(M_sFolder))
	{     
		CreateDirectory( M_sFolder, NULL );	
	}	
	ip_address = GetLocalIP();
	int EMPTY_RESULT = 0;
	EMPTY_RESULT = EmptyTrayNum();//9f


	if(EMPTY_RESULT == (theApp.MarkPkg.TrayColNum * theApp.MarkPkg.TrayRowNum))
	{
		EMPTY_RESULT = 0;
	}

	M_sFolder += "MCSTATUS_[";
	M_sFolder += m_JANGBINUM;
	M_sFolder += "].txt";
	M_sServer_F_Name =M_sFolder.Mid(12,M_sFolder.GetLength());
	//	m_HereTxt = sFolder;

	FILE * LogFilePtr;
	if((LogFilePtr = fopen(M_sFolder, "w")) == NULL) return;

	fseek(LogFilePtr, 0, SEEK_END);
	fprintf(LogFilePtr, "%s",(LPCSTR)m_JANGBINUM);
	fprintf(LogFilePtr, ",%s",(LPCSTR)m_HITSStartTime);	
	fprintf(LogFilePtr, ",%s",(LPCSTR)time.Format("20%y-%m-%d %H:%M:%S"));	
	fprintf(LogFilePtr, ",%s",(LPCSTR)ex_LotWorker_Old);
	fprintf(LogFilePtr, ",%s",(LPCSTR)oldstrJob);	
	fprintf(LogFilePtr, ",%s",(LPCSTR)ex_Device_Name);
	fprintf(LogFilePtr, ",%s",(LPCSTR)ex_LotDevice_Old);	
	fprintf(LogFilePtr, ",%s",(LPCSTR)ip_address);				

	if(theApp.MarkPkg.ChkPin1Insp == 1)			
	{											
		if((pFrame1->Desc.DlgDesc1.Align - EMPTY_RESULT -(pFrame1->Desc.DlgDesc1.InRej_PIN-EMPTY_RESULT)) >= 0)
		{              
			ex_OutLet_Add = pFrame1->Desc.DlgDesc1.InRej_PIN;
		}
		else 
		{
			ex_OutLet_Add = 0;
		}

		fprintf(LogFilePtr, ",%d,%d,%d,0,%d,%d,%d,0,%d,%d,%d,%d,%d\n",
			pFrame1->Desc.DlgDesc1.InRej_PIN + pFrame1->Desc.DlgDesc1.InRej - EMPTY_RESULT,  //PreTotal       1
			pFrame1->Desc.DlgDesc1.InRej - EMPTY_RESULT,                                     //OCR            3
			pFrame1->Desc.DlgDesc1.InRej_PIN,												 //Pin            2
			pFrame1->Desc.DlgDesc1.OutRej - EMPTY_RESULT,                                    //FinalTotal     5
			pFrame1->Desc.DlgDesc1.Align - EMPTY_RESULT,                                     //M_Align        6
			pFrame1->Desc.DlgDesc1.Broken,                                                   //Broken         7
			pFrame1->Desc.DlgDesc1.Scratch,	                                                 //Scratch        9 
			pFrame1->Desc.DlgDesc1.OverPrint,                                                //OverPrint      10
			pFrame1->Desc.DlgDesc1.MarkPos,                                                  //Mark Pos       11
			pFrame1->Desc.DlgDesc1.MarkAngle,  	                                             //MarkAngle      12
			pFrame1->Desc.DlgDesc1.EdgeAlign  	                                             //EdgeAlign      13
			);
	}
	// Ahn - FTP Yield.
	else 
	{ 
		if((pFrame1->Desc.DlgDesc1.Align - EMPTY_RESULT -(pFrame1->Desc.DlgDesc1.InRej-EMPTY_RESULT)) > 0)
		{
			ex_OutLet_Add = pFrame1->Desc.DlgDesc1.InRej;
		}
		else 
		{
			ex_OutLet_Add = 0;
		}
		fprintf(LogFilePtr, ",%d,%d,%d,0,%d,%d,%d,0,%d,%d,%d,%d,%d\n",
			pFrame1->Desc.DlgDesc1.InRej_PIN + pFrame1->Desc.DlgDesc1.InRej - EMPTY_RESULT,  //PreTotal       1
			pFrame1->Desc.DlgDesc1.InRej - EMPTY_RESULT,                                     //OCR            3
			pFrame1->Desc.DlgDesc1.InRej_PIN,												 //Pin            2
			pFrame1->Desc.DlgDesc1.OutRej - EMPTY_RESULT,									 //FinalTotal     5
			pFrame1->Desc.DlgDesc1.Align - EMPTY_RESULT,								 	 //M_Align        6		
			pFrame1->Desc.DlgDesc1.Broken,													 //Broken         7
			pFrame1->Desc.DlgDesc1.Scratch,	                                                 //Scratch        9 
			pFrame1->Desc.DlgDesc1.OverPrint,                                                //OverPrint      10
			pFrame1->Desc.DlgDesc1.MarkPos,                                                  //Mark Pos       11
			pFrame1->Desc.DlgDesc1.MarkAngle,	                                             //MarkAngle      12
			pFrame1->Desc.DlgDesc1.EdgeAlign  	                                             //EdgeAlign      13
			);
	}
	fclose(LogFilePtr);		                                                               
	/*	SetTimer(0,1000,NULL); */
	SendGPD(M_sFolder,M_sServer_F_Name);
}	 

void CLanInterface::ReadJANGBIFile()
{

    CFile file;
	CFileException e;
	CString strPathName,strTemp;
	
	strPathName.Format("C:\\HitvWork\\DeviceNumber.txt");
	char *pFile;
	pFile = NULL;

	if (!file.Open(strPathName, CFile::modeReadWrite, &e ))
	{
	//	file.Close();
		return;
	}
	DWORD nLength = 7;// file.GetLength();

//	pFile = new char[nLength+1];
//	memset(pFile, 0, sizeof(char) * nLength);
//	file.Read(pFile, sizeof(char) * nLength);
	CString strFile;
	LPTSTR lpBuffer = strFile.GetBuffer(nLength);
	file.Read(lpBuffer,sizeof(char)*nLength);
	file.Close();
	FindJANGBINO((LPSTR)(LPCTSTR)strFile, nLength);			// Read the "Job Number"
	strFile.ReleaseBuffer();
}

void CLanInterface::FindJANGBINO(char * pFile,int  nLength)
{
	char buf[7];
	memset(buf,0,7);
	char Lotbuf[100];	memset(Lotbuf, 0, 100);	
	//memcpy


	for(int j = 0; j < nLength; j++)
	{
		if(pFile[j] ==   0x0d) 
		{
			break;
		}
		Lotbuf[j] = pFile[j];
	}
	m_JANGBINUM = Lotbuf;	

}


void CLanInterface::AllAutoModeCheck()
{
	 CTime time1(CTime::GetCurrentTime());
	 if(pFrame1->AutoProc.bPreAutoMode && pFrame1->AutoProc.bFinAutoMode)
	 {
	
		 m_HITSStartTime=(LPCSTR)time1.Format("20%y-%m-%d %H:%M:%S");	
	 }
	 
}

int m_TestRun = 0;
int m_OneShut = 0;
CTime time_old = CTime::GetCurrentTime();
void CLanInterface::ReadErrorFile(LPVOID lpData)
{		
	
	if(pFrame1->Board.bNoBoard)    
		return;

	//CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
    //CHITSView *pView = (CHITSView *)pFrame->GetActiveView();
	//CHITSApp * pApp = (CHITSApp *)AfxGetApp();
	//CHITSView * pPView = (CHITSView *)pApp->ptrView;
	CHITSView * pView = (CHITSView *)lpData;
	CLanInterface * pLan = (CLanInterface *)lpData;

	CFile file;
	CFileException e;
	CString strPathName,strTemp,ImsiBuffer;
	trace("ReadErrorFile");

	//strPathName.Format("C:\\To Handler\\ErrorData.txt");
	//dihans_ 통신 파일 패스 변경
	CString strMsg;
	//strPathName.Format("%s",m_strErrorDataPath);
	strPathName = pFrame1->LanInface.GetErrorDataPath();//.Format("%s",m_strErrorDataPath);
	CFileFind fFind;
	
	if( FALSE == fFind.FindFile(strPathName) )
	{
		strMsg.Format("%s File does not exist. Using default folder.",strPathName);
		AfxMessageBox(strMsg);
		strPathName.Format("C:\\To handler\\ErrorData.txt");
		if( FALSE == fFind.FindFile(strPathName) )
		{
			strMsg.Format("%s File does not exist. Check file name or route.",strPathName);
			AfxMessageBox(strMsg);
		}
		else
		{
			//m_strErrorDataPath = strPathName;
			pFrame1->LanInface.SetErrorDataPath(strPathName); //check
		}
		
	}
	
	
	
	char *pFile;
	pFile = NULL;
	if (!file.Open(strPathName, CFile::modeReadWrite, &e ))//CFile::shareDenyWrite
	{
		//	e.ReportError();
		return;
	}
	
	DWORD nLength = (DWORD)file.GetLength();
	if( nLength <= 0 )
		return;

	CString strFile;
	LPTSTR lpBuffer = strFile.GetBuffer(nLength);
	file.Read(lpBuffer,sizeof(char)*nLength);
	Str_Parse((LPSTR)(LPCTSTR)strFile,nLength);
	CFileStatus status;
	CTime time;
	if(!file.GetStatus(strPathName,status)) return; 
	time = status.m_mtime;

	if(time != time_old)
	{
		if(!m_OneShut)
		{
			time_old = time;
			if(pView == NULL)
			{
				return;
			}
			m_OneShut = 1;

			trace("ErrorData = %s",str_BackUp);
			if(str_BackUp == _T("RETEST"))
			{
				m_TestRun = 1;
//NEWBAK TEST MODE
				Auto_Send_Yield();
				Auto_Yield();
				AutoYieldReset();
			}
			else
			{
				m_TestRun = 0;
				if(pFrame1->bABoard)
				{
					if(pFrame1->Board.Insp1.m_AutoPopup != TRUE)
					{
						pView->SendMessage(WM_MSG_POPUP,0,0l);
					}					
				}
				else
				{
					if(pFrame1->MBoard.Insp1.m_AutoPopup != TRUE)
					{
						pView->SendMessage(WM_MSG_POPUP,0,0l);
					}	
				}	
			}
		}
	}
	else
	{
		m_OneShut = 0;
	}
	file.Close();
	strFile.ReleaseBuffer();
	
	if(m_File_Remove == 1)
	{
		m_File_Remove = 0;
	}
}

CString CLanInterface::Str_Parse(char *pFile, int nLength)
{

	char Lotbuf[5000];	memset(Lotbuf, 0, 5000);	
	int two = 0; 

	for(int j = 0; j < nLength; j++)
	{
		if(pFile[j] ==  _T('"')) 
		{
			two++;
			if(two == 2)
			{
				break;
			}
		}
		Lotbuf[j] = pFile[j];	
	}
	str_BackUp = Lotbuf;

	str_BackUp = str_BackUp.Mid(1,str_BackUp.GetLength());
//	str_BackUp = str_BackUp.Mid(6,str_BackUp.GetLength());
	return Lotbuf;
}

int CLanInterface::EmptyTrayNum()
{
	int m_TrayColNum = theApp.MarkPkg.TrayColNum;  // 8 
	int m_TrayRowNum = theApp.MarkPkg.TrayRowNum;  //20  
	int Tray_NUM;
	if( (m_TrayColNum * m_TrayRowNum) == 0 )
	{
		m_TrayColNum = 1; 
		m_TrayRowNum = 1; 
	}
	Tray_NUM = atoi(ex_LotDevice_Old) / (m_TrayColNum * m_TrayRowNum);  // Tray 총수량 2 0
	int Total_Tray = (m_TrayColNum * m_TrayRowNum) * Tray_NUM;
	int Portial_Tray_DVC_NUM;
	Portial_Tray_DVC_NUM = atoi(ex_LotDevice_Old) - Total_Tray;//1
	int Empty_RESULT;
	Empty_RESULT = (m_TrayColNum * m_TrayRowNum) - Portial_Tray_DVC_NUM;//159
	if(((atoi(ex_LotDevice_Old) - (m_TrayColNum * m_TrayRowNum)) < (pFrame1->Desc.DlgDesc1.InRej_PIN +pFrame1->Desc.DlgDesc1.InGood)))
	{
		return Empty_RESULT;
	}
		
	if(((atoi(ex_LotDevice_Old) - (m_TrayColNum * m_TrayRowNum)) < (pFrame1->Desc.DlgDesc1.InRej +pFrame1->Desc.DlgDesc1.InGood)))
	{
		return Empty_RESULT;
	}
	return 0;
}

void CLanInterface::AutoYieldReset()
{


	pFrame1->Desc.DlgDesc1.InRej_PIN = 0;
	pFrame1->Desc.DlgDesc1.InGood = 0;
	pFrame1->Desc.DlgDesc1.InRej = 0;
	pFrame1->Desc.DlgDesc1.InTotal = 0;
	pFrame1->Desc.DlgDesc1.InYield = 0;
	pFrame1->Desc.DlgDesc1.InCountUpdate();
	pFrame1->Desc.DlgDesc1.OutRej = 0;
	pFrame1->Desc.DlgDesc1.OutGood = 0;
	pFrame1->Desc.DlgDesc1.OutTotal = 0;
	pFrame1->Desc.DlgDesc1.OutYield = 0;
	pFrame1->Desc.DlgDesc1.OutCountUpdate();
	pFrame1->Desc.DlgDesc1.Align = 0;
	pFrame1->Desc.DlgDesc1.Broken = 0;
	pFrame1->Desc.DlgDesc1.Contrast=0;
	pFrame1->Desc.DlgDesc1.MarkPos = 0;
	pFrame1->Desc.DlgDesc1.MarkAngle = 0;
	pFrame1->Desc.DlgDesc1.Scratch  = 0;
    pFrame1->Desc.DlgDesc1.OverPrint = 0;
    pFrame1->Desc.DlgDesc1.OutDescCountUpdate();
}

void CLanInterface::M_FindConfig(char *pFile, int nLength)
{
	char buf[2];
	int scnt, n = 0;
	bool bexit;
	memset(buf,0,2);
	char Lotbuf[100];	memset(Lotbuf, 0, 100);	
	char Lotbuf_dummy[100];	memset(Lotbuf_dummy, 0, 100);	
	char Lotbuf_id[100];	memset(Lotbuf_id, 0, 100);	
	char Lotbuf_pass[100];	memset(Lotbuf_pass, 0, 100);	
	scnt	= 0;
	bexit	= false;
	for(int i = 0; i < nLength; i++)
	{
		if( bexit ) 
			break;
		if( pFile[i] == ',')
			scnt++;
		if( scnt == 0 ) 
		{
			for(int k = i, n=0; k < nLength; k++, n++)
			{
				if( pFile[k] == ',')
				{
					bexit = true;
					break;							
				}
				
				Lotbuf[n] = pFile[k];  						
			}
		}
		ex_ServerName = Lotbuf;		
	}

	scnt	= 0;
	bexit	= false;

	for(int i = 0; i < nLength; i++)
	{
		if( bexit ) 
			break;
		if( pFile[i] == ',')
			scnt++;
		if( scnt == 1 ) 
		{
			for(int k = i+1, n=0; k < nLength; k++, n++)
			{
				if( pFile[k] == ',')
				{
					bexit = true;
					break;							
				}
					Lotbuf_dummy[n] = pFile[k];  							
			
			}
		}
		ex_FolderName = Lotbuf_dummy;
	}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
	for(int i = 0; i < nLength; i++)
	{
		if( bexit ) 
			break;
		if( pFile[i] == ',')
			scnt++;
		if( scnt == 2 ) 
		{
			for(int k = i+1, n=0; k < nLength; k++, n++)
			{
				if( pFile[k] == ',')
				{
					bexit = true;
					break;							
				}
				Lotbuf_id[n] = pFile[k];  							
				
			}
		}
		m_ftp_ID = Lotbuf_id;
	
	}
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
	for(int i = 0; i < nLength; i++)
	{
		if( bexit ) 
			break;
		if( pFile[i] == ',')
			scnt++;
		if( scnt == 2 ) 
		{
			for(int k = i+1, n=0; k < nLength; k++, n++)
			{
				if( pFile[k] == ',')
				{
					bexit = true;
					break;							
				}
				Lotbuf_id[n] = pFile[k];  							
				
			}
		}
		m_Ftp_PASS = Lotbuf_pass;
	}
	
}

void CLanInterface::M_ReadConfig()
{
	CFile file;
	CFileException e;
	CString strPathName,strTemp;
	
	strPathName.Format("C:\\HitvWork\\SERVERCONFIG.txt");
	char *pFile;
	pFile = NULL;
	
	if (!file.Open(strPathName, CFile::modeReadWrite, &e ))
	{
	//	e.ReportError();
	//	file.Close();
		return;
	}
	DWORD nLength =  (DWORD)file.GetLength();
	pFile = new char[nLength];
	memset(pFile, 0, sizeof(char) * nLength);
	file.Read(pFile, sizeof(char) * nLength);
	
	M_FindConfig(pFile, nLength);			// Read the "Job Number"
	file.Close();
	delete[] pFile;
}

BOOL CLanInterface::SendGPD(CString FileName,CString sServer_F_Name)
{
	
	CFtpConnection* ftpCon = NULL;
	CInternetSession* session;
	BeginWaitCursor();
	session = new CInternetSession(_T("My Session"));
	try
	{
		ftpCon = session->GetFtpConnection(ex_ServerName, m_ftp_ID, m_Ftp_PASS);
	}
	catch(CInternetException* e)
	{
		EndWaitCursor();
	//	MessageBeep(0xFFFFFFFF);
	//	e->ReportError();
		ftpCon = NULL;
		session->Close();
		delete session ;
		e->Delete();
		return FALSE;
	}
	EndWaitCursor();
	CString OriginFTPDir;
	ftpCon->GetCurrentDirectory(OriginFTPDir);
	CString Server ;
	sServer_F_Name = sServer_F_Name.Mid(0,sServer_F_Name.GetLength()-4);
	Server.Format("/%s/%s.txt",ex_FolderName,sServer_F_Name);
	CString Client = FileName;
	try
	{
		ftpCon->PutFile(Client, Server);
	}
	catch(CInternetException* e)
	{
		EndWaitCursor();
	//	MessageBeep(0xFFFFFFFF);
	//	e->ReportError();
		e->Delete();
	}
	EndWaitCursor();
	return TRUE; 
}

/*
void CLanInterface::Auto_Yield()
{
    CTime time(CTime::GetCurrentTime());
	CString MKNO;
	CString ip_address,sServer_F_Name = _T("");
	CString sFolder, szCam[2];
	int ex_OutLet_Add = 0;
	sFolder = szCam[1];	
	sFolder.Format("c:\\HitvWork\\");
	SYSTEMTIME st;
	GetLocalTime(&st);

	sFolder.Format("c:\\HitvWork\\Auto Yeild\\");
	if(!SetCurrentDirectory(sFolder))
	{     
		CreateDirectory(sFolder, NULL);	
	}	

	sFolder.Format("c:\\HitvWork\\Auto Yeild\\%d%d%d\\",st.wYear,st.wMonth,st.wDay);
	if(!SetCurrentDirectory(sFolder))
	{     
		CreateDirectory(sFolder, NULL);	
	}	
	ip_address = GetLocalIP();
	int EMPTY_RESULT = 0;
	EMPTY_RESULT = EmptyTrayNum();

     
	if(EMPTY_RESULT == (theApp.MarkPkg.TrayColNum * theApp.MarkPkg.TrayRowNum))
	{
		EMPTY_RESULT = 0;
	}
//	if((((pFrame1->Desc.DlgDesc1.InRej_PIN + pFrame1->Desc.DlgDesc1.InRej) -EMPTY_RESULT) <=0) ||(pFrame1->Desc.DlgDesc1.OutRej <= 0))
//	{
//		EMPTY_RESULT = 0;
//	}
//	sFolder += "MCSTATUS_[MK";
//	sFolder += m_JANGBINUM;
//	sFolder += "].txt";
	sFolder += oldstrJob;
	sFolder += ".txt";




	sServer_F_Name =sFolder.Mid(12,sFolder.GetLength());

	CString strTitle(_T(""));

//	m_HereTxt = sFolder;
	FILE * LogFilePtr;
	if((fopen_s(&LogFilePtr, sFolder, "w+")) != 0) 
	{
		pFrame1->WriteLog(_T("File Open Error(Auto_Yield1)"));
		return;
	}
	fseek(LogFilePtr, 0, SEEK_END);
	strTitle.Format(_T("MC No : %s, "), m_JANGBINUM);
	//fprintf(LogFilePtr, "%s",(LPCSTR)m_JANGBINUM);
	//fprintf(LogFilePtr, ",%s",(LPCSTR)m_HITSStartTime);	
	//fprintf(LogFilePtr, ",%s",(LPCSTR)time.Format("20%y-%m-%d %H:%M:%S"));	
	//fprintf(LogFilePtr, ",%s",(LPCSTR)ex_LotWorker_Old);
	//fprintf(LogFilePtr, ",%s",(LPCSTR)oldstrJob);	
	//fprintf(LogFilePtr, ",%s",(LPCSTR)ex_Device_Name);
	//fprintf(LogFilePtr, ",%s",(LPCSTR)ex_LotDevice_Old);	
	//fprintf(LogFilePtr, ",%s",(LPCSTR)ip_address);	

	strTitle.Format(_T("MC No : %s, "), m_JANGBINUM);
	fprintf(LogFilePtr, "%s",(LPCSTR)strTitle);

	strTitle.Format(_T("Start Time : %s, "), m_HITSStartTime);
	fprintf(LogFilePtr, "%s",(LPCSTR)strTitle);

	strTitle.Format(_T("End Time : %s, "), time.Format("20%y-%m-%d %H:%M:%S"));
	fprintf(LogFilePtr, "%s",(LPCSTR)strTitle);

	strTitle.Format(_T("OP ID : %s, "), ex_LotWorker_Old);
	fprintf(LogFilePtr, "%s",(LPCSTR)strTitle);

	strTitle.Format(_T("LOT ID : %s, "), oldstrJob);
	fprintf(LogFilePtr, "%s",(LPCSTR)strTitle);

	strTitle.Format(_T("DEVICE : %s, "), ex_Device_Name);
	fprintf(LogFilePtr, "%s",(LPCSTR)strTitle);

	strTitle.Format(_T("Output : %s, "), ex_LotDevice_Old);
	fprintf(LogFilePtr, "%s",(LPCSTR)strTitle);

	strTitle.Format(_T("PC IP : %s, "), ip_address);
	fprintf(LogFilePtr, "%s",(LPCSTR)strTitle);

	if(theApp.MarkPkg.ChkPin1Insp == 1)
	{
		if((pFrame1->Desc.DlgDesc1.Align - EMPTY_RESULT -(pFrame1->Desc.DlgDesc1.InRej_PIN-EMPTY_RESULT)) >= 0)
		{
			ex_OutLet_Add = pFrame1->Desc.DlgDesc1.InRej_PIN-EMPTY_RESULT;
		}
		else 
		{
			ex_OutLet_Add = 0;
		}
		
		fprintf(LogFilePtr, "RESULT - Pre Total : %d, OCR : %d, Pin : %d, 0, Fin Total : %d, Align : %d, BRK : %d, 0, Scratch : %d, Over Print : %d, MK Pos : %d, MK Align : %d \n",
		    pFrame1->Desc.DlgDesc1.InRej_PIN + pFrame1->Desc.DlgDesc1.InRej-EMPTY_RESULT,  //PreTotal       1
			pFrame1->Desc.DlgDesc1.InRej,                                                  //OCR            3
			pFrame1->Desc.DlgDesc1.InRej_PIN-EMPTY_RESULT,                                 //Pin            2
		    pFrame1->Desc.DlgDesc1.OutRej - EMPTY_RESULT- ex_OutLet_Add,                   //FinalTotal     5
			pFrame1->Desc.DlgDesc1.Align - EMPTY_RESULT - ex_OutLet_Add,                   //M_Align        6
			pFrame1->Desc.DlgDesc1.Broken,                                                 //Broken         7
			pFrame1->Desc.DlgDesc1.Scratch,	                                               //Scratch        9 
			pFrame1->Desc.DlgDesc1.OverPrint,                                              //OverPrint      10
            pFrame1->Desc.DlgDesc1.MarkPos,                                                //Mark Pos       11
			pFrame1->Desc.DlgDesc1.MarkAngle	                                           //MarkAngle      12
			);
	}
	else 
	{
		if((pFrame1->Desc.DlgDesc1.Align - EMPTY_RESULT -(pFrame1->Desc.DlgDesc1.InRej-EMPTY_RESULT)) > 0)
		{
			ex_OutLet_Add = pFrame1->Desc.DlgDesc1.InRej-EMPTY_RESULT;
		}
		else 
		{
			ex_OutLet_Add = 0;
		}

		fprintf(LogFilePtr, "RESULT - Pre Total : %d, OCR : %d, Pin : %d, 0, Fin Total : %d, Align : %d, BRK : %d, 0, Scratch : %d, Over Print : %d, MK Pos : %d, MK Align : %d \n",
		    pFrame1->Desc.DlgDesc1.InRej_PIN + pFrame1->Desc.DlgDesc1.InRej-EMPTY_RESULT,  //PreTotal       1
			pFrame1->Desc.DlgDesc1.InRej-EMPTY_RESULT,                                     //OCR            3
			pFrame1->Desc.DlgDesc1.InRej_PIN,											   //Pin            2
		    pFrame1->Desc.DlgDesc1.OutRej - EMPTY_RESULT-ex_OutLet_Add,                    //FinalTotal     5
			pFrame1->Desc.DlgDesc1.Align - EMPTY_RESULT -ex_OutLet_Add,					   //M_Align        6		
			pFrame1->Desc.DlgDesc1.Broken,                                                 //Broken         7
			pFrame1->Desc.DlgDesc1.Scratch,	                                               //Scratch        9 
			pFrame1->Desc.DlgDesc1.OverPrint,                                              //OverPrint      10
            pFrame1->Desc.DlgDesc1.MarkPos,                                                //Mark Pos       11
			pFrame1->Desc.DlgDesc1.MarkAngle	                                           //MarkAngle      12
			);
	}
	fclose(LogFilePtr);	
}
*/

void CLanInterface::Auto_Yield()
{
	CTime time(CTime::GetCurrentTime());
	CString MKNO;
	CString ip_address,sServer_F_Name = _T("");
	CString sFolder, szCam[2], sFolderM; 
	int ex_OutLet_Add = 0;
	sFolder = szCam[1];	
	sFolder.Format("c:\\To Handler\\");
	SYSTEMTIME st;
	GetLocalTime(&st);

	sFolder.Format("c:\\To Handler\\Auto Yield\\");
	if(!SetCurrentDirectory(sFolder))
	{     
		CreateDirectory(sFolder, NULL);	
	}	

	sFolder.Format("c:\\To Handler\\Auto Yield\\%d%d%d\\",st.wYear,st.wMonth,st.wDay);
	if(!SetCurrentDirectory(sFolder))
	{     
		CreateDirectory(sFolder, NULL);	
	}	
	ip_address = GetLocalIP();
	int EMPTY_RESULT = 0;
	EMPTY_RESULT = EmptyTrayNum();


	if(EMPTY_RESULT == (theApp.MarkPkg.TrayColNum * theApp.MarkPkg.TrayRowNum))
	{
		EMPTY_RESULT = 0;
	}
//	if((((pFrame1->Desc.DlgDesc1.InRej_PIN + pFrame1->Desc.DlgDesc1.InRej) -EMPTY_RESULT) <=0) ||(pFrame1->Desc.DlgDesc1.OutRej <= 0))
//	{
//		EMPTY_RESULT = 0;
//	}
//	sFolder += "MCSTATUS_[MK";
//	sFolder += m_JANGBINUM;
//	sFolder += "].txt";
	sFolder += oldstrJob;
	sFolderM = sFolder;//M_Alin
	sFolderM += "_Malign";//M_Alin
	sFolderM += ".txt";//M_Alin
	sFolder += ".txt";

#ifdef _DEBUG
	m_JANGBINUM = _T("1");
	m_HITSStartTime = _T("2");
	ex_LotWorker_Old = _T("3");
	oldstrJob = _T("4");
	ex_Device_Name = _T("5");
	ex_LotDevice_Old = _T("6");
	ip_address = _T("7");
#endif

	sServer_F_Name =sFolder.Mid(12,sFolder.GetLength());
//	m_HereTxt = sFolder;
	FILE * LogFilePtr;
	if((LogFilePtr = fopen(sFolder, "w+")) == NULL) return;

	fseek(LogFilePtr, 0, SEEK_END);
	fprintf(LogFilePtr, "%s",(LPCSTR)m_JANGBINUM);
	fprintf(LogFilePtr, ",%s",(LPCSTR)m_HITSStartTime);	
	fprintf(LogFilePtr, ",%s",(LPCSTR)time.Format("20%y-%m-%d %H:%M:%S"));	
	fprintf(LogFilePtr, ",%s",(LPCSTR)ex_LotWorker_Old);
	fprintf(LogFilePtr, ",%s",(LPCSTR)oldstrJob);	
	fprintf(LogFilePtr, ",%s",(LPCSTR)ex_Device_Name);
	fprintf(LogFilePtr, ",%s",(LPCSTR)ex_LotDevice_Old);	
	fprintf(LogFilePtr, ",%s",(LPCSTR)ip_address);	
	if(theApp.MarkPkg.ChkPin1Insp == 1)
	{
		if((pFrame1->Desc.DlgDesc1.Align - EMPTY_RESULT -(pFrame1->Desc.DlgDesc1.InRej_PIN-EMPTY_RESULT)) >= 0)
		{
			ex_OutLet_Add = pFrame1->Desc.DlgDesc1.InRej_PIN;
		}
		else 
		{
			ex_OutLet_Add = 0;
		}

		fprintf(LogFilePtr, ",%d,%d,%d,0,%d,%d,%d,0,%d,%d,%d,%d,%d\n",
			pFrame1->Desc.DlgDesc1.InRej_PIN + pFrame1->Desc.DlgDesc1.InRej - EMPTY_RESULT,			//PreTotal       1
			pFrame1->Desc.DlgDesc1.InRej - EMPTY_RESULT,											//OCR            3
			pFrame1->Desc.DlgDesc1.InRej_PIN,											//Pin            2
			pFrame1->Desc.DlgDesc1.OutRej - EMPTY_RESULT,								//FinalTotal     5
			pFrame1->Desc.DlgDesc1.Align - EMPTY_RESULT,								//M_Align        6
			pFrame1->Desc.DlgDesc1.Broken,												//Broken         7
			pFrame1->Desc.DlgDesc1.Scratch,												//Scratch        9 
			pFrame1->Desc.DlgDesc1.OverPrint,											//OverPrint      10
			pFrame1->Desc.DlgDesc1.MarkPos,												//Mark Pos       11
			pFrame1->Desc.DlgDesc1.MarkAngle,											//MarkAngle      12
			pFrame1->Desc.DlgDesc1.EdgeAlign  	                                        //EdgeAlign      13
			);
	}
	// Ahn - Auto Yield.
	else 
	{
		if((pFrame1->Desc.DlgDesc1.Align - EMPTY_RESULT - (pFrame1->Desc.DlgDesc1.InRej - EMPTY_RESULT)) > 0)
		{
			ex_OutLet_Add = pFrame1->Desc.DlgDesc1.InRej;
//			ex_OutLet_Add = pFrame1->Desc.DlgDesc1.InRej - EMPTY_RESULT;
		}
		else 
		{
			ex_OutLet_Add = 0;
		}
		fprintf(LogFilePtr, ",%d,%d,%d,0,%d,%d,%d,0,%d,%d,%d,%d,%d\n",
			pFrame1->Desc.DlgDesc1.InRej_PIN + pFrame1->Desc.DlgDesc1.InRej - EMPTY_RESULT,			//PreTotal       1
			pFrame1->Desc.DlgDesc1.InRej - EMPTY_RESULT,											//OCR            3
//			pFrame1->Desc.DlgDesc1.InRej_PIN + pFrame1->Desc.DlgDesc1.InRej - EMPTY_RESULT,
//			pFrame1->Desc.DlgDesc1.InRej - EMPTY_RESULT,
			pFrame1->Desc.DlgDesc1.InRej_PIN,														//Pin            2
			pFrame1->Desc.DlgDesc1.OutRej - EMPTY_RESULT,											//FinalTotal     5
			pFrame1->Desc.DlgDesc1.Align - EMPTY_RESULT ,											//M_Align        6
//			pFrame1->Desc.DlgDesc1.OutRej - EMPTY_RESULT- ex_OutLet_Add,
//			 pFrame1->Desc.DlgDesc1.Align - EMPTY_RESULT - ex_OutLet_Add,
			pFrame1->Desc.DlgDesc1.Broken,															//Broken         7
			pFrame1->Desc.DlgDesc1.Scratch,															//Scratch        9 
			pFrame1->Desc.DlgDesc1.OverPrint,														//OverPrint      10
			pFrame1->Desc.DlgDesc1.MarkPos,															//Mark Pos       11
			pFrame1->Desc.DlgDesc1.MarkAngle,														//MarkAngle      12
			pFrame1->Desc.DlgDesc1.EdgeAlign  													  //EdgeAlign      13
			);
	}
	fclose(LogFilePtr);	

	//	FILE * LogFilePtr_Malign;//M_Alin
	//	if((LogFilePtr_Malign = fopen(sFolderM, "w+")) == NULL) return;//M_Alin
	//	fprintf(LogFilePtr_Malign,"M_algn OK :%d, M_algn ratio : %d\n",	pFrame1->Desc.DlgDesc1.Malign_OK,pFrame1->Desc.DlgDesc1.Malign_ratio);//M_Alin
	//	fclose(LogFilePtr_Malign);//M_Alin
}

void CLanInterface::EndTestEnd()
{
	CString sFolder,EndTEST,szCam[2];
	sFolder = szCam[1];	
	EndTEST.Format("AAAAAAA");
	sFolder.Format("c:\\To Handler\\");
	if(!SetCurrentDirectory(sFolder))
	{     
		CreateDirectory(sFolder, NULL);	
	}	

	sFolder += "ErrorData";
	sFolder += ".txt";
	FILE * LogFilePtr;
	if((fopen_s(&LogFilePtr, sFolder, "w")) != 0) 
	{
		pFrame1->WriteLog(_T("File Open Error(EndTestEnd)"));
		return;
	}
	fseek(LogFilePtr, 0, SEEK_END);
	fprintf(LogFilePtr, "%s",(LPCSTR)EndTEST);
	fclose(LogFilePtr);
}

void CLanInterface::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	if(nIDEvent == 0)
	{
		KillTimer(0);
//		SendGPD(M_sFolder,M_sServer_F_Name);
	}
		

	CWnd::OnTimer(nIDEvent);
}

BOOL CLanInterface::Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CWnd::Create(lpszClassName, lpszWindowName, dwStyle, rect, pParentWnd, nID, pContext);
}

CString CLanInterface::GetErrorDataPath()
{
	return m_strErrorDataPath;
}

void CLanInterface::SetErrorDataPath(CString strPath)
{
	m_strErrorDataPath = strPath;

}


int CLanInterface::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.

	return 0;
}

void CLanInterface::WritePreEmpty()
{
	CFile file;
	CFileException e;
	CString strPathName,strTemp;
	char *pFile;
	pFile =NULL;
	HANDLE hFile;
	DWORD  Dwdatasu;
	int m_TrayColNum = theApp.MarkPkg.TrayColNum;  // 8 
	int m_TrayRowNum = theApp.MarkPkg.TrayRowNum;  //20  
	int nTrayCount = m_TrayColNum*m_TrayRowNum; 

	if(pFrame1->bABoard)
		pFrame1->Board.Insp2.bChkEmpNum = TRUE;
	else
		pFrame1->MBoard.Insp2.bChkEmpNum = TRUE;

	int nEmptyNum = pFrame1->LanInface.EmptyTrayNum();	//빈포켓 개수
	int nRealEmpty = pFrame1->MBoard.Insp2.nEmpCount;

	if(pFrame1->bABoard)
		pFrame1->Board.Insp2.bChkEmpNum = FALSE;
	else
		pFrame1->MBoard.Insp2.bChkEmpNum = FALSE;

	//JW_180705 , Empty.txt 쓰기
	strPathName.Format("C:\\To handler\\Empty.txt");
	pFile = new char[3];



	if(pFrame1->bABoard)
	{
		if(pFrame1->Board.Insp2.bJobStart == FALSE)
		{
			if( pFrame1->Board.Insp2.nEmpCount < nEmptyNum)
			{
				pFile[0] = '"';
				pFile[1] = '1';
				pFile[2] = '"';
			}
			else
			{
				pFile[0] = '"';
				pFile[1] = '0';
				pFile[2] = '"';
				pFrame1->Board.Insp2.bEmpChk = FALSE;
				pFrame1->Board.Insp2.bPreEmpInsp = FALSE;
			}
		}
		else
		{
			pFile[0] = '"';
			pFile[1] = '0';
			pFile[2] = '"';
		}
	}
	else	
	{
		if(pFrame1->MBoard.Insp2.bJobStart == FALSE)
		{
			if( pFrame1->MBoard.Insp2.nEmpCount < nEmptyNum )
			{
				pFile[0] = '"';
				pFile[1] = '1';
				pFile[2] = '"';
			}
			else
			{
				pFile[0] = '"';
				pFile[1] = '0';
				pFile[2] = '"';

				pFrame1->MBoard.Insp2.bEmpChk = FALSE;
				pFrame1->MBoard.Insp2.bPreEmpInsp = FALSE;
				pFrame1->MBoard.Insp2.nEmpCount = 0;
			}
		}
		else
		{
			pFile[0] = '"';
			pFile[1] = '0';
			pFile[2] = '"';
		}
	}



	hFile=CreateFile(strPathName.operator LPCTSTR(),GENERIC_WRITE ,(DWORD)0,NULL,CREATE_ALWAYS ,FILE_ATTRIBUTE_NORMAL,NULL);
	if(INVALID_HANDLE_VALUE == hFile)
		return;
	if(FALSE == WriteFile(hFile,pFile,3,&Dwdatasu,NULL))
	{
		CloseHandle(hFile);
		delete[] pFile;	
		//pFrame1->WriteLog("Pre-Empty data write fail...");
		return;
	}
	CloseHandle(hFile);
	delete[] pFile;
	pFile = NULL;

	CString str;
	if(pFrame1->bABoard)
	{
		if(pFrame1->Board.Insp2.bJobStart == FALSE)
		{
			str.Format("Empty = %d , RealEmpty = %d", nEmptyNum, nRealEmpty);
			pFrame1->WriteLog(str);
		}
	}
	else
	{
		if(pFrame1->MBoard.Insp2.bJobStart == FALSE)
		{
			str.Format("Empty = %d , RealEmpty = %d", nEmptyNum, nRealEmpty);
			pFrame1->WriteLog(str);
		}
	}
}

void CLanInterface::WritePreEmptyClear()
{
	CFile file;
	CFileException e;
	CString strPathName,strTemp;
	char *pFile;
	pFile =NULL;
	HANDLE hFile;
	DWORD  Dwdatasu;

	//JW_180705 , Empty.txt 쓰기
	strPathName.Format("C:\\To handler\\Empty.txt");
	pFile = new char[3];


	pFile[0] = '"';
	pFile[1] = '0';
	pFile[2] = '"';

	hFile=CreateFile(strPathName.operator LPCTSTR(),GENERIC_WRITE ,(DWORD)0,NULL,CREATE_ALWAYS ,FILE_ATTRIBUTE_NORMAL,NULL);
	if(INVALID_HANDLE_VALUE == hFile)
		return;
	if(FALSE == WriteFile(hFile,pFile,3,&Dwdatasu,NULL))
	{
		CloseHandle(hFile);
		delete[] pFile;	
		//pFrame1->WriteLog("Pre-Empty data write fail...");
		return;
	}
	CloseHandle(hFile);
	delete[] pFile;
	pFile = NULL;
}

void CLanInterface::WriteFinalOcrRead()
{
	pFrame1->WriteLog("[CLanInterface::WriteFinalOcrRead] In ");
	CFile file;
	CFileException e;
	CString strPathName,strTemp;
	char *pFile;
	pFile =NULL;
	HANDLE hFile;
	DWORD  Dwdatasu;

	char *MarkString;
	char *ReadString;
	int OcrLen = pFrame1->m_MarkOCR.GetLength();
	int ReadOcrLen = pFrame1->MarkProc.ReadOCRString.GetLength();
	BOOL CmpOCR = TRUE;

	pFrame1->WriteLog("[CLanInterface::WriteFinalOcrRead] -- 1 ");
	MarkString = LPSTR(LPCTSTR(pFrame1->m_MarkOCR));
	ReadString = LPSTR(LPCTSTR(pFrame1->MarkProc.ReadOCRString));

	//JW_180719 , OCR Read.txt 쓰기
	strPathName.Format("C:\\To handler\\OCR Read.txt");
	pFile = new char[3];

	BOOL bJob_Start = FALSE;

	int OCRNG = 0;
	int NGLimit = theApp.MarkPkg.nMarkOCRPassNum; 

	if(pFrame1->bABoard)
		bJob_Start = pFrame1->Board.Insp2.bJobStart;
	else
		bJob_Start = pFrame1->MBoard.Insp2.bJobStart;

	//================================================================= 문자 하나씩 비교
	pFrame1->WriteLog("[CLanInterface::WriteFinalOcrRead] -- 2 ");
	if( bJob_Start == FALSE && pFrame1->MarkProc.bOCRNotRead == FALSE )
	{
		if( (pFrame1->MarkProc.bWMflag == FALSE) && (pFrame1->MarkProc.bWRflag == FALSE) &&
			(pFrame1->MarkProc.bWMflag2 == FALSE) && (pFrame1->MarkProc.bWRflag2 == FALSE) && (pFrame1->MarkProc.bRWRflag == FALSE))   //OCR문자에 WM또는 WR을 포함하지 않는 경우 (WM, WR의경우 문자가 붙음)
		{
			for(int i=0,j=0; i < OcrLen; i++, j++)
			{
				if( MarkString[i] == '8' )
				{
					if( !(ReadString[j] == '8' ||  ReadString[j] == 'B' || ReadString[j] == 'R') )
					{
						CmpOCR = FALSE;
						break;
					}
				}
				if( MarkString[i] == '4' )
				{
					if(ReadString[j] != '4')
					{
						CmpOCR = FALSE;
						break;
					}
				}

				if( (MarkString[i] == '1') || (MarkString[i] == 'L') || (MarkString[i] == 'I') )   // 1, L, I
				{
					if( (ReadString[j] == '1') || (ReadString[j] == 'L') || (ReadString[j] == 'I') )  
						continue;
				}
				if( (MarkString[i] == '0') || (MarkString[i] == 'O') || (MarkString[i] == 'D') || (MarkString[i] == 'Q') )  // 0, O, D, Q
				{
					if( (ReadString[j] == '0') || (ReadString[j] == 'O') || (ReadString[j] == 'D') || (ReadString[j] == 'Q') )  
						continue;
				}
				if( (MarkString[i] == '8') || (MarkString[i] == 'B') || (MarkString[i] == 'R') )  // 8, B, R
				{
					if( (ReadString[j] == '8') || (ReadString[j] == 'B') || (ReadString[j] == 'R') )  
						continue;
				}
				if( (MarkString[i] == 'H') || (MarkString[i] == 'R') )  // H, R
				{
					if( (ReadString[j] == 'H') || (ReadString[j] == 'R') )  
						continue;
				}
				if( (MarkString[i] == 'A') || (MarkString[i] == 'R') )  // A, R
				{
					if( (ReadString[j] == 'A') || (ReadString[j] == 'R') )  
						continue;
				}
				if( (MarkString[i] == 'X') || (MarkString[i] == 'K') )  // X, K
				{
					if( (ReadString[j] == 'X') || (ReadString[j] == 'K') )  
						continue;
				}
				if( (MarkString[i] == 'H') || (MarkString[i] == 'N') )  // H, N
				{
					if( (ReadString[j] == 'H') || (ReadString[j] == 'N') )  
						continue;
				}
				if( (MarkString[i] == 'H') || (MarkString[i] == 'F') )  // H, F
				{
					if( (ReadString[j] == 'H') || (ReadString[j] == 'F') )  
						continue;
				}
				if( (MarkString[i] == 'G') || (MarkString[i] == 'C') )  // G, C
				{
					if( (ReadString[j] == 'G') || (ReadString[j] == 'C') )  
						continue;
				}

				if( (MarkString[i] == 'U') || (MarkString[i] == 'V') )  // U, V
				{
					if( (ReadString[j] == 'U') || (ReadString[j] == 'V') )
						continue;
				}

				if(MarkString[i] != ReadString[j])
				{
					OCRNG++;
				}
				if(OCRNG > NGLimit)
				{
					CmpOCR = FALSE;
					break;
				}

			}
		}
		else   //OCR문자에 WM또는 WR을 포함하는 경우 (WM, WR의경우 문자가 붙음)
		{
			pFrame1->WriteLog("[CLanInterface::WriteFinalOcrRead] -- 3 ");
			int M =0;
			int R =0;
			int nSecondLine = 0;
			int mm = 0;
			int rr = 0;
			if(theApp.MarkPkg.bChkMarkOCRDownChar == FALSE)
			{
				nSecondLine = OcrLen - (theApp.MarkPkg.nMarkLineOCRNum +1);
				mm = OcrLen-1;
				rr = ReadOcrLen-1;
			}
			else
			{
				nSecondLine = OcrLen - (theApp.MarkPkg.nMarkLineOCRNum +1);
				if(pFrame1->MarkProc.bRWRflag == TRUE)
					nSecondLine = OcrLen - (theApp.MarkPkg.nMarkLineOCRNum +2);
				mm = OcrLen-1;
				rr = ReadOcrLen-1;
			}
			for(int i=0,j=0; i < OcrLen; i++, j++)
			{
				//----------------------------------------------- 둘째줄(WM이후 글자)는 뒤에서부터 읽음 (WM, WR자리는 읽지않고 Pass)
				if( (theApp.MarkPkg.bChkMarkOCRDownChar == FALSE) && (i > (theApp.MarkPkg.nMarkLineOCRNum-1)) )
				{
					M = mm;
					R = rr;
					mm--;
					rr--;
					nSecondLine--;
					if(nSecondLine == 0)
						break;
				}
				else if( (theApp.MarkPkg.bChkMarkOCRDownChar == TRUE) && (i > theApp.MarkPkg.nMarkLineOCRNum) )
				{	

					M = mm;
					R = rr;
					mm--;
					rr--;
					nSecondLine--;
					if(nSecondLine == 0)
						break;
				}
				else if( (theApp.MarkPkg.bChkMarkOCRDownChar == TRUE) && (i > theApp.MarkPkg.nMarkLineOCRNum-1) &&  (pFrame1->MarkProc.bRWRflag == TRUE) ) //RWR PASS
				{
					M = mm;
					R = rr;
					mm--;
					rr--;
					nSecondLine--;
					if(nSecondLine == 0)
						break;
				}
				else
				{
					M = i;
					R = j;
				}
				//-----------------------------------------------------------------------------------------
				if( MarkString[M] == '8' )
				{
					if( !(ReadString[R] == '8' ||  ReadString[R] == 'B' || ReadString[R] == 'R') )
					{
						CmpOCR = FALSE;
						break;	
					}
				}
				if( MarkString[M] == '4' )
				{
					if(ReadString[R] != '4')
					{
						CmpOCR = FALSE;
						break;
					}
				}

				if( (MarkString[M] == '1') || (MarkString[M] == 'L') || (MarkString[M] == 'I') )   // 1, L, I
				{
					if( (ReadString[R] == '1') || (ReadString[R] == 'L') || (ReadString[R] == 'I') )  
						continue;
				}
				if( (MarkString[M] == '0') || (MarkString[M] == 'O') || (MarkString[M] == 'D') || (MarkString[M] == 'Q') )  // 0, O, D, Q
				{
					if( (ReadString[R] == '0') || (ReadString[R] == 'O') || (ReadString[R] == 'D') || (ReadString[R] == 'Q') )  
						continue;
				}
				if( (MarkString[M] == '8') || (MarkString[M] == 'B') || (MarkString[M] == 'R') )  // 8, B, R
				{
					if( (ReadString[R] == '8') || (ReadString[R] == 'B') || (ReadString[R] == 'R') )  
						continue;
				}
				if( (MarkString[M] == 'H') || (MarkString[M] == 'R') )  // H, R
				{
					if( (ReadString[R] == 'H') || (ReadString[R] == 'R') )  
						continue;
				}
				if( (MarkString[M] == 'A') || (MarkString[M] == 'R') )  // A, R
				{
					if( (ReadString[R] == 'A') || (ReadString[R] == 'R') )  
						continue;
				}
				if( (MarkString[M] == 'X') || (MarkString[M] == 'K') )  // X, K
				{
					if( (ReadString[R] == 'X') || (ReadString[R] == 'K') )  
						continue;
				}
				if( (MarkString[M] == 'H') || (MarkString[M] == 'N') )  // H, N
				{
					if( (ReadString[R] == 'H') || (ReadString[R] == 'N') )  
						continue;
				}
				if( (MarkString[M] == 'H') || (MarkString[M] == 'F') )  // H, F
				{
					if( (ReadString[R] == 'H') || (ReadString[R] == 'F') )  
						continue;
				}
				if( (MarkString[M] == 'G') || (MarkString[M] == 'C') )  // G, C
				{
					if( (ReadString[R] == 'G') || (ReadString[R] == 'C') )  
						continue;
				}

				if( (MarkString[M] == 'U') || (MarkString[M] == 'V') )  // U, V
				{
					if( (ReadString[R] == 'U') || (ReadString[R] == 'V') )
						continue;
				}

				if(MarkString[M] != ReadString[R])
				{
					OCRNG++;
				}
				if(OCRNG > NGLimit)
				{
					CmpOCR = FALSE;
					break;
				}

			}
		}

		pFrame1->WriteLog("[CLanInterface::WriteFinalOcrRead] -- 4 ");
		if( ((CmpOCR == FALSE) && (pFrame1->MarkProc.OCRInspCnt == theApp.MarkPkg.PkgCol*theApp.MarkPkg.PkgRow)) )
		{
			pFile[0] = '"';
			pFile[1] = '1';
			pFile[2] = '"';
		}
		else
		{
			pFile[0] = '"';
			pFile[1] = '0';
			pFile[2] = '"';
		}
	}
	else
	{	
		if(pFrame1->MarkProc.bOCRNotRead == TRUE)
		{
			pFile[0] = '"';
			pFile[1] = '1';
			pFile[2] = '"';	
		}
		else
		{
			pFile[0] = '"';
			pFile[1] = '0';
			pFile[2] = '"';	
		}
	}
	pFrame1->WriteLog("[CLanInterface::WriteFinalOcrRead] -- 5 ");
	//=====================================================================

	hFile=CreateFile(strPathName.operator LPCTSTR(),GENERIC_WRITE ,(DWORD)0,NULL,CREATE_ALWAYS ,FILE_ATTRIBUTE_NORMAL,NULL);
	if(INVALID_HANDLE_VALUE == hFile)
		return;
	if(FALSE == WriteFile(hFile,pFile,3,&Dwdatasu,NULL))
	{
		CloseHandle(hFile);
		delete[] pFile;	
		pFrame1->WriteLog("Fin-OCR data write fail...");
		return;
	}
	CloseHandle(hFile);
	delete[] pFile;
	pFile = NULL;

	pFrame1->WriteLog("[CLanInterface::WriteFinalOcrRead] -- 6 ");
	CString str;

	if(bJob_Start == FALSE && pFrame1->MarkProc.bOCRNotRead == FALSE)
	{
		if( (CmpOCR == TRUE) || (pFrame1->MarkProc.OCRInspCnt==theApp.MarkPkg.PkgCol*theApp.MarkPkg.PkgRow) )
		{
			pFrame1->MarkProc.bMarkOCR = TRUE;
			pFrame1->MarkProc.OCRInspCnt = 0;
			str.Format("MarkOCR = %s , ReadOCR = %s", pFrame1->m_MarkOCR, pFrame1->MarkProc.ReadOCRString);
			pFrame1->WriteLog(str);

			pFrame1->MarkProc.bWMflag = FALSE;
			pFrame1->MarkProc.bWRflag = FALSE;
			pFrame1->MarkProc.bWMflag2 = FALSE;
			pFrame1->MarkProc.bWRflag2 = FALSE;
		}
	}
	if(pFrame1->MarkProc.bOCRNotRead == TRUE)
	{
		pFrame1->WriteLog("OCR Not Read");
		pFrame1->MarkProc.bWMflag = FALSE;
		pFrame1->MarkProc.bWRflag = FALSE;
		pFrame1->MarkProc.bWMflag2 = FALSE;
		pFrame1->MarkProc.bWRflag2 = FALSE;
		pFrame1->MarkProc.bRWRflag = FALSE;
	}

}

void CLanInterface::WriteFinalOcrReadClear()
{

	CFile file;
	CFileException e;
	CString strPathName,strTemp;
	char *pFile;
	pFile =NULL;
	HANDLE hFile;
	DWORD  Dwdatasu;

	//JW_180719 , OCR Read.txt 쓰기
	strPathName.Format("C:\\To handler\\OCR Read.txt");
	pFile = new char[3];

	pFile[0] = '"';
	pFile[1] = '0';
	pFile[2] = '"';	

	//=====================================================================

	hFile=CreateFile(strPathName.operator LPCTSTR(),GENERIC_WRITE ,(DWORD)0,NULL,CREATE_ALWAYS ,FILE_ATTRIBUTE_NORMAL,NULL);
	if(INVALID_HANDLE_VALUE == hFile)
		return;
	if(FALSE == WriteFile(hFile,pFile,3,&Dwdatasu,NULL))
	{
		CloseHandle(hFile);
		delete[] pFile;	
		pFrame1->WriteLog("Fin-OCR data write fail...");
		return;
	}
	CloseHandle(hFile);
	delete[] pFile;
	pFile = NULL;	
}