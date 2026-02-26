// EasyGauge.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "EasyGauge.h"
#include "Math.h"
#include "Prof.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEasyGauge


float DevThres=0;
float HvTol=0;


CEasyGauge::CEasyGauge()
{

}

CEasyGauge::~CEasyGauge()
{
//	AfxMessageBox("CEasyGauge");	
}


BEGIN_MESSAGE_MAP(CEasyGauge, CWnd)
	//{{AFX_MSG_MAP(CEasyGauge)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CEasyGauge message handlers

void CEasyGauge::Init()
{

	DevThres=(float)GetProfDbl("C:\\HitvWork\\Gauge.ini","DEVTHRES","DevThres");
	HvTol  =(float)GetProfDbl("C:\\HitvWork\\Gauge.ini","HVTOL","HvTol");


}





//Easy Gauge LINE 찾는 함수 
_FPOINT CEasyGauge::LineGaugeMeasure(int CamNo, CRect realr,int ESearchDir,int ESearchType,double* slope,BYTE Thres)
{

    FPOINT fp;
    int cx, cy;
	float w,h;
    cx =realr.left +realr.Width()/2;
	cy =realr.top  +realr.Height()/2;
    w =(float)realr.Width();
	h =(float)realr.Height();

	m_LineGauge.SetType(MEASURE_LINE);
	m_LineGauge.SetNominalX((float)cx);
	m_LineGauge.SetNominalY((float)cy);
	ESetTraceMode(E_TRACE_SILENT);
	ESetAngleUnit(E_ANGLE_UNIT_DEGREES);
    //m_LineGauge.SetInverseTransition(MEASURE_TOP_BOTTOM_LEFT_RIGHT);

	m_LineGauge.SetPixelDimensions(1.000000f, 1.000000f, &EUnitNone);
	m_LineGauge.SetNominalSlope(0.0f);

	//TOP 방향 
	 if(ESearchDir == 0)
	 {
		m_LineGauge.SetOutlineTolerance(h/2);
	    m_LineGauge.SetBaseSize(w);
		m_LineGauge.SetBaseAngle(0);
		m_LineGauge.SetBaseVertically(MEASURE_HORIZONTAL);
		//m_LineGauge.SetPointToleranceVertically(MEASURE_HORIZONTAL);
		m_LineGauge.SetTransitionChoice(MEASURE_FROM_BEGIN);
		//m_LineGauge.SetTransitionChoice(MEASURE_BEST_SHARPNESS);
		//m_LineGauge.SetTransitionType(MEASURE_WB);
	 }

	 //RIGHT 방향 
	 else if(ESearchDir == 1)
	 {
		m_LineGauge.SetOutlineTolerance(w/2);
	    m_LineGauge.SetBaseSize(h);
		m_LineGauge.SetBaseAngle(90);
		m_LineGauge.SetBaseVertically(MEASURE_VERTICAL);
		//m_LineGauge.SetPointToleranceVertically(MEASURE_VERTICAL);
		m_LineGauge.SetTransitionChoice(MEASURE_FROM_BEGIN);
		//m_LineGauge.SetTransitionType(MEASURE_BW);
	 }
	
	 //BOTTOM 방향 
	 else if(ESearchDir==2)
	 {
		m_LineGauge.SetOutlineTolerance(h/2);
	    m_LineGauge.SetBaseSize(w);
		m_LineGauge.SetBaseAngle(0);
		m_LineGauge.SetBaseVertically(MEASURE_HORIZONTAL);
		//m_LineGauge.SetPointToleranceVertically(MEASURE_HORIZONTAL);
		m_LineGauge.SetTransitionChoice(MEASURE_FROM_END);
		//m_LineGauge.SetTransitionType(MEASURE_BW);
	 }
	
	else if(ESearchDir == 3) 
	{
		m_LineGauge.SetOutlineTolerance(w/2);
	    m_LineGauge.SetBaseSize(h);
		m_LineGauge.SetBaseAngle(90);
		m_LineGauge.SetBaseVertically(MEASURE_VERTICAL);
		//m_LineGauge.SetPointToleranceVertically(MEASURE_VERTICAL);
		m_LineGauge.SetTransitionChoice(MEASURE_FROM_BEGIN);
		//m_LineGauge.SetTransitionType(MEASURE_WB);
	}
	
	switch(ESearchType)
	{
       case 0:
		   m_LineGauge.SetTransitionType(MEASURE_BW);      
	   break;

	   case 1:
		   m_LineGauge.SetTransitionType(MEASURE_WB);
	   break;

	   case 2:
	   break;

	   default:
		break;
	}
	
	
	m_LineGauge.SetNominalSlope(0.0);
	m_LineGauge.SetSamplingStep(2);
	m_LineGauge.SetTransitionMinGrayStep(40);
	m_LineGauge.SetProjectionThickness(2);
	
	
	DevThres= (float)GetProfDbl("C:\\HitvWork\\Gauge.ini","DEVTHRES","DevThres");
	HvTol  =(float)GetProfDbl("C:\\HitvWork\\Gauge.ini","HVTOL","HvTol");


	m_LineGauge.SetDerivativeThreshold(15);
	m_LineGauge.SetPointHVTolerance(15);
	
	
	//m_LineGauge.SetPixelDimensions(1,1);
    m_LineGauge.SetFilteringThreshold(2);
	m_LineGauge.SetFilteringCount(6);
    //m_LineGauge.SetTransitionNumber(TrasnsitIndex);
	m_LineGauge.SetTransitionSmoothing(MEASURE_NO_SMOOTHING);
 

	int sx	= abs(realr.left);
	int sy	= abs(realr.top);
	int ddx = abs(realr.Width());
	int ddy = abs(realr.Height());



	// Moonjean
	if( realr.left<=0 || realr.left >= IMAGE_X_SIZE2-1)
	{
		fp.x = 1;
		fp.y = 1;
		return fp;
	}
	if( realr.right<=0 || realr.right >= IMAGE_X_SIZE2-1)
	{
		fp.x = 1;
		fp.y = 1;
		return fp;
	}
	if( realr.top<=0 || realr.top >= IMAGE_Y_SIZE2-1)
	{
		fp.x = 1;
		fp.y = 1;
		return fp;
	}
	if( realr.bottom<=0 || realr.bottom >= IMAGE_Y_SIZE2-1)
	{
		fp.x = 1;
		fp.y = 1;
		return fp;
	}


	EImageBW8& Src = m_Image[0];
	EROIBW8 ROI(&Src, sx, sy, ddx, ddy);
	MsrFitLine(&Src, &m_LineGauge);

   
   
   fp.x= m_LineGauge.GetMeasuredX();//+sx;
   fp.y= m_LineGauge.GetMeasuredY();//+sy;
   
   *slope= m_LineGauge.GetMeasuredAngle();
   
	return fp;

}


_FPOINT CEasyGauge::InsideLineGaugeMeasure(int CamNo, CRect realr,int ESearchDir,int ESearchType,double* slope,BYTE Thres)
{

 
    FPOINT fp;
	m_eGaugeType= INS_LINE_GAUGE;

    int cx,cy,w,h;
    cx=realr.left+(realr.right-realr.left)/2;
	cy=realr.top+(realr.bottom-realr.top)/2;
    w =realr.right-realr.left;
	h =realr.bottom-realr.top;
	

	
	m_InsideGauge.SetCenter((FLOAT32)cx, (FLOAT32)cy);
	if(ESearchDir==0){
		m_InsideGauge.SetAngle(0);
		m_InsideGauge.SetLength((FLOAT32)w);
        m_InsideGauge.SetTolerance((FLOAT32)(h/2));
		m_InsideGauge.SetTransitionChoice(GGE_NTH_FROM_BEGIN);

	}
	if(ESearchDir==1)
	{
		m_InsideGauge.SetAngle(90);
		m_InsideGauge.SetLength((FLOAT32)h);
        m_InsideGauge.SetTolerance((FLOAT32)(w/2));
		m_InsideGauge.SetTransitionChoice(GGE_NTH_FROM_BEGIN);
	}
	if(ESearchDir==2){
		m_InsideGauge.SetAngle(180);
		m_InsideGauge.SetLength((FLOAT32)w);
        m_InsideGauge.SetTolerance((FLOAT32)(h/2));
		m_InsideGauge.SetTransitionChoice(GGE_NTH_FROM_BEGIN);
	}
	if(ESearchDir==3) {
		m_InsideGauge.SetAngle(270);
		m_InsideGauge.SetLength((FLOAT32)h);
        m_InsideGauge.SetTolerance((FLOAT32)(w/2));
		m_InsideGauge.SetTransitionChoice(GGE_LARGEST_AMPLITUDE);
	}

	switch(ESearchType)
	{
       case MEASURE_WB:
        m_InsideGauge.SetTransitionType(GGE_WB);
	   break;

	   case MEASURE_BW:
	    m_InsideGauge.SetTransitionType(GGE_BW);
	   break;
 
	}
	
    m_InsideGauge.SetKnownAngle(false);
	m_InsideGauge.SetSmoothing(0);
	m_InsideGauge.SetTransitionIndex(0);

	m_InsideGauge.SetThreshold(180);
	//m_LineGauge.SetThreshold(15);
    // MeasuredLine = ELineGauge1.GetMeasuredLine();
    m_InsideGauge.SetMinAmplitude(6);
	m_InsideGauge.SetMinArea(8);
    m_InsideGauge.SetThickness(3);
	
	m_InsideGauge.SetNumFilteringPasses((UINT32)1.1);
    m_InsideGauge.SetFilteringThreshold(1.10000f);
	//m_LineGauge.SetSmoothing(0);
    
	m_InsideGauge.Measure(&m_Image[0]);
	
	fp.x=m_InsideGauge.GetMeasuredLine().GetX();
	fp.y=m_InsideGauge.GetMeasuredLine().GetY();
	*slope= m_InsideGauge.GetMeasuredLine().GetAngle();

	return fp;


}



bool CEasyGauge::CircleGaugeMeasure(int CamNo, CRect realr,int ESearchDir,int ESearchType,_FPOINT* fcp,double* Radius)
{
	//m_eGaugeType= INS_LINE_GAUGE;
    int cx,cy,w,h;
    cx=realr.left+(realr.right-realr.left)/2;
	cy=realr.top+(realr.bottom-realr.top)/2;
    w =realr.right-realr.left;
	h =realr.bottom-realr.top;
	
	//if(ESearchDir==0) m_LineGauge.SetBaseAngle(0);
	//if(ESearchDir==1) m_LineGauge.SetBaseAngle(90);
	//if(ESearchDir==2) m_LineGauge.SetBaseAngle(180);
	//if(ESearchDir==3) m_LineGauge.SetBaseAngle(270);
	//if(ESearchDir==4) m_LineGauge.SetBaseAngle(270);
	ESetTraceMode(E_TRACE_SILENT);
	m_CircleGauge.SetTransitionChoice(GGE_LARGEST_AMPLITUDE);
	m_CircleGauge.SetType(MEASURE_CIRCLE);
	m_CircleGauge.SetNominalX((FLOAT32)cx);//, cy);
	m_CircleGauge.SetNominalX((FLOAT32)cy);
    m_CircleGauge.SetBaseSize((FLOAT32)w);
	m_CircleGauge.SetSectorAxe(180);
	m_CircleGauge.SetSectorExcursion(360);
	m_CircleGauge.SetOutlineTolerance((FLOAT32)(w/2));
	//m_LineGauge.SetPointToleranceVertically(MEASURE_HORIZONTAL);
	//m_LineGauge.SetTransitionChoice(MEASURE_FROM_BEGIN);
	
	switch(ESearchType)
	{
       case 0:
        m_CircleGauge.SetTransitionType(MEASURE_WB);
	   break;

	   case 1:
	    m_CircleGauge.SetTransitionType(MEASURE_BW);
	   break;

	   case 2:
	   break;
	}
	
	
	//m_CircleGauge.SetNominalSlope(0.00);
	m_CircleGauge.SetSamplingStep(3);
	m_CircleGauge.SetTransitionMinGrayStep(20);
	m_CircleGauge.SetProjectionThickness(3);
	
	m_CircleGauge.SetPixelDimensions(1,1);
    m_CircleGauge.SetFilteringThreshold(2);
	m_CircleGauge.SetFilteringCount(2);
	m_CircleGauge.SetDerivativeThreshold(30);

    
	

	int sx =realr.left;
	int sy =realr.top;
	int ddx =realr.Width();
	int ddy =realr.Height();
	EImageBW8& Src =m_Image[CamNo];   
	EROIBW8 ROI(&Src, sx, sy, ddx, ddy);
	MsrFitCircle(&ROI, &m_CircleGauge);

	ESetAngleUnit(E_ANGLE_UNIT_DEGREES);
   fcp->x= m_CircleGauge.GetMeasuredX()+sx;
   fcp->y= m_CircleGauge.GetMeasuredY()+sy;
   *Radius=m_CircleGauge.GetMeasuredRadius();

   ESetAngleUnit(E_ANGLE_UNIT_DEGREES);
   return true;
}



void CEasyGauge::ImageTransfer(int CamNo, int ImgSizeX,int ImgSizeY, BYTE *Img)
{
	m_Image[CamNo].SetImagePtr(ImgSizeX, ImgSizeY, Img, 0);

}

_FPOINT CEasyGauge::LidCornerLineGaugeMeasure(int CamNo, CRect realr,int ESearchDir,int ESearchType,double* slope,BYTE Thres)
{

    FPOINT fp;
    int cx, cy, w, h;
    cx =realr.left +realr.Width()/2;
	cy =realr.top  +realr.Height()/2;
    w =realr.Width();
	h =realr.Height();

	m_LineGauge.SetType(MEASURE_LINE);
	m_LineGauge.SetNominalX((FLOAT32)cx);
	m_LineGauge.SetNominalY((FLOAT32)cy);
	ESetTraceMode(E_TRACE_SILENT);
	ESetAngleUnit(E_ANGLE_UNIT_DEGREES);
    //m_LineGauge.SetInverseTransition(MEASURE_TOP_BOTTOM_LEFT_RIGHT);

	m_LineGauge.SetPixelDimensions(1.000000f, 1.000000f, &EUnitNone);
	m_LineGauge.SetOutlineTolerance((FLOAT32)(w/2));
    m_LineGauge.SetBaseSize((FLOAT32)h);
	m_LineGauge.SetBaseAngle(125);
	m_LineGauge.SetBaseVertically(MEASURE_VERTICAL);
	m_LineGauge.SetTransitionChoice(MEASURE_BEST_SHARPNESS);
    m_LineGauge.SetTransitionType(MEASURE_WB);      
	
	m_LineGauge.SetNominalSlope(-0.54f);
	m_LineGauge.SetSamplingStep(3);
	m_LineGauge.SetTransitionMinGrayStep(5);
	m_LineGauge.SetProjectionThickness(2);
	m_LineGauge.SetDerivativeThreshold(10);
	m_LineGauge.SetPointHVTolerance(10);
	
	
	//m_LineGauge.SetPixelDimensions(1,1);
    m_LineGauge.SetFilteringThreshold(2);
	m_LineGauge.SetFilteringCount(2);
    //m_LineGauge.SetTransitionNumber(TrasnsitIndex);
	m_LineGauge.SetTransitionSmoothing(None);
 

	int sx =realr.left;
	int sy =realr.top;
	int ddx =realr.Width();
	int ddy =realr.Height();
	EImageBW8& Src =m_Image[1];
	EROIBW8 ROI(&Src, sx, sy, ddx, ddy);
	MsrFitLine(&m_Image[1], &m_LineGauge);

   
   //m_LineGauge.GetPointValidCount();
   fp.x= m_LineGauge.GetMeasuredX();//+sx;
   fp.y= m_LineGauge.GetMeasuredY();//+sy;
   
   *slope= m_LineGauge.GetMeasuredAngle();
   
	return fp;

}



_FPOINT CEasyGauge::LidInLineGaugeMeasure(int CamNo, CRect realr,int ESearchDir,int ESearchType,double* slope,BYTE Thres)
{

    FPOINT fp;
    int cx, cy, w, h;
    cx =realr.left +realr.Width()/2;
	cy =realr.top  +realr.Height()/2;
    w =realr.Width();
	h =realr.Height();
	ESetTraceMode(E_TRACE_SILENT);
	m_LineGauge.SetType(MEASURE_LINE);
	m_LineGauge.SetNominalX((FLOAT32)cx);
	m_LineGauge.SetNominalY((FLOAT32)cy);

	ESetAngleUnit(E_ANGLE_UNIT_DEGREES);
    //m_LineGauge.SetInverseTransition(MEASURE_TOP_BOTTOM_LEFT_RIGHT);

	m_LineGauge.SetPixelDimensions(1.000000f, 1.000000f, &EUnitNone);
	m_LineGauge.SetNominalSlope(0.0f);

	//TOP 방향 
	 if(ESearchDir == 0)
	 {
		m_LineGauge.SetOutlineTolerance((FLOAT32)(h/2));
	    m_LineGauge.SetBaseSize((FLOAT32)w);
		m_LineGauge.SetBaseAngle(0);
		m_LineGauge.SetBaseVertically(MEASURE_HORIZONTAL);
		//m_LineGauge.SetPointToleranceVertically(MEASURE_HORIZONTAL);
		//m_LineGauge.SetTransitionChoice(MEASURE_FROM_BEGIN);
		m_LineGauge.SetTransitionChoice(MEASURE_FROM_BEGIN);
		//m_LineGauge.SetTransitionType(MEASURE_WB);
	 }

	 //RIGHT 방향 
	 else if(ESearchDir == 1)
	 {
		m_LineGauge.SetOutlineTolerance((FLOAT32)(w/2));
	    m_LineGauge.SetBaseSize((FLOAT32)h);
		m_LineGauge.SetBaseAngle(90);
		m_LineGauge.SetBaseVertically(MEASURE_VERTICAL);
		//m_LineGauge.SetPointToleranceVertically(MEASURE_VERTICAL);
		m_LineGauge.SetTransitionChoice(MEASURE_FROM_BEGIN);
		//m_LineGauge.SetTransitionType(MEASURE_BW);
	 }
	
	 //BOTTOM 방향 
	 else if(ESearchDir==2)
	 {
		m_LineGauge.SetOutlineTolerance((FLOAT32)(h/2));
	    m_LineGauge.SetBaseSize((FLOAT32)w);
		m_LineGauge.SetBaseAngle(0);
		m_LineGauge.SetBaseVertically(MEASURE_HORIZONTAL);
		//m_LineGauge.SetPointToleranceVertically(MEASURE_HORIZONTAL);
		m_LineGauge.SetTransitionChoice(MEASURE_FROM_BEGIN);
		//m_LineGauge.SetTransitionType(MEASURE_BW);
	 }
	
	else if(ESearchDir == 3) 
	{
		m_LineGauge.SetOutlineTolerance((FLOAT32)(w/2));
	    m_LineGauge.SetBaseSize((FLOAT32)h);
		m_LineGauge.SetBaseAngle(135.0);
		m_LineGauge.SetBaseVertically(MEASURE_VERTICAL);
		//m_LineGauge.SetPointToleranceVertically(MEASURE_VERTICAL);
		m_LineGauge.SetTransitionChoice(MEASURE_FROM_END);
		//m_LineGauge.SetTransitionType(MEASURE_WB);
	}
	
	switch(ESearchType)
	{
       case 0:
		   m_LineGauge.SetTransitionType(MEASURE_BW);      
	   break;

	   case 1:
		   m_LineGauge.SetTransitionType(MEASURE_WB);
	   break;

	   case 2:
	   break;

	   default:
		break;
	}
	
	
	m_LineGauge.SetNominalSlope(0.0);
	m_LineGauge.SetSamplingStep(2);
	m_LineGauge.SetTransitionMinGrayStep(20);
	m_LineGauge.SetProjectionThickness(2);
	m_LineGauge.SetDerivativeThreshold(5);
	m_LineGauge.SetPointHVTolerance(5);
	
	
	//m_LineGauge.SetPixelDimensions(1,1);
    m_LineGauge.SetFilteringThreshold(2);
	m_LineGauge.SetFilteringCount(8);
    //m_LineGauge.SetTransitionNumber(TrasnsitIndex);
	m_LineGauge.SetTransitionSmoothing(MEASURE_INTEGRATION_ACROSS_5_PIXELS);
 

	int sx =realr.left;
	int sy =realr.top;
	int ddx =realr.Width();
	int ddy =realr.Height();
	EImageBW8& Src =m_Image[1];
	EROIBW8 ROI(&Src, sx, sy, ddx, ddy);
	MsrFitLine(&m_Image[1], &m_LineGauge);

   
   fp.x= m_LineGauge.GetMeasuredX();//+sx;
   fp.y= m_LineGauge.GetMeasuredY();//+sy;
   
   *slope= m_LineGauge.GetMeasuredAngle();
   
	return fp;

}


