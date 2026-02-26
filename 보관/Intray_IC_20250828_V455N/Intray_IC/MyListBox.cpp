// MyListBox.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "MyListBox.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMyListBox

CMyListBox::CMyListBox()
{
}

CMyListBox::~CMyListBox()
{
//	AfxMessageBox("CMyListBox");
}


BEGIN_MESSAGE_MAP(CMyListBox, CListBox)
	//{{AFX_MSG_MAP(CMyListBox)
	ON_WM_LBUTTONDBLCLK()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_CTLCOLOR_REFLECT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMyListBox message handlers

bool CMyListBox::FindSameFileName(CString oldfilename,CString newfilename,int* devnum,int nowdevnum)
{
    CString Devfile;
	for(int i=1; i<250; i++)
	{
		Devfile = pFrame1->FileManager.strfname[i];
	    if(newfilename ==Devfile  )
		{

			if(i !=nowdevnum)
			{
				*devnum=i;
			    return true;
			}
		}
	}

	return false;
}
bool CMyListBox::FindTksuChar(CString str)
{
  
  int len=str.GetLength();

  for(int i=0; i<len; i++)
  {
       if( str.GetAt(i)=='<' ||
		   str.GetAt(i)=='>' ||
		   str.GetAt(i)=='?' ||
		   str.GetAt(i)=='/' ||
		   str.GetAt(i)=='*' ||
		   str.GetAt(i)=='|')
		   return false;
		   
 }
  
  

return true;
}

#include "WorkFileNamChange.h"
void CMyListBox::OnLButtonDblClk(UINT nFlags, CPoint point) 
{	
	CMyListBox* pList = &pFrame1->FileManager.c_filelist;
    int sel = pList->GetCurSel();

	CString str,strf; 
	bool bstart=false;

	BOOL bFlag = FALSE;
	pList->GetText(sel,str);
	for(int i = 0; i < str.GetLength(); i++)
	{
		if( str.GetAt(i)=='.' && !bFlag) { 
			bstart = true;
			bFlag = !bFlag;
			continue ; 
		}

		if( bstart )  
			strf += str.GetAt(i);
	}
	
    bool bnewFile = false;

	CWorkFileNamChange dlg;
	dlg.strcaption		 = "Work File Change";
	dlg.strname			 = "File Name";
	dlg.m_workfilechange = strf;

	CString filesave;
	if( strf == "" )
		bnewFile = true;
	else 
		bnewFile = false;

    int dnum=0;
	CString oldname,newname;
	CString oldmodel,newmodel;

	oldmodel = strf;
	oldname	 = "C:\\Hitvwork\\Data\\";
	oldname += strf;
	oldname += ".ini";
	if(dlg.DoModal()==IDOK)
	{        
		strf = dlg.m_workfilechange;
		if( !FindTksuChar(strf) )
		{
			AfxMessageBox("The special character(<,>,?,/,*,|,\\) can't use in file name.");
			return;  
		}
		
		if( oldmodel !=strf && !bnewFile )
		{
			if( strf != "" ) 
				if(AfxMessageBox("Are you sure ! You want to change the file name?",MB_YESNO)==IDNO)
					return;
			else
				if(AfxMessageBox("Are you sure ! You want to delete the setting file?",MB_YESNO)==IDNO)
					return;
		}

		if( strf != "" )
		{
			if( FindSameFileName(oldmodel,strf,&dnum,sel+1) ) 
			{
				CString strMsg;				
				strMsg.Format("The file name is exist\nPlease check the file name.\nDevice Num=%d",dnum);
				AfxMessageBox(strMsg);
				return ;
			}
		}

        pList->DeleteString(sel);
		str.Format("%d",sel+1);
		str += '.'; 
		str += strf;
		
        pList->InsertString(sel,str);
		pFrame1->FileManager.strfname[sel+1]=strf;
		newmodel	 = strf;
		newname		 = "C:\\Hitvwork\\Data\\";
		newname		+= strf;
		newname		+= ".ini";
		
		filesave	 = strf;
		filesave	+= ".ini";
		
		pFrame1->FileManager.SetIOFileChange();
		if( !bnewFile && strf != "" )
		{
			if( oldname != newname )
			{
				CFile::Rename(oldname.operator LPCTSTR(), newname.operator LPCTSTR());
				pFrame1->EFind.ReNameFile(oldmodel.operator LPCTSTR(),newmodel.operator LPCTSTR());				
				pFrame1->FileManager.m_CurFileName =filesave;
				pFrame1->FileManager.UpdateData(false);
								
				SetCurSel(sel);
			}
		}
		else if(bnewFile)
		{
			if( strf == "" )
				AfxMessageBox("The file name is empty\nPlease check it");
				return;
			
			CString strnewfile;
			
			strnewfile	 = "The first time file";
			strnewfile	+= "\ndo save the current file:";
			strnewfile	+= Wconfig.RecentFile;
			
			AfxMessageBox(strnewfile);
			pFrame1->FileManager.FileSave(filesave.operator LPCTSTR());			
		}
	 }
	 
	 CListBox::OnLButtonDblClk(nFlags, point);
}


void CMyListBox::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	
	CListBox::OnLButtonDown(nFlags, point);
}

void CMyListBox::OnLButtonUp(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	CMyListBox* pList=&pFrame1->FileManager.c_filelist;
    int sel=pList->GetCurSel();
	if(sel<0) return;
	CString str="";CString strf=""; bool bstart=false;
	pList->GetText(sel,str);

	CString strTemp;
	int nPos = str.Find(".");
	if( nPos >= 1 )
	{
		pFrame1->FileManager.m_nMnlSelectedNum = atoi((LPCTSTR)str.Left(nPos));
		
	}

	BOOL bFlag = FALSE;
	for(int i = 0; i < str.GetLength(); i++)
	{
		if( str.GetAt(i)=='.' && !bFlag)
		{ 
			bstart = true;
			bFlag = !bFlag;
			continue; 
		}

	    if(bstart)
			strf+=str.GetAt(i);
	}
	
	pFrame1->FileManager.m_fname=strf;
	strf+=".ini";
    pFrame1->FileManager.m_CurFileName=strf;
    pFrame1->FileManager.c_CurFileName.SetText(strf);
    pFrame1->FileManager.UpdateData(false);
     
	CListBox::OnLButtonUp(nFlags, point);
}

HBRUSH CMyListBox::CtlColor(CDC* pDC, UINT nCtlColor) 
{
	// TODO: Change any attributes of the DC here
	
	// TODO: Return a non-NULL brush if the parent's handler should not be called
	return NULL;
}
