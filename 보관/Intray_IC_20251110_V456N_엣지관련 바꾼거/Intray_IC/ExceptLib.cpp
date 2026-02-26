// ExceptLib.cpp : implementation file
//

#include "stdafx.h"
#include "HITS.h"
#include "ExceptLib.h"
#include "HITSDoc.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CExceptLib


CExceptLib::CExceptLib()
{

}

CExceptLib::~CExceptLib()
{
//	AfxMessageBox("CExceptLib");
}
#define YOFFSET 24
#define XOFFSET 4
BEGIN_MESSAGE_MAP(CExceptLib, CWnd)
	//{{AFX_MSG_MAP(CExceptLib)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CExceptLib message handlers

void CExceptLib::VScrollRangeChk(int* ScrlPos)
{
	if(YScrlRange>0){ 
		if(*ScrlPos>=YScrlRange)  *ScrlPos = YScrlRange;
	}
	else if(*ScrlPos<=0)      *ScrlPos = 0; 
}

void CExceptLib::HScrollRangeChk(int* ScrlPos)
{
	if(XScrlRange>0) {
		if(*ScrlPos>=XScrlRange) *ScrlPos =XScrlRange;
	}
	else if(*ScrlPos<=0)    *ScrlPos =0; 
  
}
void CExceptLib::SetCurrentRangeVal(int xrange,int yrange)
{
	XScrlRange =xrange;
	YScrlRange =yrange;
}

CPoint CExceptLib::GetRealPosition(CPoint curPoint,float scale,int xscrlpos,int yscrlpos)
{
	 CPoint p;
	 float x = (float)curPoint.x;
	 float y = (float)curPoint.y;
     //curPoint.y -=SCRNOFFSET;
	 p.x =(long)((x+xscrlpos)/scale);    
     p.y =(long)((y+yscrlpos)/scale);
     return p;
}

bool CExceptLib::GetOverPosition(CPoint point,float scale,int xscrlpos,int yscrlpos)
{
    CPoint p;
	float x = (float)point.x;
	float y = (float)point.y;
     //curPoint.y -=SCRNOFFSET;
     p.x =(long)((x+xscrlpos)/scale);    
     p.y =(long)((y+yscrlpos)/scale);
    if(p.x>WIDTH ) return true;
	else if(p.y>HEIGHT ) return true;
    else if(p.x<0) return true;
    else if(p.y<0) return true;
  return false;
}

bool CExceptLib::GetOverPosition(CRect* rect,float scale,int xscrlpos,int yscrlpos)
{
    CRect r;
    r.left=(long)(((float)rect->left)/scale+xscrlpos);
	r.top=(long)(((float)rect->top)/scale+yscrlpos) ;
	r.right=(long)(((float)rect->right)/scale+xscrlpos) ;
	r.bottom=(long)(((float)rect->bottom)/scale+yscrlpos) ;
    
	if(r.left<0)  rect->left =0;
    if(r.top<0)  rect->top =0;
	if(r.right>WIDTH)  rect->right =(long)((WIDTH-XOFFSET)*scale);
    if(r.bottom>HEIGHT)  rect->bottom =(long)((HEIGHT-YOFFSET)*scale);
		
    return false;  
}

bool CExceptLib::GetOverTeachPosition(CRect* rect,float scale,int xscrlpos,int yscrlpos)
{
    
	return false;  
}

box CExceptLib::GetRealBoxPosition(box* curbox, float scale,int xscrlpos,int yscrlpos)
{
    
	box b;
    b.x1=int(((float)(curbox->x1+xscrlpos))/scale);
	b.y1=int(((float)(curbox->y1+yscrlpos))/scale);
	b.x2=int(((float)(curbox->x2+xscrlpos))/scale);
	b.y2=int(((float)(curbox->y2+yscrlpos))/scale);
	return b;
}
CRect CExceptLib::GetRealRectPosition(CRect r, float scale,int xscrlpos,int yscrlpos)
{
    CRect rect;
    rect.left=int(((float)(r.left+xscrlpos))/scale);
	rect.top=int(((float)(r.top+yscrlpos))/scale);
	rect.right=int(((float)(r.right+xscrlpos))/scale);
	rect.bottom=int(((float)(r.bottom+yscrlpos))/scale);
	return rect;
}



int  CExceptLib::GetHScrlPos(int p, float scale,int Width)
{
	
	//float a;
	//if(scale ==0.92) a =1.7f;
	//else if(scale ==1.5) a==1.0f;
	int pos; float x=0.0f;

	int ma=Width/2;
	float val = (1.0f/8.0f) *(scale*scale)+0.8f*(1.0f/scale) ;

	float ImgX = float(WIDTH);
    float rvx = x/ImgX;
	float Xsize = WIDTH * scale;
	pos=(int)(rvx * (Xsize-(float)Width));   
    

	CPoint nowrealp;

	for(int i=0; i<300000; i++){
		nowrealp=GetRealPosition(LogicPoint,scale,pos,0);
		if(nowrealp.x < RealPoint.x){
			pos+=1;}
		
		else if(nowrealp.x > RealPoint.x){
			pos-=1; 
		}
		else if(nowrealp.x==RealPoint.x){
			break; 
		}
	}

 	if(pos<0)  return 0;
    return pos;
}
int  CExceptLib::GetVScrlPos(int p, float scale,int Hegiht)
{

	int pos;
	float y;

	float val=(1.0f/8.0f)*(scale*scale)+0.8f*(1.0f/scale);
	y = (float)p * val;
	float ImgY = (float)HEIGHT;
    float rvy = y/ImgY;
	float Ysize = HEIGHT * scale;
	pos=(int)(rvy * (Ysize-(float)Hegiht));   
	CPoint nowrealp;
    nowrealp=GetRealPosition(LogicPoint,scale,0,pos);
	pos+=RealPoint.y-nowrealp.y ;
	
	for(int i=0; i<300000; i++){
	  nowrealp=GetRealPosition(LogicPoint,scale,0,pos);
	  if(nowrealp.y < RealPoint.y){
        pos+=1;}

	  else if(nowrealp.y > RealPoint.y){
        pos-=1; 
	  }

	  else if(nowrealp.y==RealPoint.y){
        break;
	  }

	}
	if(pos<0)  return 0;
	return pos;
}

void CExceptLib::GetCurrentRangeVal(int *xrange, int *yrange)
{
	*xrange =XScrlRange;
	*yrange =YScrlRange;

}

bool CExceptLib::GetOverImagePos(box b, int Width, int Height)
{
     
     if(b.x1<0) return true;
	 if(b.y1<0) return true;
	 if(b.x2>Width) return true;
	 if(b.y2>Height) return true;
     return false;
}

bool CExceptLib::GetMaxIoFile(int i)
{
  

    return false;
}

void CExceptLib::SetOverTeachBox(CRect *rect, float scale)
{
   
}

