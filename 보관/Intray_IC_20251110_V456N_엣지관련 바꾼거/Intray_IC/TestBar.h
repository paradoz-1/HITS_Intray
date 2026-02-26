#if !defined(AFX_TETSBAR_H__298199B1_F017_4C5D_B9BE_5DEDBFC595BC__INCLUDED_)
#define AFX_TETSBAR_H__298199B1_F017_4C5D_B9BE_5DEDBFC595BC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TestBar.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTestBar dialog


class CTestBar : public CDialog
{
// Construction
public:
	void OutletStart(void);
	void InletStart(void);
	CTestBar(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CTestBar)
	enum { IDD = IDD_TEST_BAR };
	BOOL	m_ChkBlack;
	BOOL	m_ChkWhite;
	int		m_ValueOfBlack;
	int		m_ValueOfWhite;
	int		m_GValueOfBlack;
	int		m_GValueOfWhite;
	int		m_DeviceValue;
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTestBar)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CTestBar)
    afx_msg void OnChkBlack();
	afx_msg void OnChkWhite();
	afx_msg void OnTimer(UINT nIDEvent);
	virtual BOOL OnInitDialog();
	afx_msg void OnOutletStart();
	afx_msg void OnInletStart();
	afx_msg void OnChangeEdit1ValueOfBlack();
	afx_msg void OnChangeEdit2ValueOfWhite();
	afx_msg void OnChangeEdit1GvalueOfBlack();
	afx_msg void OnChangeEdit2GvalueOfWhite2();
	afx_msg void OnClickButton();
	afx_msg void OnDeviceChange();
	afx_msg void OnSendComm();
	afx_msg void OnInletStripStart();
	afx_msg void OnOutletStripStart();
	afx_msg void OnReceiveComm();
	afx_msg void OnRs232SendSignal();
	afx_msg void OnDelRej();
	afx_msg void OnInletStripReset();
	afx_msg void OnOutletStripReset();
	afx_msg void OnInletStripTestStart();
	afx_msg void OnBtnServer();
	afx_msg void OnButtonTest();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TETSBAR_H__298199B1_F017_4C5D_B9BE_5DEDBFC595BC__INCLUDED_)
