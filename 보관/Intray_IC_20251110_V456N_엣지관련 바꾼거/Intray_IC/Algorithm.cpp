// Algorithm.cpp: implementation of the CAlgorithm class.
//
//////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include "Algorithm.h"
#include <NUMERIC>
#include "myVECTOR.h"
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
#define PI180 ( 0.01745329251994329577 )  /* pi/180                       */

CAlgorithm::CAlgorithm()
{

}


template <typename Container>
Container make(const char s[])
{
	return Container(&s[0],&s[strlen(s)]);
}


CAlgorithm::~CAlgorithm()
{

}

int CAlgorithm::FindChar(char*sch,char fch)
{
	//int len= strlen(sch);
	//const char* where = find(&sch[0],&sch[len],fch);
	vector<char>  vector1= make< vector<char> > (sch);
	vector<char>::iterator	where;
	where= find(vector1.begin(),vector1.end(),fch);
	return *where;
}


int CAlgorithm::_Sum(int *Val,int limit)
{
  vector<int> vector1(&Val[0],&Val[limit]);//초기화 
  int sum = accumulate(vector1.begin(),vector1.end(),0);


  return sum;
}
float CAlgorithm::_Sum(float *Val,int limit)
{
  vector<float> vector1(&Val[0],&Val[limit]);//초기화 
  int sum = accumulate(vector1.begin(),vector1.end(),0);
  return (float)sum;
}

float CAlgorithm::_Sum_Avg(int *Val,int s,int e)
{
	int sum=0;
	for(int i=s; i<e; i++)
      sum+=Val[i];


   if((e-s)>0)
      sum =sum/((e-s));
   else sum=0;

  return (float)sum;
}
float CAlgorithm::StdDeviation(float *Val,int limit)
{
  float sDev=0, Avg=0;
  vector<float> vector1(&Val[0],&Val[limit]);//초기화 
  float sum = (float)accumulate(vector1.begin(),vector1.end(),0);
  Avg=sum/limit;

//표준편차
  float m_fDevx=0,m_fDevy=0;
  for(int i=0; i<limit; i++)
  {
		float tx=Val[i];
		sDev+=(tx-Avg)*(tx-Avg);
  }
  sDev=sqrt(fabs(sDev)/limit);//표준 편차 
  //else sDev=0;
  return sDev;
}


int CAlgorithm::_Min(int* Val,int limit)
{
    sort(&Val[0],&Val[limit],greater<int>());
    return Val[0];
	
}

void CAlgorithm::_MinSort(int* Val,int limit)
{
    sort(&Val[0],&Val[limit],greater<int>());
    //return Val;
}

float CAlgorithm::_Min(float* Val,int limit)
{
    sort(&Val[0],&Val[limit],greater<int>());
    return Val[0];
	
}

int CAlgorithm::_Max(int* Val,int limit)
{
    sort(&Val[0],&Val[limit]);
    return Val[0];
}

float CAlgorithm::_Max(float* Val,int limit)
{
    sort(&Val[0],&Val[limit]);
    return Val[0];
}


void CAlgorithm::RotatePoint(double angle, double cx, double cy, double *x, double *y)
{
	angle *= PI180;
	double ox = *x, oy = *y;

	*x = (ox-cx)*cos(angle) - (oy-cy)*sin(angle) +cx;
	*y = (ox-cx)*sin(angle) + (oy-cy)*cos(angle) +cy;
}

POINT CAlgorithm::RotatePoint(double angle, double cx, double cy, POINT &pt)
{
	angle *= PI180;
	double ox = pt.x, oy = pt.y;

	pt.x = (LONG)((LONG)(ox-cx)*cos(angle) - (oy-cy)*sin(angle) +(LONG)cx);
	pt.y = (LONG)((LONG)(ox-cx)*sin(angle) + (oy-cy)*cos(angle) +(LONG)cy);

	return pt;
}


inline double AngleFromXAxis(double  x1, double  y1, double  x2, double  y2)
{
	return ::Angle(VECTOR2(1, 0), VECTOR2(x2 -x1, y2 -y1));
}


double CAlgorithm::Measure_degree2( double  x1, double  y1, double  x2, double  y2)
{
	return AngleFromXAxis(x1, y1, x2, y2);
}




