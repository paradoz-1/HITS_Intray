// LevelChange.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "LevelChange.h"
#include "hits.h"
#include "LevelDlg.h"
#include "PassDlg.h"

#include "HitsView.h"
#include "HitsDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLevelChange dialog


CLevelChange::CLevelChange(CWnd* pParent /*=NULL*/)
	: CDialog(CLevelChange::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLevelChange)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CLevelChange::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLevelChange)
	DDX_Control(pDX, IDC_BUT_LEVELCHANGE, m_AccChange);
	DDX_Control(pDX, IDC_BUT_PASSCHANGE, m_PassChange);
	DDX_Control(pDX, IDOK, m_Ok);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLevelChange, CDialog)
	//{{AFX_MSG_MAP(CLevelChange)
	ON_BN_CLICKED(IDC_BUT_LEVELCHANGE, OnButLevelchange)
	ON_BN_CLICKED(IDC_BUT_PASSCHANGE, OnButPasschange)
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	//ON_BN_CLICKED(IDC_BUTTON1, OnButton1)
	//ON_BN_CLICKED(IDC_BUTTON2, OnButton2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLevelChange message handlers

void CLevelChange::OnButLevelchange() 
{
	// TODO: Add your control notification handler code here
	CLevelDlg dlg;
	dlg.DoModal();
}

void CLevelChange::OnButPasschange() 
{
	// TODO: Add your control notification handler code here
	CPassDlg dlg;
	dlg.DoModal();
}




BOOL CLevelChange::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	m_pBmp = NULL;
	SetBitmap(IDB_PANNEL_BK);
	//IDC_BUT_LEVELCHANGE
	//m_bmpPassChange.LoadBitmap(IDB_PASS_CHANGE);
	//m_bmpAccChange.LoadBitmap(IDB_ACC_CHANGE);
	m_bmpOk.LoadBitmap(IDB_OK);


	//m_AccChange.SetBitmap(m_bmpAccChange);
	//m_PassChange.SetBitmap(m_bmpPassChange);
	CPassDlg Passdlg;
	Passdlg.ReadPassFile();
	m_Ok.SetBitmap(m_bmpOk);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}



bool CLevelChange::SetBitmap(UINT ID)
{

	BOOL bResult = true;
	LockWindowUpdate();
	if(m_pBmp != NULL)
	{
		m_pBmp->DeleteObject();
		delete m_pBmp;
		m_pBmp =NULL;
	}

	m_pBmp =new CBitmap();
	bResult = m_pBmp->LoadBitmap(ID);
	UnlockWindowUpdate();
	bResult =false;
	return false;
}

HBRUSH CLevelChange::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here
	if(nCtlColor==CTLCOLOR_DLG)
	return hbr;
	
	else if(nCtlColor ==CTLCOLOR_STATIC )
	{
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)::GetStockObject(NULL_BRUSH);
		return hbr;
	}
	// TODO: Return a different brush if the default is not desired
	return hbr;
}

void CLevelChange::OnDestroy() 
{
	CDialog::OnDestroy();
	
	// TODO: Add your message handler code here
	if(m_pBmp != NULL)
	{
		m_pBmp->DeleteObject();
		delete m_pBmp;
		m_pBmp =NULL;
	}
}

void CLevelChange::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	CRect rect;
	GetClientRect(&rect);
	dc.SetBkMode(TRANSPARENT);
	if (m_pBmp != NULL)
	{
		BITMAP bm;
		CDC dcMem;
		VERIFY(m_pBmp->GetObject(sizeof(BITMAP), (LPVOID)&bm));
		dcMem.CreateCompatibleDC(NULL);
		CBitmap* pOldBitmap = dcMem.SelectObject(m_pBmp);
		
		for (register int nX = 0; nX < rect.Width(); nX += bm.bmWidth)
			for (register int nY = 0; nY < rect.Height(); nY += bm.bmHeight)
				dc.BitBlt(nX, nY, bm.bmWidth, bm.bmHeight, &dcMem, 0, 0, SRCCOPY);
			
			dcMem.SelectObject(pOldBitmap);
	}	
	// Do not call CDialog::OnPaint() for painting messages
}

BOOL CLevelChange::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if(GetKeyState(VK_MENU) <0)
	{
		if(pMsg->wParam == VK_F4) return TRUE;
	}
	if(pMsg->wParam ==VK_ESCAPE || pMsg->wParam ==VK_RETURN)
		return true;
		
	return CDialog::PreTranslateMessage(pMsg);
}


/*void CLevelChange::OnButton1() 
{
	// TODO: Add your control notification handler code here
	theApp.m_CommInfo.BufferW=20;
	theApp.DataRecBuf[0]='{';
	theApp.DataRecBuf[1]='(';
	theApp.DataRecBuf[2]='L';
	theApp.DataRecBuf[3]='S';
	theApp.DataRecBuf[4]='T';
	theApp.DataRecBuf[5]='9';
	theApp.DataRecBuf[6]='9';
	theApp.DataRecBuf[7]='9';
	theApp.DataRecBuf[8]=')';
	theApp.DataRecBuf[9]='(';
	theApp.DataRecBuf[10]='L';
	theApp.DataRecBuf[11]='I';
	theApp.DataRecBuf[12]='5';
	theApp.DataRecBuf[13]='5';
	theApp.DataRecBuf[14]=')';
	theApp.DataRecBuf[15]='}';

}

void CLevelChange::OnButton2() 
{
	// TODO: Add your control notification handler code here
	theApp.m_CommInfo.BufferW=20;
	theApp.DataRecBuf[0]='{';
	theApp.DataRecBuf[1]='(';
	theApp.DataRecBuf[2]='L';
	theApp.DataRecBuf[3]='E';
	theApp.DataRecBuf[4]='T';
	theApp.DataRecBuf[5]='2';
	theApp.DataRecBuf[6]='2';
	theApp.DataRecBuf[7]='2';
	theApp.DataRecBuf[8]=')';
	
	theApp.DataRecBuf[13]='}';
}*/


void CLevelChange::Ok()
{
OnOK();
}
