#if !defined(AFX_PIXEL_H__691DE34E_CA26_11D2_8A20_444553540000__INCLUDED_)
#define AFX_PIXEL_H__691DE34E_CA26_11D2_8A20_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// Pixel.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// Pixel view
#define     B_Grpt(X,Y)			Cam0Img[(Y) * CAM0_IMAGE_X_SIZE+(X)]
#define     B_Gwpt(X,Y,V)		Cam0Img[(Y) * CAM0_IMAGE_X_SIZE+(X)] = (unsigned char) (V)

class Pixel : public CView
{
public:
	Pixel();           // protected constructor used by dynamic creation
protected:
	DECLARE_DYNCREATE(Pixel)

// Attributes
public:

// Operations
public:
	void CalInterValue(int px,int py,int dir,unsigned char *Img,float *val,short Xsize);
	void CalInterValue5v(int px,int py,int dir,unsigned char *Img,float *val,short Xsize);  //dir ver=>0, hor =>1
	int  FindInterPol( int pt, float *val, float *post );
	int  FindMeadVarValue( int no, int *sx, int *ssx, int ary[] );
	int  Find1kCosValue_5hor( int sx, int ssx, int ref[], int x, int y, float *val,unsigned char *Img);
	int  Find1kCosValue_5ver( int sx, int ssx, int ref[], int x, int y, float *val,unsigned char *Img);
	void BallEdge01(int ep, int TipCen_y,float *val,unsigned char fd,unsigned char *Img);
	void BallEdge23(int TipCen_x,int ep,float *val,unsigned char fd,unsigned char *Img);
	void MultiCalInterValue(int px,int py,int dir,unsigned char *Img,float *val,short Xsize);
	void BallWidthHor(int ep, int TipCen_y,float *val,unsigned char fd,unsigned char *Img);

	void BallWidthVer(int TipCen_x,int ep,float *val,unsigned char fd,unsigned char *Img);
	int	 Find1kCosValuever( int sx, int ssx, int ref[], int x, int y, float *val,unsigned char *Img);
	int  Find1kCosValuehor( int sx, int ssx, int ref[], int x, int y, float *val,unsigned char *Img);




// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Pixel)
	protected:
	virtual void OnDraw(CDC* pDC);      // overridden to draw this view
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~Pixel();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
protected:
	//{{AFX_MSG(Pixel)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PIXEL_H__691DE34E_CA26_11D2_8A20_444553540000__INCLUDED_)
