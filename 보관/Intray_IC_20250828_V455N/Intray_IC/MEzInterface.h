#if !defined(AFX_EZINTERFACE_H__223CE740_0105_4657_B40C_F11BC6E5E4D8__INCLUDED_)
#define AFX_EZINTERFACE_H__223CE740_0105_4657_B40C_F11BC6E5E4D8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// EzInterface.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CEzInterface window

class CEzInterface : public CWnd
{
// Construction
public:
	CEzInterface();
    unsigned long TestInput;
    int m_bWait;
	int m_nStatus;
	int m_nCardNum;
	int m_nCardNum2;
    long ReadSignal();
    void WriteSignal(long val);
	void InitIOCard();
	void CloseIOCard();
	void Init();
	USHORT LightVal;
	void LightOnOff(int Ch,bool OnOff);

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CEzInterface)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CEzInterface();

	// Generated message map functions
protected:
	//{{AFX_MSG(CEzInterface)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_EZINTERFACE_H__223CE740_0105_4657_B40C_F11BC6E5E4D8__INCLUDED_)
