#if !defined(AFX_MYLISTBOX_H__ED4FA911_8D8B_42BD_9F1E_435420035BBF__INCLUDED_)
#define AFX_MYLISTBOX_H__ED4FA911_8D8B_42BD_9F1E_435420035BBF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MyListBox.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMyListBox window
class CMyListBox : public CListBox
{
// Construction
public:
	CMyListBox();

// Attributes
public:

// Operations
public:
  bool FindTksuChar(CString str);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMyListBox)
	//}}AFX_VIRTUAL

// Implementation
public:
	//void SetFileMangeerP(CFileManagePage* p);
	virtual ~CMyListBox();
    bool FindSameFileName(CString oldfilename,CString newfilename,int* devnum,int nowdevnum);

	// Generated message map functions
protected:
	//{{AFX_MSG(CMyListBox)
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg HBRUSH CtlColor(CDC* pDC, UINT nCtlColor);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MYLISTBOX_H__ED4FA911_8D8B_42BD_9F1E_435420035BBF__INCLUDED_)
