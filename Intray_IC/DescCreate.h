#if !defined(AFX_DESCCREATE_H__675FA6BD_DC25_466E_AC70_89BD50D56A4E__INCLUDED_)
#define AFX_DESCCREATE_H__675FA6BD_DC25_466E_AC70_89BD50D56A4E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DescCreate.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDescCreate window
#include "DescDlg.h"
//#include "DescDlg2.h"
class CDescCreate : public CWnd
{
// Construction
public:
	CDescCreate();

// Attributes
public:
  CDescDlg DlgDesc1;
//  CDescDlg2 DlgDesc2;

  //0 : Big  1 : Small
  




// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDescCreate)
	//}}AFX_VIRTUAL

// Implementation
public:
	
    void ScreenCreate();
	virtual ~CDescCreate();

	// Generated message map functions
protected:
	//{{AFX_MSG(CDescCreate)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DESCCREATE_H__675FA6BD_DC25_466E_AC70_89BD50D56A4E__INCLUDED_)
