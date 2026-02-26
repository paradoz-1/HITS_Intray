#if !defined(AFX_IOPSTATUS_H__486DEC8C_5E8E_4DB7_879B_8FB769040A12__INCLUDED_)
#define AFX_IOPSTATUS_H__486DEC8C_5E8E_4DB7_879B_8FB769040A12__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// IoPStatus.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CIoPStatus window

class CIoPStatus : public CWnd
{
// Construction
public:
	CIoPStatus();
   
     bool bV1EdgeStatus;
     bool bV2EdgeStatus;
     bool bV3EdgeStatus; 
    
	 bool bV1ResetStatus;
	 bool bV2ResetStatus;

	 bool bV1EndResetStatus;
	 bool bV2EndResetStatus;


	 bool bV2232EdgeStatus;
	 bool bV2SelectiveStatus;


	 bool bFinalDataWrieOk;
	 bool bPreDataWrieOk;

	 // Lot end Ω≈»£
	 bool bLotEndStatus;


// Attributes
public:
   



	
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CIoPStatus)
	//}}AFX_VIRTUAL

// Implementation
public:
	bool bIoReadStatus;
	void GetChkIoInpStatus();
	virtual ~CIoPStatus();

	// Generated message map functions
protected:
	//{{AFX_MSG(CIoPStatus)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_IOPSTATUS_H__486DEC8C_5E8E_4DB7_879B_8FB769040A12__INCLUDED_)
