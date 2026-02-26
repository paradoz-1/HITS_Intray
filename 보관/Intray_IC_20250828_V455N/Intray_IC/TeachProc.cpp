// TeachProc.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "TeachProc.h"
#include "EasyObject.h"
#include "SdProc.h"
#include "EDGE_BOXSIZE.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


/////////////////////////////////////////////////////////////////////////////
// CTeachProc
#define     ANGLE_PI      3.141526535
#include "math.h"
CTeachProc::CTeachProc()
{

     bPreAlignTeach=bSurfaceTeach=bMarkAreaTeach=false;
	 bMaskAreaTeach=false;
	 bUnitAreaTeach=false;
	 //bInTurnTeach=bAlignTeach=bXMarkTeach=false;
	 //bInPacTeach=false;
	 bCam0TeachMode=false;
	 bCam1TeachMode=false;

	 bInUnitAreaTeach =false;
	 bInUnitEdgeTeach =false;
	 bOutUnitEdgeTeach = false;
	 bMarkOCRTeach = false;
	 bIdAreaTeach=false;
	 bOcrAreaTeach=false;
	 bOcrCharSize = false;
	 bInMarkAreaTeach = false;
	 bOutTHRES = false;
	 bInTHRES = false;
	 NowMaskIndex=0;
	 NowMarkIndex=0;
	 bIsTeaching = FALSE;
	 bEndLinediff = FALSE;
}

CTeachProc::~CTeachProc()
{
//	AfxMessageBox("CTeachProc");
}


BEGIN_MESSAGE_MAP(CTeachProc, CProc)
	//{{AFX_MSG_MAP(CTeachProc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CTeachProc message handlers

void CTeachProc::TrackerInitialize(CMyTracker* pTrack)
{
     pTrack->m_rect.left = 0;
	 pTrack->m_rect.top =  0;
	 pTrack->m_rect.right = 120;
	 pTrack->m_rect.bottom =120;
  	 //pTrack->GetTrueRect(&rectTrue1);
	 pTrack->m_nStyle &= ~CRectTracker::dottedLine;
	 pTrack->m_nStyle ^= CRectTracker::solidLine;
	 pTrack->m_nStyle &= ~CRectTracker::resizeOutside;
	 pTrack->m_nStyle ^= CRectTracker::resizeInside;
	 pTrack->m_nHandleSize =6;
}


void CTeachProc::TrackerInitialize(CMyTracker2* pTrack)
{
     pTrack->m_rect.left = 0;
	 pTrack->m_rect.top =  0;
	 pTrack->m_rect.right = 120;
	 pTrack->m_rect.bottom =120;
  	 //pTrack->GetTrueRect(&rectTrue1);
	 pTrack->m_nStyle &= ~CRectTracker::dottedLine;
	 pTrack->m_nStyle ^= CRectTracker::solidLine;
	 pTrack->m_nStyle &= ~CRectTracker::resizeOutside;
	 pTrack->m_nStyle ^= CRectTracker::resizeInside;
	 pTrack->m_nHandleSize =6;
}


void CTeachProc::Init()
{
	//Inlet/Outlet Tracker Initialize 
	TrackerInitialize(&InUnitAreaTracker);
	TrackerInitialize(&IdAreaTracker);
	TrackerInitialize(&OcrAreaTracker);
	TrackerInitialize(&OcrCharTracker);
	TrackerInitialize(&InMarkAreaTeach);
	TrackerInitialize(&InTHRES);
	TrackerInitialize(&InUnitEdgeTracker);

	//Outlet
	TrackerInitialize(&PreAlignTracker);    
	TrackerInitialize(&SurfaceTracker);
	TrackerInitialize(&MarkTracker);
	TrackerInitialize(&MaskTracker);
	TrackerInitialize(&UnitPitchTracker);
	TrackerInitialize(&OutTHRES);
	TrackerInitialize(&OutUnitEdgeTracker);
	TrackerInitialize(&MarkOCRTracker);

/*
	 for(int i=0; i<MASKNUM; i++)
		 TrackerInitialize(&MaskTracker[i]);	
*/
}


void CTeachProc::Cam0FlagInitial()
{
	bPreAlignTeach =bSurfaceTeach =bMarkAreaTeach =false;
	bOutUnitEdgeTeach = false;
	bMarkOCRTeach = false;
	bMaskAreaTeach =false;
	bUnitAreaTeach =false;
	bOutTHRES = false;
}


//Inlet Teach Flag Initial
void CTeachProc::Cam1FlagInitial()
{
	//bInTurnTeach =bAlignTeach =bXMarkTeach =false;
	//bInPacTeach =false;
	 bInUnitAreaTeach=false;	 
	 bInUnitEdgeTeach=false;
	 bIdAreaTeach=false;
	 bOcrAreaTeach=false;
	 bOcrCharSize = false;
	 bInMarkAreaTeach = false;
	 bInTHRES = false;
}


void CTeachProc::Cam2FlagInitial()
{
    
}

void CTeachProc::Cam3FlagInitial()
{
    
}

void CTeachProc::ShowTracker(CDC *pDC, int hs, int vs, float scale,int Cam)
{
	if(Cam == 0)    //Mark
    {
        if(bPreAlignTeach)
		{
			DisplayTracker(&PreAlignTracker,pDC,hs,vs,scale);
			ShowUnitArea();
		}
		if(bSurfaceTeach)
			DisplayTracker(&SurfaceTracker,pDC,hs,vs,scale);
		if(bMarkAreaTeach)
			DisplayTracker(&MarkTracker,pDC,hs,vs,scale);
		if(bMaskAreaTeach)
			DisplayTracker(&MaskTracker,pDC,hs,vs,scale);
		if(bUnitAreaTeach)
			DisplayTracker(&UnitPitchTracker,pDC,hs,vs,scale);
		if(bOutTHRES)	   DisplayTracker(&OutTHRES,pDC, hs, vs, scale);
		if(bOutUnitEdgeTeach)	   
			DisplayTracker(&OutUnitEdgeTracker,pDC, hs, vs, scale);
		if(bMarkOCRTeach)	   
			DisplayTracker(&MarkOCRTracker,pDC, hs, vs, scale);
	}
		
	if(Cam == 1)    //Inlet 
	{	
		if(bInUnitAreaTeach)   DisplayTracker(&InUnitAreaTracker,pDC, hs, vs, scale);
		if(bIdAreaTeach)	   DisplayTracker(&IdAreaTracker,pDC, hs, vs, scale);
		if(bOcrAreaTeach)	   DisplayTracker(&OcrAreaTracker,pDC, hs, vs, scale);
		if(bOcrCharSize)	   DisplayTracker(&OcrCharTracker,pDC, hs, vs, scale);
		if(bInMarkAreaTeach)	   DisplayTracker(&InMarkAreaTeach,pDC, hs, vs, scale);
		if(bInTHRES)	   DisplayTracker(&InTHRES,pDC, hs, vs, scale);
		if(bInUnitEdgeTeach)	   DisplayTracker(&InUnitEdgeTracker,pDC, hs, vs, scale);
	}
	
	if(Cam==2)
	{
		
	}
	
	if(Cam==3)
	{
		
	}
	
}

bool CTeachProc::GetCam0TeachMode()
{     
	//if(bFrontBigBallQCTeach)			return true;
	if(bPreAlignTeach) return true;
	if(bSurfaceTeach)  return true;
	if(bMarkAreaTeach) return true;
	if(bMaskAreaTeach) return true;
	if(bUnitAreaTeach) return true;
	if(bOutTHRES) return true;	
	if(bOutUnitEdgeTeach)	return true;
	if(bMarkOCRTeach)	return true;
	return false;
}


bool CTeachProc::GetCam1TeachMode()
{
	if(bInUnitAreaTeach)	return true;
	if(bInUnitEdgeTeach)	return true;
	if(bIdAreaTeach)		return true;
	if(bOcrAreaTeach)		return true;
	if(bOcrCharSize)		return true;
	if(bInMarkAreaTeach)		return true;
	if(bInTHRES)		return true;
	return false;
}


bool CTeachProc::GetCam2TeachMode()
{
     
	// if(bRearBigBallQCTeach)         return true;
	 //if(bRearSmallBallQCTeach1)        return true;
	 //if(bRearSmallBallQCTeach2)        return true;
	 
	
	 
	 return false;
}

bool CTeachProc::GetCam3TeachMode()
{
     
	 //if(bBigTool1stPrsTeach)         return true;
	
	 return false;
}

void CTeachProc::DisplayTracker(CMyTracker* pTrack,CDC *pDC, int hs, int vs, float scale)
{
       pTrack->Draw(pDC,hs,vs,scale);
}
void CTeachProc::DisplayTracker(CMyTracker2* pTrack,CDC *pDC, int hs, int vs, float scale)
{
       pTrack->Draw(pDC,hs,vs,scale);
}

CMyTracker* CTeachProc::GetCam0CurTeachTrack()
{
     //if(bFrontBigBallQCTeach)         return &FrontBigBallQCTracker;
	 
	 if(bPreAlignTeach)  return &PreAlignTracker;
	 if(bSurfaceTeach)   return &SurfaceTracker;
	 if(bMarkAreaTeach)  return &MarkTracker;
//	 if(bMaskAreaTeach)  return &MaskTracker[NowMaskIndex];
	 if(bMaskAreaTeach)  return &MaskTracker;
	 if(bUnitAreaTeach)  return &UnitPitchTracker;
	 if(bOutTHRES)  return &OutTHRES;
	 if(bOutUnitEdgeTeach)	return &OutUnitEdgeTracker;
	 if(bMarkOCRTeach)	return &MarkOCRTracker;
	 return NULL;
}

CMyTracker* CTeachProc::GetCam1CurTeachTrack()
{
	if(bInUnitAreaTeach)	return &InUnitAreaTracker;
	if(bInUnitEdgeTeach)	return &InUnitEdgeTracker;
	if(bIdAreaTeach)		return &IdAreaTracker;
	if(bOcrAreaTeach)		return &OcrAreaTracker;
	if(bInMarkAreaTeach)		return &InMarkAreaTeach;
	if(bInTHRES)		return &InTHRES;
//	if(bOcrCharSize)		return &OcrCharTracker;     Tracker;
	/*
	 if(bInTurnTeach) return &InTurnTracker;
	 if(bAlignTeach)  return &InAlignTracker;
	 if(bXMarkTeach)  return &InXMarkTracker;
	 if(bInPacTeach)  return &InPacSizeTracker;
	 */

	 return NULL;
}


CMyTracker* CTeachProc::GetCam2CurTeachTrack()
{
     //if(bRearBigBallQCTeach)          return &RearBigBallQCTracker;
	
	 return NULL;
}

CMyTracker* CTeachProc::GetCam3CurTeachTrack()
{
     //if(bBigTool1stPrsTeach)          return &BigTool1stPrsTracker;
	

	 return NULL;
}

bool CTeachProc::GetCam0GridUseMode()
{
    
   return false;
}

bool CTeachProc::GetCam1GridUseMode()
{
  

   return false;
}

bool CTeachProc::GetCam2GridUseMode()
{
  

   return false;
}
bool CTeachProc::GetCam3GridUseMode()
{

return false;
}


CMyTracker2* CTeachProc::GetCam0GridTeachTrack()
{

     
 
	return NULL;
}

CMyTracker2* CTeachProc::GetCam1GridTeachTrack()
{

	return NULL;
}

CMyTracker2* CTeachProc::GetCam2GridTeachTrack()
{

	return NULL;
}

CMyTracker2* CTeachProc::GetCam3GridTeachTrack()
{

	return NULL;
}


//Tracker Overflow Check
void CTeachProc::TrackerPosConfirm(CRect* pRect,int ImgSizeX,int ImgSizeY)
{
	if(pRect->Width() < 3)// || (MarkPkg.Tracker[i].Width()>IMAGE_X_SIZE1))
	{
		pRect->left   =ImgSizeX/2 -100;
		pRect->top    =ImgSizeY/2 -100;
		pRect->right  =ImgSizeX/2 +100;
		pRect->bottom =ImgSizeY/2 +100;
	}
	if(pRect->Height() < 3)// || (MarkPkg.Tracker[i].Height()>IMAGE_Y_SIZE1))
	{
		pRect->left   =ImgSizeX/2 -100;
		pRect->top    =ImgSizeY/2 -100;
		pRect->right  =ImgSizeX/2 +100;
		pRect->bottom =ImgSizeY/2 +100;
	}

	//if(pRect->left < 0)    pRect->left =0;
	//if(pRect->top  < 0)    pRect->top  =0;
	//if(pRect->right  >= ImgSizeX)    pRect->right =ImgSizeX -50;
	//if(pRect->bottom >= ImgSizeY)    pRect->right =ImgSizeY -50;

	//Tracker 안보이는 것을 방지하기 위해 
	if((pRect->left < 0) || (pRect->top < 0) || (pRect->right < 0) || (pRect->bottom < 0))
	{
		pRect->left   =ImgSizeX/2 -100;
		pRect->top    =ImgSizeY/2 -100;
		pRect->right  =ImgSizeX/2 +100;
		pRect->bottom =ImgSizeY/2 +100;
	}
	if((pRect->left > ImgSizeX) || (pRect->top > ImgSizeY) || (pRect->right > ImgSizeX) || (pRect->bottom > ImgSizeY))
	{
		pRect->left   =ImgSizeX/2 -100;
		pRect->top    =ImgSizeY/2 -100;
		pRect->right  =ImgSizeX/2 +100;
		pRect->bottom =ImgSizeY/2 +100;
	}		
}



void CTeachProc::PrsTrackerPosConfirm(CRect* pRect)
{
       if(pRect->Width()<10)// || (MarkPkg.Tracker[i].Width()>IMAGE_X_SIZE1))
		{
			 pRect->left  =IMAGE_X_SIZE1/2-30;
			 pRect->top   =IMAGE_Y_SIZE1/2-30;
			 pRect->right =IMAGE_X_SIZE1/2+30;
			 pRect->bottom=IMAGE_Y_SIZE1/2+30;
		}
		if(pRect->Height()<10)// || (MarkPkg.Tracker[i].Height()>IMAGE_Y_SIZE1))
		{
			 pRect->left  =IMAGE_X_SIZE1/2-30;
			 pRect->top   =IMAGE_Y_SIZE1/2-30;
			 pRect->right =IMAGE_X_SIZE1/2+30;
			 pRect->bottom=IMAGE_Y_SIZE1/2+30;
		}

		if(pRect->left<10) pRect->left =0;
		if(pRect->top<10) pRect->top =0;

		if(pRect->right>=IMAGE_X_SIZE1)  pRect->right=IMAGE_X_SIZE1;//추후 보완 
		if(pRect->bottom>=IMAGE_Y_SIZE1) pRect->right=IMAGE_Y_SIZE1;//추후 보완 
	
}

void CTeachProc::DeflateRect(CRect* r)
{ 
   r->left   +=1;
   r->top    +=1;
   r->right  -=0;
   r->bottom -=0;
}


//Marking Tracker Setting 
void CTeachProc::TrackerPositionAdjust0()
{
	CRect rd =CRect(2, 2, 1, 1);
	CString strRoiName[5];
	strRoiName[0] ="Angle Line ROI";
	strRoiName[1] ="Angle Match ROI";
	strRoiName[2] ="Mark ROI";
	strRoiName[3] ="Mask ROI";
	strRoiName[4] ="Pkg Pitch ROI";
	
	TrackerPosConfirm(&theApp.MarkPkg.PreAlignTrack, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);
	rd.DeflateRect(&theApp.MarkPkg.PreAlignTrack);
	PreAlignTracker.FirstIniRect =theApp.MarkPkg.PreAlignTrack;
	PreAlignTracker.InitalRect   =theApp.MarkPkg.PreAlignTrack;
	PreAlignTracker.m_rect       =theApp.MarkPkg.PreAlignTrack;
	PreAlignTracker.strRoi       =strRoiName[0];
	PreAlignTracker.Color        =F_TRACKER;
	
	TrackerPosConfirm(&theApp.MarkPkg.SurfaceTrack, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);
	rd.DeflateRect(&theApp.MarkPkg.SurfaceTrack);
	SurfaceTracker.FirstIniRect =theApp.MarkPkg.SurfaceTrack;
	SurfaceTracker.InitalRect   =theApp.MarkPkg.SurfaceTrack;
	SurfaceTracker.m_rect       =theApp.MarkPkg.SurfaceTrack;
	SurfaceTracker.strRoi       =strRoiName[1];
	SurfaceTracker.Color        =F_TRACKER;
	
	TrackerPosConfirm(&theApp.MarkPkg.MarkTrack, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);
	rd.DeflateRect(&theApp.MarkPkg.MarkTrack);
	MarkTracker.FirstIniRect =theApp.MarkPkg.MarkTrack;
	MarkTracker.InitalRect   =theApp.MarkPkg.MarkTrack;
	MarkTracker.m_rect       =theApp.MarkPkg.MarkTrack;
	MarkTracker.strRoi       =strRoiName[2];
	MarkTracker.Color        =F_TRACKER;
		
	TrackerPosConfirm(&theApp.MarkPkg.MaskTrack, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);
	rd.DeflateRect(&theApp.MarkPkg.MaskTrack);
	MaskTracker.FirstIniRect =theApp.MarkPkg.MaskTrack;
	MaskTracker.InitalRect   =theApp.MarkPkg.MaskTrack;
	MaskTracker.m_rect       =theApp.MarkPkg.MaskTrack;
	MaskTracker.strRoi       =strRoiName[3];
	MaskTracker.Color        =F_TRACKER;

    for(int i=0; i<MASKNUM; i++)
	{
	
	/*	TrackerPosConfirm(&theApp.MarkPkg.OutMaskTrack[i], IMAGE_X_SIZE1, IMAGE_Y_SIZE1);
		rd.DeflateRect(&theApp.MarkPkg.OutMaskTrack[i]);
		MaskTracker[i].FirstIniRect =theApp.MarkPkg.OutMaskTrack[i];
		MaskTracker[i].InitalRect   =theApp.MarkPkg.OutMaskTrack[i];
		MaskTracker[i].m_rect       =theApp.MarkPkg.OutMaskTrack[i];
		MaskTracker[i].strRoi       =strRoiName[3];
		MaskTracker[i].Color        =F_TRACKER;
	*/
	}
	
	TrackerPosConfirm(&theApp.MarkPkg.UnitPitchTrack, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);
	rd.DeflateRect(&theApp.MarkPkg.UnitPitchTrack);
	UnitPitchTracker.FirstIniRect =theApp.MarkPkg.UnitPitchTrack;
	UnitPitchTracker.InitalRect   =theApp.MarkPkg.UnitPitchTrack;
	UnitPitchTracker.m_rect       =theApp.MarkPkg.UnitPitchTrack;
	UnitPitchTracker.strRoi       =strRoiName[4];
	UnitPitchTracker.Color        =F_TRACKER;

	TrackerPosConfirm(&theApp.MarkPkg.OutTHRESTracker, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);
	rd.DeflateRect(&theApp.MarkPkg.UnitPitchTrack);
	OutTHRES.FirstIniRect =theApp.MarkPkg.OutTHRESTracker;
	OutTHRES.InitalRect   =theApp.MarkPkg.OutTHRESTracker;
	OutTHRES.m_rect       =theApp.MarkPkg.OutTHRESTracker;
	OutTHRES.strRoi       = "OutLet THRESHOLD ROI";
	OutTHRES.Color        =F_TRACKER;	
	TrackerPosConfirm(&theApp.MarkPkg.OutUnitEdgeTrack, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);
	rd.DeflateRect(&theApp.MarkPkg.OutUnitEdgeTrack);
	OutUnitEdgeTracker.FirstIniRect =theApp.MarkPkg.OutUnitEdgeTrack;
	OutUnitEdgeTracker.InitalRect   =theApp.MarkPkg.OutUnitEdgeTrack;
	OutUnitEdgeTracker.m_rect       =theApp.MarkPkg.OutUnitEdgeTrack;
	OutUnitEdgeTracker.strRoi       = "UnitEdgeBox";
	OutUnitEdgeTracker.Color        =F_TRACKER;
	TrackerPosConfirm(&theApp.MarkPkg.MarkOCRTrack, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);
	rd.DeflateRect(&theApp.MarkPkg.MarkOCRTrack);
	MarkOCRTracker.FirstIniRect =theApp.MarkPkg.MarkOCRTrack;
	MarkOCRTracker.InitalRect   =theApp.MarkPkg.MarkOCRTrack;
	MarkOCRTracker.m_rect       =theApp.MarkPkg.MarkOCRTrack;
	MarkOCRTracker.strRoi       = "MarkOCRBox";
	MarkOCRTracker.Color        =F_TRACKER;
}


//Inlet Tracker Setting 
void CTeachProc::TrackerPositionAdjust1()
{
    CRect rd =CRect(2, 2, 1, 1);
	CString strRoiName[4];
	strRoiName[0] ="PATTERN_ROI";
	strRoiName[1] ="PaCKAGE SIZE_ROI";
	//strRoiName[2] ="PIXEL SUM RATIO_ROI";
	strRoiName[2] ="SELECT MARK_ROI";    
	strRoiName[3] ="CHARACTER SIZE";



	//Unit Area Teach
	TrackerPosConfirm(&theApp.MarkPkg.InUnitPitchTrack, IMAGE_X_SIZE2, IMAGE_Y_SIZE2);
	rd.DeflateRect(&theApp.MarkPkg.InUnitPitchTrack);
	InUnitAreaTracker.FirstIniRect =theApp.MarkPkg.InUnitPitchTrack;
	InUnitAreaTracker.InitalRect   =theApp.MarkPkg.InUnitPitchTrack;
	InUnitAreaTracker.m_rect       =theApp.MarkPkg.InUnitPitchTrack;
	InUnitAreaTracker.strRoi       ="UnitAreaBox";
	InUnitAreaTracker.Color        =F_TRACKER;

	//Edge Area Teach
	TrackerPosConfirm(&theApp.MarkPkg.InUnitEdgeTrack, IMAGE_X_SIZE2, IMAGE_Y_SIZE2);
	rd.DeflateRect(&theApp.MarkPkg.InUnitEdgeTrack);
	InUnitEdgeTracker.FirstIniRect = theApp.MarkPkg.InUnitEdgeTrack;
	InUnitEdgeTracker.InitalRect   = theApp.MarkPkg.InUnitEdgeTrack;
	InUnitEdgeTracker.m_rect       = theApp.MarkPkg.InUnitEdgeTrack;
	InUnitEdgeTracker.strRoi       = "UnitEdgeBox";
	InUnitEdgeTracker.Color        = F_TRACKER;

	TrackerPosConfirm(&theApp.MarkPkg.IdAreaTrack, IMAGE_X_SIZE2, IMAGE_Y_SIZE2);
	rd.DeflateRect(&theApp.MarkPkg.IdAreaTrack);
	IdAreaTracker.FirstIniRect =theApp.MarkPkg.IdAreaTrack;
	IdAreaTracker.InitalRect   =theApp.MarkPkg.IdAreaTrack;
	IdAreaTracker.m_rect       =theApp.MarkPkg.IdAreaTrack;
	IdAreaTracker.strRoi       ="Id Area";
	IdAreaTracker.Color        =F_TRACKER;

	TrackerPosConfirm(&theApp.MarkPkg.OcrAreaTrack, IMAGE_X_SIZE2, IMAGE_Y_SIZE2);
	rd.DeflateRect(&theApp.MarkPkg.OcrAreaTrack);
	OcrAreaTracker.FirstIniRect =theApp.MarkPkg.OcrAreaTrack;
	OcrAreaTracker.InitalRect   =theApp.MarkPkg.OcrAreaTrack;
	OcrAreaTracker.m_rect       =theApp.MarkPkg.OcrAreaTrack;
	OcrAreaTracker.strRoi       ="OCR Area";
	OcrAreaTracker.Color        =F_TRACKER;

	TrackerPosConfirm(&theApp.MarkPkg.OcrCharTrack, IMAGE_X_SIZE2, IMAGE_Y_SIZE2);
	rd.DeflateRect(&theApp.MarkPkg.OcrCharTrack);
	OcrCharTracker.FirstIniRect =theApp.MarkPkg.OcrCharTrack;
	OcrCharTracker.InitalRect   =theApp.MarkPkg.OcrCharTrack;
	OcrCharTracker.m_rect       =theApp.MarkPkg.OcrCharTrack;
	OcrCharTracker.strRoi       ="OCR Character Size";
	OcrCharTracker.Color        =F_TRACKER;

	TrackerPosConfirm(&theApp.MarkPkg.InMarkAreaTeachTracker, IMAGE_X_SIZE2, IMAGE_Y_SIZE2);
	rd.DeflateRect(&theApp.MarkPkg.InMarkAreaTeachTracker);
	InMarkAreaTeach.FirstIniRect =theApp.MarkPkg.InMarkAreaTeachTracker;
	InMarkAreaTeach.InitalRect   =theApp.MarkPkg.InMarkAreaTeachTracker;
	InMarkAreaTeach.m_rect       =theApp.MarkPkg.InMarkAreaTeachTracker;
	InMarkAreaTeach.strRoi       ="Inlet Mark Exstence ROI";
	InMarkAreaTeach.Color        =F_TRACKER;

	TrackerPosConfirm(&theApp.MarkPkg.InTHRESTracker, IMAGE_X_SIZE2, IMAGE_Y_SIZE2);
	rd.DeflateRect(&theApp.MarkPkg.InTHRESTracker);
	InTHRES.FirstIniRect =theApp.MarkPkg.InTHRESTracker;
	InTHRES.InitalRect   =theApp.MarkPkg.InTHRESTracker;
	InTHRES.m_rect       =theApp.MarkPkg.InTHRESTracker;
	InTHRES.strRoi       ="Inlet THRESHOLD ROI";
	InTHRES.Color        =F_TRACKER;
}


void CTeachProc::TrackerPositionAdjust2()
{

}


void CTeachProc::TrackerPositionAdjust3()
{

}


void CTeachProc::BuildReferImg(BYTE* pImg,box b)
{
	int sx,sy,ex,ey; 
	int x,y;
	
	for(int i=0; i<pFrame1->MarkProc.sboxno[0]; i++)
	{

		if(i >199)    continue;  
		sx =theApp.MarkPkg.SboxAttr[0][i].x;
		sy =theApp.MarkPkg.SboxAttr[0][i].y;
		ex =sx +theApp.MarkPkg.SboxAttr[0][i].dx;
		ey =sy +theApp.MarkPkg.SboxAttr[0][i].dy;
		
		/*sx=pFrame1->MarkProc.CBox[i].x1;
		sy=pFrame1->MarkProc.CBox[i].y1;
		ex=pFrame1->MarkProc.CBox[i].x2;
		ey=pFrame1->MarkProc.CBox[i].y2;
		*/
		if(i > 199) 
		{
			pFrame1->MarkRefer.MaxCharNum =199;
			
			return;
		}

		pFrame1->MarkRefer.CharBox[i].x1 =sx -b.x1;
		pFrame1->MarkRefer.CharBox[i].y1 =sy -b.y1;
		pFrame1->MarkRefer.CharBox[i].x2 =pFrame1->MarkRefer.CharBox[i].x1 +theApp.MarkPkg.SboxAttr[0][i].dx;
		pFrame1->MarkRefer.CharBox[i].y2 =pFrame1->MarkRefer.CharBox[i].y1 +theApp.MarkPkg.SboxAttr[0][i].dy;
		for(x=sx; x<ex; x++)
		{
			for(y=sy; y<ey; y++)
			{
				if(x<=0 || y<=0)    continue;
				if(x>=IMAGE_X_SIZE1 || y>=IMAGE_Y_SIZE1)    continue;
				pImg[x +y*IMAGE_X_SIZE1] =theApp.MarkPkg.ErodeImage[x +y*IMAGE_X_SIZE1];    
			}
		}
		
	}

	pFrame1->MarkRefer.MaxCharNum =theApp.MarkPkg.Sboxno[0];

	CRect ReferRect;
    pFrame1->MarkRefer.GetClientRect(&ReferRect);
	float wSizeH = (float)ReferRect.Height();
	float wSizeW = (float)ReferRect.Width();
	wSizeH /= (b.y2-b.y1);
	wSizeW /= (b.x2-b.x1);
	if( wSizeH > wSizeW )
	{
			if(b.x2-b.x1 !=0)
			   pFrame1->MarkRefer.ScrScale  = ReferRect.Width()/float(b.x2-b.x1);
			else pFrame1->MarkRefer.ScrScale =0.5;

	}
    else		
	{
			if(b.y2-b.y1 !=0)
			   pFrame1->MarkRefer.ScrScale  = ReferRect.Height()/float(b.y2-b.y1);
			else pFrame1->MarkRefer.ScrScale =0.5;

	}
	
}

void CTeachProc::BuildOcrReferImg(BYTE* pImg,box b)
{
//	int sx,sy,ex,ey; 
//	int x,y;
	

	CRect OcrReferRect;
    pFrame1->OcrRefer.GetClientRect(&OcrReferRect);

	if(b.x2-b.x1>b.y2-b.y1)
	{
			if(b.x2-b.x1 !=0)
			   pFrame1->OcrRefer.ScrScale  = OcrReferRect.Width()/float(b.x2-b.x1);
			else pFrame1->OcrRefer.ScrScale =0.5;

	}
    else		
	{
			if(b.y2-b.y1 !=0)
			   pFrame1->OcrRefer.ScrScale  = OcrReferRect.Height()/float(b.y2-b.y1);
			else pFrame1->OcrRefer.ScrScale =0.5;

	}
	
}

/*
//dihans_131109 , bool CTeachProc::MarkAreaTeach() 원본
//Outlet Mark AutoTeach 
bool CTeachProc::MarkAreaTeach()
{
	int i =0, j =0;
	int UPitchX =theApp.MarkPkg.OutPkgPitchX; 
	int UPitchY =theApp.MarkPkg.OutPkgPitchY; 
	int ColNum  =theApp.MarkPkg.PkgCol;   
	int RowNum  =theApp.MarkPkg.PkgRow;    
	int sx =0, sy =0, dx =0, dy =0, cx =0, cy =0;
	box b;
	BYTE Gradient =0;
	memset(theApp.MarkPkg.ErodeImage, 0, IMAGE_X_SIZE1*IMAGE_Y_SIZE1);    
	if(pFrame1->bABoard)
	{
		memcpy(theApp.MarkPkg.ErodeImage, pFrame1->Board.InspImg1, IMAGE_X_SIZE1*IMAGE_Y_SIZE1);	
	}
	else
	{
		memcpy(theApp.MarkPkg.ErodeImage, pFrame1->MBoard.InspImg1, IMAGE_X_SIZE1*IMAGE_Y_SIZE1);	
	}
	
	
	if(pFrame1->AutoTeachDlg.m_ChkAutoTeach)   
	{
		pFrame1->MarkProc.m_AutoTeaching = (bool) pFrame1->AutoTeachDlg.m_ChkAutoTeach;

		
		int pos =0;				
		pos =theApp.MarkPkg.ManualTeachPkgPos;  
		short nRdx =0.0;//short(pFrame1->EFind.ResultX[MARK][PRE_ALIGN] -theApp.MarkPkg.AlignPt[MARK][PRE_ALIGN].x); 
		short nRdy =0.0;//short(pFrame1->EFind.ResultY[MARK][PRE_ALIGN] -theApp.MarkPkg.AlignPt[MARK][PRE_ALIGN].y); 
		box Ub =theApp.MarkPkg.OutUnitAreaBox[pos];    //Outlet Mark PreAlign 찾기에 성공한 Package Area
		//box XMarkBox; 
		int cx =0, cy =0; 
		cx =Ub.x1 +(Ub.x2 -Ub.x1)/2;
		cy =Ub.y1 +(Ub.y2 -Ub.y1)/2;

		box Surb;
		int nOx = 0, nOy = 0;

		Surb.x1 = theApp.MarkPkg.MarkTrack.left;
		Surb.y1 = theApp.MarkPkg.MarkTrack.top;
		Surb.x2 =Surb.x1 +theApp.MarkPkg.MarkTrack.Width();
		Surb.y2 =Surb.y1 +theApp.MarkPkg.MarkTrack.Height();
		pImgScrnView1->BorderRect(Surb, F_LIGHTGREEN);
		b =Surb;
		pFrame1->MarkProc.MarkSubBox =Surb;    //Surface Area 얻기.   
		theApp.MarkPkg.ManualTeachPkgPos =pos;
		pFrame1->AutoTeachDlg.m_ChkAutoTeach = false;
	
	}
	else    //Manual Teach 이면 
	{
		b.x1 =theApp.MarkPkg.MarkTeachBox.x1;    b.x2 =theApp.MarkPkg.MarkTeachBox.x2;    
		b.y1 =theApp.MarkPkg.MarkTeachBox.y1;    b.y2 =theApp.MarkPkg.MarkTeachBox.y2;
		
		pFrame1->MarkProc.MarkSubBox =b;    //Surface Area 얻기. 
		pImgScrnView1->BorderRect(b, F_LIGHTGREEN);
	}

	box rTb;
	int no =0, BoxNum =0, pno =0; 
	BYTE Threshold =0;
	if((b.x1 <= 0) || (b.y1 <= 0))    return false;
	if((b.x2 >= IMAGE_X_SIZE1) || (b.y2 >= IMAGE_Y_SIZE1))    return false;
  
	//Marking OutLine 찾기  
	box OutLineB;
	CRect m_NEWBAK_Mask;
	pFrame1->MarkProc.GetMarkOutLine(b, &OutLineB, (BYTE)theApp.MarkPkg.Threshold);
	pImgScrnView1->BorderRect(OutLineB, F_LIGHTBLUE);

	pFrame1->MarkProc.FindAutoThreshold(0, OutLineB);
	
	if(pFrame1->MarkProc.m_AutoTeaching)    //AutoTeaching 이면  
		Threshold =(BYTE)theApp.MarkPkg.AutoThreshold[0];
	else  
		Threshold =(BYTE)theApp.MarkPkg.Threshold;
	if(theApp.MarkPkg.bChkMask == TRUE)
	{
		m_NEWBAK_Mask.left = theApp.MarkPkg.MaskBox.x1;
		m_NEWBAK_Mask.top = theApp.MarkPkg.MaskBox.y1;
		m_NEWBAK_Mask.right = theApp.MarkPkg.MaskBox.x2;
		m_NEWBAK_Mask.bottom = theApp.MarkPkg.MaskBox.y2;
		if(pFrame1->bABoard)
		{
			SetMask(m_NEWBAK_Mask, pFrame1->Board.InspImg1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);    //Make Mask		
		}
		else
		{
			SetMask(m_NEWBAK_Mask, pFrame1->MBoard.InspImg1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);    //Make Mask	
		}
		
	}
	
	if(pFrame1->bABoard)
	{
		if(pFrame1->MarkProc.FindPatternLearning(0, OutLineB.x1, OutLineB.y1, OutLineB.x2, OutLineB.y2, pFrame1->Board.InspImg1, &rTb))  
		{
			return false;
		}
		
	}
	else
	{
		if(pFrame1->MarkProc.FindPatternLearning(0, OutLineB.x1, OutLineB.y1, OutLineB.x2, OutLineB.y2, pFrame1->MBoard.InspImg1, &rTb))  
		{
			return false;
		}
	
	}


	float x1,y1,x2,y2;
	x1 = pFrame1->EFind.ResultX[0][0];
	y1 = pFrame1->EFind.ResultY[0][0];

	x2 = pFrame1->EFind.ResultX[0][2];
	y2 = pFrame1->EFind.ResultY[0][2];

	theApp.MarkPkg.MarkAngleRef=pFrame1->MarkProc.Measure_degree2( x1, y1, x2,y2);
	//Character 나누는 함수 호출 
	pFrame1->MarkProc.CharSegmentationproc(0, OutLineB, Threshold);
	
	BYTE* ReferImg =new BYTE[IMAGE_X_SIZE1 *IMAGE_Y_SIZE1];
	memset(ReferImg, 0, IMAGE_X_SIZE1 *IMAGE_Y_SIZE1);
	
	box Refb;
	Refb.x1 =b.x1 -7;
	Refb.y1 =b.y1 -7;
	Refb.x2 =b.x2 +7;
	Refb.y2 =b.y2 +7;

	Refb.x2 -=((Refb.x2 -Refb.x1) %4);
	Refb.y2 -=((Refb.y2 -Refb.y1) %4);

	BuildReferImg(ReferImg, Refb);
	pFrame1->MarkRefer.ReBuildMarkReferImg(Refb, ReferImg);
	
	theApp.MarkPkg.MarkTeachBox  =b;
	theApp.MarkPkg.RMarkTeachBox =b;

	CString strXmarkGV;    // Xmark GV를 확인하기 위해 사용.
	//strXmarkGV.Format("X-M_GV:%d", Gradient);
	//pImgScrnView1->TextOut(theApp.MarkPkg.MarkTeachBox.x1, theApp.MarkPkg.MarkTeachBox.y1,
	//	strXmarkGV, F_YELLOW, F_YELLOW, 15);
	

	// Moonjean 
	if(ReferImg != NULL)
	{
		delete[] ReferImg;
		ReferImg =NULL;
	}
	
	if(pFrame1->MarkProc.m_AutoTeaching)    
	{
		theApp.MarkPkg.AlignPt[0][2].x =(float)pFrame1->EFind.ResultX[0][2];
		theApp.MarkPkg.AlignPt[0][2].y =(float)pFrame1->EFind.ResultY[0][2];
		
		pFrame1->MarkProc.FindUnitRealPosition(theApp.MarkPkg.ManualTeachPkgPos);    //Marking Reference Position을 얻는다.
	}

	return true;
	
}
*/


//bool CTeachProc::MarkAreaTeach()
//{
//	bEndLinediff = FALSE;
//	int i =0, j =0;
//	int UPitchX =theApp.MarkPkg.OutPkgPitchX; 
//	int UPitchY =theApp.MarkPkg.OutPkgPitchY; 
//	int ColNum  =theApp.MarkPkg.PkgCol;   
//	int RowNum  =theApp.MarkPkg.PkgRow;    
//	int sx =0, sy =0, dx =0, dy =0, cx =0, cy =0;
//	box b;
//	BYTE Gradient =0;
//	memset(theApp.MarkPkg.ErodeImage, 0, IMAGE_X_SIZE1*IMAGE_Y_SIZE1);    
//	if(pFrame1->bABoard)
//	{
//		memcpy(theApp.MarkPkg.ErodeImage, pFrame1->Board.InspImg1, IMAGE_X_SIZE1*IMAGE_Y_SIZE1);	
//	}
//	else
//	{
//		memcpy(theApp.MarkPkg.ErodeImage, pFrame1->MBoard.InspImg1, IMAGE_X_SIZE1*IMAGE_Y_SIZE1);	
//	}
//
//	{
//		b.x1 = theApp.MarkPkg.MarkTeachBox.x1;    b.x2 =theApp.MarkPkg.MarkTeachBox.x2;    
//		b.y1 = theApp.MarkPkg.MarkTeachBox.y1;    b.y2 =theApp.MarkPkg.MarkTeachBox.y2;
//		
//		pFrame1->MarkProc.MarkSubBox = b;    //Surface Area 얻기. 
//		pImgScrnView1->BorderRect(b, F_LIGHTGREEN);
//		bIsTeaching = TRUE;
//	}
//
//	CRect m_NEWBAK_Mask;
//	if(theApp.MarkPkg.bChkMask == TRUE)
//	{
//		int pno =0;
//		for(int j=0; j<theApp.MarkPkg.PkgRow; j++)
//		{
//			for(int i=0; i<theApp.MarkPkg.PkgCol; i++)
//			{
//				m_NEWBAK_Mask.left		=	theApp.MarkPkg.OutUnitAreaBox[pno].x1 + theApp.MarkPkg.nFinMaskLeftDist;	//Mask영역 설정방식 변경 (LayOut영역에서 지정된값만큼 안으로들어와 영역설정)
//				m_NEWBAK_Mask.top		=	theApp.MarkPkg.OutUnitAreaBox[pno].y1 + theApp.MarkPkg.nFinMaskTopDist;
//				m_NEWBAK_Mask.right		=	theApp.MarkPkg.OutUnitAreaBox[pno].x2 - theApp.MarkPkg.nFinMaskRightDist;
//				m_NEWBAK_Mask.bottom	=	theApp.MarkPkg.OutUnitAreaBox[pno].y2 - theApp.MarkPkg.nFinMaskBottomDist;
//
//				if(pFrame1->bABoard)
//				{
//					SetMask(m_NEWBAK_Mask, pFrame1->Board.InspImg1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);    //Make Mask		
//				}
//				else
//				{
//					SetMask(m_NEWBAK_Mask, pFrame1->MBoard.InspImg1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);    //Make Mask	
//				}
//				pno++;
//			}
//		}
//
//	}
//
//	box rTb;
//	int no =0, BoxNum =0, pno =0; 
//	BYTE Threshold =0;
//	if((b.x1 <= 0) || (b.y1 <= 0))    return false;
//	if((b.x2 >= IMAGE_X_SIZE1) || (b.y2 >= IMAGE_Y_SIZE1))    return false;
//  
//	//Marking OutLine 찾기  
//	box OutLineB;
////	CRect m_NEWBAK_Mask;
//	pFrame1->MarkProc.GetMarkOutLine(b, &OutLineB, (BYTE)theApp.MarkPkg.Threshold);
//	pImgScrnView1->BorderRect(OutLineB, F_LIGHTBLUE);
//
//	pFrame1->MarkProc.FindAutoThreshold(0, OutLineB);
//	
//	if(pFrame1->MarkProc.m_AutoTeaching)    //AutoTeaching 이면  
//		Threshold =(BYTE)theApp.MarkPkg.AutoThreshold[0];
//	else  
//		Threshold =(BYTE)theApp.MarkPkg.Threshold;
//
//	//if(theApp.MarkPkg.bChkMask == TRUE)
//	//{
//	//	m_NEWBAK_Mask.left = theApp.MarkPkg.MaskBox.x1;
//	//	m_NEWBAK_Mask.top = theApp.MarkPkg.MaskBox.y1;
//	//	m_NEWBAK_Mask.right = theApp.MarkPkg.MaskBox.x2;
//	//	m_NEWBAK_Mask.bottom = theApp.MarkPkg.MaskBox.y2;
//	//	if(pFrame1->bABoard)
//	//	{
//	//		SetMask(m_NEWBAK_Mask, pFrame1->Board.InspImg1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);    //Make Mask		
//	//	}
//	//	else
//	//	{
//	//		SetMask(m_NEWBAK_Mask, pFrame1->MBoard.InspImg1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);    //Make Mask	
//	//	}
//	//	
//	//}
//	
//	if(pFrame1->bABoard)
//	{
//		if(pFrame1->MarkProc.FindPatternLearning(0, OutLineB.x1, OutLineB.y1, OutLineB.x2, OutLineB.y2, pFrame1->Board.InspImg1, &rTb))  
//		{
//			return false;
//		}
//		
//	}
//	else
//	{
//		if(pFrame1->MarkProc.FindPatternLearning(0, OutLineB.x1, OutLineB.y1, OutLineB.x2, OutLineB.y2, pFrame1->MBoard.InspImg1, &rTb))  
//		{
//			return false;
//		}
//	
//	}
//
//
//	float x1,y1,x2,y2;
//	x1 = (float)pFrame1->EFind.ResultX[0][0];
//	y1 = (float)pFrame1->EFind.ResultY[0][0];
//
//	x2 = (float)pFrame1->EFind.ResultX[0][2];
//	y2 = (float)pFrame1->EFind.ResultY[0][2];
//
//	theApp.MarkPkg.MarkAngleRef= (float)(pFrame1->MarkProc.Measure_degree2( x1, y1, x2,y2));
//	//Character 나누는 함수 호출 
//	pFrame1->MarkProc.CharSegmentationproc(0, OutLineB, Threshold);
//	
//	BYTE* ReferImg =new BYTE[IMAGE_X_SIZE1 *IMAGE_Y_SIZE1];
//	memset(ReferImg, 0, IMAGE_X_SIZE1 *IMAGE_Y_SIZE1);
//	
//	box Refb;
//	Refb.x1 =b.x1 -7;
//	Refb.y1 =b.y1 -7;
//	Refb.x2 =b.x2 +7;
//	Refb.y2 =b.y2 +7;
//
//	Refb.x2 -=((Refb.x2 -Refb.x1) %4);
//	Refb.y2 -=((Refb.y2 -Refb.y1) %4);
//
//	BuildReferImg(ReferImg, Refb);
//	pFrame1->MarkRefer.ReBuildMarkReferImg(Refb, ReferImg);
//	
//	theApp.MarkPkg.MarkTeachBox  =b;
//	theApp.MarkPkg.RMarkTeachBox =b;
//
//	CString strXmarkGV;    // Xmark GV를 확인하기 위해 사용.
//	//strXmarkGV.Format("X-M_GV:%d", Gradient);
//	//pImgScrnView1->TextOut(theApp.MarkPkg.MarkTeachBox.x1, theApp.MarkPkg.MarkTeachBox.y1,
//	//	strXmarkGV, F_YELLOW, F_YELLOW, 15);
//	
//
//	// Moonjean 
//	if(ReferImg != NULL)
//	{
//		delete[] ReferImg;
//		ReferImg =NULL;
//	}
//	
//	if(pFrame1->MarkProc.m_AutoTeaching)
//	{
//		theApp.MarkPkg.AlignPt[0][2].x =(float)pFrame1->EFind.ResultX[0][2];
//		theApp.MarkPkg.AlignPt[0][2].y =(float)pFrame1->EFind.ResultY[0][2];
//		
//		pFrame1->MarkProc.FindUnitRealPosition(theApp.MarkPkg.ManualTeachPkgPos);    //Marking Reference Position을 얻는다.
//	}
//
//	return true;
//	
//}
//
//
//bool CTeachProc::MarkAreaAutoTeach()
//{
//	int i =0, j =0;
//	int UPitchX =theApp.MarkPkg.OutPkgPitchX; 
//	int UPitchY =theApp.MarkPkg.OutPkgPitchY; 
//	int ColNum  =theApp.MarkPkg.PkgCol;   
//	int RowNum  =theApp.MarkPkg.PkgRow;    
//	int sx =0, sy =0, dx =0, dy =0, cx =0, cy =0;
//	int nTeachChipCnt = 0;
//	int nCurTeachChipCnt = 0;
//	box rTb;
////	box b;
//	BYTE Gradient =0;
//	memset(theApp.MarkPkg.ErodeImage, 0, IMAGE_X_SIZE1*IMAGE_Y_SIZE1);    
//	if(pFrame1->bABoard)
//	{
//		memcpy(theApp.MarkPkg.ErodeImage, pFrame1->Board.InspImg1, IMAGE_X_SIZE1*IMAGE_Y_SIZE1);	
//	}
//	else
//	{
//		memcpy(theApp.MarkPkg.ErodeImage, pFrame1->MBoard.InspImg1, IMAGE_X_SIZE1*IMAGE_Y_SIZE1);	
//	}
//	
//	
//	int pos =0;	
//	box b;
//	int PkgNo = 0;
//	BOOL bBreak = FALSE;
//
//	BOOL Test_Mode = false;
//	if(pFrame1->bABoard)
//		Test_Mode = pFrame1->MBoard.Insp1.m_Out_TestMode;
//	else
//		Test_Mode = pFrame1->Board.Insp1.m_Out_TestMode;
//
//
//	pFrame1->MarkProc.m_AutoTeaching = (pFrame1->AutoTeachDlg.m_ChkAutoTeach==TRUE);
//
//	box OutLineB;
//	BYTE Threshold =0;
//
//	//----------------------자재개수 파악----------------------------20200406 JW (자재가 쌓이는 위치가 불규칙적이라, 정확한 자재개수 파악을위해 추가
//
//	if(nTeachChipCnt <= 0)
//	{
//		nTeachChipCnt = 1;
//	}
//
//	for(i = 0; i < theApp.MarkPkg.PkgRow; i++)
//	{
//		for(j = 0; j < theApp.MarkPkg.PkgCol; j++)
//		{
//			if(theApp.MarkPkg.bChkFinEmp == TRUE)
//			{
//				BOOL bEmptyPocket = false;
//
//				if(Test_Mode)
//				{
//					if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE && theApp.MarkPkg.bChkFinEmp == TRUE)
//					{
//						if(pFrame1->bABoard)
//							bEmptyPocket = pFrame1->Board.Insp1.Out_EmptyPocketInspection(i,j);
//						else
//							bEmptyPocket = pFrame1->MBoard.Insp1.Out_EmptyPocketInspection(i,j);
//					}
//					if(bEmptyPocket == TRUE)
//					{
//						//						PkgNo++;
//						continue;
//					}
//					else
//					{
//						nTeachChipCnt++;
//					}
//				}
//				else
//				{
//					if(pFrame1->bABoard)
//						bEmptyPocket = pFrame1->Board.Insp1.Out_EmptyPocketInspection(i,j);
//					else
//						bEmptyPocket = pFrame1->MBoard.Insp1.Out_EmptyPocketInspection(i,j);
//
//					if(bEmptyPocket == TRUE)
//					{
//						//						PkgNo++;
//						continue;
//					}
//					else
//					{
//						nTeachChipCnt++;
//					}
//				}
//			}
//		}
//	}
//	//-------------------------------------------------------------------------------------
//
//	for(i = 0; i < theApp.MarkPkg.PkgRow; i++)
//	{
//		for(j = 0; j < theApp.MarkPkg.PkgCol; j++)
//		{
//			BOOL bFinEdgeResult = false;
////--------------------------------Empty Check----------------------------------------------
//			if(theApp.MarkPkg.bChkFinEmp == TRUE)
//			{
//				BOOL bEmptyPocket = false;
//
//				if(Test_Mode)
//				{
//					if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE && theApp.MarkPkg.bChkFinEmp == TRUE)
//					{
//						if(pFrame1->bABoard)
//							bEmptyPocket = pFrame1->Board.Insp1.Out_EmptyPocketInspection(i,j);
//						else
//							bEmptyPocket = pFrame1->MBoard.Insp1.Out_EmptyPocketInspection(i,j);
//					}
//					if(bEmptyPocket == TRUE)
//					{
//						PkgNo++;
//						continue;
//					}
//				}
//				else
//				{
//					if(pFrame1->bABoard)
//						bEmptyPocket = pFrame1->Board.Insp1.Out_EmptyPocketInspection(i,j);
//					else
//						bEmptyPocket = pFrame1->MBoard.Insp1.Out_EmptyPocketInspection(i,j);
//
//					if(bEmptyPocket == TRUE)
//					{
//						// 						ErrorNo[j][i] = C_MARKSCRATCH;
//						// 						ErrorCnt++;
//						PkgNo++;
//						continue;
//					}
//				}
//			}
////----------------------------------------------------------------------------------------
////--------------------------------Edge Align Check----------------------------------------
//			if(Test_Mode)
//			{
//				if(theApp.MarkPkg.bChkFinEdge == TRUE && pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
//				{
//					if(pFrame1->bABoard)
//					{
//						bFinEdgeResult = pFrame1->Board.Insp1.InspFinEdge(i,j,0,0);
//					}
//					else
//						bFinEdgeResult = pFrame1->MBoard.Insp1.InspFinEdge(i,j,0,0);
//
//					if(bFinEdgeResult == FALSE)
//					{
//						PkgNo++;
//						continue;
//					}
//				}
//			}
//			else
//			{
//
//				if(theApp.MarkPkg.bChkFinEdge == TRUE)
//				{
//					if(pFrame1->bABoard)
//					{
//						bFinEdgeResult = pFrame1->Board.Insp1.InspFinEdge(i,j,0,0);
//					}
//					else
//					{
//						bFinEdgeResult = pFrame1->MBoard.Insp1.InspFinEdge(i,j,0,0);
//					}
//
//					if(bFinEdgeResult == FALSE)
//					{			
//						PkgNo++;
//						continue;
//					}
//				}
//
//			}
////----------------------------------------------------------------------------------------
//			//if( !pFrame1->MarkProc.FindAlign(PkgNo, j, i) )  
//			if( !pFrame1->MarkProc.FindAlignAutoTeach(PkgNo, j, i) )  
//			{
//				//pImgScrnView1->BorderRect(ResultBox[PkgNo], C_MARKALIGN_COLOR);
//				PkgNo++;			
//				continue;
//			}
//			else
//			{
//				b.x1 = (int)((int)pFrame1->EFind.ResultX[MARK][0] + theApp.MarkPkg.RefMarkDistX - (theApp.MarkPkg.MarkTrack.Width()/2  +0.5));
//				b.y1 = (int)((int)pFrame1->EFind.ResultY[MARK][0] + theApp.MarkPkg.RefMarkDistY - (theApp.MarkPkg.MarkTrack.Height()/2 +0.5));				
//				b.x2 = b.x1 +theApp.MarkPkg.MarkTrack.Width();
//				b.y2 = b.y1 +theApp.MarkPkg.MarkTrack.Height();	
//				
//				CRect rcTemp;
//				rcTemp.left = b.x1;
//				rcTemp.top = b.y1;
//				rcTemp.right = b.x2;
//				rcTemp.bottom = b.y2;
//			//----------------------------------------------------------------------------------------------------------
//				pos = PkgNo;  
//				short nRdx =0;
//				short nRdy =0;
//
//				int no =0, BoxNum =0, pno =0; 
//				Threshold =0;
//
//				if( (b.x1 <= 0) || (b.y1 <= 0) || (b.x1 >= IMAGE_X_SIZE1) || (b.y1 >= IMAGE_Y_SIZE1) )  
//				{
//					continue;
//				}
//
//				if( (b.x2 <= 0) || (b.y2 <= 0) || (b.x2 >= IMAGE_X_SIZE1) || (b.y2 >= IMAGE_Y_SIZE1))   
//				{
//					continue;
//				}
//				//-------------------------------Set Mask--------------------------------------
//				CRect m_NEWBAK_Mask;
//				if(theApp.MarkPkg.bChkMask == TRUE)
//				{
//					if(pFrame1->bABoard)
//					{
//						m_NEWBAK_Mask.left = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1 + theApp.MarkPkg.nFinMaskLeftDist;
//						m_NEWBAK_Mask.top = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1 + theApp.MarkPkg.nFinMaskTopDist;
//						m_NEWBAK_Mask.right = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x2 - theApp.MarkPkg.nFinMaskRightDist;
//						m_NEWBAK_Mask.bottom = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y2 - theApp.MarkPkg.nFinMaskBottomDist;
//
//						SetMask(m_NEWBAK_Mask, pFrame1->Board.InspImg1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);    //Make Mask		
//					}
//					else
//					{
//						if(theApp.MarkPkg.bChkFinEdge == FALSE)
//						{
//							m_NEWBAK_Mask.left = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1 + theApp.MarkPkg.nFinMaskLeftDist;
//							m_NEWBAK_Mask.top = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1 + theApp.MarkPkg.nFinMaskTopDist;
//							m_NEWBAK_Mask.right = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x2 - theApp.MarkPkg.nFinMaskRightDist;
//							m_NEWBAK_Mask.bottom = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y2 - theApp.MarkPkg.nFinMaskBottomDist;
//						}
//						else
//						{
//							m_NEWBAK_Mask.left = pFrame1->MBoard.Insp1.Out_ch_Rect.left + theApp.MarkPkg.nFinMaskLeftDist;
//							m_NEWBAK_Mask.top = pFrame1->MBoard.Insp1.Out_ch_Rect.top + theApp.MarkPkg.nFinMaskTopDist;
//							m_NEWBAK_Mask.right = pFrame1->MBoard.Insp1.Out_ch_Rect.right - theApp.MarkPkg.nFinMaskRightDist;
//							m_NEWBAK_Mask.bottom = pFrame1->MBoard.Insp1.Out_ch_Rect.bottom - theApp.MarkPkg.nFinMaskBottomDist;
//						}
//						SetMask(m_NEWBAK_Mask, pFrame1->MBoard.InspImg1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);    //Make Mask	
//					}
//
//				}
//				//---------------------------------------------------------------------------------------------------------------
//				//Marking OutLine 찾기  
//				CString strMsg;
//				strMsg.Format("[PGM] Auto Th Box : %d, %d, %d, %d", b.x1, b.y1, b.x2, b.y2);
//
//				pFrame1->MarkProc.FindAutoThreshold(0, b);
//
//				//dihans_131124 , 오토티칭시 th가 높으면 놓치는 것이 있으므로 차라리 낮추어서 오버킬로 함.
//				int nGvOffset = 0;
//
//				if( theApp.MarkPkg.AutoThreshold[0] < 60 )
//					nGvOffset = -10;
//				else
//					nGvOffset = -15;	
//
//				//하이테크는 문자간의 크기 차이가 많아 오프셋을 수정.
//				nGvOffset = 15;
//				Threshold = (BYTE)theApp.MarkPkg.AutoThreshold[0] + nGvOffset;	//+ 10;	
//
//				strMsg.Format("[PGM] AutoThreshold : %d + %d", theApp.MarkPkg.AutoThreshold[0],nGvOffset);
//
//				pFrame1->MarkProc.GetMarkOutLine(b, &OutLineB, Threshold);
//
//				if( OutLineB.x1 <= 0 || OutLineB.x1 >= IMAGE_X_SIZE1 || 
//					OutLineB.y1 <= 0 || OutLineB.y1 >= IMAGE_Y_SIZE1 || 
//					OutLineB.x2 <= 0 || OutLineB.x2 >= IMAGE_X_SIZE1 || 
//					OutLineB.y2 <= 0 || OutLineB.y2 >= IMAGE_Y_SIZE1 )
//				{
//					strMsg.Format("[PGM] AutoTeach OutLine Box Limit Over");
//					continue;
//				}
//
//				pImgScrnView1->BorderRect(OutLineB, F_LIGHTBLUE);
//			//---------------------------------------------------------------------------------
//				nCurTeachChipCnt++;	// 티칭 시도 횟수 (빈포켓의 경우 시도 안함)
//
////				float fCalcAngle = pFrame1->MBoard.Insp1.fTeachMarkAngle - pFrame1->MBoard.Insp1.fChipAngle;
//
//				float fCalcAngle = pFrame1->MarkProc.fMarkTeachAngle;
//
//				strMsg.Format("%.2f", fCalcAngle);
//				pImgScrnView1->TextOut(OutLineB.x2, OutLineB.y1,  strMsg, F_LIGHTGRAY, F_LIGHTGRAY, 10);
//
//				if( nTeachChipCnt <= nCurTeachChipCnt) //마지막 자재일 경우 그냥 Teaching 진행
//				{
//					pFrame1->MBoard.Insp1.fTeachChipAngle = pFrame1->MarkProc.fMarkTeachAngle;
//					//pFrame1->MBoard.Insp1.fChipAngle;
//				}
//				else
//				{
//					if( fabs(fCalcAngle) < theApp.MarkPkg.nFinTeachModelAngle )
//						pFrame1->MBoard.Insp1.fTeachChipAngle = pFrame1->MarkProc.fMarkTeachAngle;
//					else
//					{
//						CString msg;
//						msg.Format("Teach Model Angle NG, Model Angle = %.2f, Chip Angle = %.2f", pFrame1->MBoard.Insp1.fTeachMarkAngle, pFrame1->MBoard.Insp1.fChipAngle);
//						pFrame1->WriteLog(msg);
//						PkgNo++;
//						continue;
//					}
//				}
//				//------------------------------------------------------------------------------------------------------
//				
//				bBreak = TRUE;
//			}
//
//			if( bBreak )
//				break;
//		}
//
//		if( bBreak )
//			break;
//
//		
//	}
//
//	if( !bBreak )
//		return false;
//
//	if(pFrame1->bABoard)
//	{
//		if(pFrame1->MarkProc.FindPatternLearning(0, OutLineB.x1, OutLineB.y1, OutLineB.x2, OutLineB.y2, pFrame1->Board.InspImg1, &rTb))  
//		{
//			return false;
//		}
//		
//	}
//	else
//	{
//		if(pFrame1->MarkProc.FindPatternLearning(0, OutLineB.x1, OutLineB.y1, OutLineB.x2, OutLineB.y2, pFrame1->MBoard.InspImg1, &rTb))  
//		{
//			return false;
//		}
//	
//	}
//
//	theApp.MarkPkg.Threshold = Threshold;
//	
//	float x1,y1,x2,y2;
//	x1 = (float)pFrame1->EFind.ResultX[0][0];
//	y1 = (float)pFrame1->EFind.ResultY[0][0];
//
//	x2 = (float)pFrame1->EFind.ResultX[0][2];
//	y2 = (float)pFrame1->EFind.ResultY[0][2];
//
//	theApp.MarkPkg.MarkAngleRef = (float)pFrame1->MarkProc.Measure_degree2( x1, y1, x2,y2);
//	//Character 나누는 함수 호출 
//	pFrame1->MarkProc.CharSegmentationproc(0, OutLineB, Threshold);
//	
//	BYTE* ReferImg = new BYTE[IMAGE_X_SIZE1 *IMAGE_Y_SIZE1];
//	memset(ReferImg, 0, IMAGE_X_SIZE1 *IMAGE_Y_SIZE1);
//	
//	box Refb;
//	Refb.x1 =b.x1 -7;
//	Refb.y1 =b.y1 -7;
//	Refb.x2 =b.x2 +7;
//	Refb.y2 =b.y2 +7;
//
//	Refb.x2 -=((Refb.x2 -Refb.x1) %4);
//	Refb.y2 -=((Refb.y2 -Refb.y1) %4);
//
//	BuildReferImg(ReferImg, Refb);
//	pFrame1->MarkRefer.ReBuildMarkReferImg(Refb, ReferImg);
//	
//	CString strXmarkGV;    // Xmark GV를 확인하기 위해 사용.
//	
//	// Moonjean 
//	if(ReferImg != NULL)
//	{
//		delete[] ReferImg;
//		ReferImg =NULL;
//	}
//	
//	/*
//	if(pFrame1->MarkProc.m_AutoTeaching)    
//	{
//		theApp.MarkPkg.AlignPt[0][2].x =(float)pFrame1->EFind.ResultX[0][2];
//		theApp.MarkPkg.AlignPt[0][2].y =(float)pFrame1->EFind.ResultY[0][2];
//		
//		pFrame1->MarkProc.FindUnitRealPosition(theApp.MarkPkg.ManualTeachPkgPos);    //Marking Reference Position을 얻는다.
//	}
//	*/
//	
//	return true;
//	
//}

//Outlet Mark AutoTeach 
bool CTeachProc::MarkAreaTeach()
{
	bEndLinediff = FALSE;
	int i =0, j =0;
	int UPitchX =theApp.MarkPkg.OutPkgPitchX; 
	int UPitchY =theApp.MarkPkg.OutPkgPitchY; 
	int ColNum  =theApp.MarkPkg.PkgCol;   
	int RowNum  =theApp.MarkPkg.PkgRow;    
	int sx =0, sy =0, dx =0, dy =0, cx =0, cy =0;
	box b;
	BYTE Gradient =0;
	memset(theApp.MarkPkg.ErodeImage, 0, IMAGE_X_SIZE1*IMAGE_Y_SIZE1);    
	if(pFrame1->bABoard)
	{
	//	if( !pFrame1->Board.InspImg1 )
		memcpy(theApp.MarkPkg.ErodeImage, pFrame1->Board.InspImg1, IMAGE_X_SIZE1*IMAGE_Y_SIZE1);	
	}
	else
	{
	//	if( !pFrame1->MBoard.InspImg1 )
		memcpy(theApp.MarkPkg.ErodeImage, pFrame1->MBoard.InspImg1, IMAGE_X_SIZE1*IMAGE_Y_SIZE1);	
	}
	
	
	if(pFrame1->AutoTeachDlg.m_ChkAutoTeach)   
	{
		pFrame1->MarkProc.m_AutoTeaching = (bool) pFrame1->AutoTeachDlg.m_ChkAutoTeach;
	
			int pos =0;				
			pos =theApp.MarkPkg.ManualTeachPkgPos;  
			short nRdx =0.0;//short(pFrame1->EFind.ResultX[MARK][PRE_ALIGN] -theApp.MarkPkg.AlignPt[MARK][PRE_ALIGN].x); 
			short nRdy =0.0;//short(pFrame1->EFind.ResultY[MARK][PRE_ALIGN] -theApp.MarkPkg.AlignPt[MARK][PRE_ALIGN].y); 
			box Ub =theApp.MarkPkg.OutUnitAreaBox[pos];    //Outlet Mark PreAlign 찾기에 성공한 Package Area
			//box XMarkBox; 
			int cx =0, cy =0; 
			cx =Ub.x1 +(Ub.x2 -Ub.x1)/2;
			cy =Ub.y1 +(Ub.y2 -Ub.y1)/2;

			box Surb;
			int nOx = 0, nOy = 0;

			theApp.MarkPkg.MarkTrack.right = theApp.MarkPkg.MarkTrack.right + theApp.MarkPkg.nAutoTeach_Offset_Width;
			theApp.MarkPkg.MarkTrack.bottom = theApp.MarkPkg.MarkTrack.bottom + theApp.MarkPkg.nAutoTeach_Offset_Height;

			Surb.x1 = theApp.MarkPkg.MarkTrack.left - theApp.MarkPkg.nAutoTeach_Offset_Width;
			Surb.y1 = theApp.MarkPkg.MarkTrack.top - theApp.MarkPkg.nAutoTeach_Offset_Height;
			Surb.x2 =Surb.x1 +theApp.MarkPkg.MarkTrack.Width() + theApp.MarkPkg.nAutoTeach_Offset_Width;
			Surb.y2 =Surb.y1 +theApp.MarkPkg.MarkTrack.Height() + theApp.MarkPkg.nAutoTeach_Offset_Height;
			pImgScrnView1->BorderRect(Surb, F_LIGHTGREEN);

			theApp.MarkPkg.MarkTrack.right = theApp.MarkPkg.MarkTrack.right - theApp.MarkPkg.nAutoTeach_Offset_Width;
			theApp.MarkPkg.MarkTrack.bottom = theApp.MarkPkg.MarkTrack.bottom - theApp.MarkPkg.nAutoTeach_Offset_Height;

			b =Surb;
			pFrame1->MarkProc.MarkSubBox =Surb;    //Surface Area 얻기.   
			theApp.MarkPkg.ManualTeachPkgPos =pos;
			pFrame1->AutoTeachDlg.m_ChkAutoTeach = false;
		
	}
	else    //Manual Teach 이면 
	{
		b.x1 =theApp.MarkPkg.MarkTeachBox.x1;    b.x2 =theApp.MarkPkg.MarkTeachBox.x2;    
		b.y1 =theApp.MarkPkg.MarkTeachBox.y1;    b.y2 =theApp.MarkPkg.MarkTeachBox.y2;
		
		pFrame1->MarkProc.MarkSubBox =b;    //Surface Area 얻기. 
		pImgScrnView1->BorderRect(b, F_LIGHTGREEN);
		bIsTeaching = TRUE;
	}

	box rTb;
	int no =0, BoxNum =0, pno =0; 
	BYTE Threshold =0;
	if((b.x1 <= 0) || (b.y1 <= 0))
	{
		CString strMsg;
		strMsg.Format(("[JW]영역에러1 %d, %d"),b.x1, b.y1);
		pFrame1->WriteLog(strMsg);
		return false;
	}
	if((b.x2 >= IMAGE_X_SIZE1) || (b.y2 >= IMAGE_Y_SIZE1))  
	{
		CString strMsg;
		strMsg.Format(("[JW]영역에러2 %d, %d"),b.x2, b.y2);
		pFrame1->WriteLog(strMsg);
		return false;
	}

	CRect m_NEWBAK_Mask;
	if(theApp.MarkPkg.bChkMask == TRUE)
	{
// 		m_NEWBAK_Mask.left = theApp.MarkPkg.MaskTrack.left;
// 		m_NEWBAK_Mask.top = theApp.MarkPkg.MaskTrack.top;
// 		m_NEWBAK_Mask.right = theApp.MarkPkg.MaskTrack.right;
// 		m_NEWBAK_Mask.bottom = theApp.MarkPkg.MaskTrack.bottom;
		int pno =0;
		for(int j=0; j<theApp.MarkPkg.PkgRow; j++)
		{
			for(int i=0; i<theApp.MarkPkg.PkgCol; i++)
			{
				m_NEWBAK_Mask.left		=	theApp.MarkPkg.OutUnitAreaBox[pno].x1 + theApp.MarkPkg.nFinMaskLeftDist;	//Mask영역 설정방식 변경 (LayOut영역에서 지정된값만큼 안으로들어와 영역설정)
				m_NEWBAK_Mask.top		=	theApp.MarkPkg.OutUnitAreaBox[pno].y1 + theApp.MarkPkg.nFinMaskTopDist;
				m_NEWBAK_Mask.right		=	theApp.MarkPkg.OutUnitAreaBox[pno].x2 - theApp.MarkPkg.nFinMaskRightDist;
				m_NEWBAK_Mask.bottom	=	theApp.MarkPkg.OutUnitAreaBox[pno].y2 - theApp.MarkPkg.nFinMaskBottomDist;
				
				if(pFrame1->bABoard)
				{
					SetMask(m_NEWBAK_Mask, pFrame1->Board.InspImg1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);    //Make Mask		
				}
				else
				{
					SetMask(m_NEWBAK_Mask, pFrame1->MBoard.InspImg1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);    //Make Mask	
				}
				pno++;
			}
		}
		
	}

	//pFrame1->MarkProc.FindAutoThreshold(0, b); //test
  
	//Marking OutLine 찾기  
	box OutLineB;
	if(!pFrame1->MarkProc.GetMarkOutLine(b, &OutLineB, (BYTE)theApp.MarkPkg.Threshold))
	{
		pImgScrnView1->TextOut(200,100,"GetMarkOutLine Fail", F_LIGHTRED, F_LIGHTRED, 45);
		return FALSE;
	}
	pImgScrnView1->BorderRect(OutLineB, F_LIGHTBLUE);

	pFrame1->MarkProc.FindAutoThreshold(0, OutLineB);
	
	if(pFrame1->MarkProc.m_AutoTeaching)    //AutoTeaching 이면  
		Threshold =(BYTE)theApp.MarkPkg.AutoThreshold[0];
	else  
		Threshold =(BYTE)theApp.MarkPkg.Threshold;

	
	if(pFrame1->bABoard)
	{
		if(pFrame1->MarkProc.FindPatternLearning(0, OutLineB.x1, OutLineB.y1, OutLineB.x2, OutLineB.y2, pFrame1->Board.InspImg1, &rTb))  
		{
			return false;
		}
		
	}
	else
	{
		if(pFrame1->MarkProc.FindPatternLearning(0, OutLineB.x1, OutLineB.y1, OutLineB.x2, OutLineB.y2, pFrame1->MBoard.InspImg1, &rTb))  
		{
			return false;
		}
	
	}


	float x1,y1,x2,y2;
	x1 = pFrame1->EFind.ResultX[0][0];
	y1 = pFrame1->EFind.ResultY[0][0];

	x2 = pFrame1->EFind.ResultX[0][2];
	y2 = pFrame1->EFind.ResultY[0][2];

	theApp.MarkPkg.MarkAngleRef=pFrame1->MarkProc.Measure_degree2( x1, y1, x2,y2);
	//Character 나누는 함수 호출 
	pFrame1->MarkProc.CharSegmentationproc(0, OutLineB, Threshold);
	
	BYTE* ReferImg =new BYTE[IMAGE_X_SIZE1 *IMAGE_Y_SIZE1];
	memset(ReferImg, 0, IMAGE_X_SIZE1 *IMAGE_Y_SIZE1);
	
	box Refb;
	Refb.x1 =b.x1 -7;
	Refb.y1 =b.y1 -7;
	Refb.x2 =b.x2 +7;
	Refb.y2 =b.y2 +7;

	Refb.x2 -=((Refb.x2 -Refb.x1) %4);
	Refb.y2 -=((Refb.y2 -Refb.y1) %4);

	BuildReferImg(ReferImg, Refb);
	pFrame1->MarkRefer.ReBuildMarkReferImg(Refb, ReferImg);
	
	theApp.MarkPkg.MarkTeachBox  =b;
	theApp.MarkPkg.RMarkTeachBox =b;

	CString strXmarkGV;    // Xmark GV를 확인하기 위해 사용.
	//strXmarkGV.Format("X-M_GV:%d", Gradient);
	//pImgScrnView1->TextOut(theApp.MarkPkg.MarkTeachBox.x1, theApp.MarkPkg.MarkTeachBox.y1,
	//	strXmarkGV, F_YELLOW, F_YELLOW, 15);
	

	// Moonjean 
	if(ReferImg != NULL)
	{
		delete[] ReferImg;
		ReferImg =NULL;
	}
	
	if(pFrame1->MarkProc.m_AutoTeaching)    
	{
		theApp.MarkPkg.AlignPt[0][2].x =(float)pFrame1->EFind.ResultX[0][2];
		theApp.MarkPkg.AlignPt[0][2].y =(float)pFrame1->EFind.ResultY[0][2];
		
		pFrame1->MarkProc.FindUnitRealPosition(theApp.MarkPkg.ManualTeachPkgPos);    //Marking Reference Position을 얻는다.
	}

	return true;
	
}


bool CTeachProc::MarkAreaAutoTeach()
{
	int i =0, j =0;
	int UPitchX =theApp.MarkPkg.OutPkgPitchX; 
	int UPitchY =theApp.MarkPkg.OutPkgPitchY; 
	int ColNum  =theApp.MarkPkg.PkgCol;   
	int RowNum  =theApp.MarkPkg.PkgRow;    
	int sx =0, sy =0, dx =0, dy =0, cx =0, cy =0;
	int nTeachChipCnt = 0;
	int nCurTeachChipCnt = 0;
//	box b;
	BYTE Gradient =0;
	memset(theApp.MarkPkg.ErodeImage, 0, IMAGE_X_SIZE1*IMAGE_Y_SIZE1);    
	if(pFrame1->bABoard)
	{
		memcpy(theApp.MarkPkg.ErodeImage, pFrame1->Board.InspImg1, IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
	}
	else
	{
		memcpy(theApp.MarkPkg.ErodeImage, pFrame1->MBoard.InspImg1, IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
	}
	
	
	int pos =0;	
	box b;
	int PkgNo = 0;
	BOOL bBreak = FALSE;
	box OutLineB;
	BYTE Threshold =0;
	box rTb;

	BOOL Test_Mode = false;
	if(pFrame1->bABoard)
		Test_Mode = pFrame1->MBoard.Insp1.m_Out_TestMode;
	else
		Test_Mode = pFrame1->Board.Insp1.m_Out_TestMode;

	pFrame1->MarkProc.m_AutoTeaching = (bool) pFrame1->AutoTeachDlg.m_ChkAutoTeach;
//----------------------자재개수 파악----------------------------20200406 JW (자재가 쌓이는 위치가 불규칙적이라, 정확한 자재개수 파악을위해 추가

	if(nTeachChipCnt <= 0)
	{
		nTeachChipCnt = 1;
	}
	
	for(i = 0; i < theApp.MarkPkg.PkgRow; i++)
	{
		for(j = 0; j < theApp.MarkPkg.PkgCol; j++)
		{
			if(theApp.MarkPkg.bChkFinEmp == TRUE)
			{
				BOOL bEmptyPocket = false;
				
				if(Test_Mode)
				{
					if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE && theApp.MarkPkg.bChkFinEmp == TRUE)
					{
						if(pFrame1->bABoard)
							bEmptyPocket = pFrame1->Board.Insp1.Out_EmptyPocketInspection(i,j);
						else
							bEmptyPocket = pFrame1->MBoard.Insp1.Out_EmptyPocketInspection(i,j);
					}
					if(bEmptyPocket == TRUE)
					{
//						PkgNo++;
						continue;
					}
					else
					{
						nTeachChipCnt++;
					}
				}
				else
				{
					if(pFrame1->bABoard)
						bEmptyPocket = pFrame1->Board.Insp1.Out_EmptyPocketInspection(i,j);
					else
						bEmptyPocket = pFrame1->MBoard.Insp1.Out_EmptyPocketInspection(i,j);
					
					if(bEmptyPocket == TRUE)
					{
//						PkgNo++;
						continue;
					}
					else
					{
						nTeachChipCnt++;
					}
				}
			}
		}
	}
//-------------------------------------------------------------------------------------

	for(i = 0; i < theApp.MarkPkg.PkgRow; i++)
	{
		for(j = 0; j < theApp.MarkPkg.PkgCol; j++)
		{
			BOOL bFinEdgeResult = false;

			if(theApp.MarkPkg.bChkFinEmp == TRUE)
			{
				BOOL bEmptyPocket = false;

				if(Test_Mode)
				{
					if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE && theApp.MarkPkg.bChkFinEmp == TRUE)
					{
						if(pFrame1->bABoard)
						bEmptyPocket = pFrame1->Board.Insp1.Out_EmptyPocketInspection(i,j);
						else
						bEmptyPocket = pFrame1->MBoard.Insp1.Out_EmptyPocketInspection(i,j);
					}
					if(bEmptyPocket == TRUE)
					{
						PkgNo++;
						continue;
					}
				}
				else
				{
					if(pFrame1->bABoard)
						bEmptyPocket = pFrame1->Board.Insp1.Out_EmptyPocketInspection(i,j);
					else
						bEmptyPocket = pFrame1->MBoard.Insp1.Out_EmptyPocketInspection(i,j);

					if(bEmptyPocket == TRUE)
					{
// 						ErrorNo[j][i] = C_MARKSCRATCH;
// 						ErrorCnt++;
						PkgNo++;
						continue;
					}
				}

				
			}

			nCurTeachChipCnt++;	// 티칭 시도 횟수 (빈포켓의 경우 시도 안함)
			
			//171127 , Outlet edge 구현
			if(Test_Mode)
			{
				if(theApp.MarkPkg.bChkFinEdge == TRUE && pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
				{
					if(pFrame1->bABoard)
					{
						//pFrame1->EFind.ImageTransfer(1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1, pFrame1->MBoard.InspImg1);
						bFinEdgeResult = pFrame1->Board.Insp1.InspFinEdge(i,j,0,0);
						//pFrame1->EFind.ImageTransfer(1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1, pFrame1->MBoard.InspImg4);
					}
					else
						bFinEdgeResult = pFrame1->MBoard.Insp1.InspFinEdge(i,j,0,0);
					
					//ErrorNo[j][i] = C_MARKPOS_X;
					//pImgScrnView1->BorderRect(ResultBox[PkgNo], C_MARKPOS_COLOR);
					
					//ErrorCnt++;

					if(bFinEdgeResult == FALSE)
					{
						PkgNo++;
						continue;
					}
				}
			}
			else
			{

				if(theApp.MarkPkg.bChkFinEdge == TRUE)
				{
					if(pFrame1->bABoard)
					{
						//pFrame1->EFind.ImageTransfer(1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1, pFrame1->MBoard.InspImg1);
						bFinEdgeResult = pFrame1->Board.Insp1.InspFinEdge(i,j,0,0);
						//pFrame1->EFind.ImageTransfer(1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1, pFrame1->MBoard.InspImg4);
					}
					else
					{
						//pFrame1->EFind.ImageTransfer(1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1, pFrame1->MBoard.InspImg1);
						bFinEdgeResult = pFrame1->MBoard.Insp1.InspFinEdge(i,j,0,0);
						//pFrame1->EFind.ImageTransfer(1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1, pFrame1->MBoard.InspImg4);
					}
					
					if(bFinEdgeResult == FALSE)
					{
// 						ErrorNo[j][i] = C_NOMARK;
// 						//pImgScrnView1->BorderRect(ResultBox[PkgNo], C_MARKPOS_COLOR);
// 				
// 						ErrorCnt++;
// 				
 						PkgNo++;
						continue;
					}
				}
			
			}
			//if( !pFrame1->MarkProc.FindAlign(PkgNo, j, i) )  
			if( !pFrame1->MarkProc.FindAlignAutoTeach(PkgNo, j, i) )  
			{
				//pImgScrnView1->BorderRect(ResultBox[PkgNo], C_MARKALIGN_COLOR);
				CString strMsg;
				strMsg.Format("FindAlignAutoTeach Fail, PkgNo(%d)", PkgNo);
				pFrame1->WriteLog(strMsg);
				PkgNo++;			
				continue;
			}
			else
			{
				if(!theApp.MarkPkg.bChkFinEdge || pFrame1->bABoard) // 20180911 JW edge기준으로 변경
				{
					b.x1 = pFrame1->EFind.ResultX[MARK][0] + theApp.MarkPkg.RefMarkDistX - (theApp.MarkPkg.MarkTrack.Width()/2  +0.5);
					b.y1 = pFrame1->EFind.ResultY[MARK][0] + theApp.MarkPkg.RefMarkDistY - (theApp.MarkPkg.MarkTrack.Height()/2 +0.5);				
					b.x2 = b.x1 +theApp.MarkPkg.MarkTrack.Width();
					b.y2 = b.y1 +theApp.MarkPkg.MarkTrack.Height();	
				}
				else
				{
					b.x1 = pFrame1->MBoard.Insp1.Out_ch_Rect.left + theApp.MarkPkg.nMarkTeachLeftDist;
					b.y1 = pFrame1->MBoard.Insp1.Out_ch_Rect.top + theApp.MarkPkg.nMarkTeachTopDist;				
					b.x2 = pFrame1->MBoard.Insp1.Out_ch_Rect.right - theApp.MarkPkg.nMarkTeachRightDist;
					b.y2 = pFrame1->MBoard.Insp1.Out_ch_Rect.bottom - theApp.MarkPkg.nMarkTeachBottomDist;	
				}
				
				CRect rcTemp;
				rcTemp.left = b.x1;
				rcTemp.top = b.y1;
				rcTemp.right = b.x2;
				rcTemp.bottom = b.y2;
				
				if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
				pImgScrnView1->BorderRect(rcTemp, C_MARKALIGN_COLOR);

				pos = PkgNo;//theApp.MarkPkg.ManualTeachPkgPos;  
				short nRdx =0.0;
				short nRdy =0.0;
				
				int no =0, BoxNum =0, pno =0; 
				Threshold =0;
				if((b.x1 <= 0) || (b.y1 <= 0))  
				{
					CString strMsg;
					strMsg.Format(("[JW]영역에러1 %d, %d"),b.x1, b.y1);
					pFrame1->WriteLog(strMsg);
					continue;
				}
				
				if((b.x2 >= IMAGE_X_SIZE1) || (b.y2 >= IMAGE_Y_SIZE1))   
				{
					CString strMsg;
					strMsg.Format(("[JW]영역에러2 %d, %d"),b.x2, b.y2);
					pFrame1->WriteLog(strMsg);
					continue;
				}
				
				
				CRect m_NEWBAK_Mask;
				if(theApp.MarkPkg.bChkMask == TRUE)
				{
					if(pFrame1->bABoard)
					{
						m_NEWBAK_Mask.left = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1 + theApp.MarkPkg.nFinMaskLeftDist;
						m_NEWBAK_Mask.top = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1 + theApp.MarkPkg.nFinMaskTopDist;
						m_NEWBAK_Mask.right = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x2 - theApp.MarkPkg.nFinMaskRightDist;
						m_NEWBAK_Mask.bottom = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y2 - theApp.MarkPkg.nFinMaskBottomDist;

						SetMask(m_NEWBAK_Mask, pFrame1->Board.InspImg1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);    //Make Mask		
					}
					else
					{
						if(theApp.MarkPkg.bChkFinEdge == FALSE)
						{
							m_NEWBAK_Mask.left = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1 + theApp.MarkPkg.nFinMaskLeftDist;
							m_NEWBAK_Mask.top = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1 + theApp.MarkPkg.nFinMaskTopDist;
							m_NEWBAK_Mask.right = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x2 - theApp.MarkPkg.nFinMaskRightDist;
							m_NEWBAK_Mask.bottom = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y2 - theApp.MarkPkg.nFinMaskBottomDist;
						}
						else
						{
							m_NEWBAK_Mask.left = pFrame1->MBoard.Insp1.Out_ch_Rect.left + theApp.MarkPkg.nFinMaskLeftDist;
							m_NEWBAK_Mask.top = pFrame1->MBoard.Insp1.Out_ch_Rect.top + theApp.MarkPkg.nFinMaskTopDist;
							m_NEWBAK_Mask.right = pFrame1->MBoard.Insp1.Out_ch_Rect.right - theApp.MarkPkg.nFinMaskRightDist;
							m_NEWBAK_Mask.bottom = pFrame1->MBoard.Insp1.Out_ch_Rect.bottom - theApp.MarkPkg.nFinMaskBottomDist;
						}
						SetMask(m_NEWBAK_Mask, pFrame1->MBoard.InspImg1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);    //Make Mask	
					}
					
				}
				
				//Marking OutLine 찾기  
				pFrame1->MarkProc.FindAutoThreshold(0, b);
				Threshold = (BYTE)theApp.MarkPkg.AutoThreshold[0] - 3 ; // 문자가 작을땐 +15, 크게 볼수있을땐 -3
				
				if(!pFrame1->MarkProc.GetMarkOutLine(b, &OutLineB, Threshold))//(BYTE)theApp.MarkPkg.Threshold);
				{
					pImgScrnView1->TextOut(200,100,"GetMarkOutLine Fail", F_LIGHTRED, F_LIGHTRED, 45);
					continue;
				}
				
				if( (OutLineB.x1 < 1)|| (OutLineB.y1 < 1) || (OutLineB.x2 < 1) || (OutLineB.y2 < 1) )
				{
					PkgNo++;
					continue;
				}
				if( (OutLineB.x1 > IMAGE_X_SIZE1-1) || (OutLineB.y1 > IMAGE_Y_SIZE1-1) || (OutLineB.x2 > IMAGE_X_SIZE1-1)
					|| (OutLineB.y2 > IMAGE_Y_SIZE1-1) )
				{
					PkgNo++;
					continue;
				}
				
//				int m_TrayColNum = theApp.MarkPkg.TrayColNum;  //Tray Col
//				int m_TrayRowNum = theApp.MarkPkg.TrayRowNum;  //Tray Row
//				int nTrayCount = m_TrayColNum*m_TrayRowNum;	   //Tray Col * Tray Row
//				int nPkgCol = theApp.MarkPkg.PkgCol; //Pkg Col
//				int nPkgRow = theApp.MarkPkg.PkgRow; //Pkg Row
//				int nEmptyNum = pFrame1->LanInface.EmptyTrayNum();	//빈포켓 개수 (실제 빈포켓 개수)
//				int exPocketNum = nTrayCount - nEmptyNum;	//인포켓 개수
//				int m_nInspCount = nPkgCol * nPkgRow; //1Grab당 검사 자재 Count
//----------------------------------------------------------------------------------------------------------------------------------
//				int nLastLine;
//				if( !(exPocketNum%m_TrayColNum) )
//					nLastLine = exPocketNum/m_TrayColNum;
//				else
//					nLastLine = exPocketNum/m_TrayColNum+1; // 자재 마지막 줄 수
//----------------------------------------------------------------------------------------------------------------------------------
//				int nLastNum;
//				if( !(exPocketNum%m_TrayColNum) )
//					nLastNum = m_TrayColNum;
//				else
//					nLastNum = exPocketNum%m_TrayColNum; //마지막줄 자재 수
//----------------------------------------------------------------------------------------------------------------------------------
//				int nInspColNum = nLastNum%nPkgCol ? nLastNum%nPkgCol : nPkgCol; //마지막줄 검사할 자재들
//				if( !(nLastLine%nPkgRow) )
//					nTeachChipCnt = (nPkgRow -1) * nPkgCol + nInspColNum;
//				else
//					nTeachChipCnt = (nLastLine%nPkgRow-1) * nPkgCol + nInspColNum; //Partial Tray 첫 Grab의 존재 자재수
//----------------------------------------------------------------------------------------------------------------------------------
				//int nTeachChipCnt = exPocketNum%m_nInspCount;	//Partial Tray 첫번째 그랩시 존재 자재개수 (티칭가능 자재 개수)
				
				
				//float fCalcAngle = pFrame1->MarkProc.fMarkTeachAngle - pFrame1->MBoard.Insp1.fChipAngle;
				float fCalcAngle = pFrame1->MBoard.Insp1.fTeachMarkAngle - pFrame1->MBoard.Insp1.fChipAngle;

				CString strMsg;
				strMsg.Format("%.2f", fCalcAngle);
				pImgScrnView1->TextOut(OutLineB.x2, OutLineB.y1,  strMsg, F_LIGHTGRAY, F_LIGHTGRAY, 10);

				if( nTeachChipCnt <= nCurTeachChipCnt) //마지막 자재일 경우 그냥 Teaching 진행
				{
					pFrame1->MBoard.Insp1.fTeachChipAngle = pFrame1->MBoard.Insp1.fChipAngle;
				}
				else
				{
					if( fabs(fCalcAngle) < theApp.MarkPkg.nFinTeachModelAngle )
						pFrame1->MBoard.Insp1.fTeachChipAngle = pFrame1->MBoard.Insp1.fChipAngle;
					else
					{
						CString msg;
						msg.Format("Teach Model Angle NG, Model Angle = %.2f, Chip Angle = %.2f", pFrame1->MBoard.Insp1.fTeachMarkAngle, pFrame1->MBoard.Insp1.fChipAngle);
						pFrame1->WriteLog(msg);
						PkgNo++;
						continue;
					}
				}

				pFrame1->MarkProc.FindAutoThreshold(0, OutLineB);	//OutLine영역으로 다시한번 Threshold 20180912 JW
				Threshold = (BYTE)theApp.MarkPkg.AutoThreshold[0];

				if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
				pImgScrnView1->BorderRect(OutLineB, F_LIGHTBLUE);

				if(pFrame1->bABoard)
				{
					if(pFrame1->MarkProc.FindPatternLearning(0, OutLineB.x1, OutLineB.y1, OutLineB.x2, OutLineB.y2, pFrame1->Board.InspImg1, &rTb))  
					{
						CString strMsg;
						strMsg.Format("FindPatternLearning Fail, PkgNo(%d)", PkgNo);
						pFrame1->WriteLog(strMsg);

						//return false;
						PkgNo++;
						continue;
					}
					
				}
				else
				{
					if(pFrame1->MarkProc.FindPatternLearning(0, OutLineB.x1, OutLineB.y1, OutLineB.x2, OutLineB.y2, pFrame1->MBoard.InspImg1, &rTb))  
					{
						CString strMsg;
						strMsg.Format("FindPatternLearning Fail, PkgNo(%d)", PkgNo);
						pFrame1->WriteLog(strMsg);

						//return false;
						PkgNo++;
						continue;
					}
					
				}

				bBreak = TRUE;
			}

			if( bBreak )
				break;
		}

		if( bBreak )
			break;
	}

	if( !bBreak )
		return false;
	


//20170918 JW 주석 처리되어있던것 해제
// 	if(theApp.MarkPkg.bChkMask == TRUE)
// 	{
// 		m_NEWBAK_Mask.left = theApp.MarkPkg.MaskBox.x1 + pFrame1->MBoard.Insp1.Out_ch_left;
// 		m_NEWBAK_Mask.top = theApp.MarkPkg.MaskBox.y1 + pFrame1->MBoard.Insp1.Out_ch_top;
// 		m_NEWBAK_Mask.right = theApp.MarkPkg.MaskBox.x2 + pFrame1->MBoard.Insp1.Out_ch_right;
// 		m_NEWBAK_Mask.bottom = theApp.MarkPkg.MaskBox.y2 + pFrame1->MBoard.Insp1.Out_ch_bottom;
// 		if(pFrame1->bABoard)
// 		{
// 			SetMask(m_NEWBAK_Mask, pFrame1->Board.InspImg1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);    //Make Mask		
// 		}
// 		else
// 		{
// 			SetMask(m_NEWBAK_Mask, pFrame1->MBoard.InspImg1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);    //Make Mask	
// 		}
// 		
// 	}

	theApp.MarkPkg.Threshold = Threshold;
	
	float x1,y1,x2,y2;
	x1 = pFrame1->EFind.ResultX[0][0];
	y1 = pFrame1->EFind.ResultY[0][0];

	x2 = pFrame1->EFind.ResultX[0][2];
	y2 = pFrame1->EFind.ResultY[0][2];

	theApp.MarkPkg.MarkAngleRef=pFrame1->MarkProc.Measure_degree2( x1, y1, x2,y2);
	//Character 나누는 함수 호출 
	pFrame1->MarkProc.CharSegmentationproc(0, OutLineB, Threshold);
	
	BYTE* ReferImg =new BYTE[IMAGE_X_SIZE1 *IMAGE_Y_SIZE1];
	memset(ReferImg, 0, IMAGE_X_SIZE1 *IMAGE_Y_SIZE1);
	
	box Refb;
	Refb.x1 =b.x1 -7;
	Refb.y1 =b.y1 -7;
	Refb.x2 =b.x2 +7;
	Refb.y2 =b.y2 +7;

	Refb.x2 -=((Refb.x2 -Refb.x1) %4);
	Refb.y2 -=((Refb.y2 -Refb.y1) %4);

	BuildReferImg(ReferImg, Refb);
	pFrame1->MarkRefer.ReBuildMarkReferImg(Refb, ReferImg);
	
	theApp.MarkPkg.MarkTeachBox  =b;
	theApp.MarkPkg.RMarkTeachBox =b;

	CString strXmarkGV;    // Xmark GV를 확인하기 위해 사용.
	//strXmarkGV.Format("X-M_GV:%d", Gradient);
	//pImgScrnView1->TextOut(theApp.MarkPkg.MarkTeachBox.x1, theApp.MarkPkg.MarkTeachBox.y1,
	//	strXmarkGV, F_YELLOW, F_YELLOW, 15);
	

	// Moonjean 
	if(ReferImg != NULL)
	{
		delete[] ReferImg;
		ReferImg =NULL;
	}
		
	pFrame1->MarkProc.FindUnitRealPosition(PkgNo);    //Marking Reference Position을 얻는다.
	
	/*
	if(pFrame1->MarkProc.m_AutoTeaching)    
	{
		theApp.MarkPkg.AlignPt[0][2].x =(float)pFrame1->EFind.ResultX[0][2];
		theApp.MarkPkg.AlignPt[0][2].y =(float)pFrame1->EFind.ResultY[0][2];
		
		pFrame1->MarkProc.FindUnitRealPosition(theApp.MarkPkg.ManualTeachPkgPos);    //Marking Reference Position을 얻는다.
	}
	*/

	return true;
	
}

//Make Mask Area
void CTeachProc::SetMask(CRect r, BYTE* Img, int ImgXsize, int ImgYsize)
{	
	for(int i=r.left; i<r.right; i++)
	{
		for(int j=r.top; j<r.bottom; j++)
		{
			if((i<=0) || (i>=ImgXsize))    continue;
			if((j<=0) || (j>=ImgYsize))    continue;
			
			Img[i +j *IMAGE_X_SIZE1] =0;
		}
	}
	
}


//Mark Teach Process
#include "SetTh.h"
void CTeachProc::Cam0SetTeachData(int hs,int vs,float scale)
{
	CRect rect; 
	box b1,MaskTeachBox;
	int sx =0, sy =0, dx =0, dy =0, cx =0, cy =0;
	int PreAlignMarginX =30;
																	
	//Inlet Teaching Object
	if(bPreAlignTeach)         PreAlignTracker.GetTrueRect(&rect);     //PreAling                  
	else if(bOutUnitEdgeTeach) OutUnitEdgeTracker.GetTrueRect(&rect); //Out Edge
	else if(bMarkOCRTeach)	   MarkOCRTracker.GetTrueRect(&rect); //Mark OCR
	else if(bSurfaceTeach)     SurfaceTracker.GetTrueRect(&rect);      //Surface    
	else if(bMarkAreaTeach)    MarkTracker.GetTrueRect(&rect);         //Mark
	else if(bMaskAreaTeach)    MaskTracker.GetTrueRect(&rect);         //Mask
	else if(bUnitAreaTeach)    UnitPitchTracker.GetTrueRect(&rect);    //Unit Pitch
	else if(bOutTHRES)		   OutTHRES.GetTrueRect(&rect);    //Unit Pitch
	b1.x1 =(int)rect.left;     b1.y1 =(int)rect.top;
	b1.x2 =(int)rect.right;    b1.y2 =(int)rect.bottom;
    
	//box RealBox = Exlib.GetRealBoxPosition(&b1, scale,hs,vs);    //Type of CBox
	CRect realr =pImgScrnView1->Exlib.GetRealRectPosition(rect, scale, hs, vs);    //Type of CRect
	realr.left   +=1;
	realr.top    +=1;
	realr.right  +=0;
	realr.bottom +=0;
	
	//Marking Total Teaching Sequence
	if(bPreAlignTeach)    //PreAlign(1개 가져 가는 방법.)
	{
		bPreAlignTeach =false;
		
		theApp.MarkPkg.PreAlignTrack =realr;    //PreAlign Area
		sx =realr.left;					sy =realr.top;
		dx =realr.right -realr.left;    dy =realr.bottom -realr.top;
		box b2;
	
        int cx,cy;
		box Unitb   =theApp.MarkPkg.OutUnitAreaBox[0];
		cx =Unitb.x1 +(Unitb.x2 -Unitb.x1)/2;
		cy =Unitb.y1 +(Unitb.y2 -Unitb.y1)/2;
		b2.x1 = sx; b2.y1 = sy;
		b2.x2 = sx + dx; 
		b2.y2 = sy + dy; 
		pImgScrnView1->BorderRect(b2, F_LIGHTBLUE);
		
        theApp.MarkPkg.RefUnitDistX =sx+dx/2-cx;
		theApp.MarkPkg.RefUnitDistY =sy+dy/2-cy;
		
		theApp.MarkPkg.RefUnitDistY2 =sy+dy+dy/2-cy;
		
		pImgScrnView1->Invalidate(false);	

		if(theApp.MarkPkg.bChkMask == TRUE)
		{
			pFrame1->TeachProc.bMaskAreaTeach = TRUE;
			pImgScrnView1->Invalidate( FALSE );
			pImgScrnView1->NextTeachPosScroll( theApp.MarkPkg.MaskTrack );
		}
	}	
	else if(bOutUnitEdgeTeach)
	{
		

		//bInUnitEdgeTeach	= false;

		int ColNum = theApp.MarkPkg.PkgCol;
		int RowNum = theApp.MarkPkg.PkgRow;
		int EdgeCol = 0;
		
		theApp.MarkPkg.OutUnitEdgeTrack = realr;
		sx = realr.left;
		sy = realr.top;
		dx = realr.right  - realr.left;
		dy = realr.bottom - realr.top;

		pFrame1->CallEdgeBoxSizeDlg_Out();    //EdgeBoxSize Dlg

		pImgScrnView1->BorderRect(theApp.MarkPkg.OutUnitEdgeTrack, F_LIGHTGREEN);

		CRect UnitBox;
		int Px =0, Py =0, cx =0, cy =0;
		Px = theApp.MarkPkg.OutPkgPitchX;
		Py = theApp.MarkPkg.OutPkgPitchY;
		
		sx = realr.left;
		sy = realr.top;
		dx = realr.right  - realr.left;
		dy = realr.bottom - realr.top;
		
		int pnum = 0;
		
//		float ed_rate1;
//		float ed_rate2;

// 		theApp.MarkPkg.nPreEdgePara1
// 		theApp.MarkPkg.nPreEdgePara2

		for(int i = 0; i < RowNum; i++)
		{
			for(int j = 0; j < ColNum; j++)			//일부러 뒤집음 
			{
				UnitBox.left   = sx -Px *i;
				UnitBox.top    = sy +Py *j;
				UnitBox.right  = UnitBox.left +dx;
				UnitBox.bottom = UnitBox.top  +dy;
				
				cx = UnitBox.left +dx/2;
				cy = UnitBox.top  +dy/2;
				if (i == 0)
				{
					EdgeCol = theApp.MarkPkg.nFinEdgeCol0;
				}
				if (i == 1)
				{
					EdgeCol = theApp.MarkPkg.nFinEdgeCol1;
				}
				if (i == 2)
				{
					EdgeCol = theApp.MarkPkg.nFinEdgeCol2;
				}
				
				pImgScrnView1->BorderRect( (short)UnitBox.left, (short)(UnitBox.top-EdgeCol), (short)UnitBox.right, (short)(UnitBox.bottom-EdgeCol) , F_LIGHTGREEN);

				CRect edgebox1;
				edgebox1.SetRect(UnitBox.left-theApp.MarkPkg.nFinEdgeLength2/2, cy-theApp.MarkPkg.nPreEdgePara8/2-theApp.MarkPkg.nPreEdgePara6/2-EdgeCol, 
					UnitBox.left+theApp.MarkPkg.nFinEdgeLength2/2, cy-theApp.MarkPkg.nPreEdgePara8/2+theApp.MarkPkg.nPreEdgePara6/2-EdgeCol);
				
				CRect edgebox2;
				edgebox2.SetRect(cx-theApp.MarkPkg.nPreEdgePara7/2-theApp.MarkPkg.nPreEdgePara6/2, UnitBox.top-theApp.MarkPkg.nPreEdgePara5/2-EdgeCol, 
					cx-theApp.MarkPkg.nPreEdgePara7/2+theApp.MarkPkg.nPreEdgePara6/2, UnitBox.top+theApp.MarkPkg.nPreEdgePara5/2-EdgeCol);
				
				CRect edgebox3;
				edgebox3.SetRect(cx+theApp.MarkPkg.nPreEdgePara7/2-theApp.MarkPkg.nPreEdgePara6/2, UnitBox.top-theApp.MarkPkg.nPreEdgePara5/2-EdgeCol, 
					cx+theApp.MarkPkg.nPreEdgePara7/2+theApp.MarkPkg.nPreEdgePara6/2, UnitBox.top+theApp.MarkPkg.nPreEdgePara5/2-EdgeCol);
				
				CRect edgebox4;
				edgebox4.SetRect(UnitBox.right-theApp.MarkPkg.nFinEdgeLength2/2, cy-theApp.MarkPkg.nPreEdgePara8/2-theApp.MarkPkg.nPreEdgePara6/2-EdgeCol, 
					UnitBox.right+theApp.MarkPkg.nFinEdgeLength2/2, cy-theApp.MarkPkg.nPreEdgePara8/2+theApp.MarkPkg.nPreEdgePara6/2-EdgeCol);
				
				CRect edgebox5;
				edgebox5.SetRect(UnitBox.right-theApp.MarkPkg.nFinEdgeLength2/2, cy+theApp.MarkPkg.nPreEdgePara8/2-theApp.MarkPkg.nPreEdgePara6/2-EdgeCol, 
					UnitBox.right+theApp.MarkPkg.nFinEdgeLength2/2, cy+theApp.MarkPkg.nPreEdgePara8/2+theApp.MarkPkg.nPreEdgePara6/2-EdgeCol);
				
				CRect edgebox6;
				edgebox6.SetRect(cx-theApp.MarkPkg.nPreEdgePara7/2-theApp.MarkPkg.nPreEdgePara6/2, UnitBox.bottom-theApp.MarkPkg.nPreEdgePara5/2-EdgeCol, 
					cx-theApp.MarkPkg.nPreEdgePara7/2+theApp.MarkPkg.nPreEdgePara6/2, UnitBox.bottom+theApp.MarkPkg.nPreEdgePara5/2-EdgeCol);
				
				CRect edgebox7;
				edgebox7.SetRect(cx+theApp.MarkPkg.nPreEdgePara7/2-theApp.MarkPkg.nPreEdgePara6/2, UnitBox.bottom-theApp.MarkPkg.nPreEdgePara5/2-EdgeCol, 
					cx+theApp.MarkPkg.nPreEdgePara7/2+theApp.MarkPkg.nPreEdgePara6/2, UnitBox.bottom+theApp.MarkPkg.nPreEdgePara5/2-EdgeCol);
				
				CRect edgebox8;
				edgebox8.SetRect(UnitBox.left-theApp.MarkPkg.nFinEdgeLength2/2, cy+theApp.MarkPkg.nPreEdgePara8/2-theApp.MarkPkg.nPreEdgePara6/2-EdgeCol, 
								 UnitBox.left+theApp.MarkPkg.nFinEdgeLength2/2, cy+theApp.MarkPkg.nPreEdgePara8/2+theApp.MarkPkg.nPreEdgePara6/2-EdgeCol);

				pImgScrnView1->BorderRect(edgebox1, F_LIGHTBLUE);
				pImgScrnView1->BorderRect(edgebox2, F_LIGHTBLUE);
				pImgScrnView1->BorderRect(edgebox3, F_LIGHTBLUE);
				pImgScrnView1->BorderRect(edgebox4, F_LIGHTBLUE);
				pImgScrnView1->BorderRect(edgebox5, F_LIGHTBLUE);
				pImgScrnView1->BorderRect(edgebox6, F_LIGHTBLUE);
				pImgScrnView1->BorderRect(edgebox7, F_LIGHTBLUE);
				pImgScrnView1->BorderRect(edgebox8, F_LIGHTBLUE);
				
			}
		}
		//이곳에 구현
		pImgScrnView1->Invalidate(false);		

	}
	else if(bMarkOCRTeach)
	{
		
		int ColNum = theApp.MarkPkg.PkgCol;
		int RowNum = theApp.MarkPkg.PkgRow;
		
		theApp.MarkPkg.MarkOCRTrack = realr;
		pImgScrnView1->BorderRect(theApp.MarkPkg.MarkOCRTrack, F_LIGHTGREEN);
		pFrame1->MarkProc.Out_OCR_Insp(realr.left, realr.top, realr.right, realr.bottom);

		theApp.MarkPkg.MarkOCRTrack = pFrame1->MarkProc.OCR_Teach_Rect;

		pImgScrnView1->BorderRect(theApp.MarkPkg.MarkOCRTrack, F_LIGHTBLUE);

		bMarkOCRTeach	= false;
		
		pImgScrnView1->Invalidate(false);

		
		
	}
	else if(bSurfaceTeach)  
	{
		
		bSurfaceTeach =false;
		box SurfBox;
		theApp.MarkPkg.SurfaceTrack =realr;    //Mark Area    SurfaceTrack Area도 이곳에서 얻는다. 
		sx =realr.left;
		sy =realr.top;
		dx =realr.right  -realr.left;
		dy =realr.bottom -realr.top;
		cx =sx +dx/2;    cy =sy +dy/2;
		CRect m_NEWBAK_Mask;
		SurfBox.x1 =sx;        SurfBox.y1 =sy;
		SurfBox.x2 =sx +dx;    SurfBox.y2 =sy +dy; 
		CString buf;
		buf = _T("Auto Teach PreAlign Area");

		pImgScrnView1->TextOut(	(short)SurfBox.x1-30, (short)SurfBox.y1 - 20, 
			buf, F_LIGHTGREEN, F_LIGHTGREEN, 5);
			
		pImgScrnView1->BorderRect(SurfBox, F_LIGHTGREEN);


		pFrame1->EFind.MakeModelArray(0, 1, sx, sy, dx, dy, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);
		pFrame1->EFind.FindModelArray(0, 1, sx, sy, dx, dy, 20, 20, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);
	
		// auto teach pre align을 위한 좌표 저장		
		theApp.MarkPkg.AlignPt[2][0].x = (float)pFrame1->EFind.ResultX[0][1];
		theApp.MarkPkg.AlignPt[2][0].y = (float)pFrame1->EFind.ResultY[0][1];
//		pFrame1->EFind.SaveModels( )
			
		pImgScrnView2->Invalidate(false);	
		
	
		
		bMarkAreaTeach = TRUE;
		pImgScrnView1->Invalidate( FALSE );
		pImgScrnView1->NextTeachPosScroll( theApp.MarkPkg.MarkTrack );


	}
	else if(bMaskAreaTeach && ( theApp.MarkPkg.bChkMask == TRUE ) )    //Mask(Non Inspection Area)
	{

		bMaskAreaTeach =false;

		theApp.MarkPkg.MaskTrack =realr;    //Mask Area
		sx =realr.left;
		sy =realr.top;
		dx =realr.right  -realr.left;
		dy =realr.bottom -realr.top;
		cx =sx +dx/2;    cy =sy +dy/2;
		
		MaskTeachBox.x1 =sx;        MaskTeachBox.y1 =sy;
		MaskTeachBox.x2 =sx +dx;    MaskTeachBox.y2 =sy +dy;
		pImgScrnView1->BorderRect(MaskTeachBox, F_LIGHTGRAY);
		if(pFrame1->bABoard)
		{
			SetMask(realr, pFrame1->Board.InspImg1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);
		}
		else
		{
			SetMask(realr, pFrame1->MBoard.InspImg1, IMAGE_X_SIZE1, IMAGE_Y_SIZE1);
		}
		
		
		theApp.MarkPkg.MaskBox =MaskTeachBox;
		if(true /*pFrame1->MarkProc.bUsedPreAlign*/)
		{
			theApp.MarkPkg.RefMaskDistX =cx -(int)pFrame1->EFind.ResultX[0][2];
			theApp.MarkPkg.RefMaskDistY =cy -(int)pFrame1->EFind.ResultY[0][2];
		}
		else
		{
			theApp.MarkPkg.RefMaskDistX =cx -((int)pFrame1->EFind.ResultX[0][0] +(int)pFrame1->EFind.ResultX[0][1])/2;
			theApp.MarkPkg.RefMaskDistY =cy -((int)pFrame1->EFind.ResultY[0][0] +(int)pFrame1->EFind.ResultY[0][1])/2;
		}
		
		pImgScrnView1->Invalidate(false);


	}
	else if(bMarkAreaTeach)    //Mark 
	{
								
		bMarkAreaTeach =false;
		
		theApp.MarkPkg.MarkTrack =realr;    //Mark Area    SurfaceTrack Area도 이곳에서 얻는다. 
		sx =realr.left;
		sy =realr.top;
		dx =realr.right  -realr.left;
		dy =realr.bottom -realr.top;
		cx =sx +dx/2;    cy =sy +dy/2;
		CRect m_NEWBAK_Mask;
		MarkBox.x1 =sx;        MarkBox.y1 =sy;
		MarkBox.x2 =sx +dx;    MarkBox.y2 =sy +dy; 
		theApp.MarkPkg.MarkTeachBox =MarkBox;
		pImgScrnView1->BorderRect(MarkBox, F_LIGHTGREEN);


		SetTh th;
		th.DoModal();    //manual threshold set
		pFrame1->MarkProc.m_AutoTeaching     =false;    //AutoTeaching 상태 비 활성화 
		pFrame1->AutoTeachDlg.m_ChkAutoTeach =false;


		////Mark Teach 
		MarkAreaTeach();

		theApp.MarkPkg.RefMarkDistX =cx -(int)pFrame1->EFind.ResultX[MARK][0];
		theApp.MarkPkg.RefMarkDistY =cy -(int)pFrame1->EFind.ResultY[MARK][0];
		
		//mask area의 설정
/*		theApp.MarkPkg.RefMaskDistX =((theApp.MarkPkg.MaskBox.x1 + theApp.MarkPkg.MaskBox.x2)/2 +0.5) 
			- (int)((theApp.MarkPkg.AlignPt[0][0].x + theApp.MarkPkg.AlignPt[0][1].x)/2 +0.5f);
		theApp.MarkPkg.RefMaskDistY =((theApp.MarkPkg.MaskBox.y1 + theApp.MarkPkg.MaskBox.y2)/2 +0.5)
			- (int)((theApp.MarkPkg.AlignPt[0][0].y + theApp.MarkPkg.AlignPt[0][1].y)/2 +0.5f);*/
		/*for(int k=0; k<theApp.MarkPkg.MaskNum; k++)	// 수현 수정 
		{
			theApp.MarkPkg.OutRefMaskDistX[k]=((theApp.MarkPkg.OutMaskBox[k].x1 + theApp.MarkPkg.OutMaskBox[k].x2)/2 +0.5) 
				- (int)((theApp.MarkPkg.AlignPt[0][0].x + theApp.MarkPkg.AlignPt[0][1].x)/2 +0.5f);
			theApp.MarkPkg.OutRefMaskDistY[k]=((theApp.MarkPkg.OutMaskBox[k].y1 + theApp.MarkPkg.OutMaskBox[k].y2)/2 +0.5)
				- (int)((theApp.MarkPkg.AlignPt[0][0].y + theApp.MarkPkg.AlignPt[0][1].y)/2 +0.5f);
		}*/

		CRect reg1, reg2, reg3;
		int pno =0; 
		bool bexit =false;
		for(int j=0; j<theApp.MarkPkg.PkgRow; j++)
		{
			if(bexit) break;
			for(int i=0; i<theApp.MarkPkg.PkgCol; i++)
			{
				reg1 =realr;
				reg2.left   =theApp.MarkPkg.OutUnitAreaBox[pno].x1;
				reg2.top    =theApp.MarkPkg.OutUnitAreaBox[pno].y1;
				reg2.right  =theApp.MarkPkg.OutUnitAreaBox[pno].x2;
				reg2.bottom =theApp.MarkPkg.OutUnitAreaBox[pno].y2;
				
				if(reg3.IntersectRect(reg1, reg2))
				{
					bexit =true;

					break;
				}

				pno++;
			}
			
		}
		theApp.MarkPkg.ManualTeachPkgPos = pno;
	
		pFrame1->MarkProc.FindUnitRealPosition(theApp.MarkPkg.ManualTeachPkgPos);
		//pImgScrnView1->pChildFrame->SetChangeScreen(NORMAL);
	
		bCam0TeachMode=false;
	
		pImgScrnView1->Invalidate(false);

	}
	
	if(bOutTHRES)
	{

		//////////////////////////////////////////////////////////////////////////
		int Total_Level = 0; 
		int Total_Average = 0; 
		int Total_Pixel = 0;
		CString buf;
		//////////////////////////////////////////////////////////////////////////
		bOutTHRES = false;
		theApp.MarkPkg.OutTHRESTracker =realr;    //Mark Area  SurfaceTrack Area도 이곳에서 얻는다.
		int xx = 0;
		for(xx = theApp.MarkPkg.OutTHRESTracker.left ; xx <= theApp.MarkPkg.OutTHRESTracker.right;xx++)
		{
			for(int yy = theApp.MarkPkg.OutTHRESTracker.top ; yy <= theApp.MarkPkg.OutTHRESTracker.bottom;yy++)
			{
				if(pFrame1->bABoard)
				{
					Total_Level +=  pFrame1->Board.InspImg1[xx +yy*IMAGE_X_SIZE1];	
				}
				else
				{
					Total_Level +=  pFrame1->MBoard.InspImg1[xx +yy*IMAGE_X_SIZE1];
				}
				
				Total_Pixel++;
			}
		}
		if(0 !=Total_Pixel)
		{
			Total_Average = Total_Level/Total_Pixel;
		}
		else 
		{
			Total_Average = Total_Level/1;
		}
		for( xx = 0 ; xx<5;xx++)
		{
			pImgScrnView1->BorderRect((short)theApp.MarkPkg.OutTHRESTracker.left - xx,(short)theApp.MarkPkg.OutTHRESTracker.top - xx,(short)theApp.MarkPkg.OutTHRESTracker.right + xx,(short)theApp.MarkPkg.OutTHRESTracker.bottom + xx,F_ORANGE);
		}
//		pImgScrnView1->Invalidate(false);
		buf.Format("Threshold = %d",Total_Average);
		pImgScrnView1->TextOut(	(short)theApp.MarkPkg.OutTHRESTracker.left-30, (short)theApp.MarkPkg.OutTHRESTracker.top+35, 
			buf, F_LIGHTRED, F_LIGHTRED, 15);
		pFrame1->AutoTeachDlg.m_FinalThres.SetCheck(false);
		pImgScrnView1->Invalidate(false);
		
	}
	if(bUnitAreaTeach)    //Package Area Teach
	{
		
	    pFrame1->CallPitchAdjDlg();    //Pitch Dialog   
		theApp.MarkPkg.UnitPitchTrack =realr;    //Unit Area
		CRect UnitBox;
		int Px =0, Py =0, cx =0, cy =0;
		Px =theApp.MarkPkg.OutPkgPitchX;
		Py =theApp.MarkPkg.OutPkgPitchY;
		sx =realr.left;
		sy =realr.top;
		dx =realr.right  -realr.left;
		dy =realr.bottom -realr.top;
		int pnum =0;
		for(int i=0; i<theApp.MarkPkg.PkgRow; i++)
		{
			for(int j=0; j<theApp.MarkPkg.PkgCol; j++)
			{
				UnitBox.left   =sx -Px *i;
				UnitBox.top    =sy +Py *j;
				UnitBox.right  =UnitBox.left +dx;
				UnitBox.bottom =UnitBox.top  +dy;
				cx =UnitBox.left +dx/2;
				cy =UnitBox.top  +dy/2;
				theApp.MarkPkg.OutUnitAreaBox[pnum].x1 =UnitBox.left;
				theApp.MarkPkg.OutUnitAreaBox[pnum].y1 =UnitBox.top;
				theApp.MarkPkg.OutUnitAreaBox[pnum].x2 =UnitBox.right;
				theApp.MarkPkg.OutUnitAreaBox[pnum].y2 =UnitBox.bottom;
				pImgScrnView1->BorderRect(UnitBox, F_LIGHTGREEN);
				pnum++;
			}
		}
		pImgScrnView1->Invalidate(false);
	}
}



BYTE Insp2SobelImg[IMAGE_X_SIZE2*IMAGE_Y_SIZE2];
//Inlet Teach Sequence 
void CTeachProc::Cam1SetTeachData(int hs,int vs,float scale)
{
	box		b1;
	CRect	rect; 	
	int		sx =0, sy =0, dx =0, dy =0, Px =0, Py =0, pnum =0, cx =0, cy =0;
	
	if(bInUnitAreaTeach)		
		InUnitAreaTracker.GetTrueRect(&rect);		// Unit Pitch
	else if(bInUnitEdgeTeach)		
		InUnitEdgeTracker.GetTrueRect(&rect);		// Unit Pitch
	else if(bIdAreaTeach)		
		IdAreaTracker.GetTrueRect(&rect);			// Unit Pitch
	else if(bOcrAreaTeach)		
		OcrAreaTracker.GetTrueRect(&rect);			// Unit Pitch
	else if(bOcrCharSize)		
		OcrCharTracker.GetTrueRect(&rect);			// OCR Character Size
	else if(bInMarkAreaTeach)
		InMarkAreaTeach.GetTrueRect(&rect);
	else if(bInTHRES)
		InTHRES.GetTrueRect(&rect);
	b1.x1 = (int)rect.left; 
	b1.y1 = (int)rect.top;
	b1.x2 = (int)rect.right; 
	b1.y2 = (int)rect.bottom;
    
	CRect realr =pImgScrnView2->Exlib.GetRealRectPosition(rect, scale, hs, vs);    //Type of Crect
	realr.left   += 1; 
	realr.top    += 1;
	realr.right  += 0;
	realr.bottom += 0;
	

	CRect GaugeR[4];
	if( bInUnitAreaTeach )
	{
	    int ColNum,RowNum;

		ColNum = theApp.MarkPkg.PkgCol;
		RowNum = theApp.MarkPkg.PkgRow;
		//pImgScrnView2->ZoomInOutandFit(2);		
	    pFrame1->CallPitchAdjDlg1();			// Pitch Dialog   		
		theApp.MarkPkg.InUnitPitchTrack = realr;
	
		CRect UnitBox;
		int Px =0, Py =0, cx =0, cy =0;
		Px = theApp.MarkPkg.InPkgPitchX;
		Py = theApp.MarkPkg.InPkgPitchY;
		
		sx = realr.left;
		sy = realr.top;
		dx = realr.right  - realr.left;
		dy = realr.bottom - realr.top;
		
		int pnum = 0;
		for(int j = 0; j < ColNum; j++)
		{
			for(int i = 0; i < RowNum; i++)			//일부러 뒤집음 
			{
				UnitBox.left   = sx +Px *i;
				UnitBox.top    = sy +Py *j;
				UnitBox.right  = UnitBox.left +dx;
				UnitBox.bottom = UnitBox.top  +dy;

				cx = UnitBox.left +dx/2;
				cy = UnitBox.top  +dy/2;

				// Outlet Package Area
				theApp.MarkPkg.INUnitAreaBox[pnum].x1 = UnitBox.left;
				theApp.MarkPkg.INUnitAreaBox[pnum].y1 = UnitBox.top;
				theApp.MarkPkg.INUnitAreaBox[pnum].x2 = UnitBox.right;
				theApp.MarkPkg.INUnitAreaBox[pnum].y2 = UnitBox.bottom;
				pImgScrnView2->BorderRect(UnitBox, F_LIGHTGREEN);
				
				pnum++;
			}
		}
		
		pImgScrnView2->Invalidate(false);		
		return;
	}
	else if(bInUnitEdgeTeach)
	{
		

		//bInUnitEdgeTeach	= false;

		int ColNum = theApp.MarkPkg.PkgCol;
		int RowNum = theApp.MarkPkg.PkgRow;
		
		theApp.MarkPkg.InUnitEdgeTrack = realr;
		sx = realr.left;
		sy = realr.top;
		dx = realr.right  - realr.left;
		dy = realr.bottom - realr.top;

		pImgScrnView2->BorderRect(theApp.MarkPkg.InUnitEdgeTrack, F_LIGHTGREEN);

		pFrame1->CallEdgeBoxSizeDlg();    //EdgeBoxSize Dlg

		CRect UnitBox;
		int Px =0, Py =0, cx =0, cy =0;
		Px = theApp.MarkPkg.InPkgPitchX;
		Py = theApp.MarkPkg.InPkgPitchY;
		
		sx = realr.left;
		sy = realr.top;
		dx = realr.right  - realr.left;
		dy = realr.bottom - realr.top;
		
		int pnum = 0;
		
//		float ed_rate1;
//		float ed_rate2;

		int EdgeCol = 0;

// 		theApp.MarkPkg.nPreEdgePara1
// 		theApp.MarkPkg.nPreEdgePara2

		for(int j = 0; j < ColNum; j++)
		{
			for(int i = 0; i < RowNum; i++)			//일부러 뒤집음 
			{
				UnitBox.left   = sx +Px *i;
				UnitBox.top    = sy +Py *j;
				UnitBox.right  = UnitBox.left +dx;
				UnitBox.bottom = UnitBox.top  +dy;
				
				cx = UnitBox.left +dx/2;
				cy = UnitBox.top  +dy/2;

				cy = UnitBox.top  +dy/2;
				if (i == 2)
				{
					EdgeCol = theApp.MarkPkg.nPreEdgeCol0;
				}
				if (i == 1)
				{
					EdgeCol = theApp.MarkPkg.nPreEdgeCol1;
				}
				if (i == 0)
				{
					EdgeCol = theApp.MarkPkg.nPreEdgeCol2;
				}
				
				pImgScrnView2->BorderRect( (short)UnitBox.left, (short)(UnitBox.top-EdgeCol), (short)UnitBox.right, (short)(UnitBox.bottom-EdgeCol), F_LIGHTGREEN);

// 				CRect edgebox1;
// 				edgebox1.SetRect(UnitBox.left-(UnitBox.Width()*0.12)*ed_rate1, UnitBox.top+UnitBox.Height()/3-15*ed_rate2, 
// 								 UnitBox.left+(UnitBox.Width()*0.12)*ed_rate1, UnitBox.top+UnitBox.Height()/3+15*ed_rate2);
// 				
// 				CRect edgebox2;
// 				edgebox2.SetRect(UnitBox.left+UnitBox.Width()/3-15*ed_rate2, UnitBox.top-UnitBox.Height()*0.16*ed_rate1, 
// 								 UnitBox.left+UnitBox.Width()/3+15*ed_rate2, UnitBox.top+UnitBox.Height()*0.16*ed_rate1);
// 				
// 				CRect edgebox3;
// 				edgebox3.SetRect(UnitBox.left+UnitBox.Width()*2/3-15*ed_rate2, UnitBox.top-UnitBox.Height()*0.16*ed_rate1, 
// 								 UnitBox.left+UnitBox.Width()*2/3+15*ed_rate2, UnitBox.top+UnitBox.Height()*0.16*ed_rate1);
// 				
// 				CRect edgebox4;
// 				edgebox4.SetRect(UnitBox.right-(UnitBox.Width()*0.12)*ed_rate1, UnitBox.top+UnitBox.Height()/3-15*ed_rate2, 
// 								 UnitBox.right+(UnitBox.Width()*0.12)*ed_rate1, UnitBox.top+UnitBox.Height()/3+15*ed_rate2);
// 				
// 				CRect edgebox5;
// 				edgebox5.SetRect(UnitBox.right-(UnitBox.Width()*0.12)*ed_rate1, UnitBox.top+UnitBox.Height()*2/3-15*ed_rate2, 
// 								 UnitBox.right+(UnitBox.Width()*0.12)*ed_rate1, UnitBox.top+UnitBox.Height()*2/3+15*ed_rate2);
// 				
// 				CRect edgebox6;
// 				edgebox6.SetRect(UnitBox.left+UnitBox.Width()/3-15*ed_rate2, UnitBox.bottom-(UnitBox.Height()*0.15)*ed_rate1, 
// 								 UnitBox.left+UnitBox.Width()/3+15*ed_rate2, UnitBox.bottom+(UnitBox.Height()*0.15)*ed_rate1);
// 				
// 				CRect edgebox7;
// 				edgebox7.SetRect(UnitBox.left+UnitBox.Width()*2/3-15*ed_rate2, UnitBox.bottom-(UnitBox.Height()*0.15)*ed_rate1, 
// 								 UnitBox.left+UnitBox.Width()*2/3+15*ed_rate2, UnitBox.bottom+(UnitBox.Height()*0.15)*ed_rate1);
// 				
// 				CRect edgebox8;
// 				edgebox8.SetRect(UnitBox.left-(UnitBox.Width()*0.12)*ed_rate1, UnitBox.top+UnitBox.Height()*2/3-15*ed_rate2, 
// 								 UnitBox.left+(UnitBox.Width()*0.12)*ed_rate1, UnitBox.top+UnitBox.Height()*2/3+15*ed_rate2);

				CRect edgebox1;
				edgebox1.SetRect(UnitBox.left-theApp.MarkPkg.nPreEdgeLength2/2, cy-theApp.MarkPkg.nPreEdgePara4/2-theApp.MarkPkg.nPreEdgePara2/2-EdgeCol, 
					UnitBox.left+theApp.MarkPkg.nPreEdgeLength2/2, cy-theApp.MarkPkg.nPreEdgePara4/2+theApp.MarkPkg.nPreEdgePara2/2-EdgeCol);
				
				CRect edgebox2;
				edgebox2.SetRect(cx-theApp.MarkPkg.nPreEdgePara3/2-theApp.MarkPkg.nPreEdgePara2/2, UnitBox.top-theApp.MarkPkg.nPreEdgePara1/2-EdgeCol, 
					cx-theApp.MarkPkg.nPreEdgePara3/2+theApp.MarkPkg.nPreEdgePara2/2, UnitBox.top+theApp.MarkPkg.nPreEdgePara1/2-EdgeCol);
				
				CRect edgebox3;
				edgebox3.SetRect(cx+theApp.MarkPkg.nPreEdgePara3/2-theApp.MarkPkg.nPreEdgePara2/2, UnitBox.top-theApp.MarkPkg.nPreEdgePara1/2-EdgeCol, 
					cx+theApp.MarkPkg.nPreEdgePara3/2+theApp.MarkPkg.nPreEdgePara2/2, UnitBox.top+theApp.MarkPkg.nPreEdgePara1/2-EdgeCol);
				
				CRect edgebox4;
				edgebox4.SetRect(UnitBox.right-theApp.MarkPkg.nPreEdgeLength2/2, cy-theApp.MarkPkg.nPreEdgePara4/2-theApp.MarkPkg.nPreEdgePara2/2-EdgeCol, 
					UnitBox.right+theApp.MarkPkg.nPreEdgeLength2/2, cy-theApp.MarkPkg.nPreEdgePara4/2+theApp.MarkPkg.nPreEdgePara2/2-EdgeCol);
				
				CRect edgebox5;
				edgebox5.SetRect(UnitBox.right-theApp.MarkPkg.nPreEdgeLength2/2, cy+theApp.MarkPkg.nPreEdgePara4/2-theApp.MarkPkg.nPreEdgePara2/2-EdgeCol, 
					UnitBox.right+theApp.MarkPkg.nPreEdgeLength2/2, cy+theApp.MarkPkg.nPreEdgePara4/2+theApp.MarkPkg.nPreEdgePara2/2-EdgeCol);
				
				CRect edgebox6;
				edgebox6.SetRect(cx-theApp.MarkPkg.nPreEdgePara3/2-theApp.MarkPkg.nPreEdgePara2/2, UnitBox.bottom-theApp.MarkPkg.nPreEdgePara1/2-EdgeCol, 
					cx-theApp.MarkPkg.nPreEdgePara3/2+theApp.MarkPkg.nPreEdgePara2/2, UnitBox.bottom+theApp.MarkPkg.nPreEdgePara1/2-EdgeCol);
				
				CRect edgebox7;
				edgebox7.SetRect(cx+theApp.MarkPkg.nPreEdgePara3/2-theApp.MarkPkg.nPreEdgePara2/2, UnitBox.bottom-theApp.MarkPkg.nPreEdgePara1/2-EdgeCol, 
					cx+theApp.MarkPkg.nPreEdgePara3/2+theApp.MarkPkg.nPreEdgePara2/2, UnitBox.bottom+theApp.MarkPkg.nPreEdgePara1/2-EdgeCol);
				
				CRect edgebox8;
				edgebox8.SetRect(UnitBox.left-theApp.MarkPkg.nPreEdgeLength2/2, cy+theApp.MarkPkg.nPreEdgePara4/2-theApp.MarkPkg.nPreEdgePara2/2-EdgeCol, 
								 UnitBox.left+theApp.MarkPkg.nPreEdgeLength2/2, cy+theApp.MarkPkg.nPreEdgePara4/2+theApp.MarkPkg.nPreEdgePara2/2-EdgeCol);

				pImgScrnView2->BorderRect(edgebox1, F_LIGHTBLUE);
				pImgScrnView2->BorderRect(edgebox2, F_LIGHTBLUE);
				pImgScrnView2->BorderRect(edgebox3, F_LIGHTBLUE);
				pImgScrnView2->BorderRect(edgebox4, F_LIGHTBLUE);
				pImgScrnView2->BorderRect(edgebox5, F_LIGHTBLUE);
				pImgScrnView2->BorderRect(edgebox6, F_LIGHTBLUE);
				pImgScrnView2->BorderRect(edgebox7, F_LIGHTBLUE);
				pImgScrnView2->BorderRect(edgebox8, F_LIGHTBLUE);
				
			}
		}
		//이곳에 구현
		pImgScrnView2->Invalidate(false);		
		return;

	}
	else if( bIdAreaTeach )
	{
		bIdAreaTeach	= false;
		
		
		theApp.MarkPkg.IdAreaTrack = realr;  // PreAlign Area
		sx = realr.left;					
		sy = realr.top;
		dx = realr.right  - realr.left;    
		dy = realr.bottom - realr.top;

		pFrame1->EFind.MakeModelArray(1, 0, sx, sy, dx, dy, IMAGE_X_SIZE2, IMAGE_Y_SIZE2);
		pFrame1->EFind.FindModelArray(1, 0, sx, sy, dx, dy, 20, 20, IMAGE_X_SIZE2, IMAGE_Y_SIZE2);
	
		
		theApp.MarkPkg.AlignPt[1][0].x = (float)pFrame1->EFind.ResultX[1][0];
		theApp.MarkPkg.AlignPt[1][0].y = (float)pFrame1->EFind.ResultY[1][0];
		
			
		pImgScrnView2->Invalidate(false);	
		
		if(!theApp.MarkPkg.ChkPin1Insp)
		{
			
			bOcrAreaTeach	= true;
			pImgScrnView2->NextTeachPosScroll(theApp.MarkPkg.OcrAreaTrack);
		}

	}
	
	else if( bOcrAreaTeach )
	{
		bOcrAreaTeach = false;
		
		//dihans_130706 , 작업자가 메뉴뉴얼 티칭시 아무 영역에서 티칭하도록 수정.
		//theApp.MarkPkg.OcrAreaTrack = realr;
		if( AfxMessageBox("Do you want to setting Teaching Position to Start Position?", MB_YESNO) == IDYES )
		{
			theApp.MarkPkg.OcrAreaTrack = realr;
			m_bPreStartPos = TRUE;
		}
		else
			m_bPreStartPos = FALSE;

		m_rcOcr = realr;

		sx = realr.left;
		sy = realr.top;
		dx = realr.right  - realr.left;
		dy = realr.bottom - realr.top;
		
		//pImgScrnView2->BorderRect(theApp.MarkPkg.OcrAreaTrack, F_LIGHTGREEN);
		pImgScrnView2->BorderRect(realr, F_LIGHTGREEN);
		if(pFrame1->bABoard)
		{
			pFrame1->Board.Insp2.InspOcr(true, sx-2, sy-2, dx+4, dy+4);
		}
		else
		{
			pFrame1->MBoard.Insp2.InspOcr(true, sx-2, sy-2, dx+4, dy+4);
		}
	
		
		BYTE* ReferImg =new BYTE[IMAGE_X_SIZE2 *IMAGE_Y_SIZE2];
		memset(ReferImg, 0, IMAGE_X_SIZE2 *IMAGE_Y_SIZE2);
		if(pFrame1->bABoard)
		{
			memcpy(ReferImg,pFrame1->Board.InspImg2,IMAGE_X_SIZE2 *IMAGE_Y_SIZE2);		
		}
		else
		{
			memcpy(ReferImg,pFrame1->MBoard.InspImg2,IMAGE_X_SIZE2 *IMAGE_Y_SIZE2);
		}
	
		box Refb;
		Refb.x1 =realr.left;
		Refb.y1 =realr.top ;
		Refb.x2 =realr.right ;
		Refb.y2 =realr.bottom ;
		
		Refb.x2 -=((Refb.x2 -Refb.x1) %4);
		Refb.y2 -=((Refb.y2 -Refb.y1) %4);		
		
		BuildOcrReferImg( ReferImg, Refb);
		pFrame1->OcrRefer.ReBuildMarkReferImg(Refb, ReferImg);

		if(ReferImg != NULL)
		{
			delete[] ReferImg;
			ReferImg =NULL;
		}
		
		//dihans_130324 , ocr 티칭이 끝나면 화면의 체크 박스를 푼다.
		pFrame1->AutoTeachDlg.SetCheckPreAuto(false);

//		pImgScrnView2->Invalidate(false);			
// 		if(theApp.MarkPkg.bChkInMark)
// 		{
// 			bInMarkAreaTeach	= true;
// 			pImgScrnView2->NextTeachPosScroll(theApp.MarkPkg.InMarkAreaTeachTracker);
// 		}

	}
	else if(bInMarkAreaTeach)
	{
		bInMarkAreaTeach	= false;
		theApp.MarkPkg.InMarkAreaTeachTracker = realr;
		sx = realr.left;
		sy = realr.top;
		dx = realr.right  - realr.left;
		dy = realr.bottom - realr.top;
			
	    pImgScrnView2->BorderRect(theApp.MarkPkg.InMarkAreaTeachTracker, F_RED);
	}
	else if( bOcrCharSize )
	{
		theApp.MarkPkg.OcrCharTrack = realr;    // OCR Character Size

		sx = realr.left;
		sy = realr.top;
		dx = realr.right  - realr.left;
		dy = realr.bottom - realr.top;

     	///////////////////////////////////////////////////////////////////////////////////////////
		// OCR Character Size Operation
		POINT ptCenter;
		CRect CharRect, DrawRect;

		CharRect = theApp.MarkPkg.OcrCharTrack;
		ptCenter.x = (CharRect.right+CharRect.left) / 2;
		ptCenter.y = (CharRect.bottom+CharRect.top) / 2;

		int nMaxHeight	= theApp.MarkPkg.nMaxOCRCharHeight;
		int nMaxWidth	= theApp.MarkPkg.nMaxOCRCharWidth;
		int nMinHeight	= theApp.MarkPkg.nMinOCRCharHeight;
		int nMinWidth	= theApp.MarkPkg.nMinOCRCharWidth;

		DrawRect.left	= ptCenter.x - nMaxWidth/2;
		DrawRect.right	= ptCenter.x + nMaxWidth/2;
		DrawRect.top	= ptCenter.y - nMaxHeight/2;
		DrawRect.bottom	= ptCenter.y + nMaxHeight/2;
		pImgScrnView2->BorderRect(DrawRect, F_LIGHTRED);

		DrawRect.left	= ptCenter.x - nMinWidth/2;
		DrawRect.right	= ptCenter.x + nMinWidth/2;
		DrawRect.top	= ptCenter.y - nMinHeight/2;
		DrawRect.bottom	= ptCenter.y + nMinHeight/2;
		pImgScrnView2->BorderRect(DrawRect, F_YELLOW);
		///////////////////////////////////////////////////////////////////////////////////////////

		// bOcrCharSize = false;
		//	pImgScrnView2->Invalidate();
	}
	else if( bInTHRES )
	{
		bInTHRES	= false;
		theApp.MarkPkg.InTHRESTracker = realr;

		int Total_Level = 0; 
		int Total_Average = 0; 
		int Total_Pixel = 0;
		CString buf;
		//////////////////////////////////////////////////////////////////////////
		bInTHRES = false;
		theApp.MarkPkg.InTHRESTracker =realr;    //Mark Area    SurfaceTrack Area도 이곳에서 얻는다.
		int xx = 0;
		for(xx = theApp.MarkPkg.InTHRESTracker.left ; xx <= theApp.MarkPkg.InTHRESTracker.right;xx++)
		{
			for(int yy = theApp.MarkPkg.InTHRESTracker.top ; yy <= theApp.MarkPkg.InTHRESTracker.bottom;yy++)
			{
				if(pFrame1->bABoard)
				{
					Total_Level +=  pFrame1->Board.InspImg2[xx +yy*IMAGE_X_SIZE1];	
				}
				else
				{
					Total_Level +=  pFrame1->MBoard.InspImg2[xx +yy*IMAGE_X_SIZE1];
				}
				
				Total_Pixel++;
			}
		}
		if(0 !=Total_Pixel)
		{
			Total_Average = Total_Level/Total_Pixel;
		}
		else 
		{
			Total_Average = Total_Level/1;
		}
		for( xx = 0 ; xx<5;xx++)
		{
			pImgScrnView2->BorderRect((short)(theApp.MarkPkg.InTHRESTracker.left - xx), (short)(theApp.MarkPkg.InTHRESTracker.top - xx),
				(short)(theApp.MarkPkg.InTHRESTracker.right + xx), (short)(theApp.MarkPkg.InTHRESTracker.bottom + xx), F_ORANGE);
		}
		pImgScrnView2->Invalidate(false);
		buf.Format("Threshold = %d",Total_Average);
		pImgScrnView2->TextOut(	(short)theApp.MarkPkg.InTHRESTracker.left-30, (short)theApp.MarkPkg.InTHRESTracker.top+35, 
			buf, F_LIGHTRED, F_LIGHTRED, 15);
	
		pFrame1->AutoTeachDlg.m_PreThres.SetCheck(false);
	}	

	
	pImgScrnView2->Invalidate(false);	
	
}


void CTeachProc::Cam2SetTeachData(int hs,int vs,float scale)
{
	  
}


void CTeachProc::Cam3SetTeachData(int hs,int vs,float scale)
{
	  

         
}



//  digit_degree =  theta * 180 / ANGLE_PI; -- theta = digit_degree * ANGLE_PI / 180;
double  Measure_degree( double  x1, double  y1, double  x2, double  y2)
{
	double   x, y;
	x =x2 - x1;		// delta x
	y =y2 - y1;		// delta y

	//("\ndelta x: %d, delta y: %d\n", x, y);

	if (x ==0.0f)   
	{
		if      (y >  0.0f)    return  ( ANGLE_PI * 0.5f );
		return ( ANGLE_PI * 1.5 );
	}
	if (y == 0.0f)    
	{
		if      (x <  0.0f)    return  ( ANGLE_PI );
		return  ( 0.0f);
	}
	if (x > 0.0f)     
	{
		if      (y >  0.0f)    return  atan( y / x );
		//return  ( (float)(2.0f * ANGLE_PI - atan( -y / x)) );
		return  ( -atan( -y / x) );
	}
	if (x < 0.0f) 
    {
		if      (y >  0.0f)    return((ANGLE_PI - atan( y / -x)));
		return ( atan( y / x) + ANGLE_PI );
	}
	return  atan( y / x );
}

void CTeachProc::SetCam0BallMapData(int ProNo)
{


    
}


void CTeachProc::SetCam1BallMapData(int ProNo)
{
    //CEasyObject Obj;


	
}

void CTeachProc::SetCam2BallMapData(int ProNo)
{
   
}

void CTeachProc::SetCam3BallMapData(int ProNo)
{

}


void CTeachProc::SetGridTeachType(bool bType)
{

	bGridTeachType=bType; 
}






_FPOINT CTeachProc::GetLineGaugePoint(int Cam,int Type, CRect realr, int ESearchDir,int ESearchType,double* slope,BYTE Thres)
{
	_FPOINT fp;
     
	if(Cam==0)
	{
		if(pFrame1->bABoard)
		{
			pFrame1->EGauge.ImageTransfer(0,IMAGE_X_SIZE1,IMAGE_Y_SIZE1,pFrame1->Board.InspImg1);
		}
		else
		{
			pFrame1->EGauge.ImageTransfer(0,IMAGE_X_SIZE1,IMAGE_Y_SIZE1,pFrame1->MBoard.InspImg1);
		}
		
    	if(Type==0) //Inner Lid Edge
          fp =pFrame1->EGauge.LineGaugeMeasure(0, realr, ESearchDir, ESearchType, slope, Thres);
	    //else 
	      //fp =pFrame1->EGauge.LidCornerLineGaugeMeasure(0, realr, ESearchDir, ESearchType, slope, Thres);
	}



	else if(Cam==1)
	{
		if(pFrame1->bABoard)
		{
			pFrame1->EGauge.ImageTransfer(1,IMAGE_X_SIZE2,IMAGE_Y_SIZE2,pFrame1->Board.InspImg2);	
		}
		else
		{
			pFrame1->EGauge.ImageTransfer(1,IMAGE_X_SIZE2,IMAGE_Y_SIZE2,pFrame1->MBoard.InspImg2);
		}
		
    	if(Type==0) //Inner Lid Edge
          fp =pFrame1->EGauge.LineGaugeMeasure(1, realr, ESearchDir, ESearchType, slope, Thres);
	    //else 
	    //  fp =pFrame1->EGauge.LidCornerLineGaugeMeasure(1, realr, ESearchDir, ESearchType, slope, Thres);
	}
	
	return fp;
}

void CTeachProc::MakeBboxRefer()
{

	
}

void CTeachProc::ShowUnitArea()
{
    int pnum=0;
	int ColNum,RowNum;
	ColNum = theApp.MarkPkg.PkgCol;
    RowNum = theApp.MarkPkg.PkgRow;

	
	for(int j=0; j<ColNum; j++)
	{
		 for(int i=0; i<RowNum; i++)
		 {
			 pImgScrnView1->BorderRect(theApp.MarkPkg.OutUnitAreaBox[pnum],F_LIGHTGRAY);
		     pnum++;
		 }
		 
	}

}

bool CTeachProc::CalcuIntersectionPoint(CRect r1,_FPOINT fp1,CRect r2,_FPOINT fp2,double s1,double s2,_FPOINT* Resp)
{
   _FPOINT fp;
    // y=ax+b;
   double V1[2],V2[2],V3[2],V4[2];
   double Res[2];   

   //ESetAngleUnit(E_ANGLE_UNIT_DEGREES);
   //double angle=pFrame1->EGauge.m_LineGauge.GetMeasuredAngle();


   double b;
   //b=-fp1.y-s1*fp1.x;
   double slope=tan(-s1*RAD);
   b=-fp1.y-slope* fp1.x;
   
   //첫 번째 X1, Y1
   //y=s1*x+b;
   if(slope==0) 
   {
	   //AfxMessageBox("Detect Slope1=0");
	   //return false;
	   slope=0.00000000001;
   }

   V1[0] = (-r1.top-b)/slope;//x1
   V1[1] = -r1.top;//y1

   V2[0] = (-r1.bottom-b)/slope; //x2
   V2[1] = -r1.bottom;//y2
   
   //pImgScrnView1->CrossDraw(V1[0]+0.5f,fabs(V1[1])+0.5f,10,F_LIGHTBLUE);
   //pImgScrnView1->CrossDraw(V2[0]+0.5f,fabs(V2[1])+0.5f,10,F_LIGHTBLUE);
  
   //s2=-0.606;
   
   slope=tan(-s2*RAD);
   if(slope==0){
	   //return false;
       //AfxMessageBox("Detect Slope2=0");
	   slope=0.000000000001;
   }
   b=-fp2.y-slope* fp2.x;
   //첫 번째 X1,Y1
   //y=s1*x+b;
   V3[0] = r2.left;
   V3[1] = slope*r2.left+b;

   V4[0] = r2.right;
   V4[1] = slope*r2.right+b;

   //pImgScrnView1->CrossDraw(V3[0]+0.5f,fabs(V3[1])+0.5f,10,F_LIGHTBLUE);
   //pImgScrnView1->CrossDraw(V4[0]+0.5f,fabs(V4[1])+0.5f,10,F_LIGHTBLUE);

   calcintersection(V1,V2,V3,V4,Res);
   fp.x=(float)Res[0];
   fp.y=fabs((float)Res[1]);
   Resp->x=(float)Res[0];  Resp->y=(float)(fabs(Res[1])); 
   
   return true;
}


#define  MAXITER  50
#define  EPS      10e-10
void CTeachProc::calcintersection(double *V1, double *V2, double *V3, double *V4, double *X)
{
    double t1, s1, del_t, del_s, Fts, Gts;
	
    t1 = s1 = 0.;

    for(int iter=0; iter < MAXITER ; iter++){
        Fts = (*V2-*V1)*t1-(*V4-*V3)*s1+*V1-*V3;
        Gts = (*(V2+1)-*(V1+1))*t1-(*(V4+1)-*(V3+1))*s1+*(V1+1)-*(V3+1);

        del_t = ( Gts-(*(V4+1)-*(V3+1))/(*V4-*V3)*Fts )
               /( (*(V4+1)-*(V3+1))*(*V2-*V1)/(*V4-*V3)-(*(V2+1)-*(V1+1)) ); 
        del_s = ( Fts+(*V2-*V1)*del_t )/(*V4-*V3);

        t1 = t1 + del_t;
        s1 = s1 + del_s;
        if(del_t < EPS && del_s < EPS) break;  
    }//...for

    *X = t1*(*V2-*V1)+*V1;
    *(X+1) = t1*(*(V2+1)-*(V1+1))+*(V1+1);
}
