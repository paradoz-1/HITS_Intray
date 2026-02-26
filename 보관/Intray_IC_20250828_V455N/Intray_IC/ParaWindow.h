#if !defined(AFX_PARAWINDOW_H__2498B53C_DB0B_4E9B_A2C2_63C8F6D05B65__INCLUDED_)
#define AFX_PARAWINDOW_H__2498B53C_DB0B_4E9B_A2C2_63C8F6D05B65__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ParaWindow.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CParaWindow dialog

#include "CommonPara.h"
#include "MarkEdgePara.h"
#include "MarkTeachPara.h"

class CParaWindow : public CDialog
{
// Construction
public:
	CParaWindow(CWnd* pParent = NULL);   // standard constructor
// Dialog Data
	//{{AFX_DATA(CParaWindow)
	enum { IDD = IDD_PARA_WINDOW };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA
    CCommonPara* pCommonParaDlg;
	CMarkEdgePara* pMarkEdgeParaDlg;
	CMarkTeachPara* pMarkTeachParaDlg;
    //CInOcrPara* pInOCrParaDlg;

	
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CParaWindow)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CParaWindow)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnClickInletParaWindow();
	afx_msg void OnClickMarkParaWindow();
	afx_msg void OnClickClose();
	afx_msg void OnClickCommParaWindow();
	afx_msg void OnClickOcrParaWindow();
	afx_msg void OnClickMarkEdgeParaWindow(); //20200722 JW
	afx_msg void OnClickMarkTeachParaWindow(); //20200722 JW
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PARAWINDOW_H__2498B53C_DB0B_4E9B_A2C2_63C8F6D05B65__INCLUDED_)
