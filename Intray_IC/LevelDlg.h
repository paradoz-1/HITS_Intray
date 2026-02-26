#if !defined(AFX_LEVELDLG_H__491BEF74_C9E0_11D5_9141_0050BF1584EB__INCLUDED_)
#define AFX_LEVELDLG_H__491BEF74_C9E0_11D5_9141_0050BF1584EB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LevelDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CLevelDlg dialog
#include "PassDlg.h"
class CLevelDlg : public CDialog
{
// Construction
public:
	CBitmap m_bmpOk;
	CBitmap m_bmpChangeLevel;
	CLevelDlg(CWnd* pParent = NULL);   // standard constructor
   	bool SetBitmap(UINT ID);
	CBitmap*	m_pBmp;
// Dialog Data
	//{{AFX_DATA(CLevelDlg)
	enum { IDD = IDD_LEVEL_DLG };
	CButton	m_ChangeLevel;
	CButton	m_Ok;
	CLabel	m_Password;
	CLabel	m_LevelSelect;
	int		m_NowLevel;
	CString	m_chPass;
	//}}AFX_DATA
    CPassDlg Passdlg;
	

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLevelDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CLevelDlg)
	afx_msg void OnChangeLevel();
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LEVELDLG_H__491BEF74_C9E0_11D5_9141_0050BF1584EB__INCLUDED_)
