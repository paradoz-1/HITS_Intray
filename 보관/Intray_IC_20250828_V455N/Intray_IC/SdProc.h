// SdProc.h: interface for the CSdProc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SDPROC_H__103B279B_078C_48C6_8563_4A96A5AF91F7__INCLUDED_)
#define AFX_SDPROC_H__103B279B_078C_48C6_8563_4A96A5AF91F7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Gendif.h"
//made by sunghak 2006 02 14

//두직선의 두점과 각도를 기억 하는 구조체 
typedef struct 
{
    float x1,y1,x2,y2;
    float angle;
	float slope;
}_LINEAR;






#define WB   0
#define BW   1


#define OUTTOIN 0
#define INTOOUT 1


class CSdProc  
{
public:
	void SetThreshold(BYTE* OrgImg,BYTE* DstImg,int Thres,int MinCutX,int MinCutY,int MaxCutX,int MaxCutY);

	float GetSlopeyXPoint(_LCPINFO lcp,float x);
	CSdProc();
	virtual ~CSdProc();
	double  Measure_degree( double  x1, double  y1, double  x2, double  y2);

	//작은 것부터 큰거 기준으로 구조체 Sorting
    void SorttoMaxValue(_LINEAR* _line,int limit);

	//잡을을 피하기 위해 Edge를 대략적으로 찾는 부분 
	void FindPreOutEdge(BYTE* pImg,int ImgSizeX,int ImgSizeY,CRect r,CHITSView* pView1,int fd,_FPOINT* Edge,int Dir=OUTTOIN,int EType=WB);

	//10Pixel내에서 다시 Edge 를 찾음 
    void FindRealOutEdge(BYTE* pImg,int ImgSizeX,int ImgSizeY,CRect r,int EdgeGv,CHITSView* pView1,int fd,_LCPINFO* lc,int Dir=OUTTOIN,int EType=WB,bool bGradientUse=false,int GdVal=30);

	//두직선의 교차점을 구하는 부분 
    _FPOINT GetCornerCross(BYTE* pImg,int ImgSizeX,int ImgSizeY,CRect r1,CRect r2,_LCPINFO lcp1,_LCPINFO lcp2,CHITSView* pView1);

	//Champer 부분의 Edge를 구하는 부분 
	void FindChamperEdge(BYTE* pImg,int ImgSizeX,int ImgSizeY,CRect r,int EdgeGv,CHITSView* pView1,int fd,_LCPINFO * lc,int Dir=OUTTOIN,int EType=WB);

	int GetSrtAvgGv(BYTE* pImg,int x,int y,int ImgSizeX,int ImgSizeY);


};

#endif // !defined(AFX_SDPROC_H__103B279B_078C_48C6_8563_4A96A5AF91F7__INCLUDED_)
