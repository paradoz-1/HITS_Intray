// SdProc.cpp: implementation of the CSdProc class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "hits.h"
#include "SdProc.h"
#include "math.h"
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSdProc::CSdProc()
{

}

CSdProc::~CSdProc()
{
//	AfxMessageBox("CSdProc");
}


double  CSdProc::Measure_degree( double  x1, double  y1, double  x2, double  y2)
{
	double   x, y;
	x =x2 - x1;		// delta x
	y =y2 - y1;		// delta y

	//TRACE2("\ndelta x: %d, delta y: %d\n", x, y);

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


void CSdProc::FindPreOutEdge(BYTE* pImg,int ImgSizeX,int ImgSizeY,CRect r,CHITSView* pView1,int fd,_FPOINT* Edge,int Dir,int EType)
{
   #define PAC_LINE_DIFF 30

   int addr=0;int gv=0;
   int _sx,_sy,_ex,_ey,_dx,_dy;
   _sx =r.left;  _sy=r.top;
   _ex =r.right; _ey=r.bottom;
   _dx=r.Width(); _dy=r.Height();
 


   //PreAlign -평균값으로 대략적인 Outline을 구함 
   	int tsx, tsy, tex, tey;
	int sx, sy, ex, ey, dx, dy;
//	int i;

	UINT8 up_f =0, down_f =0, left_f =0, right_f =0, exit =0;
	long Sum[4];
	int SumStd[4], Old1Std[4], Old2Std[4];
	int n =0;
	for(int i=0; i<4; i++)
	{
		Sum[i]     =0;
		SumStd[i]  =0;
		Old1Std[i] =0;
		Old2Std[i] =0;
	}


    if(fd==0)
	{
		//Inspection Starting Point 
		tsx =r.left;     tsy =r.top;
		if(tsy<10) tsy=10;
		if(tsx<10) tsx=10;
		tex =r.right;    tey =r.bottom;

        dx =tex -tsx;    dy =tey -tsy;
		
		do{
			Sum[0] =0;
			//Search Align 
			// pView1->BorderRect(tsx,tsy,tex,tey,F_LIGHTGRAY);
			sx =tsx;    sy =tsy;    ex =tex;    ey =tey;
			
			if(!up_f)    //Up Align 
			{
			   for(int i=sx; i<=ex; i++) 
				{
					
				    if(Dir==OUTTOIN)
					{
						if((i <= 1) || (i >= (ImgSizeX -1)) || (sy <= 1) || (sy >= (ImgSizeY -1)))    break; 
					    Sum[0] +=pImg[i +ImgSizeX *sy];
					}
					else
					{
						if((i <= 1) || (i >= (ImgSizeX -1)) || (ey <= 1) || (ey >= (ImgSizeY -1)))    break; 
					    Sum[0] +=pImg[i +ImgSizeX *ey];
					}
				}

				if((ex -sx) > 0)
				   SumStd[0] =Sum[0] /(ex -sx);
				else 
					SumStd[0] =0;

				if(n == 0)    Old1Std[0] =SumStd[0];
				if(n > 1)
				{
					if(abs(Old1Std[0] -SumStd[0]) > PAC_LINE_DIFF)   
						up_f =1;    //이전 라인과의 평균값 차이가 30이상 이면 탈출 
					else
					{
						if(Dir==OUTTOIN) tsy +=1;    //Y축 좌표 감소 
						else tey -=1;
					}
				}
				if(n>dy)     up_f=1;
				if(up_f==1)  exit=true;
				n++;
				//Old2Std[0] =Old1Std[0];    Old1Std[0] =SumStd[0];
			}
		}while(!exit);
		Edge->x = (float)(r.left+r.Width()/2);
		if(Dir==OUTTOIN) Edge->y = (float)tsy;
		else Edge->y = (float)tey;
	}


	if(fd==2)
	{
		//Inspection Starting Point 
		tsx =r.left;     tsy =r.top;
		
		tex =r.right;    tey =r.bottom;
        if(tsx<10) tsx=10;
        if(tsy<10) tsy=10;
		if(tey>ImgSizeY-10) tey=ImgSizeY-10;
        dx =tex -tsx;    dy =tey -tsy;
		
		do{
			Sum[2] =0;
			sx =tsx;    sy =tsy;    ex =tex;    ey =tey;
			if(!down_f)    //Up Align 
			{
			   for(int i=sx; i<=ex; i++) 
				{
				   if(Dir==OUTTOIN)
				   {
					   if((i <= 1) || (i >= (ImgSizeX -1)) || (ey <= 1) || (ey >= (ImgSizeY -1)))    break; 
					   Sum[2] +=pImg[i +ImgSizeX *ey];
				   }
				   else
				   {
						if((i <= 1) || (i >= (ImgSizeX -1)) || (sy <= 1) || (sy >= (ImgSizeY -1)))    break; 
					    Sum[2] +=pImg[i +ImgSizeX *sy];
				   }
				}

				if((ex -sx) > 0)
				    SumStd[2] =Sum[2] /(ex -sx);
				else 
					SumStd[2] =0;

				if(n == 0)    Old1Std[2] =SumStd[2];
				if(n > 1)
				{
					if(abs(Old1Std[2] -SumStd[2]) > PAC_LINE_DIFF)   
						down_f =1;    //이전 라인과의 평균값 차이가 30이상 이면 탈출 
					else {
						if(Dir==OUTTOIN) tey -=1;    //Y축 좌표 감소 
						else tsy+=1; 
					}
				}
				if(n>dy) down_f=1;
				if(down_f==1)  exit=true;
				n++;
				//Old2Std[2] =Old1Std[2];    Old1Std[2] =SumStd[2];
			}
		}while(!exit);
		Edge->x = (float)(r.left+r.Width()/2);
		if(Dir==OUTTOIN) Edge->y = (float)tey;
		else Edge->y = (float)tsy;

	}

	

   if(fd==1)
	{
			tsx =r.left;     tsy =r.top;
		    tex =r.right;    tey =r.bottom;
			dx =tex -tsx;    dy =tey -tsy;
			n=0; exit=false;
			if(tsy<10) tsy=10;
		    if(tsx<10) tsx=10;
			//pView1->BorderRect(tsx,tsy,tex,tey,F_LIGHTBLUE);
    		do
			{
				Sum[1] =0;
			//	pView1->BorderRect(tsx,tsy,tex,tey,F_LIGHTGRAY);
				sx =tsx;    sy =tsy;  
				ex =tex;    ey =tey;
				

				if(!right_f)    //Up Align 
				{
					for(int i=sy; i<=ey; i++)
					{
						
						if(Dir==OUTTOIN)
						{
						 if((ex <= 1) || (ex >= (ImgSizeX -1)) || (i <= 1) || (i >= (ImgSizeY -1)))    break; 
						 Sum[1] +=pImg[ex +ImgSizeX *i];
						}
						else
						{
						  if((sx <= 1) || (sx >= (ImgSizeX -1)) || (i <= 1) || (i >= (ImgSizeY -1)))    break; 
						  Sum[1] +=pImg[sx +ImgSizeX *i];
						}
						
						
					}

					if((ey -sy) > 0)
					   SumStd[1] =Sum[1] /(ey -sy);
					else
						SumStd[1] =0;

					if(n == 0)
						Old1Std[1] =SumStd[1];
					if(n > 1)
					{
						if(abs(Old1Std[1] -SumStd[1]) > PAC_LINE_DIFF) 
							right_f =1;
						else 
						{
							if(Dir==OUTTOIN) tex -=1;    //X축 좌표 감소 
							else tsx +=1;    //X축 좌표 감소 
						}
					}
					if(n>dx) right_f=1;
					if(right_f==1)  exit=true;
					//Old2Std[1] =Old1Std[1];    Old1Std[1] =SumStd[1];
					n++;
				}
			} while(!exit);
		    if(Dir==OUTTOIN) Edge->x = (float)tex;
			else Edge->x = (float)tsx;
			Edge->y = (float)(r.top+r.Height()/2);
			
	}


	if(fd==3)
	{
			tsx =r.left;     tsy =r.top;
		    tex =r.right;    tey =r.bottom;
			dx =tex -tsx;    dy =tey -tsy;
			n=0; exit=false;
			if(tsy<10) tsy=10;
		    if(tsx<10) tsx=10;
			//pView1->BorderRect(tsx,tsy,tex,tey,F_LIGHTBLUE);
    		do
			{
				Sum[3] =0;
			//	pView1->BorderRect(tsx,tsy,tex,tey,F_LIGHTGRAY);
				sx =tsx;    sy =tsy;  
				ex =tex;    ey =tey;
				

				if(!left_f)    //Up Align 
				{
					for(int i=sy; i<=ey; i++)
					{
						if(Dir==OUTTOIN)
						{
							if((sx <= 1) || (sx >= (ImgSizeX -1)) || (i <= 1) || (i >= (ImgSizeY -1)))    break; 
							Sum[3] +=pImg[sx +ImgSizeX *i];
						}

						else
						{
							if((ex <= 1) || (ex >= (ImgSizeX -1)) || (i <= 1) || (i >= (ImgSizeY -1)))    break; 
							Sum[3] +=pImg[ex +ImgSizeX *i];
						}

						
					}

					if((ey -sy) > 0)
					   SumStd[3] =Sum[3] /(ey -sy);
					else
						SumStd[3] =0;

					if(n == 0)
						Old1Std[3] =SumStd[3];
					if(n > 1)
					{
						if(abs(Old1Std[3] -SumStd[3]) > PAC_LINE_DIFF) 
							left_f =1;
						else 
						{
							if(Dir==OUTTOIN) tsx +=1;    //X축 좌표 감소 
							else tex -=1;    //X축 좌표 감소 
						}
					}
					if(n>dx) left_f=1;
					if(left_f==1)  exit=true;
					//Old2Std[3] =Old1Std[3];    Old1Std[3] =SumStd[3];
					n++;
				}
			} while(!exit);
			if(Dir==OUTTOIN)  Edge->x = (float)tsx;
			else   Edge->x = (float)tex;
		    Edge->y = (float)(r.top+r.Height()/2);
	}


}


void CSdProc::FindChamperEdge(BYTE* pImg,int ImgSizeX,int ImgSizeY,CRect r,int EdgeGv,CHITSView* pView1,int fd,_LCPINFO * lc,int Dir,int EType)
{
   
    #define __MAX IMAGE_X_SIZE2 
	
   
    //theApp.MarkPkg.Cam0PkgOutEdgeGv=100;
	int nBufX[2][__MAX],nBufY[2][__MAX];
	int k=0; int addr;

    _LINEAR _line[__MAX];
	memset(nBufX,0,__MAX*2);
	memset(nBufY,0,__MAX*2);

    if(fd==3)
	{
			 

			  k=0;
			  memset(nBufX,0,__MAX*2);
			  memset(nBufY,0,__MAX*2);
			  int x=0;
			  int y=0;
			  for( y=r.top;y<r.bottom; y++)
			  {
				for( x = r.left; x<r.right; x++)
				{
					addr=x+y*ImgSizeX;
					if(addr<=0 || addr>ImgSizeX*ImgSizeY) break;
					if(k>=__MAX) break;
					//pView1->SetPixel(x,y,F_LIGHTRED);

					if(Dir==WB)
					{
						if(pImg[addr]<EdgeGv)
						{
						  nBufX[0][k]=x;
						  nBufY[0][k]=y;
						 
						  k++;
						  break;
						}
					}
					else
					{
                      	if(pImg[addr]>EdgeGv)
						{
						  nBufX[0][k]=x;
						  nBufY[0][k]=y;
						  k++;
						  break;
						}  
					}
					//limit
					if(x>=r.right)
					{
						  nBufX[0][k]=x;
						  nBufY[0][k]=y;
						  k++;
					}
				}
					if(y>=r.bottom)
					{
						  nBufX[0][k]=x;
						  nBufY[0][k]=y;
						  k++;
						  break;
					}
			  }
			  
			  k=0; 
			  for(y = r.bottom; y>r.top; y--)
			  {
				for(int x = r.left; x<r.right; x++)
				{
					addr=x+y*ImgSizeX;
					if(addr<=0 || addr>ImgSizeX*ImgSizeY) break;
					if(k>=__MAX) break;

					if(Dir==WB)
					{
						if(pImg[addr]<EdgeGv)
						{
						 nBufX[1][k]=x;
						 nBufY[1][k]=y;
						 k++;
						 break;
						}
					}
					else
					{
						if(pImg[addr]>EdgeGv)
						{
						 nBufX[1][k]=x;
						 nBufY[1][k]=y;
						 k++;
						 break;
						}
					}
						//limit
					if(x>=r.right)
					{
						  nBufX[1][k]=x;
						  nBufY[1][k]=y;
						  k++;
					}
			  }
					if(y<=r.top)
					{
						  nBufX[1][k]=x;
						  nBufY[1][k]=y;
						  k++;
						  break;
					}
			}


			 //기울기를 구해 평균 Edge를 구함 
			  double angle; int _slcnt=0;
			  //_FPOINT _Jcp[2]; _FPOINT fp;
			  
			  for(int m=0; m<k; m++)
			  {
					   if(nBufY[1][m] -nBufY[0][m] <=5) continue;//가까운 위치에 있는 것은 제거 
					   if((nBufX[1][m]-nBufX[0][m]) !=0)
						  angle=Measure_degree(nBufX[0][m] ,nBufY[0][m],nBufX[1][m],nBufY[1][m]);
					   else angle=90/RADIAN;
					   
					   angle =angle*RADIAN;
						_line[_slcnt].angle=(float)angle;
						_line[_slcnt].x1 =(float)nBufX[0][m];
						_line[_slcnt].y1 =(float)nBufY[0][m];
						_line[_slcnt].x2 =(float)nBufX[1][m];
						_line[_slcnt].y2 =(float)nBufY[1][m];
					   _slcnt++;
				 
			  }
			 
			 //작은 것부터 Sorting
			 SorttoMaxValue(_line,_slcnt);
			 
			 int Cnt=0;
			//라인의 중심 좌표를 구함 
			 float _cx2,_cy2;
			 _cx2=0;_cy2=0;
			 double _Angle2=0;
			for(int m=int((float)_slcnt*(0.3f)); m<int((float)_slcnt*(0.7f)); m++)
			{
				//_slopet+= (_line[_slcnt].x2-_line[_slcnt].x1)/(_line[_slcnt].y2-_line[_slcnt].y1);
				_cx2 +=(float)((_line[m].x2+_line[m].x1)/2.0);
				_cy2 +=(float)((_line[m].y2+_line[m].y1)/2.0);
				_Angle2+= _line[m].angle;
				Cnt++;

			}
			if(Cnt!=0)
			{
			 _cx2 =_cx2/Cnt;
			 _cy2=_cy2/Cnt;
			 _Angle2 =_Angle2/Cnt;
			}
			else
			{
			 _cx2 =0;
			 _cy2 =0;
			 _Angle2 =0;
			}
			//pView1->CrossDraw(_cx2,_cy2,10,F_LIGHTRED);
  
			//_LCPINFO lCpInfo;
			lc->cx =_cx2;
			lc->cy =_cy2;
			lc->Angle =(float)_Angle2;
			//pView1->CrossDraw(_cx2,_cy2,10,F_LIGHTRED);
			//return &lCpInfo;

	
	}	

	else if(fd==1)
	{
			 

			  k=0;
			  memset(nBufX,0,__MAX*2);
			  memset(nBufY,0,__MAX*2);
			  int x=0;
			  int y=0;
			  for( y=r.top;y<r.bottom; y++)
			  {
				for( x = r.right; x>r.left; x--)
				{
					addr=x+y*ImgSizeX;
					if(addr<=0 || addr>ImgSizeX*ImgSizeY) break;
					if(k>=__MAX) break;
					//pView1->SetPixel(x,y,F_LIGHTRED);

					if(Dir==WB)
					{
						if(pImg[addr]<EdgeGv)
						{
						  nBufX[0][k]=x;
						  nBufY[0][k]=y;
						 
						  k++;
						  break;
						}
					}
					else
					{
                      	if(pImg[addr]>EdgeGv)
						{
						  nBufX[0][k]=x;
						  nBufY[0][k]=y;
						  k++;
						  break;
						}  
					}
					//limit
					if(x<=r.left)
					{
						  nBufX[0][k]=x;
						  nBufY[0][k]=y;
						  k++;
					}
				}
                    if(y>=r.bottom)
					{
						  nBufX[0][k]=x;
						  nBufY[0][k]=y;
						  k++;
						  break;
					}
			  }
			  
			  k=0; 
			  for(y = r.bottom; y>r.top; y--)
			  {
				for( x = r.right; x>r.left; x--)
				{
					addr=x+y*ImgSizeX;
					if(addr<=0 || addr>ImgSizeX*ImgSizeY) break;
					if(k>=__MAX) break;

					if(Dir==WB)
					{
						if(pImg[addr]<EdgeGv)
						{
						 nBufX[1][k]=x;
						 nBufY[1][k]=y;
						 k++;
						 break;
						}
					}
					else
					{
						if(pImg[addr]>EdgeGv)
						{
						 nBufX[1][k]=x;
						 nBufY[1][k]=y;
						 k++;
						 break;
						}
					}
					//limit
					if(x<=r.left)
					{
						  nBufX[1][k]=x;
						  nBufY[1][k]=y;
						  k++;
					}
			  }
				    if(y<=r.top)
					{
						  nBufX[1][k]=x;
						  nBufY[1][k]=y;
						  k++;
						  break;
					}
			}


			 //기울기를 구해 평균 Edge를 구함 
			  double angle; int _slcnt=0;
			  //_FPOINT _Jcp[2]; _FPOINT fp;
			  
			  for(int m=0; m<k; m++)
			  {
					   if(nBufY[1][m] -nBufY[0][m] <=5) continue;//가까운 위치에 있는 것은 제거 
					   if((nBufX[1][m]-nBufX[0][m]) !=0)
						  angle=Measure_degree(nBufX[0][m] ,nBufY[0][m],nBufX[1][m],nBufY[1][m]);
					   else angle=90/RADIAN;
					   
					   angle =angle*RADIAN;
						_line[_slcnt].angle=(float)angle;
						_line[_slcnt].x1 =(float)nBufX[0][m];
						_line[_slcnt].y1 =(float)nBufY[0][m];
						_line[_slcnt].x2 =(float)nBufX[1][m];
						_line[_slcnt].y2 =(float)nBufY[1][m];
					   _slcnt++;
				 
			  }
			 
			 //작은 것부터 Sorting
			 SorttoMaxValue(_line,_slcnt);
			 
			 int Cnt=0;
			//라인의 중심 좌표를 구함 
			 float _cx2,_cy2;
			 _cx2=0;_cy2=0;
			 double _Angle2=0;
			for(int m=int((float)_slcnt*(0.3f)); m<int((float)_slcnt*(0.7f)); m++)
			{
				//_slopet+= (_line[_slcnt].x2-_line[_slcnt].x1)/(_line[_slcnt].y2-_line[_slcnt].y1);
				_cx2 +=(float)((_line[m].x2+_line[m].x1)/2.0);
				_cy2 +=(float)((_line[m].y2+_line[m].y1)/2.0);
				_Angle2+= _line[m].angle;
				Cnt++;

			}
			if(Cnt!=0)
			{
			 _cx2 =_cx2/Cnt;
			 _cy2=_cy2/Cnt;
			 _Angle2 =_Angle2/Cnt;
			}
			else
			{
			 _cx2 =0;
			 _cy2 =0;
			 _Angle2 =0;
			}
			//pView1->CrossDraw(_cx2,_cy2,10,F_LIGHTRED);
  
			//_LCPINFO lCpInfo;
			lc->cx =_cx2;
			lc->cy =_cy2;
			lc->Angle =(float)_Angle2;
			//pView1->CrossDraw(_cx2,_cy2,10,F_LIGHTRED);
			//return &lCpInfo;

	
	}	
}

#include "Algorithm.h"


int CSdProc::GetSrtAvgGv(BYTE* pImg,int x,int y,int ImgSizeX,int ImgSizeY)
{
  int gl[8];
  memset(gl,0,8);
  
  CAlgorithm Algo;
  gl[0] = pImg[x-1+(y-1)*ImgSizeX];
  gl[1] = pImg[x+(y-1)*ImgSizeX];
  gl[2] = pImg[x+1+(y-1)*ImgSizeX];
  gl[3] = pImg[x-1+y*ImgSizeX];
  gl[4] = pImg[x+1+y*ImgSizeX];
  gl[5] = pImg[x-1+(y+1)*ImgSizeX];
  gl[6] = pImg[x+(y+1)*ImgSizeX];
  gl[7] = pImg[x+1+(y+1)*ImgSizeX];
  Algo._MinSort(gl,8);
  int SGv=(int)(Algo._Sum_Avg(gl,1,7));
  return SGv;

}

void CSdProc::FindRealOutEdge(BYTE* pImg,int ImgSizeX,int ImgSizeY,CRect r,int EdgeGv,CHITSView* pView1,int fd,_LCPINFO * lc,int Dir,int EType,bool bGradientUse,int GdVal)
{
	//sx =tsx;
	//sy =tsy;
	CAlgorithm Algo;
    #define __MAX IMAGE_X_SIZE2
    //int PreEdgeX,int PreEdgeY;

    //theApp.MarkPkg.Cam0PkgOutEdgeGv=100;
	int nBufX[2][__MAX],nBufY[2][__MAX];
	int k=0; int addr;
	int _Gd=GdVal;
	 int _sx,_sy,_ex,_ey,_dx,_dy;
    _sx =r.left;  _sy=r.top;
    _ex =r.right; _ey=r.bottom;
    _dx=r.Width(); _dy=r.Height();
    _LINEAR _line[__MAX];
	memset(nBufX,0,__MAX*2);
	memset(nBufY,0,__MAX*2);
	memset(_line,0,sizeof(_LINEAR)*__MAX);
    
	
	int  gl[8]; 
	int SGv=0;
	if(r.left<=5 ||  r.left>=ImgSizeX-5)  r.left=5;
	if(r.top<=5  ||  r.top >=ImgSizeY-5)  r.top=5;
	if(r.right>ImgSizeX-5 || r.right<5)   r.right=ImgSizeX-5;
	if(r.bottom>ImgSizeY-5 || r.bottom<5) r.bottom=ImgSizeY-5;

	if(fd==0 || fd==2)
	{
		 //상위 왼쪽 좌표 획득 
		 //pView1->BorderRect(r,F_LIGHTGREEN);
		 for(int x = r.left;  x<r.right; x++)
		 {
			 //조금 길게 됐지만 이렇게 보는 것이 더빠름 -코드 줄이는 게 젋ㅏㄴ정도 줄임 효과
			  if(fd==0)
			  {
				  int sy=0;
				  if(Dir==OUTTOIN) sy=r.top;
				  else sy=r.bottom;
			      //for(int y = r.top;  y<r.bottom; y++)
				  for(int y = sy;;)//  y<r.bottom; y++)
				  {
						addr=x+y*ImgSizeX;
                        if(bGradientUse)
						{
                           if(x<=1 || y<=1) break; 
						   if(x>ImgSizeX-2 || y>ImgSizeY-2) break; 
                           if(y==sy)
						   {
						      SGv=GetSrtAvgGv(pImg,x,y,ImgSizeX,ImgSizeY);
						   }
						   else
						   {
							  gl[0] = pImg[x-1+y*ImgSizeX];
							  gl[1] = pImg[x+y*ImgSizeX];
							  gl[2] = pImg[x+1+y*ImgSizeX];
						   }
						}
						

						//if(addr<=0 || addr>ImgSizeX*ImgSizeY) continue;
						//pView1->SetPixel(x, y, F_LIGHTBLUE);
						if(k>=__MAX) break;

						if(bGradientUse)
						{
								if(y !=sy)
								{
									int Dif=abs(SGv -(gl[0]+gl[1]+gl[2])/3);
									if(Dif>_Gd)
									{
									 nBufX[0][k]=x;
									 nBufY[0][k]=y;
									 k++;
									 break;
									}
								}
						}

						else
						{
							if(EType==WB)
							{

						   			if(pImg[addr]<EdgeGv)
									{
									 nBufX[0][k]=x;
									 nBufY[0][k]=y;
									 k++;
									 break;
									}
							
								
							}
							else
							{
							   if(pImg[addr]>EdgeGv)
								{
									
									nBufX[0][k]=x;
									nBufY[0][k]=y;
									k++;
									break;
								
								}
							}
						}


						if(Dir==OUTTOIN) 
						{
							if(y>=r.bottom) break;
							y++;
						}
						else
						{
							if(y<=r.top) break;
							y--;
						}

				  }
			  }
			  else if(fd==2)
			  {
				  //for(int y = r.bottom;  y>r.top; y--)
				  int sy;
				  if(Dir==OUTTOIN) sy =r.bottom;
				  else sy =r.top;
				  for(int y = sy;;)
				  {
						addr=x+y*ImgSizeX;
						if(bGradientUse)
						{
                           if(x<=1 || y<=1) break; 
						   if(x>ImgSizeX-2 || y>ImgSizeY-2) break; 
						   if(y==sy)
						   {
						      SGv=GetSrtAvgGv(pImg,x,y,ImgSizeX,ImgSizeY);
						   }
						   else
						   {
							  gl[0] = pImg[x-1+y*ImgSizeX];
							  gl[1] = pImg[x+y*ImgSizeX];
							  gl[2] = pImg[x+1+y*ImgSizeX];
						   }
						}

						//if(addr<=0 || addr>ImgSizeX*ImgSizeY) continue;
						if(k>=__MAX) break;
						
						if(bGradientUse)
						{
								if(y !=sy)
								{
									int Dif=abs(SGv -(gl[0]+gl[1]+gl[2])/3);
									if(Dif>_Gd)
									{
									 nBufX[0][k]=x;
									 nBufY[0][k]=y;
									 k++;
									 break;
									}
								}

						}

						else
						{

								if(EType==WB)
								{
									if(pImg[addr]<EdgeGv)
									{
										
										nBufX[0][k]=x;
										nBufY[0][k]=y;
										k++;
										break;
									
									}
								}
								else
								{
									if(pImg[addr]>EdgeGv)
									{
										
										nBufX[0][k]=x;
										nBufY[0][k]=y;
										k++;
										break;
									
									}
								}
						}
                   if(Dir==OUTTOIN) 
				   {
					   if(y<=r.top)break;
					   y--;
				   }
				   else
				   {
					   if(y>=r.bottom)break;
					   
						y++;
				   }
				  }
			  }
		 }



			k=0;
			for(int x = r.right; x>r.left; x--)
			{
				if(fd==0)
				{
					int sy=0;
				    if(Dir==OUTTOIN) sy=r.top;
				    else sy=r.bottom;

					 for(int y = sy;;)
					  {
							addr=x+y*ImgSizeX;
							if(bGradientUse)
							{
							   if(x<=1 || y<=1) break; 
							   if(x>ImgSizeX-2 || y>ImgSizeY-2) break; 
							   if(y==sy)
							   {
								  SGv=GetSrtAvgGv(pImg,x,y,ImgSizeX,ImgSizeY);
							   }
							   else
							   {
								  gl[0] = pImg[x-1+y*ImgSizeX];
								  gl[1] = pImg[x+y*ImgSizeX];
								  gl[2] = pImg[x+1+y*ImgSizeX];
							   }
							}
							//if(addr<=0 || addr>ImgSizeX*ImgSizeY) continue;
							if(k>=__MAX) break;

							if(bGradientUse)
							{
								if(y !=sy)
								{
									int Dif=abs(SGv -(gl[0]+gl[1]+gl[2])/3);
									if(Dif>_Gd)
									{
									 nBufX[1][k]=x;
									 nBufY[1][k]=y;
									 k++;
									 break;
									}
								}

							}

							else
							{
								if(EType==WB)
								{
									if(pImg[addr]<EdgeGv)
									{
										nBufX[1][k]=x;
										nBufY[1][k]=y;
										k++;
										break;
									}
								}
								else
								{
									if(pImg[addr]>EdgeGv)
									{
										nBufX[1][k]=x;
										nBufY[1][k]=y;
										k++;
										break;
									}
								}
							}
					   if(Dir==OUTTOIN) 
						{
							if(y>=r.bottom) break;
							y++;
						}
						else
						{
							if(y<=r.top) break;
							y--;
						}

					  }
				}
                else if(fd==2)
				{
					  int sy;
				      if(Dir==OUTTOIN) sy =r.bottom;
				      else sy =r.top;
				      for(int y = sy;;)
					  {
							addr=x+y*ImgSizeX;

							if(bGradientUse)
							{
							   if(x<=1 || y<=1) break; 
							   if(x>ImgSizeX-2 || y>ImgSizeY-2) break; 
							   if(y==sy)
							   {
								  SGv=GetSrtAvgGv(pImg,x,y,ImgSizeX,ImgSizeY);
							   }
							   else
							   {
								  gl[0] = pImg[x-1+y*ImgSizeX];
								  gl[1] = pImg[x+y*ImgSizeX];
								  gl[2] = pImg[x+1+y*ImgSizeX];
							   }
							}
							//if(addr<=0 || addr>ImgSizeX*ImgSizeY) continue;
							if(k>=__MAX) break;

							if(bGradientUse)
							{
								if(y !=sy)
								{
									int Dif=abs(SGv -(gl[0]+gl[1]+gl[2])/3);
									if(Dif>_Gd)
									{
									 nBufX[1][k]=x;
									 nBufY[1][k]=y;
									 k++;
									 break;
									}
								}

							}
							else
							{

							
								if(EType==WB)
								{
									if(pImg[addr]<EdgeGv)
									{
									 nBufX[1][k]=x;
									 nBufY[1][k]=y;
									 k++;
									 break;
									}
								}
								else
								{
									if(pImg[addr]>EdgeGv)
									{
									 nBufX[1][k]=x;
									 nBufY[1][k]=y;
									 k++;
									 break;
									}
								}
							}
                       if(Dir==OUTTOIN) 
					   {
							if(y<=r.top) break;
							y--;
					   }
					   else
					   {
							if(y>=r.bottom) break;
							y++;
					   }
							
					  }
				}

			}

			 //기울기를 구해 평균 Edge를 구함 
			  double angle; int _slcnt=0;
			  float slope=0;
			  for(int m=0; m<k; m++)
			  {
					   if(nBufX[1][m] -nBufX[0][m] <=5) continue;//가까운 위치에 있는 것은 제거 
					   if((nBufY[1][m]-nBufY[0][m]) !=0)
					   {
				         angle=Measure_degree(nBufX[0][m] ,nBufY[0][m],nBufX[1][m],nBufY[1][m]);
						 slope =(float(nBufY[1][m]-nBufY[0][m]))/(float(nBufX[1][m]-nBufX[0][m]));
                          
					   }
					   else
					   {
						   angle=0;
						   slope=0;
					   }
					   
					    angle =angle*RADIAN;

						_line[_slcnt].angle=(float)angle;
						_line[_slcnt].x1 =(float)nBufX[0][m];
						_line[_slcnt].y1 =(float)nBufY[0][m];
						_line[_slcnt].x2 =(float)nBufX[1][m];
						_line[_slcnt].y2 =(float)nBufY[1][m];
						_line[_slcnt].slope=slope;
					   _slcnt++;
				 
			  }
			 
			 //작은 것부터 Sorting
			 SorttoMaxValue(_line,_slcnt);

			//작은것 ,큰것 버리고 평균 각도 구함 
			 
			 int Cnt=0;
			//라인의 중심 좌표를 구함 
			 float _cx1,_cy1;
			 _cx1=0;_cy1=0;
			 double _Angle1=0;
			 double _Slope1=0;
			for(int m=int((float)_slcnt*(0.4f)); m<int((float)_slcnt*(0.7f)); m++)
			{
				//_slopet+= (_line[_slcnt].x2-_line[_slcnt].x1)/(_line[_slcnt].y2-_line[_slcnt].y1);
				_cx1 +=(float)((_line[m].x2+_line[m].x1)/2.0);
				_cy1 +=(float)((_line[m].y2+_line[m].y1)/2.0);
				_Angle1+= _line[m].angle;
				_Slope1+=_line[m].slope;
				Cnt++;
			}
			if(Cnt!=0)
			{
			 _cx1 =_cx1/Cnt;
			 _cy1 =_cy1/Cnt;
			 _Angle1 =_Angle1/Cnt;
			 _Slope1 =_Slope1/Cnt;
			}
			else
			{
			 _cx1 =0;
			 _cy1 =0;
			 _Angle1 =0;
			 _Slope1=0;
			}
            
			//_LCPINFO lCpInfo;
			lc->cx =_cx1;
			lc->cy =_cy1;
			lc->Angle =(float)_Angle1;
			lc->Slope  =(float)_Slope1;
			
			//return &lCpInfo;
	}






    else if(fd==1 || fd==3)
	{
			 //PreEdgeX=Edge[3].x;
			 //PreEdgeY=Edge[0].y;

              //pView1->BorderRect(r,F_LIGHTGREEN);
			  k=0;
			  memset(nBufX,0,__MAX*2);
			  memset(nBufY,0,__MAX*2);

			  for(int y = r.top;  y<r.bottom; y++)
			  {
				if(fd==3)
				{
				   
				  int sx=0;
				  if(Dir==OUTTOIN) sx= r.left;
				  else sx=r.right;
				  
				  //for(int x = r.left; x<r.right; x++)
				  for(int x =sx;;)
				  {
							addr=x+y*ImgSizeX;
							if(bGradientUse)
							{
							   if(x<=1 || y<=1) break; 
							   if(x>ImgSizeX-2 || y>ImgSizeY-2) break; 
							   if(x==sx)
							   {
								  SGv=GetSrtAvgGv(pImg,x,y,ImgSizeX,ImgSizeY);
							   }
							   else
							   {
								  gl[0] = pImg[x+(y-1)*ImgSizeX];
								  gl[1] = pImg[x+y*ImgSizeX];
								  gl[2] = pImg[x+(y+1)*ImgSizeX];
							   }
							}
							//if(addr<=0 || addr>ImgSizeX*ImgSizeY) continue;
				            if(k>=__MAX) break;

							if(bGradientUse)
							{
									if(x !=sx)
									{
								     int Dif=abs(SGv -(gl[0]+gl[1]+gl[2])/3);
									 if(Dif>_Gd)
									 {
									  nBufX[0][k]=x;
									  nBufY[0][k]=y;
									  k++;
									  break;
									 }
									}

							}
							else
							{
								if(EType==WB)
								{
								
									if(pImg[addr]<EdgeGv)
									{
										nBufX[0][k]=x;
										nBufY[0][k]=y;
										k++;
										break;
									}
								}
								else
								{
									if(pImg[addr]>EdgeGv)
									{
										nBufX[0][k]=x;
										nBufY[0][k]=y;
										k++;
										break;
									}
								}
							}
					   if(Dir==OUTTOIN) 
					   {
							if(x>=r.right) break;
							 x++;
					   }
					   else
					   {
							if(x<=r.left) break;
							 x--;
					   }
				  }
				}
                else if(fd==1)
				{
				   int sx=0;
				   if(Dir==OUTTOIN) sx= r.right;
				   else sx=r.left;

					//for(int x = r.right; x>r.left; x--)
				    for(int x = sx;;)
					{
							addr=x+y*ImgSizeX;
							if(bGradientUse)
							{
							   if(x<=1 || y<=1) break; 
							   if(x>ImgSizeX-2 || y>ImgSizeY-2) break;
							   if(x==sx)
							   {
								  SGv=GetSrtAvgGv(pImg,x,y,ImgSizeX,ImgSizeY);
							   }
							   else
							   {
								  gl[0] = pImg[x+(y-1)*ImgSizeX];
								  gl[1] = pImg[x+y*ImgSizeX];
								  gl[2] = pImg[x+(y+1)*ImgSizeX];
							   }
							}

							//if(addr<=0 || addr>ImgSizeX*ImgSizeY) continue;
				            if(k>=__MAX) break;
							if(bGradientUse)
							{
									if(x !=sx)
									{
										int Dif=abs(SGv -(gl[0]+gl[1]+gl[2])/3);
										if(Dif>_Gd)
										{
										 nBufX[0][k]=x;
										 nBufY[0][k]=y;
										 k++;
										 break;
										}
									}

							}
							else
							{
							
								if(EType==WB)
								{
								
									if(pImg[addr]<EdgeGv)
									{
										nBufX[0][k]=x;
										nBufY[0][k]=y;
										k++;
										break;
									}
								}
								else
								{
									if(pImg[addr]>EdgeGv)
									{
										nBufX[0][k]=x;
										nBufY[0][k]=y;
										k++;
										break;
									}

								}
							}
					   if(Dir==OUTTOIN) 
					   {
							if(x<=r.left) break;
							 x--;
					   }
					   else
					   {
							if(x>=r.right) break;
							 x++;
					   }
					}
				}
			  }

			 
			  
			  k=0; 
			 for(int y = r.bottom;  y>r.top; y--)
			  {
				if(fd==3)
				{
				  int sx=0;
				  if(Dir==OUTTOIN) sx= r.left;
				  else sx=r.right;
					for(int x = sx;;)
					{
						addr=x+y*ImgSizeX;
						if(bGradientUse)
						{
							   if(x<=1 || y<=1) break; 
							   if(x>ImgSizeX-2 || y>ImgSizeY-2) break; 
							   if(x==sx)
							   {
								  SGv=GetSrtAvgGv(pImg,x,y,ImgSizeX,ImgSizeY);
							   }
							   else
							   {
								  gl[0] = pImg[x+(y-1)*ImgSizeX];
								  gl[1] = pImg[x+y*ImgSizeX];
								  gl[2] = pImg[x+(y+1)*ImgSizeX];
							   }
						}
						//if(addr<=0 || addr>ImgSizeX*ImgSizeY) continue;
						if(k>=__MAX) break;
						if(bGradientUse)
						{
								if(x !=sx)
								{
								    int Dif=abs(SGv -(gl[0]+gl[1]+gl[2])/3);
									if(Dif>_Gd)
									{
									 nBufX[1][k]=x;
									 nBufY[1][k]=y;
									 k++;
									 break;
									}
								}

						}
						else
						{
						  if(EType==WB)
						  {
								if(pImg[addr]<EdgeGv)
								{
								 nBufX[1][k]=x;
								 nBufY[1][k]=y;
								 k++;
								 break;
								}
						  }
						  else
						  {
								if(pImg[addr]>EdgeGv)
								{
								 nBufX[1][k]=x;
								 nBufY[1][k]=y;
								 k++;
								 break;
								}
						  }
						}
					   if(Dir==OUTTOIN) 
					   {
							if(x>=r.right) break;
							 x++;
					   }
					   else
					   {
							if(x<=r.left) break;
							 x--;
					   }
					}
				}
				else if(fd==1)
				{
				   int sx=0;
				   if(Dir==OUTTOIN) sx= r.right;
				   else sx=r.left;
					for(int x = sx;;)
					{
						addr=x+y*ImgSizeX;
						if(bGradientUse)
						{
							   if(x<=1 || y<=1) break; 
							   if(x>ImgSizeX-2 || y>ImgSizeY-2) break; 
							   if(x==sx)
							   {
								  SGv=GetSrtAvgGv(pImg,x,y,ImgSizeX,ImgSizeY);
							   }
							   else
							   {
								  gl[0] = pImg[x+(y-1)*ImgSizeX];
								  gl[1] = pImg[x+y*ImgSizeX];
								  gl[2] = pImg[x+(y+1)*ImgSizeX];
							   }
						}
						//if(addr<=0 || addr>ImgSizeX*ImgSizeY) continue;
					    if(k>=__MAX) break;

						if(bGradientUse)
						{
									if(x !=sx)
									{
								
										int Dif=abs(SGv -(gl[0]+gl[1]+gl[2])/3);
										if(Dif>_Gd)
										{
										 nBufX[1][k]=x;
										 nBufY[1][k]=y;
										 k++;
										 break;
										}
									}

						}
						else
						{
						
							if(EType==WB)
							{
							
								if(pImg[addr]<EdgeGv)
								{
									nBufX[1][k]=x;
									nBufY[1][k]=y;
									k++;
									break;
								}
							}
							else
							{
								if(pImg[addr]>EdgeGv)
								{
									nBufX[1][k]=x;
									nBufY[1][k]=y;
									k++;
									break;
								}
							}
						}
					   if(Dir==OUTTOIN) 
					   {
							if(x<=r.left) break;
							 x--;
					   }
					   else
					   {
							if(x>=r.right) break;
							 x++;
					   }
					}
				}
			}


			 //기울기를 구해 평균 Edge를 구함 
			  double angle; int _slcnt=0;
			  double slope=0;
			  //_FPOINT _Jcp[2]; _FPOINT fp;
			  
			  for(int m=0; m<k; m++)
			  {
					   if(nBufY[1][m] -nBufY[0][m] <=5) continue;//가까운 위치에 있는 것은 제거 
					   if((nBufX[1][m]-nBufX[0][m]) !=0)
					   {
						   angle=Measure_degree(nBufX[0][m] ,nBufY[0][m],nBufX[1][m],nBufY[1][m]);
						   slope = (float(nBufY[1][m]- nBufY[0][m]))/(float(nBufX[1][m]-nBufX[0][m]));
					   }
					   else 
					   {
						   angle=90/RADIAN;
						   slope=0;
					   }
					   
					   angle =angle*RADIAN;
						_line[_slcnt].angle=(float)angle;
						_line[_slcnt].x1 =(float)nBufX[0][m];
						_line[_slcnt].y1 =(float)nBufY[0][m];
						_line[_slcnt].x2 =(float)nBufX[1][m];
						_line[_slcnt].y2 =(float)nBufY[1][m];
						_line[_slcnt].slope=(float)slope;
					   _slcnt++;
				 
			  }
			 
			 //작은 것부터 Sorting
			 SorttoMaxValue(_line,_slcnt);
			 
			 int Cnt=0;
			//라인의 중심 좌표를 구함 
			 float _cx2,_cy2;
			 _cx2=0;_cy2=0;
			 double _Angle2=0;
			 double _Slope2=0;
			for(int m=int((float)_slcnt*(0.3f)); m<int((float)_slcnt*(0.7f)); m++)
			{
				//_slopet+= (_line[_slcnt].x2-_line[_slcnt].x1)/(_line[_slcnt].y2-_line[_slcnt].y1);
				_cx2 +=(float)((_line[m].x2+_line[m].x1)/2.0);
				_cy2 +=(float)((_line[m].y2+_line[m].y1)/2.0);
				_Angle2+= _line[m].angle;
				_Slope2 +=_line[_slcnt].slope;
				Cnt++;

			}
			if(Cnt!=0)
			{
			 _cx2 =_cx2/Cnt;
			 _cy2=_cy2/Cnt;
			 _Angle2 =_Angle2/Cnt;
			 _Slope2 =_Slope2/Cnt;
			}
			else
			{
			 _cx2 =0;
			 _cy2 =0;
			 _Angle2 =0;
			 _Slope2=0;
			}
			//pView1->CrossDraw(_cx2,_cy2,10,F_LIGHTRED);
  
			//_LCPINFO lCpInfo;
			lc->cx =_cx2;
			lc->cy =_cy2;
			lc->Angle =(float)_Angle2;
			lc->Slope =(float)_Slope2;
			//pView1->CrossDraw(_cx2,_cy2,10,F_LIGHTRED);
			//return &lCpInfo;

	
	}

//	return false;
}



void CSdProc::SorttoMaxValue(_LINEAR* _line,int limit)
{

            int least,tempx1,tempy1,tempx2,tempy2;
			double tempangle;
			//큰 각도부터 구함  Sorting
			for(int i=0; i<limit-1; i++) 
			 {
				least=i;
				for(int j=i+1; j<limit; j++) 
				{
					if(_line[j].angle<_line[least].angle)
					  least=j;
				}
				
				if(least !=i)
				{
					tempx1=(int)_line[least].x1;
					tempy1=(int)_line[least].y1;
					tempx2=(int)_line[least].x2;
					tempy2=(int)_line[least].y2;
					tempangle=_line[least].angle;
            
					_line[least].x1=_line[i].x1;
					_line[least].y1=_line[i].y1;
					_line[least].x2=_line[i].x2;
					_line[least].y2=_line[i].y2;
					_line[least].angle=_line[i].angle;

									
					_line[i].x1 = (float)tempx1;
					_line[i].y1 = (float)tempy1;
					_line[i].x2 = (float)tempx2;
					_line[i].y2 = (float)tempy2;
					_line[i].angle = (float)tempangle;
				}
			 }
}

_FPOINT  CSdProc::GetCornerCross(BYTE* pImg,int ImgSizeX,int ImgSizeY,CRect r1,CRect r2,_LCPINFO lcp1,_LCPINFO lcp2,CHITSView* pView1)
{

		    //CRect r1,r2;
			_FPOINT fp1,fp2,lCp;
			double Angle1,Angle2;
			fp1.x =lcp1.cx; fp1.y=lcp1.cy;
            fp2.x =lcp2.cx; fp2.y=lcp2.cy;
			Angle1 = lcp1.Angle;
			Angle2 = lcp2.Angle;

			pFrame1->TeachProc.CalcuIntersectionPoint(r1,fp1,r2,fp2,Angle1,Angle2,&lCp);
			//pView1->LineDraw(lCp.x,lCp.y,fp1.x,fp1.y,F_LIGHTGREEN);
			//pView1->LineDraw(lCp.x,lCp.y,fp2.x,fp2.y,F_LIGHTGREEN);
			//pView1->CrossDraw(lCp.x,lCp.y,10,F_LIGHTRED);
		return lCp;
}



float CSdProc::GetSlopeyXPoint(_LCPINFO lcp, float x)
{
        
	    float x1,y1,x2,y2;
		float slope;
		
		x1=x;
	    
		x2=lcp.cx;
		y2=lcp.cy;
		slope =lcp.Slope;
        y1 = -1*slope*x2+slope*x1+y2;
        return y1;
}


void CSdProc::SetThreshold(BYTE *OrgImg, BYTE *DstImg, int Thres, int MinCutX, int MinCutY, int MaxCutX, int MaxCutY)
{

}
