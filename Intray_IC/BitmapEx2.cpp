// BitmapEx.cpp: implementation of the CBitmapEx class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "BitmapEx2.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
#define IS_WIN30_DIB(lpbi)  ((*(LPDWORD)(lpbi)) == sizeof(BITMAPINFOHEADER))
/*#define WIDTHBYTES(bits)   ( ( ( (bits) + 31 ) >> 5 ) << 2 )*/
#define WIDTHBYTES(bits)    ( ( (bits) + 31 ) >> 3 )

DWORD WINAPI DIBWidth(LPSTR lpDIB)
{
	LPBITMAPINFOHEADER lpbmi;  // pointer to a Win 3.0-style DIB
	LPBITMAPCOREHEADER lpbmc;  // pointer to an other-style DIB

	/* point to the header (whether Win 3.0 and old) */

	lpbmi = (LPBITMAPINFOHEADER)lpDIB;
	lpbmc = (LPBITMAPCOREHEADER)lpDIB;

	/* return the DIB width if it is a Win 3.0 DIB */
	if (IS_WIN30_DIB(lpDIB))
		return lpbmi->biWidth;
	else  /* it is an other-style DIB, so return its width */
		return (DWORD)lpbmc->bcWidth;
}


DWORD WINAPI DIBHeight(LPSTR lpDIB)
{
	LPBITMAPINFOHEADER lpbmi;  // pointer to a Win 3.0-style DIB
	LPBITMAPCOREHEADER lpbmc;  // pointer to an other-style DIB

	/* point to the header (whether old or Win 3.0 */

	lpbmi = (LPBITMAPINFOHEADER)lpDIB;
	lpbmc = (LPBITMAPCOREHEADER)lpDIB;

	/* return the DIB height if it is a Win 3.0 DIB */
	if (IS_WIN30_DIB(lpDIB))
		return lpbmi->biHeight;
	else  /* it is an other-style DIB, so return its height */
		return (DWORD)lpbmc->bcHeight;
}

WORD WINAPI DIBNumColors(LPSTR lpbi)
{
	WORD wBitCount;  // DIB bit count

	/*  If this is a Windows-style DIB, the number of colors in the
	 *  color table can be less than the number of bits per pixel
	 *  allows for (i.e. lpbi->biClrUsed can be set to some value).
	 *  If this is the case, return the appropriate value.
	 */

	if (IS_WIN30_DIB(lpbi))
	{
		DWORD dwClrUsed;

		dwClrUsed = ((LPBITMAPINFOHEADER)lpbi)->biClrUsed;
		if (dwClrUsed != 0)
			return (WORD)dwClrUsed;
	}

	/*  Calculate the number of colors in the color table based on
	 *  the number of bits per pixel for the DIB.
	 */
	if (IS_WIN30_DIB(lpbi))
		wBitCount = ((LPBITMAPINFOHEADER)lpbi)->biBitCount;
	else
		wBitCount = ((LPBITMAPCOREHEADER)lpbi)->bcBitCount;

	/* return number of colors based on bits per pixel */
	switch (wBitCount)
	{
		case 1:
			return 2;

		case 4:
			return 16;

		case 8:
			return 256;

		default:
			return 0;
	}
}


WORD WINAPI PaletteSize(LPSTR lpbi)
{
   /* calculate the size required by the palette */
   if (IS_WIN30_DIB (lpbi))
	  return (WORD)(::DIBNumColors(lpbi) * sizeof(RGBQUAD));
   else
	  return (WORD)(::DIBNumColors(lpbi) * sizeof(RGBTRIPLE));
}

LPSTR WINAPI FindDIBBits(LPSTR lpbi)
{
	return (lpbi + *(LPDWORD)lpbi + ::PaletteSize(lpbi));
}

int CBitmapEx2::GetWidth()
{
	if(this->operator HBITMAP()==NULL)
		return 0;

	BITMAP bm;
	GetBitmap(&bm);
	return (bm.bmWidth);
}

int CBitmapEx2::GetHeight()
{
	if(this->operator HBITMAP()==NULL)
		return 0;

	BITMAP bm;
	GetBitmap(&bm);
	return (bm.bmHeight);
}

CBitmapEx2::CBitmapEx2()
{

}

CBitmapEx2::~CBitmapEx2()
{
//	AfxMessageBox("CBitmapEx2");
	if((HBITMAP)this)
	{
		Detach();
	}
}

CBitmap& CBitmapEx2::operator =(CBitmap &bitmap)
{
	BITMAP bm;
	bitmap.GetBitmap(&bm);
	
	DWORD dwCount = ( bm.bmWidth * bm.bmHeight * bm.bmBitsPixel ) >> 3;
	
	BYTE* pBits = (BYTE*)malloc(sizeof(unsigned char) * dwCount + 1);

	bitmap.GetBitmapBits(dwCount,pBits);

	if(this->operator HBITMAP())
		this->Detach();
		
	this->CreateBitmapIndirect(&bm);
	this->SetBitmapBits(dwCount,pBits);
	
	free(pBits);

	return *this;
}

void CBitmapEx2::GetBitmapRgn(CRect &rect)
{
	BITMAP bm;
	this->GetBitmap(&bm);
	CRect rect2(0,0,bm.bmWidth,bm.bmHeight);
	rect = rect2;
}


BOOL CBitmapEx2::Draw2(CRect& rect,CDC *pDC)
{
	CDC memDC;

	if(this->operator HBITMAP() == NULL || pDC == NULL)
		return FALSE;

	memDC.CreateCompatibleDC(pDC);
	CBitmap* pOld = memDC.SelectObject(this);
	
	pDC->BitBlt(rect.left,rect.top,rect.Width(),rect.Height(),
		&memDC,0,0,SRCCOPY);
	
	memDC.SelectObject(pOld);
	
	memDC.DeleteDC();

	return TRUE;
}

BOOL CBitmapEx2::Draw2(CPoint& point,CDC *pDC)
{
	CRect rect;
	GetBitmapRgn(rect);
	rect.OffsetRect(point);
	return this->Draw(rect,pDC);
}


BOOL CBitmapEx2::Draw(CRect &rect, CDC *pDC, BOOL bTrans)
{
	if(pDC == NULL || this->operator HBITMAP()==NULL)
		return FALSE;

	if(bTrans == FALSE)
	{
		return Draw2(rect,pDC);
	}

	COLORREF bk_color = pDC->GetBkColor();
	DrawTransparentBitmap(pDC->GetSafeHdc(),this->operator HBITMAP(),rect,bk_color);
	
	return TRUE;
}

void CBitmapEx2::DrawBitmap(CDC* pDC, int x, int y, int nWidth, int nHeight)
{
	pDC->SetStretchBltMode(HALFTONE);
	CDC dcMem;
	dcMem.CreateCompatibleDC(pDC);
	HBITMAP hBmpOld = (HBITMAP)dcMem.SelectObject(this);
	pDC->StretchBlt(x, y, nWidth, nHeight, &dcMem, 0, 0, GetWidth(), GetHeight(), SRCCOPY);
	dcMem.SelectObject(hBmpOld);
}

void CBitmapEx2::DrawBitmapRect(CDC* pDC, int scrn_x, int scrn_y, int scrn_width, int scrn_height, int x, int y, int dx, int dy)
{
	pDC->SetStretchBltMode(HALFTONE);
	CDC dcMem;
	dcMem.CreateCompatibleDC(pDC);
	HBITMAP hBmpOld = (HBITMAP)dcMem.SelectObject(this);
	pDC->StretchBlt(scrn_x, scrn_y, scrn_width, scrn_height, &dcMem, x, y, dx, dy, SRCCOPY);
	dcMem.SelectObject(hBmpOld);
}

BOOL CBitmapEx2::Draw(CPoint &point, CDC *pDC, BOOL bTrans)
{
	CRect rect;
	GetBitmapRgn(rect);
	rect.OffsetRect(point);
	return Draw(rect,pDC,bTrans);
}

void CBitmapEx2::DrawTransparentBitmap(HDC hdc, HBITMAP hBitmap, CPoint& point, COLORREF cTransparentColor)
{
	CRect rect;
	GetBitmapRgn(rect);
	rect.OffsetRect(point);
	DrawTransparentBitmap(hdc,hBitmap,rect,cTransparentColor);
}

void CBitmapEx2::DrawTransparentBitmap(HDC hdc, HBITMAP hBitmap, CRect& rect, COLORREF cTransparentColor)
{
	BITMAP     bm;
	COLORREF   cColor;
	HBITMAP    bmAndBack, bmAndObject, bmAndMem, bmSave;
	HBITMAP    bmBackOld, bmObjectOld, bmMemOld, bmSaveOld;
	HDC        hdcMem, hdcBack, hdcObject, hdcTemp, hdcSave;
	POINT      ptSize;

	hdcTemp = CreateCompatibleDC(hdc);
	SelectObject(hdcTemp, hBitmap);   // Select the bitmap

	::GetObject(hBitmap, sizeof(BITMAP), (LPSTR)&bm);
	ptSize.x = rect.Width();            // Get width of bitmap
	ptSize.y = rect.Height();           // Get height of bitmap
	::DPtoLP(hdcTemp, &ptSize, 1);      // Convert from device
									 // to logical points

	// Create some DCs to hold temporary data.
	hdcBack   = ::CreateCompatibleDC(hdc);
	hdcObject = ::CreateCompatibleDC(hdc);
	hdcMem    = ::CreateCompatibleDC(hdc);
	hdcSave   = ::CreateCompatibleDC(hdc);

	// Create a bitmap for each DC. DCs are required for a number of
	// GDI functions.

	// Monochrome DC
	bmAndBack   = ::CreateBitmap(ptSize.x, ptSize.y, 1, 1, NULL);

	// Monochrome DC
	bmAndObject = ::CreateBitmap(ptSize.x, ptSize.y, 1, 1, NULL);

	bmAndMem    = ::CreateCompatibleBitmap(hdc, ptSize.x, ptSize.y);
	bmSave      = ::CreateCompatibleBitmap(hdc, ptSize.x, ptSize.y);

	// Each DC must select a bitmap object to store pixel data.
	bmBackOld   = (HBITMAP)::SelectObject(hdcBack, bmAndBack);
	bmObjectOld = (HBITMAP)::SelectObject(hdcObject, bmAndObject);
	bmMemOld    = (HBITMAP)::SelectObject(hdcMem, bmAndMem);
	bmSaveOld   = (HBITMAP)::SelectObject(hdcSave, bmSave);

	// Set proper mapping mode.
	::SetMapMode(hdcTemp, GetMapMode(hdc));

	// Save the bitmap sent here, because it will be overwritten.
	::BitBlt(hdcSave, 0, 0, ptSize.x, ptSize.y, hdcTemp, 0, 0, SRCCOPY);

	// Set the background color of the source DC to the color.
	// contained in the parts of the bitmap that should be transparent
	cColor = ::SetBkColor(hdcTemp, cTransparentColor);

	// Create the object mask for the bitmap by performing a BitBlt
	// from the source bitmap to a monochrome bitmap.
	::BitBlt(hdcObject, 0, 0, ptSize.x, ptSize.y, hdcTemp, 0, 0,
		  SRCCOPY);

	// Set the background color of the source DC back to the original
	// color.
	::SetBkColor(hdcTemp, cColor);

	// Create the inverse of the object mask.
	::BitBlt(hdcBack, 0, 0, ptSize.x, ptSize.y, hdcObject, 0, 0,
		  NOTSRCCOPY);

	// Copy the background of the main DC to the destination.
	::BitBlt(hdcMem, 0, 0, ptSize.x, ptSize.y, hdc, rect.left, rect.top,
		  SRCCOPY);

	// Mask out the places where the bitmap will be placed.
	::BitBlt(hdcMem, 0, 0, ptSize.x, ptSize.y, hdcObject, 0, 0, SRCAND);

	// Mask out the transparent colored pixels on the bitmap.
	::BitBlt(hdcTemp, 0, 0, ptSize.x, ptSize.y, hdcBack, 0, 0, SRCAND);

	// XOR the bitmap with the background on the destination DC.
	::BitBlt(hdcMem, 0, 0, ptSize.x, ptSize.y, hdcTemp, 0, 0, SRCPAINT);

	// Copy the destination to the screen.
	::BitBlt(hdc, rect.left, rect.top, ptSize.x, ptSize.y, hdcMem, 0, 0,
		  SRCCOPY);

	// Place the original bitmap back into the bitmap sent here.
	::BitBlt(hdcTemp, 0, 0, ptSize.x, ptSize.y, hdcSave, 0, 0, SRCCOPY);

	// Delete the memory bitmaps.
	::DeleteObject(SelectObject(hdcBack, bmBackOld));
	::DeleteObject(SelectObject(hdcObject, bmObjectOld));
	::DeleteObject(SelectObject(hdcMem, bmMemOld));
	::DeleteObject(SelectObject(hdcSave, bmSaveOld));

	// Delete the memory DCs.
	::DeleteDC(hdcMem);
	::DeleteDC(hdcBack);
	::DeleteDC(hdcObject);
	::DeleteDC(hdcSave);
	::DeleteDC(hdcTemp);
}

BOOL CBitmapEx2::CreateFromDib(LPBITMAPINFO lpBi, BYTE* pData)
{
	if(((LPBITMAPINFOHEADER)lpBi)->biCompression != BI_RGB)
			return FALSE;
	
	if(GetSafeHandle())
	{
		//check existing size
		BITMAP bmp;
		GetBitmap(&bmp);


		if(bmp.bmWidth == ((LPBITMAPINFOHEADER)lpBi)->biWidth &&
			bmp.bmHeight == ((LPBITMAPINFOHEADER)lpBi)->biHeight)
		{
			// special case: we don't  need to destroy existing
			// DDB, just rewrite bits.
			// Note: we must be sure, the color resolution is
			// not changed, so, let's test it:
			HDC    hdc = ::GetDC(NULL);
			int    hdc_bits = GetDeviceCaps(hdc,BITSPIXEL);
			if(hdc_bits == bmp.bmBitsPixel)
			{
			//ok to set new bits
			BOOL ret = ::SetDIBits(
						hdc,					    // handle to device context
						(HBITMAP)GetSafeHandle( ), // handle to bitmap
						0,				   // starting scan line
						bmp.bmHeight,    // number of scan lines
						//DIBPTR(lpBi),   // array of bitmap bits
						pData,
						lpBi,			// address of structure with bitmap data
						DIB_RGB_COLORS // type of color indexes to use
						) == bmp.bmHeight;

			::ReleaseDC(NULL,hdc);
			return ret;
			}
			else
				::ReleaseDC(NULL,hdc);
		}
		//delete existing bitmap:(
		DeleteObject();
	}

	//create a new DDB
    HDC         hdc;
    HBITMAP     hbm;

	//Create DDB
    hdc = ::GetDC(NULL);
    hbm = CreateDIBitmap(hdc, (LPBITMAPINFOHEADER)lpBi,(LONG)CBM_INIT,	\
                	/*DIBPTR(lpBi)*/pData, lpBi, DIB_RGB_COLORS	);

//	hbm = CreateDIBSection(hdc, (LPBITMAPINFO)lpBi, DIB_RGB_COLORS, (LPVOID*)&pData, NULL, 0);

    ::ReleaseDC(NULL,hdc);
	if(!hbm)	return FALSE;

	DeleteObject();//delete attached bitmap

	if(!Attach( (HGDIOBJ) hbm ))
		{::DeleteObject((HGDIOBJ)hbm); return FALSE;}

	return TRUE;

}

void CBitmapEx2::SetBitmap(int nWidth, int nHeight, UINT nPlanes, UINT nBitCount, BYTE* pData)
{
	BYTE* pData2;

/*	nHeight = nWidth;
	pData2 = new BYTE[nWidth*nHeight];
	memset(pData2, 0x00, nWidth*nHeight);
	memset(pData2+nWidth*nHeight/2, 0xff, nWidth*nHeight/2);*/
	pData2 = pData;

	LPBITMAPINFO lpBi = (LPBITMAPINFO)new char[sizeof(BITMAPINFOHEADER)+ sizeof(RGBQUAD) * 256];
	LPRGBQUAD bmiColors = (LPRGBQUAD)((BYTE *)lpBi + sizeof(BITMAPINFOHEADER));;
	for(int i = 0 ; i < 256 ; i++){
		bmiColors[i].rgbRed = bmiColors[i].rgbGreen = bmiColors[i].rgbBlue = i;
	}

	lpBi->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	lpBi->bmiHeader.biWidth = nWidth;
	lpBi->bmiHeader.biHeight = nHeight;
	lpBi->bmiHeader.biPlanes = nPlanes;
	lpBi->bmiHeader.biBitCount = nBitCount;
	lpBi->bmiHeader.biCompression = 0;
	lpBi->bmiHeader.biSizeImage = nWidth*nHeight;
	lpBi->bmiHeader.biXPelsPerMeter = 0;
	lpBi->bmiHeader.biYPelsPerMeter = 0;
	lpBi->bmiHeader.biClrUsed = 0;
	lpBi->bmiHeader.biClrImportant = 0;

	CreateFromDib(lpBi, pData2);

	delete[] lpBi;
}

BOOL CBitmapEx2::CaptureWindow(CWnd *pWnd)
{
	if(pWnd == NULL) return FALSE;
	if(pWnd->GetSafeHwnd() == NULL) return FALSE;

	CDC* pDC = pWnd->GetDC();
	if(pDC==NULL) return FALSE;

	CDC memDC;
	memDC.CreateCompatibleDC(pDC);

	CRect	rect;
	pWnd->GetClientRect(rect);
	
	if((HBITMAP)this)
		this->Detach();
	this->CreateCompatibleBitmap(pDC,rect.Width(),rect.Height());
	
	CBitmap* pOld = memDC.SelectObject(this);

	memDC.BitBlt(0,0,rect.Width(),rect.Height(),
		pDC,0,0,SRCCOPY);
	
	//*this = * ( memDC.GetCurrentBitmap() );
	
	memDC.SelectObject(pOld);
	pWnd->ReleaseDC(pDC);

	return TRUE;
}

BOOL CBitmapEx2::Save(LPCTSTR szPath)
{
	CFile file;
	CFileException fe;
	BITMAPFILEHEADER bmfHdr;
	LPBITMAPINFOHEADER lpBI;
	DWORD dwDIBSize;
	
	if(szPath == NULL) return FALSE;

	// 쓰기 모드로 파일 열기
	if (!file.Open(szPath, CFile::modeCreate | CFile::modeWrite | CFile::shareDenyWrite, &fe)) return FALSE;

	// 메모리 핸들이 유효한지 확인
	if ((HBITMAP)this == NULL) return FALSE;

	// 메모리 고정
	lpBI = (LPBITMAPINFOHEADER)::GlobalLock((HGLOBAL)(HBITMAP)this);
	if (lpBI == NULL) return FALSE;

	// 비트맵 파일 헤더 정보를 설정
	bmfHdr.bfType = 0x424d;  // "BM"
	dwDIBSize = *(LPDWORD)lpBI + ::PaletteSize((LPSTR)lpBI);
	if((lpBI->biCompression==BI_RLE8) || (lpBI->biCompression==BI_RLE4))
		dwDIBSize += lpBI->biSizeImage;
	else 
	{
		DWORD dwBmBitsSize;  // Size of Bitmap Bits only
		dwBmBitsSize = WIDTHBYTES((lpBI->biWidth)*((DWORD)lpBI->biBitCount)) * lpBI->biHeight;
		dwDIBSize += dwBmBitsSize;
		lpBI->biSizeImage = dwBmBitsSize;
	}

	bmfHdr.bfSize = dwDIBSize + sizeof(BITMAPFILEHEADER);
	bmfHdr.bfReserved1 = 0;
	bmfHdr.bfReserved2 = 0;
	bmfHdr.bfOffBits=(DWORD)sizeof(BITMAPFILEHEADER)+lpBI->biSize + PaletteSize((LPSTR)lpBI);
	TRY
	{
		// 비트맵 파일 헤더를 파일에 쓰기
		file.Write((LPSTR)&bmfHdr, sizeof(BITMAPFILEHEADER));
		// 나머지 데이터를 파일에 쓰기
		file.Write(lpBI, dwDIBSize);
	}
	CATCH (CFileException, e)
	{
		::GlobalUnlock((HGLOBAL) (HBITMAP)this);
		THROW_LAST();
	}
	END_CATCH

	// 메모리 풀어줌
	::GlobalUnlock((HGLOBAL) (HBITMAP)this);
	return TRUE;	

}

BOOL CBitmapEx2::Load(LPCTSTR szPath)
{
	if(szPath == NULL) return FALSE;

	if((HBITMAP)this)
		Detach();

	return Attach( (HBITMAP)::LoadImage(AfxGetApp()->m_hInstance,szPath,IMAGE_BITMAP,0,0,
		LR_CREATEDIBSECTION | LR_LOADFROMFILE ) );
}
