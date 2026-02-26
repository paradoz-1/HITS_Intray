
/*----------------------------------------------------------------------*/

//#ifndef     GENDEFINE_H
//#define     GENDEFINE_H

#pragma once

#ifndef     GENDIF_H
#define     GENDIF_H



#define  SOLIOS_M

//Outlet Mark
#ifndef SOLIOS_M
	#define     IMAGE_X_SIZE1      1024  
	#define     IMAGE_Y_SIZE1      768   
#else
	#define     IMAGE_X_SIZE1      2448  
	#define     IMAGE_Y_SIZE1      1548// 1358 // IC M16 WIN 10: 1548, WIN XP,7 : 1558
#endif

//Inlet 
#ifndef SOLIOS_M
	#define     IMAGE_X_SIZE2      1024  
	#define     IMAGE_Y_SIZE2      768   
#else
	#define     IMAGE_X_SIZE2      2448  
	#define     IMAGE_Y_SIZE2      1548//1558//1548
#endif


//static const int IMAGE_X_SIZE1 = 1024;
//static const int IMAGE_Y_SIZE1 = 768;
//static const int IMAGE_X_SIZE1 = 1024;
//static const int IMAGE_Y_SIZE1 = 768;

//static const int IMAGE_X_SIZE2 = 1024;
//static const int IMAGE_Y_SIZE2 = 768;

static const int GRABBER_NONE = 0;
static const int GRABBER_ALPHA2 = 1;
static const int GRABBER_HARMONY = 2;
static const int GRABBER_METEOR2 = 3;
static const int GRABBER_SOLIOS = 4;


#define     IMAGE_X_SIZE3      1376
#define     IMAGE_Y_SIZE3      1032

#define     IMAGE_X_SIZE4      1376
#define     IMAGE_Y_SIZE4      1032


#define 	F_BLACK			RGB(0,0,0)
#define 	F_BLUE			RGB(0,0,128)
#define 	F_GREEN			RGB(0,128,0)
#define     F_CYAN			RGB(0,128,128)
#define 	F_RED			RGB(128,0,0)
#define     F_MAGENTA		RGB(128,0,128)
#define     F_BROWN			RGB(192,100,70)
#define     F_LIGHTBROWN	RGB(255,255,0)
#define 	F_LIGHTGRAY		RGB(192,192,192)
#define 	F_DARKGRAY		RGB(128,128,128)
#define     F_LIGHTBLUE     RGB(0,0,255)
#define 	F_LIGHTGREEN	RGB(0,255,0)
#define     F_LIGHTCYAN		RGB(0,255,255)
#define 	F_LIGHTRED		RGB(255,0,0)
#define     F_LIGHTMAGENTA	RGB(255,0,255)
#define 	F_YELLOW		RGB(255,255,0)
#define 	F_WHITE			RGB(255,255,255)
#define     F_SKY           RGB(5,254,251)
#define     F_ORANGE        RGB(244,151,123)

#define     F_TRACKER       RGB(20,240,240)
//////////////////////////////////////////////////////////////////////////
//Error Code Define
#define C_NOT 0
#define C_MARKGOOD                1 //red
#define C_MARKSCRATCH             2 //red
#define C_MARKBROKEN              3	//yellow
#define C_MARKCONTRAST            4	//yellow
#define C_MARKALIGN               5 //blue
#define	C_MARKPOS                 6 //green
#define	C_MARKXMARK               7 //green
#define	C_MARKOVERPRINT           8 //Yellow
#define C_NOMARK                  9 //LihgtMagenta
#define C_RUNMARKANGLE		      10
#define	C_MARKPOS_Y               11 //green
#define	C_MARKPOS_X               12 //green
#define C_EDGEALIGN               13 //LihgtMagenta 
#define C_MARKANGLE				  14

//Error Code Color Define
#define C_NOT_COLOR                 RGB(50,50,50)
#define C_MARKGOOD_COLOR              F_LIGHTGREEN //red
#define C_MARKCHIPROTATE_COLOR			F_RED	// red
#define C_MARKSCRATCH_COLOR           F_LIGHTRED //red
#define C_MARKBROKEN_COLOR            F_SKY//yellow
#define C_MARKCONTRAST_COLOR          F_SKY//yellow
#define C_MARKALIGN_COLOR             F_LIGHTRED //blue
#define	C_MARKXMARK_COLOR             F_YELLOW //green
#define	C_MARKPOS_COLOR               F_YELLOW //green
#define	C_MARKOVERPRINT_COLOR         F_YELLOW //green
#define C_NOMARK_COLOR                F_LIGHTMAGENTA
#define C_MARKANGLE_COLOR             F_YELLOW //green


// =========================================== //
// 070619 GOMAS ONLY COLOR
#define		GOMAS_RED			RGB(220,0,0)
#define		GOMAS_LIGHTRED		RGB(255,11,11)
#define		GOMAS_BLUE			RGB(0,64,128)
#define		GOMAS_LIGHTBLUE		RGB(0,128,255)
#define		GOMAS_LIGHTCYAN		RGB(218,231,252)
#define		GOMAS_PINK			RGB(255,0,128)
#define		GOMAS_LIGHTPINK		RGB(255,128,192)
#define		GOMAS_YELLOW		RGB(255,255,0)
#define		GOMAS_LIGHTYELLOW	RGB(255,255,128)
#define		GOMAS_GREEN			RGB(0,155,0)
#define		GOMAS_LIGHTGREEN	RGB(128,255,0)
#define		GOMAS_GRAY			RGB(40,40,40)
#define		GOMAS_LIGHTGRAY		RGB(238,238,238)
#define		GOMAS_WHITE			RGB(255,255,255)
#define		GOMAS_VIOLET		RGB(128,0,255)
#define		GOMAS_LIGHTVIOLET	RGB(214,172,255)
#define		GOMAS_ORANGE		RGB(255,128,0)
#define		GOMAS_LIGHTORANGE	RGB(255,147,38)

#define		GOMAS_MARKGOOD		RGB(128,255,0)
#define		GOMAS_MARKSCRATCH	RGB(0,128,128)
#define		GOMAS_MARKALIGN		RGB(255,0,128)
#define		GOMAS_MARKANGLE		RGB(255,128,0)
#define		GOMAS_MARKBROKEN	RGB(128,0,255)
#define		GOMAS_MARKPOS		RGB(255,255,128)
#define		GOMAS_MARKOVERPRINT	RGB(0,128,255)
#define		GOMAS_MARKCONTRAST	RGB(128,255,255)
#define		GOMAS_NOTCOLOR		RGB(40,40,40)
//////////////////////////////////////////////////////////////////////////

#define LIVEMODE		0
#define TESTMODE		1
#define TEACHMODE		2
#define CONTINUTESTMODE 3
#define OCRCHARSIZEMODE 4


#define MAXSHUTNUM 50
#define BALL_NO   40
#define MAX_PAC_NO   50

//end io map
#define ANGLE_PI 3.141526535
#define RAD 0.0174533
#define RADIAN		 57.29577951 //180.0 / 3.141592

#define NONDEMO		1
#define  STX  0x02
#define  ETX  0x03
#define _WINNT 1

#define MXCELLNO 30000

typedef struct
{
  float cx,cy;
  float Angle;
  float Slope;
}_LCPINFO;

typedef struct
{
	float Cali_X[4];
	float Cali_Y[4];
    bool  CaliType[4];
	float DotPitchX[4];
	float DotPitchY[4];
	float DotMinSize[4];
	float DotMaxSize[4];
}_CALIDATA;

typedef struct _box{
	int x1;     int y1;
	int x2;     int y2;
}box;

typedef struct _FPOINT{
	float x,y;
}FPOINT;

typedef struct _OBJINFO
{
	float cx[1000],cy[1000];
	int width[1000],height[1000];
	int Cnt;
}OBJINFO;

typedef struct      {
		short   x, y, dx, dy;
		short   cx, cy, len;
	}   FE_INFO;  // Feature Extraction Information



typedef struct      {
		short    no;
		FE_INFO  cell[MXCELLNO];  // Feature Extraction Information
	}   BOUNDARY_INFO;

typedef struct      {
        short     x[MXCELLNO];
        short     y[MXCELLNO];
        short     no;
}CHAIN_INFO;



//#define		InletImg(x,y)		InletImg[y*IN_IMAGE_X_SIZE+x]

#define PortA         0x300   //output
#define PortB         0x301		//input

#define ACK		             0x06 
#define NAK					 0x15

//Marking Object
#define INLET   1
#define MARK    0

#define PRE_ALIGN 0

#define PKG_MARGIN_DX   25
#define PKG_MARGIN_DY   25

#define REDUCTION	  0
#define NORMAL		  1
#define MAGNIFICATION 2

#define USER_ZOOM_IN  0
#define USER_ZOOM_OUT 1

#define ORIENTATION   0
#define OCR_NUMBER	10

typedef struct _IMG_INFO
{
	int		ImgSizeX;
	int		ImgSizeY;
	BYTE*	pImgData;
}IMG_INFO;

#endif

