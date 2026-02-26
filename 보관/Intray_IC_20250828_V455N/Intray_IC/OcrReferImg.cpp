// OcrReferImg.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "OcrReferImg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// COcrReferImg dialog

COcrReferImg::COcrReferImg(CWnd* pParent /*=NULL*/)
	: CDialog(COcrReferImg::IDD, pParent)
{
	//{{AFX_DATA_INIT(COcrReferImg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	WIDTH  = 500;
	HEIGHT = 500;
	m_pBitmapInfo1 = NULL;
	Img =new BYTE[WIDTH*HEIGHT];
	MAGI = 1.0f;
}


void COcrReferImg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COcrReferImg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(COcrReferImg, CDialog)
	//{{AFX_MSG_MAP(COcrReferImg)
	ON_WM_PAINT()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// COcrReferImg message handlers

void COcrReferImg::BitmapInitial()
{
	DWORD         dwBitmapInfoSize;
	DWORD         dwLoopI;
	UINT16       *pun16PalColorIndex;

	// Create bitmap info structure for a full frame image
	dwBitmapInfoSize = sizeof(BITMAPINFO) + 255 * sizeof(UINT16);
	m_pBitmapInfo1      = (BITMAPINFO *)new BYTE[dwBitmapInfoSize];

	m_pBitmapInfo1->bmiHeader.biSize          = sizeof(BITMAPINFOHEADER);
	m_pBitmapInfo1->bmiHeader.biPlanes        = 1;
	m_pBitmapInfo1->bmiHeader.biBitCount      = 8;
	m_pBitmapInfo1->bmiHeader.biCompression   = BI_RGB;
	m_pBitmapInfo1->bmiHeader.biXPelsPerMeter = 0;
	m_pBitmapInfo1->bmiHeader.biYPelsPerMeter = 0;
	m_pBitmapInfo1->bmiHeader.biClrUsed       = 0;
	m_pBitmapInfo1->bmiHeader.biClrImportant  = 0;

	pun16PalColorIndex = (UINT16*)&m_pBitmapInfo1->bmiColors[0];
	for (dwLoopI = 0 ; dwLoopI < 256 ; dwLoopI++)
    {
		pun16PalColorIndex[dwLoopI] = (UINT16)dwLoopI;
    }

	m_pBitmapInfo1->bmiHeader.biWidth     = WIDTH;
	m_pBitmapInfo1->bmiHeader.biHeight    = -(INT32)HEIGHT;
	m_pBitmapInfo1->bmiHeader.biSizeImage = WIDTH * HEIGHT;
	//UpdateAllViews(NULL, 1);
}


COcrReferImg::~COcrReferImg()
{
//	AfxMessageBox("COcrReferImg");
	if( m_pBitmapInfo1 )
		delete[] (BYTE*)m_pBitmapInfo1;
	m_pBitmapInfo1 =NULL;

	delete[] Img;
	Img =NULL;
}

void COcrReferImg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	CPalette   *pOldPal =NULL;

	if(pFrame1->bABoard)
	{
		pOldPal =dc.SelectPalette(pFrame1->Board.GetPalette(), FALSE);		
	}
	else
	{
		pOldPal =dc.SelectPalette(pFrame1->MBoard.GetPalette(), FALSE);
	}

	dc.RealizePalette();
	dc.SetStretchBltMode(COLORONCOLOR);
	StretchDIBits(dc.GetSafeHdc(), 0, 0,(int)(WIDTH*MAGI),(int)(HEIGHT*MAGI), 0,0, WIDTH
					,HEIGHT,Img,m_pBitmapInfo1, DIB_PAL_COLORS,SRCCOPY);
	dc.SelectPalette(pOldPal, FALSE);
    
	
	// Do not call CDialog::OnPaint() for painting messages
}

void COcrReferImg::ChangeWindow(box b)
{
	int dx =0, dy =0;
	int sx, sy;
	sx =Wconfig.OcrReferImgRect.left;
	sy =Wconfig.OcrReferImgRect.top;
	dx =b.x2 -b.x1; 
	dy =b.y2 -b.y1;
	if(dx <= 0)    dx =100;
	if(dx >= IMAGE_X_SIZE2)    dx =100;
	if(dy <= 0)    dy =100;
	if(dy >= IMAGE_Y_SIZE2)    dy =100;

	SetWindowPos(NULL, sx, sy, dx, dy, SWP_SHOWWINDOW);

}

void COcrReferImg::ReBuildMarkReferImg(box b,BYTE* ReferTempImg)
{

    MAGI=ScrScale;
    WIDTH  =b.x2 -b.x1; 
	HEIGHT =b.y2 -b.y1;
	
	if(WIDTH  <= 0 || WIDTH > IMAGE_X_SIZE1) 
	{
		ErrMessage("Invalid Refer Img SizeX", 0);    return;   
	}
	if(HEIGHT <= 0 || HEIGHT > IMAGE_Y_SIZE1)   
	{
		ErrMessage("Invalid Refer Img SizeY", 0);    return;    
	}

	if(Img != NULL)
	{
		delete[] Img;
	    Img =NULL;
	}

	Img =new BYTE[WIDTH *HEIGHT];
	memset(Img, 0, WIDTH *HEIGHT);
	
	for(int i=b.x1,m=0; i<b.x2; i++,m++)
	{
		for(int j=b.y1,n=0; j<b.y2; j++,n++)
		{
			if(i<=0 || j<=0)    continue;
			if(i>=IMAGE_X_SIZE2 || j>=IMAGE_Y_SIZE2)    continue;
			if(n < 0 || m < 0)    continue;   

			Img[m +n*WIDTH] =ReferTempImg[i +j*IMAGE_X_SIZE2];

		}
	}	

    BitmapInitial();	
	Invalidate(TRUE);

}

BOOL COcrReferImg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	BitmapInitial();
	int sx,sy,dx,dy;
	sx=Wconfig.OcrReferImgRect.left;
	sy=Wconfig.OcrReferImgRect.top;

//	(694,37,921,217)
	dx = Wconfig.OcrReferImgRect.right - Wconfig.OcrReferImgRect.left;
	dy = Wconfig.OcrReferImgRect.bottom- Wconfig.OcrReferImgRect.top;
	if((dx)<30) { sx=700;sy=700; dx=200; dy=200; }
	
	OrgPosRect.left=Wconfig.OcrReferImgRect.left;
	OrgPosRect.top=Wconfig.OcrReferImgRect.top;
	OrgPosRect.right=Wconfig.OcrReferImgRect.right;
	OrgPosRect.bottom=Wconfig.OcrReferImgRect.bottom;

	SetWindowPos(NULL,sx,sy,dx,dy,SWP_SHOWWINDOW);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void COcrReferImg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	// TODO: Add your message handler code here
	CRect rect;
	GetWindowRect(rect);

	Wconfig.OcrReferImgRect.left = rect.left;
	Wconfig.OcrReferImgRect.top = rect.top;
	Wconfig.OcrReferImgRect.right = rect.right;
	Wconfig.OcrReferImgRect.bottom = rect.bottom;
	
}
