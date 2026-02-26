// FileManagePage.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "FileManagePage.h"
#include "afxsock.h"
#include "direct.h"
#include "MainFrm.h"
#include "HitsLightCtrl.h"
#include "FTPSetDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern int m_nFocus;

#define FTP_SETUP_DIR "C:\\To Handler"
#define FTP_SETUP_FILE "FTPINIT.txt"
#define FULL_PATH "C:\\To Handler\\FTPINIT.txt"

/////////////////////////////////////////////////////////////////////////////
// CFileManagePage property page

CFileManagePage* CFileManagePage::m_pThis = NULL;
CFileManagePage::CFileManagePage(CWnd* pParent /*=NULL*/)
	: CDialog(CFileManagePage::IDD, pParent)
{
	//{{AFX_DATA_INIT(CFileManagePage)
	//dihans_150611 , FTP Server가 없으므로 스킵..
	/*
	char* pCharData = new char[5];
	CString strData;
	CFile* cFile = new CFile();
	if(cFile->Open("C:\\HitvWork\\ServerData\\flag.txt", 2, NULL))
	{
		cFile->Read(pCharData, 4);
		pCharData[4] = '\0';
		strData = pCharData;

		if(strData.Compare("SelF") == 0)
		{
			m_OpenNowSelFile = true;
			m_OpenUserWantFile = false;
			m_OpenServerFile = false;
		}
		else if(strData.Compare("WantF") == 0)
		{
			m_OpenNowSelFile = false;
			m_OpenUserWantFile = true;
			m_OpenServerFile = false;
		}
		else
		{
			m_OpenNowSelFile = false;
			m_OpenUserWantFile = false;
			m_OpenServerFile = true;
		}
		cFile->Close();
	}
	*/
	//}}AFX_DATA_INIT
	m_CurFileName = "";

	m_IoNum=0;
    bNewDataOpen = false;
    m_bNoMatchFile = false;
	m_bDeviceNOt = FALSE;
	m_Chk_device_num = 0;
	m_pThis = this;

	m_OpenNowSelFile = true;
	m_OpenUserWantFile = false;
	m_OpenServerFile = false;
	bFTP_NOFILE = FALSE;

}

CFileManagePage::~CFileManagePage()
{
//	AfxMessageBox("CFileManagePage");
	//CFile* cFile = new CFile();
	//cFile->Open("C:\\HitvWork\\ServerData\\flag.txt", 2, NULL);
	//if(m_OpenNowSelFile)
	//{
	//	cFile->Write("SelF", 4);
	//}
	//else if(m_OpenUserWantFile)
	//{
	//	cFile->Write("Want", 4);
	//}
	//else
	//{
	//	cFile->Write("Serv", 4);
	//}
	//
	//cFile->Close();

	m_font.DeleteObject();
}

void CFileManagePage::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFileManagePage)
	DDX_Control(pDX, IDC_STATIC_CUR_FILENAME, c_CurFileName);
	DDX_Control(pDX, IDC_FILE_LIST, c_filelist);
	DDX_Check(pDX, IDC_CHK_NOWSELFILE, m_OpenNowSelFile);
	DDX_Check(pDX, IDC_CHK_USERFILE, m_OpenUserWantFile);
	DDX_Text(pDX, IDC_STATIC_CUR_FILENAME, m_CurFileName);
	DDX_Check(pDX, IDC_CHK_SERVERFILE, m_OpenServerFile);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFileManagePage, CDialog)
	//{{AFX_MSG_MAP(CFileManagePage)
	ON_BN_CLICKED(IDC_FILE_SAVE, OnFileSave)
	ON_BN_CLICKED(IDC_FILE_LOAD, OnFileLoad)
	ON_BN_CLICKED(IDC_CHK_USERFILE, OnChkUserfile)
	ON_BN_CLICKED(IDC_CHK_NOWSELFILE, OnChkNowselfile)
	ON_WM_SYSCOMMAND()
	ON_LBN_SETFOCUS(IDC_FILE_LIST, OnSetfocusFileList)
	ON_WM_LBUTTONUP()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BTN_DIR, OnBtnDir)
	ON_BN_CLICKED(IDC_CHK_SERVERFILE, OnChkServerfile)
	ON_BN_CLICKED(IDC_BTN_SET_FTP, OnBnClickedBtnSetFtp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFileManagePage message handlers

BOOL CFileManagePage::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	memset(&lf,0,sizeof(LOGFONT));
	lf.lfHeight =25;
    lf.lfWeight = FW_BOLD;
	m_font.CreateFontIndirect (&lf);
	//pEdit->SetFont(&m_font,true);
	c_filelist.SetFont(&m_font,true);
	
	for(int i=1; i<250; i++)
	{
		strfnum[i].Format("%d",i);
		strfnum[i]+=".";
		//c_filelist.AddString(strfnum[i]);
	}
    IOReadDisp();
    
	for(int i=1; i<250; i++)
	{
		//strfnum[i].Format("%d",i);
		//strfnum[i]+=".";
		c_filelist.AddString(strfnum[i]+strfname[i]);
	}
    
	//c_DeviceNum.SetText(Wconfig.DeviceNum);
	//c_DeviceNum.SetBkColor(F_BLACK);
	//c_DeviceNum.SetTextColor(F_WHITE);
	//c_DeviceNum.SetFontBold(true);
	//c_DeviceNum.SetFontSize(20);
	
	//c_CurFileName.SetText(Wconfig.RecentFile);
	c_CurFileName.SetBkColor(F_BLACK);
	c_CurFileName.SetTextColor(F_WHITE);
	c_CurFileName.SetFontBold(true);
	c_CurFileName.SetFontSize(14);
	
	if(::GetFileAttributes("C:\\Hitvwork\\Data")==0xFFFFFFFF)
		::CreateDirectory("C:\\Hitvwork\\Data",NULL);   
	
	if(::GetFileAttributes("C:\\Hitvwork\\Model")==0xFFFFFFFF)
		::CreateDirectory("C:\\Hitvwork\\Model",NULL);   
	
	// Ahn - FTP Init;
	CFileFind cFind;
	if(!cFind.FindFile(FTP_SETUP_DIR))  // 여기
	{
		::CreateDirectory(FTP_SETUP_DIR, NULL);
	}

	if(!cFind.FindFile(FULL_PATH))
	{
		::CreateFile(FULL_PATH, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
	}
	cFind.Close();

	CFile* cFile = new CFile(FULL_PATH, CFile::modeRead);
	char *pData, *pIP, *pID, *pPW, *pRoot, *pDir;
	
	pData = new char[(int)(cFile->GetLength()) + 1];
	pIP = new char[100];
	pID = new char[100];
	pPW = new char[100];
	pRoot = new char[100];
	pDir = new char[100];

//	cFile->Read(pData, cFile->GetLength() + 1);
	
	for(int i=0; i<100; i++)
	{
		cFile->Read(pIP + i, 1);
		if(*(pIP + i) == ',')
		{
			*(pIP + i) = '\0';
			break;
		}
	}
	for(int i=0; i<100; i++)
	{
		cFile->Read(pID + i, 1);
		if(*(pID + i) == ',')
		{
			*(pID + i) = '\0';
			break;
		}
	}
	for(int i=0; i<100; i++)
	{
		cFile->Read(pPW + i, 1);
		if(*(pPW + i) == ',')
		{
			*(pPW + i) = '\0';
			break;
		}
	}
	for(int i=0; i<100; i++)
	{
		cFile->Read(pRoot + i, 1);
		if(*(pRoot + i) == ',')
		{
			*(pRoot + i) = '\0';
			break;
		}
	}
	for(int i=0; i<100; i++)
	{
		cFile->Read(pDir + i, 1);
		if( (*(pDir + i) == ',') | (*(pDir + i) < 0) )
		{
			*(pDir + i) = '\0';
			break;
		}
	}
	cFile->Close();
	
	// 	m_ftpIP = "177.97.10.116";
	// 	m_ftpUser = "markeng2";
	//  	m_ftpPW = "markeng0";
	

	m_ftpIP.Format("%s", pIP);
	m_ftpUser.Format("%s", pID);
	m_ftpPW.Format("%s", pPW);
	m_ftpDir.Format("%s", pDir);// "\\pnt09\\MARK\\HITS_VISION";
	
	delete[] pData;
	delete[] pIP;
	delete[] pID;
	delete[] pPW;
	delete[] pRoot;
	delete[] pDir;
	
	return TRUE;  // return TRUE unless you set the focu5s to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CFileManagePage::OnDestroy()
{
}


bool CFileManagePage::ChkDirectory()
{

	
		
	return true;
}

void CFileManagePage::CreateDirectory()
{
	
}

#include "FileWarnDlg.h"
void CFileManagePage::OnFileSave() 
{
	CString Str;
	char fname[255];

// 	char  szFilter[] = "Mark Files (*.ini)|*.ini|Id Files (*.dat)|*.dat|Bmp Files (*.bmp)|*.bmp|All Files (*.*)|*.*||";
// 	CFileDialog dlg(false, "", strOpenFile.operator LPCTSTR(), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, szFilter, NULL);
// 	dlg.m_ofn.lpstrInitialDir = "c:\\hitvwork\\Data";//m_strSavePath;

	char  szFilter[] = "Mark Files (*.ini)|*.ini|Id Files (*.dat)|*.dat|Bmp Files (*.bmp)|*.bmp|All Files (*.*)|*.*||";
	CFileDialog dlg(false,"",strOpenFile.operator LPCTSTR(),OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
	dlg.m_ofn.lpstrInitialDir ="C:\\HitvWork\\Data"; 
	if(dlg.DoModal()==IDOK)		
	{					
		Str.Format("FileSave1");
		pFrame1->WriteLog(Str);
		short ftype;				
		strcpy(fname,dlg.GetFileName());
		Str.Format("FileSave2, %s" ,fname);
		pFrame1->WriteLog(Str);

		///////////////////////////////////////////////////////////////////////////////////////////////////////////
		CString strExt = dlg.GetFileExt();

		Str.Format("FileSave3, %s" ,strExt);
		pFrame1->WriteLog(Str);

		if( !strncmp(strExt, "INI", strExt.GetLength()) || !strncmp(strExt, "ini", strExt.GetLength()) || 
			!strncmp(strExt, "Ini", strExt.GetLength()) || !strncmp(strExt, "iNi", strExt.GetLength()) || 
			!strncmp(strExt, "inI", strExt.GetLength()) || !strncmp(strExt, "INi", strExt.GetLength()) ||
			!strncmp(strExt, "iNI", strExt.GetLength()) || !strncmp(strExt, "InI", strExt.GetLength()) )
			ftype =  10;
		else if( !strncmp(strExt, "BAL", strExt.GetLength()) || !strncmp(strExt, "bal", strExt.GetLength()) ||
			!strncmp(strExt, "Bal", strExt.GetLength()) || !strncmp(strExt, "bAl", strExt.GetLength()) || 
			!strncmp(strExt, "baL", strExt.GetLength()) || !strncmp(strExt, "BAl", strExt.GetLength()) ||
			!strncmp(strExt, "bAL", strExt.GetLength()) || !strncmp(strExt, "BaL", strExt.GetLength()) )
			ftype =  11;
		else if( !strncmp(strExt, "BMP", strExt.GetLength()) || !strncmp(strExt, "bmp", strExt.GetLength()) ||
			!strncmp(strExt, "Bmp", strExt.GetLength()) || !strncmp(strExt, "bMp", strExt.GetLength()) || 
			!strncmp(strExt, "bmP", strExt.GetLength()) || !strncmp(strExt, "BMp", strExt.GetLength()) ||
			!strncmp(strExt, "bMP", strExt.GetLength()) || !strncmp(strExt, "BmP", strExt.GetLength()) )
			ftype =  12;
		else
			ftype = 0;

		Str.Format("FileSave4, %d" ,ftype);
		pFrame1->WriteLog(Str);

		if( !ftype )
			return;

		if( ftype == 10 )
			FileSave(fname);
	}
}


//Open Parameter File  
void CFileManagePage::OnFileLoad() 
{	
	if( m_OpenNowSelFile )
	{
		CString strf;
		CFileWarnDlg Dlg;
				
		Dlg.m_str1	 = "Do you want to open the current select file?";
		strf		+= "The current selected file:";
		strf		+= m_CurFileName;
		Dlg.m_str2	 = strf;
        
		if( Dlg.DoModal() == IDOK ) {
			if( !FileOpen(m_CurFileName.operator LPCTSTR()) )
			{
				AfxMessageBox("Don't open the file.\nCheck the file in the folder(C:\\Hitvwork\\Data)");
			}
			else
			{
				pFrame1->SysDialogBar.SetCurrentFileNum(m_nCurFileNum);
			}
		}		
	}
    else
	{
		CString str ="";
		char fname[255];
		char  szFilter[] ="Files (*.ini)|*.ini|Id Files (*.dat)|*.dat|Bmp Files (*.bmp)|*.bmp|All Files (*.*)|*.*||";
		CFileDialog dlg(TRUE,"",strOpenFile.operator LPCTSTR(),OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
		
		dlg.m_ofn.lpstrInitialDir = "C:\\HitvWork\\Data"; 		
		if( dlg.DoModal() == IDOK )
		{
			short ftype;	// 10 : .mrk, 11 : .bal, 12 : .bmp

			strcpy(fname, dlg.GetFileName());


			///////////////////////////////////////////////////////////////////////////////////////////////////////////
			CString strExt = dlg.GetFileExt();

			if( !strncmp(strExt, "INI", strExt.GetLength()) || !strncmp(strExt, "ini", strExt.GetLength()) || 
				!strncmp(strExt, "Ini", strExt.GetLength()) || !strncmp(strExt, "iNi", strExt.GetLength()) || 
				!strncmp(strExt, "inI", strExt.GetLength()) || !strncmp(strExt, "INi", strExt.GetLength()) ||
				!strncmp(strExt, "iNI", strExt.GetLength()) || !strncmp(strExt, "InI", strExt.GetLength()) )
				ftype =  10;
			else if( !strncmp(strExt, "BAL", strExt.GetLength()) || !strncmp(strExt, "bal", strExt.GetLength()) ||
					 !strncmp(strExt, "Bal", strExt.GetLength()) || !strncmp(strExt, "bAl", strExt.GetLength()) || 
					 !strncmp(strExt, "baL", strExt.GetLength()) || !strncmp(strExt, "BAl", strExt.GetLength()) ||
					 !strncmp(strExt, "bAL", strExt.GetLength()) || !strncmp(strExt, "BaL", strExt.GetLength()) )
				ftype =  11;
			else if( !strncmp(strExt, "BMP", strExt.GetLength()) || !strncmp(strExt, "bmp", strExt.GetLength()) ||
					 !strncmp(strExt, "Bmp", strExt.GetLength()) || !strncmp(strExt, "bMp", strExt.GetLength()) || 
					 !strncmp(strExt, "bmP", strExt.GetLength()) || !strncmp(strExt, "BMp", strExt.GetLength()) ||
					 !strncmp(strExt, "bMP", strExt.GetLength()) || !strncmp(strExt, "BmP", strExt.GetLength()) )
				ftype =  12;
			else
				ftype = 0;
					
			if( !ftype )
				return;
	
			if( ftype == 10 )
				FileOpen(fname);
		}
	}

//	CInsp2* pInsp = CInsp2::GetPtr();
// 	pInsp->m_RejLotBuf->RemoveAll();
// 	pInsp->m_RejTrayBuf->RemoveAll();
}

bool CFileManagePage::FileOpen(const char* fname)
{
	//DWORD  Dwdatasu;
	CString str;
	//HANDLE hFile, hFile2;
	//char buf[300];
	char ffname[300], ch;
	CString filepath, filepath_M, filepath_Lay;
	
	if(m_OpenNowSelFile)
	{
		filepath = "C:\\Hitvwork\\Data\\";
		filepath_M = "C:\\Hitvwork\\MData\\";
		filepath_Lay = "C:\\Hitvwork\\MData\\";
	}
	else
	{
		filepath ="C:\\Hitvwork\\Data\\";
		filepath_M = "C:\\Hitvwork\\MData\\";
		filepath_Lay = "C:\\Hitvwork\\MData\\";
	}

	if( FALSE /*theApp.MarkPkg.bUseFTP == TRUE*/) // Not Use :: 251204 kms
	{
		pFrame1->OpenFtpServer();

		if(TRUE)
		{
			CFileFind finder;
			BOOL bWorking = finder.FindFile(filepath+"*.*");
			while(bWorking)
			{
				bWorking = finder.FindNextFile();

				if(finder.IsDots())
				{
					continue;
				}
				CString filePath = finder.GetFilePath();
				DeleteFile(filePath);
			}
			finder.Close();
		}

		if( pFrame1->m_pConnection != NULL)
		{
			BOOL bFindFile = FALSE;
			CString sFileName;
			BOOL bExistFile = FALSE;
			CFtpFileFind *m_pFileFind = NULL;
			if(m_pFileFind)
				delete m_pFileFind;
			m_pFileFind = new CFtpFileFind(pFrame1->m_pConnection);

			bExistFile = m_pFileFind->FindFile(fname);
			while(bExistFile)
			{
				bExistFile = m_pFileFind->FindNextFile();
				sFileName = m_pFileFind->GetFileName();
			}
			CString strFilePath,strLocal;
			strFilePath.Format("%s",fname);
			strLocal.Format("C:\\Hitvwork\\Data\\%s", fname);

			if(sFileName == fname)
			{
				pFrame1->m_pConnection->GetFile(strFilePath, strLocal);
				//AfxMessageBox("성공");
				bFTP_NOFILE = FALSE;
			}
			else
			{
				if(!bFTP_NOFILE)
				{
					AfxMessageBox("FTP 서버에서 파일을 찾을수 없습니다.");
					bFTP_NOFILE = TRUE;
				}

				//				return FALSE;
			}

			m_pFileFind->Close();
			pFrame1->CloseFtpServer();
		}
		else
		{
			AfxMessageBox("FTP Connection Error");
		}
	}


// 	CString strData;
// 	strData.Format("%s", fname);
// 	strData.MakeUpper();

	filepath += fname;
	filepath_Lay += fname;
	filepath_Lay.Replace(".ini","");
	filepath_Lay+="_Lay.ini";

	filepath_M += "M_Data.ini";

	//170216 , add
	CFileFind fFind;
	if(FALSE == fFind.FindFile(filepath))
	{
		CString strMsg;
		strMsg.Format("Cannot find file %d : %s",pFrame1->LanInface.JobNo,fname);
		pFrame1->WriteLog(strMsg);
		pFrame1->pErrShoot.AddMessage(strMsg,1);
		return false;
	}
	else
		pFrame1->AutoTeachDlg.m_Chk_Device.ShowWindow(FALSE);

//   filepath = filepath + strData;
//	filepath_M = filepath_M + _T("M_Data.ini");
	
	//Sleep(1000);
	
 	
 #ifdef WRITE_RECEPI_INI	
	hFile = CreateFile(filepath, GENERIC_READ, (DWORD)fname);
		CloseHandle(hFile);
		return false;
	}
	
	if( !ReadFile(hFile, &theApp.MarkPkg, sizeof(LMARK_PKG_INFO), &Dwdatasu, NULL) ) {
		sprintf_s(buf, "File reading error<%d>", Dwdatasu);
		CloseHandle(hFile);		
		return false;
	}
#else
	UserReadProfileString_Lay( filepath_Lay );
	UserReadProfileString( filepath );
	UserReadProfileString_M( filepath_M );

	if(m_OpenServerFile)
	{
		CFile cFile;
		CFileFind* fFinder = new CFileFind();
		if(fFinder->FindFile(filepath))
		{
			cFile.Remove(filepath);
		}
		fFinder->Close();
	}
	
#endif

#ifndef _DEBUG

	if( (theApp.MarkPkg.nFinLTPort >=0) && (theApp.MarkPkg.nPreLTPort >= 0) )
	{
		CHitsLightCtrl::GetInstance().InitComportConnet( theApp.MarkPkg.nFinLTPort, theApp.MarkPkg.nPreLTPort );

		CHitsLightCtrl::GetInstance().SetHitsLight( 0, TRUE, Grab_Default );
		CHitsLightCtrl::GetInstance().SetHitsLight( 1, TRUE, Grab_Default );
	}
	else
	{
		AfxMessageBox(_T("Light Port를 확인하세요"));
	}
#endif
	
	
	
	if( pFrame1->LanInface.strOcr.GetLength() )
	{
		//	memcpy( theApp.MarkPkg.ManualOcrChar, (LPCTSTR)pFrame1->LanInface.strOcr, 14/*pFrame1->LanInface.strOcr.GetLength()*/);
		memset( theApp.MarkPkg.ManualOcrChar, 0x00, MAX_OCR_NUM ); 
		memcpy( theApp.MarkPkg.ManualOcrChar, (LPCTSTR)pFrame1->LanInface.strOcr, pFrame1->LanInface.strOcr.GetLength());
	}
	
	
    
	strOpenFile = fname;
	
	for(short i = 0; i < 200; i++)
	{
		ch = fname[i];
		if( (fname[i]=='.') && (fname[i+1]=='i' || fname[i+1]=='I') 
			&& (fname[i+2]=='n' || fname[i+2]=='N') 
			&& (fname[i+3]=='i' || fname[i+3]=='I') )
		{
			ffname[i] = NULL;
			break;
		}
		else
			ffname[i] = ch;
	}
	
	pFrame1->EFind.RestoreModels(ffname);				// Load eMatch Model
	pFrame1->SysDialogBar.SetCurrentFileName(fname);    // Display 현재 파일 Name 
	
    Wconfig.RecentFile = fname;
	pFrame1->SysDialogBar.SetCurrentFileNum(m_nMnlSelectedNum);

#ifdef WRITE_RECEPI_INI
	CloseHandle(hFile);
#endif
	bNewDataOpen =true;
	
	SetTimer(100, 500, NULL);	
	UpdateData(false);
	
	return true;	
}


bool CFileManagePage::FileSave(const char *fname) 
{
	CString strData;
	char ffname[300];
	char ch;
	HANDLE hFile2; //hFile, 
	//DWORD  Dwdatasu;
	char buf[300];
	CString filepath;
	CString filepath_Lay; // 장비별 레이아웃 티칭값
	CString filepath_M; // 장비별 조명 값

	strData.Format("%s", fname);
	strData.MakeUpper();

	if(m_OpenNowSelFile)
	{
		filepath="C:\\Hitvwork\\Data\\";
		filepath_Lay="C:\\Hitvwork\\MData\\";
		filepath_M="C:\\Hitvwork\\MData\\";
		//		filepath_Ftp = "C:\\Hitvwork\\MData\\";

	}
	else
	{
		filepath="C:\\Hitvwork\\Data\\";
		filepath_Lay="C:\\Hitvwork\\MData\\";
		filepath_M="C:\\Hitvwork\\MData\\";
		//		filepath_Ftp = "C:\\Hitvwork\\MData\\";
	}
	CString filepath_M_forder = "C:\\Hitvwork\\MData";
	CFileStatus status;
	if(CFile::GetStatus(filepath_M_forder, status))
	{
	}
	else
	{
		hFile2 = CreateFile(filepath_M_forder, GENERIC_READ, (DWORD)0, NULL, OPEN_EXISTING, (DWORD)0, 0);
		if(hFile2 == INVALID_HANDLE_VALUE) {
			sprintf(buf, "a> Can not open file<%s>", fname);
			CloseHandle(hFile2);
		}
	}
	filepath+=fname;
	filepath_Lay+=fname;
	filepath_Lay.Replace(".ini","");
	filepath_Lay+= "_Lay.ini";
	filepath_M+="M_Data.ini";


#ifdef WRITE_RECEPI_INI
	hFile = CreateFile(filepath.operator LPCTSTR(), GENERIC_WRITE, (DWORD)0, NULL, CREATE_ALWAYS, (DWORD)0, 0);
	//theApp.CopyToSave();
	
	//	if(WriteFile(hFile,(LPSTR)Sdata,sizeof(SAVE_DATA),&Dwdatasu,NULL))
		if(WriteFile(hFile, &theApp.MarkPkg, sizeof(LMARK_PKG_INFO), &Dwdatasu, NULL))
		{
			if(sizeof(LMARK_PKG_INFO)!=Dwdatasu)
			{
				sprintf_s(buf,"File saving error%d",Dwdatasu);
				AfxMessageBox(buf);
				return false;
			}
			else 
			{
				//m_bFileAutoRunOk=true;
				//RegWrite(fname);
				//SetCurFileName(fname);
			}
		}
		else
		{
			sprintf_s(buf,"File saving error<%s>",fname);
			AfxMessageBox(buf);
			return false;
		}
#else
		UserWriteProfileString_Lay( filepath_Lay );
		UserWriteProfileString_M( filepath_M );
		UserWriteProfileString( filepath );
		
		
		/*
		//dihans_140402 , putfile test
		BOOL flag;
		try
		{
			m_pFtpCon = m_ftpSession.GetFtpConnection(m_ftpIP, m_ftpUser, m_ftpPW);
			flag = TRUE;
		}
		catch (CInternetException* e)
		{
			flag = FALSE;
			e->ReportError(MB_ICONEXCLAMATION);
			return false;
		}
		
		if(flag)
		{
			m_pFtpCon->SetCurrentDirectory(m_ftpDir);
			CFtpFileFind finder(m_pFtpCon);
			CFileFind fFind;
			CString strRemote,strLocal;
			strLocal.Format("%s",filepath);
			strRemote.Format("%s\\%s",m_ftpDir,fname);
			
			if(fFind.FindFile(strLocal))
			{
				BOOL bResult = m_pFtpCon->PutFile(strRemote,strLocal);
			}

			finder.Close();
			m_pFtpCon->Close();
		}		
		*/
#endif

	//_lclose(fh);
	strOpenFile=fname;
	for(short i=0; i<250; i++)
	{
		ch = fname[i];
		if(fname[i]=='.' && (fname[i+1]=='i' || fname[i+1]=='I')  
			&& (fname[i+2]=='n' || fname[i+2]=='N') && (fname[i+3]=='i' || fname[i+3]=='I'))
		{
			ffname[i] = NULL;
			break;
		}
		else
		{
			ffname[i] = ch;
		}
	}
	
	//_lclose(fh);
	pFrame1->EFind.SaveModels(ffname);
	//pFrame1->BgaProc.SaveModels(ffname);
	//pFrame1->ToolProc.SaveModels(ffname);
	pFrame1->SysDialogBar.SetCurrentFileName(fname);
	//m_CurFileName =fname;
	Wconfig.RecentFile = fname;
#ifdef WRITE_RECEPI_INI	
	CloseHandle(hFile);
#endif
	UpdateData(false);
	return true;
}

BOOL CFileManagePage::UserWriteProfileString_Lay( CString strFilePath )
{

	CString strPathName ;

	strPathName.Format("%s", strFilePath );
	strPathName.Replace(".ini","");
	strPathName += _T(".ini");

	CFileStatus status;
	if(CFile::GetStatus(strPathName, status))
	{
	}
	else
	{
		HANDLE hFile2;
		hFile2 = CreateFile(strPathName, GENERIC_READ, (DWORD)0, NULL, OPEN_EXISTING, (DWORD)0, 0);
		if(hFile2 == INVALID_HANDLE_VALUE) {
			//sprintf(buf, "a> Can not open file<%s>", fname);
			CloseHandle(hFile2);
		}
	}

	CString strTemp, strTemp2;
	//---------------------InLet----------------------------------
	strTemp.Format("%d", theApp.MarkPkg.InUnitPitchTrack.left );
	::WritePrivateProfileString( _T("###INLET####"), _T("IN UNIT PITCH TRACKER LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.InUnitPitchTrack.top );
	::WritePrivateProfileString( _T("###INLET####"), _T("IN UNIT PITCH TRACKER TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.InUnitPitchTrack.right );
	::WritePrivateProfileString( _T("###INLET####"), _T("IN UNIT PITCH TRACKER RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.InUnitPitchTrack.bottom );
	::WritePrivateProfileString( _T("###INLET####"), _T("IN UNIT PITCH TRACKER BOTTOM"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.InPkgPitchX );
	::WritePrivateProfileString( _T("###INLET####"), _T("Pre Vision Pkg  Hor. Pitch"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.InPkgPitchY );
	::WritePrivateProfileString( _T("###INLET####"), _T("Pre Vision Pkg  Ver. Pitch"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.OcrAreaTrack.left );
	::WritePrivateProfileString( _T("###INLET####"), _T("IN OCR TRACKER LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OcrAreaTrack.top );
	::WritePrivateProfileString( _T("###INLET####"), _T("IN OCR TRACKER TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OcrAreaTrack.right );
	::WritePrivateProfileString( _T("###INLET####"), _T("IN OCR TRACKER RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OcrAreaTrack.bottom );
	::WritePrivateProfileString( _T("###INLET####"), _T("IN OCR TRACKER BOTTOM"), strTemp, strPathName );

	//-----------------------------------------------------------------------------------------------------------------------------------------
	//---------------------InLet Edge-------------------------------
	strTemp.Format("%d", theApp.MarkPkg.InUnitEdgeTrack.left );
	::WritePrivateProfileString( _T("###INLET EDGE####"), _T("IN UNIT EDGE TRACKER LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.InUnitEdgeTrack.top );
	::WritePrivateProfileString( _T("###INLET EDGE####"), _T("IN UNIT EDGE TRACKER TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.InUnitEdgeTrack.right );
	::WritePrivateProfileString( _T("###INLET EDGE####"), _T("IN UNIT EDGE TRACKER RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.InUnitEdgeTrack.bottom );
	::WritePrivateProfileString( _T("###INLET EDGE####"), _T("IN UNIT EDGE TRACKER BOTTOM"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nPreEdgeCol0);
	::WritePrivateProfileString( _T("###INLET EDGE####"), _T("IN UNIT EDGE COL0"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nPreEdgeCol1);
	::WritePrivateProfileString( _T("###INLET EDGE####"), _T("IN UNIT EDGE COL1"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nPreEdgeCol2);
	::WritePrivateProfileString( _T("###INLET EDGE####"), _T("IN UNIT EDGE COL2"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nPreEdgeLength2);
	::WritePrivateProfileString( _T("###INLET EDGE####"), _T("IN UNIT EDGE LENGTH2"), strTemp, strPathName );
	//------------------------------------------------------------------------------------------------------------------------------------------
	//---------------------Common-------------------------------------
	strTemp.Format("%d", theApp.MarkPkg.nPreEdgePara1 );
	::WritePrivateProfileString( _T("###COMMON####"), _T("Inlet Edge Para1"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nPreEdgePara2 );
	::WritePrivateProfileString( _T("###COMMON####"), _T("Inlet Edge Para2"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nPreEdgePara3 );
	::WritePrivateProfileString( _T("###COMMON####"), _T("Inlet Edge Para3"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nPreEdgePara4 );
	::WritePrivateProfileString( _T("###COMMON####"), _T("Inlet Edge Para4"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nPreEdgePara5 );
	::WritePrivateProfileString( _T("###COMMON####"), _T("Inlet Edge Para5"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nPreEdgePara6 );
	::WritePrivateProfileString( _T("###COMMON####"), _T("Inlet Edge Para6"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nPreEdgePara7 );
	::WritePrivateProfileString( _T("###COMMON####"), _T("Inlet Edge Para7"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nPreEdgePara8 );
	::WritePrivateProfileString( _T("###COMMON####"), _T("Inlet Edge Para8"), strTemp, strPathName );

	// 	strTemp.Format("%d", theApp.MarkPkg.nPreEdgePara9 );
	// 	::WritePrivateProfileString( _T("###COMMON####"), _T("Inlet Edge Para9"), strTemp, strPathName );
	// 	
	// 	strTemp.Format("%d", theApp.MarkPkg.nPreEdgePara10 );
	// 	::WritePrivateProfileString( _T("###COMMON####"), _T("Inlet Edge Para10"), strTemp, strPathName );
	//------------------------------------------------------------------------------------------------------------------------------------------
	//-------------------------OutLet----------------------
	strTemp.Format("%d", theApp.MarkPkg.UnitPitchTrack.left );
	::WritePrivateProfileString( _T("###OUTLET####"), _T("MARK UNIT PITCH TRACKER LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.UnitPitchTrack.top );
	::WritePrivateProfileString( _T("###OUTLET####"), _T("MARK UNIT PITCH TRACKER TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.UnitPitchTrack.right );
	::WritePrivateProfileString( _T("###OUTLET####"), _T("MARK UNIT PITCH TRACKER RIGHT"), strTemp, strPathName ); 
	strTemp.Format("%d", theApp.MarkPkg.UnitPitchTrack.bottom );
	::WritePrivateProfileString( _T("###OUTLET####"), _T("MARK UNIT PITCH TRACKER BOTTOM"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutPkgPitchX );
	::WritePrivateProfileString( _T("###OUTLET####"), _T("Final Vision Pkg  Hor. Pitch"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutPkgPitchY );
	::WritePrivateProfileString( _T("###OUTLET####"), _T("Final Vision Pkg  Ver. Pitch"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.MarkTrack.left );
	::WritePrivateProfileString( _T("###OUTLET####"), _T("MARK TRACKER LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.MarkTrack.top );
	::WritePrivateProfileString( _T("###OUTLET####"), _T("MARK TRACKER TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.MarkTrack.right );
	::WritePrivateProfileString( _T("###OUTLET####"), _T("MARK TRACKER RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.MarkTrack.bottom );
	::WritePrivateProfileString( _T("###OUTLET####"), _T("MARK TRACKER BOTTOM"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.MarkOCRTrack.left );
	::WritePrivateProfileString( _T("###OUTLET####"), _T("MARK OCR TRACKER LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.MarkOCRTrack.top );
	::WritePrivateProfileString( _T("###OUTLET####"), _T("MARK OCR TRACKER TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.MarkOCRTrack.right );
	::WritePrivateProfileString( _T("###OUTLET####"), _T("MARK OCR TRACKER RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.MarkOCRTrack.bottom );
	::WritePrivateProfileString( _T("###OUTLET####"), _T("MARK OCR TRACKER BOTTOM"), strTemp, strPathName );

	//------------------------------------------------------------------------------------------------------------------------------------------
	//------------------------OutLet Edge-------------------
	strTemp.Format("%d", theApp.MarkPkg.OutUnitEdgeTrack.left );
	::WritePrivateProfileString( _T("###OUTLET EDGE####"), _T("OUT UNIT EDGE TRACKER LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutUnitEdgeTrack.top );
	::WritePrivateProfileString( _T("###OUTLET EDGE####"), _T("OUT UNIT EDGE TRACKER TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutUnitEdgeTrack.right );
	::WritePrivateProfileString( _T("###OUTLET EDGE####"), _T("OUT UNIT EDGE TRACKER RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutUnitEdgeTrack.bottom );
	::WritePrivateProfileString( _T("###OUTLET EDGE####"), _T("OUT UNIT EDGE TRACKER BOTTOM"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nFinEdgeCol0 );
	::WritePrivateProfileString( _T("###OUTLET EDGE####"), _T("OUT UNIT EDGE COL0"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nFinEdgeCol1 );
	::WritePrivateProfileString( _T("###OUTLET EDGE####"), _T("OUT UNIT EDGE COL1"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nFinEdgeCol2 );
	::WritePrivateProfileString( _T("###OUTLET EDGE####"), _T("OUT UNIT EDGE COL2"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nFinEdgeLength2 );
	::WritePrivateProfileString( _T("###OUTLET EDGE####"), _T("OUT UNIT EDGE LENGTH2"), strTemp, strPathName );
	//------------------------------------------------------------------------------------------------------------------------------------------
	return TRUE;
}

BOOL CFileManagePage::UserReadProfileString_Lay( LPCTSTR strFilePath )
{

	CString strMsg;
	strMsg.Format("Layout Para Loading(%s)", strFilePath);
	pFrame1->WriteLog(strMsg);

	CString lpszFilePathName;

	TCHAR	tcData[MAX_PATH];
	lpszFilePathName.Format("%s", strFilePath );
	lpszFilePathName.Replace(".ini","");
	lpszFilePathName += _T(".ini");

	//---------------------InLet----------------------------------
	::GetPrivateProfileString( _T("###INLET####"), _T("IN UNIT PITCH TRACKER LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.InUnitPitchTrack.left = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET####"), _T("IN UNIT PITCH TRACKER TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.InUnitPitchTrack.top = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET####"), _T("IN UNIT PITCH TRACKER RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.InUnitPitchTrack.right = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET####"), _T("IN UNIT PITCH TRACKER BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.InUnitPitchTrack.bottom = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET####"), _T("Pre Vision Pkg  Hor. Pitch"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.InPkgPitchX = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET####"), _T("Pre Vision Pkg  Ver. Pitch"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.InPkgPitchY = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###INLET####"), _T("IN OCR TRACKER LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OcrAreaTrack.left = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET####"), _T("IN OCR TRACKER TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OcrAreaTrack.top = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET####"), _T("IN OCR TRACKER RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OcrAreaTrack.right = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET####"), _T("IN OCR TRACKER BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OcrAreaTrack.bottom = (LONG)_tcstod( tcData, NULL );

	//-----------------------------------------------------------------------------------------------------------------------------------------
	//---------------------InLet Edge-------------------------------
	::GetPrivateProfileString( _T("###INLET EDGE####"), _T("IN UNIT EDGE TRACKER LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.InUnitEdgeTrack.left = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET EDGE####"), _T("IN UNIT EDGE TRACKER TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.InUnitEdgeTrack.top = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET EDGE####"), _T("IN UNIT EDGE TRACKER RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.InUnitEdgeTrack.right = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET EDGE####"), _T("IN UNIT EDGE TRACKER BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.InUnitEdgeTrack.bottom = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET EDGE####"), _T("IN UNIT EDGE COL0"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreEdgeCol0 = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET EDGE####"), _T("IN UNIT EDGE COL1"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreEdgeCol1 = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET EDGE####"), _T("IN UNIT EDGE COL2"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreEdgeCol2 = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET EDGE####"), _T("IN UNIT EDGE LENGTH2"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreEdgeLength2 = (int)_tcstod( tcData, NULL );
	//------------------------------------------------------------------------------------------------------------------------------------------
	//---------------------Common-------------------------------------
	::GetPrivateProfileString( _T("###COMMON####"), _T("Inlet Edge Para1"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreEdgePara1  = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###COMMON####"), _T("Inlet Edge Para2"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreEdgePara2  = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###COMMON####"), _T("Inlet Edge Para3"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreEdgePara3  = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###COMMON####"), _T("Inlet Edge Para4"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreEdgePara4  = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###COMMON####"), _T("Inlet Edge Para5"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreEdgePara5  = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###COMMON####"), _T("Inlet Edge Para6"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreEdgePara6  = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###COMMON####"), _T("Inlet Edge Para7"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreEdgePara7  = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###COMMON####"), _T("Inlet Edge Para8"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreEdgePara8  = (int)_tcstod( tcData, NULL );

	//  	::GetPrivateProfileString( _T("###COMMON####"), _T("Inlet Edge Para9"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//  	theApp.MarkPkg.nPreEdgePara9  = _tcstod( tcData, NULL );
	//  	
	//  	::GetPrivateProfileString( _T("###COMMON####"), _T("Inlet Edge Para10"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//  	theApp.MarkPkg.nPreEdgePara10  = _tcstod( tcData, NULL );
	//------------------------------------------------------------------------------------------------------------------------------------------
	//-------------------------OutLet----------------------
	::GetPrivateProfileString( _T("###OUTLET####"), _T("MARK UNIT PITCH TRACKER LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.UnitPitchTrack.left = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###OUTLET####"), _T("MARK UNIT PITCH TRACKER TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.UnitPitchTrack.top = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###OUTLET####"), _T("MARK UNIT PITCH TRACKER RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.UnitPitchTrack.right = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###OUTLET####"), _T("MARK UNIT PITCH TRACKER BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.UnitPitchTrack.bottom = (LONG)_tcstod( tcData, NULL );

	strMsg.Format("MARK UNIT PITCH TRACKER(%d, %d, %d, %d)", theApp.MarkPkg.UnitPitchTrack.left, theApp.MarkPkg.UnitPitchTrack.top, 
		theApp.MarkPkg.UnitPitchTrack.right, theApp.MarkPkg.UnitPitchTrack.bottom);
	pFrame1->WriteLog(strMsg);

	::GetPrivateProfileString( _T("###OUTLET####"), _T("Final Vision Pkg  Hor. Pitch"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutPkgPitchX = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###OUTLET####"), _T("Final Vision Pkg  Ver. Pitch"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutPkgPitchY = (int)_tcstod( tcData, NULL );

	strMsg.Format("Final Vision Pkg Pitch(%d, %d)", theApp.MarkPkg.OutPkgPitchX, theApp.MarkPkg.OutPkgPitchY);
	pFrame1->WriteLog(strMsg);

	::GetPrivateProfileString( _T("###OUTLET####"), _T("MARK TRACKER LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.MarkTrack.left = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###OUTLET####"), _T("MARK TRACKER TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.MarkTrack.top = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###OUTLET####"), _T("MARK TRACKER RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.MarkTrack.right = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###OUTLET####"), _T("MARK TRACKER BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.MarkTrack.bottom = (LONG)_tcstod( tcData, NULL );

	strMsg.Format("MARK TRACKER LEFT(%d, %d, %d, %d)", theApp.MarkPkg.MarkTrack.left, theApp.MarkPkg.MarkTrack.top,
		theApp.MarkPkg.MarkTrack.right, theApp.MarkPkg.MarkTrack.bottom);
	pFrame1->WriteLog(strMsg);

	::GetPrivateProfileString( _T("###OUTLET####"), _T("MARK OCR TRACKER LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.MarkOCRTrack.left = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###OUTLET####"), _T("MARK OCR TRACKER TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.MarkOCRTrack.top = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###OUTLET####"), _T("MARK OCR TRACKER RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.MarkOCRTrack.right = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###OUTLET####"), _T("MARK OCR TRACKER BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.MarkOCRTrack.bottom = (LONG)_tcstod( tcData, NULL );

	//------------------------------------------------------------------------------------------------------------------------------------------
	//------------------------OutLet Edge-------------------
	::GetPrivateProfileString( _T("###OUTLET EDGE####"), _T("OUT UNIT EDGE TRACKER LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutUnitEdgeTrack.left = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###OUTLET EDGE####"), _T("OUT UNIT EDGE TRACKER TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutUnitEdgeTrack.top = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###OUTLET EDGE####"), _T("OUT UNIT EDGE TRACKER RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutUnitEdgeTrack.right = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###OUTLET EDGE####"), _T("OUT UNIT EDGE TRACKER BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutUnitEdgeTrack.bottom = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###OUTLET EDGE####"), _T("OUT UNIT EDGE COL0"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nFinEdgeCol0 = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###OUTLET EDGE####"), _T("OUT UNIT EDGE COL1"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nFinEdgeCol1 = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###OUTLET EDGE####"), _T("OUT UNIT EDGE COL2"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nFinEdgeCol2 = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###OUTLET EDGE####"), _T("OUT UNIT EDGE LENGTH2"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nFinEdgeLength2 = (int)_tcstol( tcData, NULL, 10);
	//------------------------------------------------------------------------------------------------------------------------------------------

	return TRUE;

}

BOOL CFileManagePage::UserReadProfileString_Ftp( LPCTSTR strFilePath )
{

	CString lpszFilePathName ;

	TCHAR	tcData[MAX_PATH];
	lpszFilePathName.Format("%s", strFilePath );
	lpszFilePathName.Replace(".ini","");
	lpszFilePathName += _T(".ini");

	///////////////////////////////////////////////////////////////////////////////////////////
	// 	Machine
	///////////////////////////////////////////////////////////////////////////////////////////

	CString strTemp;
	//FTP Connection Info
	::GetPrivateProfileString( _T("FTP Info"), _T("IP"),  _T("10.18.201.133"), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.strIP  = tcData;
	::GetPrivateProfileString( _T("FTP Info"), _T("User"),  _T("FTPUSER2"), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.strUser  = tcData;
	::GetPrivateProfileString( _T("FTP Info"), _T("Pass"),  _T("FTPUSER20"), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.strPass  = tcData;
	::GetPrivateProfileString( _T("FTP Info"), _T("Path"),  _T("MKVISION/"), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.strPath  = tcData;
	::GetPrivateProfileString( _T("FTP Info"), _T("USE_FTP"),  _T("0"), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bUseFTP  = (BOOL)_tcstod( tcData, NULL );

	return TRUE;
}


BOOL CFileManagePage::UserReadProfileString_M( LPCTSTR strFilePath )
{
	CString lpszFilePathName ;
	
	TCHAR	tcData[MAX_PATH];
	lpszFilePathName.Format("%s", strFilePath );
	lpszFilePathName.Replace(".ini","");
	lpszFilePathName += _T(".ini");
	
	///////////////////////////////////////////////////////////////////////////////////////////
	// 	Machine
	///////////////////////////////////////////////////////////////////////////////////////////
	
	CString strTemp;
	//Edge
	::GetPrivateProfileString( _T("Machine Data"), _T("Pre Light Diff"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	pFrame1->Pre_Light_M  = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("Machine Data"), _T("Fin Light Diff"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	pFrame1->Fin_Light_M  = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("Machine Data"), _T("Pre Gain Diff"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	pFrame1->Pre_Gain_M  = (float)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("Machine Data"), _T("Fin Gain Diff"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	pFrame1->Fin_Gain_M  = (float)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("Machine Data"), _T("Pre Offset Diff"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	pFrame1->Pre_Offset_M  = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("Machine Data"), _T("Fin Offset Diff"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	pFrame1->Fin_Offset_M  = (int)_tcstod( tcData, NULL );
	//Mark
	::GetPrivateProfileString( _T("Machine Data"), _T("Edge Pre Light Diff"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	pFrame1->Edge_Pre_Light_M  = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("Machine Data"), _T("Edge Fin Light Diff"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	pFrame1->Edge_Fin_Light_M  = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("Machine Data"), _T("Edge Pre Gain Diff"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	pFrame1->Edge_Pre_Gain_M  = (float)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("Machine Data"), _T("Edge Fin Gain Diff"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	pFrame1->Edge_Fin_Gain_M  = (float)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("Machine Data"), _T("Edge Pre Offset Diff"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	pFrame1->Edge_Pre_Offset_M  = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("Machine Data"), _T("Edge Fin Offset Diff"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	pFrame1->Edge_Fin_Offset_M  = (int)_tcstod( tcData, NULL );

	//I/O Card Check
	::GetPrivateProfileString( _T("Machine Data"), _T("USE HIT IO"),  _T("0"), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bChkUseHitIO = (BOOL)_tcstod( tcData, NULL );

	//Light Port
	::GetPrivateProfileString( _T("Machine Data"), _T("PRE LIGHT PORT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreLTPort = (int)_tcstod( tcData, NULL );
	
	::GetPrivateProfileString( _T("Machine Data"), _T("FINAL LIGHT PORT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nFinLTPort = (int)_tcstod( tcData, NULL );

	return TRUE;
}

BOOL CFileManagePage::UserWriteProfileString_Ftp( CString strFilePath )
{
	CString strPathName ;

	strPathName.Format("%s", strFilePath );
	strPathName.Replace(".ini","");
	strPathName += _T(".ini");

	CFileStatus status;
	if(CFile::GetStatus(strPathName, status))
	{
	}
	else
	{
		HANDLE hFile2;
		hFile2 = CreateFile(strFilePath, GENERIC_READ, (DWORD)0, NULL, OPEN_EXISTING, (DWORD)0, 0);
		if(hFile2 == INVALID_HANDLE_VALUE) {
			//sprintf(buf, "a> Can not open file<%s>", fname);
			CloseHandle(hFile2);
		}
	}
	//FTP Connection Info
	CString strTemp;
	strTemp = theApp.MarkPkg.strIP;
	::WritePrivateProfileString( _T("FTP Info"), _T("IP"), strTemp, strPathName );
	strTemp = theApp.MarkPkg.strUser;
	::WritePrivateProfileString( _T("FTP Info"), _T("User"), strTemp, strPathName );
	strTemp = theApp.MarkPkg.strPass;
	::WritePrivateProfileString( _T("FTP Info"), _T("Pass"), strTemp, strPathName );
	strTemp = theApp.MarkPkg.strPath;
	::WritePrivateProfileString( _T("FTP Info"), _T("Path"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.bUseFTP );
	::WritePrivateProfileString( _T("FTP Info"), _T("USE_FTP"), strTemp, strPathName );

	return TRUE;
}

BOOL CFileManagePage::UserReadProfileString( LPCTSTR strFilePath )
{

	CString lpszFilePathName ;
	
 	TCHAR	tcData[MAX_PATH];
	lpszFilePathName.Format("%s", strFilePath );
	lpszFilePathName.Replace(".ini","");
	lpszFilePathName += _T(".ini");

///////////////////////////////////////////////////////////////////////////////////////////
// 	INLET PARA1
///////////////////////////////////////////////////////////////////////////////////////////

	CString strTemp, strTemp2;

	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("OCR Matching Accept Ratio"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nOcrCharRatio  = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("OCR Confidence Accept Ratio"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nOcrCharRatio2  = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("Minimum OCR Character Width"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMinOCRCharWidth  = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("Minimum OCR Character Height"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMinOCRCharHeight  = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("Maximum OCR Character Width"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMaxOCRCharWidth  = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("Maximum OCR Character Height"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMaxOCRCharHeight  = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("Pin1  Accept Ratio"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.Pin1AcceptRaio  = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("OCR Threshold"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OcrThres  = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("Character Spacing"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OcrSpace  = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("Character Shift X"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OcrShiftX  = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("Character Shift Y"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OcrShiftY  = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("Inspection Line Number"),  _T(""), tcData, MAX_PATH, lpszFilePathName );	
	theApp.MarkPkg.OcrLineNum  = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("Pin1 Inspection"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.ChkPin1Insp  = (((int)_tcstod( tcData, NULL ))!=0);
	

	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("Offset(ID - B/G)"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nInMarkOffset  = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("Accept NUMBER(E.A.)"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nInMarkRatio  = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("Inlet Mark Inspect"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bChkInMark  = (((int)_tcstod( tcData, NULL ))!=0);

	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("UnitOffset(ID - B/G)"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nInUnitOffset  = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("UnitAccept NUMBER(E.A.)"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nInUnitRatio  = (int)_tcstod( tcData, NULL );
// 	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("Inlet Unit Inspect"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
// 	theApp.MarkPkg.bChkInUnit  = _tcstod( tcData, NULL );

// 	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("Inlet Unit Inspect Second X"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
// 	theApp.MarkPkg.nInUnitSecondX  = _tcstod( tcData, NULL );
// 	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("Inlet Unit Inspect Second Y"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
// 	theApp.MarkPkg.nInUnitSecondY  = _tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("Inlet Ocr Manual Num"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.stOCRMENUALNUM.bOcrMenualNum  = (((int)_tcstod( tcData, NULL ))!=0);

	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("Inlet Ocr Tc Data"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.stOCRMENUALNUM.bOcr_4_8  = (((int)_tcstod( tcData, NULL ))!=0);


///////////////////////////////////////////////////////////////////////////////////////////
// 	INLET PARA2
///////////////////////////////////////////////////////////////////////////////////////////


	::GetPrivateProfileString( _T("###INLET PARA2####"), _T("Characeter"),  _T(""), theApp.MarkPkg.ManualOcrChar, MAX_PATH, lpszFilePathName );

	::GetPrivateProfileString( _T("###INLET PARA2####"), _T("OCR MANUAL"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OcrManual  = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###INLET PARA2####"), _T("Num of Insp Character"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.InspOcrNum  = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###INLET PARA2####"), _T("OCR Inspection Gray Value"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.InspOcrGV  = (int)_tcstod( tcData, NULL );

	for(int i = 0; i < MAX_OCR_NUM; i++ )
	{		
		strTemp2.Format("NON INSPECT ODHER BY OCR SELECT[%d]", i );
		::GetPrivateProfileString( _T("###INLET PARA2####"), strTemp2,  _T(""), tcData, MAX_PATH, lpszFilePathName );
		theApp.MarkPkg.UseOCRSelectInsp[i]  = (BOOL)(_tcstod( tcData, NULL ));
	}
	
//	::GetPrivateProfileString( _T("###INLET PARA2####"), _T("OCR Inspection Rotate Image"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
//	theApp.MarkPkg.RotateImage  = (int)(_tcstod( tcData, NULL ));
	::GetPrivateProfileString( _T("###INLET PARA2####"), _T("OCR Rotate Degree"),  _T("0"), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.RotateImage  = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###INLET PARA2####"), _T("OCR Foreign Material Pass"),  _T("0"), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bForeignMaterialPass  = (BOOL)_tcstod( tcData, NULL );

	///////////////////////////////////////////////////////////////////////////////////////////
	//  	MARK PARA2
	///////////////////////////////////////////////////////////////////////////////////////////
	
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Minimum Character Width"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMinCharWidth = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Minimum Character Height"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMinCharHeight = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Maximum Character Width"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMaxCharWidth = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Maximum Character Height"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMaxCharHeight = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Charcter Broken"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bIsChBroken = (((int)_tcstod( tcData, NULL ))!=0);
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Charcter Broken Size Tol"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.ChBroSizeTol = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Charcter Broken Offset GV"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.BrokenOffsetGV = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Charcter Broken XY OP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bIsChBroken_XY_OP = (BOOL)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Charcter Broken Offset Width"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nBroken_Width = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Charcter Broken Offset Height"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nBroken_Height = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Auto Teach Offset Width"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nAutoTeach_Offset_Width = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Auto Teach Offset Height"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nAutoTeach_Offset_Height = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Charcter Counte"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bIsChCounte = (BOOL)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Character Counte Min"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nCharacter_Counte_Min = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Character Counte Max"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nCharacter_Counte_Max = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Character Contrast"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bIsChContrast = (((int)_tcstod( tcData, NULL ))!=0);
	// 	theApp.MarkPkg.nMinCharWidth );
	// 	::GetPrivateProfileString( _T("###MARK PARA####"), _T("MARK CONTRAST SIZE TOL"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Character Contrast Offset GV"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.ChContGvTol = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Mark Position"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bIsMarkPosition = (((int)_tcstod( tcData, NULL ))!= 0);
// 	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Mark Position Size Tol"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
// 	theApp.MarkPkg.MarkPosTol = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Mark Position Size Tol_X"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.MarkPosTol_X = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Mark Position Size Tol_Y"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.MarkPosTol_Y = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Scratch"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bIsScratch = (((int)_tcstod( tcData, NULL )) !=0);
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Scratch Size Tol"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.ScrSizeTol = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Scratch Offset GV"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.ScrOffsetTol = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Charcter Over Print"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bIsOverPrint = (((int)_tcstod( tcData, NULL ))!=0);
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Charcter Over Print Size Tol"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OverPrintTol = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Charcter Over Print Offset GV"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OverprintOffsetGV = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Mark Angle"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bIsMarkAngle = (((int)_tcstod( tcData, NULL ))!=0);
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Mark Run Angle"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bIsRunMarkAngle = (((int)_tcstod( tcData, NULL ))!=0);
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Mark Angle Degree Tol"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.MarkAngleTol = (float)(_tcstod( tcData, NULL ));
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Mark Run Angle Degree Tol"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.RunMarkAngleTol = (float)(_tcstod( tcData, NULL ));
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Mark Model Angle Degree Tol"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.dFinTeachModelAngle = (_tcstod( tcData, NULL ));

	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Mark Position2"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bIsMarkPosition2 = (BOOL)(_tcstod( tcData, NULL ));

	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Mark Position2 LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkPosLeft = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Mark Position2 TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkPosTop = (int)_tcstod( tcData, NULL );
 	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Mark Position2 RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
 	theApp.MarkPkg.nMarkPosRight = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Mark Position2 BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkPosBtm = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Mark Position2 LEFTEX"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkPosLeftEx = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Mark Position2 TOPEX"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkPosTopEx = (int)_tcstod( tcData, NULL );
 	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Mark Position2 RIGHTEX"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
 	theApp.MarkPkg.nMarkPosRightEx = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Mark Position2 BOTTOMEX"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkPosBtmEx = (int)_tcstod( tcData, NULL );


	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Mark Position2 THRESHOLD"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.MarkPosDefThres = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Size-X"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.MarkPosDefWidth = (int)_tcstod( tcData, NULL );
 	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Size-Y"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
 	theApp.MarkPkg.MarkPosDefHeight = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Blob Width"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nAngleSizeWidth = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Blob Height"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nAngleSizeHeight = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Blob Number"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nBlobCount = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Angel Blob Plus GV"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkAngleBlobPlusGV = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Angle Blob Minus GV"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkAngleBlobMinusGV = (int)_tcstod( tcData, NULL );
	
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Use Mask"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bChkMask = (((int)_tcstod( tcData, NULL ))!=0);

	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Use Character Move Skill"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.ex_Chk_Char_Move = (BOOL)(_tcstod( tcData, NULL ));
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Char Extension Search Area"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.ex_nChar_Move = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Extension Reject Ratio(%)"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.ex_nChar_Move_Rej = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Extension Reject Distance(pixel)"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.ex_nCHMOVE_DISTANCE = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Chk Dot Mark"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bChkDotMark = (BOOL)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Chk Mark Center Insp"),  _T("1"), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bChkMarkCenterInsp = (BOOL)_tcstod( tcData, NULL );	

	::GetPrivateProfileString( _T("###MARK PARA####"), _T("Marking Direction"),  _T("0"), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkRotate = (int)_tcstod( tcData, NULL ); // bVerticalmark -> nMarkRotate(0,90,180,270) :: 251027 kms 

	///////////////////////////////////////////////////////////////////////////////////////////
	//   COMMON PARAM
	///////////////////////////////////////////////////////////////////////////////////////////
	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("Pre Vision Search Align Range X"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.InPkgRangeX = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("Pre Vision Search Align Range Y"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.InPkgRangeY = (int)_tcstod( tcData, NULL );
	//::GetPrivateProfileString( _T("###COMMON PARA####"), _T("Pre Vision Pkg  Hor. Pitch"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.InPkgPitchX = (int)_tcstod( tcData, NULL );
	//::GetPrivateProfileString( _T("###COMMON PARA####"), _T("Pre Vision Pkg  Ver. Pitch"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.InPkgPitchY = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("Final Vision Search Align Range X"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutPkgRangeX = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("Final Vision Search Align Range Y"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutPkgRangeY = (int)_tcstod( tcData, NULL );
	//::GetPrivateProfileString( _T("###COMMON PARA####"), _T("Final Vision Pkg  Hor. Pitch"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.OutPkgPitchX = (int)_tcstod( tcData, NULL );
	//::GetPrivateProfileString( _T("###COMMON PARA####"), _T("Final Vision Pkg  Ver. Pitch"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.OutPkgPitchY = (int)_tcstod( tcData, NULL );


	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("Shut Num. Tray"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.ShutTray = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("Hor. Tray  Pocket Number"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.TrayColNum = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("Ver. Tray  Pocket Number"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.TrayRowNum = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("Inspect Hor. Pkg Num a Shut"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.PkgCol = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("Inspect Ver. Pkg Num a Shut"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.PkgRow = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("ELIMATE DAY"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.ElimateDay = (int)_tcstod( tcData, NULL );

// 	CString strSubTitle;
// 	for(int i = 0 ; i < 3 ; i++)
// 	{
// 		strSubTitle.Format(_T("FINAL_GAIN_VALUE_%02d"), i);
// 		::GetPrivateProfileString( _T("###COMMON PARA####"), strSubTitle,  _T("1.f"), tcData, MAX_PATH, lpszFilePathName );
// 		theApp.MarkPkg.SldFinalGainVal[i] = (float)(_tcstod( tcData, NULL ));
// 		strSubTitle.Format(_T("FINAL_OFFSET_VALUE_%02d"), i);
// 		::GetPrivateProfileString( _T("###COMMON PARA####"), strSubTitle,  _T("0"), tcData, MAX_PATH, lpszFilePathName );
// 		theApp.MarkPkg.SldFinalOffsetVal[i] = (int)_tcstod( tcData, NULL );
// 
// 		if( i == 2) 
// 			continue;
// 
// 		strSubTitle.Format(_T("PRE_GAIN_VALUE_%02d"), i);
// 		::GetPrivateProfileString( _T("###COMMON PARA####"), strSubTitle,  _T("1.f"), tcData, MAX_PATH, lpszFilePathName );
// 		theApp.MarkPkg.SldPreGainVal[i] = (float)(_tcstod( tcData, NULL ));
// 		strSubTitle.Format(_T("PRE_OFFSET_VALUE_%02d"), i);
// 		::GetPrivateProfileString( _T("###COMMON PARA####"), strSubTitle,  _T("0"), tcData, MAX_PATH, lpszFilePathName );
// 		theApp.MarkPkg.SldPreOffsetVal[i] = (int)_tcstod( tcData, NULL );
// 	}
	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("PRE GAIN VALUE"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.SldPreGainVal = (float)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("PRE OFFSET VALUE"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.SldPreOffsetVal = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("FINAL GAIN VALUE"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.SldFinalGainVal = (float)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("FINAL OFFSET VALUE"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.SldFinalOffsetVal = (int)_tcstod( tcData, NULL );
	//Edge Gain, Offset
	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("PRE EDGE GAIN VALUE"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.SldPreGainVal_Edge = (float)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("PRE EDGE OFFSET VALUE"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.SldPreOffsetVal_Edge = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("FINAL EDGE GAIN VALUE"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.SldFinalGainVal_Edge = (float)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("FINAL EDGE OFFSET VALUE"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.SldFinalOffsetVal_Edge = (int)_tcstod( tcData, NULL );
	//Crack Gain, Offset
	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("FINAL CRACK GAIN VALUE"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.fSldFinalGainVal_Crack = (float)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("FINAL CRACK OFFSET VALUE"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nSldFinalOffsetVal_Crack = (int)_tcstod( tcData, NULL );

	//Light Value
	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("PRE EDGE LIGHT VALUE"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreEdgeLTVal = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("PRE LIGHT VALUE"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreLTVal = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("FINAL EDGE LIGHT VALUE"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nFinEdgeLTVal = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("FINAL LIGHT VALUE"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nFinLTVal = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###COMMON PARA####"), _T("FINAL CRACK LIGHT VALUE"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nFinCrackLTVal = (int)_tcstod( tcData, NULL );

	///////////////////////////////////////////////////////////////////////////////////////////
	//   TEACH PARAM
	///////////////////////////////////////////////////////////////////////////////////////////
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("PRE ALIGN TRACKER LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.PreAlignTrack.left = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("PRE ALIGN TRACKER TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.PreAlignTrack.top = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("PRE ALIGN TRACKER RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.PreAlignTrack.right = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("PRE ALIGN TRACKER BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.PreAlignTrack.bottom = (LONG)_tcstod( tcData, NULL );
		

	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("REFER UNIT DISTX"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.RefUnitDistX = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("REFER UNIT DISTY"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.RefUnitDistY = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("REFER UNIT DISTY2"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.RefUnitDistY2 = (int)_tcstod( tcData, NULL );
	
	
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("SURFACE TRACKER LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.SurfaceTrack.left = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("SURFACE TRACKER TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.SurfaceTrack.top = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("SURFACE TRACKER RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.SurfaceTrack.right = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("SURFACE TRACKER BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.SurfaceTrack.bottom = (LONG)_tcstod( tcData, NULL );
		
	//::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MARK TRACKER LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.MarkTrack.left = (int)_tcstod( tcData, NULL );
	//::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MARK TRACKER TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.MarkTrack.top = (int)_tcstod( tcData, NULL );
	//::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MARK TRACKER RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.MarkTrack.right = (int)_tcstod( tcData, NULL );
	//::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MARK TRACKER BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.MarkTrack.bottom = (int)_tcstod( tcData, NULL );	


	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("REF MARK DISTX"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.RefMarkDistX = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("REF MARK DISTY"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.RefMarkDistY = (int)_tcstod( tcData, NULL );
	

	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MASK TRACKER LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.MaskTrack.left = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MASK TRACKER TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.MaskTrack.top = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MASK TRACKER RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.MaskTrack.right = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MASK TRACKER BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.MaskTrack.bottom = (LONG)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("REF MASK DISTX"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.RefMaskDistX = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("REF MASK DISTY"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.RefMaskDistY = (int)_tcstod( tcData, NULL );

	//::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MARK UNIT PITCH TRACKER LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.UnitPitchTrack.left = (int)_tcstod( tcData, NULL );
	//::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MARK UNIT PITCH TRACKER TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.UnitPitchTrack.top = (int)_tcstod( tcData, NULL );
	//::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MARK UNIT PITCH TRACKER RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.UnitPitchTrack.right = (int)_tcstod( tcData, NULL );
	//::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MARK UNIT PITCH TRACKER BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.UnitPitchTrack.bottom = (int)_tcstod( tcData, NULL );

	//for outlet Mark Teach Dist
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT MARK TEACH DIST LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkTeachLeftDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT MARK TEACH DIST TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkTeachTopDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT MARK TEACH DIST RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkTeachRightDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT MARK TEACH DIST BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkTeachBottomDist = (int)_tcstod( tcData, NULL );
	//for outlet RunMark Dist
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT RUN MARK DIST LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nRunMarkLeftDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT RUN MARK DIST TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nRunMarkTopDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT RUN MARK DIST RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nRunMarkRightDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT RUN MARK DIST BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nRunMarkBottomDist = (int)_tcstod( tcData, NULL );
	//for outlet Mask Dist
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT MASK DIST LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nFinMaskLeftDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT MASK DIST TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nFinMaskTopDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT MASK DIST RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nFinMaskRightDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT MASK DIST BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nFinMaskBottomDist = (int)_tcstod( tcData, NULL );
	//for outlet Emp Dist
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMP DIST LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nFinEmpLeftDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMP DIST TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nFinEmpTopDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMP DIST RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nFinEmpRightDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMP DIST BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nFinEmpBottomDist = (int)_tcstod( tcData, NULL );
	//for outlet Empty Page
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT EDGE INSP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bChkFinEdge = (BOOL)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT EDGE VALUE"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutEdgeValue = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT EDGE RANGE"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nFinEdgeRange = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT EDGE ANGLE"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.dFinEdgeAngle = _tcstod( tcData, NULL );
	//for Outlet Chip-Out & Crack
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CHIP OUT INSP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bChkFinChipOut = (BOOL)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CRACK INSP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bChkFinCrack = (BOOL)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CHIP PASS INSP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bChkChipPass = (BOOL)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CHIP OUT THRES"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutChipThres = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CHIP OUT RATIO"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutChipRatio = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CHIP OUT WIDTH"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutChipWidth = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CHIP OUT HEIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutChipHeight = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CHIP OUT MARGIN"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutChipMargin = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CHIP PASS"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutChipPass = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CRACK THRES"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutCrackThres = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CRACK MIN WIDTH"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutCrackMinWidth = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CRACK MIN HEIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutCrackMinHeight = (int)_tcstod( tcData, NULL );
	//for Outlet EmptyPocket
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMPTY POCKET TRACKER LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutEmptyPocketTrack.left = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMPTY POCKET TRACKER TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutEmptyPocketTrack.top = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMPTY POCKET TRACKER RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutEmptyPocketTrack.right = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMPTY POCKET TRACKER BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutEmptyPocketTrack.bottom = (LONG)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMPTY POCKET INSP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bChkFinEmp = (BOOL)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMPTY POCKET VALUE"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.OutEmptyPocketValue = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMPTY POCKET COUNT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nFinEmptyCount = (int)_tcstod( tcData, NULL );
	// 	//for MarkOCR
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR INSP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bChkMarkOCR = (BOOL)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR MIN CHAR WIDTH"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkOCRMinCharWidth = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR MIN CHAR HEIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkOCRMinCharHeight = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR MAX CHAR WIDTH"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkOCRMaxCharWidth = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR MAX CHAR HEIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkOCRMaxCharHeight = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR CHAR SPACING"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkOCRCharSpacing = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR CHAR SHIFT X"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkOCRCharShiftX = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR CHAR SHIFT Y"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkOCRCharShiftY = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR LINE NUM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkLineOCRNum = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR PASS NUM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nMarkOCRPassNum = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR DOWN CHAR"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bChkMarkOCRDownChar = (BOOL)_tcstod( tcData, NULL );


	//::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN UNIT PITCH TRACKER LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.InUnitPitchTrack.left = (int)_tcstod( tcData, NULL );
	//::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN UNIT PITCH TRACKER TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.InUnitPitchTrack.top = (int)_tcstod( tcData, NULL );
	//::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN UNIT PITCH TRACKER RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.InUnitPitchTrack.right = (int)_tcstod( tcData, NULL );
	//::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN UNIT PITCH TRACKER BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.InUnitPitchTrack.bottom = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN UNIT EDGE INSP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bChkPreEdge = (BOOL)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN UNIT EDGE RANGE"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreEdgeRange = (int)_tcstod( tcData, NULL );

	//for inlet Empty Pocket
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN EMPTY POCKET TRACKER LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.EmptyPocketTrack.left = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN EMPTY POCKET TRACKER TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.EmptyPocketTrack.top = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN EMPTY POCKET TRACKER RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.EmptyPocketTrack.right = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN EMPTY POCKET TRACKER BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.EmptyPocketTrack.bottom = (LONG)_tcstod( tcData, NULL );
	
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN EMPTY POCKET INSP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bChkPreEmp = (BOOL)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN EMPTY POCKET VALUE"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.EmptyPocketValue = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN EMPTY POCKET COUNT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreEmptyCount = (int)_tcstod( tcData, NULL );
	//------------------------------------------------------------------------------Empty Check------------------------------------------
	::GetPrivateProfileString( _T("###INLET PARA1####"), _T("Inlet Edge Para9"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreEdgePara9  = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN EMPTY POCKET THRES"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreEdgePara10  = (int)_tcstod( tcData, NULL );
	//------------------------------------------------------------------------------------------------------------------------------------

	//for inlet Partial Chk
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN PARTIAL TRAY CHK"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bChkPartialTray = (BOOL)_tcstod( tcData, NULL );

	//for inlet MarkInsp Para
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN MARK INSP DIST LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreMarkLeftDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN MARK INSP DIST TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreMarkTopDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN MARK INSP DIST RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreMarkRightDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN MARK INSP DIST BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreMarkBottomDist = (int)_tcstod( tcData, NULL );

	//for inlet Unit ID Check Para
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN UNIT ID CHECK DIST LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreUnitIDLeftDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN UNIT ID CHECK DIST TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreUnitIDTopDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN UNIT ID CHECK DIST RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreUnitIDRightDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN UNIT ID CHECK DIST BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreUnitIDBottomDist = (int)_tcstod( tcData, NULL );

	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN UNIT ID CHECK"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.bChkPreUnitID = (BOOL)_tcstod( tcData, NULL );

	//for inlet Emp Insp Para
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN EMP DIST LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreEmpLeftDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN EMP DIST TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreEmpTopDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN EMP DIST RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreEmpRightDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN EMP DIST BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.nPreEmpBottomDist = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("ID AREA TRACKER LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );	
	theApp.MarkPkg.IdAreaTrack.left = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("ID AREA TRACKER TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.IdAreaTrack.top = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("ID AREA TRACKER RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.IdAreaTrack.right = (LONG)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("ID AREA TRACKER BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.IdAreaTrack.bottom = (LONG)_tcstod( tcData, NULL );
	

	//::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OCR TRACKER LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.OcrAreaTrack.left = (int)_tcstod( tcData, NULL );
	//::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OCR TRACKER TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.OcrAreaTrack.top = (int)_tcstod( tcData, NULL );
	//::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OCR TRACKER RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.OcrAreaTrack.right = (int)_tcstod( tcData, NULL );
	//::GetPrivateProfileString( _T("###TEACH PARA####"), _T("OCR TRACKER BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.OcrAreaTrack.bottom = (int)_tcstod( tcData, NULL );
	

	//::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN MARK TRACKER LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.InMarkAreaTeachTracker.left = (int)_tcstod( tcData, NULL );
	//::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN MARK TRACKER TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.InMarkAreaTeachTracker.top = (int)_tcstod( tcData, NULL );
	//::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN MARK TRACKER RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.InMarkAreaTeachTracker.right = (int)_tcstod( tcData, NULL );
	//::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN MARK TRACKER BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	//theApp.MarkPkg.InMarkAreaTeachTracker.bottom = (int)_tcstod( tcData, NULL );

// 	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN OCR UNIT TRACKER LEFT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
// 	theApp.MarkPkg.InOcrUnitAreaTeachTracker.left = _tcstod( tcData, NULL );
// 	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN OCR UNIT TRACKER TOP"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
// 	theApp.MarkPkg.InOcrUnitAreaTeachTracker.top = _tcstod( tcData, NULL );
// 	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN OCR UNIT TRACKER RIGHT"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
// 	theApp.MarkPkg.InOcrUnitAreaTeachTracker.right = _tcstod( tcData, NULL );
// 	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("IN OCR UNIT TRACKER BOTTOM"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
// 	theApp.MarkPkg.InOcrUnitAreaTeachTracker.bottom = _tcstod( tcData, NULL );


	
	for(int i = 0; i < MAX_OCR_NUM; i++)
	{
		strTemp2.Format("OCR_DIST_X[%d]", i);
		::GetPrivateProfileString( _T("###TEACH PARA####"), strTemp2, _T(""), tcData, MAX_PATH, lpszFilePathName );
		theApp.MarkPkg.OcrDistX[i] = (int)_tcstod( tcData, NULL );
		
		strTemp2.Format("OCR_DIST_Y[%d]", i);
		::GetPrivateProfileString( _T("###TEACH PARA####"), strTemp2,  _T(""), tcData, MAX_PATH, lpszFilePathName );
		theApp.MarkPkg.OcrDistY[i] = (int)_tcstod( tcData, NULL );
		
		
		strTemp2.Format("OCR_WIDTH[%d]", i);
		::GetPrivateProfileString( _T("###TEACH PARA####"), strTemp2,  _T(""), tcData, MAX_PATH, lpszFilePathName );
		theApp.MarkPkg.OcrWidth[i] = (int)_tcstod( tcData, NULL );
		
		strTemp2.Format("OCR_HEIGHT[%d]", i);
		::GetPrivateProfileString( _T("###TEACH PARA####"), strTemp2,  _T(""), tcData, MAX_PATH, lpszFilePathName );
		theApp.MarkPkg.OcrHeight[i] = (int)_tcstod( tcData, NULL );
		
	}
	
	
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("REAL INSP BOX X1"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.RealInspArea.x1 = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("REAL INSP BOX X2"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.RealInspArea.x2 = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("REAL INSP BOX Y1"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.RealInspArea.y1 = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("REAL INSP BOX Y2"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.RealInspArea.y2 = (int)_tcstod( tcData, NULL );
	
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("REAL INSP DIST X1"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.RealInspDistx1 = (float)(_tcstod( tcData, NULL ));
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("REAL INSP DIST X2"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.RealInspDistx2 = (float)(_tcstod( tcData, NULL ));
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("REAL INSP DIST Y1"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.RealInspDisty1 = (float)(_tcstod( tcData, NULL ));
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("REAL INSP DIST Y2"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.RealInspDisty2 = (float)(_tcstod( tcData, NULL ));
	
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("REMARK TEACH BOX X1"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.RMarkTeachBox.x1 = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("REMARK TEACH BOX X2"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.RMarkTeachBox.x2 = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("REMARK TEACH BOX Y1"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.RMarkTeachBox.y1 = (int)_tcstod( tcData, NULL );
	::GetPrivateProfileString( _T("###TEACH PARA####"), _T("REMARK TEACH BOX Y2"),  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.RMarkTeachBox.y2 = (int)_tcstod( tcData, NULL );
	
	int  pkgCol =  theApp.MarkPkg.PkgCol;
	int  pkgRow =  theApp.MarkPkg.PkgRow;
	// ini file modify 
	for(int i = 0; i < pkgCol * pkgRow; i++)
	{
		
		strTemp2.Format("PKG_NO_X[%d]", i );
		::GetPrivateProfileString( _T("###TEACH PARA####"), strTemp2,  _T(""), tcData, MAX_PATH, lpszFilePathName );
		theApp.MarkPkg.PkgNoX[i][0]  = (short)_tcstod( tcData, NULL );

		strTemp2.Format("PKG_NO_Y[%d]", i );
		::GetPrivateProfileString( _T("###TEACH PARA####"), strTemp2,  _T(""), tcData, MAX_PATH, lpszFilePathName );
		theApp.MarkPkg.PkgNoY[i][0]  = (short)_tcstod( tcData, NULL );

		strTemp2.Format("PKG_NO_DX[%d]", i );
		::GetPrivateProfileString( _T("###TEACH PARA####"), strTemp2,  _T(""), tcData, MAX_PATH, lpszFilePathName );
		theApp.MarkPkg.PkgNoDx[i][0]  = (short)_tcstod( tcData, NULL );
		
		strTemp2.Format("PKG_NO_DY[%d]", i );
		::GetPrivateProfileString( _T("###TEACH PARA####"), strTemp2,  _T(""), tcData, MAX_PATH, lpszFilePathName );
		theApp.MarkPkg.PkgNoDy[i][0]  = (short)_tcstod( tcData, NULL );

	}

	CString strMsg;
	strMsg.Format("[PGM] UserReadProfileString , dx : %d, dy : %d",theApp.MarkPkg.PkgNoDx[0][0],theApp.MarkPkg.PkgNoDy[0][0] );
//	OutputDebugString(strMsg);

	int sx = 0, sy = 0, dx = 0, dy = 0;
	int Px =0, Py =0, cx =0, cy =0;
	int ColNum,RowNum;

	ColNum = theApp.MarkPkg.PkgCol;
	RowNum = theApp.MarkPkg.PkgRow;

	CRect realr = theApp.MarkPkg.InUnitPitchTrack;

	CRect UnitBox;

	Px = theApp.MarkPkg.InPkgPitchX;
	Py = theApp.MarkPkg.InPkgPitchY;

	sx = realr.left;
	sy = realr.top;
	dx = realr.right  - realr.left;
	dy = realr.bottom - realr.top;

	int pnum = 0;
	for(int j = 0; j < ColNum; j++)
	{
		for(int i = 0; i < RowNum; i++)			//일부러 뒤집음 
		{
			UnitBox.left   = sx +Px *i;
			UnitBox.top    = sy +Py *j;
			UnitBox.right  = UnitBox.left +dx;
			UnitBox.bottom = UnitBox.top  +dy;

			cx = UnitBox.left +dx/2;
			cy = UnitBox.top  +dy/2;

			// Outlet Package Area
			theApp.MarkPkg.INUnitAreaBox[pnum].x1 = UnitBox.left;
			theApp.MarkPkg.INUnitAreaBox[pnum].y1 = UnitBox.top;
			theApp.MarkPkg.INUnitAreaBox[pnum].x2 = UnitBox.right;
			theApp.MarkPkg.INUnitAreaBox[pnum].y2 = UnitBox.bottom;
			pnum++;
		}
	}


	
	//dihans_140606 , 티칭된 마킹의 각 문자 위치 읽기 , 수정중
	strTemp2.Format("MARK_TH");
	::GetPrivateProfileString( _T("###TEACH PARA####"), strTemp2,  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.Threshold = (short)_tcstod( tcData, NULL );

	strTemp2.Format("SBOX_NO");
	::GetPrivateProfileString( _T("###TEACH PARA####"), strTemp2,  _T(""), tcData, MAX_PATH, lpszFilePathName );
	int  nNum = theApp.MarkPkg.Sboxno[0] = (short)_tcstod( tcData, NULL );
	
	//Erode 이미지 로드
	CString strImgName;
	strImgName.Format("%s.bmp",lpszFilePathName.Left(lpszFilePathName.GetLength() - 4));
	CFileFind fFind;
	if( TRUE == fFind.FindFile(strImgName) )
	{
		EImageBW8 eImg;
		eImg.Load(strImgName);
		if( eImg.GetWidth() == IMAGE_X_SIZE_FINAL && eImg.GetHeight() == IMAGE_Y_SIZE_FINAL )
		{
			memcpy(theApp.MarkPkg.ErodeImage,eImg.GetImagePtr(0,0),IMAGE_X_SIZE_FINAL * IMAGE_Y_SIZE_FINAL);
		}
	}
	else	//이미지가 없으면 검사에 들어가지 않게함.
	{
		nNum = theApp.MarkPkg.Sboxno[0] = 0;
	}


	if( nNum < 64 )
	{
		for(int i = 0; i < nNum; i++)
		{
			strTemp2.Format("SBOX_NO_X[%d]", i);
			::GetPrivateProfileString( _T("###TEACH PARA####"), strTemp2,  _T(""), tcData, MAX_PATH, lpszFilePathName );
			theApp.MarkPkg.SboxAttr[0][i].x  = (int)_tcstod( tcData, NULL );

			strTemp2.Format("SBOX_NO_Y[%d]", i);
			::GetPrivateProfileString( _T("###TEACH PARA####"), strTemp2,  _T(""), tcData, MAX_PATH, lpszFilePathName );
			theApp.MarkPkg.SboxAttr[0][i].y  = (int)_tcstod( tcData, NULL );

			strTemp2.Format("SBOX_NO_DX[%d]", i);
			::GetPrivateProfileString( _T("###TEACH PARA####"), strTemp2,  _T(""), tcData, MAX_PATH, lpszFilePathName );
			theApp.MarkPkg.SboxAttr[0][i].dx  = (int)_tcstod( tcData, NULL );
			
			strTemp2.Format("SBOX_NO_DY[%d]", i);
			::GetPrivateProfileString( _T("###TEACH PARA####"), strTemp2,  _T(""), tcData, MAX_PATH, lpszFilePathName );
			theApp.MarkPkg.SboxAttr[0][i].dy  = (int)_tcstod( tcData, NULL );
			
			theApp.MarkPkg.bCharInsp[i] = true;
		}
	}
	
	//theApp.MarkPkg.AlignPt[MARK][0].x , theApp.MarkPkg.AlignPt[MARK][0].y
	strTemp2.Format("ALIGN_PT_X");
	::GetPrivateProfileString( _T("###TEACH PARA####"), strTemp2,  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.AlignPt[0][0].x = (float)(_tcstod( tcData, NULL ));

	strTemp2.Format("ALIGN_PT_Y");
	::GetPrivateProfileString( _T("###TEACH PARA####"), strTemp2,  _T(""), tcData, MAX_PATH, lpszFilePathName );
	theApp.MarkPkg.AlignPt[0][0].y = (float)(_tcstod( tcData, NULL ));
	
	//////////////////////////////////////////////////////////////////////////
	// 유닛 에어리어 설정
	//////////////////////////////////////////////////////////////////////////
	sx = 0, sy = 0, dx = 0, dy = 0;
	Px =0, Py =0, cx =0, cy =0;
	realr = theApp.MarkPkg.UnitPitchTrack;    //Unit Area
	
	Px =theApp.MarkPkg.OutPkgPitchX;
	Py =theApp.MarkPkg.OutPkgPitchY;
	sx =realr.left;
	sy =realr.top;
	dx =realr.right - realr.left;
	dy =realr.bottom -realr.top;
	pnum =0;
	for(int i=0; i<theApp.MarkPkg.PkgRow; i++)
	{
		for(int j=0; j<theApp.MarkPkg.PkgCol; j++)
		{
			UnitBox.left   =sx -Px *i;
			UnitBox.top    =sy +Py *j;
			UnitBox.right  =UnitBox.left +dx;
			UnitBox.bottom =UnitBox.top  +dy;
			cx =UnitBox.left +dx/2;
			cy =UnitBox.top  +dy/2;
			theApp.MarkPkg.OutUnitAreaBox[pnum].x1 =UnitBox.left;
			theApp.MarkPkg.OutUnitAreaBox[pnum].y1 =UnitBox.top;
			theApp.MarkPkg.OutUnitAreaBox[pnum].x2 =UnitBox.right;
			theApp.MarkPkg.OutUnitAreaBox[pnum].y2 =UnitBox.bottom;
		//	pImgScrnView_FIN->BorderRect(UnitBox, F_LIGHTGREEN);
			pnum++;
		}
	}

	///////////////////////////////////////////////////////////////////////////////////////////
	// 	MARK UNION
	///////////////////////////////////////////////////////////////////////////////////////////
	CString UnionText, UnionChk;
	for(int i=0; i<9; i++)
	{
		for(int j=0; j<5; j++)
		{
			UnionText.Format("MARK UNION%d_%d",i+1,j+1);
			::GetPrivateProfileString( _T("###MARK UNION####"), _T(UnionText),  _T(""), tcData, MAX_PATH, lpszFilePathName );
			pFrame1->m_strCharUnion[i][j] = tcData;
		}
		UnionChk.Format("MARK UNION CHK%d", i+1);
		::GetPrivateProfileString( _T("###MARK UNION####"), _T(UnionChk),  _T(""), tcData, MAX_PATH, lpszFilePathName );
		pFrame1->m_bUnionCheck[i] = (BOOL)_tcstod( tcData, NULL );
	}

	return 0;
}

BOOL CFileManagePage::UserWriteProfileString_M( CString strFilePath )
{	
	CString strPathName ;
	
	strPathName.Format("%s", strFilePath );
	strPathName.Replace(".ini","");
	strPathName += _T(".ini");

	CFileStatus status;
	if(CFile::GetStatus(strPathName, status))
	{
	}
	else
	{
		HANDLE hFile2;
		hFile2 = CreateFile(strFilePath, GENERIC_READ, (DWORD)0, NULL, OPEN_EXISTING, (DWORD)0, 0);
		if(hFile2 == INVALID_HANDLE_VALUE) {
			//sprintf(buf, "a> Can not open file<%s>", fname);
			CloseHandle(hFile2);
		}
	}
	CString strTemp;
	//IO Card Check
	strTemp.Format("%d", theApp.MarkPkg.bChkUseHitIO );
	::WritePrivateProfileString( _T("Machine Data"), _T("USE HIT IO"), strTemp, strPathName );

	//Light Port
	strTemp.Format("%d", theApp.MarkPkg.nPreLTPort );
	::WritePrivateProfileString( _T("Machine Data"), _T("PRE LIGHT PORT"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nFinLTPort );
	::WritePrivateProfileString( _T("Machine Data"), _T("FINAL LIGHT PORT"), strTemp, strPathName );
	
	//Mark
	strTemp.Format("%d", pFrame1->Pre_Light_M );
	::WritePrivateProfileString( _T("Machine Data"), _T("Pre Light Diff"), strTemp, strPathName );
	strTemp.Format("%d", pFrame1->Fin_Light_M );
	::WritePrivateProfileString( _T("Machine Data"), _T("Fin Light Diff"), strTemp, strPathName );
	strTemp.Format("%d", pFrame1->Pre_Gain_M );
	::WritePrivateProfileString( _T("Machine Data"), _T("Pre Gain Diff"), strTemp, strPathName );
	strTemp.Format("%d", pFrame1->Fin_Gain_M );
	::WritePrivateProfileString( _T("Machine Data"), _T("Fin Gain Diff"), strTemp, strPathName );
	strTemp.Format("%d", pFrame1->Pre_Offset_M );
	::WritePrivateProfileString( _T("Machine Data"), _T("Pre Offset Diff"), strTemp, strPathName );
	strTemp.Format("%d", pFrame1->Fin_Offset_M );
	::WritePrivateProfileString( _T("Machine Data"), _T("Fin Offset Diff"), strTemp, strPathName );
	//Edge
	strTemp.Format("%d", pFrame1->Edge_Pre_Light_M );
	::WritePrivateProfileString( _T("Machine Data"), _T("Edge Pre Light Diff"), strTemp, strPathName );
	strTemp.Format("%d", pFrame1->Edge_Fin_Light_M );
	::WritePrivateProfileString( _T("Machine Data"), _T("Edge Fin Light Diff"), strTemp, strPathName );
	strTemp.Format("%d", pFrame1->Edge_Pre_Gain_M );
	::WritePrivateProfileString( _T("Machine Data"), _T("Edge Pre Gain Diff"), strTemp, strPathName );
	strTemp.Format("%d", pFrame1->Edge_Fin_Gain_M );
	::WritePrivateProfileString( _T("Machine Data"), _T("Edge Fin Gain Diff"), strTemp, strPathName );
	strTemp.Format("%d", pFrame1->Edge_Pre_Offset_M );
	::WritePrivateProfileString( _T("Machine Data"), _T("Edge Pre Offset Diff"), strTemp, strPathName );
	strTemp.Format("%d", pFrame1->Edge_Fin_Offset_M );
	::WritePrivateProfileString( _T("Machine Data"), _T("Edge Fin Offset Diff"), strTemp, strPathName );
	return TRUE;
}


BOOL CFileManagePage::UserWriteProfileString( CString strFilePath )
{	
	CString strPathName ;
	
//	TCHAR	tcData[MAX_PATH];

	strPathName.Format("%s", strFilePath );
	///////////////////////////////////////////////////////////////////////////////////////////
	// 	INLET PARA1
	///////////////////////////////////////////////////////////////////////////////////////////

	CString strTemp, strTemp2;
	strTemp.Format("%d", theApp.MarkPkg.nOcrCharRatio );
	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("OCR Matching Accept Ratio"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nOcrCharRatio2 );
	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("OCR Confidence Accept Ratio"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMinOCRCharWidth );
	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("Minimum OCR Character Width"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMinOCRCharHeight );
	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("Minimum OCR Character Height"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMaxOCRCharWidth );
	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("Maximum OCR Character Width"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMaxOCRCharHeight );
	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("Maximum OCR Character Height"), strTemp, strPathName );


	strTemp.Format("%d", theApp.MarkPkg.Pin1AcceptRaio );
	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("Pin1  Accept Ratio"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OcrThres );
	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("OCR Threshold"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.OcrSpace );
	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("Character Spacing"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OcrShiftX );
	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("Character Shift X"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OcrShiftY );
	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("Character Shift Y"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.OcrLineNum );
	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("Inspection Line Number"), strTemp, strPathName );	
	strTemp.Format("%d", theApp.MarkPkg.ChkPin1Insp );
	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("Pin1 Inspection"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nInMarkOffset );
	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("Offset(ID - B/G)"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nInMarkRatio );
	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("Accept NUMBER(E.A.)"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.bChkInMark );
	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("Inlet Mark Inspect"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nInUnitOffset );
	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("UnitOffset(ID - B/G)"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nInUnitRatio );
	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("UnitAccept NUMBER(E.A.)"), strTemp, strPathName );
// 	strTemp.Format("%d", theApp.MarkPkg.bChkInUnit );
// 	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("Inlet Unit Inspect"), strTemp, strPathName );

// 	strTemp.Format("%d", theApp.MarkPkg.nInUnitSecondX );
// 	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("Inlet Unit Inspect Second X"), strTemp, strPathName );
// 	strTemp.Format("%d", theApp.MarkPkg.nInUnitSecondY );
// 	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("Inlet Unit Inspect Second Y"), strTemp, strPathName );

	// 	strTemp.Format("%d", theApp.MarkPkg.bChkOcrManualNum );
	// 	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("Inlet Ocr Manual Num"), strTemp, strPathName );

// 	strTemp.Format("%d", theApp.stOCRMENUALNUM.bOcrMenualNum );
// 	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("Inlet Ocr Manual Num"), strTemp, strPathName );
// 
// 	strTemp.Format("%d", theApp.stOCRMENUALNUM.bOcr_4_8 );
// 	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("Inlet Ocr Tc Data"), strTemp, strPathName );

///////////////////////////////////////////////////////////////////////////////////////////
// 	INLET PARA2
///////////////////////////////////////////////////////////////////////////////////////////


	CString strManualOcrChar = theApp.MarkPkg.ManualOcrChar;
	
	::WritePrivateProfileString( _T("###INLET PARA2####"), _T("Characeter"), strManualOcrChar, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.OcrManual );
	::WritePrivateProfileString( _T("###INLET PARA2####"), _T("OCR MANUAL"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.InspOcrNum );
	::WritePrivateProfileString( _T("###INLET PARA2####"), _T("Num of Insp Character"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.InspOcrGV );
	::WritePrivateProfileString( _T("###INLET PARA2####"), _T("OCR Inspection Gray Value"), strTemp, strPathName );

	for( int i = 0; i < MAX_OCR_NUM; i++ )
	{		
		strTemp.Format("%d", theApp.MarkPkg.UseOCRSelectInsp[i] );
		strTemp2.Format("NON INSPECT ODHER BY OCR SELECT[%d]", i );
		::WritePrivateProfileString( _T("###INLET PARA2####"), strTemp2, strTemp, strPathName );
	}


	strTemp.Format("%d", theApp.MarkPkg.RotateImage );
	::WritePrivateProfileString( _T("###INLET PARA2####"), _T("OCR Rotate Degree"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.bForeignMaterialPass );
	::WritePrivateProfileString( _T("###INLET PARA2####"), _T("OCR Foreign Material Pass"), strTemp, strPathName );

	

	///////////////////////////////////////////////////////////////////////////////////////////
	//  	MARK PARA2
	///////////////////////////////////////////////////////////////////////////////////////////
	
	strTemp.Format("%d", theApp.MarkPkg.nMinCharWidth );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Minimum Character Width"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMinCharHeight );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Minimum Character Height"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMaxCharWidth );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Maximum Character Width"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMaxCharHeight );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Maximum Character Height"), strTemp, strPathName );


	strTemp.Format("%d", theApp.MarkPkg.bIsChBroken );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Charcter Broken"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.ChBroSizeTol );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Charcter Broken Size Tol"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.BrokenOffsetGV );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Charcter Broken Offset GV"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.bIsChBroken_XY_OP );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Charcter Broken XY OP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nBroken_Width );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Charcter Broken Offset Width"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nBroken_Height );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Charcter Broken Offset Height"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nAutoTeach_Offset_Width );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Auto Teach Offset Width"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nAutoTeach_Offset_Height );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Auto Teach Offset Height"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.bIsChCounte );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Charcter Counte"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nCharacter_Counte_Min );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Character Counte Min"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nCharacter_Counte_Max );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Character Counte Max"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.bIsChContrast );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Character Contrast"), strTemp, strPathName );
	// 	strTemp.Format("%d", theApp.MarkPkg.nMinCharWidth );
	// 	::WritePrivateProfileString( _T("###MARK PARA####"), _T("MARK CONTRAST SIZE TOL"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.ChContGvTol );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Character Contrast Offset GV"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.bIsMarkPosition );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark Position"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.MarkPosTol_X );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark Position Size Tol_X"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.MarkPosTol_Y );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark Position Size Tol_Y"), strTemp, strPathName );
// 	strTemp.Format("%d", theApp.MarkPkg.MarkPosTol );
// 	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark Position Size Tol"), strTemp, strPathName );
// 	strTemp.Format("%d", theApp.MarkPkg.nMinCharWidth );
// 	::WritePrivateProfileString( _T("###MARK PARA####"), _T("MARK POSITION OFFSET TOL"), strTemp, strPathName );



	strTemp.Format("%d", theApp.MarkPkg.bIsScratch );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Scratch"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.ScrSizeTol );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Scratch Size Tol"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.ScrOffsetTol );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Scratch Offset GV"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.bIsOverPrint );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Charcter Over Print"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OverPrintTol );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Charcter Over Print Size Tol"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OverprintOffsetGV );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Charcter Over Print Offset GV"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.bIsMarkAngle );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark Angle"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.bIsRunMarkAngle );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark Run Angle"), strTemp, strPathName );
	strTemp.Format("%.1f", theApp.MarkPkg.MarkAngleTol );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark Angle Degree Tol"), strTemp, strPathName );
	strTemp.Format("%.1f", theApp.MarkPkg.RunMarkAngleTol );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark Run Angle Degree Tol"), strTemp, strPathName );
	strTemp.Format("%.1f", theApp.MarkPkg.dFinTeachModelAngle );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark Model Angle Degree Tol"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.bIsMarkPosition2 );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark Position2"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nMarkPosLeft );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark Position2 LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkPosTop );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark Position2 TOP"), strTemp, strPathName );
 	strTemp.Format("%d", theApp.MarkPkg.nMarkPosRight );
 	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark Position2 RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkPosBtm );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark Position2 BOTTOM"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nMarkPosLeftEx );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark Position2 LEFTEX"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkPosTopEx );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark Position2 TOPEX"), strTemp, strPathName );
 	strTemp.Format("%d", theApp.MarkPkg.nMarkPosRightEx );
 	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark Position2 RIGHTEX"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkPosBtmEx );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark Position2 BOTTOMEX"), strTemp, strPathName );


	strTemp.Format("%d", theApp.MarkPkg.MarkPosDefThres );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark Position2 THRESHOLD"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.MarkPosDefWidth );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Size-X"), strTemp, strPathName );
 	strTemp.Format("%d", theApp.MarkPkg.MarkPosDefHeight );
 	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Size-Y"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nAngleSizeWidth );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Blob Width"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nAngleSizeHeight );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Blob Height"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nBlobCount );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Blob Number"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nMarkAngleBlobPlusGV );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Angel Blob Plus GV"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nMarkAngleBlobMinusGV );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Angle Blob Minus GV"), strTemp, strPathName );
	
	strTemp.Format("%d", theApp.MarkPkg.bChkMask );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Use Mask"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.ex_Chk_Char_Move );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Use Character Move Skill"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.ex_nChar_Move );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Char Extension Search Area"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.ex_nChar_Move_Rej );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Extension Reject Ratio(%)"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.ex_nCHMOVE_DISTANCE );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Extension Reject Distance(pixel)"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.bChkDotMark );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Chk Dot Mark"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.bChkMarkCenterInsp );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Chk Mark Center Insp"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nDiff_EndLine );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark End Line Diff"), strTemp, strPathName );	//190719 EndLine검사 Para추가 JW
	strTemp.Format("%d", theApp.MarkPkg.bChkEndLineDiff );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark Use End Line Diff"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nTeachLineNum );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Mark Teach Line Num"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkRotate );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("Marking Direction"), strTemp, strPathName );  //bVerticalmark -> nMarkRotate(0,90,180,270) :: 251027 kms 

	//Edge Insp Para
	strTemp.Format("%d", theApp.MarkPkg.bChkFinEdge );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("OUT UNIT EDGE INSP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutEdgeValue );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("OUT UNIT EDGE VALUE"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nFinEdgeRange );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("OUT UNIT EDGE RANGE"), strTemp, strPathName );
	strTemp.Format("%.2f", theApp.MarkPkg.dFinEdgeAngle );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("OUT UNIT EDGE ANGLE"), strTemp, strPathName );

	//Empty Insp Para
	strTemp.Format("%d", theApp.MarkPkg.bChkFinEmp );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("OUT EMPTY POCKET INSP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutEmptyPocketValue);
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("OUT EMPTY POCKET VALUE"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nFinEmptyCount);
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("OUT EMPTY POCKET COUNT"), strTemp, strPathName );
	//Chip Out & Crack Para
	strTemp.Format("%d", theApp.MarkPkg.bChkFinChipOut );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("OUT UNIT CHIP OUT INSP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.bChkFinCrack );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("OUT UNIT CRACK INSP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.bChkChipPass );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("OUT UNIT CHIP PASS"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.OutChipThres );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("OUT UNIT CHIP OUT THRES"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutChipRatio );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("OUT UNIT CHIP OUT RATIO"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutChipWidth );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("OUT UNIT CHIP OUT WIDTH"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutChipHeight );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("OUT UNIT CHIP OUT HEIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutChipMargin );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("OUT UNIT CHIP OUT MARGIN"), strTemp, strPathName );

// 	strTemp.Format("%d", theApp.MarkPkg.OutChipPass );
// 	::WritePrivateProfileString( _T("###MARK PARA####"), _T("OUT UNIT CHIP PASS"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.OutCrackThres );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("OUT UNIT CRACK THRES"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutCrackMinWidth );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("OUT UNIT CRACK MIN WIDTH"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutCrackMinHeight );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("OUT UNIT CRACK MIN HEIGHT"), strTemp, strPathName );

	//OCR Insp Para
	strTemp.Format("%d", theApp.MarkPkg.bChkMarkOCR );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("MARK OCR INSP"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nMarkOCRMinCharWidth );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("MARK OCR MIN CHAR WIDTH"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkOCRMinCharHeight );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("MARK OCR MIN CHAR HEIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkOCRMaxCharWidth );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("MARK OCR MAX CHAR WIDTH"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkOCRMaxCharHeight );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("MARK OCR MAX CHAR HEIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkOCRCharSpacing );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("MARK OCR CHAR SPACING"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkOCRCharShiftX );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("MARK OCR CHAR SHIFT X"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkOCRCharShiftY );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("MARK OCR CHAR SHIFT Y"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkLineOCRNum );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("MARK OCR LINE NUM"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkOCRPassNum );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("MARK OCR PASS NUM"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.bChkMarkOCRDownChar );
	::WritePrivateProfileString( _T("###MARK PARA####"), _T("MARK OCR DOWN CHAR"), strTemp, strPathName );

// 	strTemp.Format("%d", theApp.MarkPkg.bChkFinAutoTeach );
// 	::WritePrivateProfileString( _T("###MARK PARA####"), _T("MARK AUTO TEACH"), strTemp, strPathName );

	///////////////////////////////////////////////////////////////////////////////////////////
	//   COMMON PARAM
	///////////////////////////////////////////////////////////////////////////////////////////
	strTemp.Format("%d", theApp.MarkPkg.InPkgRangeX );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("Pre Vision Search Align Range X"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.InPkgRangeY );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("Pre Vision Search Align Range Y"), strTemp, strPathName );
	//strTemp.Format("%d", theApp.MarkPkg.InPkgPitchX );
	//::WritePrivateProfileString( _T("###COMMON PARA####"), _T("Pre Vision Pkg  Hor. Pitch"), strTemp, strPathName );
	//strTemp.Format("%d", theApp.MarkPkg.InPkgPitchY );
	//::WritePrivateProfileString( _T("###COMMON PARA####"), _T("Pre Vision Pkg  Ver. Pitch"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.OutPkgRangeX );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("Final Vision Search Align Range X"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutPkgRangeY );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("Final Vision Search Align Range Y"), strTemp, strPathName );
	//strTemp.Format("%d", theApp.MarkPkg.OutPkgPitchX );
	//::WritePrivateProfileString( _T("###COMMON PARA####"), _T("Final Vision Pkg  Hor. Pitch"), strTemp, strPathName );
	//strTemp.Format("%d", theApp.MarkPkg.OutPkgPitchY );
	//::WritePrivateProfileString( _T("###COMMON PARA####"), _T("Final Vision Pkg  Ver. Pitch"), strTemp, strPathName );


	strTemp.Format("%d", theApp.MarkPkg.ShutTray );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("Shut Num. Tray"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.TrayColNum );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("Hor. Tray  Pocket Number"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.TrayRowNum );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("Ver. Tray  Pocket Number"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.PkgCol );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("Inspect Hor. Pkg Num a Shut"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.PkgRow );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("Inspect Ver. Pkg Num a Shut"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.ElimateDay );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("ELIMATE DAY"), strTemp, strPathName );

// 	CString strSubTitle;
// 	for(int i = 0 ; i < 3 ; i++)
// 	{
// 		strSubTitle.Format(_T("FINAL_GAIN_VALUE_%02d"), i);
// 		strTemp.Format("%.1f", theApp.MarkPkg.SldFinalGainVal[i] );
// 		::WritePrivateProfileString( _T("###COMMON PARA####"), strSubTitle, strTemp, strPathName );
// 		strSubTitle.Format(_T("FINAL_OFFSET_VALUE_%02d"), i);
// 		strTemp.Format("%d", theApp.MarkPkg.SldFinalOffsetVal[i] );
// 		::WritePrivateProfileString( _T("###COMMON PARA####"), strSubTitle, strTemp, strPathName );
// 
// 		if( i < 2 )
// 		{
// 			strSubTitle.Format(_T("PRE_GAIN_VALUE_%02d"), i);
// 			strTemp.Format("%.1f", theApp.MarkPkg.SldPreGainVal[i] );
// 			::WritePrivateProfileString( _T("###COMMON PARA####"), strSubTitle, strTemp, strPathName );
// 			strSubTitle.Format(_T("PRE_OFFSET_VALUE_%02d"), i);
// 			strTemp.Format("%d", theApp.MarkPkg.SldPreOffsetVal[i] );
// 			::WritePrivateProfileString( _T("###COMMON PARA####"), strSubTitle, strTemp, strPathName );
// 		}
// 	}
	strTemp.Format("%.1f", theApp.MarkPkg.SldPreGainVal );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("PRE GAIN VALUE"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.SldPreOffsetVal );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("PRE OFFSET VALUE"), strTemp, strPathName );
	strTemp.Format("%.1f", theApp.MarkPkg.SldFinalGainVal );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("FINAL GAIN VALUE"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.SldFinalOffsetVal );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("FINAL OFFSET VALUE"), strTemp, strPathName );
	//Edge Gain, Offset
	strTemp.Format("%.1f", theApp.MarkPkg.SldPreGainVal_Edge );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("PRE EDGE GAIN VALUE"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.SldPreOffsetVal_Edge );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("PRE EDGE OFFSET VALUE"), strTemp, strPathName );
	strTemp.Format("%.1f", theApp.MarkPkg.SldFinalGainVal_Edge );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("FINAL EDGE GAIN VALUE"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.SldFinalOffsetVal_Edge );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("FINAL EDGE OFFSET VALUE"), strTemp, strPathName );
	//Edge Gain, Offset
	strTemp.Format("%.1f", theApp.MarkPkg.fSldFinalGainVal_Crack );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("FINAL CRACK GAIN VALUE"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nSldFinalOffsetVal_Crack );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("FINAL CRACK OFFSET VALUE"), strTemp, strPathName );

	//Light Value
	strTemp.Format("%d", theApp.MarkPkg.nPreEdgeLTVal );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("PRE EDGE LIGHT VALUE"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nPreLTVal );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("PRE LIGHT VALUE"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nFinEdgeLTVal );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("FINAL EDGE LIGHT VALUE"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nFinLTVal );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("FINAL LIGHT VALUE"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nFinCrackLTVal );
	::WritePrivateProfileString( _T("###COMMON PARA####"), _T("FINAL CRACK LIGHT VALUE"), strTemp, strPathName );

	///////////////////////////////////////////////////////////////////////////////////////////
	//   TEACH PARAM
	///////////////////////////////////////////////////////////////////////////////////////////
	strTemp.Format("%d", theApp.MarkPkg.PreAlignTrack.left );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("PRE ALIGN TRACKER LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.PreAlignTrack.top );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("PRE ALIGN TRACKER TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.PreAlignTrack.right );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("PRE ALIGN TRACKER RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.PreAlignTrack.bottom );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("PRE ALIGN TRACKER BOTTOM"), strTemp, strPathName );
		
	strTemp.Format("%d", theApp.MarkPkg.RefUnitDistX );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("REFER UNIT DISTX"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.RefUnitDistY );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("REFER UNIT DISTY"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.RefUnitDistY2 );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("REFER UNIT DISTY2"), strTemp, strPathName );
	
	strTemp.Format("%d", theApp.MarkPkg.SurfaceTrack.left );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("SURFACE TRACKER LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.SurfaceTrack.top );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("SURFACE TRACKER TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.SurfaceTrack.right );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("SURFACE TRACKER RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.SurfaceTrack.bottom );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("SURFACE TRACKER BOTTOM"), strTemp, strPathName );
		
// 	strTemp.Format("%d", theApp.MarkPkg.MarkTrack.left );
// 	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MARK TRACKER LEFT"), strTemp, strPathName );
// 	strTemp.Format("%d", theApp.MarkPkg.MarkTrack.top );
// 	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MARK TRACKER TOP"), strTemp, strPathName );
// 	strTemp.Format("%d", theApp.MarkPkg.MarkTrack.right );
// 	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MARK TRACKER RIGHT"), strTemp, strPathName );
// 	strTemp.Format("%d", theApp.MarkPkg.MarkTrack.bottom );
// 	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MARK TRACKER BOTTOM"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.RefMarkDistX );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("REF MARK DISTX"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.RefMarkDistX );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("REF MARK DISTY"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.MaskTrack.left );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MASK TRACKER LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.MaskTrack.top );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MASK TRACKER TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.MaskTrack.right );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MASK TRACKER RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.MaskTrack.bottom );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MASK TRACKER BOTTOM"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.RefMaskDistX );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("REF MASK DISTX"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.RefMaskDistY );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("REF MASK DISTY"), strTemp, strPathName );

	//for outlet Mark Teach Dist
	strTemp.Format("%d", theApp.MarkPkg.nMarkTeachLeftDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT MARK TEACH DIST LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkTeachTopDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT MARK TEACH DIST TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkTeachRightDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT MARK TEACH DIST RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkTeachBottomDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT MARK TEACH DIST BOTTOM"), strTemp, strPathName );

	//for outlet RunMark Dist
	strTemp.Format("%d", theApp.MarkPkg.nRunMarkLeftDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT RUN MARK DIST LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nRunMarkTopDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT RUN MARK DIST TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nRunMarkRightDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT RUN MARK DIST RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nRunMarkBottomDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT RUN MARK DIST BOTTOM"), strTemp, strPathName );

	//for outlet Mask Dist
	strTemp.Format("%d", theApp.MarkPkg.MaskTrack.left );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MASK TRACKER LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.MaskTrack.top );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MASK TRACKER TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.MaskTrack.right );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MASK TRACKER RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.MaskTrack.bottom );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MASK TRACKER BOTTOM"), strTemp, strPathName );
	

	//for mask area  221031 LHG ADD SAVE MASK AREA
	strTemp.Format("%d", theApp.MarkPkg.nFinMaskLeftDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT MASK DIST LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nFinMaskTopDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT MASK DIST TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nFinMaskRightDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT MASK DIST RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nFinMaskBottomDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT MASK DIST BOTTOM"), strTemp, strPathName );


	//for outlet Emp Dist
	strTemp.Format("%d", theApp.MarkPkg.nFinEmpLeftDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMP DIST LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nFinEmpTopDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMP DIST TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nFinEmpRightDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMP DIST RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nFinEmpBottomDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMP DIST BOTTOM"), strTemp, strPathName );

	//for outlet Edge Page Para
	strTemp.Format("%d", theApp.MarkPkg.bChkFinEdge );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT EDGE INSP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutEdgeValue );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT EDGE VALUE"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nFinEdgeRange );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT EDGE RANGE"), strTemp, strPathName );
	strTemp.Format("%.2f", theApp.MarkPkg.dFinEdgeAngle );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT EDGE ANGLE"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.IdAreaTrack.left );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("ID AREA TRACKER LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.IdAreaTrack.top );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("ID AREA TRACKER TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.IdAreaTrack.right );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("ID AREA TRACKER RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.IdAreaTrack.bottom );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("ID AREA TRACKER BOTTOM"), strTemp, strPathName );

	//for Outlet Chip-Out & Crack
	strTemp.Format("%d", theApp.MarkPkg.bChkFinChipOut );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CHIP OUT INSP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.bChkFinCrack );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CRACK INSP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.bChkChipPass );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CHIP PASS INSP"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.OutChipThres );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CHIP OUT THRES"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutChipRatio );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CHIP OUT RATIO"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutChipWidth );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CHIP OUT WIDTH"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutChipHeight );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CHIP OUT HEIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutChipMargin );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CHIP OUT MARGIN"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.OutChipPass );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CHIP PASS"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.OutCrackThres );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CRACK THRES"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutCrackMinWidth );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CRACK MIN WIDTH"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutCrackMinHeight );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT CRACK MIN HEIGHT"), strTemp, strPathName );

	//for outlet Align
// 	strTemp.Format("%d", theApp.MarkPkg.OutUnitAlignTrack.left );
// 	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT ALIGN TRACKER LEFT"), strTemp, strPathName );
// 	strTemp.Format("%d", theApp.MarkPkg.OutUnitAlignTrack.top );
// 	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT ALIGN TRACKER TOP"), strTemp, strPathName );
// 	strTemp.Format("%d", theApp.MarkPkg.OutUnitAlignTrack.right );
// 	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT ALIGN TRACKER RIGHT"), strTemp, strPathName );
// 	strTemp.Format("%d", theApp.MarkPkg.OutUnitAlignTrack.bottom );
// 	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT ALIGN TRACKER BOTTOM"), strTemp, strPathName );
// 
// 	strTemp.Format("%d", theApp.MarkPkg.OutUnitAlignResult.x );
// 	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT ALIGN RESULT X"), strTemp, strPathName );
// 	strTemp.Format("%d", theApp.MarkPkg.OutUnitAlignResult.y );
// 	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT ALIGN RESULT Y"), strTemp, strPathName );
// 	strTemp.Format("%d", theApp.MarkPkg.bChkFinTrayAlign );
// 	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT UNIT ALIGN INSP"), strTemp, strPathName );

	//for outlet Empty Pocket
	strTemp.Format("%d", theApp.MarkPkg.OutEmptyPocketTrack.left );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMPTY POCKET TRACKER LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutEmptyPocketTrack.top );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMPTY POCKET TRACKER TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutEmptyPocketTrack.right );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMPTY POCKET TRACKER RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutEmptyPocketTrack.bottom );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMPTY POCKET TRACKER BOTTOM"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.bChkFinEmp );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMPTY POCKET INSP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.OutEmptyPocketValue);
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMPTY POCKET VALUE"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nFinEmptyCount);
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("OUT EMPTY POCKET COUNT"), strTemp, strPathName );


	strTemp.Format("%d", theApp.MarkPkg.InMarkAreaTeachTracker.left );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN MARK TRACKER LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.InMarkAreaTeachTracker.top );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN MARK TRACKER TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.InMarkAreaTeachTracker.right );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN MARK TRACKER RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.InMarkAreaTeachTracker.bottom );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN MARK TRACKER BOTTOM"), strTemp, strPathName );

	//for MarkOCR
	strTemp.Format("%d", theApp.MarkPkg.bChkMarkOCR );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR INSP"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nMarkOCRMinCharWidth );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR MIN CHAR WIDTH"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkOCRMinCharHeight );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR MIN CHAR HEIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkOCRMaxCharWidth );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR MAX CHAR WIDTH"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkOCRMaxCharHeight );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR MAX CHAR HEIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkOCRCharSpacing );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR CHAR SPACING"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkOCRCharShiftX );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR CHAR SHIFT X"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkOCRCharShiftY );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR CHAR SHIFT Y"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkLineOCRNum );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR LINE NUM"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nMarkOCRPassNum );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR PASS NUM"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.bChkMarkOCRDownChar );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("MARK OCR DOWN CHAR"), strTemp, strPathName );

	//Pre Edge Para Page
	strTemp.Format("%d", theApp.MarkPkg.bChkPreEdge );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN UNIT EDGE INSP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nPreEdgeRange );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN UNIT EDGE RANGE"), strTemp, strPathName );

	//for inlet Empty Pocket
	strTemp.Format("%d", theApp.MarkPkg.EmptyPocketTrack.left );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN EMPTY POCKET TRACKER LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.EmptyPocketTrack.top );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN EMPTY POCKET TRACKER TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.EmptyPocketTrack.right );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN EMPTY POCKET TRACKER RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.EmptyPocketTrack.bottom );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN EMPTY POCKET TRACKER BOTTOM"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.bChkPreEmp );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN EMPTY POCKET INSP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.EmptyPocketValue );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN EMPTY POCKET VALUE"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nPreEmptyCount );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN EMPTY POCKET COUNT"), strTemp, strPathName );

	//for inlet Partial Chk
	strTemp.Format("%d", theApp.MarkPkg.bChkPartialTray );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN PARTIAL TRAY CHK"), strTemp, strPathName );
	//--------------------------------------------------Empty Check-----------------------------------------------
	strTemp.Format("%d", theApp.MarkPkg.nPreEdgePara9 );
	::WritePrivateProfileString( _T("###INLET PARA1####"), _T("Inlet Edge Para9"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.nPreEdgePara10 );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN EMPTY POCKET THRES"), strTemp, strPathName );
	//-------------------------------------------------------------------------------------------------------------

	//for inlet MarkInsp Para
	strTemp.Format("%d", theApp.MarkPkg.nPreMarkLeftDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN MARK INSP DIST LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nPreMarkTopDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN MARK INSP DIST TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nPreMarkRightDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN MARK INSP DIST RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nPreMarkBottomDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN MARK INSP DIST BOTTOM"), strTemp, strPathName );
	////

	//for inlet Unit ID Check Para
	strTemp.Format("%d", theApp.MarkPkg.nPreUnitIDLeftDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN UNIT ID CHECK DIST LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nPreUnitIDTopDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN UNIT ID CHECK DIST TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nPreUnitIDRightDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN UNIT ID CHECK DIST RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nPreUnitIDBottomDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN UNIT ID CHECK DIST BOTTOM"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.bChkPreUnitID );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN UNIT ID CHECK"), strTemp, strPathName );
	////

	//for inlet Emp Insp Para
	strTemp.Format("%d", theApp.MarkPkg.nPreEmpLeftDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN EMP DIST LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nPreEmpTopDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN EMP DIST TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nPreEmpRightDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN EMP DIST RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.nPreEmpBottomDist );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN EMP DIST BOTTOM"), strTemp, strPathName );
	////

	strTemp.Format("%d", theApp.MarkPkg.IdAreaTrack.left );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("ID AREA TRACKER LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.IdAreaTrack.top );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("ID AREA TRACKER TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.IdAreaTrack.right );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("ID AREA TRACKER RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.IdAreaTrack.bottom );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("ID AREA TRACKER BOTTOM"), strTemp, strPathName );

	strTemp.Format("%d", theApp.MarkPkg.InMarkAreaTeachTracker.left );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN MARK TRACKER LEFT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.InMarkAreaTeachTracker.top );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN MARK TRACKER TOP"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.InMarkAreaTeachTracker.right );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN MARK TRACKER RIGHT"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.InMarkAreaTeachTracker.bottom );
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN MARK TRACKER BOTTOM"), strTemp, strPathName );


// 	strTemp.Format("%d", theApp.MarkPkg.InOcrUnitAreaTeachTracker.left );
// 	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN OCR UNIT TRACKER LEFT"), strTemp, strPathName );
// 	strTemp.Format("%d", theApp.MarkPkg.InOcrUnitAreaTeachTracker.top );
// 	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN OCR UNIT TRACKER TOP"), strTemp, strPathName );
// 	strTemp.Format("%d", theApp.MarkPkg.InOcrUnitAreaTeachTracker.right );
// 	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN OCR UNIT TRACKER RIGHT"), strTemp, strPathName );
// 	strTemp.Format("%d", theApp.MarkPkg.InOcrUnitAreaTeachTracker.bottom );
// 	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("IN OCR UNIT TRACKER BOTTOM"), strTemp, strPathName );

	for(int i = 0; i < MAX_OCR_NUM; i++)
	{
		strTemp.Format("%d", theApp.MarkPkg.OcrDistX[i] );
		strTemp2.Format("OCR_DIST_X[%d]", i);
		::WritePrivateProfileString( _T("###TEACH PARA####"), strTemp2, strTemp, strPathName );
		
		strTemp.Format("%d", theApp.MarkPkg.OcrDistY[i] );
		strTemp2.Format("OCR_DIST_Y[%d]", i);
		::WritePrivateProfileString( _T("###TEACH PARA####"), strTemp2, strTemp, strPathName );
		
		
		strTemp.Format("%d", theApp.MarkPkg.OcrWidth[i] );
		strTemp2.Format("OCR_WIDTH[%d]", i);
		::WritePrivateProfileString( _T("###TEACH PARA####"), strTemp2, strTemp, strPathName );
		
		strTemp.Format("%d", theApp.MarkPkg.OcrHeight[i] );
		strTemp2.Format("OCR_HEIGHT[%d]", i);
		::WritePrivateProfileString( _T("###TEACH PARA####"), strTemp2, strTemp, strPathName );
		
	}


	strTemp.Format("%d", theApp.MarkPkg.RealInspArea.x1);
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("REAL INSP BOX X1"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.RealInspArea.x2);
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("REAL INSP BOX X2"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.RealInspArea.y1);
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("REAL INSP BOX Y1"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.RealInspArea.y2);
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("REAL INSP BOX Y2"), strTemp, strPathName );
	
	strTemp.Format("%f", theApp.MarkPkg.RealInspDistx1);
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("REAL INSP DIST X1"), strTemp, strPathName );
	strTemp.Format("%f", theApp.MarkPkg.RealInspDistx2);
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("REAL INSP DIST X2"), strTemp, strPathName );
	strTemp.Format("%f", theApp.MarkPkg.RealInspDisty1);
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("REAL INSP DIST Y1"), strTemp, strPathName );
	strTemp.Format("%f", theApp.MarkPkg.RealInspDisty2);
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("REAL INSP DIST Y2"), strTemp, strPathName );



	strTemp.Format("%d", theApp.MarkPkg.RMarkTeachBox.x1);
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("REMARK TEACH BOX X1"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.RMarkTeachBox.x2);
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("REMARK TEACH BOX X2"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.RMarkTeachBox.y1);
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("REMARK TEACH BOX Y1"), strTemp, strPathName );
	strTemp.Format("%d", theApp.MarkPkg.RMarkTeachBox.y2);
	::WritePrivateProfileString( _T("###TEACH PARA####"), _T("REMARK TEACH BOX Y2"), strTemp, strPathName );

	int  pkgCol =  theApp.MarkPkg.PkgCol;
	int  pkgRow =  theApp.MarkPkg.PkgRow;
	// ini file modify 
	for(int i = 0; i < pkgCol * pkgRow; i++)
	{
		strTemp.Format("%d", theApp.MarkPkg.PkgNoX[i][0] );
		strTemp2.Format("PKG_NO_X[%d]", i);
		::WritePrivateProfileString( _T("###TEACH PARA####"), strTemp2, strTemp, strPathName );
		
		strTemp.Format("%d", theApp.MarkPkg.PkgNoY[i][0] );
		strTemp2.Format("PKG_NO_Y[%d]", i);
		::WritePrivateProfileString( _T("###TEACH PARA####"), strTemp2, strTemp, strPathName );


		strTemp.Format("%d", theApp.MarkPkg.PkgNoDx[i][0] );
		strTemp2.Format("PKG_NO_DX[%d]", i);
		::WritePrivateProfileString( _T("###TEACH PARA####"), strTemp2, strTemp, strPathName );

		strTemp.Format("%d", theApp.MarkPkg.PkgNoDy[i][0] );
		strTemp2.Format("PKG_NO_DY[%d]", i);
		::WritePrivateProfileString( _T("###TEACH PARA####"), strTemp2, strTemp, strPathName );

	}

	
	//dihans_140606 , 티칭된 마킹의 각 문자 위치 저장 , 수정중
	strTemp.Format("%d", theApp.MarkPkg.Threshold );
	strTemp2.Format("MARK_TH");
	::WritePrivateProfileString( _T("###TEACH PARA####"), strTemp2, strTemp, strPathName );


	int  nNum = theApp.MarkPkg.Sboxno[0];
	strTemp.Format("%d", theApp.MarkPkg.Sboxno[0] );
	strTemp2.Format("SBOX_NO");
	::WritePrivateProfileString( _T("###TEACH PARA####"), strTemp2, strTemp, strPathName );
	
	if( nNum < 64 )
	{
		for(int i = 0; i < nNum; i++)
		{
			strTemp.Format("%d", theApp.MarkPkg.SboxAttr[0][i].x );
			strTemp2.Format("SBOX_NO_X[%d]", i);
			::WritePrivateProfileString( _T("###TEACH PARA####"), strTemp2, strTemp, strPathName );
			
			strTemp.Format("%d", theApp.MarkPkg.SboxAttr[0][i].y );
			strTemp2.Format("SBOX_NO_Y[%d]", i);
			::WritePrivateProfileString( _T("###TEACH PARA####"), strTemp2, strTemp, strPathName );
			
			
			strTemp.Format("%d", theApp.MarkPkg.SboxAttr[0][i].dx );
			strTemp2.Format("SBOX_NO_DX[%d]", i);
			::WritePrivateProfileString( _T("###TEACH PARA####"), strTemp2, strTemp, strPathName );
			
			strTemp.Format("%d", theApp.MarkPkg.SboxAttr[0][i].dy );
			strTemp2.Format("SBOX_NO_DY[%d]", i);
			::WritePrivateProfileString( _T("###TEACH PARA####"), strTemp2, strTemp, strPathName );
			
		}
	}
	
	//theApp.MarkPkg.AlignPt[MARK][0].x , theApp.MarkPkg.AlignPt[MARK][0].y
	strTemp.Format("%.2f", theApp.MarkPkg.AlignPt[0][0].x );
	strTemp2.Format("ALIGN_PT_X");
	::WritePrivateProfileString( _T("###TEACH PARA####"), strTemp2, strTemp, strPathName );

	strTemp.Format("%.2f", theApp.MarkPkg.AlignPt[0][0].y );
	strTemp2.Format("ALIGN_PT_Y");
	::WritePrivateProfileString( _T("###TEACH PARA####"), strTemp2, strTemp, strPathName );

	//Erode 이미지 저장
	CString strImgName;
	strImgName.Format("%s.bmp",strPathName.Left(strPathName.GetLength() - 4));
	EImageBW8 eImg;
	eImg.SetSize(IMAGE_X_SIZE_FINAL,IMAGE_Y_SIZE_FINAL);
	eImg.SetImagePtr(theApp.MarkPkg.ErodeImage,0);
	eImg.Save(strImgName);
	//////////////////////////////

	///////////////////////////////////////////////////////////////////////////////////////////
	// 	MARK UNION
	///////////////////////////////////////////////////////////////////////////////////////////
	CString UnionText, UnionChk;
	for(int i=0; i<9; i++)
	{
		for(int j=0; j<5; j++)
		{
			UnionText.Format("MARK UNION%d_%d",i+1,j+1);
			::WritePrivateProfileString( _T("###MARK UNION####"), UnionText, pFrame1->m_strCharUnion[i][j], strPathName );
		}
		UnionChk.Format("MARK UNION CHK%d", i+1);
		strTemp.Format("%d", pFrame1->m_bUnionCheck[i]);
		::WritePrivateProfileString( _T("###MARK UNION####"), UnionChk, strTemp, strPathName );
	}

	MessageBoxA("Save Succeed.", "Save", MB_OK);

	return 0;
}




short CFileManagePage::FindFileType(const char *fn)
{
	short i=0;

	for(int i=0; i<255; i++)
	{
		if(fn[i] == '.')
		{
			if(((fn[i+1]=='m')||(fn[i+1]=='M'))&&((fn[i+2]=='r')||(fn[i+2]=='R'))
				&&((fn[i+3]=='k')||(fn[i+3]=='K'))){
					return 10;
			}
			else if(((fn[i+1]=='b')||(fn[i+1]=='B'))&&((fn[i+2]=='a')||(fn[i+2]=='A'))
				&&((fn[i+3]=='l')||(fn[i+3]=='L'))){
					return 11;
			}

			else if(((fn[i+1]=='b')||(fn[i+1]=='B'))&&((fn[i+2]=='m')||(fn[i+2]=='M'))
				&&((fn[i+3]=='p')||(fn[i+3]=='P'))){
					return 12;
			}
			else return 0;
		}
	}

	return 0;
}

void CFileManagePage::OnChkUserfile() 
{
	// TODO: Add your control notification handler code here
	if(m_OpenUserWantFile)
	{
		m_OpenUserWantFile=true;
		UpdateData(false);
		return;
	}
	UpdateData(true);
	
	m_OpenNowSelFile = false;
	m_OpenServerFile = false;
	
	UpdateData(false);
}

void CFileManagePage::OnChkNowselfile() 
{
	// TODO: Add your control notification handler code here
	if(m_OpenNowSelFile)
	{
		m_OpenNowSelFile = true;
		UpdateData(false);
		return;
	}
	UpdateData(true);

	m_OpenUserWantFile = false;
	m_OpenServerFile = false;

	UpdateData(false);
}


void CFileManagePage::OnChkServerfile() 
{
	if(m_OpenServerFile)
	{
		m_OpenServerFile = true;
		UpdateData(false);
		return;
	}
	UpdateData(true);
	
	m_OpenUserWantFile = false;
	m_OpenNowSelFile = false;
	
	UpdateData(false);
}



void CFileManagePage::IOReadDisp()
{
	int Srt=0;
	int i=0,col=0;
	char fname[255];
	FILE *stream;
	char ch;
    CString str;
	CString strnum;
//	errno_t err;

	for( i=0; i<256; i++)
	   strfname[i] = "test";


    int count=0;
	
	if ((fopen_s(&stream,"C:\\Hitvwork\\io.set", "r")) !=  0)
	{
		//AfxMessageBox("io.set 파일이 Hitvwork 폴더에 없읍니다.");
		AfxMessageBox("Check the file(C:\\Hitvwork\\io.set");
		return ;
	}
	do{
		fread(&ch, 1,1,stream);
		switch(ch){

			//case ' ':
			//	break;
			
			case '<':
				Srt = 1;
				i=0;
				break;
			case '>':
				fname[i++] = '\0';
				//strcpy(Run_dtype[col],fname);
				//str.Format("%d",col);
				
				//Iofile[col].IoNum=col;
				strfname[m_IoNum] =fname;
				//memcpyIofile[col]=);
				col++;
				Srt = 0;
				i=0;
				m_IoNum++;
                str="";
				if(m_IoNum>250-1) m_IoNum=250;
				break;
			default:
				if(Srt && isascii(ch)){
					fname[i++] = ch;
					if(i>200){
				        strnum.Format("Invalid Io File Name\nIo File Number=%d",m_IoNum);
					    AfxMessageBox(strnum);
						return ;
					}
				}
				break;

		}
	} while (!feof(stream));
	fclose(stream);
	return ;
}

void CFileManagePage::OnSysCommand(UINT nID, LPARAM lParam) 
{
	// TODO: Add your message handler code here and/or call default
	if(nID==SC_CLOSE)
	{
		CString strDev=strfname[Wconfig.DeviceNum];
		strDev+=".ini";
		if(strDev!=Wconfig.RecentFile)
		{
			//if(AfxMessageBox("현재 Device Num에 연결된 파일과 현재 열려 있는 파일이 일치하지  않습니다.\n연결된파일로 여시겠읍니까?",MB_YESNO)==IDYES)
			//   FileOpen(strDev.operator LPCTSTR());
		}
		//else
		//{
			//FileSave(m_CurFileName.operator LPCTSTR());
		//	FileOpen(Wconfig.RecentFile.operator LPCTSTR());
		//}

		pFrame1->MenuDlg.MenuEnable(5);

	}
	CDialog::OnSysCommand(nID, lParam);
}


void CFileManagePage::SetIOFileChange()
{

	//File Clear
	FILE *stream;
	errno_t err;
	err = fopen_s(&stream,"C:\\Hitvwork\\io.set", "w") ;
	if(err != 0)
		pFrame1->WriteLog(_T("File Open Error(SetIOFileChange1)"));
	fwrite('\0',0,0,stream);
	fclose(stream);

	//Write
	err = fopen_s(&stream,"C:\\Hitvwork\\io.set", "w") ;
	if(err != 0)
		pFrame1->WriteLog(_T("File Open Error(SetIOFileChange2)"));
	CString str,str1,strlist;
	char* list=NULL;
    short len;
	for(int i =0; i<250; i++)
	{
		
      	str+="\n";
		str1.Format("%d",i);
        str+=str1;
		str+=" ";
		str+="<";
		//pListBox->GetText(i,strlist);
        
		strlist=strfname[i];
		str+=strlist;
		str+=">"; //str+="\n\0";
       
		list=new char[str.GetLength()+1]; 
		strcpy_s(list,strlen(str)+1,(LPCTSTR)str);
        list[str.GetLength()]=NULL;
		//list[str.GetLength()+1] ='\n';
		len=strlen(list);
		fwrite(list,sizeof(char),str.GetLength()+1,stream);
 	  	str="";
        strlist="";
		str1="";
	
		delete[] list;
		list =NULL;

	}
	fclose(stream);
    //SetRead Io;
	//Io.Io_set_read();
}

void CFileManagePage::OnSetfocusFileList() 
{
	// TODO: Add your control notification handler code here
	
}

void CFileManagePage::OnLButtonUp(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	
	CDialog::OnLButtonUp(nFlags, point);
}


//Parameter File 열기 
void CFileManagePage::DeviceChange(char *buf)
{
    int num=atoi(buf);
	CString file=strfname[num];
   
	//c_DeviceNum.SetText(Wconfig.DeviceNum);
	file +=".ini";
	UpdateData(false);
    if(!FileOpen(file.operator LPCTSTR()))
	{
		return;
	}
    pFrame1->SysDialogBar.SetCurrentFileNum(num);
    Wconfig.DeviceNum = num;
}
CString ex_DeviceChange = _T("");
extern int m_TestRun;
extern int m_nFocusold;
void CFileManagePage::DeviceChange(short num)
{
	CString file =strfname[num];
 	//c_DeviceNum.SetText(Wconfig.DeviceNum);
	file +=".ini";
	UpdateData(false);
	
    if(!FileOpen( file.operator LPCTSTR()) )
	{
		m_bDeviceNOt = TRUE;
		pFrame1->AutoProc.PreAutoRunStop();
		pFrame1->AutoProc.FinAutoRunStop();
		pFrame1->AutoTeachDlg.m_Chk_Device.ShowWindow(TRUE);
		return;
	}
	pFrame1->AutoTeachDlg.m_Chk_Device.ShowWindow(FALSE);
	m_bDeviceNOt = FALSE;
    pFrame1->SysDialogBar.SetCurrentFileNum(num);
    Wconfig.DeviceNum = num;
	
}
void CFileManagePage::DeviceChangeNOT(short num)
{
  
	CString file =strfname[num];
	m_Chk_device_num++;
	
	file +=".ini";
	UpdateData(false);
	
    if(!FileOpen(file.operator LPCTSTR()))
	{

		if((m_Chk_device_num%2) == 0)
		{
			
			pFrame1->AutoTeachDlg.m_Chk_Device.ShowWindow(FALSE);
		}
		else 
		{
			pFrame1->AutoProc.PreAutoRunStop();
			pFrame1->AutoProc.FinAutoRunStop();
			pFrame1->AutoTeachDlg.m_Chk_Device.ShowWindow(TRUE);
		}
		
		m_bDeviceNOt = TRUE;
		return;
	}
	m_Chk_device_num = 0;

	m_bDeviceNOt = FALSE;
    pFrame1->SysDialogBar.SetCurrentFileNum(num);
    Wconfig.DeviceNum = num;
}

void CFileManagePage::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	if(nIDEvent == 100)
	{
		KillTimer(100);
	    bNewDataOpen =false;
	}
	
	CDialog::OnTimer(nIDEvent);
}

void CFileManagePage::OnBtnDir() 
{
}

void CFileManagePage::SearchDirPathDlg( ITEMIDLIST *pidlBrowse,   BROWSEINFO BrInfo, CString& strPath)
{
    char   Pathname[MAX_PATH];	
	
    BrInfo.hwndOwner = GetSafeHwnd();
    BrInfo.pidlRoot = NULL; 	
	
    memset( &BrInfo, 0, sizeof(BrInfo) );
	
    BrInfo.pszDisplayName =(LPTSTR)Pathname;
    // BrInfo.lpszTitle = _T("저장할 폴더를 선택 해주세요.");
	BrInfo.lpszTitle = _T("Choose Folder for Save.");
    BrInfo.ulFlags = BIF_RETURNONLYFSDIRS;						
	
    // 다이얼로그 띄우기
    pidlBrowse = SHBrowseForFolder(&BrInfo);  
	
    if( pidlBrowse != NULL)
    {
        // 패스를 얻어옴
        BOOL bSuccess = ::SHGetPathFromIDList(pidlBrowse, (LPTSTR)Pathname); 
		
        if ( bSuccess )
        { 
			strPath = Pathname;				// 저장 경로 설정		
		}
		else
		{
			MessageBox(_T("Incorrect folder."), _T("lol"), MB_OKCANCEL|MB_ICONASTERISK ); 
		}		
	}	
}


void CFileManagePage::OnBnClickedBtnSetFtp()
{
 	CFTPSetDlg dlg;
 	dlg.DoModal();
}
