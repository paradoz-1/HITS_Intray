#if !defined(AFX_SYSSTATUS_H__FE3FDB00_BDF7_4624_80EB_31A202FAC43A__INCLUDED_)
#define AFX_SYSSTATUS_H__FE3FDB00_BDF7_4624_80EB_31A202FAC43A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SysStatus.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSysStatus window

class CSysStatus : public CWnd
{
// Construction
public:
	CSysStatus();

// Attributes
public:
   bool bAutoRunStatus;
   bool GetSysOperMode();
   void SetSysOperMode(int mode);
   
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSysStatus)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CSysStatus();

	// Generated message map functions
protected:
	//{{AFX_MSG(CSysStatus)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SYSSTATUS_H__FE3FDB00_BDF7_4624_80EB_31A202FAC43A__INCLUDED_)
