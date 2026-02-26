#if !defined(AFX_CALIDLG_H__6D6F6D79_D460_4569_B493_955733603BAE__INCLUDED_)
#define AFX_CALIDLG_H__6D6F6D79_D460_4569_B493_955733603BAE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CaliDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CCaliDlg dialog

class CCaliDlg : public CDialog
{
// Construction
public:
	CCaliDlg(CWnd* pParent = NULL);   // standard constructor
    int Cam;
// Dialog Data
	//{{AFX_DATA(CCaliDlg)
	enum { IDD = IDD_CALI_DLG };
	float	m_Calx;
	float	m_Caly;
	float	m_DotMaxSize;
	float	m_DotMinSize;
	float	m_DotPitchX;
	float	m_DotPitchY;
	int		m_DotType;
	float	m_FOVHeight;
	float	m_FOVWidth;
	int		m_ResHeight;
	int		m_ResWidth;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCaliDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CCaliDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnCalibration();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CALIDLG_H__6D6F6D79_D460_4569_B493_955733603BAE__INCLUDED_)
