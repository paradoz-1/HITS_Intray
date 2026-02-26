#if !defined(AFX_EASYGAUGE_H__F6AC4798_FC38_4A99_8C1F_1F140CAE4220__INCLUDED_)
#define AFX_EASYGAUGE_H__F6AC4798_FC38_4A99_8C1F_1F140CAE4220__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// EasyGauge.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CEasyGauge window

#include "EGauge.h"
#include "EMeasure.h"
class CEasyGauge : public CWnd
{
// Construction
public:
	CEasyGauge();
	enum INS_SHAPE_TYPES m_eGaugeType;
    EPointGauge m_PointGauge;
	EMeasure m_LineGauge;
	ELineGauge m_InsideGauge;

	EMeasure m_LidInnerGauge;


	EMeasure m_CircleGauge;
	EImageBW8 m_Image[2];
	void ImageTransfer(int CamNo, int ImgSizeX,int ImgSizeY, BYTE *Img);
    _FPOINT LineGaugeMeasure(int CamNo, CRect realr,int ESearchDir,int ESearchType,double* slope,BYTE Thres=30);
	_FPOINT InsideLineGaugeMeasure(int CamNo, CRect realr,int ESearchDir,int ESearchType,double* slope,BYTE Thres);
    bool   CircleGaugeMeasure(int CamNo, CRect realr,int ESearchDir,int ESearchType,_FPOINT* fcp,double* Radius);


	_FPOINT LidCornerLineGaugeMeasure(int CamNo, CRect realr,int ESearchDir,int ESearchType,double* slope,BYTE Thres);
	_FPOINT LidInLineGaugeMeasure(int CamNo, CRect realr,int ESearchDir,int ESearchType,double* slope,BYTE Thres);


	int TrasnsitIndex;
// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CEasyGauge)
	//}}AFX_VIRTUAL

// Implementation
public:

	void Init();
	virtual ~CEasyGauge();

	// Generated message map functions
protected:
	//{{AFX_MSG(CEasyGauge)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_EASYGAUGE_H__F6AC4798_FC38_4A99_8C1F_1F140CAE4220__INCLUDED_)
