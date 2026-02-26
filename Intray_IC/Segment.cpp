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

		return (int)sqrt(d1*d1 + d2*d2);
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
