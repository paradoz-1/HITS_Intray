#if !defined(AFX_THREADCTRL_H__68818928_A65F_11D3_92BA_DBAD16B829C1__INCLUDED_)
#define AFX_THREADCTRL_H__68818928_A65F_11D3_92BA_DBAD16B829C1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ThreadCtrl.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CThreadCtrl window

class CThreadCtrl : public CWnd
{
// Construction
public:
	CThreadCtrl();
// Attributes
public:
void InvalidateCtrl();
// Operations
public:
	CDC      m_MemDC;
	CBitmap  m_Bitmap;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CThreadCtrl)
	public:
	virtual BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext = NULL);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CThreadCtrl();

	// Generated message map functions
protected:
	//{{AFX_MSG(CThreadCtrl)
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_THREADCTRL_H__68818928_A65F_11D3_92BA_DBAD16B829C1__INCLUDED_)
