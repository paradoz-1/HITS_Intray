#if !defined(AFX_DLGCHRT2_H__4C5789E3_5BD1_415D_B9A7_885BDD3C0E7B__INCLUDED_)
#define AFX_DLGCHRT2_H__4C5789E3_5BD1_415D_B9A7_885BDD3C0E7B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgChrt2.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgChrt2 dialog

#include "Label.h"
#include "MyComBoBox.h"
class CDlgChrt2 : public CDialog
{
// Construction
public:
	int OneNight;
	void Reset();
	void SetError(int Col, int Row, int ShutCnt,int type);
	void SetError(int Cnt,int type);
	void ErrReset(int CamNo);
    void SetError(int CamNo,CString strerr);
	~CDlgChrt2();
	void SetChkButDisable(bool bEnable);
	CDlgChrt2(CWnd* pParent = NULL);   // standard constructor
    LOGFONT lf;
	HBRUSH m_hBrush;
	CFont m_font;
	CRect OldChrtRect;
	bool bInit;
// Dialog Data
	//{{AFX_DATA(CDlgChrt2)
	enum { IDD = IDD_DLG_CHART2 };
	//}}AFX_DATA
    int NowShutNum,OldShutNum;
	int NowColNum,OldColNum;
	int NowRowNum,OldRowNum;
	CRect WRect;
    CClickbox m_ClickBox1;//Small Tool 
    
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgChrt2)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgChrt2)
	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnSizing(UINT fwSide, LPRECT pRect);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGCHRT2_H__4C5789E3_5BD1_415D_B9A7_885BDD3C0E7B__INCLUDED_)
