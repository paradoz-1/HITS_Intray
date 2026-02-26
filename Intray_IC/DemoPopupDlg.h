#if !defined(AFX_DEMOPOPUPDLG_H__9440E323_3748_4C18_B46F_964D12E0DB05__INCLUDED_)
#define AFX_DEMOPOPUPDLG_H__9440E323_3748_4C18_B46F_964D12E0DB05__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DemoPopupDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDemoPopupDlg dialog

// class CDemoPopupDlg : public CDialog // original
class CDemoPopupDlg : public CAniDialog // now
{
// Construction
public:
	void DrawText(CDC *pDC);
	void InitBGRect();
	CDemoPopupDlg(CPoint pt, CWnd* pParent = NULL);   // standard constructor
	CDC memDC;
	void CloseDialog(WORD wStyle);
// Dialog Data
	//{{AFX_DATA(CDemoPopupDlg)
	enum { IDD = IDD_DEMO_DIALOG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDemoPopupDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDemoPopupDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnButtonEnd();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DEMOPOPUPDLG_H__9440E323_3748_4C18_B46F_964D12E0DB05__INCLUDED_)
