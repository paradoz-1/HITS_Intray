#if !defined(AFX_CHRTCREATE_H__1A9D241E_C069_41B5_9087_A3406FE29A94__INCLUDED_)
#define AFX_CHRTCREATE_H__1A9D241E_C069_41B5_9087_A3406FE29A94__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ChrtCreate.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CChrtCreate window
#include "DlgChrt1.h"
#include "DlgChrt2.h"
class CChrtCreate : public CWnd
{
// Construction
public:
	CChrtCreate();

// Attributes
public:
   CDlgChrt1 DlgChart1;
   CDlgChrt2 DlgChart2;
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CChrtCreate)
	//}}AFX_VIRTUAL

// Implementation
public:
	void SetError(int Cam,int InspCnt,int col,int row, int Error);
	void ScreenCreate();
	void Reset(int Cam);
	virtual ~CChrtCreate();

	// Generated message map functions
protected:
	//{{AFX_MSG(CChrtCreate)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CHRTCREATE_H__1A9D241E_C069_41B5_9087_A3406FE29A94__INCLUDED_)
