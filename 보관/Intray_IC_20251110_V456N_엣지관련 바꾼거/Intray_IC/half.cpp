#include "stdafx.h"
#include <windows.h>

LPBYTE HalfSize(LPBYTE buf, SIZE imgsize, LPSIZE wsize)
{
	long w = imgsize.cx/2, h = imgsize.cy/2-1;
	if(w%4) w -= w%4;

	LPBYTE wbuf = new BYTE[w*h];
	LPBYTE ptr = buf, ptr1 = buf, ptr2, ptr3, wptr = wbuf;

	for(long i = 0, k; i < h; i++)
	{
		ptr1 = ptr;
		ptr2 = ptr1 + imgsize.cx;
		ptr3 = ptr2 + imgsize.cx;
		for(k = 0; k < w; k++)
		{
			wptr[k] = (ptr1[0]+ptr1[1]+ptr1[2]+
					ptr2[0]+ptr2[1]+ptr2[2]+
					ptr3[0]+ptr2[1]+ptr2[2]) / 9;

			ptr1 += 2;
			ptr2 += 2;
			ptr3 += 2;
		}

		ptr += imgsize.cx<<1;
		wptr += w;
	}

	wsize->cx = w;
	wsize->cy = h;

	return wbuf;
}