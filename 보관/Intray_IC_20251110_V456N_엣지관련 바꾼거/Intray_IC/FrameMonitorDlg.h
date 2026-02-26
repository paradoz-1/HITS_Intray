#if !defined(AFX_FRAMEMONITORDLG_H__38CB6F13_34D8_11D6_92AD_0050BF49A5A4__INCLUDED_)
#define AFX_FRAMEMONITORDLG_H__38CB6F13_34D8_11D6_92AD_0050BF49A5A4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FrameMonitorDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFrameMonitorDlg dialog

class CFrameMonitorDlg : public CDialog
{
// Construction
	int Cnt;
public:
	void AddMessage(CString str);
	CFrameMonitorDlg(CWnd* pParent = NULL);   // standard constructor
// Dialog Data
	//{{AFX_DATA(CFrameMonitorDlg)
	enum { IDD = IDD_DLG_FRAME_MONITOR };
	CListBox	m_ListFrame;
	BOOL	m_ChkOrgFrame;
	//}}AFX_DATA
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFrameMonitorDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CFrameMonitorDlg)
	afx_msg void OnTimer(UINT nIDEvent);
	virtual BOOL OnInitDialog();
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnButton1();
	afx_msg void OnChkOrgFrame();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FRAMEMONITORDLG_H__38CB6F13_34D8_11D6_92AD_0050BF49A5A4__INCLUDED_)
