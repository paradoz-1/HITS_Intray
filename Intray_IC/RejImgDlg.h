#if !defined(AFX_REJIMGDLG_H__1ABCD4C2_717A_43C4_AC2B_C24F9D08362F__INCLUDED_)
#define AFX_REJIMGDLG_H__1ABCD4C2_717A_43C4_AC2B_C24F9D08362F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// RejImgDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CRejImgDlg dialog
#include "PreviewDlg.h"
#include <afxtempl.h>
class CRejImgDlg : public CDialog
{
// Construction
public:
	CRejImgDlg(CWnd* pParent = NULL);   // standard constructor
    int m_hFile;
	
	CString m_imgpath;
	int Update();
    CList<CString, CString> m_image;
	CString m_file;
	FILE *of;
	int findex;
	CRect WRect;
// Dialog Data
	//{{AFX_DATA(CRejImgDlg)
	enum { IDD = IDD_DLG_REJ_IMG };
	CListCtrl	m_ctrlList;
	BOOL	m_ChkImgSave;
	//}}AFX_DATA
    CPreviewDlg* pPreViewDlg;
    void DeletePreviewWindow();
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CRejImgDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CRejImgDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnDestroy();

	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnClickLoglist(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnChkImgSave();
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_REJIMGDLG_H__1ABCD4C2_717A_43C4_AC2B_C24F9D08362F__INCLUDED_)
