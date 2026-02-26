#if !defined(AFX_OCRINFODLG_H__C65D0B71_5DD2_408C_8750_D3DE9C1CC17F__INCLUDED_)
#define AFX_OCRINFODLG_H__C65D0B71_5DD2_408C_8750_D3DE9C1CC17F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// OCRInfoDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// COCRInfoDlg dialog

class COCRInfoDlg : public CDialog
{
// Construction
public:
	COCRInfoDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(COCRInfoDlg)
	enum { IDD = IDD_DLG_OCR_INFO };
	CSliderCtrl	m_slider;
	int		m_MaxCharHeight;
	int		m_MaxCharWidth;
	int		m_MinCharHeight;
	int		m_MinCharWidth;
	CString	m_TeachChar;
	BOOL	m_chkBlackonWhite;
	BOOL	m_chkWhiteonBlack;
	int		m_charSpace;
	int		m_charThresh;
	int		m_inspLineNum;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(COCRInfoDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(COCRInfoDlg)
	afx_msg void OnClickApply();
	afx_msg void OnClickFinish();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	virtual BOOL OnInitDialog();
	afx_msg void OnDeltaposSpinMinCharWidth(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMinCharHeight(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMaxCharWidth(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMaxCharHeight(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnChkBlackonwhite();
	afx_msg void OnChkWhiteonblack();
	afx_msg void OnClickFmLabelWhiteonblack();
	afx_msg void OnClickFmLabelBlackonwhite();
	afx_msg void OnDeltaposSpinCharSpace(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinInspLineNum(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinInspLineNum2(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnClickDefault();
	afx_msg void OnClickFontSave();
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_OCRINFODLG_H__C65D0B71_5DD2_408C_8750_D3DE9C1CC17F__INCLUDED_)
