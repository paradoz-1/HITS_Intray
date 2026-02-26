// Segment.cpp: implementation of the CSegment class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Segment.h"


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSegment::CSegment()
{

}

CSegment::~CSegment()
{
//	AfxMessageBox("CSegment");
}


int CSegment::Blob(LPBYTE buf, int width, int height, int pitch, BYTE thresmin, BYTE thresmax,
				   bool isiner, int linkdist, RECT rect, int cellwidth, int cellheight,
				   bool orOperation, BYTE invalid, int scan)
{
	if(!scan) return 0;

	LPBYTE aptr = buf + pitch*rect.top + rect.left;
	int w = (abs(rect.right-rect.left) + 1)/scan,
		h = (abs(rect.bottom-rect.top) + 1)/scan;
	if(!w || !h) return 0;

	int wln = w/SEG_DIVIDER + (w%SEG_DIVIDER?1:0);
	int psz = wln*h;
	LPBYTE pbuf = new BYTE[psz];
	memset(pbuf, 0, sizeof(BYTE)*psz);

	if(thresmin > thresmax)
		swap(thresmin, thresmax);

	BYTE bit;
	LPBYTE rptr = pbuf, uptr;
	LPBYTE ptr = aptr, tptr;
	DWORD count = 0;
	for(int i = 0, k; i < h; i++)
	{
		uptr = rptr;
		tptr = ptr;
		bit = SEG_FIRST;
		for(k = 0; k < w; k++)
		{
			if(isiner)
			{
				if(*tptr >= thresmin && *tptr <= thresmax)
				{
					*uptr |= bit & SEG_EINE;
					count++;
				}
			}
			else
			{
				if(*tptr < thresmin)
				{
					*uptr |= bit & SEG_EINE;
					count++;
				}
				else if(*tptr > thresmax)
				{
					*uptr |= bit & SEG_ZWEI;
					count++;
				}
			}

			tptr+=scan;
			bit >>= SEG_MINCELL;

			if(!bit)
			{
				uptr++;
				bit = SEG_FIRST;
			}
		}
		rptr += wln;
		ptr += pitch*scan;
	}

	if((((double)count)/(w*h)) > (((double)invalid)/0xFF))
	{
		delete pbuf;
		return -1;
	}

	Blob_block(pbuf, w, h, wln, cellwidth/scan, cellheight/scan, orOperation);

	delete pbuf;

	Blob_link(m_lower, linkdist/scan);
	ClearInvalid(m_lower);
	Blob_link(m_lower, linkdist/scan);

	RectSize rsize(scan, rect.left, rect.top);

	for_each(m_lower.begin(), m_lower.end(), rsize);

	if(!isiner)
	{
		Blob_link(m_upper, linkdist);
		ClearInvalid(m_upper);
		Blob_link(m_upper, linkdist);

		for_each(m_upper.begin(), m_upper.end(), rsize);
	}

	return 1;
}


LPRECT CSegment::Select(int width, int height, LPDWORD count, bool orOperation, int type)
{
	list<RECT> brect;

	Blob_select(brect, ((type == SEG_LOWER) || (type == SEG_MIDDLE)) ? m_lower : m_upper,
		width, height, orOperation);

	if(!brect.size())
	{
		if(count) *count = 0;
		return NULL;
	}

	if(count) *count = brect.size();

	LPRECT pRect = new RECT[brect.size()];
	list<RECT>::iterator i = brect.begin();
	for(DWORD k = 0; i != brect.end(); k++, i++)
		pRect[k] = *i;

	return pRect;
}

void CSegment::Delete(LPRECT blocks)
{
	if(blocks) delete [] blocks;
}

void CSegment::Clear()
{
	m_upper.clear();
	m_lower.clear();
}

void CSegment::Blob_loop(LPBYTE ptr, BYTE bit, int &cx, int &cy, int &width, int &height, int &wln, BYTE sel, RECT &rect)
{
	deque<BPTR> pstack;

	BPTR bptr, bp;
	bptr.ptr = ptr;
	bptr.bit = bit;
	bptr.cx = cx;
	bptr.cy = cy;

	rect.left = width;
	rect.top = height;
	rect.right = 0;
	rect.bottom = 0;

	pstack.push_back(bptr);
	while(!pstack.empty())
	{
		bp = pstack.back();
		pstack.pop_back();

		if(!((*bp.ptr & bp.bit) & sel)) continue;
		*bp.ptr &= ~bp.bit;

		if(rect.left > bp.cx) rect.left = bp.cx;
		if(rect.top > bp.cy) rect.top = bp.cy;
		if(rect.right < bp.cx) rect.right = bp.cx;
		if(rect.bottom < bp.cy) rect.bottom = bp.cy;

		if(bp.cx+1 < width)
		{
			bptr.bit = bp.bit >> SEG_MINCELL;
			if(!bptr.bit)
			{
				bptr.ptr = bp.ptr + 1;
				bptr.bit = SEG_FIRST;
			}
			else bptr.ptr = bp.ptr;
			bptr.cx = bp.cx + 1;
			bptr.cy = bp.cy;
			if((*bptr.ptr & bptr.bit) & sel)
				pstack.push_back(bptr);
		}

		if(bp.cx-1 >= 0)
		{
			bptr.bit = bp.bit << SEG_MINCELL;
			if(!bptr.bit)
			{
				bptr.ptr = bp.ptr - 1;
				bptr.bit = SEG_LAST;
			}
			else bptr.ptr = bp.ptr;
			bptr.cx = bp.cx - 1;
			bptr.cy = bp.cy;
			if((*bptr.ptr & bptr.bit) & sel)
				pstack.push_back(bptr);
		}

		if(bp.cy+1 < height)
		{
			bptr.ptr = bp.ptr + wln;
			bptr.bit = bp.bit;
			bptr.cx = bp.cx;
			bptr.cy = bp.cy +1;
			if((*bptr.ptr & bptr.bit) & sel)
				pstack.push_back(bptr);
		}

		if(bp.cy-1 >= 0)
		{
			bptr.ptr = bp.ptr - wln;
			bptr.bit = bp.bit;
			bptr.cx = bp.cx;
			bptr.cy = bp.cy -1;
			if((*bptr.ptr & bptr.bit) & sel)
				pstack.push_back(bptr);
		}
	}
}

void CSegment::Blob_link(list<BRECT> &brect, int dist)
{
	if(!dist) return;

	list<BRECT>::iterator i = brect.begin(), k;

	BRECT r;
	while(i != brect.end())
	{
		BRECT &br = *i++;

		if(!br.use) continue;

		k = brect.begin();
		while(k != brect.end())
		{
			BRECT &tr = *k++;

			if(!tr.use || i == k) continue;

			if(IsRectCross(tr.rect, br.rect) || RectDist(tr.rect, br.rect) <= dist)
			{
				UnionRect(r.rect, tr.rect, br.rect);

				r.use = 1;
				brect.push_back(r);

				br.use = 0;
				tr.use = 0;
				break;
			}
		}
	}
}

void CSegment::Blob_select(list<RECT> &blocks, list<BRECT> &brect, int width, int height, bool orOperation)
{
	list<BRECT>::iterator i = brect.begin();

	bool w, h;
	while(i != brect.end())
	{
		BRECT &br = *i++;
		if(br.use)
		{
			w = abs(br.rect.right-br.rect.left) >= width;
			h = abs(br.rect.bottom-br.rect.top) >= height;
			if(orOperation ? w || h : w && h)
				blocks.push_back(br.rect);
		}
	}
}

int CSegment::RectDist(RECT &r1, RECT &r2)
{
	if((r2.top >= r1.top && r2.top <= r1.bottom) ||
		(r2.bottom >= r1.top && r2.bottom <= r1.bottom) ||
		(r2.top <= r1.top && r2.bottom >= r1.bottom))
		return min(abs(r2.right - r1.left), abs(r1.right - r2.left));
	else if((r2.left >= r1.left && r2.left <= r1.right) ||
		(r2.right >= r1.left && r2.right <= r1.right) ||
		(r2.left <= r1.left && r2.right >= r1.right))
		return min(abs(r2.bottom - r1.top), abs(r1.bottom - r2.top));
	else
	{
		int d1 = min(abs(r2.right - r1.left), abs(r1.right - r2.left));
		int d2 = min(abs(r2.bottom - r1.top), abs(r1.bottom - r2.top));

		return sqrt(d1*d1 + d2*d2);
	}
}

bool CSegment::IsRectCross(RECT &rt1, RECT &rt2)
{
	if(rt1.left <= rt2.left && rt1.right >= rt2.left &&
		rt1.top <= rt2.top && rt1.bottom >= rt2.top)
		return 1;
	if(rt1.left <= rt2.right && rt1.right >= rt2.right &&
		rt1.top <= rt2.bottom && rt1.bottom >= rt2.bottom)
		return 1;
	if(rt1.left <= rt2.left && rt1.right >= rt2.left &&
		rt1.top <= rt2.bottom && rt1.bottom >= rt2.bottom)
		return 1;
	if(rt1.left <= rt2.right && rt1.right >= rt2.right &&
		rt1.top <= rt2.top && rt1.bottom >= rt2.top)
		return 1;

	return 0;
}

void CSegment::UnionRect(RECT &dest, RECT &rt1, RECT &rt2)
{
	dest.left = min(rt1.left, rt2.left);
	dest.top = min(rt1.top, rt2.top);
	dest.right = max(rt1.right, rt2.right);
	dest.bottom = max(rt1.bottom, rt2.bottom);
}

void CSegment::Blob_block(LPBYTE buf, int width, int height, int wln, int cellwidth, int cellheight, bool orOperation)
{
	BRECT rect;
	LPBYTE rptr = buf, uptr;
	BYTE bit, sel;
	list<BRECT> *plist;
	for(int i = 0, k; i < height; i++)
	{
		uptr = rptr;
		bit = SEG_FIRST;
		for(k = 0; k < width; k++)
		{
			if(*uptr & bit)
			{
				if((*uptr & bit) & SEG_EINE)
				{
					sel = SEG_EINE;
					plist = &m_lower;
				}
				else
				{
					sel = SEG_ZWEI;
					plist = &m_upper;
				}

				Blob_loop(uptr, bit, k, i, width, height, wln, sel, rect.rect);
				rect.use = 1;
				rect.rect.right++;
				rect.rect.bottom++;

				if(orOperation ?
					((rect.rect.right - rect.rect.left) > cellwidth ||
					(rect.rect.bottom - rect.rect.top) > cellheight) :
					((rect.rect.right - rect.rect.left) > cellwidth &&
					(rect.rect.bottom - rect.rect.top) > cellheight))
					plist->push_back(rect);
			}

			bit >>= SEG_MINCELL;

			if(!bit)
			{
				uptr++;
				bit = SEG_FIRST;
			}
		}
		rptr += wln;
	}
}

void CSegment::ClearInvalid(list<BRECT> &brect)
{
	list<BRECT>::iterator i = brect.begin(), del;

	BRECT rect;
	while(i != brect.end())
	{
		del = i;
		rect = *i++;

		if(!rect.use) brect.erase(del);
	}
}

BYTE CSegment::CalcBackground(LPBYTE buf, int width, int height, int pitch, int cellwidth, int cellheight)
{
	RECT src = {0, 0, width-1, height-1},
		cell = {0, 0, cellwidth-1, cellheight-1}, dest;
	int four = width/4, half = height/2;
	int offx = cellwidth/2, offy = cellheight/2;
	if(!half || !four || !offx || !offy) return 0;

	DWORD avr[3];
	for(int i = 0; i < 3; i++)
	{
		dest = cell;
		OffsetRect(&dest, (four*(i+1))-offx, half-offy);
		IntersectRect(&dest, &src, &dest);

		//avr += CalcMean(buf, width, height, pitch, dest);
		avr[i] = CalcMean(buf, width, height, pitch, dest);
		
	}

	DWORD dwTmp = 0;
	for(int j = 0; j < 2; j++)
	{
		if( avr[j] < avr[j+1] )
		{
			dwTmp  = avr[j];
			avr[j] = avr[j+1];
			avr[j] = dwTmp;
		}

	}
//	avr /= 3;

	return (BYTE)( (avr[0]+avr[1]) / 2 );
}

BYTE CSegment::CalcMean(LPBYTE buf, int width, int height, int pitch, RECT src)
{
	DWORD count[256] = {0,};

	LPBYTE ptr = buf + pitch*src.top + src.left, tptr;
	int w = abs(src.right-src.left) + 1,
		h = abs(src.bottom-src.top) + 1;
	if(!w || !h) return 0;
	int i=0;
	int k=0;
	for( i = 0, k; i < h; i++)
	{
		tptr = ptr;
		for(k = 0; k < w; k++)
			count[*tptr++]++;
		ptr += pitch;
	}

	DWORD lim = (DWORD)(w*h*0.2), acc = 0, low, high;
	for(i = 0; i < 256; i++)
	{
		if(acc + count[i] > lim) break;
		acc += count[i];
	}
	low = i-1;

	acc = 0;
	for(i = 255; i >= 0; i--)
	{
		if(acc + count[i] > lim) break;
		acc += count[i];
	}
	high = i+1;

	DWORD val = 0, avr = 0;
	ptr = buf + pitch*src.top + src.left;
	for(i = 0; i < h; i++)
	{
		tptr = ptr;
		for(k = 0; k < w; k++)
		{
			if(*tptr >= low && *tptr <= high)
			{
				avr += *tptr;
				val++;
			}
			tptr++;
		}
		ptr += pitch;
	}

	if(!val) return 0;

	avr /= val;

	return (BYTE)avr;
}


BOOL CSegment::RunInspect(BOOL bGetAvg, LPBYTE pImg, RECT RectIS, int nImgWidth, int nImgHeight)
{
	/*
	int i;
	BYTE nSTDGV;
	BOOL bRetVal;
	LPRECT pHigher, pLower;
	DWORD hcount, lcount;


	int nBlobHor = 500;
	int nBlobVer = 512;
	int nBlobHCnt, nBlobVCnt;

	if( (RectIS.right-RectIS.left)%nBlobHor == 0 )
		nBlobHCnt = (RectIS.right-RectIS.left)/nBlobHor;
	else
		nBlobHCnt = (RectIS.right-RectIS.left)/nBlobHor + 1;

	if( (RectIS.bottom -RectIS.top)%nBlobVer == 0 )
		nBlobVCnt = (RectIS.bottom-RectIS.top)/nBlobVer;
	else
		nBlobVCnt = (RectIS.bottom-RectIS.top)/nBlobVer + 1;

	int nBlobCnt =  nBlobHCnt*nBlobVCnt;


	BOX Box, ISBox;
	RECT RectBlob;
	for(int Ver = 0; Ver < nBlobVCnt; Ver++)
	{
		RectBlob.top	= RectIS.top	+ nBlobVer*Ver;
		RectBlob.bottom	= RectBlob.top  + nBlobVer;
		if( RectBlob.bottom >= RectIS.bottom )
			RectBlob.bottom = RectIS.bottom;

		for(int Hor = 0; Hor < nBlobHCnt; Hor++)
		{
			RectBlob.left	= RectIS.left	+ nBlobHor*Hor;
			RectBlob.right	= RectBlob.left + nBlobHor;
			if( RectBlob.right >= RectIS.right )
				RectBlob.right = RectIS.right;

			ISBox.sx = RectBlob.left;
			ISBox.ex = RectBlob.right;
			ISBox.sy = RectBlob.top;
			ISBox.ey = RectBlob.bottom;
			pPhixView->m_Cam0Dlg.DrawRect(ISBox, F_LIGHTRED);

			
			if( bGetAvg )
			{
			//	nSTDGV = CalcBackground(pImg+RectIS.top*nImgWidth+RectIS.left, 
			//				RectIS.right-RectIS.left, RectIS.bottom-RectIS.top, nImgWidth, 50, 50);	
				nSTDGV = CalcBackground(pImg+RectBlob.top*nImgWidth+RectBlob.left, 
							RectBlob.right-RectBlob.left, RectBlob.bottom-RectBlob.top, nImgWidth, 50, 50);	
			}
			
			bRetVal = Blob(pImg, nImgWidth, nImgHeight, nImgWidth, bGetAvg ? (nSTDGV - 17) : 0,
							bGetAvg ? (nSTDGV + 17) : 200, FALSE, 5, RectBlob, 1, 1, FALSE, 110, 1);	

			if( bRetVal == -1 ) 
				return FALSE;
			
			pHigher = Select(1, 1, &hcount, FALSE, SEG_HIGHER);		
			pLower  = Select(1, 1, &lcount, FALSE, SEG_LOWER);	
			
			for( i = 0; i < hcount; i++ ) {
				Box.sx = pHigher[i].left;	Box.sy = pHigher[i].top;
				Box.ex = pHigher[i].right;	Box.ey = pHigher[i].bottom;
				//pHitsView->m_Cam0Dlg.DrawRect(Box, F_LIGHTRED);
				if( (Box.sx > RectBlob.right) || (Box.sy > RectBlob.bottom) )
					int tmp = 0;
				pPhixView->m_Cam0Dlg.m_pImageView0->DrawCross(Box.sx, Box.sy, F_LIGHTRED, 300);//(Box, F_LIGHTRED);
			}
			for( i = 0; i < lcount; i++ ) {
				Box.sx = pLower[i].left;	Box.sy = pLower[i].top;
				Box.ex = pLower[i].right;	Box.ey = pLower[i].bottom;
				//pHitsView->m_Cam0Dlg.DrawRect(Box, F_LIGHTBLUE);	
				if( (Box.sx > RectBlob.right) || (Box.sy > RectBlob.bottom) )
					int tmp = 0;
				pPhixView->m_Cam0Dlg.m_pImageView0->DrawCross(Box.sx, Box.sy, F_LIGHTBLUE, 300);//
			}
			
			if( pHigher != NULL ) {
				Delete(pHigher);
				pHigher = NULL;
			}
			
			if( pLower != NULL ) {
				Delete(pLower);
				pLower = NULL;
			}
			
		}
	}
*/
	return TRUE;
}

