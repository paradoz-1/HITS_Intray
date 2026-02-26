#if !defined(AFX_TIMEDEFPROC_H__E84C7CBE_03B4_4C20_9E8F_92317D6D3652__INCLUDED_)
#define AFX_TIMEDEFPROC_H__E84C7CBE_03B4_4C20_9E8F_92317D6D3652__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TimeDefProc.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTimeDefProc window

class CTimeDefProc : public CWnd
{
// Construction
public:
	CTimeDefProc();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTimeDefProc)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CTimeDefProc();

	// Generated message map functions
protected:
	//{{AFX_MSG(CTimeDefProc)
	afx_msg void OnTimer(UINT nIDEvent);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TIMEDEFPROC_H__E84C7CBE_03B4_4C20_9E8F_92317D6D3652__INCLUDED_)
