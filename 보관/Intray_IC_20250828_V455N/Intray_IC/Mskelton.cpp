// mskelton.cpp: implementation of the mskelton class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Hits.h"
#include "mskelton.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

#include "mskelton.h"


extern unsigned char *FGImage;
extern unsigned char *FGOImage;
mskelton::mskelton()
{

	ImageXSize = IMAGE_X_SIZE1;
	ImageYSize = IMAGE_Y_SIZE1;
	ImageLength = IMAGE_X_SIZE1 * IMAGE_Y_SIZE1;

}

mskelton::~mskelton()
{

}


#define		mskelton_CPP

//#include    "Basic.h"
//#include    "Mskelton.h"


static  short   Type_21[] = {
1,1,1,1,1,0,0,0,1,1,1,1,0,0,0,0,1,1,1,1,0,1,0,1,0,1,1,1,0,1,0,1,
1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,1,0,1,0,1,0,1,1,1,0,1,0,1,
1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,
1,0,1,0,1,0,1,0,1,1,1,1,1,0,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
0,0,1,0,1,1,1,0,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
0,0,1,0,1,1,1,0,1,1,1,1,1,1,1,0,0,0,1,0,1,1,1,1,0,0,1,0,1,1,1,1};
/* J & S Brench Upper */

static  short   Type_22[] = {
1,1,1,0,1,1,0,0,1,1,1,1,0,1,0,0,1,1,1,1,1,1,1,1,0,1,1,1,0,1,0,0,
1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,0,1,1,1,0,1,0,0,
1,0,1,0,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,
0,0,1,0,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,0,1,1,1,0,1,0,1,
1,0,1,0,1,1,1,0,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,
1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,
0,0,1,0,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,
0,0,1,0,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,0,1,1,1,0,1,0,1 };
/* J & S Brench Lower */


static short     EndCrossType[] =  {
0,1,1,1,1,2,1,1,1,2,2,2,1,2,1,1,1,2,2,2,2,3,2,2,1,2,2,2,1,2,1,1,
1,2,2,2,2,3,2,2,2,3,3,3,2,3,2,2,1,2,2,2,2,3,2,2,1,2,2,2,1,2,1,1,
1,2,2,2,2,3,2,2,2,3,3,3,2,3,2,2,2,3,3,3,3,3,3,3,2,3,3,3,2,3,2,2,
1,2,2,2,2,3,2,2,2,3,3,3,2,3,2,2,1,2,2,2,2,3,2,2,1,2,2,2,1,2,1,1,
1,1,2,1,2,2,2,1,2,2,3,2,2,2,2,1,2,2,3,2,3,3,3,2,2,2,3,2,2,2,2,1,
2,2,3,2,3,3,3,2,3,3,3,3,3,3,3,2,2,2,3,2,3,3,3,2,2,2,3,2,2,2,2,1,
1,1,2,1,2,2,2,1,2,2,3,2,2,2,2,1,2,2,3,2,3,3,3,2,2,2,3,2,2,2,2,1,
1,1,2,1,2,2,2,1,2,2,3,2,2,2,2,1,1,1,2,1,2,2,2,1,1,1,2,1,1,1,1,8 };
/*
        Number of Direction
        255 : make 8
        0 is important iselo point
*/


static short    Type_BnchPre[] =  {  // same as Type_6 : recover hole
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,1,0,1,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,0,0,1,0,1,
0,0,0,0,0,1,0,1,0,0,0,0,0,1,0,1,0,1,0,1,1,1,1,1,0,1,0,1,1,1,1,1,
0,0,0,0,0,1,0,1,0,0,0,0,0,1,0,1,0,1,0,1,1,1,1,1,0,1,0,1,1,1,1,1,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0,1,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,0,0,1,0,1,
0,0,0,0,0,1,0,1,0,0,0,0,0,1,0,1,0,1,0,1,1,1,1,1,0,1,0,1,1,1,1,1,
0,0,0,0,0,1,0,1,0,0,0,0,0,1,0,1,0,1,0,1,1,1,1,1,0,1,0,1,1,1,1,1};

static short    Type_Vect[] =  {
0,1,1,1,1,2,1,1,1,2,2,2,1,2,1,1,1,2,2,2,2,3,2,2,1,2,2,2,1,2,1,1,
1,2,2,2,2,3,2,2,2,3,3,3,2,3,2,2,1,2,2,2,2,3,2,2,1,2,2,2,1,2,1,1,
1,2,2,2,2,3,2,2,2,3,3,3,2,3,2,2,2,3,3,3,3,4,3,3,2,3,3,3,2,3,2,2,
1,2,2,2,2,3,2,2,2,3,3,3,2,3,2,2,1,2,2,2,2,3,2,2,1,2,2,2,1,2,1,1,
1,1,2,1,2,2,2,1,2,2,3,2,2,2,2,1,2,2,3,2,3,3,3,2,2,2,3,2,2,2,2,1,
2,2,3,2,3,3,3,2,3,3,4,3,3,3,3,2,2,2,3,2,3,3,3,2,2,2,3,2,2,2,2,1,
1,1,2,1,2,2,2,1,2,2,3,2,2,2,2,1,2,2,3,2,3,3,3,2,2,2,3,2,2,2,2,1,
1,1,2,1,2,2,2,1,2,2,3,2,2,2,2,1,1,1,2,1,2,2,2,1,1,1,2,1,1,1,1,0 };
/*
0   : Isolate point
1~3 : Vector Direction 1- 3
4   : Vector Direction 4
5   : 255
*/
//      VectNumber
static short    Type_5[] =  {
0,1,1,2,1,2,2,3,1,2,2,3,2,3,3,4,1,2,2,3,2,3,3,4,2,3,3,4,3,4,4,5,
1,2,2,3,2,3,3,4,2,3,3,4,3,4,4,5,2,3,3,4,3,4,4,5,3,4,4,5,4,5,5,6,
1,2,2,3,2,3,3,4,2,3,3,4,3,4,4,5,2,3,3,4,3,4,4,5,3,4,4,5,4,5,5,6,
2,3,3,4,3,4,4,5,3,4,4,5,4,5,5,6,3,4,4,5,4,5,5,6,4,5,5,6,5,6,6,7,
1,2,2,3,2,3,3,4,2,3,3,4,3,4,4,5,2,3,3,4,3,4,4,5,3,4,4,5,4,5,5,6,
2,3,3,4,3,4,4,5,3,4,4,5,4,5,5,6,3,4,4,5,4,5,5,6,4,5,5,6,5,6,6,7,
2,3,3,4,3,4,4,5,3,4,4,5,4,5,5,6,3,4,4,5,4,5,5,6,4,5,5,6,5,6,6,7,
3,4,4,5,4,5,5,6,4,5,5,6,5,6,6,7,4,5,5,6,5,6,6,7,5,6,6,7,6,7,7,8};

#define         rm(i,j)             tBuff[i][j]
short   mskelton::BitNumber( int i, int j)
{
	int     adr, pt, adrMinus, adrPlus;

	adr = FGAddress( i, j);

	adrMinus = adr - IMAGE_X_SIZE1;
	adrPlus  = adr + IMAGE_X_SIZE1;
	pt =    FGImage(adrMinus)			
     + (FGImage(adrMinus + 1) << 1)	
     + (FGImage(adr + 1)      << 2)
     + (FGImage(adrPlus  + 1) << 3)
     + (FGImage(adrPlus)      << 4)
     + (FGImage(adrPlus - 1)  << 5)
     + (FGImage(adr - 1)      << 6)
     + (FGImage(adrMinus - 1) << 7);

	return  pt ;
}

short   mskelton::OverlayBitNumber( int i, int j )
{
	int     adr, pt, adrMinus, adrPlus;

	adr = FGAddress( i, j);
	adrMinus = adr - IMAGE_X_SIZE1;
	adrPlus  = adr + IMAGE_X_SIZE1;

	pt =    FGOImage(adrMinus)
     + (FGOImage(adrMinus + 1) << 1)
     + (FGOImage(adr + 1)      << 2)
     + (FGOImage(adrPlus  + 1) << 3)
     + (FGOImage(adrPlus)      << 4)
     + (FGOImage(adrPlus  - 1) << 5)
     + (FGOImage(adr - 1)      << 6)
     + (FGOImage(adrMinus - 1) << 7);

	return  pt ;
}


short     mskelton::RowBranchBuffer( int j, int *sx, int *ex, int *ey)
{
	int   i, k, kk;

	if      ( j < 3)        return 0;

	if      ( j < *ey - 1)                                {
        kk = (j - 2) % 3;
        for     ( i = *sx; i < *ex; i++)  {
                Gwpt(i, (j - 2), rm(i,kk));
                rm( i, kk) = 0;
                }
        return 2;
        }

	if      ( j == *ey - 1 )                                      {

        for     ( k = 0; k < 3; k++)                            {
                kk = (j + k - 2) % 3;

                for     ( i = *sx; i < *ex; i++)  {
                        Gwpt(i, (j - 2 + k), rm(i,kk));
                        rm( i, kk) = 0;
                        }
                }
        return 3;
        }

	return 4;
}

/*------------------------------------------------------------------------*/
BOOL	mskelton::CJJ_BrenchPreproc( int x, int y, int dx, int dy  )
{
	int    i, j, pt;
	int    sx, sy, ex, ey;

	sx = x + 1;
	sy = y + 1;
	ex = x + dx ;
	ey = y + dy ;


	for     ( j = sy; j < ey; j++)                          {
        for     ( i = sx; i < ex; i++ )                 {
                if      ( Grpt(i,j) == 0 )           {
                        Gwpt( i, j, Type_BnchPre[ BitNumber(i,j) ] );
                        }
                }
        }

	for     ( j = sy; j < ey; j++)                          {
        for     ( i = sx; i < ex; i++ )                 {
                if      ( Grpt(i,j) == 0 )           {
                        pt = BitNumber(i,j);
                        if      ( pt == 0 )     continue;
                        rm(i,j%3) = 1;
                        }
                else    rm(i,j%3) = 1;
                }
        RowBranchBuffer( j, &sx, &ex, &ey);
        }


	return  TRUE;
}

/*------------------------------------------------------------------------*/
BOOL	mskelton::CJJ_Brench( int limit, int x, int y, int dx, int dy )
{
	int    i, j, pt;
	int    del_no;
	int    iter, sx, sy, ex, ey;

	sx = x + 1;
	sy = y + 1;
	ex = x + dx - 2;
	ey = y + dy - 2;

	iter = 0;
	do     
	{
/*-----------------------  Step 1 ---------------------------------*/
		del_no = 0;
		for( j = sy; j < ey; j++)                          
		{
            for( i = sx; i < ex; i++ )                 
			{
				if ( Grpt(i,j) == 1 )           
				{
					pt = BitNumber(i,j);
					rm(i,j%3) = Type_21[ pt ];
//                  del_no+=(1 - Type_21[ pt ]);
                }
            }
            RowBranchBuffer( j, &sx, &ex, &ey);
		}

/*------------------------  Step 2 ----------------------------------*/
			for     ( j = sy; j < ey; j++)                          
			{
                for     ( i = sx; i < ex; i++ )                 
				{
                        if      ( Grpt(i,j) == 1)            
						{
                                pt = BitNumber(i,j);
                                rm(i,j%3) = Type_22[ pt ];
//                              del_no+=(1 - Type_22[ pt ]);
                        }
                }
                RowBranchBuffer( j, &sx, &ex, &ey);
			}
			iter++;

     }  while  (iter < limit);
//      }  while  (del_no < 0);

	return  TRUE;
}

/*------------------------------------------------------------------------*/
BOOL	mskelton::DeletedEndPoint(int x, int y, int dx, int dy)
{
	int    i, j, type;

	FrameCopy( FGOImage, FGImage );

	for     ( j = y + 1; j < y + dy - 1; j++)               {
        for     ( i = x + 1; i < x + dx - 1; i++)       {

                if      ( OGrpt(i,j) == 0 )               continue;
                type = Type_5[ OverlayBitNumber(i,j) ];
                if      (type == 1)     Gwpt(i,j, 0);
                }
        }

	return  TRUE;
}


/*------------------------------------------------------------------------*/
void       mskelton::ThinFillRectangle( int x, int y, int size, unsigned char val)
{
	int     i, j;

	for     ( i = x - size; i <= x + size; i++ )
        for     ( j = y - size; j <= y + size; j++ )
                Gwpt( i, j, val );
}


/*------------------------------------------------------------------------*/
/*       End and Cross function                                           */
/*------------------------------------------------------------------------*/
BOOL	mskelton::Find_EndCross(int limit, int x, int y, int dx, int dy, END_CROSS_INFO *ecm )
{
	int    i, j;
	int    type;

	FrameCopy( FGOImage, FGImage );
	if		( x < 3)		x = 3;
	if		( y < 3)		y = 3;
	if		( x+dx > IMAGE_X_SIZE1)		dx = IMAGE_X_SIZE1 - x - 4;
	if		( y+dy > IMAGE_Y_SIZE1)		dy = IMAGE_Y_SIZE1 - y - 4;

	ecm->no = 0;

//      Find isole point

	for     ( j = y + 1; j < y + dy - 1; j++)               {
        for     ( i = x + 1; i < x + dx - 1; i++)       {

                if      ( Grpt(i,j) == 0 )               continue;

                type = Type_5[ OverlayBitNumber(i,j) ];
//                if      (type == 0)                     {
                        ecm->x[ ecm->no ] = i;
                        ecm->y[ ecm->no ] = j;
                        ecm->type[ ecm->no ] = type;
                        ecm->no++;
                        ThinFillRectangle( i, j, 2, 0 );
//                        }

                if      ( ecm->no >= limit)                 return  FALSE;
                }
        }
	ecm->isole_no = ecm->no;

//      MemCopy( FGImage, FGOImage, IMAGE_SIZE / 4 );
	for     ( j = y + 1; j < y + dy - 1; j++)               {
        for     ( i = x + 1; i < x + dx - 1; i++)       {

                if      ( Grpt(i,j) == 0 )               continue;

                type = Type_5[ OverlayBitNumber(i,j) ];
                if      (type == 1)                     {
                        ecm->x[ ecm->no ] = i;
                        ecm->y[ ecm->no ] = j;
                        ecm->type[ ecm->no ] = type;
                        ecm->no++;
                        ThinFillRectangle( i, j, 2, 0 );
                        }

                if      ( ecm->no >= limit)                 return  FALSE;
                }
        }
	ecm->end_no   = ecm->no;

//      MemCopy( FGImage, FGOImage, IMAGE_SIZE / 4 );
	for     ( j = y + 1; j < y + dy - 1; j++)               {
        for     ( i = x + 1; i < x + dx - 1; i++)       {

                if      ( Grpt(i,j) == 0 )               continue;

                type = EndCrossType[ OverlayBitNumber(i,j) ];
                if      ((type >= 2) && (type <= 7))        {
                        ecm->x[ ecm->no ] = i;
                        ecm->y[ ecm->no ] = j;
                        ecm->type[ ecm->no ] = type;
                        ecm->no++;
                        ThinFillRectangle( i, j, 2, 0 );
                        }

                if      ( ecm->no >= limit)                 return  FALSE;
                }
        }
	ecm->vect_no  = ecm->no;
//      Find area  point
	FrameCopy( FGImage, FGOImage );
	for     ( j = y + 1; j < y + dy - 1; j++)                  {
        for     ( i = x + 1; i < x + dx - 1; i++)          {
                if      ( Grpt(i,j) == 0 )               continue;
                type = EndCrossType[ OverlayBitNumber(i,j) ];
                if      (type == 8)                         {
                        ecm->x[ ecm->no ] = i;
                        ecm->y[ ecm->no ] = j;
                        ecm->type[ ecm->no ] = type;
                        ecm->no++;
                        ThinFillRectangle( i, j, 2, 0 );
                        }

                if      ( ecm->no >= limit)                 return  FALSE;
                }
        }
	ecm->area_no  = ecm->no;

	return  TRUE;
}

bool	mskelton::FrameCopy(unsigned char *dst, unsigned char *src )
{
	int ImageLength = IMAGE_X_SIZE1 * IMAGE_Y_SIZE1;
	unsigned int  *from, *to;
	int			length;

	length = ImageLength / 4;

	from = (unsigned int *) src;  
	to   = (unsigned int *) dst;

	do     *to++ = *from++;  
		while (--length != 0);

	return	TRUE;

}


/*------------------------------------------------------------------------*/
BOOL	mskelton::Erode(int limit, int x, int y, int dx, int dy )
{
	int    i, j, k;
	int    type;

	FrameCopy( FGOImage, FGImage );
//Rectangle( x, y, dx, dy, 0);

	k = 0;
	while   ( k++ < limit )     {
        for     ( j = y + 1; j < y + dy - 1; j++)               {
                for     ( i = x + 1; i < x + dx - 1; i++)       {

                        if      (OGrpt(i,j) == 1)               continue;

                        type = Type_Vect[ OverlayBitNumber(i,j) ];
                        if      (type == 0)              continue;

                        Gwpt( i, j, 1);
                        }
                }

        FrameCopy( FGOImage, FGImage );
        };

	return  TRUE;
}


/*------------------------------------------------------------------------*/
BOOL	mskelton::Dilute(int limit, int x, int y, int dx, int dy )
{
	int    i, j, k;
	int    type;

	FrameCopy( FGImage, FGOImage );
//Rectangle( x, y, dx, dy, 0);

	k = 0;
	while   ( k++ < limit )     {
        for     ( j = y + 1; j < y + dy - 1; j++)               {
                for     ( i = x + 1; i < x + dx - 1; i++)       {

                        if      (OGrpt(i,j) == 0)     continue;

                        type = Type_Vect[ OverlayBitNumber(i,j) ];
                        if      (type == 0)              continue;

                        Gwpt( i, j, 0);
                        }
                }

        FrameCopy( FGOImage, FGImage );
        };

	return  TRUE;
}
