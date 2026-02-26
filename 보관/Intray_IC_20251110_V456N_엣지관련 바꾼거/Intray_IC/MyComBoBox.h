#if !defined(AFX_MYCOMBOBOX_H__8BE06BD1_446C_4F35_91F6_ADCD481A8534__INCLUDED_)
#define AFX_MYCOMBOBOX_H__8BE06BD1_446C_4F35_91F6_ADCD481A8534__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MyComBoBox.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMyComBoBox window

class CMyComBoBox : public CComboBox
{
// Construction
public:
	CMyComBoBox();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMyComBoBox)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMyComBoBox();

	// Generated message map functions
protected:
	//{{AFX_MSG(CMyComBoBox)
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MYCOMBOBOX_H__8BE06BD1_446C_4F35_91F6_ADCD481A8534__INCLUDED_)
