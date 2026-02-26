#if !defined(AFX_INSP4_H__0352C088_BAA5_4480_96F5_2442BE0D59A4__INCLUDED_)
#define AFX_INSP4_H__0352C088_BAA5_4480_96F5_2442BE0D59A4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Insp4.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CInsp4 window
#include "InspMain.h"
class CInsp4 : public CInspMain
{
// Construction
public:
	CInsp4();

// Attributes
public:
 
  void InspProcVis();
  void SetFlagInitial();
  void SetMask(bool bIsTeach=false);

// Operations
public:
  int GetOperationMode();
  void SetOperationMode(int mode);
  void Init();
// Operations
public:
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CInsp4)
	//}}AFX_VIRTUAL

// Implementation
public:
	int GetCheckType();
	void TimeDelayOk();
	void SetCheckType(int Type);
	void SignalClear();
	void AutoRunProc();
	virtual ~CInsp4();

	// Generated message map functions
protected:
	//{{AFX_MSG(CInsp4)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_INSP2_H__0352C088_BAA5_4480_96F5_2442BE0D59A4__INCLUDED_)
