// DescDlg.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "DescDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDescDlg dialog



CDescDlg::CDescDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDescDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDescDlg)
	//}}AFX_DATA_INIT
	m_hBrush = ::CreateSolidBrush(RGB(255,216,216));
    OutGood=OutRej=OutTotal=0; 
	OutYield=0.0;
	InGood=InRej=InTotal=InRej_PIN=0;
	InYield=0.0;
	OutSGood=OutSRej=OutSTotal=0;
	OutSYield=0.0;
	InXMark=InNoMark=InXMarkTotal=0;
	InXMarkYield=0;
	Broken=Contrast=Scratch=XMark=Align=OverPrint=0;
	MarkPos=0;
	MarkAngle=0;
	EdgeAlign=0;

	bInit=false;

	Dummy_OutGood = 0; Dummy_OutRej = 0; Dummy_OutTotal = 0; 
	Dummy_OutYield = 0;
	Dummy_InGood  = 0; Dummy_InRej = 0; Dummy_InRej_PIN = 0;Dummy_InTotal =0;
	Dummy_InYield= 0;
	Dummy_OutSGood = 0;Dummy_OutSRej = 0;Dummy_OutSTotal = 0;
	Dummy_OutSYield  = 0;
	Dummy_Broken = 0;Dummy_Contrast = 0;Dummy_Scratch = 0;Dummy_Align =  0;Dummy_OverPrint = 0;Dummy_MarkPos = 0;Dummy_MarkAngle = 0; Dummy_EdgeAlign = 0;
}

void CDescDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDescDlg)
	DDX_Control(pDX, IDC_CHECK_OCR_NUM, m_ctrlOcrMenualNum);
	DDX_Control(pDX, IDC_CHECK_OCR_4_8, m_ctrlOcr_4_8);
	DDX_Control(pDX, IDC_BROKEN, m_Broken);
	DDX_Control(pDX, IDC_ALIGN, m_Align);
	DDX_Control(pDX, IDC_CONTRAST, m_Contrast);
	DDX_Control(pDX, IDC_SCRATCH, m_Scratch);
	DDX_Control(pDX, IDC_OVER_PRINT, m_OverPrint);
	DDX_Control(pDX, IDC_MARK_POS, m_MarkPos);
	DDX_Control(pDX, IDC_MARK_ANGLE, m_MarkAngle);
	DDX_Control(pDX, IDC_EDGE_ALIGN, m_EdgeAlign);
	DDX_Control(pDX, IDC_STATIC_BROKEN, m_StaticBroken);
	DDX_Control(pDX, IDC_STATIC_ALIGN, m_StaticAlign);
	DDX_Control(pDX, IDC_STATIC_CONTRAST, m_StaticContrast);
	DDX_Control(pDX, IDC_STATIC_SCRATCH, m_StaticScratch);
	DDX_Control(pDX, IDC_STATIC_OVER_PRINT, m_StaticOverPrint);
	DDX_Control(pDX, IDC_STATIC_MARK_POS, m_StaticMarkPos);
	DDX_Control(pDX, IDC_STATIC_MARK_ANGLE, m_StaticMarkAngle);
	DDX_Control(pDX, IDC_STATIC_EDGE_ALIGN, m_StaticEdgeAlign);
	DDX_Control(pDX, IDC_STATIC_PREGOOD, m_StaticPreGood);
	DDX_Control(pDX, IDC_STATIC_PREREJ, m_StaticPreRej);
	DDX_Control(pDX, IDC_STATIC_PREYIELD, m_StaticPreYield);
	DDX_Control(pDX, IDC_STATIC_PRETOTAL, m_StaticPreTotal);
	DDX_Control(pDX, IDC_STATIC_FINGOOD, m_StaticFinGood);
	DDX_Control(pDX, IDC_STATIC_FINREJ, m_StaticFinRej);
	DDX_Control(pDX, IDC_STATIC_FINYIELD, m_StaticFinYield);
	DDX_Control(pDX, IDC_STATIC_FINTOTAL, m_StaticFinTotal);
	DDX_Control(pDX, IDC_PREGOOD, m_PreGood);
	DDX_Control(pDX, IDC_PREREJ, m_PreRej);
	DDX_Control(pDX, IDC_PREYIELD, m_PreYield);
	DDX_Control(pDX, IDC_PRETOTAL, m_PreTotal);
	DDX_Control(pDX, IDC_FINGOOD, m_FinGood);
	DDX_Control(pDX, IDC_FINREJ, m_FinRej);
	DDX_Control(pDX, IDC_FINYIELD, m_FinYield);
	DDX_Control(pDX, IDC_FINTOTAL, m_FinTotal);
	DDX_Control(pDX, IDC_LABEL_INSP_TYPE, m_ActiveXCtl_labelInspType);
	//}}AFX_DATA_MAP
//	DDX_GridControl(pDX, IDC_GRID1, m_Grid1);
//	DDX_GridControl(pDX, IDC_GRID2, m_Grid2);
//	DDX_GridControl(pDX, IDC_GRID3, m_Grid3);

}


BEGIN_MESSAGE_MAP(CDescDlg, CDialog)
	//{{AFX_MSG_MAP(CDescDlg)
	ON_WM_TIMER()
	ON_WM_DESTROY()
	ON_WM_CLOSE()
	ON_BN_CLICKED(IDC_CHECK_OCR_NUM, OnCheckOcrNum)
	ON_BN_CLICKED(IDC_CHECK_OCR_4_8, OnCheckOcr48)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDescDlg message handlers
// 
// BOOL CDescDlg::PeTranslateMessage(MSG* pMsg) 
// {
// 	// TODO: Add your specialized code here and/or call the base class
// 	if(pMsg->wParam ==VK_ESCAPE || pMsg->wParam ==VK_RETURN) return true;
// 	if(GetKeyState(VK_MENU) <0) if(pMsg->wParam == VK_F4) return TRUE;
// 	return CDialog::PreTranslateMessage(pMsg);
//}


void CDescDlg::SetText(CLabel* pLabel,int FSize,bool bBold,bool bBackColor,COLORREF bc,COLORREF ctext)
{
   
   pLabel->SetFontSize(FSize);
   if(bBackColor)  pLabel->SetBkColor(bc);
   pLabel->SetTextColor(ctext);
   pLabel->SetFontBold(bBold);

}


void CDescDlg::GridInitial()
{
    /* CClientDC dc(this);
	 CSize size;
     CRect wr;
	 //GetWindowRect(wr);
	 dc.SetMapMode(MM_TWIPS);
     size.cy=20;
	 
	 
	 dc.DPtoLP(&size);//디바이스 좌표를 논리적인 좌표로 변환  
	 
	 //Mark & Inlet Counter
	 CString strItem[5]={"ITEM","GOOD","REJ","YIELD","TOTAL"};
	 for(int i=0; i <5 ; i++)
	     m_Grid1.SetFixedAlignment(i,5);

     m_Grid1.SetColAlignment(0,5);
	 
	 m_Grid1.SetRowHeight(0,size.cy);
	 m_Grid1.SetRowHeight(1,size.cy);
	 m_Grid1.SetRowHeight(2,size.cy);
	 

	 //m_Grid1.SetColWidth(0,size.cx);

     for(int i=0; i<5; i++)
		  m_Grid1.SetTextMatrix(0,i,strItem[i]);
	
	 m_Grid1.SetTextMatrix(1,0,"MARK");
	 m_Grid1.SetTextMatrix(2,0,"INLET");

	 //Mark  Strip Counter
	 CString strItem2[5]={"ITEM","PASS","FAIL","YIELD","TOTAL"};
	 for(int i=0; i <5 ; i++)
	     m_Grid2.SetFixedAlignment(i,5);

     m_Grid2.SetColAlignment(0,5);
	 
	 m_Grid2.SetRowHeight(0,size.cy);
	 m_Grid2.SetRowHeight(1,size.cy);
	 
	 
     for(int i=0; i<5; i++)
		  m_Grid2.SetTextMatrix(0,i,strItem2[i]);
	
	 m_Grid2.SetTextMatrix(1,0,"MARK");

	 
	 /*//*Mark  Strip Counter
	/* CString strItem3[5]={"ITEM","XMARK","NOMARK","YIELD","TOTAL"};
	 for(int i=0; i <5 ; i++)
	     m_Grid3.SetFixedAlignment(i,5);

     m_Grid3.SetColAlignment(0,5);
	 
	 m_Grid3.SetRowHeight(0,size.cy);
	 m_Grid3.SetRowHeight(1,size.cy);
	 
	 
     for(int i=0; i<5; i++)
		  m_Grid3.SetTextMatrix(0,i,strItem3[i]);
	 m_Grid3.SetTextMatrix(1,0,"X-Mark");*/

	 //Mark  Desc Counter
	 //CString strItem3[5]={"ITEM","XMARK","NOMARK","YIELD","TOTAL"};
		 //Mark  Desc Counter
	 //CString strItem3[5]={"ITEM","XMARK","NOMARK","YIELD","TOTAL"};
	 /*size.cx=100;
	 size.cy=15;
	 dc.DPtoLP(&size);//디바이스 좌표를 논리적인 좌표로 변환  
	 
	 m_Grid4.SetColWidth(0,size.cx/1.5);
	 m_Grid4.SetColWidth(1,size.cx/1.4);

	 m_Grid4.SetFixedAlignment(0,5);
	 m_Grid4.SetFixedAlignment(1,5);
     
     m_Grid4.SetColAlignment(0,5);
	 
	 m_Grid4.SetRowHeight(0,size.cy);
	 m_Grid4.SetRowHeight(1,size.cy);
	 m_Grid4.SetRowHeight(2,size.cy);
	 m_Grid4.SetRowHeight(3,size.cy);
	 m_Grid4.SetRowHeight(4,size.cy);
	 m_Grid4.SetRowHeight(5,size.cy);
	 	 
//	 CString strItem4[7]={"ALIGN","BROKEN","CONTRAST","SCRATCH","OVER PRINT","XMARK","POSITION"};
//	 for(int i=0; i<7; i++)
//		  m_Grid4.SetTextMatrix(i,0,strItem4[i]);
	 
	 CString strItem4[7]={"ALIGN","BROKEN","CONT.","SCRATCH","O_PRINT","POS."};
	 for(int i=0; i<6; i++)
		  m_Grid4.SetTextMatrix(i,0,strItem4[i]);

	 */


}



BOOL CDescDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	// TODO: Add extra initialization here

	SetTimer(0, 50, NULL);
	
	sx =Wconfig.DescRect.left;
	sy =Wconfig.DescRect.top;
	dx =Wconfig.DescRect.right  -Wconfig.DescRect.left;
	dy =Wconfig.DescRect.bottom -Wconfig.DescRect.top;

	if((dx < 30) || (dy < 50)) 
	{ 
		sx =350;    sy =350;    dx =200;    dy =200;
	}
	SetWindowPos(NULL, sx, sy, dx, dy, SWP_SHOWWINDOW);
	m_StaticBroken.SetBkColor(GOMAS_LIGHTCYAN);
	m_StaticAlign.SetBkColor(GOMAS_LIGHTCYAN);
	m_StaticContrast.SetBkColor(GOMAS_LIGHTCYAN);
	m_StaticScratch.SetBkColor(GOMAS_LIGHTCYAN);
	m_StaticOverPrint.SetBkColor(GOMAS_LIGHTCYAN);
	m_StaticMarkPos.SetBkColor(GOMAS_LIGHTCYAN);
	m_StaticMarkAngle.SetBkColor(GOMAS_LIGHTCYAN);
	m_StaticEdgeAlign.SetBkColor(GOMAS_LIGHTCYAN);

	m_StaticBroken.SetTextColor(GOMAS_GRAY);
	m_StaticAlign.SetTextColor(GOMAS_GRAY);
	m_StaticContrast.SetTextColor(GOMAS_GRAY);
	m_StaticScratch.SetTextColor(GOMAS_GRAY);
	m_StaticOverPrint.SetTextColor(GOMAS_GRAY);
	m_StaticMarkPos.SetTextColor(GOMAS_GRAY);
	m_StaticMarkAngle.SetTextColor(GOMAS_GRAY);
	m_StaticEdgeAlign.SetTextColor(GOMAS_GRAY);

    m_StaticPreGood.SetBkColor(GOMAS_LIGHTCYAN);
    m_StaticPreRej.SetBkColor(GOMAS_LIGHTCYAN);
    m_StaticPreYield.SetBkColor(GOMAS_LIGHTCYAN);
    m_StaticPreTotal.SetBkColor(GOMAS_LIGHTCYAN);
    m_StaticFinGood.SetBkColor(GOMAS_LIGHTCYAN);
    m_StaticFinRej.SetBkColor(GOMAS_LIGHTCYAN);
    m_StaticFinYield.SetBkColor(GOMAS_LIGHTCYAN);
    m_StaticFinTotal.SetBkColor(GOMAS_LIGHTCYAN);

	m_Broken.SetBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_Align.SetBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_Contrast.SetBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_Scratch.SetBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_OverPrint.SetBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_MarkPos.SetBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_MarkAngle.SetBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_EdgeAlign.SetBkColor(RGB(0xFF, 0xFF, 0xE0));
	
	m_PreGood.SetBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_PreRej.SetBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_PreYield.SetBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_PreTotal.SetBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_FinGood.SetBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_FinRej.SetBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_FinYield.SetBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_FinTotal.SetBkColor(RGB(0xFF, 0xFF, 0xE0));

	/*	CRect cr;
	m_Grid1.GetWindowRect(&cr);
	m_Grid1.SetEditable(true);
	m_Grid1.SetRowResize(false);
	m_Grid1.SetColumnResize(false);

	m_Grid1.SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));
    m_Grid1.SetGridColor(F_BLACK);
	m_Grid1.SetRowCount(2);
    m_Grid1.SetFixedRowCount(1);
    m_Grid1.SetColumnCount(4);
    m_Grid1.SetFixedColumnCount(0);
	m_Grid1.ShowScrollBar(SB_VERT,false);
	m_Grid1.ShowScrollBar(SB_HORZ,false);

	// fill rows/cols with text
	int col,row;
	for(col=0; col<4; col++)
	{
		m_Grid1.SetItemBkColour(0, col, RGB(188, 197,194));
	    m_Grid1.SetItemFgColour(0, col, RGB(0,0,0));

		m_Grid1.SetItemBkColour(1, 0, RGB(0xFF, 0xFF, 0xE0));
		m_Grid1.SetItemFgColour(1, 0, RGB(0,0,0));
	}
	

	for (row = 0; row < m_Grid1.GetRowCount(); row++)
	{
		for (col = 0; col < m_Grid1.GetColumnCount(); col++)
		{ 
			GV_ITEM Item;
			Item.mask = GVIF_TEXT|GVIF_FORMAT;
			Item.row = row;
			Item.col = col;
			Item.nFormat = DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS |DT_CENTER;
			if(row==0 && col==0) Item.szText="Good";
			if(row==1 && col==0) Item.szText="0";
			
			if(row==0 && col==1) Item.szText="Rej.";
			if(row==1 && col==1) Item.szText="0";
			
			if(row==0 && col==2) Item.szText="Yield";
			if(row==1 && col==2) Item.szText="0.00%";
			
			if(row==0 && col==3) Item.szText="Total";
			if(row==1 && col==3) Item.szText="0";
			m_Grid1.SetItem(&Item);
		}
	}

	m_Grid1.SetColumnWidth(0,cr.Width()/4);
	m_Grid1.SetColumnWidth(1,cr.Width()/4);
	m_Grid1.SetColumnWidth(2,cr.Width()/4);
	m_Grid1.SetColumnWidth(3,cr.Width()/4);

	
	m_Grid2.GetWindowRect(&cr);
	m_Grid2.SetEditable(true);
	m_Grid2.SetRowResize(false);
	m_Grid2.SetColumnResize(false);

	m_Grid2.SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));
    m_Grid2.SetGridColor(F_BLACK);
	m_Grid2.SetRowCount(2);
    m_Grid2.SetFixedRowCount(1);
    m_Grid2.SetColumnCount(4);
    m_Grid2.SetFixedColumnCount(0);
	m_Grid2.ShowScrollBar(SB_VERT,false);
	m_Grid2.ShowScrollBar(SB_HORZ,false);

	// fill rows/cols with text
//	int col,row;
	for(col=0; col<4; col++)
	{
		m_Grid2.SetItemBkColour(0, col, RGB(188, 197,194));
	    m_Grid2.SetItemFgColour(0, col, RGB(0,0,0));

		m_Grid2.SetItemBkColour(1, 0, RGB(0xFF, 0xFF, 0xE0));
		m_Grid2.SetItemFgColour(1, 0, RGB(0,0,0));
	}
	

	for (row = 0; row < m_Grid2.GetRowCount(); row++)
	{
		for (col = 0; col < m_Grid2.GetColumnCount(); col++)
		{ 
			GV_ITEM Item;
			Item.mask = GVIF_TEXT|GVIF_FORMAT;
			Item.row = row;
			Item.col = col;
			Item.nFormat = DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS |DT_CENTER;
			if(row==0 && col==0) Item.szText="Good";
			if(row==1 && col==0) Item.szText="0";
			
			if(row==0 && col==1) Item.szText="Rej.";
			if(row==1 && col==1) Item.szText="0";
			
			if(row==0 && col==2) Item.szText="Yield";
			if(row==1 && col==2) Item.szText="0.00%";
			
			if(row==0 && col==3) Item.szText="Total";
			if(row==1 && col==3) Item.szText="0";
			m_Grid2.SetItem(&Item);
		}
	}

	m_Grid2.SetColumnWidth(0,cr.Width()/4);
	m_Grid2.SetColumnWidth(1,cr.Width()/4);
	m_Grid2.SetColumnWidth(2,cr.Width()/4);
	m_Grid2.SetColumnWidth(3,cr.Width()/4);




	m_Grid3.GetWindowRect(&cr);
	m_Grid3.SetEditable(true);
	m_Grid3.SetRowResize(false);
	m_Grid3.SetColumnResize(false);

	m_Grid3.SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));
    m_Grid3.SetGridColor(F_BLACK);
	m_Grid3.SetRowCount(7);
    m_Grid3.SetFixedRowCount(0);
    m_Grid3.SetColumnCount(2);
    m_Grid3.SetFixedColumnCount(0);
	m_Grid3.ShowScrollBar(SB_VERT,false);
	m_Grid3.ShowScrollBar(SB_HORZ,false);

	// fill rows/cols with text
//	int col,row;

	//m_Grid3.SetItemBkColour(0, col, RGB(188, 197,194));
	//m_Grid3.SetItemFgColour(0, col, RGB(0,0,0));

	for(row=0; row<7; row++)
	{

		m_Grid3.SetItemBkColour(row, 0, RGB(188, 197,194));
	    m_Grid3.SetItemFgColour(row, 0, RGB(0,0,0));

		m_Grid3.SetItemBkColour(row, 1, RGB(0xFF, 0xFF, 0xE0));
		m_Grid3.SetItemFgColour(row, 1, RGB(0,0,0));
	}
	

	for (row = 0; row < m_Grid3.GetRowCount(); row++)
	{
		for (col = 0; col < m_Grid3.GetColumnCount(); col++)
		{ 
			GV_ITEM Item;
			Item.mask = GVIF_TEXT|GVIF_FORMAT;
			Item.row = row;
			Item.col = col;
			Item.nFormat = DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS |DT_CENTER;

			if(col==0) 
			{
				if(row==0)      Item.szText="ALIGN";
				else if(row==1) Item.szText="BROKEN";
				else if(row==2) Item.szText="CONTRAST";
				else if(row==3) Item.szText="SCRATCH";
				else if(row==4) Item.szText="OVER PRINT";
				else if(row==5) Item.szText="MARK POS.";
				else if(row==6) Item.szText="MARK ANGLE";
			}
		
		   	
			m_Grid3.SetItem(&Item);
		}
	}

	m_Grid3.SetColumnWidth(0,cr.Width()/2);
	m_Grid3.SetColumnWidth(1,cr.Width()/2);
	//m_Grid2.SetColumnWidth(2,cr.Width()/4);
	//m_Grid2.SetColumnWidth(3,cr.Width()/4);
*/

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CDescDlg::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
// 	if(nIDEvent == 0)     
// 	{
//   		KillTimer(0);
// 
// 		bInit =true;
// 		//GridInitial();
// 		//OutCountUpdate();
// 		//OutSCountUpdate();
// 		//InCountUpdate();
// 		//InXMarkCountUpdate();
// 		//OutDescCountUpdate();
// 	}
		bInit =true;

	// 레이블 패널 색상 변경
	if (theApp.MarkPkg.ChkPin1Insp)
	{
		m_ActiveXCtl_labelInspType.SetBackColor( RGB( 255, 0, 0));
		m_ActiveXCtl_labelInspType.SetWindowTextA(_T("PIN Inspeciton"));// 붉은 색
//		GetDlgItem(IDC_LABEL_INSP_TYPE)->SetWindowText(_T("PIN Inspeciton"));
	
	}
	else
	{
		
		m_ActiveXCtl_labelInspType.SetBackColor( RGB( 0, 0, 255 ) );			// 파란색
		m_ActiveXCtl_labelInspType.SetWindowTextA(_T("OCR Inspection"));
//		GetDlgItem(IDC_LABEL_INSP_TYPE)->SetWindowText(_T("OCR Inspection"));
	}	

	CDialog::OnTimer(nIDEvent);
}


void CDescDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	// TODO: Add your message handler code here
	
	CRect rect;
	GetWindowRect(rect);
	Wconfig.DescRect.left   =rect.left;
	Wconfig.DescRect.top    =rect.top;
	Wconfig.DescRect.right  =rect.right;
	Wconfig.DescRect.bottom =rect.bottom;	
}


BEGIN_EVENTSINK_MAP(CDescDlg, CDialog)
    //{{AFX_EVENTSINK_MAP(CDescDlg)
	ON_EVENT(CDescDlg, IDC_RESET, -600 /* Click */, OnClickReset, VTS_NONE)
	ON_EVENT(CDescDlg, IDC_RESET2, -600 /* Click */, OnClickReset2, VTS_NONE)
	ON_EVENT(CDescDlg, IDC_RESET3, -600 /* Click */, OnClickReset3, VTS_NONE)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

/*
void CDescDlg::OnClickClear1() 
{
	// TODO: Add your control notification handler code here
	OutGood=OutRej=OutTotal=0; 
	OutYield=0.0;
	OutCountUpdate();
}

void CDescDlg::OnClickClear2() 
{
	// TODO: Add your control notification handler code here
	InGood=InRej=InTotal=0;
	InYield=0.0;
	InCountUpdate();
}

void CDescDlg::OnClickClear3() 
{
	// TODO: Add your control notification handler code here
	OutSGood=OutSRej=OutSTotal=0;
	OutSYield=0.0;
	OutSCountUpdate();
}

void CDescDlg::OnClickClear4() 
{
	// TODO: Add your control notification handler code here
	InXMark=InNoMark=InXMarkTotal=0;
	InXMarkYield=0;
	InXMarkCountUpdate();
}

void CDescDlg::OnClickClear5() 
{
	// TODO: Add your control notification handler code here
	Broken=Contrast=Scratch=XMark=Align=OverPrint=0;
	MarkPos=0;
	OutDescCountUpdate();
}

*/
void CDescDlg::OutCountUpdate()
{
   

   char buf[4][10];
   memset(buf,0,40);
   sprintf_s(buf[0],"%d",OutGood);
   sprintf_s(buf[1],"%d",OutRej);

   if(OutGood>0 || OutRej>0)
   {
	  OutYield =(float)((float) OutGood/(float)(OutGood+OutRej))*(float)100.0;
   }

   sprintf_s(buf[2],"%.3f",OutYield);
   sprintf_s(buf[3],"%d",OutGood+OutRej);
   m_FinGood.SetText(buf[0]);
   m_FinRej.SetText(buf[1]);
   m_FinYield.SetText(buf[2]);
   m_FinTotal.SetText(buf[3]);
}


void CDescDlg::InCountUpdate()
{
   char buf[4][10];
   memset(buf,0,40);
   sprintf_s(buf[0],"%d",InGood);
   sprintf_s(buf[1],"%d",InRej);
   if(InGood>0 || InRej>0)
   {
	  InYield =(float)((float) InGood/(float)(InGood+InRej))*(float)100.0;
   }
   sprintf_s(buf[2],"%.3f",InYield);
   sprintf_s(buf[3],"%d",InGood+InRej);
   m_PreGood.SetText(buf[0]);
   m_PreRej.SetText(buf[1]);
   m_PreYield.SetText(buf[2]);
   m_PreTotal.SetText(buf[3]);
}
void CDescDlg::OutDescCountUpdate()
{
   char buf[8][10];
   memset(buf,0,40);
   sprintf_s(buf[0],"%d",Align);
   sprintf_s(buf[1],"%d",Broken);
   sprintf_s(buf[2],"%d",Contrast);
   sprintf_s(buf[3],"%d",Scratch);
   sprintf_s(buf[4],"%d",OverPrint);
   sprintf_s(buf[5],"%d",MarkPos);
   sprintf_s(buf[6],"%d",MarkAngle);
   sprintf_s(buf[7],"%d",EdgeAlign);

    m_Align.SetText(buf[0]);
	m_Broken.SetText(buf[1]);
	m_Contrast.SetText(buf[2]);
 	m_Scratch.SetText(buf[3]);
	m_OverPrint.SetText(buf[4]);
	m_MarkPos.SetText(buf[5]);
	m_MarkAngle.SetText(buf[6]);
	m_EdgeAlign.SetText(buf[7]);
}

//Outlet Strip Count Data  
void CDescDlg::OutSCountUpdate()
{
 
}



void CDescDlg::InXMarkCountUpdate()
{
}







void CDescDlg::OnClickReset() 
{
	// TODO: Add your control notification handler code here
	InGood=InRej=InTotal=0;
	InYield=0.0;
	InCountUpdate();
	OutGood=OutRej=OutTotal=0;
	OutYield=0.0;
	OutCountUpdate();

}

void CDescDlg::OnClickReset2() 
{
	// TODO: Add your control notification handler code here
	OutGood=OutRej=OutTotal=0;
	OutYield=0.0;
	OutCountUpdate();

	InGood=InRej=InTotal=0;
	InYield=0.0;
	InCountUpdate();

	

   Broken=0;
   Contrast=0;
   Scratch=0;
   Align=0;
   OverPrint=0;
   MarkPos=0;
   MarkAngle=0;
   EdgeAlign=0;
   OutDescCountUpdate();

}

void CDescDlg::OnClickReset3() 
{
	// TODO: Add your control notification handler code here
   Broken=0;
   Contrast=0;
   Scratch=0;
   Align=0;
   OverPrint=0;
   MarkPos=0;
   MarkAngle=0;
   EdgeAlign=0;
   OutDescCountUpdate();

}

void CDescDlg::Dummy_InCountUpdate()
{
    Dummy_InGood =InGood;
	Dummy_InRej = InRej;
	Dummy_InTotal = InTotal;
	Dummy_InYield = InYield;
	InCountUpdate();
}

void CDescDlg::Dummy_OutCountUpdate()
{
	Dummy_OutGood = OutGood;
	Dummy_OutRej = OutRej;
	Dummy_OutTotal= OutTotal;
	Dummy_OutYield = OutYield;
	OutCountUpdate();
}

void CDescDlg::Dummy_OutDescCountUpdate()
{
   Dummy_Broken=Broken;
   Dummy_Contrast=Contrast;
   Dummy_Scratch=Scratch;
   Dummy_Align=Align;
   Dummy_OverPrint=OverPrint;
   Dummy_MarkPos=MarkPos;
   Dummy_MarkAngle=MarkAngle;
   Dummy_EdgeAlign=EdgeAlign;
   OutDescCountUpdate();
}

void CDescDlg::Rev_Dummy_InCountUpdate()
{
    InGood=Dummy_InGood ;
	InRej = Dummy_InRej ;
	InTotal = Dummy_InTotal ;
	InYield = Dummy_InYield ;
	InCountUpdate();
}

void CDescDlg::Rev_Dummy_OutCountUpdate()
{
	OutGood = Dummy_OutGood ;
	OutRej = Dummy_OutRej;
	OutTotal = Dummy_OutTotal;
	OutYield = Dummy_OutYield ;
	OutCountUpdate();
}

void CDescDlg::Rev_Dummy_OutDescCountUpdate()
{
   Broken = Dummy_Broken;
   Contrast = Dummy_Contrast;
   Scratch = Dummy_Scratch;
   Align = Dummy_Align;
   OverPrint = Dummy_OverPrint;
   MarkPos = Dummy_MarkPos;
   MarkAngle =Dummy_MarkAngle;
   EdgeAlign =Dummy_EdgeAlign;
   OutDescCountUpdate();
}

void CDescDlg::OnClose() 
{
	// TODO: Add your message handler code here and/or call default
//	AfxMessageBox("CDescDlg");
	CDialog::OnClose();
}

BOOL CDescDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if(pMsg->wParam ==VK_ESCAPE || pMsg->wParam ==VK_RETURN) return true;
	if(GetKeyState(VK_MENU) <0) if(pMsg->wParam == VK_F4) return TRUE;

	return CDialog::PreTranslateMessage(pMsg);
}

void CDescDlg::OnCheckOcrNum() 
{
	// TODO: Add your control notification handler code here
	if( m_ctrlOcrMenualNum.GetCheck() )
	{
		m_ctrlOcr_4_8.ShowWindow( TRUE );
		theApp.stOCRMENUALNUM.bOcrMenualNum = true; 
		theApp.MarkPkg.bChkOcrManualNum =	true;
//		OcrMenualLog();
	}
	else
	{
		m_ctrlOcr_4_8.ShowWindow( FALSE );
		theApp.stOCRMENUALNUM.bOcrMenualNum = false; 
		theApp.MarkPkg.bChkOcrManualNum =	false;
	}
	//	UpdateData(false);		
}

void CDescDlg::OnCheckOcr48() 
{
	// TODO: Add your control notification handler code here
	if( m_ctrlOcr_4_8.GetCheck() ) 
	{
		theApp.stOCRMENUALNUM.bOcr_4_8 = true; 
	}
	else 
	{
		theApp.stOCRMENUALNUM.bOcr_4_8 = false; 
	}
}

void CDescDlg::ResetYield()
{

	OutGood = Dummy_OutGood = 0;
	OutRej = Dummy_OutRej = 0;
	OutTotal = Dummy_OutTotal = 0;
	OutYield = Dummy_OutYield = 0;

	Broken = Dummy_Broken = 0;
	Contrast = Dummy_Contrast = 0;
	Scratch = Dummy_Scratch = 0;
	Align = Dummy_Align = 0;
	OverPrint = Dummy_OverPrint = 0;
	MarkPos = Dummy_MarkPos = 0;
	MarkAngle =Dummy_MarkAngle = 0;
	EdgeAlign =Dummy_EdgeAlign = 0;

	OnClickReset2();

}