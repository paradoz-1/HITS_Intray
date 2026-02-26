#if !defined(AFX_EASYFIND_H__3012180B_7935_454D_A5FF_EE9AB0D48AE5__INCLUDED_)
#define AFX_EASYFIND_H__3012180B_7935_454D_A5FF_EE9AB0D48AE5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// EasyFind.h : header file
//

#include <afxmt.h>	//for CCriticalSection

#include "stdafx.h"
#include "Easy.h"
//
#include "EMatch.h"
#include "EFind.h"



/////////////////////////////////////////////////////////////////////////////
// CEasyFind window
#include "Proc.h"
class CEasyFind : public CProc
{
// Construction
public:
	CEasyFind();
    EImageBW8 m_Image[5];
    //////////////////////////////////////////////////////////////////////////
    EMatch m_Match[2][20];   
	EMatchPosition* m_MatchPos[2][20];
    double ResultX[2][20];
    double ResultY[2][20];
    double ResultScore[2][20];
	double ResultAngle[2][20];
	//////////////////////////////////////////////////////////////////////////

	EMatch m_NBMatch[50];
	EMatchPosition* m_NBMatchPos[50];
    double NBResultX[50];
    double NBResultY[50];
    double NBResultScore[50];
	double NBResultAngle[50];

	//////////////////////////////////////////////////////////////////////////
	EFind***  m_Find;			// EasyFndFind object
//	EFind	m_Find[2][2];
	double eResultX[2][2];
    double eResultY[2][2];
    double eResultScore[2][2];

	CCriticalSection m_Cs;


// Attributes
public:
	void MakeModelArray(int CamNo,int ModelNo,short x,short y,short dx,short dy, int ImgXsize, int ImgYsize);
	void eMakeModelArray(int CamNo,int ModelNo,short x,short y,short dx,short dy, int ImgXsize, int ImgYsize);
	void FindModelArray(int CamNo,int ModelNo,short x1,short y1,short dx,short dy,int AliMaginX,int AliMaginY, int ImgXsize, int ImgYsize,float Angle=4.5f);
	void eFindModelArray(int CamNo,int ModelNo,short x1,short y1,short dx,short dy,int AliMaginX,int AliMaginY, int ImgXsize, int ImgYsize,float Angle=4.5f);
    void ImageTransfer(int Cam,int ImgSizeX,int ImgSizeY, BYTE *Img);
    void RestoreToolDefalutModel();
	void RestoreModels(char *model);
	void SaveModels(char *model);
	void SaveToolDefalutModel();

	// DK ADD Chip Rotate Check 
	bool CheckBlank(int CamNo, box b);

// Operations
public:
    
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CEasyFind)
	//}}AFX_VIRTUAL

// Implementation
public:
	BOOL IsValidArea(int nCamNo, short x1, short y1, short x2, short y2);
	void NBFindModelArray(int ModelNo,short x1,short y1,short dx,short dy,int AliMaginX,int AliMaginY, int ImgXsize, int ImgYsize);
	void NBMakeModelArray(int ModelNo,short x,short y,short dx,short dy, int ImgXsize, int ImgYsize);
	void ReNameFile(const char* oldmodel, const char* newmodel);
	void Init();
	virtual ~CEasyFind();

	// Generated message map functions
protected:
	//{{AFX_MSG(CEasyFind)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_EASYFIND_H__3012180B_7935_454D_A5FF_EE9AB0D48AE5__INCLUDED_)
