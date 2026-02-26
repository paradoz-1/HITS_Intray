#if !defined(AFX_OUTPITCHADJDLG_H__1C3E8A91_AFC0_4F50_A23A_4D038E8AB425__INCLUDED_)
#define AFX_OUTPITCHADJDLG_H__1C3E8A91_AFC0_4F50_A23A_4D038E8AB425__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// OutPitchAdjDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// COutPitchAdjDlg dialog

class COutPitchAdjDlg : public CDialog
{
// Construction
public:
	bool ChangeYPitch();
	bool ChangeXPitch();
	COutPitchAdjDlg(CWnd* pParent = NULL);   // standard constructor
    int Cam;
// Dialog Data
	//{{AFX_DATA(COutPitchAdjDlg)
	enum { IDD = IDD_OUTPITCH_ADJDLG };
	int		m_OutHorPitch;
	int		m_OutVerPitch;
	int		m_OutXmarkCheckArea;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(COutPitchAdjDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(COutPitchAdjDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnDeltaposOutHorPitchSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposOutVerPitchSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnChangeOutHorPitch();
	afx_msg void OnChangeOutVerPitch();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnClickTeachFinish();
	afx_msg void OnDeltaposXmarkOffsetSpin(NMHDR* pNMHDR, LRESULT* pResult);
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_OUTPITCHADJDLG_H__1C3E8A91_AFC0_4F50_A23A_4D038E8AB425__INCLUDED_)
