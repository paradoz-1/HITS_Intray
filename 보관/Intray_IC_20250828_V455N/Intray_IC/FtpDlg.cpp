// FtpDlg.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "FtpDlg.h"
#include "FileManagePage.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define FTP_SETUP_DIR "C:\\To Handler"
#define FTP_SETUP_FILE "FTPINIT.txt"
#define FULL_PATH "C:\\To Handler\\FTPINIT.txt"

/////////////////////////////////////////////////////////////////////////////
// CFtpDlg dialog

CFtpDlg* CFtpDlg::m_pThis = NULL;
CFtpDlg::CFtpDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CFtpDlg::IDD, pParent)
{
	m_pThis = this;
	//{{AFX_DATA_INIT(CFtpDlg)
	//}}AFX_DATA_INIT
}


void CFtpDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFtpDlg)
	DDX_Control(pDX, IDC_EDIT_SUB, m_editSub);
	DDX_Control(pDX, IDC_EDIT_ROOT, m_editRoot);
	DDX_Control(pDX, IDC_EDIT_ID, m_editID);
	DDX_Control(pDX, IDC_EDIT_PW, m_editPW);
	DDX_Control(pDX, IDC_EDIT_IP, m_editIP);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFtpDlg, CDialog)
	//{{AFX_MSG_MAP(CFtpDlg)
	ON_BN_CLICKED(IDC_BTN_RELOAD, OnBtnReload)
	ON_BN_CLICKED(IDC_BTN_SAVE, OnBtnSave)
	ON_BN_CLICKED(IDC_BTN_EXIT, OnBtnExit)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFtpDlg message handlers

BOOL CFtpDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CFile* cFile = new CFile(FULL_PATH, CFile::modeRead);
	char *pData, *pIP, *pID, *pPW, *pRoot, *pSub;
	
	pData = new char[(int)cFile->GetLength()];
	pIP = new char[100];
	pID = new char[100];
	pPW = new char[100];
	pRoot = new char[100];
	pSub = new char[100];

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
		cFile->Read(pSub + i, 1);
		if(*(pSub + i) == ',')
		{
			*(pSub + i) = '\0';
			break;
		}
	}
	cFile->Close();

	m_editIP.SetWindowText(pIP);
	m_editID.SetWindowText(pID);
	m_editPW.SetWindowText(pPW);
	m_editRoot.SetWindowText(pRoot);
	m_editSub.SetWindowText(pSub);

	delete[] pData;
	delete[] pIP;
	delete[] pID;
	delete[] pPW;
	delete[] pRoot;
	delete[] pSub;

	return TRUE;
}

void CFtpDlg::OnBtnReload() 
{
	CFileManagePage* pFmp = CFileManagePage::GetPtr();
	
	// Ahn - FTP Init;
	CFile* cFile = new CFile(FULL_PATH, CFile::modeRead);
	char *pData, *pIP, *pID, *pPW, *pRoot, *pSub;
	
	pData = new char[(int)cFile->GetLength()];
	pIP = new char[100];
	pID = new char[100];
	pPW = new char[100];
	pRoot = new char[100];
	pSub = new char[100];
	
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
		cFile->Read(pSub + i, 1);
		if(*(pSub + i) == ',')
		{
			*(pSub + i) = '\0';
			break;
		}
	}
	cFile->Close();
	
	// 	m_ftpIP = "177.97.10.116";
	// 	m_ftpUser = "markeng2";
	//  m_ftpPW = "markeng0";
	
	pFmp->m_ftpIP.Format("%s", pIP);
	pFmp->m_ftpUser.Format("%s", pID);
	pFmp->m_ftpPW.Format("%s", pPW);
	pFmp->m_ftpDir.Format("%s", pSub); //"\\pnt09\\MARK\\HITS_VISION";
	
	delete[] pData;
	delete[] pIP;
	delete[] pID;
	delete[] pPW;
	delete[] pRoot;
	delete[] pSub;

	pFmp->FileOpen(pFmp->m_CurFileName);
}

void CFtpDlg::OnBtnSave() 
{
	CFileFind* cFinder = new CFileFind();
	if(!cFinder->FindFile(FTP_SETUP_DIR))
	{
		CreateDirectory(FTP_SETUP_DIR, 0);
	}
	cFinder->Close();

	CString strIP, strID, strPW, strRoot, strSub;
	m_editIP.GetWindowText(strIP);
	m_editID.GetWindowText(strID);
	m_editPW.GetWindowText(strPW);
	m_editRoot.GetWindowText(strRoot);
	m_editSub.GetWindowText(strSub);
	
	CFile* cFile = new CFile(FULL_PATH, CFile::modeCreate | CFile::modeWrite);
	CString strData = strIP + "," + strID + "," + strPW + "," + strRoot + "," + strSub + ",";
	cFile->Write(strData, strData.GetLength());
	cFile->Close();
}

void CFtpDlg::OnBtnExit() 
{
	OnOK();
}
