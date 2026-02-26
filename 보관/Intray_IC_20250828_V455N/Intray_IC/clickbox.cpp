#include "stdafx.h"
#include "Hits.h"
#include "button.h"
//#include "clickbox.h"


CClickbox::CClickbox()
{
	m_button = new BUTTON2[500];
	Button_count = 0;
	Col = 0;
	Row = 0;
	Count = 0;
}

CClickbox::~CClickbox()
{
//    AfxMessageBox("CClickbox");
	if(m_button != NULL) 
	{
		delete[] m_button;  
		m_button =NULL;
	}
}


void CClickbox::setkind (int nCount,int cols,int rows,int setkind)
{
	int temp;

	if(nCount >= Count || cols >= Col || rows >= Row)
	{

	}

	else
	{		
		//temp =(((Row-1)*cols) +rows) +(((Col*Row))*nCount) +cols;
		temp = cols+rows*Col;
		m_button[temp].kind =setkind;
		m_button[temp].Invalidate(false);
	}
}

void CClickbox::setkind (int Cnt,int setkind)
{


		//temp =(((Row-1)*cols) +rows) +(((Col*Row))*nCount) +cols;
		m_button[Cnt].kind =setkind;
		m_button[Cnt].Invalidate(false);
}


void CClickbox::setkind_1(int nCount,int cols,int rows,int setkind)
{
	int temp;

	if(nCount >= Count || cols >= Col || rows >= Row)
	{

	}

	else
	{		
		temp =(((Row-1)*cols) +rows) +(((Col*Row))*nCount) +cols;
		m_button[temp].kind =setkind;
		m_button[temp].Invalidate(false);
	}
}


void CClickbox::Create (CWnd *wnd,CRect rect,int Cols,int Rows,int nCount)
{
	int x,y;
	CString str;
	m_wnd = wnd;
	//dc = pDC;
	Col = Cols;
	Row = Rows;
	Count = nCount;
	d_rect = rect;
    if(Col<=0) Col=1; if(Count<=0) Count=1;
	if(Row<=0) Row=1;
	x = (rect.right / (Col*Count));
	y = (rect.bottom / Row);	

	int xx=0,yy=0;

	xx=rect.right+50;
	
	for(int k=0;k<Count;k++)
	{
	   for(int j=0;j<Row;j++)
	   {
			xx=rect.right+30;		
			yy += y;
			for(int i=0;i<Col;i++)		
			{			
				//yy += y;
				str.Format ("%d",m_button[Button_count].my );
				//m_button[Button_count].Create(_T(""),WS_CHILD|WS_BORDER|WS_VISIBLE|BS_PUSHBUTTON,CRect(xx - x+rect.left ,yy-y+rect.top,xx+rect.left ,yy+rect.top),m_wnd,1000+Button_count);
				m_button[Button_count].Create(_T(""),WS_CHILD|WS_BORDER|WS_VISIBLE|BS_PUSHBUTTON,CRect(xx - x ,yy-y+rect.top,xx ,yy+rect.top),m_wnd,1000+Button_count);

				m_button[Button_count].row = j;
				m_button[Button_count].col = i;
				m_button[Button_count].count = k;
				m_button[Button_count].count = i+j*Col;

				m_button[Button_count].kind = C_NOT;
				m_button[Button_count].Cam = Cam;
				if(x<6)m_button[Button_count].bX=false;
				else m_button[Button_count].bX=true;
				if(y<6)m_button[Button_count].bY=false;
				else m_button[Button_count].bY=true;
				Button_count++;		
				xx -= (x+1);
			}	
			yy+=1;

		}	
	   xx-=2;
	}



}

/*void CClickbox::Draw(CClientDC *pDC)
{
	CPen pen;
	pen.CreatePen(PS_SOLID,6,RGB(20,140,200));

	pDC->SelectObject (&pen);

	pDC->MoveTo (d_rect.left,d_rect.top);
	pDC->LineTo (d_rect.right,d_rect.top);
	pDC->LineTo (d_rect.right,d_rect.bottom);
	pDC->LineTo (d_rect.left,d_rect.bottom);
}
*/

void CClickbox::CountDOWN()
{	
	for(int z=0;z<Button_count;z++)
	m_button[z].DestroyWindow();
	
	//delete(m_button);

	BUTTON2::COUNT=0;
	Button_count = 0;
	
	//m_button = new BUTTON2[100];	
	CString str;

	int xx=0,yy=0;
	int x,y;

	Count --;

	x = (d_rect.right / (Col*Count));
	y = (d_rect.bottom / Row);		

	for(int k=0;k<Count;k++)
	{
		xx+=2;
	for(int i=0;i<Col;i++)
	{
		yy = 0;		
		xx += x;
		for(int j=0;j<Row;j++)		
		{			
			yy += y;
			
			str.Format ("%d",m_button[Button_count].my );

			m_button[Button_count].Create(_T("cb"),WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,CRect(xx - x+d_rect.left ,yy-y+d_rect.top,xx+d_rect.left ,yy+d_rect.top),m_wnd,1000+Button_count);
			m_button[Button_count].row = j;
			m_button[Button_count].col = i;
			m_button[Button_count].count = k;
			m_button[Button_count].count = i+j*Col;

			m_button[Button_count].kind = C_NOT;
			Button_count++;			
		}		
	}	
	}
}

void CClickbox::CountUP()
{	
	for(int z=0;z<Button_count;z++)
	m_button[z].DestroyWindow();
	
	//delete(m_button);

	BUTTON2::COUNT=0;
	Button_count = 0;
	
	//m_button = new BUTTON2[100];	
	CString str;

	int xx=0,yy=0;
	int x,y;

	Count ++;	

	x = (d_rect.right / (Col*Count));
	y = (d_rect.bottom / Row);		

	for(int k=0;k<Count;k++)
	{
		xx+=2;
	for(int i=0;i<Col;i++)
	{
		yy = 0;		
		xx += x;
		for(int j=0;j<Row;j++)		
		{			
			yy += y;
			
			//str.Format ("%d",m_button[Button_count].my );

			m_button[Button_count].Create(_T(""),WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,CRect(xx - x+d_rect.left ,yy-y+d_rect.top,xx+d_rect.left ,yy+d_rect.top),m_wnd,1000+Button_count);
			m_button[Button_count].row = j;
			m_button[Button_count].col = i;
			m_button[Button_count].count = k;
			m_button[Button_count].count = i+j*Col;

			m_button[Button_count].kind = C_NOT;
			m_button[Button_count].Cam = Cam;
			if(x<6)m_button[Button_count].bX=false;
			else m_button[Button_count].bX=true;
			if(y<6)m_button[Button_count].bY=false;
			else m_button[Button_count].bY=true;
			Button_count++;			
		}		
	}	
	}
}

void CClickbox::ReCreate (CRect rect,int Cols,int Rows,int nCount)
{
	if((nCount < 0) || (nCount > MAXSHUTNUM))   return;    //파라메타 오픈시에 죽는 경우 방지. 
	if((Cols < 0) || (Cols > MAX_PAC_NO))    return;
	if((Rows < 0) || (Rows > MAX_PAC_NO))    return;

	int x,y;
	CString str;	
	int xx=0, yy=0;	

	for(int z=0;z<Button_count;z++)
	m_button[z].DestroyWindow();

	Col = Cols;
	Row = Rows;
	Count = nCount;
	d_rect = rect;
	rect.right-=((Col*Count)+30);
	rect.bottom-=(Row+5);

    if(Col<=0) Col=1; if(Count<=0) Count=1;
	if(Row<=0) Row=1;
	x = (rect.right / (Col*Count));
	y = (rect.bottom / Row);		

	BUTTON2::COUNT=0;
	Button_count = 0;		
	
	/*xx=rect.right+30;

	for(int k=0;k<Count;k++)
	{
		for(int i=0;i<Col;i++)
		{
			yy = 0;		
			for(int j=0;j<Row;j++)		
			{			
				yy += y;
				str.Format ("%d",m_button[Button_count].my );
				//m_button[Button_count].Create(_T(""),WS_CHILD|WS_BORDER|WS_VISIBLE|BS_PUSHBUTTON,CRect(xx - x+rect.left ,yy-y+rect.top,xx+rect.left ,yy+rect.top),m_wnd,1000+Button_count);
				m_button[Button_count].Create(_T(""),WS_CHILD|WS_BORDER|WS_VISIBLE|BS_PUSHBUTTON,CRect(xx - x ,yy-y+rect.top,xx ,yy+rect.top),m_wnd,1000+Button_count);

				m_button[Button_count].row = j;
				m_button[Button_count].col = i;
				m_button[Button_count].count = k;
				m_button[Button_count].count = i+j*Col;

				m_button[Button_count].kind = C_NOT;
				m_button[Button_count].Cam = Cam;
				if(x<6)m_button[Button_count].bX=false;
				else m_button[Button_count].bX=true;
				if(y<6)m_button[Button_count].bY=false;
				else m_button[Button_count].bY=true;
				Button_count++;		
				yy+=1;
			}		
			xx -= (x+1);
		}	
		xx-=2;
	}*/


	xx=rect.right+20;
	
	for(int k=0;k<Count;k++)
	{
	   for(int j=0;j<Row;j++)
	   {
			xx=rect.right+20;		
			yy += y;
			for(int i=0;i<Col;i++)		
			{			
				//yy += y;
				str.Format ("%d",m_button[Button_count].my );
				//m_button[Button_count].Create(_T(""),WS_CHILD|WS_BORDER|WS_VISIBLE|BS_PUSHBUTTON,CRect(xx - x+rect.left ,yy-y+rect.top,xx+rect.left ,yy+rect.top),m_wnd,1000+Button_count);
				m_button[Button_count].Create(_T(""),WS_CHILD|WS_BORDER|WS_VISIBLE|BS_PUSHBUTTON,CRect(xx - x ,yy-y+rect.top,xx ,yy+rect.top),m_wnd,1000+Button_count);

				m_button[Button_count].row = j;
				m_button[Button_count].col = i;
				m_button[Button_count].count = k;
				m_button[Button_count].count = i+j*Col;

				m_button[Button_count].kind = C_NOT;
				m_button[Button_count].Cam = Cam;
				if(x<6)m_button[Button_count].bX=false;
				else m_button[Button_count].bX=true;
				if(y<6)m_button[Button_count].bY=false;
				else m_button[Button_count].bY=true;
				Button_count++;		
				xx -= (x+1);
				//TextOut()
				//Sleep(100);
			}	
			yy+=1;

		}	
	   xx-=2;
	}
}


void CClickbox::Chart1ReCreate (CRect rect,int Cols,int Rows,int nCount)
{
	if((nCount < 0) || (nCount > MAXSHUTNUM))   return;    //파라메타 오픈시에 죽는 경우 방지. 
	if((Cols < 0) || (Cols > MAX_PAC_NO))    return;
	if((Rows < 0) || (Rows > MAX_PAC_NO))    return;

	int x,y;
	CString str;	
	int xx=0, yy=0;	

	for(int z=0;z<Button_count;z++)
	m_button[z].DestroyWindow();

	Col = Cols;
	Row = Rows;
	Count = nCount;
	d_rect = rect;
	rect.right-=((Col*Count)+30);
	rect.bottom-=(Row+5);

    if(Col<=0) Col=1; if(Count<=0) Count=1;
	if(Row<=0) Row=1;
	x = (rect.right / (Col*Count));
	y = (rect.bottom / Row);		

	BUTTON2::COUNT=0;
	Button_count = 0;		
	


	xx=rect.right+20;
	yy =rect.bottom+10;
	
	for(int k=0;k<Count;k++)
	{
	   for(int j=0;j<Row;j++)
	   {
			xx=rect.right+20;		
			yy -= y;
			for(int i=0;i<Col;i++)		
			{			
				//yy += y;
				str.Format ("%d",m_button[Button_count].my );
				//m_button[Button_count].Create(_T(""),WS_CHILD|WS_BORDER|WS_VISIBLE|BS_PUSHBUTTON,CRect(xx - x+rect.left ,yy-y+rect.top,xx+rect.left ,yy+rect.top),m_wnd,1000+Button_count);
				m_button[Button_count].Create(_T(""),WS_CHILD|WS_BORDER|WS_VISIBLE|BS_PUSHBUTTON,CRect(xx - x , yy,xx ,yy+y),m_wnd,1000+Button_count);

				m_button[Button_count].row = j;
				m_button[Button_count].col = i;
				m_button[Button_count].count = k;
				m_button[Button_count].count = i+j*Col;

				m_button[Button_count].kind = C_NOT;
				m_button[Button_count].Cam = Cam;
				if(x<6)m_button[Button_count].bX=false;
				else m_button[Button_count].bX=true;
				if(y<6)m_button[Button_count].bY=false;
				else m_button[Button_count].bY=true;
				Button_count++;		
				xx -= (x+1);
				//TextOut()
				//Sleep(100);
			}	
			yy-=1;

		}	
	   xx-=2;
	}
}


void CClickbox::ReReCreate (CRect rect,int Cols,int Rows,int nCount)
{
	int x,y;
	CString str;	
	int xx=0,yy=0;	

	if(Cols < 0)		return;
	if(Rows < 0)		return;
	if(nCount <0)		return;
	if(Cols > 20)		return;
	if(Rows > 10)		return;
	if(nCount >20)		return;


	for(int z=0;z<Button_count;z++)
	m_button[z].DestroyWindow();

	Col = Cols;
	Row = Rows;
	Count = nCount;
	d_rect = rect;
	rect.right-=((Col*Count)+30);
	rect.bottom-=(Row+5);

    if(Col<=0) Col=1; if(Count<=0) Count=1;
	if(Row<=0) Row=1;
	x = (rect.right / (Col*Count));
	y = (rect.bottom / Row);		

	BUTTON2::COUNT=0;
	Button_count = 0;
	
	//delete(m_button);
	
	xx=rect.right+30;
	for(int k=0;k<Count;k++)
	{
		for(int i=0;i<Col;i++)
		{
			yy = 0;		
			
			for(int j=0;j<Row;j++)		
			{			
				yy += y;
				
				str.Format ("%d",m_button[Button_count].my );

//				m_button[Button_count].Create(_T(""),WS_CHILD|WS_BORDER|WS_VISIBLE|BS_PUSHBUTTON,CRect(xx - x+rect.left ,yy-y+rect.top,xx+rect.left ,yy+rect.top),m_wnd,1000+Button_count);
				m_button[Button_count].Create(_T(""),WS_CHILD|WS_BORDER|WS_VISIBLE|BS_PUSHBUTTON,CRect(xx - x ,yy-y+rect.top,xx ,yy+rect.top),m_wnd,1000+Button_count);

				m_button[Button_count].row = j;
				m_button[Button_count].col = i;
				m_button[Button_count].count = k;
				m_button[Button_count].count = i+j*Col;

				//m_button[Button_count].kind = C_NOT;
				m_button[Button_count].Cam = Cam;
				if(x<6)m_button[Button_count].bX=false;
				else m_button[Button_count].bX=true;
				if(y<6)m_button[Button_count].bY=false;
				else m_button[Button_count].bY=true;
				Button_count++;		
				yy+=1;
			}		
			xx -= (x+1);
		}	
		xx -=2;
	}
}

void CClickbox::Reset ()
{
	for(int k=0;k<Count;k++)	
		for(int i=0;i<Col;i++)
			for(int j=0;j<Row;j++)		
				setkind (k,i,j,C_NOT);
}

void CClickbox::Reset_1()
{
	for(int k=0;k<Count;k++)	
		for(int i=0;i<Col;i++)
			for(int j=0;j<Row;j++)		
				setkind_1(k,i,j,C_NOT);
}
