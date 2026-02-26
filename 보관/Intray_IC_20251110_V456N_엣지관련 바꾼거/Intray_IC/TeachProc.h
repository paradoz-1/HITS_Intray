#if !defined(AFX_TEACHPROC_H__E03BFC52_E89B_45B2_B5D8_B69E5CC889F0__INCLUDED_)
#define AFX_TEACHPROC_H__E03BFC52_E89B_45B2_B5D8_B69E5CC889F0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TeachProc.h : header file
//
/////////////////////////////////////////////////////////////////////////////
// CTeachProc window
#include "MyTracker.h"
#include "MyTracker2.h"
#include "Proc.h"
#include "EasyObject.h"
class CTeachProc : public CProc
{
// Construction
public:
	CTeachProc();
	
	// Attributes
public:
	//Front Q/C Vision
	bool bCam0TeachMode;
	bool bCam1TeachMode;
	bool bInTeachMode;
	void SetMask(CRect r, BYTE* Img, int ImgXsize, int ImgYsize);
	bool MarkAreaTeach();
	bool MarkAreaAutoTeach();	//dihans_131109 , 기존 MarkAreaTeach(); 는 메뉴얼티칭시 사용.
	void BuildReferImg(BYTE* pImg,box b);
	void BuildOcrReferImg(BYTE* pImg,box b);
	bool GetCam0GridUseMode();
	bool GetCam1GridUseMode();
	bool GetCam2GridUseMode();
	bool GetCam3GridUseMode();
	bool bGridTeachType;
	
	CMyTracker2* GetCam0GridTeachTrack();
	CMyTracker2* GetCam1GridTeachTrack();
	CMyTracker2* GetCam2GridTeachTrack();
	CMyTracker2* GetCam3GridTeachTrack();
	
	void SetCam0BallMapData(int ProNo);
	void SetCam1BallMapData(int ProNo);
	void SetCam2BallMapData(int ProNo);
	void SetCam3BallMapData(int ProNo);


	////Cam0 Mark
	bool bPreAlignTeach,bSurfaceTeach,bMarkAreaTeach;
	bool bMaskAreaTeach;
	bool bUnitAreaTeach;
	//	bool       bOutTHRES;
	CMyTracker PreAlignTracker;//PreAlign
	CMyTracker SurfaceTracker;//표면 검사 
	CMyTracker MarkTracker;//표면 검사 
	CMyTracker MaskTracker;//Mask-Pin1 제거 
	CMyTracker UnitPitchTracker;//Mask-Pin1 제거 
//	CMyTracker MaskTracker[MASKNUM];//Mask-Pin1 제거

	box MarkBox;    //    
	
	BOOL bIsTeaching;
	////Cam1 Inlet 
	//bool bInTurnTeach,bAlignTeach,bXMarkTeach;
	//bool bInPacTeach;
	bool bInUnitAreaTeach;
	CMyTracker InUnitAreaTracker;

	bool bInUnitEdgeTeach;
	CMyTracker InUnitEdgeTracker;
	//JW_171127 , FinalEdge티칭
	bool bOutUnitEdgeTeach;
	CMyTracker OutUnitEdgeTracker;
	//JW MarkOCR , 티칭
	bool bMarkOCRTeach;
	CMyTracker MarkOCRTracker;
	bool bIdAreaTeach;
	CMyTracker IdAreaTracker;

	bool bOcrAreaTeach;
	CMyTracker OcrAreaTracker;

	bool bOcrCharSize;
	CMyTracker OcrCharTracker;

	bool bInMarkAreaTeach;
	CMyTracker InMarkAreaTeach;

	//dihans_131113 , 오토 티칭시 사용할 OCR 임시 영역.
	CRect m_rcOcr;
	BOOL m_bPreStartPos;
	

	//////////////////////////////////////////////////////////////////////////
	
	CMyTracker InTHRES;
	bool       bInTHRES;

	CMyTracker OutTHRES;
	bool       bOutTHRES;
	//////////////////////////////////////////////////////////////////////////
	CRect InletPixelSumRECT;    //
	int NowMaskIndex;
	int NowMarkIndex;
	/*
	CMyTracker InTurnTracker;       //Turn/Reverse
	CMyTracker InPacSizeTracker;    //Turn/Reverse
	CMyTracker InAlignTracker;		 //X-Mark Alignment
	CMyTracker InXMarkTracker;		 //X-Mark 영역 지정 
	*/
	BOOL bEndLinediff;
	
	

// Operations
public:
	 void PrsTrackerPosConfirm(CRect* pRect);
	 void TrackerPosConfirm(CRect* pRect,int ImgSizeX,int ImgSizeY);
     void TrackerInitialize(CMyTracker* pTrack);
	 void TrackerInitialize(CMyTracker2* pTrack);
     void DisplayTracker(CMyTracker* pTrack,CDC *pDC, int hs, int vs, float scale);
	 void DisplayTracker(CMyTracker2* pTrack,CDC *pDC, int hs, int vs, float scale);
	 void ShowTracker(CDC* pDC,int hs,int vs,float scale,int Cam);
     bool GetCam0TeachMode();
	 bool GetCam1TeachMode();
	 bool GetCam2TeachMode();
	 bool GetCam3TeachMode();

	 CMyTracker* GetCam0CurTeachTrack();
	 CMyTracker* GetCam1CurTeachTrack();
	 CMyTracker* GetCam2CurTeachTrack();
	 CMyTracker* GetCam3CurTeachTrack();


 	
     void DeflateRect(CRect* r);
	 void TrackerPositionAdjust0();
	 void TrackerPositionAdjust1();
	 void TrackerPositionAdjust2();
	 void TrackerPositionAdjust3();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTeachProc)
	//}}AFX_VIRTUAL

// Implementation
public:
	_FPOINT GetLineGaugePoint(int Cam,int Type, CRect realr, int ESearchDir,int ESearchType,double* slope,BYTE Thres);

	void ShowUnitArea();
	void MakeBboxRefer();
	void SetGridTeachType(bool bType);
	
	void Cam0SetTeachData(int hs,int vs,float scale);
	void Cam1SetTeachData(int hs,int vs,float scale);
	void Cam2SetTeachData(int hs,int vs,float scale);
	void Cam3SetTeachData(int hs,int vs,float scale);

	void Cam0FlagInitial();
	void Cam1FlagInitial();
	void Cam2FlagInitial();
	void Cam3FlagInitial();
    bool CalcuIntersectionPoint(CRect r1,_FPOINT fp1,CRect r2,_FPOINT fp2,double s1,double s2,_FPOINT* Resp);
     void calcintersection(double *V1, double *V2, double *V3, double *V4, double *X);
 
	void Init();
	virtual ~CTeachProc();

	// Generated message map functions
protected:
	//{{AFX_MSG(CTeachProc)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TEACHPROC_H__E03BFC52_E89B_45B2_B5D8_B69E5CC889F0__INCLUDED_)
