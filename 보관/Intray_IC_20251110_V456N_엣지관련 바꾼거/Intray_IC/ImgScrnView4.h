// HITSView.h : interface of the CHITSView class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_IMGSCRNVIEW4_H__4426E1E6_37AB_44AE_9A69_F261BA149777__INCLUDED_)
#define AFX_IMGSCRNVIEW4_H__4426E1E6_37AB_44AE_9A69_F261BA149777__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "ChildFrm.h"
#include "Scrn4ChildFrm.h"
class CImgScrnView4 : public CHITSView
{
protected: // create from serialization only
	CImgScrnView4();
	DECLARE_DYNCREATE(CImgScrnView4)

public:
	//{{AFX_DATA(CHITSView)
	enum{ IDD = IDD_HITS_SCRN1 };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

// Attributes
public:
	CScrn4ChildFrame* pChildFrame;
	CHITSDoc* GetDocument();
	virtual void ImageUpdate(BYTE* pImg=NULL);
	void GrayValueDisplay(CPoint p);
    void SetDispImg(BYTE *pImg);
    
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CImgScrnView4)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnInitialUpdate(); // called first time after construct
	//}}AFX_VIRTUAL

// Implementation
public:
	void BgaGraphicDraw();
	void GraphicReset();
	virtual ~CImgScrnView4();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CImgScrnView4)
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in CImgScrnView3.cpp
inline CHITSDoc* CImgScrnView4::GetDocument()
   { return (CHITSDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_IMGSCRNVIEW4_H__4426E1E6_37AB_44AE_9A69_F261BA149777__INCLUDED_)
