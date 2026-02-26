#if !defined(AFX_INSP3_H__0352C088_BAA5_4480_96F5_2442BE0D59A4__INCLUDED_)
#define AFX_INSP3_H__0352C088_BAA5_4480_96F5_2442BE0D59A4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Insp3.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CInsp2 window
#include "InspMain.h"
class CInsp3 : public CInspMain
{
// Construction
public:
	CInsp3();

// Attributes
public:


  void InspProcVis();
  void SetFlagInitial();

// Operations
public:
  int GetOperationMode();
  void SetOperationMode(int mode);
  void Init();
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CInsp3)
	//}}AFX_VIRTUAL

// Implementation
public:
	void SetMask(int Type,bool bIsTeach=false);
	int GetCheckType();
	void SetCheckType(int Type);
	void TimeDelayOk();
	void SignalClear();
	void AutoRunProc();
	void SetError(int InspNo,int CamNo,int ProNo);
	virtual ~CInsp3();

	// Generated message map functions
protected:
	//{{AFX_MSG(CInsp3)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_INSP3_H__0352C088_BAA5_4480_96F5_2442BE0D59A4__INCLUDED_)
