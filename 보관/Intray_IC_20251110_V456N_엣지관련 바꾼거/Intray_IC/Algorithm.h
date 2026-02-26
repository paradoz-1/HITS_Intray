// Algorithm.h: interface for the CAlgorithm class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ALGORITHM_H__7410A0C7_9475_4D69_80C2_B3D5BE543F8B__INCLUDED_)
#define AFX_ALGORITHM_H__7410A0C7_9475_4D69_80C2_B3D5BE543F8B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <stack>
#include <list>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;


//#pragma warning(disable : 4786)

#include <math.h>
class CAlgorithm  
{
public:
	int   _Sum(int* Val,int limit);
	float _Sum(float* Val,int limit);
	
	float _Sum_Avg(int *Val,int s,int e);
	
	float StdDeviation(float* Val,int limit);
    
	int   _Min(int* Val,int limit);
	void _MinSort(int* Val,int limit);
	float _Min(float* Val,int limit);

	int   _Max(int* Val,int limit);
	float _Max(float* Val,int limit);
	

    void RotatePoint(double angle, double cx, double cy, double *x, double *y);
	POINT RotatePoint(double angle, double cx, double cy, POINT &pt);
    double Measure_degree2( double  x1, double  y1, double  x2, double  y2);


	CAlgorithm();
	virtual ~CAlgorithm();
    int FindChar(char*sch,char fch);
    //int Sum()


};

#endif // !defined(AFX_ALGORITHM_H__7410A0C7_9475_4D69_80C2_B3D5BE543F8B__INCLUDED_)
