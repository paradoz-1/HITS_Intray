// mskelton.h: interface for the mskelton class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MSKELTON_H__7EED2F42_85D4_11D2_B906_444553540000__INCLUDED_)
#define AFX_MSKELTON_H__7EED2F42_85D4_11D2_B906_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "Gendif.h"

typedef	struct  {
        int		no;
        int		isole_no;
        int		end_no;
        int		vect_no;
        int		area_no;
        int		x[20000];
        int		y[20000];
        int		type[20000];
 }   END_CROSS_INFO;

#define     FGAddress(X,Y)		((Y) * IMAGE_X_SIZE1 + (X))

#define     FGImage(XY)			FGImage[(XY)]
#define		Mrpt(BASE, XY)		FGImage[(BASE) + (XY)]
#define     Mwpt(BASE,XY,V)		FGImage[(BASE) + (XY)] = (unsigned char) (V)
#define     Grpt(X,Y)			FGImage[(Y) * IMAGE_X_SIZE1+(X)]
#define     Gwpt(X,Y,V)			FGImage[(Y) * IMAGE_X_SIZE1+(X)] = (unsigned char) (V)

#define     FGOImage(XY)        FGOImage[(XY)]
#define     OMrpt(BASE,XY)      FGOImage[(BASE) + (XY)]
#define     OMwpt(BASE,XY,V)    FGOImage[(BASE) + (XY)] = (unsigned char) (V)
#define     OGrpt(X,Y)          FGOImage[(Y) * IMAGE_X_SIZE1+(X)]
#define     OGwpt(X,Y,V)        FGOImage[(Y) * IMAGE_X_SIZE1+(X)] = (unsigned char) (V)


class mskelton : public CObject
{
public:

	int		ImageXSize, ImageYSize, ImageLength;

	mskelton();
	virtual ~mskelton();
//	~GenSkelten();
	BOOL	CJJ_BrenchPreproc( int x, int y, int dx, int dy );
	BOOL	DeletedEndPoint(int x, int y, int dx, int dy);
	BOOL	CJJ_Brench( int limit, int x, int y, int dx, int dy );
	BOOL	Find_EndCross(int limit, int x, int y, int dx, int dy, END_CROSS_INFO *ecm );
	BOOL	Erode(int limit, int x, int y, int dx, int dy );
	BOOL	Dilute(int limit, int x, int y, int dx, int dy );
	bool	FrameCopy(unsigned char *dst, unsigned char *src );

protected:
	short   BitNumber( int i, int j);
	short   OverlayBitNumber( int i, int j);
	short   RowBranchBuffer( int j, int *sx, int *ex, int *ey);
	void    ThinFillRectangle( int x, int y, int size, unsigned char val);

protected:
	short int     tBuff[IMAGE_X_SIZE1][3];
	};



#endif // !defined(AFX_MSKELTON_H__7EED2F42_85D4_11D2_B906_444553540000__INCLUDED_)
