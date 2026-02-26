#if !defined(AFX_FTPDLG_H__E1AF5944_A6F1_4BF4_A33C_9F2AD317699E__INCLUDED_)
#define AFX_FTPDLG_H__E1AF5944_A6F1_4BF4_A33C_9F2AD317699E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FtpDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFtpDlg dialog

class CFtpDlg : public CDialog
{
// Construction
public:
	CFtpDlg(CWnd* pParent = NULL);   // standard constructor
	static CFtpDlg* GetPtr() { return m_pThis; }
// Dialog Data
	//{{AFX_DATA(CFtpDlg)
	enum { IDD = IDD_DLG_FTP };
	CEdit	m_editSub;
	CEdit	m_editRoot;
	CEdit	m_editID;
	CEdit	m_editPW;
	CIPAddressCtrl	m_editIP;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFtpDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	static CFtpDlg* m_pThis;
	// Generated message map functions
	//{{AFX_MSG(CFtpDlg)
	afx_msg void OnBtnReload();
	afx_msg void OnBtnSave();
	afx_msg void OnBtnExit();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FTPDLG_H__E1AF5944_A6F1_4BF4_A33C_9F2AD317699E__INCLUDED_)
