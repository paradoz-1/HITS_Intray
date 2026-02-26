#if !defined(AFX_MYEDITEX_H__17804FD2_12A3_438A_83DB_4E4970FD58AB__INCLUDED_)
#define AFX_MYEDITEX_H__17804FD2_12A3_438A_83DB_4E4970FD58AB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MyEditEx.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// MyEditEx window

class MyEditEx : public CEdit
{
// Construction
public:
	MyEditEx();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(MyEditEx)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~MyEditEx();

	// Generated message map functions
protected:
	//{{AFX_MSG(MyEditEx)
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MYEDITEX_H__17804FD2_12A3_438A_83DB_4E4970FD58AB__INCLUDED_)
