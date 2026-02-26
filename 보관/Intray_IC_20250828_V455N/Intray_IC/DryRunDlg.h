//{{AFX_INCLUDES()
//}}AFX_INCLUDES
#if !defined(AFX_DRYRUNDLG_H__8C00F16D_FDFB_4A1E_8C51_BAFF4106E6C1__INCLUDED_)
#define AFX_DRYRUNDLG_H__8C00F16D_FDFB_4A1E_8C51_BAFF4106E6C1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DryRunDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDryRunDlg dialog

class CDryRunDlg : public CDialog
{
// Construction
public:
	CDryRunDlg(CWnd* pParent = NULL);   // standard constructor

    int OutDryRejCnt;
	int InDryRejCnt;
	CRect m_rect;
	bool bOutDryRun;
	bool bInDryRun;
	int OutDryOption;
	int InDryOption;

// Dialog Data
	//{{AFX_DATA(CDryRunDlg)
	enum { IDD = IDD_DRYRUN_DLG };
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDryRunDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDryRunDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DRYRUNDLG_H__8C00F16D_FDFB_4A1E_8C51_BAFF4106E6C1__INCLUDED_)
