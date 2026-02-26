// HITS.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "HITS.h"
#include "Config.h"
#include "Splash.h"
#include "MainFrm.h"
#include "ChildFrm.h"
#include "Scrn1ChildFrm.h"
#include "Scrn2ChildFrm.h"
#include "Scrn3ChildFrm.h"
#include "Scrn4ChildFrm.h"
#include "HITSDoc.h"

#include "HITSView.h"
#include "ImgScrnView1.h"
#include "ImgScrnView2.h"
#include "ImgScrnView3.h"
#include "ImgScrnView4.h"
#include "MiniDumper.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//using namespace StApi;

#pragma warning (disable : 4800)
/////////////////////////////////////////////////////////////////////////////
// CHITSApp
extern "C"
{
    //#include "Tpinface.h"
}

BEGIN_MESSAGE_MAP(CHITSApp, CWinApp)
	//{{AFX_MSG_MAP(CHITSApp)
	ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
	// Standard file based document commands
	ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CHITSApp construction
_WCONFIG Wconfig;
CHITSApp::CHITSApp() 
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
    SdataMalloc();
	LoadCaliFile();

}
CHITSApp::~CHITSApp()
{
//	AfxMessageBox("CHITSApp");

	delete pDocTemplate2;

//	delete pDocTemplate3;
//	delete pDocTemplate4;
}
/////////////////////////////////////////////////////////////////////////////
// The one and only CHITSApp object

CHITSApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CHITSApp initialization

BOOL CHITSApp::InitInstance()
{
	// CG: This line was added by the ActiveX Control Containment component
	AfxEnableControlContainer();

	// CG: The following block was added by the Windows Sockets component.
	HANDLE hMutex;
	if(!AfxSocketInit())
	{
		AfxMessageBox("Windows socket initial fail");
		return FALSE;
	}
	AfxEnableControlContainer();
	hMutex = ::CreateMutex(NULL,FALSE, "HITS");
	if (hMutex != NULL)
	{
		if(::GetLastError() == ERROR_ALREADY_EXISTS)
		{
		//	CloseHandle(hMutex);
			AfxMessageBox("RUNNING HITS VISION PROGRAM. EXIT OVERLAPPING PROGRAM.");
			exit(1);
		}
	}
	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

	// Change the registry key under which our settings are stored.
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization.
	m_pszProfileName = _tcsdup(_T("C:\\HitvWork\\WConfig.ini"));
	LoadStdProfileSettings();  // Load standard INI file options (including MRU)
	LoadConfig();
	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views.

	CMultiDocTemplate* pDocTemplate;
	CSplashWnd::EnableSplashScreen(true);
	pDocTemplate = new CMultiDocTemplate(
		IDR_HITSTYPE,
		RUNTIME_CLASS(CHITSDoc),
		RUNTIME_CLASS(CScrn1ChildFrame), // custom MDI child frame
		RUNTIME_CLASS(CImgScrnView1));
	AddDocTemplate(pDocTemplate);
    ESetTraceMode(E_TRACE_SILENT);
	
	pDocTemplate2 = new CMultiDocTemplate(
		IDR_HITSTYPE,
		RUNTIME_CLASS(CHITSDoc),
		RUNTIME_CLASS(CScrn2ChildFrame), // custom MDI child frame
		RUNTIME_CLASS(CImgScrnView2));

	/*pDocTemplate3 = new CMultiDocTemplate(
		IDR_HITSTYPE,
		RUNTIME_CLASS(CHITSDoc),
		RUNTIME_CLASS(CScrn3ChildFrame), // custom MDI child frame
		RUNTIME_CLASS(CImgScrnView3));

	pDocTemplate4 = new CMultiDocTemplate(
		IDR_HITSTYPE,
		RUNTIME_CLASS(CHITSDoc),
		RUNTIME_CLASS(CScrn4ChildFrame), // custom MDI child frame
		RUNTIME_CLASS(CImgScrnView4));

	/*pDocTemplate5 = new CMultiDocTemplate(
		IDR_HITSTYPE,
		RUNTIME_CLASS(CHITSDoc),
		RUNTIME_CLASS(CScrn5ChildFrame), // custom MDI child frame
		RUNTIME_CLASS(CImgScrnView5));*/
	//AddDocTemplate(pDocTemplate2);

	// create main MDI Frame window
	CMainFrame* pMainFrame = new CMainFrame;
	if (!pMainFrame->LoadFrame(IDR_MAINFRAME))
		return FALSE;
	m_pMainWnd = pMainFrame;

	// Parse command line for standard shell commands, DDE, file open
	CCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);
    

	// Dispatch commands specified on the command line
	if (!ProcessShellCommand(cmdInfo))
		return FALSE;
	// initialize socket


	CMiniDumper mDump( _T("HITS_MiniDump") );

	// The main window has been initialized, so show and update it.
	pMainFrame->ShowWindow(SW_SHOWMAXIMIZED);
	pMainFrame->UpdateWindow();

	return TRUE;
}


/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
		// No message handlers
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

// App command to run the dialog
void CHITSApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

/////////////////////////////////////////////////////////////////////////////
// CHITSApp message handlers


//Keyborad Button 방지 
BOOL CHITSApp::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if (CSplashWnd::PreTranslateAppMessage(pMsg))
		return TRUE;

	if(GetKeyState(VK_MENU) < 0)
	{
		if(pMsg->wParam == VK_F4)    return true;
	}
	
	if(pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN)
	{
		return true;
	}

	
	/*if(pMsg->wParam == VK_F1)
	{
       if(pFrame1 !=NULL)
	   {
		   pFrame1->SetNowScreen(0);
		   pFrame1->Desc.DlgDesc1.SetSelectScreen(0);
		   pFrame1->Desc.DlgDesc2.SetSelectScreen(0);

	   }
	}

	else if(pMsg->wParam == VK_F2)
	{
      if(pFrame1 !=NULL) 
		   pFrame1->SetNowScreen(1);
	       pFrame1->Desc.DlgDesc1.SetSelectScreen(1);
		   pFrame1->Desc.DlgDesc2.SetSelectScreen(1);
	}*/


	return CWinApp::PreTranslateMessage(pMsg);
}


void	CHITSApp::CopyToSave()
{
	//memcpy(&Sdata->ToolPkgInfo,&ToolInfo,sizeof(LTOOL_PKG_INFO));
	//memcpy(&Sdata->BallPkgInfo,&BallInfo,sizeof(LBALL_PKG_INFO));
	
}


void	CHITSApp::CopyToData()
{
	//*2를 해준이유는 추후 데이타를 추가시 깨지는 문제점을 방지하기 위해..그럼..
	
	//memcpy(&ToolInfo,&Sdata->ToolPkgInfo,sizeof(LTOOL_PKG_INFO));
	//memcpy(&BallInfo,&Sdata->BallPkgInfo,sizeof(LBALL_PKG_INFO));

	
}

void	CHITSApp::SdataMalloc()
{
	//Sdata = (SAVE_DATA *)malloc(sizeof(SAVE_DATA));

	//memset(&ToolInfo,0,sizeof(ToolInfo));
	//memset(&BallInfo,0,sizeof(BallInfo));
}


void CHITSApp::SaveCaliFile()
{
	CString buf;
	HANDLE fd=CreateFile("C:\\HitvWork\\Calibration\\Calibration.dat",GENERIC_READ|GENERIC_WRITE,
			0,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
	if(fd == INVALID_HANDLE_VALUE)
	{
//		AfxMessageBox("File Create Fail.");
		return ;
	}
	else
	{
		buf.Format("<Calibration.dat> file save O.K!");
		//pView1->pMsgDisp.AddMessage(buf);
	}
	DWORD len;
	WriteFile(fd,&CaliData,sizeof(_CALIDATA),&len,NULL);
	CloseHandle(fd);

}

void CHITSApp::LoadCaliFile()
{
	CString buf;
	memset(&CaliData,0,sizeof(_CALIDATA));
	HANDLE fd=CreateFile("C:\\Hitvwork\\Calibration\\Calibration.dat",GENERIC_READ|GENERIC_WRITE,
			0,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
	if(fd == INVALID_HANDLE_VALUE)
	{ 
//		AfxMessageBox("File Create Fail.");
		return ;
	}
	else
	{
		 
		buf.Format("<Calibration.dat> file open O.K!");
		//pView1->pMsgDisp.AddMessage(buf);
	}
	DWORD len;
	ReadFile(fd,&CaliData,sizeof(_CALIDATA),&len,NULL);
	CloseHandle(fd);
}

void CHITSApp::LoadConfig()
{
	CString Section = "RECENT FILE";
	Wconfig.RecentFile = GetProfileString(Section, "Recent File");
	Section = "DEVICENUM";
	Wconfig.DeviceNum=GetProfileInt(Section, "Device Num",0);
	
	Section = "MENU EDIT";
    Wconfig.ChkFileManager[0]=(bool)GetProfileInt(Section,"File Manager 1",0);
	Wconfig.ChkFileManager[1]=(bool)GetProfileInt(Section,"File Manager 2",0);
	
	Wconfig.ChkAutoRun[0]=(bool)GetProfileInt(Section,"AutoRun1",0);
	Wconfig.ChkAutoRun[1]=(bool)GetProfileInt(Section,"AutoRun2",0);
	
	Wconfig.ChkDryRun[0]=(bool)GetProfileInt(Section,"DryRun1",0);
	Wconfig.ChkDryRun[1]=(bool)GetProfileInt(Section,"DryRun2",0);
	
	Wconfig.ChkAutoStop[0]=(bool)GetProfileInt(Section,"AutoStop1",0);
	Wconfig.ChkAutoStop[1]=(bool)GetProfileInt(Section,"AutoStop2",0);
	
	Wconfig.ChkAccount[0]=(bool)GetProfileInt(Section,"Account1",0);
	Wconfig.ChkAccount[1]=(bool)GetProfileInt(Section,"Account2",0);

	Wconfig.ChkDio[0]=(bool)GetProfileInt(Section,"Dio1",0);
	Wconfig.ChkDio[1]=(bool)GetProfileInt(Section,"Dio2",0);

	Wconfig.ChkOption[0]=(bool)GetProfileInt(Section,"Option1",0);
	Wconfig.ChkOption[1]=(bool)GetProfileInt(Section,"Option2",0);

	Wconfig.ChkParameter[0]=(bool)GetProfileInt(Section,"Parameter1",0);
	Wconfig.ChkParameter[1]=(bool)GetProfileInt(Section,"Parameter2",0);

	Wconfig.ChkExit[0]=(bool)GetProfileInt(Section,"Exit1",0);
	Wconfig.ChkExit[1]=(bool)GetProfileInt(Section,"Exit2",0);

	Wconfig.ChkOutTeach[0]=(bool)GetProfileInt(Section,"Outlet Teach1",0);
	Wconfig.ChkOutTeach[1]=(bool)GetProfileInt(Section,"Outlet Teach2",0);

	Wconfig.ChkInTeach[0]=(bool)GetProfileInt(Section,"Inlet Teach1",0);
	Wconfig.ChkInTeach[1]=(bool)GetProfileInt(Section,"Inlet Teach2",0);

	Wconfig.ChkOutTest[0]=(bool)GetProfileInt(Section,"Outlet Test1",0);
	Wconfig.ChkOutTest[1]=(bool)GetProfileInt(Section,"Outlet Test2",0);

	Wconfig.ChkInTest[0]=(bool)GetProfileInt(Section,"Inlet Test1",0);
	Wconfig.ChkInTest[1]=(bool)GetProfileInt(Section,"Inlet Test2",0);

	Section ="WINDOWPOSITION";
	Wconfig.InResChart=ConvertStringtoRect(GetProfileString(Section, "InResChart",""));
	Wconfig.OutResChart=ConvertStringtoRect(GetProfileString(Section, "OutResChart",""));
	Wconfig.MarkReferImgRect=ConvertStringtoRect(GetProfileString(Section, "MarkImgRefer",""));
	Wconfig.OcrReferImgRect=ConvertStringtoRect(GetProfileString(Section, "OCRImgRefer",""));
	Wconfig.DescRect=ConvertStringtoRect(GetProfileString(Section, "DescRect",""));
	Wconfig.Cam0PosRect=ConvertStringtoRect(GetProfileString(Section, "Cam0PosRect",""));
	Wconfig.Cam1PosRect=ConvertStringtoRect(GetProfileString(Section, "Cam1PosRect",""));
	Wconfig.Cam2PosRect=ConvertStringtoRect(GetProfileString(Section, "Cam2PosRect",""));
	Wconfig.Cam3PosRect=ConvertStringtoRect(GetProfileString(Section, "Cam3PosRect",""));
	Wconfig.ErrMsgRect=ConvertStringtoRect(GetProfileString(Section, "ErrMsgRect",""));
	Wconfig.AutoTeachRect=ConvertStringtoRect(GetProfileString(Section, "AutoTeachRect",""));
	Wconfig.ThresholdRect=ConvertStringtoRect(GetProfileString(Section, "ThresholdRect",""));    //Th Rect

	Section ="ERROR LOG";
	Wconfig.LastChDay=GetProfileInt(Section,"LastChange Day",0);
	Wconfig.RecentLogFile=GetProfileString(Section,"Recent LogFile","");
	Wconfig.RecentLogPath=GetProfileString(Section,"Recent LogPath","");
    Wconfig.bDefectImgSave=(bool)GetProfileInt(Section,"DefImgSave",0);

	// DIO Text Open 
	Section ="DIO DATA";
	CString strDioItem, s;
	int cha =0;
    for(int i=0; i<4; i++)
	{
		for(int j=0; j<8; j++)
		{
			if(i > 1)
			{
				strDioItem ="Output";
			    cha =2;
			}
			else    strDioItem ="Input";
		
			s.Format("%d", j +(i -cha)*8);
			strDioItem +="";
			strDioItem +=s;

			Wconfig.strIoDesc[i][j] =GetProfileString(Section, strDioItem);
		}
	}

	//dihans_140109 , 통신 파일 패스 설정
	Section ="COMM_FILE_PATH";
	Wconfig.strFvDataPath=GetProfileString(Section,"FV_DATA_PATH","");
	Wconfig.strPvDataPath=GetProfileString(Section,"PV_DATA_PATH","");
	Wconfig.strErrorDataPath=GetProfileString(Section,"ERROR_DATA_PATH","");
	Wconfig.strToviPath=GetProfileString(Section,"TOVI_PATH","");

	Section = "AUTO_TEACH_RATIO";
	Wconfig.nAutoTeachRatioFinal = GetProfileInt(Section,"RATIO_FINAL",45);
	if( Wconfig.nAutoTeachRatioFinal < 20 || Wconfig.nAutoTeachRatioFinal > 100 )
		Wconfig.nAutoTeachRatioFinal = 45; //dihans_140402 , 30 -> 45 

	//dihans_140214 , 이미지 저장 선택 사항 추가.
	Section = "IMAGE_SAVE";
	Wconfig.strImageSaveUse = GetProfileString(Section,"IMAGE_SAVE_USE","YES");
	Wconfig.strImageSavePath = GetProfileString(Section,"IMAGE_SAVE_PATH","D:\\REJIMAGE");

	Section = "IN_MARK_SKIP";
	Wconfig.nInMarkSkipPos = GetProfileInt(Section,"SKIP_POS",0);	//0이면 사용 안함.
	Wconfig.strInMarkSkipChar = GetProfileString(Section,"SKIP_CHAR","");	//없으면 사용 안함.

	//dihans_150522 , 그래버 타입 분리 루틴 
	CString strGrabber;
	Section = "GRABBER";
	strGrabber = GetProfileString(Section,"BOARD_NAME","");
	if( strGrabber == "ALPHA2" )
		Wconfig.nGrabber = GRABBER_ALPHA2;
	else if( strGrabber == "HARMONY" )
		Wconfig.nGrabber = GRABBER_HARMONY;
	else if( strGrabber == "METEOR2" )
		Wconfig.nGrabber = GRABBER_METEOR2;
	else if( strGrabber == "SOLIOS" )
		Wconfig.nGrabber = GRABBER_SOLIOS;
	else
		Wconfig.nGrabber = GRABBER_NONE;


	//dihans_150723 , 검사 파라미터 추가
	Section = "INSPECT";
	CString strValue = GetProfileString(Section,"PRE_ANGLE","");
	Wconfig.fPreAngle = (float)atof(strValue);
	if( Wconfig.fPreAngle <= 0.f || Wconfig.fPreAngle > 5.f )
		Wconfig.fPreAngle = 0.7f;

	strValue = GetProfileString(Section,"FIN_ANGLE","");
	Wconfig.fFinAngle = (float)atof(strValue);
	if( Wconfig.fFinAngle <= 0.f || Wconfig.fFinAngle > 5.f )
		Wconfig.fFinAngle = 1.5f;


}

void CHITSApp::SaveConfig()
{
    CString Section = "RECENT FILE";
	WriteProfileString(Section, "Recent File",Wconfig.RecentFile);

	Section = "DEVICENUM";
	WriteProfileInt(Section, "Device Num",Wconfig.DeviceNum);

    Section = "MENU EDIT";
    WriteProfileInt(Section,"File Manager 1",(int)Wconfig.ChkFileManager[0]);
	WriteProfileInt(Section,"File Manager 2",(int)Wconfig.ChkFileManager[1]);

	WriteProfileInt(Section,"AutoRun1",(int)Wconfig.ChkAutoRun[0]);
	WriteProfileInt(Section,"AutoRun2",(int)Wconfig.ChkAutoRun[1]);

	WriteProfileInt(Section,"DryRun1",(int)Wconfig.ChkDryRun[0]);
	WriteProfileInt(Section,"DryRun2",(int)Wconfig.ChkDryRun[1]);

	WriteProfileInt(Section,"AutoStop1",(int)Wconfig.ChkAutoStop[0]);
	WriteProfileInt(Section,"AutoStop2",(int)Wconfig.ChkAutoStop[1]);

	WriteProfileInt(Section,"Account1",(int)Wconfig.ChkAccount[0]);
	WriteProfileInt(Section,"Account2",(int)Wconfig.ChkAccount[1]);

	WriteProfileInt(Section,"Dio1",(int)Wconfig.ChkDio[0]);
	WriteProfileInt(Section,"Dio2",(int)Wconfig.ChkDio[1]);

	WriteProfileInt(Section,"Option1",(int)Wconfig.ChkOption[0]);
	WriteProfileInt(Section,"Option2",(int)Wconfig.ChkOption[1]);

	WriteProfileInt(Section,"Parameter1",(int)Wconfig.ChkParameter[0]);
	WriteProfileInt(Section,"Parameter2",(int)Wconfig.ChkParameter[1]);

	WriteProfileInt(Section,"Exit1",(int)Wconfig.ChkExit[0]);
	WriteProfileInt(Section,"Exit2",(int)Wconfig.ChkExit[1]);

	WriteProfileInt(Section,"Outlet Teach1",(int)Wconfig.ChkOutTeach[0]);
	WriteProfileInt(Section,"Outlet Teach2",(int)Wconfig.ChkOutTeach[1]);

	WriteProfileInt(Section,"Inlet Teach1",(int)Wconfig.ChkInTeach[0]);
	WriteProfileInt(Section,"Inlet Teach2",(int)Wconfig.ChkInTeach[1]);

	WriteProfileInt(Section,"Outlet Test1",(int)Wconfig.ChkOutTest[0]);
	WriteProfileInt(Section,"Outlet Test2",(int)Wconfig.ChkOutTest[1]);


	WriteProfileInt(Section,"Inlet Test1",(int)Wconfig.ChkInTest[0]);
	WriteProfileInt(Section,"Inlet Test2",(int)Wconfig.ChkInTest[1]);

	
	Section ="WINDOWPOSITION";
	WriteProfileString(Section, "InResChart",ConvertRecttoString(Wconfig.InResChart));
	WriteProfileString(Section, "OutResChart",ConvertRecttoString(Wconfig.OutResChart));
	WriteProfileString(Section, "MarkImgRefer",ConvertRecttoString(Wconfig.MarkReferImgRect));
	WriteProfileString(Section, "OcrImgRefer",ConvertRecttoString(Wconfig.OcrReferImgRect));
	WriteProfileString(Section, "DescRect",ConvertRecttoString(Wconfig.DescRect));
	WriteProfileString(Section, "Cam0PosRect",ConvertRecttoString(Wconfig.Cam0PosRect));
	WriteProfileString(Section, "Cam1PosRect",ConvertRecttoString(Wconfig.Cam1PosRect));
	WriteProfileString(Section, "Cam2PosRect",ConvertRecttoString(Wconfig.Cam2PosRect));
	WriteProfileString(Section, "Cam3PosRect",ConvertRecttoString(Wconfig.Cam3PosRect));
	WriteProfileString(Section, "ErrMsgRect",ConvertRecttoString(Wconfig.ErrMsgRect));
	WriteProfileString(Section, "AutoTeachRect",ConvertRecttoString(Wconfig.AutoTeachRect));
	WriteProfileString(Section, "ThresholdRect",ConvertRecttoString(Wconfig.ThresholdRect));    //Th Rect


	Section ="ERROR LOG";
    WriteProfileInt(Section,"LastChange Day",Wconfig.LastChDay);
	WriteProfileString(Section,"Recent LogFile",Wconfig.RecentLogFile);
	WriteProfileString(Section,"Recent LogPath",Wconfig.RecentLogPath);
	WriteProfileInt(Section,"DefImgSave",(int)Wconfig.bDefectImgSave);


	//DIO Text Save 
	Section ="DIO DATA";
	CString strDioItem ="Input";
    CString s;
	int cha =0;
	
	for(int i=0; i<4; i++)
	{
		for(int j=0; j<8; j++)
		{
			if(i > 1)
			{
				strDioItem ="Output";
				cha =2;
			}
			else    strDioItem ="Input";
			
			s.Format("%d", j +(i -cha)*8);
			strDioItem +="";
			strDioItem +=s;

			WriteProfileString(Section, strDioItem, Wconfig.strIoDesc[i][j]);
		}
	}

}


CString CHITSApp::ConvertRecttoString(CRect rect)
{
    CString strSx,strSy,strEx,strEy;
    CString strpos;
    strSx.Format("%d",rect.left);
    strSy.Format("%d",rect.top);
    strEx.Format("%d",rect.right);
    strEy.Format("%d",rect.bottom);
    strpos ="("+strSx +","+strSy+","+strEx+","+strEy+")"; 
  return strpos;
}

CRect CHITSApp::ConvertStringtoRect(CString str)
{
   CRect rect;
   CString s = "";
   CString strRect[4];
   int index=0;
   int length = str.GetLength();
   for(int i=0; i<length; i++)
   {
       if(str.GetAt(i) =='(') i+=1;
	   if(str.GetAt(i) ==',' ){
		   strRect[index]=s;
		   index+=1;
		   i+=1;
		   s="";
	   }
       
	   s+=str.GetAt(i);               
	   if(str.GetAt(i+1) ==')')
	   {
		   strRect[index]=s;
		   s = "";
		   break;
	   }  
	}
   rect.left =(long)atoi((LPCTSTR)strRect[0]); 
   rect.top =(long)atoi((LPCTSTR)strRect[1]);
   rect.right =(long)atoi((LPCTSTR)strRect[2]);
   rect.bottom =(long)atoi((LPCTSTR)strRect[3]);
   return rect;
}
void CHITSApp::SaveDefModelPos()
{
     /*CString Section;
	 Section = "FLUX MODEL POS";

	 Wconfig.FluxToolMX1[0]= theApp.BallInfo.Flux1stPrsTrack.left;
	 Wconfig.FluxToolMY1[0]= theApp.BallInfo.Flux1stPrsTrack.top;
	 Wconfig.FluxToolMX2[0]=theApp.BallInfo.Flux1stPrsTrack.right;
	 Wconfig.FluxToolMY2[0]=theApp.BallInfo.Flux1stPrsTrack.bottom;

	 Wconfig.FluxToolMX1[1]= theApp.BallInfo.Flux2ndPrsTrack.left;
	 Wconfig.FluxToolMY1[1]= theApp.BallInfo.Flux2ndPrsTrack.top;
	 Wconfig.FluxToolMX2[1]=theApp.BallInfo.Flux2ndPrsTrack.right;
	 Wconfig.FluxToolMY2[1]=theApp.BallInfo.Flux2ndPrsTrack.bottom;

	 Wconfig.SmallToolMX1[0]= theApp.BallInfo.SmallTool1stPrsTrack.left;
	 Wconfig.SmallToolMY1[0]= theApp.BallInfo.SmallTool1stPrsTrack.top;
	 Wconfig.SmallToolMX2[0]=theApp.BallInfo.SmallTool1stPrsTrack.right;
	 Wconfig.SmallToolMY2[0]=theApp.BallInfo.SmallTool1stPrsTrack.bottom;

	 Wconfig.SmallToolMX1[1]= theApp.BallInfo.SmallTool2ndPrsTrack.left;
	 Wconfig.SmallToolMY1[1]= theApp.BallInfo.SmallTool2ndPrsTrack.top;
	 Wconfig.SmallToolMX2[1]=theApp.BallInfo.SmallTool2ndPrsTrack.right;
	 Wconfig.SmallToolMY2[1]=theApp.BallInfo.SmallTool2ndPrsTrack.bottom;

	 Wconfig.BigToolMX1[0]= theApp.BallInfo.BigTool1stPrsTrack.left;
	 Wconfig.BigToolMY1[0]= theApp.BallInfo.BigTool1stPrsTrack.top;
	 Wconfig.BigToolMX2[0]=theApp.BallInfo.BigTool1stPrsTrack.right;
	 Wconfig.BigToolMY2[0]=theApp.BallInfo.BigTool1stPrsTrack.bottom;

	 Wconfig.BigToolMX1[1]= theApp.BallInfo.BigTool2ndPrsTrack.left;
	 Wconfig.BigToolMY1[1]= theApp.BallInfo.BigTool2ndPrsTrack.top;
	 Wconfig.BigToolMX2[1]=theApp.BallInfo.BigTool2ndPrsTrack.right;
	 Wconfig.BigToolMY2[1]=theApp.BallInfo.BigTool2ndPrsTrack.bottom;

	 WriteProfileInt(Section, "Flux Model1 X1",Wconfig.FluxToolMX1[0]);
	 WriteProfileInt(Section, "Flux Model1 Y1",Wconfig.FluxToolMY1[0]);
	 WriteProfileInt(Section, "Flux Model1 X2",Wconfig.FluxToolMX2[0]);
	 WriteProfileInt(Section, "Flux Model1 Y2",Wconfig.FluxToolMY2[0]);

	 WriteProfileInt(Section, "Flux Model2 X1",Wconfig.FluxToolMX1[1]);
	 WriteProfileInt(Section, "Flux Model2 Y1",Wconfig.FluxToolMY1[1]);
	 WriteProfileInt(Section, "Flux Model2 X2",Wconfig.FluxToolMX2[1]);
	 WriteProfileInt(Section, "Flux Model2 Y2",Wconfig.FluxToolMY2[1]);

	 Section = "SMALL MODEL POS";
	 WriteProfileInt(Section, "Small Model1 X1",Wconfig.SmallToolMX1[0]);
	 WriteProfileInt(Section, "Small Model1 Y1",Wconfig.SmallToolMY1[0]);
	 WriteProfileInt(Section, "Small Model1 X2",Wconfig.SmallToolMX2[0]);
	 WriteProfileInt(Section, "Small Model1 Y2",Wconfig.SmallToolMY2[0]);

	 WriteProfileInt(Section, "Small Model2 X1",Wconfig.SmallToolMX1[1]);
	 WriteProfileInt(Section, "Small Model2 Y1",Wconfig.SmallToolMY1[1]);
	 WriteProfileInt(Section, "Small Model2 X2",Wconfig.SmallToolMX2[1]);
	 WriteProfileInt(Section, "Small Model2 Y2",Wconfig.SmallToolMY2[1]);

	 Section = "BIG MODEL POS";
	 WriteProfileInt(Section, "Big Model1 X1", Wconfig.BigToolMX1[0]);
	 WriteProfileInt(Section, "Big Model1 Y1",Wconfig.BigToolMY1[0]);
	 WriteProfileInt(Section, "Big Model1 X2",Wconfig.BigToolMX2[0]);
	 WriteProfileInt(Section, "Big Model1 Y2",Wconfig.BigToolMY2[0]);

	 WriteProfileInt(Section, "Big Model2 X1",Wconfig.BigToolMX1[1]);
	 WriteProfileInt(Section, "Big Model2 Y1",Wconfig.BigToolMY1[1]);
	 WriteProfileInt(Section, "Big Model2 X2",Wconfig.BigToolMX2[1]);
	 WriteProfileInt(Section, "Big Model2 Y2",Wconfig.BigToolMY2[1]);*/
}
