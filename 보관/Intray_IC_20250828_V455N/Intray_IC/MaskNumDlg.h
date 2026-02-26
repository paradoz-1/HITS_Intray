#if !defined(AFX_MASKNUMDLG_H__35E534EC_FF76_47F4_97AA_08F9D0ED4632__INCLUDED_)
#define AFX_MASKNUMDLG_H__35E534EC_FF76_47F4_97AA_08F9D0ED4632__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MaskNumDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMaskNumDlg dialog

class CMaskNumDlg : public CDialog
{
// Construction
public:
	void MaskDataInit();
	CMaskNumDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CMaskNumDlg)
	enum { IDD = IDD_MASKNUM_DLG };
	CLabel	c_masknum;
	//}}AFX_DATA
    int Masknum;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMaskNumDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMaskNumDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnClickOk();
	afx_msg void OnDeltaposMasknumSpin(NMHDR* pNMHDR, LRESULT* pResult);
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MASKNUMDLG_H__35E534EC_FF76_47F4_97AA_08F9D0ED4632__INCLUDED_)
