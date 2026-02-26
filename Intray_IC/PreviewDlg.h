#if !defined(AFX_PREVIEWDLG_H__C3CFB759_3972_4484_B82D_22B580D7BAC4__INCLUDED_)
#define AFX_PREVIEWDLG_H__C3CFB759_3972_4484_B82D_22B580D7BAC4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PreviewDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPreviewDlg dialog

class CPreviewDlg : public CDialog
{
	CString m_image;
    CString m_DefaultImage;//Image가 없을 경우 Load할 이미지.
	HANDLE m_bitmap;
 
// Construction
public:
	void MakeDefaultBmp();
	CPreviewDlg(LPCSTR image, CWnd* pParent = NULL);   // standard constructor
    CWnd* pParentP;
// Dialog Data
	//{{AFX_DATA(CPreviewDlg)
	enum { IDD = IDD_PREVIEWDLG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPreviewDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CPreviewDlg)
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	int UpdateImage();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PREVIEWDLG_H__C3CFB759_3972_4484_B82D_22B580D7BAC4__INCLUDED_)
