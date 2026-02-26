// BUTTON.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "BUTTON.h"
#include "Gendif.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// BUTTON

int BUTTON2::COUNT = 0;
/*
BUTTON2::BUTTON2()
{
	my = this->COUNT++;	

    //CDC dc;
	//dc.CreateCompatibleDC (this->GetDC ());
	//HDC hdc = *this->GetDC();
	//HDC hdc = dc.GetSafeHdc ();
	//HDC hdc = this->GetSafeHwnd ();	
/	SetBkColor(hdc,RGB(200,100,100));
//	SetTextColor(hdc,RGB(200,100,100));	
}

*/BUTTON2::~BUTTON2()
{
//	AfxMessageBox("BUTTON2");
}


BEGIN_MESSAGE_MAP(BUTTON2, CButton)
	//{{AFX_MSG_MAP(BUTTON)
	ON_WM_LBUTTONDOWN()
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_LBUTTONDBLCLK()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// BUTTON message handlers
extern BYTE RestoreNowIndex;


void BUTTON2::OnLButtonDown(UINT nFlags, CPoint point) 
{	
	if( Cam == 0 )		// Outlet Camera < Marking >
	{
//		if( pFrame1->AutoProc.GetFinAutoMode() )
//			return;

		int Col  = this->col;
		int Row  = this->row;		
	
		int m_PkgRow, m_PkgCol;
		int m_TrayRowNum, m_TrayColNum;
		
		m_PkgRow		= theApp.MarkPkg.PkgRow;
		m_PkgCol		= theApp.MarkPkg.PkgCol;
		m_TrayRowNum	= theApp.MarkPkg.TrayRowNum;
		m_TrayColNum	= theApp.MarkPkg.TrayColNum;

		if(m_PkgRow <= 0)    m_PkgRow = 1;
		if(m_PkgCol <= 0)    m_PkgCol = 1;
		
		int HorGrabNum = m_TrayColNum/m_PkgCol;
		if( m_TrayColNum % m_PkgCol ) 
			HorGrabNum += 1;
		
		int VerGrabNum = m_TrayRowNum/m_PkgRow;
		if( m_TrayRowNum % m_PkgRow ) 
			VerGrabNum+=1;

		int ShutCnt = Col/m_PkgCol+HorGrabNum*(Row/m_PkgRow);
		if(pFrame1->bABoard)		
		{
			pFrame1->Board.Insp1.ResShutNum = ShutCnt;
			memcpy(pFrame1->Board.InspImg1, pFrame1->Board.OutStoreImg[ShutCnt], IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
		}
		else
		{
			pFrame1->MBoard.Insp1.ResShutNum = ShutCnt;

			memcpy(pFrame1->MBoard.InspImg1, pFrame1->MBoard.OutStoreImg[ShutCnt], IMAGE_X_SIZE1*IMAGE_Y_SIZE1);

			if(theApp.MarkPkg.bChkFinEdge == TRUE)
				memcpy(pFrame1->MBoard.InspImg4, pFrame1->MBoard.OutStoreImg4[ShutCnt], IMAGE_X_SIZE1*IMAGE_Y_SIZE1);

			if(theApp.MarkPkg.bChkFinEdge == TRUE && ( (theApp.MarkPkg.bChkFinCrack == TRUE) || (theApp.MarkPkg.bChkFinChipOut == TRUE) ) )
				memcpy(pFrame1->MBoard.InspImg5, pFrame1->MBoard.OutStoreImg5[ShutCnt], IMAGE_X_SIZE1*IMAGE_Y_SIZE1);

			/*
			if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE )	//171123 JW add if
			{
				memcpy(pFrame1->MBoard.InspImg1, pFrame1->MBoard.OutStoreImg[ShutCnt],IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
			}
			else if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{
				memcpy(pFrame1->MBoard.InspImg4, pFrame1->MBoard.OutStoreImg4[ShutCnt],IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
			}
			else if(pFrame1->AutoTeachDlg.m_bFinCrack == TRUE)
			{
				memcpy(pFrame1->MBoard.InspImg4,pFrame1->MBoard.OutStoreImg4[ShutCnt],IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
				memcpy(pFrame1->MBoard.InspImg5,pFrame1->MBoard.OutStoreImg5[ShutCnt],IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
			}
			*/

			/*
			if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE )	//171123 JW add if
			{
				memcpy(pFrame1->MBoard.InspImg1,pFrame1->MBoard.OutStoreImg[ShutCnt],IMAGE_X_SIZE1*IMAGE_Y_SIZE1);

				if(theApp.MarkPkg.bChkFinEdge == TRUE)
					memcpy(pFrame1->MBoard.InspImg4,pFrame1->MBoard.OutStoreImg4[ShutCnt],IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
				if(theApp.MarkPkg.bChkFinCrack == TRUE || theApp.MarkPkg.bChkFinCrack == TRUE)
					memcpy(pFrame1->MBoard.InspImg5,pFrame1->MBoard.OutStoreImg5[ShutCnt],IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
			}
			else if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{
				memcpy(pFrame1->MBoard.InspImg4,pFrame1->MBoard.OutStoreImg4[ShutCnt],IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
			}
			else if(pFrame1->AutoTeachDlg.m_bFinCrack == TRUE)
			{
				memcpy(pFrame1->MBoard.InspImg4,pFrame1->MBoard.OutStoreImg4[ShutCnt],IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
				memcpy(pFrame1->MBoard.InspImg5,pFrame1->MBoard.OutStoreImg5[ShutCnt],IMAGE_X_SIZE1*IMAGE_Y_SIZE1);
			}
			*/
		}
		
		pImgScrnView1->GraphicReset();
		pImgScrnView1->ImageUpdate();
		if(pFrame1->bABoard)		
		{		
			pFrame1->Board.Insp1.SetOperationMode(TESTMODE);
			pFrame1->Board.Insp1.RestoreTest = true;
			pFrame1->Board.Insp1.InspProcVis();
			pFrame1->Board.Insp1.RestoreTest = false;
		}
		else
		{
			pFrame1->MBoard.Insp1.SetOperationMode(TESTMODE);
			pFrame1->MBoard.Insp1.RestoreTest = true;
			pFrame1->MBoard.Insp1.InspProcVis();
			pFrame1->MBoard.Insp1.RestoreTest = false;			
		}
	}	
	else if( Cam == 1 )		// Inlet Camera < OCR >
	{
//		if( pFrame1->AutoProc.GetPreAutoMode() )
//			return;

		int Col = this->col;
		int Row = this->row;
		
		int m_PkgRow, m_PkgCol;
		int m_TrayRowNum, m_TrayColNum;
		
		m_PkgRow		= theApp.MarkPkg.PkgRow;
		m_PkgCol		= theApp.MarkPkg.PkgCol;
		m_TrayRowNum	= theApp.MarkPkg.TrayRowNum;
		m_TrayColNum	= theApp.MarkPkg.TrayColNum;

		if(m_PkgRow <= 0)    m_PkgRow =1;
		if(m_PkgCol <= 0)    m_PkgCol =1;
		
		int HorGrabNum = m_TrayColNum/m_PkgCol;
		if( m_TrayColNum%m_PkgCol ) 
			HorGrabNum += 1;
		
		int VerGrabNum = m_TrayRowNum/m_PkgRow;

		if( m_TrayRowNum%m_PkgRow ) 
			VerGrabNum += 1;
		int ShutCnt = Col/m_PkgCol+HorGrabNum*(Row/m_PkgRow);
		if(pFrame1->bABoard)
		{
			pFrame1->Board.Insp2.ResShutNum = ShutCnt;

			memcpy(pFrame1->Board.InspImg2,pFrame1->Board.InStoreImg[ShutCnt],IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
			memcpy(pFrame1->Board.Insp2.InspRealImg,pFrame1->Board.InStoreImg[ShutCnt],IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
		}
		else
		{
			pFrame1->MBoard.Insp2.ResShutNum = ShutCnt;

			memcpy(pFrame1->MBoard.InspImg2,pFrame1->MBoard.InStoreImg[ShutCnt],IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
			memcpy(pFrame1->MBoard.Insp2.InspRealImg,pFrame1->MBoard.InStoreImg[ShutCnt],IMAGE_X_SIZE2*IMAGE_Y_SIZE2);

			if(theApp.MarkPkg.bChkPreEdge)
			{
				memcpy(pFrame1->MBoard.InspImg3,pFrame1->MBoard.InStoreImg3[ShutCnt],IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
				memcpy(pFrame1->MBoard.Insp2.InspRealImg3,pFrame1->MBoard.InStoreImg3[ShutCnt],IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
			}

			/*
			if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)	//170216 , add if
			{
				memcpy(pFrame1->MBoard.InspImg2,pFrame1->MBoard.InStoreImg[ShutCnt],IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
				memcpy(pFrame1->MBoard.Insp2.InspRealImg,pFrame1->MBoard.InStoreImg[ShutCnt],IMAGE_X_SIZE2*IMAGE_Y_SIZE2);

				if(pFrame1->m_bPreEdgeGrab)
				{
					memcpy(pFrame1->MBoard.InspImg3,pFrame1->MBoard.InStoreImg3[ShutCnt],IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
					memcpy(pFrame1->MBoard.Insp2.InspRealImg3,pFrame1->MBoard.InStoreImg3[ShutCnt],IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
				}

			}
			else
			{
				memcpy(pFrame1->MBoard.InspImg3,pFrame1->MBoard.InStoreImg3[ShutCnt],IMAGE_X_SIZE2*IMAGE_Y_SIZE2);
				memcpy(pFrame1->MBoard.Insp2.InspRealImg3,pFrame1->MBoard.InStoreImg3[ShutCnt],IMAGE_X_SIZE2*IMAGE_Y_SIZE2);

			}
			*/
		}

		pImgScrnView2->GraphicReset();
		pImgScrnView2->ImageUpdate();
		if(pFrame1->bABoard)
		{		
			pFrame1->Board.Insp2.SetOperationMode(TESTMODE);
			pFrame1->Board.Insp2.RestoreTest =true;
			pFrame1->Board.Insp2.InspProcVis();
			pFrame1->Board.Insp2.RestoreTest =false;	
		}
		else
		{
			pFrame1->MBoard.Insp2.SetOperationMode(TESTMODE);
			pFrame1->MBoard.Insp2.RestoreTest =true;
			pFrame1->MBoard.Insp2.InspProcVis();
			pFrame1->MBoard.Insp2.RestoreTest =false;	
		}
	}	   
}


void BUTTON2::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	CString str;	
	CRect rect;
	this->GetClientRect (&rect);
	CBrush brush,brush2;
    int max=0; int may=0;
	if(bX) max=1;
	if(bY) may=1;
	switch(kind)
	{
	case C_NOT://ÃÊ±â »ö±ò...
		dc.FillSolidRect(rect,RGB(255,255,255));
		dc.FillSolidRect (CRect(rect.left+max,rect.top+may,(rect.Width()-max),(rect.Height()-may)),C_NOT_COLOR);
	break;

	case C_MARKGOOD://ÃÊ±â »ö±ò...
		dc.FillSolidRect(rect,RGB(255,255,255));
		dc.FillSolidRect (CRect(rect.left+max,rect.top+may,(rect.Width()-max),(rect.Height()-may)),C_MARKGOOD_COLOR);
	break;

	case C_MARKSCRATCH:
	    dc.FillSolidRect(rect,RGB(255,255,255));
		dc.FillSolidRect (CRect(rect.left+max,rect.top+may,(rect.Width()-max),(rect.Height()-may)),C_MARKSCRATCH_COLOR);
	break;
	case C_MARKBROKEN:
		dc.FillSolidRect(rect,RGB(255,255,255));
		dc.FillSolidRect (CRect(rect.left+max,rect.top+may,(rect.Width()-max),(rect.Height()-may)),C_MARKBROKEN_COLOR);
	break;
	case C_MARKCONTRAST:
		dc.FillSolidRect(rect,RGB(255,255,255));
		dc.FillSolidRect (CRect(rect.left+max,rect.top+may,(rect.Width()-max),(rect.Height()-may)),C_MARKCONTRAST_COLOR);
	break;

	case C_MARKANGLE:
		dc.FillSolidRect(rect,RGB(255,255,255));
		dc.FillSolidRect (CRect(rect.left+max,rect.top+may,(rect.Width()-max),(rect.Height()-may)),C_MARKANGLE_COLOR);
	break;

	case C_MARKALIGN:
	    dc.FillSolidRect(rect,RGB(255,255,255));
	    dc.FillSolidRect (CRect(rect.left+max,rect.top+may,(rect.Width()-max),(rect.Height()-may)),C_MARKALIGN_COLOR);
	break;

	case C_MARKXMARK:
	    dc.FillSolidRect(rect,RGB(255,255,255));
	    dc.FillSolidRect (CRect(rect.left+max,rect.top+may,(rect.Width()-max),(rect.Height()-may)),C_MARKXMARK_COLOR);
	break;
	
	case C_MARKPOS:
 	    dc.FillSolidRect(rect,RGB(255,255,255));
		dc.FillSolidRect (CRect(rect.left+max,rect.top+may,(rect.Width()-max),(rect.Height()-may)),C_MARKPOS_COLOR);
	break;

	case C_MARKOVERPRINT:
	    dc.FillSolidRect(rect,RGB(255,255,255));
		dc.FillSolidRect (CRect(rect.left+max,rect.top+may,(rect.Width()-max),(rect.Height()-may)),C_MARKOVERPRINT_COLOR);
	break;

	case C_NOMARK:
	    dc.FillSolidRect(rect,RGB(255,255,255));
		dc.FillSolidRect (CRect(rect.left+max,rect.top+may,(rect.Width()-max),(rect.Height()-may)),C_NOMARK_COLOR);
	break;

	default:
		break;

	}

	// Do not call CButton::OnPaint() for painting messages
}


HBRUSH BUTTON2::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CButton::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here	

	//if (nCtlColor != CTLCOLOR_EDIT && nCtlColor != CTLCOLOR_LISTBOX) {
   		pDC->SetBkMode(TRANSPARENT);
     	return CreateSolidBrush(RGB(0,200,100)); 
     	 
	//}
	// TODO: Return a different brush if the default is not desired
	return hbr;
}



void BUTTON2::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	return ;	
}
