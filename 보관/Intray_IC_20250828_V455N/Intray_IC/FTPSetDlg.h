#pragma once


// CFTPSetDlg 대화 상자입니다.

class CFTPSetDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CFTPSetDlg)

public:
	CFTPSetDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CFTPSetDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DLG_FTP_SET };
	BOOL	m_bUseFtp;
	CString	m_strIP;
	CString	m_strPass;
	CString	m_strPath;
	CString	m_strUser;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedBtnFtpOpen();
	afx_msg void OnBnClickedBtnFtpPath();
	afx_msg void OnBnClickedBtnSaveFtp();
	virtual BOOL OnInitDialog();
};
