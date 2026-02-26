// ChildFrm.h : interface of the CChildFrame class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_CHILDFRM_H__D4DB36D3_011C_4A45_B3A4_B8B855AB9AEA__INCLUDED_)
#define AFX_CHILDFRM_H__D4DB36D3_011C_4A45_B3A4_B8B855AB9AEA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "InfoBar.h"
#include "Easy.h"
#include "RejImgDlg.h"
class CChildFrame : public CMDIChildWnd
{
	DECLARE_DYNCREATE(CChildFrame)
public:
	CChildFrame();
    CStatusBar  m_wndStatusBar;
    CString strTitle;
	CInfoBar	m_InfoBar;
    CString strInfo;
	virtual void ContextMenu();
	virtual void ZoomState(int state);
	void TitleDisplay(CString str);
	short FindFileType(char *fn);
	void LoadImage(char* fname,int cam);
	void SaveImge(char* fname,int cam);

	bool ImgSizeCompare(int cam,CSize size);
    CRejImgDlg* pRejImgDlg;
    EImageBW8 m_ImageSrc;
	int ImgIndex;
	int ImgSelecting;
	int PrsImgIndex;
	CStatic *pStatic;
	bool bInit;

// Attributes
public:
void MessageDisplay(CRect r, CString msg, COLORREF colText);

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CChildFrame)
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	//}}AFX_VIRTUAL

// Implementation
public:
	void SetText();
	void StatusBarCreate(CString strfirstname,CString strsecname);
	
	
	virtual ~CChildFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

// Generated message map functions
protected:
	//{{AFX_MSG(CChildFrame)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnNcPaint();
	afx_msg BOOL OnNcActivate(BOOL bActive);
	afx_msg void OnWindowPosChanging(WINDOWPOS FAR* lpwndpos);
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnDebugWindow();
	afx_msg void OnErrMsg();
	afx_msg void OnTroubleShoot();
	afx_msg void OnFrameDlg();
	afx_msg void OnAutoteachWindow();
	afx_msg void OnMarkResultChart();
	afx_msg void OnMarkRefImage();
	afx_msg void OnProductionWindow();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CHILDFRM_H__D4DB36D3_011C_4A45_B3A4_B8B855AB9AEA__INCLUDED_)
