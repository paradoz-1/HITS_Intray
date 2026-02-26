#if !defined(AFX_DLGCOMMTEST_H__5819D5D0_E0DD_4214_935A_60DC0CC1AADF__INCLUDED_)
#define AFX_DLGCOMMTEST_H__5819D5D0_E0DD_4214_935A_60DC0CC1AADF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgCommTest.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgCommTest dialog

class CDlgCommTest : public CDialog
{
// Construction
public:
	void AddString(CString str);
	CDlgCommTest(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgCommTest)
	enum { IDD = IDD_DLG_COMM_TEST };
	CEdit	c_strComm;
	CString	m_StrCommData;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgCommTest)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgCommTest)
	afx_msg void OnReset();
	afx_msg void OnButton1();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGCOMMTEST_H__5819D5D0_E0DD_4214_935A_60DC0CC1AADF__INCLUDED_)
