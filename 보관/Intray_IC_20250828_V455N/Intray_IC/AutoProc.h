#if !defined(AFX_AUTOPROC_H__72F0DED1_2BDE_4BC2_B458_43FB696D4486__INCLUDED_)
#define AFX_AUTOPROC_H__72F0DED1_2BDE_4BC2_B458_43FB696D4486__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// AutoProc.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CAutoProc window

class CAutoProc : public CWnd
{
// Construction
public:
	CAutoProc();
    bool bPreAutoMode;
	bool bFinAutoMode;

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAutoProc)
	//}}AFX_VIRTUAL

// Implementation
public:
	void PrsAutoRunStart();
	void PrsVisionAutoStop();
	bool GetPreAutoMode();
	bool GetFinAutoMode();
	void AutoRunStop();
	void AutoRunStart();

	void PreAutoRunStart();
	void FinAutoRunStart();
	void PreAutoRunStop();
	void FinAutoRunStop();
    void SetInitWindowPos();
	virtual ~CAutoProc();

	// Generated message map functions
protected:
	//{{AFX_MSG(CAutoProc)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_AUTOPROC_H__72F0DED1_2BDE_4BC2_B458_43FB696D4486__INCLUDED_)
