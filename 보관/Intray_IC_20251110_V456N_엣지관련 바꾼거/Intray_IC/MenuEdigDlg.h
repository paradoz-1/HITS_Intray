#if !defined(AFX_MENUEDIGDLG_H__EE6D053D_CB5B_4F01_929C_CA8E7086DD4F__INCLUDED_)
#define AFX_MENUEDIGDLG_H__EE6D053D_CB5B_4F01_929C_CA8E7086DD4F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MenuEdigDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMenuEdigDlg dialog

class CMenuEdigDlg : public CDialog
{
// Construction
public:
	CMenuEdigDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CMenuEdigDlg)
	enum { IDD = IDD_MENUEDIT_DLG };
	int		m_RadioLevel;
	BOOL	m_ChkAccount;
	BOOL	m_ChkAutoRun;
	BOOL	m_ChkAutoStop;
	BOOL	m_ChkDio;
	BOOL	m_ChkDryRun;
	BOOL	m_ChkExit;
	BOOL	m_ChkFileManager;
	BOOL	m_ChkOption;
	BOOL	m_ChkParameter;
	BOOL	m_ChkModeChange;
	int		m_ChangeTime;
	BOOL	m_ChkInletTeach;
	BOOL	m_ChkInletTest;
	BOOL	m_ChkOutletTeach;
	BOOL	m_ChkOutletTest;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMenuEdigDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMenuEdigDlg)
	afx_msg void OnRadioLevel();
	afx_msg void OnRadio5();
	virtual BOOL OnInitDialog();
	afx_msg void OnSave();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MENUEDIGDLG_H__EE6D053D_CB5B_4F01_929C_CA8E7086DD4F__INCLUDED_)
