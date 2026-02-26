#if !defined(AFX_RECDATAANALIZEPROC_H__45D2C08E_4CDA_4065_9937_1AED9350B0A3__INCLUDED_)
#define AFX_RECDATAANALIZEPROC_H__45D2C08E_4CDA_4065_9937_1AED9350B0A3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// RecDataAnalizeProc.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CRecDataAnalizeProc window
#define MAXPORT 5
class CRecDataAnalizeProc : public CWnd
{
// Construction
public:
	int ReadIndex;
	CRecDataAnalizeProc();
    void PrsInfoDataReceieve();
    void OtherFrameRecieve();
    void DeviceNumReceive();
	void Rs232cReading();
	CString GetDay();
    void Reset(int ComPort);

	bool bPortAccess[1000];
	bool bPrsInfoWaiting;
	bool bPrsInfoWaiting2;
	char PrsInfoData[1000];
	int PrsInDataReadCnt;
	int PrsInfoFinalCnt;
	bool bDeviceRecStarting;
	bool bWaitACK;
	
// Attributes
public:
    
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CRecDataAnalizeProc)
	//}}AFX_VIRTUAL

// Implementation
public:
	bool PrsVisionConfirm();
	void Init();
	virtual ~CRecDataAnalizeProc();

	// Generated message map functions
protected:
	//{{AFX_MSG(CRecDataAnalizeProc)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_RECDATAANALIZEPROC_H__45D2C08E_4CDA_4065_9937_1AED9350B0A3__INCLUDED_)
