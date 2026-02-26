#if !defined(AFX_FILEWARNDLG_H__B2198D7D_5246_41AE_97C3_60DB0479E809__INCLUDED_)
#define AFX_FILEWARNDLG_H__B2198D7D_5246_41AE_97C3_60DB0479E809__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FileWarnDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFileWarnDlg dialog
#include "Label.h"
class CFileWarnDlg : public CDialog
{
// Construction
public:
	CFileWarnDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CFileWarnDlg)
	enum { IDD = IDD_FILE_WARNING };
	CLabel	m_Static2;
	CLabel	m_Static1;
	//}}AFX_DATA

	CString m_str1,m_str2;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFileWarnDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CFileWarnDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FILEWARNDLG_H__B2198D7D_5246_41AE_97C3_60DB0479E809__INCLUDED_)
