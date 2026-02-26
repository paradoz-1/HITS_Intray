// ErrLogDb.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "ErrLogDb.h"
#include "ImgSave8.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CErrLogDb
extern _WCONFIG Wconfig;

CErrLogDb::CErrLogDb()
{
	m_file    ="C:\\Hitvwork\\ErrorLog\\Default.log";
	m_imgpath ="C:\\Hitvwork\\ErrorLog\\Default";

	m_file    =Wconfig.RecentLogFile;
	m_imgpath =Wconfig.RecentLogPath;
    if(m_file == "")
		m_file ="C:\\Hitvwork\\ErrorLog\\Default.log";
	if(m_imgpath == "")
		m_imgpath ="C:\\Hitvwork\\ErrorLog\\";




}

CErrLogDb::~CErrLogDb()
{
//	AfxMessageBox("CErrLogDb");
}


BEGIN_MESSAGE_MAP(CErrLogDb, CWnd)
	//{{AFX_MSG_MAP(CErrLogDb)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CErrLogDb message handlers
#define MAXDAY 1
void CErrLogDb::MakeNewLogFile(CTime* T)
{
   int day =T->GetDay();
   if(abs(Wconfig.LastChDay -day) >= MAXDAY)
   {
      Wconfig.LastChDay =day;
	  CString filepath = "C:\\Hitvwork\\ErrorLog\\";
	  CString strf; 
	  strf=((LPCSTR)T->Format("%y%m%d"));
      filepath+=strf;
	  ::CreateDirectory(filepath,NULL);   
	  m_file=filepath;
	  m_file+="\\";
	  m_file+=strf;
	  m_file+=".log";

	  m_imgpath=filepath;
	  m_imgpath+="\\";

	  Wconfig.RecentLogPath=m_imgpath;
	  Wconfig.RecentLogFile=m_file;
   }
}


int CErrLogDb::AddLog(BYTE *Img,LPCSTR name,int sx, int sy, int width, int height,int orgXsize,int orgYsize, bool wrnow)
{
	//dihans_140214 , 이미지 저장 안함.   테스트용.
	return 1;

	errno_t err;
	FILE *o;
	err = fopen_s( &o, m_file, "a");
	if(err != 0)
	{
		pFrame1->WriteLog(_T("File Open Fail"));
		return 0;
	}

	if(!o) return 0;
	fseek(o, 0, SEEK_END);
    CString iname;
	iname.Format("%08X%08X.bmp", ftell(o), timeGetTime());

	CTime time(CTime::GetCurrentTime());

	fprintf(o, "%s %s %s\n", name, (LPCSTR)time.Format("%y/%m/%d/%H:%M:%S"), (LPCSTR)iname);
    MakeNewLogFile(&time);

	fclose(o);
	RECT roi;
	roi.left=sx; roi.top=sy; roi.right=sx+width; roi.bottom=sy+height;
	//RejImg(Img, iname, sx, sy, width, height,orgXsize,orgYsize);
	//WriteNow();
 	BMP_BUF bf;

	if(Wconfig.bDefectImgSave)
	{
		MakeBMP(Img, orgXsize, orgYsize, roi, &bf);
		if(wrnow)
		{
			errno_t err;
			FILE *img;
			err = fopen_s(&img, m_imgpath + iname, "wb");

			if(err != 0)
			{
				pFrame1->WriteLog(_T("File Open Fail(DefectImgSave)"));
				return 0;
			}

			if(!img) return 0;
			
			fwrite(bf.data, bf.size, 1, img);
			fclose(img);
			
			delete bf.data;
		}
		else
		{
			//bf.iname = iname;
			//m_bmpbuf.AddTail(bf);
		}
	}
    
	return 1;

}

int CErrLogDb::MakeBMP(LPBYTE buf, int width, int height, CRect roi, BMP_BUF *bmp)
{
	int pitch = roi.Width();
	if(pitch%4) pitch += 4 - pitch%4;

	DWORD fsz = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) +
				sizeof(PALETTEENTRY)*256 + pitch*roi.Height();
	bmp->data = new BYTE[fsz];
	bmp->size = fsz;
	memset(bmp->data, 0, fsz);

	BITMAPFILEHEADER *bf = (BITMAPFILEHEADER*)bmp->data;
	bf->bfType = 'MB';
	bf->bfSize = fsz;
	bf->bfReserved1 = 0;
	bf->bfReserved2 = 0;
	bf->bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) +
					sizeof(PALETTEENTRY)*256;

	BITMAPINFOHEADER *bi = (BITMAPINFOHEADER*)(bmp->data + sizeof(BITMAPFILEHEADER));
	bi->biSize = sizeof(BITMAPINFOHEADER);
	bi->biWidth = roi.Width();
	bi->biHeight = roi.Height();
	bi->biPlanes = 1;
	bi->biBitCount = 8;
	bi->biCompression = BI_RGB;
	bi->biSizeImage = 0;
	bi->biXPelsPerMeter = 0;
	bi->biYPelsPerMeter = 0;
	bi->biClrUsed = 0;
	bi->biClrImportant = 0;

	PALETTEENTRY *pal = (PALETTEENTRY*)(bmp->data + sizeof(BITMAPFILEHEADER) + bi->biSize);
	for(long i = 0; i < 256; i++)
	{
		pal[i].peBlue = BYTE(i);
		pal[i].peGreen = BYTE(i);
		pal[i].peRed = BYTE(i);
		pal[i].peFlags = 0;
	}

	LPBYTE dib = (LPBYTE)(bmp->data + bf->bfOffBits);

	LPBYTE ptr = buf + width*roi.top + roi.left, dptr = dib + pitch*(bi->biHeight-1);
	for(int i = 0; i < roi.Height(); i++)
	{
		memcpy(dptr, ptr, bi->biWidth);
		ptr += width;
		dptr -= pitch;
	}

	return 1;
}
