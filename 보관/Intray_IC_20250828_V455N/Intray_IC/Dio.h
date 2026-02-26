//{{AFX_INCLUDES()
#include "msflexgrid.h"
//}}AFX_INCLUDES

#if !defined(AFX_DIO_H__AFFCD1D6_9DC7_11D2_B906_444553540000__INCLUDED_)
#define AFX_DIO_H__AFFCD1D6_9DC7_11D2_B906_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// Dio.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// Dio dialog
#include "Label.h"
#include "ButtonEx2.h"

/////////////////////////////////////////////////////////////////////////////
// CDio dialog

class CDio : public CDialog
{
// Construction
public:
	void ScreenCreate();
	bool bInitial;
	int InitialWidth;
	int sx,sy,dx,dy;
	void GridInitial();
	void IoRead();
	void OutP();
    BYTE Inv,Inv1,Inv2,Inv3,Outv,Outv1,Outv2,Outv3;

    bool bDioDescShow;
	CButtonEx2	c_inbut[32];
	CButtonEx2	c_outbut[32];

	CBrush m_brush;
	CDio(CWnd* pParent = NULL);   // standard constructor
	//COLORREF	m_Color;
// Dialog Data
	//{{AFX_DATA(CDio)
	enum { IDD = IDD_DIO_PAN };
	CLabel	c_DioOut2Add;
	CLabel	c_DioIn2Add;
	CMSFlexGrid	m_grid;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDio)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	afx_msg void OnContextMenu(CWnd*, CPoint point);

	// Generated message map functions
	//{{AFX_MSG(CDio)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnDestroy();
	afx_msg void OnDioDesc();
	afx_msg void OnUpdateDioDesc(CCmdUI* pCmdUI);
	afx_msg void OnWindowPosChanged(WINDOWPOS FAR* lpwndpos);
	afx_msg void OnDblClickMsflexgrid1();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnDescShow();
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	afx_msg void OnOutbClick(UINT Id);
	DECLARE_MESSAGE_MAP()
};
//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DIO_H__AFFCD1D6_9DC7_11D2_B906_444553540000__INCLUDED_)
