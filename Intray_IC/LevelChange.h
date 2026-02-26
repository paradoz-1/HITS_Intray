#if !defined(AFX_LEVELCHANGE_H__2571DFB1_2655_454D_842E_9FFFB7E46778__INCLUDED_)
#define AFX_LEVELCHANGE_H__2571DFB1_2655_454D_842E_9FFFB7E46778__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LevelChange.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CLevelChange dialog

class CLevelChange : public CDialog
{
// Construction
public:
	void Ok();
	CLevelChange(CWnd* pParent = NULL);   // standard constructor
   	bool SetBitmap(UINT ID);
	CBitmap*	m_pBmp;
	//IDC_BUT_LEVELCHANGE
	CBitmap m_bmpAccChange;
	//IDC_BUT_PASSCHANGE
	CBitmap m_bmpPassChange;
	//IDOK
	CBitmap m_bmpOk;

// Dialog Data
	//{{AFX_DATA(CLevelChange)
	enum { IDD = IDD_LEVEL_CHANGE };
	CButton	m_AccChange;
	CButton	m_PassChange;
	CButton	m_Ok;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLevelChange)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CLevelChange)
	afx_msg void OnButLevelchange();
	afx_msg void OnButPasschange();
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	//afx_msg void OnButton1();
	//afx_msg void OnButton2();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LEVELCHANGE_H__2571DFB1_2655_454D_842E_9FFFB7E46778__INCLUDED_)
