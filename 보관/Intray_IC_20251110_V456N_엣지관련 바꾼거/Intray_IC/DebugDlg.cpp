// DebugDlg.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "DebugDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDebugDlg dialog


CDebugDlg::CDebugDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDebugDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDebugDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	Cnt=0;
}


void CDebugDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDebugDlg)
	DDX_Control(pDX, IDC_LIST1, m_List1);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDebugDlg, CDialog)
	//{{AFX_MSG_MAP(CDebugDlg)
	ON_BN_CLICKED(IDC_BUTTON1, OnButton1)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDebugDlg message handlers

void CDebugDlg::Trace(CString str)
{
	//m_List1.AddString(str);
	CString msg;
	
	if(str.GetLength() < 50)
	{
		m_List1.AddString(str);    //String Display
		Cnt++;		
	}
	else 
	{
		for(int i=0; i<str.GetLength(); i++)
		{
			if(msg.GetLength() > 20)
			{
				m_List1.AddString(msg);
				m_List1.AddString("");
				msg ="";
				msg +=str.GetAt(i);
				
				Cnt++;
			}
			else
			{
				msg +=str.GetAt(i);
			}
			
			if((i==(str.GetLength()-1)) && msg.GetLength() <= 20)
			{
				m_List1.AddString(msg);
				m_List1.AddString("");	
				msg ="";
				
				Cnt++;
			}	
		}
	}
    //m_List1.SendMessage(WM_VSCROLL,SB_PAGEDOWN,0);
    m_List1.SendMessage(WM_VSCROLL, SB_BOTTOM, 0);    //부하가 걸려서 프로세싱에 영향을 주술 있으므로 수정 
	
	Cnt++;
	if(Cnt > 1000)
	{
		m_List1.ResetContent();
		Cnt =0;
	}
}

/*void CDebugDlg::Trace(CString str,char* data)
{
  	m_List1.AddString(str);
    m_List1.SendMessage(WM_VSCROLL,SB_PAGEDOWN,0);
	Cnt++;
	if(Cnt>1000)
	{
		m_List1.ResetContent();
		Cnt=0;
	}
}

void CDebugDlg::Trace(CString str, double data)
{
   	m_List1.AddString(str);
    m_List1.SendMessage(WM_VSCROLL,SB_PAGEDOWN,0);
	Cnt++;
	if(Cnt>1000)
	{
		m_List1.ResetContent();
		Cnt=0;
	}
}*/



void CDebugDlg::OnButton1() 
{
	// TODO: Add your control notification handler code here
	m_List1.ResetContent();
	Cnt=0;
}
