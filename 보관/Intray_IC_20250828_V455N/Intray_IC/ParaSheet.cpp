// ParaSheet.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "ParaSheet.h"
#include "ParaWindow.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CParaSheet

IMPLEMENT_DYNAMIC(CParaSheet, CPropertySheet)

CParaSheet::CParaSheet(UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
	
}

CParaSheet::CParaSheet(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage,UINT Type)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
	    
		if(Type==0)
	    {
			AddPage(&OcrParaPage1);
			AddPage(&OcrParaPage2);
			//AddPage(&BallStripInfoPage);
		    //AddPage(&BallTolInfoDlg);
			//AddPage(&InletPara);
			//AddPage(&InletPara2);
		}

		else if(Type==1)
		{
			//AddPage(&MarkPara1); 
            AddPage(&MarkPara2);
		}

		else if(Type==2)
		{
		    //AddPage(&ToolPrsInfoPage);
		}

        //AddPage(&BallToolTolInfoPage); 	
		//AddPage(&BallPrsInfoPage); 	
//		AddPage(&ComponentPage); 	
//		AddPage(&ArrayPage); 	


}

CParaSheet::~CParaSheet()
{
//	AfxMessageBox("CParaSheet");
}


BEGIN_MESSAGE_MAP(CParaSheet, CPropertySheet)
	//{{AFX_MSG_MAP(CParaSheet)
	ON_WM_SYSCOMMAND()
	ON_WM_WINDOWPOSCHANGED()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CParaSheet message handlers


void CParaSheet::OnSysCommand(UINT nID, LPARAM lParam) 
{
	// TODO: Add your message handler code here and/or call default
	
	if(nID == SC_CLOSE)
	{
		//AfxMessageBox("Parameter Setting을 종료합니다..\n파일 저장을 원하시면 File Manager에서 저장 하여주십시요");
		DestroyWindow();
		
		if(pFrame1->pParaSheet != NULL)
		{
			delete pFrame1->pParaSheet;
			pFrame1->pParaSheet=NULL;
		}
		return;
	}
	
	CPropertySheet::OnSysCommand(nID, lParam);
}


BOOL CParaSheet::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	 if(pMsg->wParam ==VK_ESCAPE || pMsg->wParam ==VK_RETURN) return true;
	 if(GetKeyState(VK_MENU) <0) 
		 if(pMsg->wParam == VK_F4)
			 return TRUE;
	    return CPropertySheet::PreTranslateMessage(pMsg);	
	return CPropertySheet::PreTranslateMessage(pMsg);
}


void CParaSheet::SetParaSheetType(int type)
{
  type = ParaType;
}


BOOL CParaSheet::OnInitDialog() 
{
	CPropertySheet::OnInitDialog();
	CRect Wr;
	GetWindowRect(&Wr);

	SetWindowPos(NULL, 290, 30, Wr.Width()+35, Wr.Height(), SWP_SHOWWINDOW);
	
	SheetRect =CRect(290, 30, Wr.Width()+290, Wr.Height()+30);

	

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CParaSheet::OnWindowPosChanged(WINDOWPOS FAR* lpwndpos) 
{
	CPropertySheet::OnWindowPosChanged(lpwndpos);
	
	SheetRect.left =lpwndpos->x;
	SheetRect.top  =lpwndpos->y;

	// TODO: Add your message handler code here
	
}

void CParaSheet::DefaultDataSave(LMARK_PKG_INFO* pDefData)
{
    char buf[300];
	HANDLE hFile;
	DWORD  Dwdatasu;
	//char ffname[300];
	
	CString filepath ,fname;
	filepath="C:\\Hitvwork\\Data\\Def";;
	filepath+=Wconfig.RecentFile.operator LPCTSTR();

	//LMARK_PKG_INFO* pDefData=new LMARK_PKG_INFO;
    
	//memcpy(pDefData,&theApp.MarkPkg,sizeof(LMARK_PKG_INFO));
    hFile =CreateFile(filepath.operator LPCTSTR(),GENERIC_WRITE ,(DWORD)0,NULL,CREATE_ALWAYS 
						,(DWORD)0,0);
	if(WriteFile(hFile,pDefData,sizeof(LMARK_PKG_INFO),&Dwdatasu,NULL))
	{
		if(sizeof(LMARK_PKG_INFO)!=Dwdatasu){
			sprintf_s(buf,"File saving error%d",Dwdatasu);
			AfxMessageBox(buf);
 			return ;
		}
	}
	else{
			sprintf_s(buf,"File saving error<%s>",fname);
			AfxMessageBox(buf);
			return ;
	}

	sprintf_s(buf,"File Save Ok<%s>",filepath);
	AfxMessageBox(buf);
	
	CloseHandle(hFile);
}

bool CParaSheet::DefaultDataOpen(LMARK_PKG_INFO* pDefData)
{
    
	
	DWORD  Dwdatasu;
	CString str;
	HANDLE hFile;
	char buf[300];
	CString filepath ;
    
	//if()
	filepath="C:\\Hitvwork\\Data\\Def";
    filepath+=Wconfig.RecentFile.operator LPCTSTR();


	CFileFind finder;
	BOOL bResult;
	//sprintf_s(buf, "C:\\HitvWork\\Model\\%s%d%d.mch", model,0,i);
	bResult = finder.FindFile(filepath.operator LPCTSTR());
	if(!bResult)	
	{
		filepath="C:\\Hitvwork\\Data\\";
        filepath+=Wconfig.RecentFile.operator LPCTSTR();
	}


	//LMARK_PKG_INFO* pDefData=new LMARK_PKG_INFO;
	hFile=CreateFile(filepath,GENERIC_READ ,(DWORD)0,NULL,OPEN_EXISTING ,(DWORD)0  ,0);
	if(hFile==INVALID_HANDLE_VALUE){
			sprintf_s(buf," b> Can not open file<%s>",filepath);
			AfxMessageBox(buf);
			CloseHandle(hFile);
			return false;
	}
	if(!ReadFile(hFile,pDefData,sizeof(LMARK_PKG_INFO),&Dwdatasu,NULL)){
		sprintf_s(buf,"File reading error<%d>",Dwdatasu);
		AfxMessageBox(buf);
	    CloseHandle(hFile);		
		return  false;
	}

	
	
	CloseHandle(hFile);
	return true;
}


void CParaSheet::ValueChangeFunc(NM_UPDOWN *iUpDown, UINT ID,CWnd* pthis)
{

	if(pthis==NULL) return;
	CString strValue ="";
	//증가 부분은 음의 값을 가짐 
	int Val =0;
	CString str ="";
    pthis->GetDlgItemText(ID, str);
	Val =atoi(str.operator LPCTSTR());
	if(iUpDown->iDelta < 0)
	{
	    Val +=1;
		pthis->SetDlgItemInt(ID, Val, false);
	}
	//감소 시키는 부분 
	else 
	{
		Val -=1;
		if(Val <=0)    Val=0;
		pthis->SetDlgItemInt(ID, Val, false);
	}
}


//음수 증가/감소 가능함수 
void CParaSheet::ValueChangeFunc2(NM_UPDOWN *iUpDown, UINT ID,CWnd* pthis,int minNum, int maxNum)
{
	if(pthis == NULL)    return;
	int Val =0;
	CString strValue ="", str ="";

    pthis->GetDlgItemText(ID, str);
	Val =atoi(str.operator LPCTSTR());
	
	if(iUpDown->iDelta < 0)
	{
	    Val +=1;
		if(Val >= maxNum)    Val =maxNum;
		//pthis->SetDlgItemInt(ID, Val, false);    //양수 표현 
        strValue.Format("%d", Val);  
		pthis->GetDlgItem(ID)->SetWindowText(strValue);    //음수 표현 
	}
	//감소 시키는 부분 
	else 
	{
		Val -=1;
		if(Val <= minNum)    Val =minNum;
		//pthis->SetDlgItemInt(ID, Val, false);    //양수 표현 
        strValue.Format("%d", Val);
		pthis->GetDlgItem(ID)->SetWindowText(strValue);    //음수 표현 
	}
	
}
void CParaSheet::ValueChangeFunc3(NM_UPDOWN *iUpDown, UINT ID,CWnd* pthis)
{	
	//061116 상명 추가 
	if(pthis == NULL)    return;

	float Val =0.0f;
	CString strValue ="", str ="";

    pthis->GetDlgItemText(ID, str);
	Val = (float)(atof(str.operator LPCTSTR()));
	
	if(iUpDown->iDelta < 0)
	{
	    Val +=0.5f;
   	
		if(Val >= 180)    Val =180.0f;    //3값이 최대값  
 
		strValue.Format("%0.1f", Val);  
		pthis->GetDlgItem(ID)->SetWindowText(strValue);    //양수 표현 
	}	
	//감소 시키는 부분 
	else 
	{
	 	Val -=0.5f;

   		if(Val < 0)    Val=0;    //0값이 최소값 
    
		strValue.Format("%0.1f", Val);
		pthis->GetDlgItem(ID)->SetWindowText(strValue);    //음수 표현 
	}
}
