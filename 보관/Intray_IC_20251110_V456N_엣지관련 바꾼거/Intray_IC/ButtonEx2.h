#if !defined(AFX_BUTTONEX2_H_380A43E1_BAA6_11D2_A39C_D0233A07DE55__INCLUDED_)
#define AFX_BUTTONEX2_H_380A43E1_BAA6_11D2_A39C_D0233A07DE55__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ButtonEx2.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CBitButton window
#define	DB_HCENTER	0x0001L
#define DB_VCENTER	0x0002L

//HWND h_Motor;

class CButtonEx2 : public CButton
{
// Construction
public:
	CButtonEx2();

// Attributes
public:
BOOL m_bDisabled;
COLORREF OldbtnColor;
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CButtonEx2)
	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	//}}AFX_VIRTUAL

// Implementation
public:
	void SetBtnColor(COLORREF color);
	COLORREF btnColor;
	virtual ~CButtonEx2();

	// Generated message map functions
protected:
	//{{AFX_MSG(CButtonEx2)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	//}}AFX_MSG
	void DrawBitmap(CDC* pDC,CRect rc,UINT nFlags,CBitmap* pBitmap);
	UINT		m_nBorder;

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BUTTONEX2_H__380A43E1_BAA6_11D2_A39C_D0233A07DE55__INCLUDED_)
