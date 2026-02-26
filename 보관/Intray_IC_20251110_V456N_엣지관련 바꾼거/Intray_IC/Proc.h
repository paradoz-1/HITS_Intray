#if !defined(AFX_PROC_H__035252E2_5BEB_4325_A3B3_68C917189D40__INCLUDED_)
#define AFX_PROC_H__035252E2_5BEB_4325_A3B3_68C917189D40__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Proc.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CProc window

class CProc : public CWnd
{
// Construction
public:
	CProc();
    
				
// Attributes
public:
			
// Operations
public:
				
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CProc)
	//}}AFX_VIRTUAL

// Implementation
public:
	void ImgMemset(BYTE* Img);
	virtual ~CProc();

	// Generated message map functions
protected:
	//{{AFX_MSG(CProc)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROC_H__035252E2_5BEB_4325_A3B3_68C917189D40__INCLUDED_)
