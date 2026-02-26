#if !defined(AFX_DEBUGDLG_H__A7650F3A_728A_46BD_9BD5_4F2976EA237A__INCLUDED_)
#define AFX_DEBUGDLG_H__A7650F3A_728A_46BD_9BD5_4F2976EA237A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DebugDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDebugDlg dialog

class CDebugDlg : public CDialog
{
// Construction
public:
	void Trace(CString str);//,long data);
	//void Trace(CString str,double data);
	//void Trace(CString str,char* data);

	CDebugDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDebugDlg)
	enum { IDD = IDD_DEBUG };
	CListBox	m_List1;
	//}}AFX_DATA
    int Cnt;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDebugDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDebugDlg)
	afx_msg void OnButton1();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DEBUGDLG_H__A7650F3A_728A_46BD_9BD5_4F2976EA237A__INCLUDED_)
