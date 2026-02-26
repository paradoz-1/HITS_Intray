#if !defined(AFX_GRAPHIC_H__AAEEE5EA_6219_4629_BD7C_13197CA1514D__INCLUDED_)
#define AFX_GRAPHIC_H__AAEEE5EA_6219_4629_BD7C_13197CA1514D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Graphic.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CGraphic window

class CGraphic : public CWnd
{
// Construction
public:
	CGraphic();

// Attributes
public:
    bool bBallExist[BALL_NO][BALL_NO];
// Operations
public:
    int BallCol,BallRow; 
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGraphic)
	//}}AFX_VIRTUAL

// Implementation
public:
	void FindPtInRect(CPoint p);
	void SetColandRowNumber(int Col,int Row);
	void Draw(CDC* pDC,int hs,int vs,float scale);
	void Init();
	CRect BallR[BALL_NO][BALL_NO];
	virtual ~CGraphic();

	// Generated message map functions
protected:
	//{{AFX_MSG(CGraphic)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_GRAPHIC_H__AAEEE5EA_6219_4629_BD7C_13197CA1514D__INCLUDED_)
