#if !defined(AFX_BALLPARACTRL_H__59A64FB3_A327_11D5_90EA_0050BF1584EB__INCLUDED_)
#define AFX_BALLPARACTRL_H__59A64FB3_A327_11D5_90EA_0050BF1584EB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// BallParaCtrl2.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CBallParaCtrl window
#include "Gendif.h"
class CBallParaCtrl : public CWnd
{
// Construction
public:
	CBallParaCtrl();

// Attributes
public:

 void InvalidateCtrl(CDC* pDC);
 void DataOverfloaCheck();
  CRect UnitRect[MAXSHUTNUM][BALL_NO][BALL_NO];
  int CamNo,InspNo;
  bool ToolArrayMap;
// Operations
   public:
   int DrawType;
   int BallColCnt;
   int BallRowCnt;
   int UnitColCnt;
   int UnitRowCnt;
   int ShutCnt;
   CRect BWRect[BALL_NO][BALL_NO];
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBallParaCtrl)
	virtual BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext = NULL);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CBallParaCtrl();

	// Generated message map functions
protected:
	//{{AFX_MSG(CBallParaCtrl)
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BALLPARACTRL_H__59A64FB3_A327_11D5_90EA_0050BF1584EB__INCLUDED_)
