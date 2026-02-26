// ResultValue.cpp: implementation of the CResultValue class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "hits.h"
#include "ResultValue.h"
#include "ImgSave8.h"
#include "Mmsystem.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
int ErrorImageMsgCnt=0;
CResultValue::CResultValue()
{

}
CResultValue::CResultValue(int Cam)
{
	CString szCam[2] = { "D:\\REJIMAGE\\FINALVISION", "D:\\REJIMAGE\\PREVISION" };

	if(Cam == 0)	
	{
		if(!::GetFileAttributes(szCam[0])) ::CreateDirectory(szCam[0], NULL);	

	}
	else
		if(Cam == 1)
		{	
			if(!::GetFileAttributes(szCam[1]))	::CreateDirectory(szCam[1], NULL);
		}	
	
		else
			pFrame1->DebugDlg.Trace("Fail Making Directory!");
}

CResultValue::~CResultValue()
{
//	AfxMessageBox("CResultValue");
}

//////////////////////////////////////////////////////////////////////////////////
//	SetStartText : 트레이가 시작시 호출됨
//				   리젝 데이터 파일을 생성하고 검사의 시작 시간을 적음.
//////////////////////////////////////////////////////////////////////////////////
void CResultValue::SetStartText(int Cam)
{	
	CString sFolder, szCam[2] = { "D:\\REJIMAGE\\FINALVISION\\", "D:\\REJIMAGE\\PREVISION\\"};
    CTime time(CTime::GetCurrentTime());
	
	sFolder = szCam[1];	// 리젝 데이터를 텍스트 형식의 파일로 저장하는 경우는 프리비젼에서만 이다.
						// 파이널에서도 사용하려면 이 함수를 호출시 인수로 카메라번호를 넣으면 된다.
	
	sFolder += time.Format("%y%m%d");	
	sFolder += "_";
	sFolder += pFrame1->LanInface.strLot;
	if( ::GetFileAttributes(sFolder) == 0xFFFFFFFF )	::CreateDirectory(sFolder,NULL); 
	
	sFolder += "\\";
	sFolder += pFrame1->LanInface.strLot;
	sFolder += ".csv";
	
	FILE * LogFilePtr;
	errno_t err;
	err = fopen_s(&LogFilePtr, sFolder, "a");
	if(err =! 0)
	{	
		pFrame1->WriteLog(_T("File Open Fail(SetStartText)"));
		return;
	}

	fseek(LogFilePtr, 0, SEEK_END);
	fprintf(LogFilePtr, "%s\n",(LPCSTR)time.Format("%m/%d/%y   -- %H:%M:%S"));
	fprintf(LogFilePtr, "\n");
	fprintf(LogFilePtr, "\n");
	fprintf(LogFilePtr, "****Inspection Order****");
	fprintf(LogFilePtr, "\n");
	fclose(LogFilePtr);
 
}

//////////////////////////////////////////////////////////////////////////////////
//	SetReturn : 한 샷이 종료시 호출됨
//////////////////////////////////////////////////////////////////////////////////
void CResultValue::SetReturnData(int Cam)
{
	CString sFolder, szCam[2] = { "D:\\REJIMAGE\\FINALVISION\\", "D:\\REJIMAGE\\PREVISION\\"};
    CTime time(CTime::GetCurrentTime());
	
	sFolder = szCam[1];	// 리젝 데이터를 텍스트 형식의 파일로 저장하는 경우는 프리비젼에서만 이다.
						// 파이널에서도 사용하려면 이 함수를 호출시 인수로 카메라번호를 넣으면 된다.
	
	sFolder += time.Format("%y%m%d");	
	sFolder += "_";
	sFolder += pFrame1->LanInface.strLot;
	if( ::GetFileAttributes(sFolder) == 0xFFFFFFFF )	::CreateDirectory(sFolder,NULL); 
	
	sFolder += "\\";
	sFolder += pFrame1->LanInface.strLot;
	sFolder += ".csv";

   	FILE * LogFilePtr;
	errno_t err;
	err = fopen_s(&LogFilePtr, sFolder, "a");
	if( err != 0 ) 
	{
		pFrame1->WriteLog(_T("File Open Fail(SetReturnData)"));
		return;
	}
	char buf[50];
	memset(buf,0,50);
	fseek(LogFilePtr, 0, SEEK_END);
    fprintf(LogFilePtr, "\n");   
	fclose(LogFilePtr);

}

//////////////////////////////////////////////////////////////////////////////////
//	SetWindowData : 트레이상에서 카메라가 획득한 영상의 위치
//					한 샷이 시작될때마다 호출된다.
//////////////////////////////////////////////////////////////////////////////////
void CResultValue::SetWindowData(int Cam, int Window)
{
	CString sFolder, szCam[2] = { "D:\\REJIMAGE\\FINALVISION\\", "D:\\REJIMAGE\\PREVISION\\"};
    CTime time(CTime::GetCurrentTime());
	
	sFolder = szCam[1];	// 리젝 데이터를 텍스트 형식의 파일로 저장하는 경우는 프리비젼에서만 이다.
						// 파이널에서도 사용하려면 이 함수를 호출시 인수로 카메라번호를 넣으면 된다.
	
	sFolder += time.Format("%y%m%d");	
	sFolder += "_";
	sFolder += pFrame1->LanInface.strLot;
	if( ::GetFileAttributes(sFolder) == 0xFFFFFFFF )	::CreateDirectory(sFolder,NULL); 
	
	sFolder += "\\";
	sFolder += pFrame1->LanInface.strLot;
	sFolder += ".csv";

   	FILE * LogFilePtr;
	errno_t err;
	err = fopen_s(&LogFilePtr, sFolder, "a");
	if(err != 0) 
	{
		pFrame1->WriteLog(_T("File Open Fail(SetWindowData)"));
		return;
	}
	char buf[50];
	memset(buf,0,50);
	fseek(LogFilePtr, 0, SEEK_END);
    fprintf(LogFilePtr, "%s\n",(LPCSTR)time.Format("%y/%m/%d/%H:%M:%S"));
    sprintf_s(buf,"%s%d","Window Pos:",Window); fprintf(LogFilePtr,buf); fprintf(LogFilePtr, "\n");        memset(buf,0,50);
	fclose(LogFilePtr);
}	

///////////////////////////////////////////////////////////////////////////////////////////////////
// SetData : Prevision 에서 인식된 Ocr 캐릭터들의 매칭 정보를 저장하는 함수
//			 한샷에서 자재갯수만큼 호출된다.
//			 메뉴얼 체크시에는 txt파일로 오토런 시에는 csv 파일로 저장한다.
//			 EX) Result: 1, Device  1,  H,     73.94,  7,     66.45,  E,     71.55,  C,     74.23,  
///////////////////////////////////////////////////////////////////////////////////////////////////
void CResultValue::SetData(int Cam, Log_Save Log)
{
	CString sFolder, szCam[2] = { "D:\\REJIMAGE\\FINALVISION\\", "D:\\REJIMAGE\\PREVISION\\"};
    CTime time(CTime::GetCurrentTime());
	
	sFolder = szCam[Cam];	// 리젝 데이터를 텍스트 형식의 파일로 저장하는 경우는 프리비젼에서만 이다.
						// 파이널에서도 사용하려면 이 함수를 호출시 인수로 카메라번호를 넣으면 된다.

	//////////////////////////////////////////////////////////////////////////////
	//	오토런 모드시에 랏트 폴더내에 csv 파일로 OCR 데이터들을 저장한다.
	//	메뉴얼 체크시에 따로 메뉴얼 체크라는 폴더를 만들고 저장은 Txt 파일로 저장된다.
	//////////////////////////////////////////////////////////////////////////////

	if(pFrame1->AutoProc.GetPreAutoMode() )
	{
		sFolder += time.Format("%y%m%d");	
		sFolder += "_";
		sFolder += pFrame1->LanInface.strLot;

		if( ::GetFileAttributes(sFolder) == 0xFFFFFFFF )	::CreateDirectory(sFolder, NULL);

		sFolder += "\\";
		sFolder += pFrame1->LanInface.strLot;
		sFolder += ".csv";	
	}

	else
	{
		sFolder += "\\ManualCheck\\";	// folder name

		if( ::GetFileAttributes(sFolder) == 0xFFFFFFFF )	::CreateDirectory(sFolder, NULL);
 
		sFolder += "\\OcrCheckScore_";	// file name : OcrCheckScore_ymd_HM.txt
		sFolder += (LPCSTR)time.Format("%y%m%d_%H%M");
		sFolder += ".txt";	
	}

	//////////////////////////////////////////////////////////////////////////////
	//	검사 결과, 디바이스 정보, 인식된 4개의 OCR 문자및 매칭 확률을 기록한다.
	//////////////////////////////////////////////////////////////////////////////


	FILE * LogFilePtr;
	errno_t err;
	err = fopen_s(&LogFilePtr, sFolder, "a");
	if( err != 0) 
	{
		pFrame1->WriteLog(_T("File Open Fail(SetData)"));
		return;
	} 
	char buf[50];
	memset(buf,0,50);
	fseek(LogFilePtr, 0, SEEK_END);


	if(Log.Res > 100)
	{
		sprintf_s(buf,"%s%d","Result : ",0);				fprintf(LogFilePtr,buf);	fprintf(LogFilePtr, ",\t");	memset(buf,0,50);
		sprintf_s(buf,"%s%d","Device : ",Log.DevNum);		fprintf(LogFilePtr,buf);	fprintf(LogFilePtr, ",\t");	memset(buf,0,50);
	}
	else
	{
		sprintf_s(buf,"%s%d","Result : ",Log.Res);		fprintf(LogFilePtr,buf);	fprintf(LogFilePtr, ",\t");	memset(buf,0,50);
		sprintf_s(buf,"%s%d","Device : ",Log.DevNum);		fprintf(LogFilePtr,buf);	fprintf(LogFilePtr, ",\t");	memset(buf,0,50);
	}

	for(int i = 0;i<10;i++)
	{
		if(Log.ChScore[i] > 100)
		{
			sprintf_s(buf,"%c",Log.Char[i]);				fprintf(LogFilePtr,buf);	fprintf(LogFilePtr, " : ");	memset(buf,0,50);
			sprintf_s(buf,"%3.2f",0);						fprintf(LogFilePtr,buf);	fprintf(LogFilePtr, ",\t");	memset(buf,0,50);
			
		}
		else
		{
			sprintf_s(buf,"%c",Log.Char[i]);				fprintf(LogFilePtr,buf);	fprintf(LogFilePtr, " : ");	memset(buf,0,50);
			sprintf_s(buf,"%3.2f",Log.ChScore[i]);		fprintf(LogFilePtr,buf);	fprintf(LogFilePtr, ",\t");	memset(buf,0,50);
		}
	}
	fprintf(LogFilePtr, "\n");
	fclose(LogFilePtr);

}


///////////////////////////////////////////////////////////////////////////////////////////////////
// - Reject Image Save Outlet	(Marking) Image  
///////////////////////////////////////////////////////////////////////////////////////////////////				
int CResultValue::SetOutletRejImg(int OutCount)
{
	
	//if( Wconfig.strImageSaveUse != "YES" )
	//	return ++OutCount;
	//else if( pFrame1->AutoTeachDlg.m_ChkAutoTeach == TRUE )
	//	return OutCount;

	//CString sFolder = "D:\\REJIMAGE\\FINALVISION\\", searchFolder, str_temp;
    CString sFolder,searchFolder, str_temp;;
	BOOL bSuccess = FALSE;

	if( ::GetFileAttributes(Wconfig.strImageSavePath) == 0xFFFFFFFF )	
	{
		bSuccess = ::CreateDirectory(Wconfig.strImageSavePath,NULL); 
		if( !bSuccess )
		{
			//AfxMessageBox("Create Folder Fail.");
			return ++OutCount;
		}
	}

	sFolder.Format("%s\\FINALVISION\\",Wconfig.strImageSavePath);//= "D:\\REJIMAGE\\FINALVISION\\", searchFolder, str_temp;
	if( ::GetFileAttributes(sFolder) == 0xFFFFFFFF )	
	{
		bSuccess = ::CreateDirectory(sFolder,NULL); 
		if( !bSuccess )
		{
			//AfxMessageBox("Create Folder Fail.");
			return ++OutCount;
		}
	}


	CString strMsg;
	strMsg.Format("[PGM] %s",sFolder);
//	OutputDebugString(strMsg);

	CTime time = CTime::GetCurrentTime();
	
	sFolder += time.Format("%y%m%d_");
	sFolder += pFrame1->LanInface.strLot;

	if( ::GetFileAttributes(sFolder) == 0xFFFFFFFF )	
	{
		bSuccess = ::CreateDirectory(sFolder,NULL); 
		if( !bSuccess )
		{
			//AfxMessageBox("Create Folder Fail.");
			return ++OutCount;
		}
	}
	
	sFolder += "\\FAIL IMAGE";
	if( ::GetFileAttributes(sFolder) == 0xFFFFFFFF )	
	{
		bSuccess = ::CreateDirectory(sFolder,NULL); 
		if( !bSuccess )
		{
			//AfxMessageBox("Create Folder Fail.");
			return ++OutCount;
		}
	}
	
	sFolder += "\\";
	searchFolder = sFolder;
	
	BYTE* pImg;	
	EImageBW8 m_ImageSrc;
	if(pFrame1->bABoard)
	{
		pImg = pFrame1->Board.InspImg1;
	}
	else
	{
		pImg = pFrame1->MBoard.InspImg1;
	}	
	
	sFolder += time.Format("%y%m%d_%H%M%S_");
	str_temp = sFolder;
	sFolder.Format(_T("%s%d"), (LPCTSTR) str_temp, OutCount);
	sFolder += ".bmp";
	m_ImageSrc.SetImagePtr(IMAGE_X_SIZE1, IMAGE_Y_SIZE1, pImg, 0);		
	m_ImageSrc.Save(sFolder, E_FILE_FORMAT_GRAY_LEVEL_BMP);		

	//////////////////////////////////////////////////////////////////////////////
	// 	while( countFile(searchFolder) > 100 )
	//		::DeleteFile(SearchOldFile(searchFolder));
	//////////////////////////////////////////////////////////////////////////

	CString strLog;
	strLog.Format("%s : %s",pFrame1->MarkProc.m_strResultDesc,sFolder);
	pFrame1->WriteLog(strLog);

	return ++OutCount;
}

void CResultValue::SetOutMarkImg(box b, BYTE* ReferTempImg)
{
	CString sFolder = "D:\\MARKIMAGE\\", searchFolder, str_temp;
    CTime time = CTime::GetCurrentTime();
	int WIDTH  =b.x2 -b.x1; 
	int HEIGHT =b.y2 -b.y1;
	
	sFolder += time.Format("%y%m%d_");
	sFolder += pFrame1->LanInface.strLot;
	if( ::GetFileAttributes(sFolder) == 0xFFFFFFFF )	::CreateDirectory(sFolder,NULL); 
	sFolder += "\\";
	searchFolder = sFolder;
	
	BYTE* pImg;	
	EImageBW8 m_ImageSrc;
	pImg = ReferTempImg;
	
	if( ::GetFileAttributes(sFolder) == 0xFFFFFFFF )	::CreateDirectory(sFolder,NULL); 
	sFolder += time.Format("%y%m%d_%H%M%S");
	str_temp = sFolder;
	sFolder.Format(_T("%s"), (LPCTSTR) str_temp);
	sFolder += ".jpg";	//".bmp";	//dihans_150406 , bmp -> jpg
	m_ImageSrc.SetImagePtr(WIDTH, HEIGHT, pImg, 0);		
	m_ImageSrc.Save(sFolder, E_FILE_FORMAT_GRAY_LEVEL_JPEG);	//E_FILE_FORMAT_GRAY_LEVEL_BMP);		
}


///////////////////////////////////////////////////////////////////////////////////////////////////
// - Reject Image Save Inlet (OCR) Image R_I_S_I
///////////////////////////////////////////////////////////////////////////////////////////////////				
int CResultValue::SetInletRejImg(int InCount)
{	
	//dihans_140214 , 이미지 정장 스킵, 테스트용.
	//if( Wconfig.strImageSaveUse != "YES" )
	//	return ++InCount;

	//else if( pFrame1->AutoTeachDlg.m_ChkPreAutoTeach == TRUE )
	//	return InCount;

	CString sFolder,searchFolder, str_temp;// = "D:\\REJIMAGE\\PREVISION\\", searchFolder, str_temp;
	BOOL bSuccess = FALSE;
	
	if( ::GetFileAttributes(Wconfig.strImageSavePath) == 0xFFFFFFFF )	
	{
		bSuccess = ::CreateDirectory(Wconfig.strImageSavePath,NULL); 
		if( !bSuccess )
		{
			//AfxMessageBox("Create Folder Fail.");
			return ++InCount;
		}
	}

	
	sFolder.Format("%s\\PREVISION\\",Wconfig.strImageSavePath);//= "D:\\REJIMAGE\\FINALVISION\\", searchFolder, str_temp;
	if( ::GetFileAttributes(sFolder) == 0xFFFFFFFF )	
	{
		bSuccess = ::CreateDirectory(sFolder,NULL); 
		if( !bSuccess )
		{
			//AfxMessageBox("Create Folder Fail.");
			return ++InCount;
		}
	}

    CTime time(CTime::GetCurrentTime());

	//////////////////////////////////////////////////////////////////////////////
	//	리젝 이미지를 저장하는 폴더의 포맷은 연월일_LOT문자 이다.
	//////////////////////////////////////////////////////////////////////////////

	sFolder += time.Format("%y%m%d_");
	sFolder += pFrame1->LanInface.strLot;
	if( ::GetFileAttributes(sFolder) == 0xFFFFFFFF )	
	{
		bSuccess = ::CreateDirectory(sFolder,NULL); 
		if( !bSuccess )
		{
			//AfxMessageBox("Create Folder Fail.");
			return ++InCount;
		}
	}

	sFolder += "\\FAIL IMAGE";
	if( ::GetFileAttributes(sFolder) == 0xFFFFFFFF )	
	{
		bSuccess = ::CreateDirectory(sFolder,NULL); 
		if( !bSuccess )
		{
			//AfxMessageBox("Create Folder Fail.");
			return ++InCount;
		}
	}
	
	sFolder += "\\";
	searchFolder = sFolder;
	BYTE* pImg;	
	EImageBW8 m_ImageSrc;
	if(pFrame1->bABoard)
	{
		pImg = pFrame1->Board.InspImg2;
	}
	else
	{
		pImg = pFrame1->MBoard.InspImg2;
	}


	sFolder += time.Format("%y%m%d_%H%M%S_");

	str_temp = sFolder;
	sFolder.Format(_T("%s%d"), (LPCTSTR) str_temp, InCount);
	sFolder += ".bmp";

	m_ImageSrc.SetImagePtr(IMAGE_X_SIZE2, IMAGE_Y_SIZE2, pImg, 0);		
	m_ImageSrc.Save(sFolder, E_FILE_FORMAT_GRAY_LEVEL_BMP);			// File Format BMP

// 	while( countFile(searchFolder) > 100 )	
// 		::DeleteFile(SearchOldFile(searchFolder));

	return ++InCount;
}


CString CResultValue::SearchOldFile(CString strPath)
{
	CFileFind findedfile;
	CFileStatus cmp_status, tmp_status, status;

	CTime c_time;
	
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
						
		currFilePath = strPath;
		currFilePath += "\\";
		currFilePath += findedfile.GetFileName();
								
		CFile::GetStatus(currFilePath, status);
		if(is_cmp == TRUE)
		{
			cmp_status = status;
			is_cmp = FALSE;
		}
						
		if(cmp_status.m_ctime > status.m_ctime)
			cmp_status = status;	
	}
	return cmp_status.m_szFullName;
}
					
					
int CResultValue::countFile(CString strDir)
{
	CFileFind findedfile;
	CString currfile;
	BOOL Is_Remain = FALSE;
	int cnt = 0;

	strDir += "\\*.*";
	Is_Remain = findedfile.FindFile(strDir);
	while(Is_Remain)
	{
		Is_Remain = findedfile.FindNextFile();
		currfile = findedfile.GetFileName();

		if(findedfile.IsDots() || findedfile.IsDirectory())
			continue;
		cnt++;
	}
	return cnt;
}

void CResultValue::init()
{				
	CString defPath, szCam[2];
	defPath = "D:\\REJIMAGE";
	if( ::GetFileAttributes(defPath) == 0xFFFFFFFF )
		::CreateDirectory(defPath, NULL);
	szCam[0] =  szCam[1] = defPath;
	szCam[0] += "\\PREVISION";
	szCam[1] += "\\FINALVISION";
	if( ::GetFileAttributes(szCam[0]) == 0xFFFFFFFF )	
		::CreateDirectory(szCam[0], NULL);	
	
	if( ::GetFileAttributes(szCam[1]) == 0xFFFFFFFF )	
		::CreateDirectory(szCam[1], NULL);
}
