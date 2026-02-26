// Pixel.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "Pixel.h"
#include <math.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Pixel
#define     SEARCH_RANGE            2
#define     SEARCH_TIPEND_WIDTH     2
#define     SEARCH_TIP_WIDTH_POST   2
#define     SEARCH_TIP_WIDTH_RLT    1

IMPLEMENT_DYNCREATE(Pixel, CView)

Pixel::Pixel()
{

}

Pixel::~Pixel()
{

}


BEGIN_MESSAGE_MAP(Pixel, CView)
	//{{AFX_MSG_MAP(Pixel)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Pixel drawing

void Pixel::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	// TODO: add draw code here
}

/////////////////////////////////////////////////////////////////////////////
// Pixel diagnostics

#ifdef _DEBUG
void Pixel::AssertValid() const
{
	CView::AssertValid();
}

void Pixel::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG


int     Pixel::FindInterPol( int pt, float *val, float *post )
{

if  (val[0] < val[2])
	*post = (float) pt + (float) (1 - val[1]) / (float) (2 - val[1] - val[2]);
//  *post = (float) pt + (float) (val[1]) / (float) (1 + val[1] - val[2]);
else
	*post = (float) pt - 1 + (float) (1 - val[0]) / (float) (2 - val[0] - val[1]);
//  *post = (float) pt - 1 + (float) (val[0]) / (float) (1 + val[0] - val[1]);

return(0);
}


int     Pixel::FindMeadVarValue( int no, int *sx, int *ssx, int ary[] )
{
	int     k, pv;

	*sx = *ssx = 0;

	for     ( k = 0; k < no; k++)       {
		pv    = ary[k];
		*sx  += pv;
		*ssx += (pv * pv);
	}


	return(0);
}

int Pixel::Find1kCosValue_5hor( int sx, int ssx, int ref[], int x, int y, float *val,unsigned char *Img)
{
	int     k, no;
	double  pv, sy, ssy, sxy, sxx;
	long pos;
	no = 7;
	sy = ssy = sxy = 0;
	sxx = ((double)  ssx - (double) (sx * sx) / no);

	x = x - 3;
	for     ( k = 0; k < no; k++)       {
		if(y>= IMAGE_Y_SIZE1) {*val=0;return 0;}
		pos = y*IMAGE_X_SIZE1+x+k;
		pv   = Img[pos]
			 + Img[pos+IMAGE_X_SIZE1]   + Img[pos-IMAGE_X_SIZE1]
			 + Img[pos+IMAGE_X_SIZE1*2] + Img[pos-IMAGE_X_SIZE1*2];
		pv   = (pv/5);
		sy  += pv;
		ssy += (pv * pv);
		sxy += (ref[k] * pv);
	}

	ssy = (ssy - (sy * sy) / no);
	sxy = (sxy - (sx * sy) / no);

	if      (ssy == 0)      {
		*val = 0;       return  0;
	}

	*val = (float)( sxy / sqrt( sxx * ssy ));
	if      (*val >= (float)0.999995)      *val = (float)0.999995;
	return(0);
}


int Pixel::Find1kCosValue_5ver( int sx, int ssx, int ref[], int x, int y, float *val,unsigned char *Img)
{
	int     k, no;
	double  pv, sy, ssy, sxy, sxx;
	long pos;
	no = 7;
	sy = ssy = sxy = 0;
	sxx = ( (double) ssx - (double) (sx * sx) / no); //b

	y = y - 3;
	for     ( k = 0; k < no; k++)       {
		if(y>= IMAGE_Y_SIZE1) {*val=0;return 0;}
		pos = (y+k)*IMAGE_X_SIZE1+x;
		pv   = Img[pos]
			 + Img[pos+1] + Img[pos-1]
			 + Img[pos+2] + Img[pos-2];
		pv   = (pv/5);
		sy  += pv;
		ssy += (pv * pv);      
		sxy += (ref[k] * pv);  
	}

	ssy = (ssy - (sy * sy) / no);  //c
	sxy = (sxy - (sx * sy) / no);  //a

	if      (ssy == 0)      {
		*val = 0;       return  0;
	}

	*val =(float)( sxy / sqrt( sxx * ssy ));
	if      (*val >=(float) 0.999995)      *val = (float)0.999995;

	return(0);
}



void Pixel::BallEdge01(int ep, int TipCen_y,float *val,unsigned char fd,unsigned char *Img)
{
	int     incre;
	int     minmax[7] = {  20,  40,   80,   110,  180,  220, 240};
	int     maxmin[7] = { 240, 220,  180,   110,   80,   40,  20};
	int     left, right;
	int     maxminSumX, maxminSSX;
	int     minmaxSumX, minmaxSSX;
	float   value[3];
	float   cosPos, cspnd;
//	int ep,TipCen_y;


	FindMeadVarValue( 7, &minmaxSumX, &minmaxSSX, &minmax[0] );
	FindMeadVarValue( 7, &maxminSumX, &maxminSSX, &maxmin[0] );
	cosPos = 0;
//	TipCen_y= (int)((ly+ry) / 2);
	left    = ep - SEARCH_RANGE;
	right   = ep + SEARCH_RANGE;
	for    (incre = left; incre <= right; incre++){
		if(fd==0) Find1kCosValue_5hor(maxminSumX,maxminSSX,&maxmin[0],incre,TipCen_y,&cspnd,Img);
		else	  Find1kCosValue_5hor(minmaxSumX,minmaxSSX,&minmax[0],incre,TipCen_y,&cspnd,Img);
		if      (cspnd > cosPos) {
			cosPos = cspnd;
			ep = incre;
		}
	}
	value[1] = cosPos;
	if(fd==0)Find1kCosValue_5hor(maxminSumX,maxminSSX,&maxmin[0],ep,TipCen_y-1,&cspnd,Img);
	else 	Find1kCosValue_5hor(minmaxSumX,minmaxSSX,&minmax[0],ep,TipCen_y-1,&cspnd,Img);
	value[0] = cspnd;
	if(fd==0)	Find1kCosValue_5hor(maxminSumX,maxminSSX,&maxmin[0],ep,TipCen_y+1,&cspnd,Img);
	else	Find1kCosValue_5hor(minmaxSumX,minmaxSSX,&minmax[0],ep,TipCen_y+1,&cspnd,Img);
	value[2] = cspnd;
	FindInterPol(ep,&value[0],&cspnd);
	*val = cspnd;
}

void Pixel::BallEdge23(int TipCen_x,int ep,float *val,unsigned char fd,unsigned char *Img)
{
	int     incre;
	int     minmax[7] = {  20,  40,   80,   110,  180,  220, 240};
	int     maxmin[7] = { 240, 220,  180,   110,   80,   40,  20};
	int     up, down;
	int     maxminSumX, maxminSSX;
	int     minmaxSumX, minmaxSSX;
	float   value[3];
	float   cosPos, cspnd;
//	int ep,TipCen_y;

	FindMeadVarValue( 7, &minmaxSumX, &minmaxSSX, &minmax[0] );
	FindMeadVarValue( 7, &maxminSumX, &maxminSSX, &maxmin[0] );

	cosPos = 0;
//		TipCen_y= (int)((ly+ry) / 2);
	up    = ep - SEARCH_RANGE;
	down  = ep + SEARCH_RANGE;

	for     (incre = up; incre <= down; incre++){
		if(fd==2)
		Find1kCosValue_5ver(maxminSumX,maxminSSX,&maxmin[0],TipCen_x,incre,&cspnd,Img);
		else
		Find1kCosValue_5ver(minmaxSumX,minmaxSSX,&minmax[0],TipCen_x,incre,&cspnd,Img);
		if      (cspnd > cosPos) {
				cosPos = cspnd;
				ep = incre;
		}
	}
	value[1] = cosPos;
	if(fd==2)
	Find1kCosValue_5ver(maxminSumX,maxminSSX,&maxmin[0],TipCen_x-1,ep,&cspnd,Img);
	else
	Find1kCosValue_5ver(minmaxSumX,minmaxSSX,&minmax[0],TipCen_x-1,ep,&cspnd,Img);
	value[0] = cspnd;
	if(fd==2)
	Find1kCosValue_5ver(maxminSumX,maxminSSX,&maxmin[0],TipCen_x+1,ep,&cspnd,Img);
	else
	Find1kCosValue_5ver(minmaxSumX,minmaxSSX,&minmax[0],TipCen_x+1,ep,&cspnd,Img);
	value[2] = cspnd;
	FindInterPol(ep,&value[0],&cspnd);
	*val = cspnd;
}

#include <stdlib.h>
#include <stdio.h>
//extern unsigned char BallImg[];
#define INTERPOLNO 7

void Pixel::MultiCalInterValue(int px,int py,int dir,unsigned char *Img,float *val,short Xsize)  //dir ver=>0, hor =>1
{


	unsigned char Ep[INTERPOLNO];
	int maxv=0,minv=3000;
	float mid,re;
	int Index=0;
	int k=0,n;
	long pos;
	int quit=0;

	pos=py*Xsize+px;
	if(dir){
		Ep[0]=Img[pos-Xsize*3];			Ep[1]=Img[pos-Xsize*2];
		Ep[2]=Img[pos-Xsize];
		Ep[3]=Img[pos];     			Ep[4]=Img[pos+Xsize];
		Ep[5]=Img[pos+Xsize*2];
		Ep[6]=Img[pos+Xsize*3];
	}
	else{
		Ep[0]=Img[pos-3];		    
		Ep[1]=Img[pos-2];				Ep[2]=Img[pos-1];
		Ep[3]=Img[pos];     		    Ep[4]=Img[pos+1];
		Ep[5]=Img[pos+2];
		Ep[6]=Img[pos+3];
	}
	for(n=0; n<INTERPOLNO; n++){
		maxv = max(maxv,Ep[n]);   	minv =min(minv,Ep[n]);
	}
	mid =(float)((maxv+minv)/2);
	while(!quit){
		if(((mid >= Ep[k])&&(mid < Ep[k+1]))||((mid <= Ep[k])&&(mid > Ep[k+1]))) quit=1;
		else k++;
	}
	re =(float)((Ep[k]-mid)/(Ep[k]-Ep[k+1]));
	Index = k-2;
	if(!dir)*val = px+Index+re;
	else *val = py+Index+re;
}

void Pixel::CalInterValue(int px,int py,int dir,unsigned char *Img,float *val,short Xsize)  //dir ver=>0, hor =>1
{
	float rv[3];
//	int i,k;
	float sum=0;
	for(int i=-1,k=0; i<=1; i++,k++){		
		if(!dir)	MultiCalInterValue(px+i,py,dir,Img,&rv[k],Xsize);  //dir ver=>0, hor =>1
		else MultiCalInterValue(px,py+i,dir,Img,&rv[k],Xsize);  //dir ver=>0, hor =>1
		sum += rv[k];
	}
	*val=(float)(sum/3.0);
	
}


void Pixel::CalInterValue5v(int px,int py,int dir,unsigned char *Img,float *val,short Xsize)  //dir ver=>0, hor =>1
{
	unsigned char Ep[5];
	int maxv=0,minv=3000;
	float mid,re;
	int Index=0;
	int k=0,n;
	long pos;
	int quit=0;
   
	pos=py*Xsize+px;
	if(pos<=0) *val=0;
	if(pos>=IMAGE_X_SIZE1*IMAGE_Y_SIZE1) *val=0;
    
	if(dir){
		Ep[0]=Img[pos-Xsize*2];
		Ep[1]=Img[pos-Xsize];
		Ep[2]=Img[pos];     			
		Ep[3]=Img[pos+Xsize];
		Ep[4]=Img[pos+Xsize*2];
		
	}
	else{
				    
		Ep[0]=Img[pos-2];				 
		Ep[1]=Img[pos-1];
		Ep[2]=Img[pos];     		    
		Ep[3]=Img[pos+1];
		Ep[4]=Img[pos+2];
		
	}
	for(n=0; n<5; n++){
		maxv = max(maxv,Ep[n]);   	minv =min(minv,Ep[n]);
	}

	mid =(float)((maxv+minv)/2);
	while(!quit){
		if(((mid >= Ep[k])&&(mid < Ep[k+1]))||((mid <= Ep[k])&&(mid > Ep[k+1]))) quit=1;
		else k++;
	}
	re =(float)((Ep[k]-mid)/(Ep[k]-Ep[k+1]));
	Index = k-2;
	if(!dir)*val = px+Index+re;
	else *val = py+Index+re;
}




int Pixel::Find1kCosValuehor( int sx, int ssx, int ref[], int x, int y, float *val,unsigned char *Img)
{
	int     k, no;
	double  pv, sy, ssy, sxy, sxx;
	long pos;

	no = 7;
	sy = ssy = sxy = 0;
	sxx = ((double)  ssx - (double) (sx * sx) / no);

	x = x - 3;
	for     ( k = 0; k < no; k++)       {
		pos = y*IMAGE_X_SIZE1+x+k;
		pv   = Img[pos]
			 + Img[pos+IMAGE_X_SIZE1]   + Img[pos-IMAGE_X_SIZE1]
			 + Img[pos+IMAGE_X_SIZE1*2] + Img[pos-IMAGE_X_SIZE1*2]
			 + Img[pos+IMAGE_X_SIZE1*3] + Img[pos-IMAGE_X_SIZE1*3];
		pv   = (pv/7);
		sy  += pv;
		ssy += (pv * pv);
		sxy += (ref[k] * pv);
	}

	ssy = (ssy - (sy * sy) / no);
	sxy = (sxy - (sx * sy) / no);

	if      (ssy == 0)      {
		*val = 0;       return  true;
	}

	*val =(float)( sxy / sqrt( sxx * ssy ));
	if      (*val >= 0.999995)      *val = 0.999995f;
	return(0);
}
int Pixel::Find1kCosValuever( int sx, int ssx, int ref[], int x, int y, float *val,unsigned char *Img)
{
	int     k, no;
	//int i;
	double  pv, sy, ssy, sxy, sxx;
	long pos;

	no = 7;
	sy = ssy = sxy = 0;
	sxx = ( (double) ssx - (double) (sx * sx) / no);
	y = y - 3;
	for     ( k = 0; k < no; k++)       {
		pos = (y+k)*IMAGE_X_SIZE1+x;
		pv=0;
		for(int i=-3; i<=3; i++)pv +=Img[pos+i];
//		pv   = Img[pos]	 + Img[pos+1] + Img[pos-1] + Img[pos+2] + Img[pos-2];
		pv   = (pv/7);
		sy  += pv;
		ssy += (pv * pv);
		sxy += (ref[k] * pv);
	}
	ssy = (ssy - (sy * sy) / no);
	sxy = (sxy - (sx * sy) / no);
	if      (ssy == 0)      {
		*val = 0;       return  true;
	}
	*val = (float)(sxy / sqrt( sxx * ssy ));
	if      (*val >= 0.999995)      *val = 0.999995f;

	return(0);
}

void Pixel::BallWidthHor(int ep, int TipCen_y,float *val,unsigned char fd,unsigned char *Img)
{
	int     incre;
	int     minmax[7] = {  20,   70,   100,  130, 170,  210, 240};
	int     maxmin[7] = { 240,  210,   170,  130, 100,  70,   20};
	int     left, right;
	int     maxminSumX, maxminSSX;
	int     minmaxSumX, minmaxSSX;
	float   value[3];
	float   cosPos, cspnd;

	FindMeadVarValue( 7, &minmaxSumX, &minmaxSSX, &minmax[0] );
	FindMeadVarValue( 7, &maxminSumX, &maxminSSX, &maxmin[0] );

	cosPos = 0;
	left    = ep - SEARCH_RANGE;	right   = ep + SEARCH_RANGE;

	for     (incre = left; incre <= right; incre++){
		if(fd==0)Find1kCosValuehor(maxminSumX,maxminSSX,&maxmin[0],incre,TipCen_y,&cspnd,Img);
		else Find1kCosValue_5hor(minmaxSumX,minmaxSSX,&minmax[0],incre,TipCen_y,&cspnd,Img);
		if      (cspnd > cosPos) {
				cosPos = cspnd;
				ep = incre;
		}
	}
	value[1] = cosPos;
	if(fd==1)	Find1kCosValuehor(maxminSumX,maxminSSX,&maxmin[0],ep,TipCen_y-1,&cspnd,Img);
	else 		Find1kCosValuehor(minmaxSumX,minmaxSSX,&minmax[0],ep,TipCen_y-1,&cspnd,Img);
	value[0] = cspnd;
	if(fd==1)	Find1kCosValuehor(maxminSumX,maxminSSX,&maxmin[0],ep,TipCen_y+1,&cspnd,Img);
	else		Find1kCosValuehor(minmaxSumX,minmaxSSX,&minmax[0],ep,TipCen_y+1,&cspnd,Img);
	value[2] = cspnd;
	FindInterPol(ep,&value[0],&cspnd);
	*val = cspnd;
}
void Pixel::BallWidthVer(int TipCen_x,int ep,float *val,unsigned char fd,unsigned char *Img)
{
	int     incre;
	int     minmax[7] = {  20,   70,   100,  130, 170,  210, 240};
	int     maxmin[7] = { 240,  210,   170,  150, 100,  70,   20};
//	int     minmax[5] = {  20,   70,   120,  160,  220};
//	int     maxmin[5] = { 220,  160,   120,   70,   20};
	int     left, right;
	int     maxminSumX, maxminSSX;
	int     minmaxSumX, minmaxSSX;
	float   value[3];
	float   cosPos=0.0f, cspnd;

	FindMeadVarValue( 7, &minmaxSumX, &minmaxSSX, &minmax[0] );
	FindMeadVarValue( 7, &maxminSumX, &maxminSSX, &maxmin[0] );

	left    = ep - SEARCH_RANGE;
	right   = ep + SEARCH_RANGE;
	for     (incre = left; incre <= right; incre++){
		if(fd==2)Find1kCosValuever(maxminSumX,maxminSSX,&maxmin[0],TipCen_x,incre,&cspnd,Img);
		else	Find1kCosValuever(minmaxSumX,minmaxSSX,&minmax[0],TipCen_x,incre,&cspnd,Img);
		if(cspnd > cosPos) {
			cosPos = cspnd;		ep = incre;
		}
	}
	value[1] = cosPos;
	if(fd==2)	Find1kCosValuever(maxminSumX,maxminSSX,&maxmin[0],TipCen_x-1,ep,&cspnd,Img);
	else		Find1kCosValuever(minmaxSumX,minmaxSSX,&minmax[0],TipCen_x-1,ep,&cspnd,Img);
	value[0] = cspnd;
	if(fd==2)	Find1kCosValuever(maxminSumX,maxminSSX,&maxmin[0],TipCen_x+1,ep,&cspnd,Img);
	else		Find1kCosValuever(minmaxSumX,minmaxSSX,&minmax[0],TipCen_x+1,ep,&cspnd,Img);
	value[2] = cspnd;
	FindInterPol(ep,&value[0],&cspnd);
	*val = cspnd;
}





