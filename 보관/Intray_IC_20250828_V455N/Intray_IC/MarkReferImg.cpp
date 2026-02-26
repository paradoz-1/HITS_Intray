// MarkReferImg.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "MarkReferImg.h"
#include "MainFrm.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
float  MAGI = 1.0;    // 마킹 Teaching Image가 커서 작게 설정 
/////////////////////////////////////////////////////////////////////////////
// CMarkReferImg dialog
CMarkReferImg::CMarkReferImg(CWnd* pParent /*=NULL*/)
	: CDialog(CMarkReferImg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMarkReferImg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	WIDTH  =500;
	HEIGHT =500;
	m_pBitmapInfo1 =NULL;
	Img =new BYTE[WIDTH*HEIGHT];
	//m_hIcon = AfxGetApp()->LoadIcon(IDR_HIT_ICON);
}


void CMarkReferImg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMarkReferImg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMarkReferImg, CDialog)
	//{{AFX_MSG_MAP(CMarkReferImg)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMarkReferImg message handlers

void CMarkReferImg::OnPaint() 
{
	CPaintDC dc(this);
	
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
    
	CPen Pen;
	CPen *OldPen=NULL;
	int MaxVal =0, MinVal =10000;
	
	for(int i=0; i<MaxCharNum; i++)
	{
		if(i > 199)    continue; 

		if(bCharInsp[i])
		    Pen.CreatePen(PS_SOLID, 1 ,F_LIGHTGREEN);
		else    //비 검사 Character 표시 
			Pen.CreatePen(PS_SOLID, 4, F_LIGHTRED);

	    OldPen =dc.SelectObject(&Pen); 
		int x1,y1,x2,y2;
		x1 = CharBox[i].x1;
		y1 = CharBox[i].y1;
		x2 = CharBox[i].x2;
		y2 = CharBox[i].y2;
		dc.MoveTo((int)(x1*MAGI), (int)(y1*MAGI));
		dc.LineTo((int)(x2*MAGI), (int)(y1*MAGI));
		dc.LineTo((int)(x2*MAGI), (int)(y2*MAGI));
		dc.LineTo((int)(x1*MAGI), (int)(y2*MAGI));
		dc.LineTo((int)(x1*MAGI), (int)(y1*MAGI));
	    dc.SelectObject(OldPen);
	    Pen.DeleteObject();

		if(x1 < MinVal)    MinVal =x1;
		if(y1 < MinVal)    MinVal =y1;
	}

	//box RefimgWinbox;
	//RefimgWinbox.x1 =x1
	//ChangeWindow();

}
	

void CMarkReferImg::BitmapInitial()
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

BOOL CMarkReferImg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	BitmapInitial();
	int sx,sy,dx,dy;
	sx=Wconfig.MarkReferImgRect.left;
	sy=Wconfig.MarkReferImgRect.top;

	dx = Wconfig.MarkReferImgRect.right - Wconfig.MarkReferImgRect.left;
	dy = Wconfig.MarkReferImgRect.bottom- Wconfig.MarkReferImgRect.top;
	if((dx)<30) { sx=700;sy=700; dx=200; dy=200; }
	
	OrgPosRect.left=Wconfig.MarkReferImgRect.left;
	OrgPosRect.top=Wconfig.MarkReferImgRect.top;
	OrgPosRect.right=Wconfig.MarkReferImgRect.right;
	OrgPosRect.bottom=Wconfig.MarkReferImgRect.bottom;

	SetWindowPos(NULL,sx,sy,dx,dy,SWP_SHOWWINDOW);
	//SetIcon(m_hIcon, TRUE);			// Set big icon
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


CMarkReferImg::~CMarkReferImg()
{
//	AfxMessageBox("CMarkReferImg");
	delete[] m_pBitmapInfo1;
	m_pBitmapInfo1 =NULL;

	delete[] Img;
	Img =NULL;
}


void CMarkReferImg::ReBuildMarkReferImg(box b,BYTE* ReferTempImg)
{
/*	delete[] Img;
	Img=NULL;
	delete[] m_pBitmapInfo1;
	m_pBitmapInfo1=NULL;
	WIDTH=b.x2-b.x1;
	HEIGHT=b.y2-b.y1;
	//Img=new BYTE[WIDTH*HEIGHT];
	
	BitmapInitial();
*/
    //return;
	//b.x1-=4; b.y1-=4;
	//b.x2+=4; b.y2+=4;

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
			if(i>=IMAGE_X_SIZE1 || j>=IMAGE_Y_SIZE1)    continue;
			if(n < 0 || m < 0)    continue;   

			Img[m +n*WIDTH] =ReferTempImg[i +j*IMAGE_X_SIZE1];

		}
	}
	
	//MO (Mark Image save)
	CResultValue MaekImage;
	MaekImage.SetOutMarkImg(b,Img);
	//

	for(int i=0; i<200; i++)
	{
	    bCharInsp[i] =true;
	    theApp.MarkPkg.bCharInsp[i] =true;
	}

    BitmapInitial();
	
	Invalidate(TRUE);

}


BOOL CMarkReferImg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if(GetKeyState(VK_MENU) < 0)
	{
		if(pMsg->wParam == VK_F4)    return TRUE;
	}

	if((pMsg->wParam == VK_ESCAPE) || (pMsg->wParam == VK_RETURN))    return true;

	return CDialog::PreTranslateMessage(pMsg);
}



void CMarkReferImg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	for(int i=0; i<MaxCharNum; i++)
	{
   		if(i > 199)    continue; 

		CRect r;
		r.left   = (LONG)(CharBox[i].x1*MAGI);
        r.top    = (LONG)(CharBox[i].y1*MAGI);
		r.right  = (LONG)(CharBox[i].x2*MAGI);
		r.bottom = (LONG)(CharBox[i].y2*MAGI);
		
		if(PtInRect(r, point))
		{
		  bCharInsp[i] = !bCharInsp[i];
		  theApp.MarkPkg.bCharInsp[i] =bCharInsp[i];
		  
		  Invalidate(false);
		}
	}

	CDialog::OnLButtonDown(nFlags, point);
	
}



void CMarkReferImg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	// TODO: Add your message handler code here
	CRect rect;
	GetWindowRect(rect);

	Wconfig.MarkReferImgRect.left = rect.left;
	Wconfig.MarkReferImgRect.top = rect.top;
	Wconfig.MarkReferImgRect.right = rect.right;
	Wconfig.MarkReferImgRect.bottom = rect.bottom;
}


void CMarkReferImg::ChangeWindow(box b)
{
	int dx =0, dy =0;
	int sx, sy;
	sx =Wconfig.MarkReferImgRect.left;
	sy =Wconfig.MarkReferImgRect.top;
	dx =b.x2 -b.x1; 
	dy =b.y2 -b.y1;
	if(dx <= 0)    dx =100;
	if(dx >= IMAGE_X_SIZE1)    dx =100;
	if(dy <= 0)    dy =100;
	if(dy >= IMAGE_Y_SIZE1)    dy =100;

	SetWindowPos(NULL, sx, sy, dx, dy, SWP_SHOWWINDOW);

}
