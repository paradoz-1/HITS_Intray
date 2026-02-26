//dib.cpp : implementation of the CDib class
//
//implement CDib & CImg class

#include "stdafx.h"
#include "dib.h"
#include "malloc.h"
#include "math.h"
//#include <multicam.h>
//#include "domino.h"
#include "easy.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDib

IMPLEMENT_SERIAL(CDib, CObject, 0 /* schema number*/ )

//////////////////////////////////////////////////////////////////
CDib::CDib()
{
	m_dwLength		= 0L;
	m_nImgSizeX		= 0;
	m_nImgSizeY		= 0;
	m_nScrnSizeX	= 0;
	m_nScrnSizeY	= 0;

	m_pData			= NULL;
	m_pImgBuf		= NULL;
	m_pBitmapInfo	= NULL;
	m_pPalette		= NULL;
	m_bValid		= FALSE;
	
	m_nSrcSx		= 0;
	m_nSrcSy		= 0;
	m_nDestSx		= 0;
	m_nDestSy		= 0;

	BitmapInitial();
	CreateDisplayPalette();

//	BITMAPFILEHEADER bmpHeader;
//	temprt = NULL;
}

//NULL Dib generation
CDib::CDib(BYTE *pBuf, CSize szDib)
{
	m_pBitmapInfo	= NULL;
	m_pPalette		= NULL;
	m_nScrnSizeX	= 0;
	m_nScrnSizeY	= 0;

	m_dwColors		= 256L;
	m_nImgSizeX		= szDib.cx;
	m_nImgSizeY		= szDib.cy;

	m_nSrcSx		= 0;
	m_nSrcSy		= 0;
	m_nDestSx		= 0;
	m_nDestSy		= 0;
	
	//allocate new dib space
	m_dwLength = (DWORD)(m_nImgSizeX * m_nImgSizeY) + m_dwColors * sizeof(RGBQUAD) + 
		sizeof(BITMAPINFOHEADER) + sizeof(BITMAPFILEHEADER);
	// allocate memory for the data (DWORD aligned)

	m_pData = (BYTE*)new BYTE[m_dwLength];

	if (m_pData == NULL) 
	{
		TRACE("Out of memory for DIB bits");
		return;
	}

	SetBits(pBuf);

	// fill in the file header info
	BITMAPFILEHEADER* pBMFH = GetBMFHAddress();
	pBMFH->bfType=0x4d42;
	pBMFH->bfSize = m_dwLength;
	pBMFH->bfReserved1 = 0;
	pBMFH->bfReserved2 = 0;
	pBMFH->bfOffBits = m_dwColors * sizeof(RGBQUAD)	+ sizeof(BITMAPINFOHEADER) + sizeof(BITMAPFILEHEADER);

	///////////////////////////////////////////////////////
	// fill in the header info
	BITMAPINFOHEADER* pBMIH = GetBMIHAddress();
	pBMIH->biSize = sizeof(BITMAPINFOHEADER);
	pBMIH->biWidth = m_nImgSizeX;
	pBMIH->biHeight = -m_nImgSizeY;
//	pBMIH->biHeight = m_nImgSizeY;
	pBMIH->biPlanes = 1;
	pBMIH->biBitCount = 8;
	pBMIH->biCompression = BI_RGB;
	pBMIH->biSizeImage = m_nImgSizeX * m_nImgSizeY;
	pBMIH->biXPelsPerMeter = 0;
	pBMIH->biYPelsPerMeter = 0;
	pBMIH->biClrUsed = m_dwColors;
	pBMIH->biClrImportant = 0;
	// create an color table (256 gray scale)
	RGBQUAD *prgb = GetColorTableAddress();
	for (int i = 0; i < (int)m_dwColors; i++) 
	{
		prgb->rgbBlue=prgb->rgbGreen=prgb->rgbRed=(BYTE)i;
		prgb->rgbReserved = 0;
		prgb++;
	}
	m_bValid=TRUE;
}

CDib::CDib(CSize szDib)
{
	m_pBitmapInfo	= NULL;
	m_pPalette		= NULL;
	m_nScrnSizeX	= 0;
	m_nScrnSizeY	= 0;

	m_dwColors		= 256L;
	m_nImgSizeX		= szDib.cx;
	m_nImgSizeY		= szDib.cy;

	m_nSrcSx		= 0;
	m_nSrcSy		= 0;
	m_nDestSx		= 0;
	m_nDestSy		= 0;
	
	//allocate new dib space
	m_dwLength = (DWORD)(m_nImgSizeX * m_nImgSizeY) + m_dwColors * sizeof(RGBQUAD) + 
		sizeof(BITMAPINFOHEADER) + sizeof(BITMAPFILEHEADER);
	// allocate memory for the data (DWORD aligned)

	BYTE* pBuf = new BYTE[m_nImgSizeX*m_nImgSizeY];
	memset(pBuf, 0x00, m_nImgSizeX*m_nImgSizeY);

	m_pData = (BYTE*)new BYTE[m_dwLength];

	if (m_pData == NULL) 
	{
		TRACE("Out of memory for DIB bits");
		return;
	}

	SetBits(pBuf);

	// fill in the file header info
	BITMAPFILEHEADER* pBMFH = GetBMFHAddress();
	pBMFH->bfType=0x4d42;
	pBMFH->bfSize = m_dwLength;
	pBMFH->bfReserved1 = 0;
	pBMFH->bfReserved2 = 0;
	pBMFH->bfOffBits = m_dwColors * sizeof(RGBQUAD)	+ sizeof(BITMAPINFOHEADER) + sizeof(BITMAPFILEHEADER);

	///////////////////////////////////////////////////////
	// fill in the header info
	BITMAPINFOHEADER* pBMIH = GetBMIHAddress();
	pBMIH->biSize = sizeof(BITMAPINFOHEADER);
	pBMIH->biWidth = m_nImgSizeX;
	pBMIH->biHeight = -m_nImgSizeY;
//	pBMIH->biHeight = m_nImgSizeY;
	pBMIH->biPlanes = 1;
	pBMIH->biBitCount = 8;
	pBMIH->biCompression = BI_RGB;
	pBMIH->biSizeImage = m_nImgSizeX * m_nImgSizeY;
	pBMIH->biXPelsPerMeter = 0;
	pBMIH->biYPelsPerMeter = 0;
	pBMIH->biClrUsed = m_dwColors;
	pBMIH->biClrImportant = 0;
	// create an color table (256 gray scale)
	RGBQUAD *prgb = GetColorTableAddress();
	for (int i = 0; i < (int)m_dwColors; i++) 
	{
		prgb->rgbBlue=prgb->rgbGreen=prgb->rgbRed=(BYTE)i;
		prgb->rgbReserved = 0;
		prgb++;
	}
	m_bValid=TRUE;

	if(pBuf != NULL)    delete[] pBuf;
	pBuf =NULL;    
	
}

CDib::CDib(BYTE *pBuf, int nImgSizeX, int nImgSizeY, int nScrnSizeX, int nScrnSizeY)
{
	m_nImgSizeX		= nImgSizeX;
	m_nImgSizeY		= nImgSizeY;
	m_nScrnSizeX	= nScrnSizeX;
	m_nScrnSizeY	= nScrnSizeY;
	m_pImgBuf		= pBuf;
	m_pData			= NULL;
	m_pBitmapInfo	= NULL;
	m_pPalette		= NULL;
	m_bValid		= TRUE;

	m_nSrcSx		= 0;
	m_nSrcSy		= 0;
	m_nDestSx		= 0;
	m_nDestSy		= 0;
	
	BitmapInitial();
	CreateDisplayPalette();
}


///////////////////////////////////////////////////////////////////
CDib::~CDib()
{
//	AfxMessageBox("CDib");
	// free the memory
	if(m_pData != NULL)
	{
		delete[] m_pData;
		m_pData = NULL;
	}

	if (m_pBitmapInfo != NULL)
	{
		delete m_pBitmapInfo;
		m_pBitmapInfo = NULL;
	}

	if (m_pPalette != NULL)
	{
		delete m_pPalette;
		m_pPalette = NULL;
	}

}

/////////////////////////////////////////////////////////////////////
void CDib::Serialize(CArchive& ar)
{

	BITMAPINFOHEADER* pBitmapInfo = GetBMIHAddress();

	ar.Flush();

	if(ar.IsStoring()) {
		if(pBitmapInfo->biHeight<0)								// CDib 오류로 인한.. Code... ㅡ.ㅡ;;;
			pBitmapInfo->biHeight = -pBitmapInfo->biHeight;
		pBitmapInfo->biWidth = m_nImgSizeX;
		pBitmapInfo->biSizeImage = m_nImgSizeX * m_nImgSizeY;

		Write(ar);
	}
	else {
		Read(ar);
	}
}



////////////////////////////////////////////////////////////////////////
BOOL CDib::Read(CArchive& ar)
{
	m_dwLength = (DWORD)ar.GetFile()->GetLength();

	////////////////////////////////////////////////////
	// delete any existing stuff
	if (m_pData != NULL)
	{
		delete[] m_pData;
		m_pData = NULL;
	}
	// allocate memory for the data (DWORD aligned)
	m_pData = (BYTE *) new BYTE[m_dwLength];
	
	if (!m_pData) 
	{
		TRACE("Out of memory for DIB bits");
		return FALSE;
	}

	//Read the data from file
	DWORD dwCount = ar.GetFile()->Read(m_pData,m_dwLength);
	if(dwCount != m_dwLength) 
	{
		AfxMessageBox("Read error");
		return FALSE;
	}

	BITMAPFILEHEADER *pBMFH = GetBMFHAddress();
	BITMAPINFOHEADER *pBMIH = GetBMIHAddress();

	if(pBMFH->bfType != 0x4d42)
	{
		AfxMessageBox("Invalid bitmap file");
		return FALSE;
	}
	m_dwColors=GetColors();
	m_nImgSizeX=(int)pBMIH->biWidth;
	m_nImgSizeY=(int)pBMIH->biHeight;

	m_bValid = TRUE;

	return TRUE;			  
}

////////////////////////////////////////////////////////////////////////
BOOL CDib::Write(CArchive& ar)
{
	ar.GetFile()->Write(m_pData, m_dwLength);
	return TRUE;
}

////////////////////////////////////////////////////////////////////////
CSize CDib::GetSize()
{
	return CSize(m_nImgSizeX,m_nImgSizeY);
}

// Dib에서 버퍼로 복사하기 위한 함수.
BYTE* CDib::GetData()
{
	return GetDataAddress();
}

// Dib에서 버퍼로 보낸다.   // 체크요
void CDib::GetBits(BYTE* pBuf)
{
	BYTE* pBits = GetDataAddress();
	DWORD nSize = m_nImgSizeX*m_nImgSizeY;
	DWORD nTab1, nTab2;
	int i, j;

	for (i=0; i<m_nImgSizeY; i++) 
	{
		nTab1 = i*m_nImgSizeX;
		nTab2 = (m_nImgSizeY-i-1)*m_nImgSizeX;
		for (j=0; j<m_nImgSizeX; j++) 
		{
			if((nTab2 + j) < (UINT)(m_nImgSizeX*m_nImgSizeY))
				pBuf[nTab2 + j] = pBits[nTab1 + j];
		}
	}
}

// 버퍼를 Dib에 셋한다.
void CDib::SetBits(BYTE* pBuf)
{
	BYTE *pBits = GetDataAddress();
	DWORD nSize = m_nImgSizeX*m_nImgSizeY;
	DWORD nTab1, nTab2;
	int i, j;

	for (i=0; i<m_nImgSizeY; i++) 
	{
		nTab1 = i*m_nImgSizeX;
		nTab2 = (m_nImgSizeY-i-1)*m_nImgSizeX;
		for (j=0; j<m_nImgSizeX; j++) 
		{
			pBits[nTab1 + j] = pBuf[nTab2 + j];
		}
	}
}


DWORD CDib::GetColors()
{
	int bits;
	BITMAPINFOHEADER *pBMIH = GetBMIHAddress();

	if(pBMIH->biClrUsed!=0) return pBMIH->biClrUsed;
	bits=pBMIH->biBitCount;

	switch(bits) 
	{
		case 1 : 
			return 2L;
			break;
		case 4 : 
			return 16L;
			break;
		case 8 : 
			return 256L;
			break;
		default : 
			return 0L;
			break;
	}
}

void CDib::BitmapInitial()
{
  // ------------------------------------------------------------------------
  // Domino: Initialize Bitmap Info Header
 // ------------------------------------------------------------------------
    DWORD         dwBitmapInfoSize;
	DWORD         dwLoopI;
	unsigned short        *pun16PalColorIndex;

	// Create bitmap info structure for a full frame image
	dwBitmapInfoSize = sizeof(BITMAPINFO) + 255 * sizeof(UINT16);
	m_pBitmapInfo      = (BITMAPINFO *)new BYTE[dwBitmapInfoSize];

	m_pBitmapInfo->bmiHeader.biSize          = sizeof(BITMAPINFOHEADER);
	m_pBitmapInfo->bmiHeader.biPlanes        = 1;
	m_pBitmapInfo->bmiHeader.biBitCount      = 8;
	m_pBitmapInfo->bmiHeader.biCompression   = BI_RGB;
	m_pBitmapInfo->bmiHeader.biXPelsPerMeter = 0;
	m_pBitmapInfo->bmiHeader.biYPelsPerMeter = 0;
	m_pBitmapInfo->bmiHeader.biClrUsed       = 0;
	m_pBitmapInfo->bmiHeader.biClrImportant  = 0;

	pun16PalColorIndex = (UINT16*)&m_pBitmapInfo->bmiColors[0];

	for (dwLoopI = 0 ; dwLoopI < 256 ; dwLoopI++)
    {
		pun16PalColorIndex[dwLoopI] = (UINT16)dwLoopI;
    }
	m_pBitmapInfo->bmiHeader.biWidth     = m_nImgSizeX;
	m_pBitmapInfo->bmiHeader.biHeight    = -m_nImgSizeY;
	m_pBitmapInfo->bmiHeader.biSizeImage = m_nImgSizeX * m_nImgSizeY;  
}

void CDib::CreateDisplayPalette()
{
	unsigned int      un32LoopI;
	PLOGPALETTE pLogPalette;
    CPalette* pGreyPalette = new CPalette();
	pLogPalette = (PLOGPALETTE)new BYTE[sizeof(LOGPALETTE) + 256 * sizeof(PALETTEENTRY)];

	pLogPalette->palNumEntries = 256;
	pLogPalette->palVersion = 0x300;		// version number defined by Windows (must be 0x300)

	for (un32LoopI = 0 ; un32LoopI < 256 ; un32LoopI++)
	{
		pLogPalette->palPalEntry[un32LoopI].peRed   = (BYTE)un32LoopI;
		pLogPalette->palPalEntry[un32LoopI].peGreen = (BYTE)un32LoopI;
		pLogPalette->palPalEntry[un32LoopI].peBlue  = (BYTE)un32LoopI;
		pLogPalette->palPalEntry[un32LoopI].peFlags = NULL;
	}

	pGreyPalette->CreatePalette(pLogPalette);
	SetPalette(pGreyPalette);

	delete (BYTE*)pLogPalette;
}


CPalette* CDib::SetPalette(CPalette* pPalette)
{
	// CG: This function was added by the Palette Support component
	// Call this function when the palette changes.  It will
	// realize the palette in the foreground to cause the screen
	// to repaint correctly.  All calls to CDC::SelectPalette in
	// painting code should select palettes in the background.
	CPalette* pOldPalette =m_pPalette;
	m_pPalette =pPalette;
//	QueryNewPalette();

	return pOldPalette;
}

BOOL CDib::QueryNewPalette()
{
	// CG: This function was added by the Palette Support component

/*	if (m_pPalette == NULL)
		return FALSE;
	// BLOCK
	{
		CClientDC dc(this);
		CPalette* pOldPalette = dc.SelectPalette(m_pPalette,
			GetCurrentMessage()->message == WM_PALETTECHANGED);
		UINT nChanged = dc.RealizePalette();
		dc.SelectPalette(pOldPalette, TRUE);

		if (nChanged == 0)
			return FALSE;
	}
//	Invalidate(); */
	return TRUE;
}

CPalette* CDib::GetPalette()
{
  // ------------------------------------------------------------------------
  // Domino : Return the palette pointer 
  // ------------------------------------------------------------------------
  return m_pPalette;
}

////////////////////////////////////////////////////////////////////////
BOOL CDib::Display(CDC *pDC)
{
	return BMPDisplay(pDC, 1.0f, CPoint(0,0));
}

BOOL CDib::Display(CDC *pDC,double s)
{
	return BMPDisplay(pDC, s, CPoint(0,0));
}

BOOL CDib::Display(CDC *pDC, CPoint point)
{
	return BMPDisplay(pDC, 1.0f, point);
}

BOOL CDib::Display(CDC *pDC, double s, CPoint point)
{
	return BMPDisplay(pDC, s, point);
}

BOOL CDib::BMPDisplay(CDC *pDC, double s, CPoint point)//CPoint origin(0,0),CSize size(m_nImgSizeX,m_nImgSizeY))
{

    CPalette   *pOldPal;
    pOldPal = pDC->SelectPalette(GetPalette(), FALSE);
	pDC->RealizePalette();
	pDC->SetStretchBltMode(COLORONCOLOR);

	int nWidth = (int)((double)m_nScrnSizeX * s);
	int nDepth = (int)((double)m_nScrnSizeY * s);

    ::StretchDIBits(
		pDC->GetSafeHdc(), 
		m_nDestSx,		m_nDestSy,
		m_nScrnSizeX,	m_nScrnSizeY, 
		m_nSrcSx, 		m_nSrcSy, /*m_nImgSizeY,*/
		m_nImgSizeX,	m_nImgSizeY, 
		m_pImgBuf, 
		m_pBitmapInfo, 
		DIB_PAL_COLORS,
		SRCCOPY);

	pDC->SelectPalette(pOldPal, FALSE);

	return TRUE;
}

BOOL CDib::BMPDisplay2(CDC *pDC,BYTE *p_mImg, int sx,int sy,int dx,int dy)
{

    CPalette   *pOldPal;
    pOldPal = pDC->SelectPalette(GetPalette(), FALSE);
	pDC->RealizePalette();
	pDC->SetStretchBltMode(COLORONCOLOR);

//	int nWidth = (int)((double)m_nScrnSizeX * s);
//	int nDepth = (int)((double)m_nScrnSizeY * s);

    ::StretchDIBits(
		pDC->GetSafeHdc(), 
		0,0,//m_nDestSx,		m_nDestSy,
		sx,	sy, 
		0,0,//m_nSrcSx, 		m_nSrcSy, /*m_nImgSizeY,*/
		dx,dy,//m_nImgSizeX,	m_nImgSizeY, 
		p_mImg, 
		m_pBitmapInfo, 
		DIB_PAL_COLORS,
		SRCCOPY);

	pDC->SelectPalette(pOldPal, FALSE);

	return TRUE;
}

BOOL CDib::BMPDisplay2(CClientDC &dc,BYTE *p_mImg, int sx,int sy,int dx,int dy)
{
	

    CPalette   *pOldPal;
    pOldPal = dc.SelectPalette(GetPalette(), FALSE);
	dc.RealizePalette();
	dc.SetStretchBltMode(COLORONCOLOR);

//	int nWidth = (int)((double)m_nScrnSizeX * s);
//	int nDepth = (int)((double)m_nScrnSizeY * s);

/*    ::StretchDIBits(
		dc.GetSafeHdc(), 
		0,0,//m_nDestSx,		m_nDestSy,
		sx,	sy, 
		0,0,//m_nSrcSx, 		m_nSrcSy,
		dx,dy,//m_nImgSizeX,	m_nImgSizeY, 
		p_mImg, 
		m_pBitmapInfo, 
		DIB_PAL_COLORS,
		SRCCOPY);*/

	dc.SelectPalette(pOldPal, FALSE);

	return TRUE;
}

void CDib::SetDrawingPosition(int nDestSx, int nDestSy, int nSrcSx, int nSrcSy)
{
	m_nDestSx	= nDestSx;
	m_nDestSy	= nDestSy;
	m_nSrcSx	= nSrcSx;
	m_nSrcSy    = nSrcSy;
}


