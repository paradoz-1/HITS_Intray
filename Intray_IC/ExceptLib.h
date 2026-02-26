#if !defined(AFX_EXCEPTLIB_H__B23E0B13_10FD_11D5_ABA5_000000000000__INCLUDED_)
#define AFX_EXCEPTLIB_H__B23E0B13_10FD_11D5_ABA5_000000000000__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ExceptLib.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CExceptLib window

class CExceptLib : public CWnd
{
// Construction
public:
	CExceptLib();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CExceptLib)
	//}}AFX_VIRTUAL

// Implementation
public:
	void SetAdjustArray(int s);
	float GetScreenScale(int scrnx,int scrny);
	void ImageBufferOverflowChk(box *b,int bMark);
	CRect GetRealRectPosition(CRect r, float scale,int xscrlpos,int yscrlpos);
	void TeachBoxProperPosChk(CRect* rect,float scale);
	void SetOverTeachBox(CRect * rect,float scale);
	bool GetMaxIoFile(int i);
	bool GetOverImagePos(box b,int Width,int Height);
	bool bZoomIn;
	int xscrlpos;
	int yscrlpos;
	CPoint LogicPoint;
	CPoint RealPoint;
	void GetCurrentRangeVal(int* xrange,int* yrange);
	int GetHScrlPos(int p,float scale,int Width);
	int GetVScrlPos(int p, float scale,int Hegiht);

	CPoint GetRealPosition(CPoint curPoint,float scale,int xscrlpos,int yscrlpos);
	box GetRealBoxPosition(box* curbox, float scale,int xscrlpos,int yscrlpos);
	bool GetOverPosition(CPoint point,float scale,int xscrlpos,int yscrlpos);
	bool GetOverPosition(CRect* rect,float scale,int xscrlpos,int yscrlpos);
    bool GetOverTeachPosition(CRect* rect,float scale,int xscrlpos,int yscrlpos);
	int XScrlRange;
	int YScrlRange;
	void SetCurrentRangeVal(int xrange,int yrange);
	
	void HScrollRangeChk(int* ScrlPos);
	void VScrollRangeChk(int* ScrlPos);
	int WIDTH,HEIGHT;
	virtual ~CExceptLib();

	// Generated message map functions
protected:
	//{{AFX_MSG(CExceptLib)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_EXCEPTLIB_H__B23E0B13_10FD_11D5_ABA5_000000000000__INCLUDED_)
