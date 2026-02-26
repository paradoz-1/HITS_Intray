#if !defined(AFX_SYSDIALOGBAR_H__6FF35A39_A97D_46C7_AEC6_221321D2FA3E__INCLUDED_)
#define AFX_SYSDIALOGBAR_H__6FF35A39_A97D_46C7_AEC6_221321D2FA3E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SysDialogBar.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSysDialogBar dialog
#include "Label.h"
#include "MyComBoBox.h"
#include "ButtonEx2.h"
class CSysDialogBar : public CDialog
{
// Construction
public:
	void SetCurrentFileNum(int Num);
	void SetCurrentFileName(CString strf);
	~CSysDialogBar();
	CSysDialogBar(CWnd* pParent = NULL);   // standard constructor
	HBRUSH		m_hBrush;

// Dialog Data
	//{{AFX_DATA(CSysDialogBar)
	enum { IDD = CG_IDD_SYSDIALOGBAR };
	CButtonEx2	c_Comm;
	CLabel	c_accesslevel;
	CLabel	c_staticjobname;
	CLabel	c_JobNum;
	CMyComBoBox	m_ComboLevel;
	CLabel	c_jobFile;
	CStatic m_UseFtp;
	CStatic m_NotUseFtp;
	//}}AFX_DATA
    LOGFONT lf;
	CFont m_font;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSysDialogBar)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CSysDialogBar)
	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SYSDIALOGBAR_H__6FF35A39_A97D_46C7_AEC6_221321D2FA3E__INCLUDED_)
