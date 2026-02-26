// EasyObject.cpp : implementation file
//

#include "stdafx.h"
#include "HITS.h"
#include "EasyObject.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEasyObject

CEasyObject::CEasyObject()
{
}

CEasyObject::~CEasyObject()
{
//	AfxMessageBox("CEasyGauge");
}

BEGIN_MESSAGE_MAP(CEasyObject, CWnd)
	//{{AFX_MSG_MAP(CEasyObject)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CEasyObject message handlers
void CEasyObject::ImageTransfer(int camno, int ImgSizeX,int ImgSizeY, BYTE *Img)
{
//     m_Image[camno].SetSize(ImgSizeX,ImgSizeY);
	 m_Image[camno].SetImagePtr(ImgSizeX,ImgSizeY,Img,0);
}





void CEasyObject::FindObject(int camno, int sx, int sy, int width, int height,int ImgSizeX,int ImgSizeY,BYTE thresh,OBJINFO* objinfo)
{

    EImageBW8& Src = m_Image[camno];
	int Orgx,Orgy;

	CRect rcDontCare(0,0,100,100);
    
//	if(sx-5<=0) sx=5; if(sy-5<=0) sy=5;
//	if(width+5>=ImgSizeX) width=ImgSizeX-10;
//	if(height+5>=ImgSizeY) height=ImgSizeY-10;
	if(sx<=1) sx=1; if(sy<=1) sy=1;
	if(sx+width >=ImgSizeX) width=ImgSizeX-sx-1;
	if(sy+height >=ImgSizeY) height=ImgSizeY-sx-1;
	
	//if(width+5) 
    EROIBW8 ROI(&Src, sx, sy, width, height);
	//pImgScrnView1->BorderRect(sx-5,sy-5,sx+width+5,sy+height+5,F_LIGHTGREEN);
	m_CodedImage.SetConnexity(OBJ_CONNEXITY_4);
	m_CodedImage.SetThreshold(thresh);		//dihans_140605 , add + 20
    m_CodedImage.BuildObjects(&ROI);

	Orgx = sx; Orgy=sy;
	//m_CodedImage.SelectObjectsUsingPosition(&ROI, OBJ_INSERT_IN);
	
	m_CodedImage.AnalyseObjects( OBJ_AREA, OBJ_LIMIT_CENTER_X,OBJ_LIMIT_CENTER_Y, 
		OBJ_LIMIT_WIDTH, OBJ_LIMIT_HEIGHT, OBJ_ELLIPSE_ANGLE);

 	m_CodedImage.SelectObjectsUsingFeature(OBJ_AREA, (INT32)1, (INT32)100000, OBJ_REMOVE_OUT_OF_RANGE);
	
	EListItem* pObject;
    FLOAT32 cx,cy; FLOAT32 objWidth,objHeight;
	pObject= m_CodedImage.GetFirstObjPtr();
	int  a = m_CodedImage.GetNumSelectedObjects();
	int nObjNum = m_CodedImage.GetNumObjects();

	BOOL bSelected = FALSE;
	int nInc = 0;
	//for (INT32 n32Count= 0; n32Count < m_CodedImage.GetNumSelectedObjects(); n32Count++)
	for (INT32 n32Count= 0; n32Count <nObjNum; n32Count++)
	{ 
		if(n32Count>999) 
			return;

		//m_CodedImage.IsObjectSelected(n32Count,bSelected);
		//if( !bSelected )
		//{
		//	pObject= m_CodedImage.GetNextObjPtr(pObject);
		//	continue;
		//}

		m_CodedImage.GetObjectFeature(OBJ_LIMIT_CENTER_X,n32Count,cx);
		m_CodedImage.GetObjectFeature(OBJ_LIMIT_CENTER_Y,n32Count,cy);
		m_CodedImage.GetObjectFeature(OBJ_LIMIT_WIDTH,  n32Count,objWidth);
		m_CodedImage.GetObjectFeature(OBJ_LIMIT_HEIGHT,  n32Count,objHeight);

		objinfo->cx[nInc] =Orgx+cx;
		objinfo->cy[nInc] =Orgy+cy;
		objinfo->width[nInc] =(int)objWidth;
		objinfo->height[nInc] =(int)objHeight;
		nInc++;
		pObject= m_CodedImage.GetNextObjPtr(pObject);
/* 
		x1 =objinfo->cx[n32Count]-objinfo->width[n32Count]/2.0;
		y1 =objinfo->cy[n32Count]-objinfo->height[n32Count]/2.0;
		x2 =x1 +objinfo->width[n32Count];
		y2 =y1 +objinfo->height[n32Count];

		pCam0dlg.BorderRect(x1,y1,x2,y2,F_LIGHTBLUE);
*/		
	}
    objinfo->Cnt = nInc;
}
int CEasyObject::RegionChain(BYTE *Img, BYTE *TempImg,int x, int y, int dx, int dy, int nImgSizeX, int nImgSizeY, int thresh, OBJINFO *bdy)
{
	ImageTransfer(0,nImgSizeX,nImgSizeY,Img);
	FindObject(0,x,y,dx,dy,nImgSizeX,nImgSizeY,thresh, bdy);
	
    return bdy->Cnt;
}

int CEasyObject::OCRRegionChain(BYTE *Img, BYTE *TempImg,int x, int y, int dx, int dy, int nImgSizeX, int nImgSizeY, int thresh, OBJINFO *bdy, BOOL Reinsp)
{
	ImageTransfer(0,nImgSizeX,nImgSizeY,Img);
	FindOCRObject(0,x,y,dx,dy,nImgSizeX,nImgSizeY,thresh, bdy);

	return bdy->Cnt;
}

int CEasyObject::EmpRegionChain(BYTE *Img, BYTE *TempImg,int x, int y, int dx, int dy, int nImgSizeX, int nImgSizeY, int thresh, OBJINFO *bdy)
{
	bdy->Cnt = 0;
	ImageTransfer(1,nImgSizeX,nImgSizeY,Img);
	FindEmpObject(1,x,y,dx,dy,nImgSizeX,nImgSizeY,thresh, bdy);

	return bdy->Cnt;
}

int CEasyObject::FinEmpRegionChain(BYTE *Img, BYTE *TempImg,int x, int y, int dx, int dy, int nImgSizeX, int nImgSizeY, int thresh, OBJINFO *bdy)
{
	bdy->Cnt = 0;
	ImageTransfer(0,nImgSizeX,nImgSizeY,Img);
	FindFinEmpObject(0,x,y,dx,dy,nImgSizeX,nImgSizeY,thresh, bdy);

	return bdy->Cnt;
}


void CEasyObject::FindObjectArea(int camno, int sx, int sy, int width, int height,int ImgSizeX,int ImgSizeY,BYTE thresh,int nMinWidth,int nMinHeight ,OBJINFO* objinfo)
{

    EImageBW8& Src = m_Image[camno];
	int Orgx,Orgy;

	CRect rcDontCare(0,0,100,100);
    
	if(sx<=1) sx=1; if(sy<=1) sy=1;
	if(sx+width >=ImgSizeX) width=ImgSizeX-sx-1;
	if(sy+height >=ImgSizeY) height=ImgSizeY-sx-1;
	
    EROIBW8 ROI(&Src, sx, sy, width, height);
	m_CodedImage.SetConnexity(OBJ_CONNEXITY_4);
	m_CodedImage.SetThreshold(thresh);
    m_CodedImage.BuildObjects(&ROI);

	Orgx = sx; Orgy=sy;
	
	m_CodedImage.AnalyseObjects( OBJ_AREA, OBJ_LIMIT_CENTER_X,OBJ_LIMIT_CENTER_Y, 
		OBJ_LIMIT_WIDTH, OBJ_LIMIT_HEIGHT, OBJ_ELLIPSE_ANGLE);

	m_CodedImage.SelectObjectsUsingFeature(OBJ_AREA, (INT32)20, (INT32)100000, OBJ_REMOVE_OUT_OF_RANGE);
	
	EListItem* pObject;
    FLOAT32 cx,cy; FLOAT32 objWidth,objHeight;
	pObject= m_CodedImage.GetFirstObjPtr();
	int  a = m_CodedImage.GetNumSelectedObjects();
	int nObjNum = m_CodedImage.GetNumObjects();

	BOOL bSelected = FALSE;
	int nInc = 0;
	for (INT32 n32Count= 0; n32Count <nObjNum; n32Count++)
	{ 
		if(n32Count>999) 
			return;

		m_CodedImage.IsObjectSelected(n32Count,bSelected);
		if( !bSelected )
		{
			pObject= m_CodedImage.GetNextObjPtr(pObject);
			continue;
		}

		m_CodedImage.GetObjectFeature(OBJ_LIMIT_CENTER_X,n32Count,cx);
		m_CodedImage.GetObjectFeature(OBJ_LIMIT_CENTER_Y,n32Count,cy);
		m_CodedImage.GetObjectFeature(OBJ_LIMIT_WIDTH,  n32Count,objWidth);
		m_CodedImage.GetObjectFeature(OBJ_LIMIT_HEIGHT,  n32Count,objHeight);

		if( objWidth < nMinWidth || objHeight < nMinHeight )
			continue;

		objinfo->cx[nInc] =Orgx+cx;
		objinfo->cy[nInc] =Orgy+cy;
		objinfo->width[nInc] =(int)objWidth;
		objinfo->height[nInc] =(int)objHeight;
		nInc++;
		pObject= m_CodedImage.GetNextObjPtr(pObject);
/* 
		x1 =objinfo->cx[n32Count]-objinfo->width[n32Count]/2.0;
		y1 =objinfo->cy[n32Count]-objinfo->height[n32Count]/2.0;
		x2 =x1 +objinfo->width[n32Count];
		y2 =y1 +objinfo->height[n32Count];

		pCam0dlg.BorderRect(x1,y1,x2,y2,F_LIGHTBLUE);
*/		
	}
    objinfo->Cnt = nInc;
}

int CEasyObject::RegionChainArea(BYTE *Img, BYTE *TempImg,int x, int y, int dx, int dy, int nImgSizeX, int nImgSizeY, int thresh,int nMinWidth,int nMinHeight, OBJINFO *bdy)
{
	ImageTransfer(0,nImgSizeX,nImgSizeY,Img);
	FindObjectArea(0,x,y,dx,dy,nImgSizeX,nImgSizeY,thresh,nMinWidth,nMinHeight,bdy);
	
    return bdy->Cnt;
}
void CEasyObject::FindCrackObject(int camno, int sx, int sy, int width, int height,int ImgSizeX,int ImgSizeY,BYTE thresh,OBJINFO* objinfo)
{
	objinfo->Cnt = 0;
    EImageBW8& Src = m_Image[camno];
	int Orgx,Orgy;

	if(sx<=1) sx=1; if(sy<=1) sy=1;
	if(sx+width >=ImgSizeX) width=ImgSizeX-sx-1;
	if(sy+height >=ImgSizeY) height=ImgSizeY-sx-1;
	

    EROIBW8 ROI(&Src, sx, sy, width, height);
	m_CodedImage_Crack.SetConnexity(OBJ_CONNEXITY_4);
	m_CodedImage_Crack.SetWhiteClass(0);
	m_CodedImage_Crack.SetBlackClass(1);
	m_CodedImage_Crack.SetThreshold(thresh);
    m_CodedImage_Crack.BuildObjects(&ROI);

	int c = m_CodedImage_Crack.GetNumObjects();

	if( (c <= 0) || (c >= 500) )
		return;

	Orgx = sx; Orgy=sy;

	if( m_CodedImage_Crack.GetNumObjects() == 0 )
	{
		objinfo->Cnt = 0;
		return;
	}
	
	m_CodedImage_Crack.AnalyseObjects( OBJ_AREA, OBJ_LIMIT_CENTER_X,OBJ_LIMIT_CENTER_Y, 
		OBJ_LIMIT_WIDTH, OBJ_LIMIT_HEIGHT, OBJ_ELLIPSE_ANGLE);

	EListItem* pObject;
    FLOAT32 cx,cy; FLOAT32 objWidth,objHeight;
	pObject= m_CodedImage_Crack.GetFirstObjPtr();
	int  a = m_CodedImage_Crack.GetNumSelectedObjects();
	INT32 n32Count = 0;
	for (n32Count= 0; n32Count < m_CodedImage_Crack.GetNumSelectedObjects(); n32Count++)
	{ 
		if(n32Count>999) return;
		
		m_CodedImage_Crack.GetObjectFeature(OBJ_LIMIT_CENTER_X,n32Count,cx);
		m_CodedImage_Crack.GetObjectFeature(OBJ_LIMIT_CENTER_Y,n32Count,cy);
		m_CodedImage_Crack.GetObjectFeature(OBJ_LIMIT_WIDTH,  n32Count,objWidth);
		m_CodedImage_Crack.GetObjectFeature(OBJ_LIMIT_HEIGHT,  n32Count,objHeight);

		objinfo->cx[n32Count] =Orgx+cx;
		objinfo->cy[n32Count] =Orgy+cy;
		objinfo->width[n32Count] =(int)objWidth;
		objinfo->height[n32Count] =(int)objHeight;
		pObject= m_CodedImage_Crack.GetNextObjPtr(pObject);
		
	}
    objinfo->Cnt = n32Count;
}

void CEasyObject::FindChipOutObject(int camno, int sx, int sy, int width, int height,int ImgSizeX,int ImgSizeY,BYTE thresh,OBJINFO* objinfo, CRect ThresArea)
{
	
    EImageBW8& Src = m_Image[camno];
	int Orgx,Orgy;
	
	if(sx<=1) sx=1; if(sy<=1) sy=1;
	if(sx+width >=ImgSizeX) width=ImgSizeX-sx-1;
	if(sy+height >=ImgSizeY) height=ImgSizeY-sx-1;

    EROIBW8 ROI(&Src, sx, sy, width, height);

	CRect ThresRect;
	ThresRect = ThresArea;

	EROIBW8 ThresROI(&Src, ThresRect.left, ThresRect.top, ThresRect.Width(), ThresRect.Height());

	m_CodedImage_ChipOut.SetConnexity(OBJ_CONNEXITY_4);
	m_CodedImage_ChipOut.SetWhiteClass(0);
	m_CodedImage_ChipOut.SetBlackClass(1);
	UINT32 un32Threshold;
	un32Threshold =ImgAutoThreshold(&ThresROI, IMG_MIN_RESIDUE_THRESHOLD);
	un32Threshold += 30;
	if(un32Threshold > 255)
		un32Threshold = 255;
	//un32Threshold =ImgAutoThreshold(&ROI, IMG_MAX_ENTROPY_THRESHOLD);
	//un32Threshold = thresh;
	m_CodedImage_ChipOut.SetThreshold(un32Threshold);
    m_CodedImage_ChipOut.BuildObjects(&ROI);
	
	Orgx = sx; Orgy=sy;
	

	if( m_CodedImage_ChipOut.GetNumObjects() == 0 )
	{
		objinfo->Cnt = 0;
		return;
	}

	m_CodedImage_ChipOut.AnalyseObjects( OBJ_AREA, OBJ_LIMIT_CENTER_X,OBJ_LIMIT_CENTER_Y, 
		OBJ_LIMIT_WIDTH, OBJ_LIMIT_HEIGHT, OBJ_ELLIPSE_ANGLE);
	
	EListItem* pObject;
    FLOAT32 cx,cy; FLOAT32 objWidth,objHeight;
	pObject= m_CodedImage_ChipOut.GetFirstObjPtr();
	int  a = m_CodedImage_ChipOut.GetNumSelectedObjects();
	INT32 n32Count= 0;
	for (n32Count= 0; n32Count < m_CodedImage_ChipOut.GetNumSelectedObjects(); n32Count++)
	{ 
		if(n32Count>999) return;
		
		m_CodedImage_ChipOut.GetObjectFeature(OBJ_LIMIT_CENTER_X,n32Count,cx);
		m_CodedImage_ChipOut.GetObjectFeature(OBJ_LIMIT_CENTER_Y,n32Count,cy);
		m_CodedImage_ChipOut.GetObjectFeature(OBJ_LIMIT_WIDTH,  n32Count,objWidth);
		m_CodedImage_ChipOut.GetObjectFeature(OBJ_LIMIT_HEIGHT,  n32Count,objHeight);

		
		
		objinfo->cx[n32Count] =Orgx+cx;
		objinfo->cy[n32Count] =Orgy+cy;
		objinfo->width[n32Count] =(int)objWidth;
		objinfo->height[n32Count] =(int)objHeight;
		pObject= m_CodedImage_ChipOut.GetNextObjPtr(pObject);

		//pImgScrnView1->BorderRect(Orgx+cx-objWidth/2, Orgy+cy-objHeight/2, Orgx+cx+objWidth/2, Orgy+cy+objHeight/2, F_LIGHTGREEN);
		
	}
    objinfo->Cnt =n32Count;
}

#include "Algorithm.h"
void CEasyObject::FindOCRObject(int camno, int sx, int sy, int width, int height,int ImgSizeX,int ImgSizeY,BYTE thresh,OBJINFO* objinfo)
{

    EImageBW8& Src = m_Image[camno];
	int Orgx,Orgy;

	CRect rcDontCare(0,0,100,100);
    
//	if(sx-5<=0) sx=5; if(sy-5<=0) sy=5;
//	if(width+5>=ImgSizeX) width=ImgSizeX-10;
//	if(height+5>=ImgSizeY) height=ImgSizeY-10;
	if(sx<=1) sx=1; if(sy<=1) sy=1;
	if(sx+width >=ImgSizeX) width=ImgSizeX-sx-1;
	if(sy+height >=ImgSizeY) height=ImgSizeY-sx-1;
	

	EImageBW8 ERotateImg;
	if( theApp.MarkPkg.nMarkRotate == 90 )
	{
		// Swap (UmEung)
		int nTemp = sx;
		sx = sy;
		sy = IMAGE_X_SIZE1-nTemp-width;

		nTemp = width;
		width = height;
		height = nTemp;

		// Rotate
		ERotateImg.SetSize(IMAGE_Y_SIZE1, IMAGE_X_SIZE1);
		ImgScaleRotate(&Src, IMAGE_X_SIZE1/2.f, IMAGE_X_SIZE1/2.f, IMAGE_X_SIZE1/2.f, IMAGE_X_SIZE1/2.f, 1.000f, 1.000f, 90.000f, &ERotateImg, 0);
//		ERotateImg.Save( _T("D:\\1.bmp" ) );
	}
	else if( theApp.MarkPkg.nMarkRotate == 180)
	{
		//// bVerticalMark -> nMarkRotate(0,90,180,270) :: 251027 kms
		// Swap
		sx = IMAGE_X_SIZE1 - sx - width; 
		sy = IMAGE_Y_SIZE1 - sy - height;

		// Rotate
		ERotateImg.SetSize(IMAGE_X_SIZE1, IMAGE_Y_SIZE1);
		ImgScaleRotate(&Src, IMAGE_X_SIZE1/2.f, IMAGE_Y_SIZE1/2.f, IMAGE_X_SIZE1/2.f, IMAGE_Y_SIZE1/2.f, 1.000f, 1.000f, 180.000f, &ERotateImg, 0);
//		ERotateImg.Save( _T("D:\\1.bmp" ) );
	}
	else if( theApp.MarkPkg.nMarkRotate == 270 )
	{
		//// bVerticalMark -> nMarkRotate(0,90,180,270) :: 251027 kms
		// Swap
		int nTemp = sx;
		sx = IMAGE_Y_SIZE1 - sy - height; 
		sy = nTemp; 

		nTemp = width;
		width = height; 
		height = nTemp; 
		
		// Rotate
		ERotateImg.SetSize(IMAGE_Y_SIZE1, IMAGE_X_SIZE1);
		ImgScaleRotate(&Src, IMAGE_X_SIZE1/2.f, IMAGE_X_SIZE1/2.f, IMAGE_X_SIZE1/2.f, IMAGE_X_SIZE1/2.f, 1.000f, 1.000f, 270.000f, &ERotateImg, 0);
//		ERotateImg.Save( _T("D:\\1.bmp" ) );
	}


	//if(width+5) 
	//    EROIBW8 ROI(&Src, sx, sy, width, height);
	EROIBW8 ROI;
	if( theApp.MarkPkg.nMarkRotate != 0 )
		ROI.Attach(&ERotateImg);
	else
		ROI.Attach(&Src);

	ROI.SetPlacement( sx, sy, width, height );

	//pImgScrnView1->BorderRect(sx-5,sy-5,sx+width+5,sy+height+5,F_LIGHTGREEN);
	m_CodedImage_OCR.SetConnexity(OBJ_CONNEXITY_4);

	UINT32 un32Threshold;
	
	un32Threshold =ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD);
	
// 	if(Reinsp == TRUE)
// 		un32Threshold -=5;

	m_CodedImage_OCR.SetThreshold(un32Threshold);
    m_CodedImage_OCR.BuildObjects(&ROI);

	

	Orgx = sx; Orgy=sy;
	//m_CodedImage.SelectObjectsUsingPosition(&ROI, OBJ_INSERT_IN);
	
	m_CodedImage_OCR.AnalyseObjects( OBJ_AREA, OBJ_LIMIT_CENTER_X,OBJ_LIMIT_CENTER_Y, 
		OBJ_LIMIT_WIDTH, OBJ_LIMIT_HEIGHT, OBJ_ELLIPSE_ANGLE);
// 	m_CodedImage.AnalyseObjects(OBJ_AREA, OBJ_GRAVITY_CENTER_X,OBJ_GRAVITY_CENTER_Y, 
// 		OBJ_LIMIT_WIDTH, OBJ_LIMIT_HEIGHT, OBJ_ELLIPSE_ANGLE);
    m_CodedImage_OCR.SelectObjectsUsingFeature(OBJ_AREA, (INT32)1, (INT32)100000, OBJ_REMOVE_OUT_OF_RANGE);
	
	EListItem* pObject;
    FLOAT32 cx,cy; FLOAT32 objWidth,objHeight;
	pObject= m_CodedImage_OCR.GetFirstObjPtr();
	int  a = m_CodedImage_OCR.GetNumSelectedObjects();


	
//	int x1=0;
//	int y1=0;
//	int x2=0;
//	int y2=0;
	INT32 n32Count= 0;
	for (n32Count= 0; n32Count < m_CodedImage_OCR.GetNumSelectedObjects(); n32Count++)
	{ 
		if(n32Count>999) return;
		
// 		m_CodedImage.GetObjectFeature(OBJ_GRAVITY_CENTER_X,n32Count,cx);
// 		m_CodedImage.GetObjectFeature(OBJ_GRAVITY_CENTER_Y,n32Count,cy);
// 		m_CodedImage.GetObjectFeature(OBJ_LIMIT_WIDTH,  n32Count,objWidth);
// 		m_CodedImage.GetObjectFeature(OBJ_LIMIT_HEIGHT,  n32Count,objHeight);
		m_CodedImage_OCR.GetObjectFeature(OBJ_LIMIT_CENTER_X,n32Count,cx);
		m_CodedImage_OCR.GetObjectFeature(OBJ_LIMIT_CENTER_Y,n32Count,cy);
		m_CodedImage_OCR.GetObjectFeature(OBJ_LIMIT_WIDTH,  n32Count,objWidth);
		m_CodedImage_OCR.GetObjectFeature(OBJ_LIMIT_HEIGHT,  n32Count,objHeight);

		objinfo->cx[n32Count] =Orgx+cx;
		objinfo->cy[n32Count] =Orgy+cy;
		objinfo->width[n32Count] =(int)objWidth;
		objinfo->height[n32Count] =(int)objHeight;
		pObject= m_CodedImage_OCR.GetNextObjPtr(pObject);
/* 
		x1 =objinfo->cx[n32Count]-objinfo->width[n32Count]/2.0;
		y1 =objinfo->cy[n32Count]-objinfo->height[n32Count]/2.0;
		x2 =x1 +objinfo->width[n32Count];
		y2 =y1 +objinfo->height[n32Count];

		pCam0dlg.BorderRect(x1,y1,x2,y2,F_LIGHTBLUE);
*/		
	}
    objinfo->Cnt =n32Count;
}

void CEasyObject::FindEmpObject(int camno, int sx, int sy, int width, int height,int ImgSizeX,int ImgSizeY,BYTE thresh,OBJINFO* objinfo)
{

    EImageBW8& Src = m_Image[camno];
	int Orgx,Orgy;

//	CRect rcDontCare(0,0,100,100);
    
//	if(sx-5<=0) sx=5; if(sy-5<=0) sy=5;
//	if(width+5>=ImgSizeX) width=ImgSizeX-10;
//	if(height+5>=ImgSizeY) height=ImgSizeY-10;
	if(sx<=1) sx=1; if(sy<=1) sy=1;
	if(sx+width >=ImgSizeX) width=ImgSizeX-sx-1;
	if(sy+height >=ImgSizeY) height=ImgSizeY-sx-1;
	
	//if(width+5) 
    EROIBW8 ROI(&Src, sx, sy, width, height);
	//pImgScrnView1->BorderRect(sx-5,sy-5,sx+width+5,sy+height+5,F_LIGHTGREEN);
	m_CodedImage_Emp.SetConnexity(OBJ_CONNEXITY_4);

	UINT32 un32Threshold;//, un32Threshold2, un32Threshold3;
	
//	un32Threshold =ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD);
	
//	un32Threshold = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD); 
//	un32Threshold2 = ImgAutoThreshold(&ROI, IMG_MAX_ENTROPY_THRESHOLD); 
//	un32Threshold3 = ImgAutoThreshold(&ROI, IMG_ISODATA_THRESHOLD); 

//	CString StrLog;
//	StrLog.Format("un32Threshold = %d, un32Threshold2 = %d, un32Threshold3 = %d", un32Threshold, un32Threshold2, un32Threshold3);
//	pFrame1->WriteLog(StrLog);
	

//	if(un32Threshold < un32Threshold2)
//	{
//		if( (un32Threshold +50) > un32Threshold2 )
//			un32Threshold = un32Threshold2 +5;
//	}
//	else if(un32Threshold <= 10)
//		un32Threshold += 5;

	un32Threshold = thresh;

	m_CodedImage_Emp.SetThreshold(un32Threshold);
    m_CodedImage_Emp.BuildObjects(&ROI);

	int b = m_CodedImage_Emp.GetNumObjects();

	if( (b <= 0) || (b >= 500) )
		return;

	

	Orgx = sx; Orgy=sy;
	//m_CodedImage.SelectObjectsUsingPosition(&ROI, OBJ_INSERT_IN);
	
	m_CodedImage_Emp.AnalyseObjects( OBJ_AREA, OBJ_LIMIT_CENTER_X,OBJ_LIMIT_CENTER_Y, 
		OBJ_LIMIT_WIDTH, OBJ_LIMIT_HEIGHT, OBJ_ELLIPSE_ANGLE );
// 	m_CodedImage.AnalyseObjects(OBJ_AREA, OBJ_GRAVITY_CENTER_X,OBJ_GRAVITY_CENTER_Y, 
// 		OBJ_LIMIT_WIDTH, OBJ_LIMIT_HEIGHT, OBJ_ELLIPSE_ANGLE);
    m_CodedImage_Emp.SelectObjectsUsingFeature(OBJ_AREA, (INT32)10, (INT32)10000, OBJ_REMOVE_OUT_OF_RANGE);
	
	EListItem* pObject;
    FLOAT32 cx,cy; FLOAT32 objWidth,objHeight;
	pObject= m_CodedImage_Emp.GetFirstObjPtr();
	m_CodedImage_Emp.SelectObject(pObject);
	int  a = m_CodedImage_Emp.GetNumSelectedObjects();

	if( a<=0)
		return;
	
//	int x1=0;
//	int y1=0;
//	int x2=0;
//	int y2=0;
	INT32 n32Count= 0;
	for (n32Count= 0; n32Count < m_CodedImage_Emp.GetNumSelectedObjects(); n32Count++)
	{ 
		if(n32Count>999) return;
		
// 		m_CodedImage.GetObjectFeature(OBJ_GRAVITY_CENTER_X,n32Count,cx);
// 		m_CodedImage.GetObjectFeature(OBJ_GRAVITY_CENTER_Y,n32Count,cy);
// 		m_CodedImage.GetObjectFeature(OBJ_LIMIT_WIDTH,  n32Count,objWidth);
// 		m_CodedImage.GetObjectFeature(OBJ_LIMIT_HEIGHT,  n32Count,objHeight);
		m_CodedImage_Emp.GetObjectFeature(OBJ_LIMIT_CENTER_X,pObject,cx);
		m_CodedImage_Emp.GetObjectFeature(OBJ_LIMIT_CENTER_Y,pObject,cy);
		m_CodedImage_Emp.GetObjectFeature(OBJ_LIMIT_WIDTH,  pObject,objWidth);
		m_CodedImage_Emp.GetObjectFeature(OBJ_LIMIT_HEIGHT,  pObject,objHeight);

		objinfo->cx[n32Count] =Orgx+cx;
		objinfo->cy[n32Count] =Orgy+cy;
		objinfo->width[n32Count] =(int)objWidth;
		objinfo->height[n32Count] =(int)objHeight;	
		pObject= m_CodedImage_Emp.GetNextObjPtr(pObject);

		if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
			pImgScrnView2->BorderRect((short)(Orgx+cx-objWidth/2), (short)(Orgy+cy-objHeight/2), (short)(Orgx+cx+objWidth/2), (short)(Orgy+cy+objHeight/2),F_YELLOW);
 
//		x1 =objinfo->cx[n32Count]-objinfo->width[n32Count]/2.0;
//		y1 =objinfo->cy[n32Count]-objinfo->height[n32Count]/2.0;
//		x2 =x1 +objinfo->width[n32Count];
//		y2 =y1 +objinfo->height[n32Count];

//		pImgScrnView2->BorderRect(x1,y1,x2,y2,F_LIGHTBLUE);
		
	}
    objinfo->Cnt =n32Count;
}

void CEasyObject::FindFinEmpObject(int camno, int sx, int sy, int width, int height,int ImgSizeX,int ImgSizeY,BYTE thresh,OBJINFO* objinfo)
{

    EImageBW8& Src = m_Image[camno];
	int Orgx,Orgy;

//	CRect rcDontCare(0,0,100,100);
    
//	if(sx-5<=0) sx=5; if(sy-5<=0) sy=5;
//	if(width+5>=ImgSizeX) width=ImgSizeX-10;
//	if(height+5>=ImgSizeY) height=ImgSizeY-10;
	if(sx<=1) sx=1; if(sy<=1) sy=1;
	if(sx+width >=ImgSizeX) width=ImgSizeX-sx-1;
	if(sy+height >=ImgSizeY) height=ImgSizeY-sx-1;
	
	//if(width+5) 
    EROIBW8 ROI(&Src, sx, sy, width, height);
	//pImgScrnView1->BorderRect(sx-5,sy-5,sx+width+5,sy+height+5,F_LIGHTGREEN);
	m_CodedImage_Emp.SetConnexity(OBJ_CONNEXITY_4);

	UINT32 un32Threshold;//, un32Threshold2, un32Threshold3;

	un32Threshold = thresh;

	m_CodedImage_FinEmp.SetThreshold(un32Threshold);
    m_CodedImage_FinEmp.BuildObjects(&ROI);

	int b = m_CodedImage_FinEmp.GetNumObjects();

	if( (b <= 0) || (b >= 500) )
		return;

	

	Orgx = sx; Orgy=sy;
	//m_CodedImage.SelectObjectsUsingPosition(&ROI, OBJ_INSERT_IN);
	
	m_CodedImage_FinEmp.AnalyseObjects( OBJ_AREA, OBJ_LIMIT_CENTER_X,OBJ_LIMIT_CENTER_Y, 
		OBJ_LIMIT_WIDTH, OBJ_LIMIT_HEIGHT, OBJ_ELLIPSE_ANGLE );
// 	m_CodedImage.AnalyseObjects(OBJ_AREA, OBJ_GRAVITY_CENTER_X,OBJ_GRAVITY_CENTER_Y, 
// 		OBJ_LIMIT_WIDTH, OBJ_LIMIT_HEIGHT, OBJ_ELLIPSE_ANGLE);
    m_CodedImage_FinEmp.SelectObjectsUsingFeature(OBJ_AREA, (INT32)10, (INT32)10000, OBJ_REMOVE_OUT_OF_RANGE);
	
	EListItem* pObject;
    FLOAT32 cx,cy; FLOAT32 objWidth,objHeight;
	pObject= m_CodedImage_FinEmp.GetFirstObjPtr();
	m_CodedImage_FinEmp.SelectObject(pObject);
	int  a = m_CodedImage_FinEmp.GetNumSelectedObjects();

	if( a<=0)
		return;

	INT32 n32Count= 0;
	for (n32Count= 0; n32Count < m_CodedImage_FinEmp.GetNumSelectedObjects(); n32Count++)
	{ 
		if(n32Count>999) return;
		
// 		m_CodedImage.GetObjectFeature(OBJ_GRAVITY_CENTER_X,n32Count,cx);
// 		m_CodedImage.GetObjectFeature(OBJ_GRAVITY_CENTER_Y,n32Count,cy);
// 		m_CodedImage.GetObjectFeature(OBJ_LIMIT_WIDTH,  n32Count,objWidth);
// 		m_CodedImage.GetObjectFeature(OBJ_LIMIT_HEIGHT,  n32Count,objHeight);
		m_CodedImage_FinEmp.GetObjectFeature(OBJ_LIMIT_CENTER_X,pObject,cx);
		m_CodedImage_FinEmp.GetObjectFeature(OBJ_LIMIT_CENTER_Y,pObject,cy);
		m_CodedImage_FinEmp.GetObjectFeature(OBJ_LIMIT_WIDTH,  pObject,objWidth);
		m_CodedImage_FinEmp.GetObjectFeature(OBJ_LIMIT_HEIGHT,  pObject,objHeight);

		objinfo->cx[n32Count] =Orgx+cx;
		objinfo->cy[n32Count] =Orgy+cy;
		objinfo->width[n32Count] =(int)objWidth;
		objinfo->height[n32Count] =(int)objHeight;	
		pObject= m_CodedImage_FinEmp.GetNextObjPtr(pObject);

		if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
			pImgScrnView1->BorderRect((short)(Orgx+cx-objWidth/2), (short)(Orgy+cy-objHeight/2), (short)(Orgx+cx+objWidth/2), (short)(Orgy+cy+objHeight/2),F_YELLOW);
 
//		x1 =objinfo->cx[n32Count]-objinfo->width[n32Count]/2.0;
//		y1 =objinfo->cy[n32Count]-objinfo->height[n32Count]/2.0;
//		x2 =x1 +objinfo->width[n32Count];
//		y2 =y1 +objinfo->height[n32Count];

//		pImgScrnView2->BorderRect(x1,y1,x2,y2,F_LIGHTBLUE);
		
	}
    objinfo->Cnt =n32Count;
}