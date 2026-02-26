#if !defined(AFX_WRIDATAANALIZEPROC_H__45D2C08E_4CDA_4065_9937_1AED9350B0A3__INCLUDED_)
#define AFX_WRIDATAANALIZEPROC_H__45D2C08E_4CDA_4065_9937_1AED9350B0A3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// WriDataAnalizeProc.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CWriDataAnalizeProc window
#define MAXPORT 5
class CWriDataAnalizeProc : public CWnd
{
// Construction
public:
	CWriDataAnalizeProc();
    void Reset(int ComPort);
	bool bPortAccess[MAXPORT];
	bool Interface_Buffer[MAXSHUTNUM][10][20];
// Attributes
public:
    
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWriDataAnalizeProc)
	//}}AFX_VIRTUAL

// Implementation
public:
	void TransmitDeviceData(int cnt,char* ch,int port);
	void TransmitData();

	void Init();
	virtual ~CWriDataAnalizeProc();

	// Generated message map functions
protected:
	//{{AFX_MSG(CWriDataAnalizeProc)
	afx_msg void OnTimer(UINT nIDEvent);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WRIDATAANALIZEPROC_H__45D2C08E_4CDA_4065_9937_1AED9350B0A3__INCLUDED_)
