#if !defined(AFX_PRSPROC_H__32F15F5E_A7DD_4E7E_8F49_7A408364D21B__INCLUDED_)
#define AFX_PRSPROC_H__32F15F5E_A7DD_4E7E_8F49_7A408364D21B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PrsProc.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPrsProc window
#include "Proc.h"
class CPrsProc : public CProc
{
// Construction
public:
	CPrsProc();

// Attributes
public:
  void ImageTransfer(int CamNo,int ProNo,int Width, int Height, BYTE *Img);
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPrsProc)
	//}}AFX_VIRTUAL

// Implementation
public:
	void Init();
	virtual ~CPrsProc();

	// Generated message map functions
protected:
	//{{AFX_MSG(CPrsProc)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PRSPROC_H__32F15F5E_A7DD_4E7E_8F49_7A408364D21B__INCLUDED_)
