// Scrn1ChildFrm.h : interface of the CChildFrame class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_SCRN4CHILDFRM_H__D4DB36D3_011C_4A45_B3A4_B8B855AB9AEA__INCLUDED_)
#define AFX_SCRN4CHILDFRM_H__D4DB36D3_011C_4A45_B3A4_B8B855AB9AEA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class CScrn4ChildFrame : public CChildFrame
{
	DECLARE_DYNCREATE(CScrn4ChildFrame)
public:
	CScrn4ChildFrame();
// Attributes
public:
   void StatusBarCreate(CString strfirstname, CString strsecname);
    LOGFONT lf;
	CFont m_font;
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CScrn4ChildFrame)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

// Implementation
public:
	void SetCurrentImg(BYTE* dstImg,BYTE* srcImg);
	void ZoomState(int state);
	void ContextMenu();
	void TitleDisplay(CString str);
	virtual ~CScrn4ChildFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

// Generated message map functions
protected:
	//{{AFX_MSG(CScrn4ChildFrame)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnImgOpen();
	afx_msg void OnImgSave();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SCRN4CHILDFRM_H__D4DB36D3_011C_4A45_B3A4_B8B855AB9AEA__INCLUDED_)
