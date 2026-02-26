#include "stdafx.h"
#include "button.h"
#include "Gendif.h"

class CClickbox
{
private:
	BUTTON2 *m_button;
	int Button_count;

	//CClientDC *dc;
	CWnd *m_wnd;

	CRect d_rect;
public:
	int Col,Row;
	int Count;
	int Cam;
//---------------------------------------------------------------------------------

	CClickbox();
	~CClickbox();
    void Chart1ReCreate (CRect rect,int Cols,int Rows,int nCount);

	void Create(CWnd *wnd,CRect rect,int Cols,int Rows,int nCount);
	void setkind (int nCount,int cols,int rows,int setkind);	
	void setkind (int Cnt,int setkind);
	void setkind_1(int nCount,int cols,int rows,int setkind);

	void ReCreate(CRect rect,int Cols,int Rows,int nCount);	
	void ReReCreate (CRect rect,int Cols,int Rows,int nCount);

	void CountUP();
	void CountDOWN();
	void Reset();
	void Reset_1();

	//void Draw(CClientDC *pDC);
};