// BaseImage.cpp: implementation of the CBaseImage class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "BaseImage.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

inline int pow2s( int y ) { return 0x1<<y; }

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CBaseImage::CBaseImage()
{
	// 변수 초기화
	m_pImage1D = NULL;
	m_pImage2D = NULL;
	m_lpBMIH = NULL;
	m_lpBMFH = NULL;
	m_lpBitmapInfo = NULL;
	m_pBitmapInfo = NULL;
}

//////////////////////////////////////////////////////////////////////
// 생성자 overload
// width와 height를 가진 지정된 color 배경의 빈 Bitmap 생성
CBaseImage::CBaseImage( int width, int height, COLOR col)
{
	// 변수 초기화
	m_pImage1D = NULL;
	m_pImage2D = NULL;
	m_lpBMIH = NULL;
	m_lpBMFH = NULL;
	m_lpBitmapInfo = NULL;
	m_pBitmapInfo = NULL;

	CreateImage( width, height, col );

}


//////////////////////////////////////////////////////////////////////
// width와 height를 가진 지정된 color 배경의 빈 Bitmap 생성
// 8bit gray image
void CBaseImage::CreateImage( int width, int height, COLOR col )
{
	m_width = width;			// image width
	m_height = height;			// image height
	m_size = m_width*m_height;	// image size
	m_bitCount = 8;				// default 8 bit bitmap

	// memory allocation ( for Bitmap Data )
	// 24bit True Color & 8Bit Gray Color
	m_pImage1D = new BYTE [m_width*m_height];		// 1-D
    m_pImage2D = new BYTE *[m_height];				// 2-D

	// assign of member variable 
	int k=0;
	int l=0;

	for(int i=m_height-1 ; i>=0 ; i--) 
		for(int j=0 ; j<m_width ; j++)
			m_pImage1D[k++] = (col.r+col.b+col.g)/3;

	reassign2Dpointer();
	MakeBitmapImage( width, height, 8 );
}

//////////////////////////////////////////////////////////////////////
// destructor
CBaseImage::~CBaseImage()
{
//	AfxMessageBox("CBaseImage");
	if( m_pImage1D ) {
		delete[] m_pImage1D;
		m_pImage1D = NULL;
	}
	if( m_pImage2D) {
		delete[] m_pImage2D;
		m_pImage2D = NULL;
	}
	if( m_lpBMIH ) {
		delete m_lpBMIH;
		m_lpBMIH = NULL;
	}
	if( m_lpBMFH ) {
		delete m_lpBMFH;
		m_lpBMFH = NULL;
	}
	if( m_lpBitmapInfo ) {
		delete m_lpBitmapInfo;
		m_lpBitmapInfo = NULL;
	}
}

//////////////////////////////////////////////////////////////////////
// 2 dimension memory allocation - type BYTE
BYTE** CBaseImage::malloc2D( int width, int height )
{
	BYTE** ptr=NULL;	// 2d pointer

	ptr = (BYTE**) malloc((height)*sizeof(void *));
	for( int i = 0; i < height; i++)
		ptr[i] = (BYTE *) malloc(width*sizeof(BYTE));

	return ptr;
}

//////////////////////////////////////////////////////////////////////
// 2 dimension memory 해제 - type BYTE
void CBaseImage::free2D(int height, BYTE **ptr)
{
	for(int i = 0; i < height; i++)
		free(ptr[i]);
	free(ptr);
}

//////////////////////////////////////////////////////////////////////
// Bitmap file로 부터 정보를 추출
// width, height, size, bitcount
bool CBaseImage::GetBmpInfo( char filename[256] )
{
	// File Open
	HANDLE fd=CreateFile(filename, GENERIC_READ,
					0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

	// Verify
    CString strerr,strerrfile;
    strerrfile=filename;
	strerr="FILE OPEN ERROR!:-"+strerrfile;
	if(fd==INVALID_HANDLE_VALUE) {
		AfxMessageBox(strerr);
		return false;
	}
	
	// Memory Allocation Bitmap File Header
	if( m_lpBMFH != NULL ) delete m_lpBMFH;
	m_lpBMFH = (LPBITMAPFILEHEADER) new char[sizeof(BITMAPFILEHEADER)];

	// Read Bitmap File Header
	DWORD len;
	if(!ReadFile(fd, m_lpBMFH, sizeof(BITMAPFILEHEADER), &len, NULL)) {
		AfxMessageBox( strerr, MB_OK|MB_ICONSTOP );
		CloseHandle(fd);
		return false;
	}

	// Bitmap File Check
	if(m_lpBMFH->bfType != DIB_HEADER_MARKER) {
		AfxMessageBox( "This file is not bmp file", MB_OK|MB_ICONSTOP);
		CloseHandle(fd);
		return false;
	}

	// BMP Data Offset : PALETTECOLOR -> 1024;
	//				   : TRUECOLOR -> 0;
	m_lpBMFH->bfOffBits = m_lpBMFH->bfOffBits - 54;

	// Memory Allocation of Bitmap Info Header
	if( m_lpBMFH->bfOffBits != PALETTECOLOR ) {
		if(m_lpBMIH != NULL) delete m_lpBMIH;
		m_lpBMIH = (LPBITMAPINFOHEADER) new            // 24 bits color 
			char[sizeof(BITMAPINFOHEADER)];
	}
	else {
		if(m_lpBMIH != NULL) delete m_lpBMIH;
		m_lpBMIH = (LPBITMAPINFOHEADER) new            // palette color (8bits Gray Image)
			char[sizeof(BITMAPINFOHEADER)+ sizeof(RGBQUAD) * 256];	// PALETTE SIZE added
	}

	// Read Bitmap Info Header
	if( !ReadFile( fd, m_lpBMIH, sizeof(BITMAPINFOHEADER), &len, NULL ) ) {
		AfxMessageBox(strerr, MB_OK|MB_ICONSTOP );
		CloseHandle(fd);
		return false;
	}

	// member variable (image size, bit count)
	m_width = m_lpBMIH->biWidth;
	m_height = m_lpBMIH->biHeight;
	m_size = m_width*m_height;
	m_bitCount = m_lpBMIH->biBitCount;

	// File Handle Close;
	CloseHandle(fd);

return true;
}

//////////////////////////////////////////////////////////////////////
// bitmap file로 부터 Bitamp Data를 추출
// 1D or 2D Data추출
void CBaseImage::GetBmpData(char filename[256])
{
	int j, k=0, l;
	BYTE* buffer;
	COLOR col(0xff, 0xff, 0xff);

	// memory allocation ( for Bitmap Data )
	// 24bit True Color & 8Bit Gray Color
	m_pImage1D = new BYTE [m_width*m_height];		// 1-D
    m_pImage2D = new BYTE *[m_height];				// 2-D
	
	// File Open
	HANDLE fd=CreateFile(filename, GENERIC_READ,
					0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

	// Verify
    if(fd==INVALID_HANDLE_VALUE) {
		AfxMessageBox("FILE OPEN ERROR!");
		return;
	}	

	// Palette Color일 경우
	if( m_bitCount == 8) {

		// 비트맵 데이터 시작점으로 이동
		DWORD dwPtr = SetFilePointer (fd, 54+PALETTECOLOR, NULL, FILE_BEGIN) ; 
 
		if (dwPtr == 0xFFFFFFFF) {	// Error ?
			AfxMessageBox( "File Open Error" );
			return ;
		}

		int pwidth = (m_width%4) ? 4-m_width%4 : m_width;	// Padding
		buffer = new BYTE[pwidth*m_height];

		// Read Data From Bitmap File
		DWORD len;
		ReadFile( fd, buffer, sizeof(BYTE)*pwidth*m_height, &len, NULL );

		// assign of member variable 
		k=0;
		l=0;
		for(int i=m_height-1 ; i>=0 ; i--) 
			for(j=0 ; j<m_width ; j++)
				m_pImage1D[k++] = buffer[m_width*(i)+j];//buffer[(pwidth*m_height-1)-l++];

	}		
	// True Color일 경우
	else {

		// 비트맵 데이터 시작점으로 이동
		DWORD dwPtr = SetFilePointer (fd, 54, NULL, FILE_BEGIN) ; 
 
		if (dwPtr == 0xFFFFFFFF) // Test for failure
			AfxMessageBox( "File Open Error" );

		int pwidth = (m_width%4) ? 4-m_width%4 : m_width;	// Padding
		buffer = new BYTE[pwidth*m_height*3];

		// Read Data from Bitmap File
		DWORD len;
		ReadFile( fd, buffer, sizeof(BYTE)*pwidth*m_height*3, &len, NULL );

		// assign of member variable
		k=0;
		l=0;
		for(int i=m_height-1 ; i>=0 ; i--)
			for(j=m_width ; j>0 ; j--) {
				col.b = buffer[l++];	// blue
				col.g = buffer[l++];	// green
				col.r = buffer[l++];	// red
				// Color정보를 버림
				m_pImage1D[(i-m_height-1)*m_width+j] = (BYTE)((col.b+col.g+col.r)/3);
			}		
	}

	reassign2Dpointer();

	// 메모리 해제
	delete[] buffer;
	CloseHandle( fd );
}

//////////////////////////////////////////////////////////////////////
// Bitamp load 함수
// Bitmap file로 부터 정보와 데이터를 얻어와 Bitmap Image를 만듦
bool CBaseImage::LoadBmp( char filename[256] ) 
{
	if(!GetBmpInfo( filename )) return false;
	GetBmpData( filename );
	MakeBitmapImage( m_width, m_height, 8 );
	return true;
}

//////////////////////////////////////////////////////////////////////
// width와 heigth에 해당하는 비트맵 이미지를 만듦
void CBaseImage::MakeBitmapImage(int width, int height, int BitCount)
{
	if(m_lpBMIH != NULL) delete m_lpBMIH;

	m_lpBMIH = (LPBITMAPINFOHEADER) new            // 8 bits gray
		char[sizeof(BITMAPINFOHEADER)+ sizeof(RGBQUAD) * pow2s(BitCount)];	

	// BMP Header 설정
	SetBMPInfo(BitCount, m_width, m_height, m_lpBMIH);
}

//////////////////////////////////////////////////////////////////
// SetBMPInfo
// BMP Info Header 정의
void CBaseImage::SetBMPInfo(int BitCount,int width, int height, LPBITMAPINFOHEADER m_lpBMIH/*, HPALETTE m_hPalette*/)
{
	LPRGBQUAD bmiColors = (LPRGBQUAD)((BYTE *)m_lpBMIH + sizeof(BITMAPINFOHEADER)); // 8bit 경우  

	int m_ndumy=(width)%4;
	((4-m_ndumy)==4)?m_ndumy=0:m_ndumy=4-m_ndumy;

	m_lpBMIH->biSize = sizeof(BITMAPINFOHEADER);    
	m_lpBMIH->biWidth = width;
	m_lpBMIH->biHeight = -height;
	m_lpBMIH->biPlanes = 1; 
	m_lpBMIH->biBitCount = BitCount;   // gray : 8,  color : 24
	m_lpBMIH->biCompression = 0;
	m_lpBMIH->biSizeImage = ((width)+m_ndumy)*height;
	m_lpBMIH->biXPelsPerMeter = 0;
	m_lpBMIH->biYPelsPerMeter = 0;
	m_lpBMIH->biClrUsed = 0;
	m_lpBMIH->biClrImportant = 0; 

	// 8 bit gray image경우에 사용.
	if(BitCount == 8){
		for(int i = 0 ; i < 256 ; i++){
			bmiColors[i].rgbRed = bmiColors[i].rgbGreen = bmiColors[i].rgbBlue = i;
		}
	}
}

void CBaseImage::SetColor(BYTE colGray, COLORREF colRGB) 
{
	LPRGBQUAD bmiColors = (LPRGBQUAD)((BYTE *)m_lpBMIH + sizeof(BITMAPINFOHEADER)); // 8bit 경우  

	bmiColors[colGray].rgbRed = GetRValue(colRGB);
	bmiColors[colGray].rgbGreen = GetGValue(colRGB);
	bmiColors[colGray].rgbBlue = GetBValue(colRGB);
}

//////////////////////////////////////////////////////////////////////
// 주어진 DC에 x, y지점에 Bitmap 이미지를 뿌림
void CBaseImage::PaintImage(int X, int Y, CDC* pDC)
{
	::StretchDIBits(pDC->GetSafeHdc(), X, Y, m_width, m_height,
		0, 0, m_width, m_height, m_pImage1D, (LPBITMAPINFO) m_lpBMIH, DIB_RGB_COLORS, SRCCOPY);
}

//////////////////////////////////////////////////////////////////////
// PaintDC에 뿌림
void CBaseImage::PaintImage(int X, int Y, CPaintDC* pDC)
{
	::StretchDIBits(pDC->GetSafeHdc(), X, Y, m_width, m_height,
		0, 0, m_width, m_height, m_pImage1D, (LPBITMAPINFO) m_lpBMIH, DIB_RGB_COLORS, SRCCOPY);
}

//////////////////////////////////////////////////////////////////////
// DC에 크기를 변형하여 뿌림
void CBaseImage::PaintScaleImage(int X, int Y, int width, int height, CDC* pDC)
{
	::StretchDIBits(pDC->GetSafeHdc(), X, Y, width, height,
		0, 0, m_width, m_height, m_pImage1D, (LPBITMAPINFO) m_lpBMIH, DIB_RGB_COLORS, SRCCOPY);
}

//////////////////////////////////////////////////////////////////////
// DC에 크기를 변형하여 뿌림
void CBaseImage::PaintScaleImage(int X, int Y, int width, int height, HDC hDC)
{
	::StretchDIBits(hDC, X, Y, width, height,
		0, 0, m_width, m_height, m_pImage1D, (LPBITMAPINFO) m_lpBMIH, DIB_RGB_COLORS, SRCCOPY);
}

//////////////////////////////////////////////////////////////////////
// 1D image data를 2D image data로...
void CBaseImage::Set1Dto2DimageData()
{
	int k=0, x, y;
	for( y = m_height-1 ; y>=0 ; y-- )
		for( x = 0 ; x < m_width ; x++ ) {
			m_pImage2D[y][x] = m_pImage1D[k++];
		}
}

//////////////////////////////////////////////////////////////////////
// 2D image data를 1D image data로
void CBaseImage::Set2Dto1DimageData()
{
	int k=0, x, y;
	for( y = m_height-1 ; y>=0 ; y-- )
		for( x = 0 ; x < m_width ; x++ ) {
			m_pImage1D[k++] = m_pImage2D[y][x];
		}

}

//////////////////////////////////////////////////////////////////////
// 메모리 버퍼를 생성하여 Bitmap이미지 Data를 Copy하여 얻어옮 - 1D
BYTE* CBaseImage::GetImageData1D()
{
	BYTE* ptr1D;

	ptr1D = new BYTE[m_width*m_height];

	memcpy( ptr1D, m_pImage1D, m_width*m_height );

	return ptr1D;
}

//////////////////////////////////////////////////////////////////////
// 메모리 버퍼를 생성하여 Bitmap이미지 Data를 Copy하여 얻어옮 - 2D
BYTE** CBaseImage::GetImageData2D()
{
	BYTE** ptr2D;

	ptr2D = malloc2D(m_width, m_height);

	for( int y=m_height-1 ; y>=0 ; y-- )
		for( int x=0 ; x<m_width ; x++ ) 
			ptr2D[y][x] = m_pImage2D[y][x];

	return ptr2D;
}

//////////////////////////////////////////////////////////////////////
// 생성된 1D Image Data 해제
void CBaseImage::FreeImageData1D( BYTE* ptr1D)
{
	delete[] ptr1D;
}

//////////////////////////////////////////////////////////////////////
// 생성된 2D Image Data 해제
void CBaseImage::FreeImageData2D( BYTE** ptr2D ) 
{
	free2D( m_height, ptr2D );
}

//////////////////////////////////////////////////////////////////////
// image 1D data를 내부 image data로 Copy
void CBaseImage::SetImageData1D( BYTE* ptr1D )
{
	memcpy( m_pImage1D, ptr1D, m_width*m_height );
}

//////////////////////////////////////////////////////////////////////
// image 2D data를 내부 image data로 Copy
void CBaseImage::SetImageData2D( BYTE** ptr2D )
{
	for( int y=m_height-1 ; y>=0 ; y-- )
		for( int x=0 ; x<m_width ; x++ )
			m_pImage2D[y][x] = ptr2D[y][x];
}

//////////////////////////////////////////////////////////////////////
// bitmap 이미지 file로 저장
void CBaseImage::SaveBmp( char filename[256] )
{
	// under construction
	// File Open
	HANDLE fd=CreateFile(filename, GENERIC_WRITE,
					0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);

	// Verify
	if(fd==INVALID_HANDLE_VALUE) {
		AfxMessageBox("FILE OPEN ERROR!");
		return;
	}
	
	// Memory Allocation Bitmap File Header check
	if( m_lpBMFH == NULL ) {
		m_lpBMFH = (LPBITMAPFILEHEADER) new char[sizeof(BITMAPFILEHEADER)];
		m_lpBMFH->bfOffBits = 1024+54;
		m_lpBMFH->bfReserved1 = 0;
		m_lpBMFH->bfReserved2 = 0;
		int m_ndumy=(m_width)%4;
		((4-m_ndumy)==4)?m_ndumy=0:m_ndumy=4-m_ndumy;
		m_lpBMFH->bfSize = ((m_width)+m_ndumy)*m_height + 54 + 1024 + 2;
		m_lpBMFH->bfType = DIB_HEADER_MARKER;
	}

	// Write Bitmap File Header
	DWORD len;
	if(!WriteFile(fd, m_lpBMFH, sizeof(BITMAPFILEHEADER), &len, NULL)) {
		AfxMessageBox( "File Open Error", MB_OK|MB_ICONSTOP );
		CloseHandle(fd);
		return;
	}

	if( m_lpBMIH == NULL ) {
		AfxMessageBox( "Error Bitmap Info Header is not exist!!", MB_OK|MB_ICONSTOP );
		return;
	}

	SetBMPInfo(8, m_width, m_height, m_lpBMIH);

	// Write Bitmap Info Header
	if( !WriteFile( fd, m_lpBMIH, sizeof(BITMAPINFOHEADER), &len, NULL ) ) {
		AfxMessageBox( "File Open Error", MB_OK|MB_ICONSTOP );
		CloseHandle(fd);
		return;
	}

	LPRGBQUAD bmiColors = (LPRGBQUAD)((BYTE *)m_lpBMIH + sizeof(BITMAPINFOHEADER)); // 8bit 경우  
    
	// 8 bit gray image경우에 사용.
	for(int i = 0 ; i < 256 ; i++) {
		bmiColors[i].rgbRed = bmiColors[i].rgbGreen = bmiColors[i].rgbBlue = i;
		bmiColors[i].rgbReserved = 0;
	}

	WriteFile( fd, bmiColors, sizeof(RGBQUAD)*256, &len, NULL );

	WriteFile( fd, m_pImage1D, sizeof(BYTE)*m_width*m_height, &len, NULL );

	WriteFile( fd, "00", 2, &len, NULL);

	// File Handle Close;
	CloseHandle(fd);

}

//////////////////////////////////////////////////////////////////////
// 1D pointer 2D pointer로 재할당
void CBaseImage::reassign2Dpointer()
{
	for(int i=0 ; i<m_height ; i++)
		m_pImage2D[i] =  m_pImage1D + m_width*(m_height-i-1);
}