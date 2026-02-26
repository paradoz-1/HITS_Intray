#if !defined(AFX_ERRORDLG_H__4E9048D4_510B_11D4_BC32_C417907D8919__INCLUDED_)
#define AFX_ERRORDLG_H__4E9048D4_510B_11D4_BC32_C417907D8919__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ErrorDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CErrorDlg dialog
#include "Label.h"
#include "BitButton.h"
//enum ICON {IDB_GOOD,IDB_FAIL,IDB_SYSTEM} ;

class CErrorDlg : public CDialog
{
// Construction
public:
	void NullCheck( CString str);
	CErrorDlg(CWnd* pParent = NULL);   // standard constructor
    CString strMessage;
	CString strMessage1;
	CString strMessage2;

	CString strTitle;
	short IconNum;
// Dialog Data
	//{{AFX_DATA(CErrorDlg)
	enum { IDD = IDD_ERRORDLG };
	CBitButton	c_cancel;
	CLabel	c_StaticError1;
	CBitmapButton	m_ErrorBut;
	CBitButton	c_ok;
	CLabel	c_StaticError;
	//}}AFX_DATA
 

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CErrorDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CErrorDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ERRORDLG_H__4E9048D4_510B_11D4_BC32_C417907D8919__INCLUDED_)
