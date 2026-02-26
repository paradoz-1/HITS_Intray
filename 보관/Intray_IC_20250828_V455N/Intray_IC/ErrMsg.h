#if !defined(AFX_ERRMSG_H__DFC5BE23_AB80_412B_9A40_8FDE0A222878__INCLUDED_)
#define AFX_ERRMSG_H__DFC5BE23_AB80_412B_9A40_8FDE0A222878__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ErrMsg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CErrMsg dialog
#define MAXERR_NUM  100


class CErrMsg : public CDialog
{
// Construction
public:
	void ClearFinalMsg(void);
	void ClearPreMsg(void);
	void FindCarReturn(CString str);
	void Update();
	void SetError(int err);
	void LoadFile();
	void SaveFile();
	void Init();
	void AddMessage(CString strmsg,int Err);
	CErrMsg(CWnd* pParent = NULL);   // standard constructor
	int ErrIndex;
	int Cnt;
	bool bInitial;
	bool bResizing; CRect WRect;
   // Dialog Data
	//{{AFX_DATA(CErrMsg)
	enum { IDD = IDD_ERR_MSG };
	CListBox	m_MsgPreList;
	CEdit	c_ErrShoot;
	CEdit	c_ErrName;
	CEdit	c_ErrCaution;
	CListBox	m_MsgList;
	CString	m_strErrCaution;
	CString	m_strErrName;
	CString	m_strErrNum;
	CString	m_strErrShoot;
	BOOL	m_ChkTShoot;
	CButton m_PartialClear;
	CButton m_OCRClear;
	CButton m_OCRReCheck;
	CLabel m_LbFontType;
	//}}AFX_DATA



// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CErrMsg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CErrMsg)
	afx_msg void OnMoveFirst();
	afx_msg void OnMovePre();
	afx_msg void OnMoveNext();
	afx_msg void OnMoveEnd();
	afx_msg void OnSave();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual BOOL OnInitDialog();
	afx_msg void OnSizing(UINT fwSide, LPRECT pRect);
	afx_msg void OnDestroy();
	afx_msg void OnChkTshoot();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnClear();
	afx_msg void OnPreclear();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedPreclear2();
	afx_msg void OnBnClickedPreclear3();
	afx_msg void OnBnClickedPartialClear();
	afx_msg void OnBnClickedOcrClear();
	afx_msg void OnBnClickedOcrRecheck();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ERRMSG_H__DFC5BE23_AB80_412B_9A40_8FDE0A222878__INCLUDED_)
