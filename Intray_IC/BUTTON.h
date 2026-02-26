#if !defined(AFX_BUTTON_H__2822A5ED_27CE_11D4_B0BD_B2DBF7F5F183__INCLUDED_)
#define AFX_BUTTON_H__2822A5ED_27CE_11D4_B0BD_B2DBF7F5F183__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// BUTTON.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// BUTTON window

class BUTTON2 : public CButton
{
// Construction
public:
	//BUTTON2();
	bool bX,bY;
	int my;
	int count;
	int row;
	int col;

	int kind;
    int Cam;
	static int COUNT;

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(BUTTON)	
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~BUTTON2();

	// Generated message map functions
protected:
	//{{AFX_MSG(BUTTON)
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BUTTON_H__2822A5ED_27CE_11D4_B0BD_B2DBF7F5F183__INCLUDED_)
