// FTPSetDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "HITS.h"
#include "FTPSetDlg.h"
#include "afxdialogex.h"


// CFTPSetDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CFTPSetDlg, CDialogEx)

CFTPSetDlg::CFTPSetDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CFTPSetDlg::IDD, pParent)
{

}

CFTPSetDlg::~CFTPSetDlg()
{
}

void CFTPSetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFTPSetDlg)
	DDX_Check(pDX, IDC_USE_FTP, m_bUseFtp);
	DDX_Text(pDX, IDC_EDIT_IP, m_strIP);
	DDX_Text(pDX, IDC_EDIT_PASS, m_strPass);
	DDX_Text(pDX, IDC_EDIT_PATH, m_strPath);
	DDX_Text(pDX, IDC_EDIT_USER, m_strUser);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFTPSetDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_FTP_OPEN, &CFTPSetDlg::OnBnClickedBtnFtpOpen)
	ON_BN_CLICKED(IDC_BTN_FTP_PATH, &CFTPSetDlg::OnBnClickedBtnFtpPath)
	ON_BN_CLICKED(IDC_BTN_SAVE_FTP, &CFTPSetDlg::OnBnClickedBtnSaveFtp)
END_MESSAGE_MAP()


// CFTPSetDlg 메시지 처리기입니다.


void CFTPSetDlg::OnBnClickedBtnFtpOpen()
{
	if(pFrame1->OpenFtpServer())
	{
		AfxMessageBox("FTP Server Open Success!");
	}
	else
		AfxMessageBox("FTP Server Open Fail!");
}


void CFTPSetDlg::OnBnClickedBtnFtpPath()
{
	CString str ="";
	CString strOpenDir = "st.txt";
	//char fname[255];
	char  szFilter[] ="Files (*.ini)|*.ini|Id Files (*.dat)|*.dat|Bmp Files (*.bmp)|*.bmp|All Files (*.*)|*.*||";
	CFileDialog dlg(TRUE,"",strOpenDir,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);

	//	dlg.m_ofn.lpstrInitialDir = strOpenDir.GetBuffer(256);

	if( dlg.DoModal() == IDOK )
	{		
	}
}


void CFTPSetDlg::OnBnClickedBtnSaveFtp()
{
	UpdateData(TRUE);
	theApp.MarkPkg.bUseFTP = m_bUseFtp;
	theApp.MarkPkg.strIP = m_strIP;
	theApp.MarkPkg.strUser = m_strUser;
	theApp.MarkPkg.strPass = m_strPass;
	theApp.MarkPkg.strPath = m_strPath;

	CString filepath_Ftp;
	filepath_Ftp = "C:\\Hitvwork\\MData\\FTP_Config.ini";
	pFrame1->FileManager.UserWriteProfileString_Ftp( filepath_Ftp );

	if( theApp.MarkPkg.bUseFTP == TRUE )
	{
		pFrame1->SysDialogBar.m_UseFtp.ShowWindow(TRUE);
		pFrame1->SysDialogBar.m_NotUseFtp.ShowWindow(FALSE);
	}
	else
	{
		pFrame1->SysDialogBar.m_NotUseFtp.ShowWindow(TRUE);
		pFrame1->SysDialogBar.m_UseFtp.ShowWindow(FALSE);
	}
}


BOOL CFTPSetDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	m_bUseFtp = theApp.MarkPkg.bUseFTP;
	m_strIP = theApp.MarkPkg.strIP;
	m_strUser = theApp.MarkPkg.strUser;
	m_strPass = theApp.MarkPkg.strPass;
	m_strPath = theApp.MarkPkg.strPath;
	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
