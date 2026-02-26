// PreviewDlg.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "PreviewDlg.h"
#include "RejImgDlg.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPreviewDlg dialog

CPreviewDlg::CPreviewDlg(LPCSTR image, CWnd* pParent /*=NULL*/)
	: CDialog(CPreviewDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CPreviewDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
    pParentP=pParent;
	m_image = image;
	m_bitmap = NULL;
	m_DefaultImage="C:\\Hitvwork\\ErrorLog\\Default.bmp";
}


void CPreviewDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPreviewDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPreviewDlg, CDialog)
	//{{AFX_MSG_MAP(CPreviewDlg)
	ON_WM_ERASEBKGND()
	ON_WM_DESTROY()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_SYSCOMMAND()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPreviewDlg message handlers

BOOL CPreviewDlg::OnEraseBkgnd(CDC* pDC) 
{
	// TODO: Add your message handler code here and/or call default
    
	if(!m_bitmap) return 1;

	BITMAP bm;
	GetObject(m_bitmap, sizeof(bm), &bm);

	CDC img;
	img.CreateCompatibleDC(pDC);
	HGDIOBJ trash = img.SelectObject(m_bitmap);

	CRect rt;
	GetClientRect(&rt);

	CDC mem;
	mem.CreateCompatibleDC(pDC);
	CBitmap bit;
	bit.CreateCompatibleBitmap(pDC, rt.Width(), rt.Height());
	CBitmap *tbit = mem.SelectObject(&bit);

	CBrush br(GetSysColor(COLOR_WINDOW));
	mem.FillRect(&rt, &br);
	br.DeleteObject();

	mem.BitBlt(rt.Width()/2 - bm.bmWidth/2, rt.Height()/2 - bm.bmHeight/2,
				bm.bmWidth, bm.bmHeight, &img, 0, 0, SRCCOPY);

	img.SelectObject(trash);
	img.DeleteDC();

	pDC->BitBlt(0, 0, rt.Width(), rt.Height(), &mem, 0, 0, SRCCOPY);

	mem.SelectObject(tbit);
	bit.DeleteObject();
	mem.DeleteDC();
	
	return 1;//CDialog::OnEraseBkgnd(pDC);
}

extern CRejImgDlg* pRejImgP;
BOOL CPreviewDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
    
	CString wt = "Preview - ";
	wt += m_image;
	SetWindowText(wt);
    ;
	if(!UpdateImage())
	{
		::MessageBox(m_hWnd, "Cannot Open Image", "Preview", MB_OK|MB_APPLMODAL);
		 //pRejImgP->DeletePreviewWindow();
		 //return false;
	}
	

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

int CPreviewDlg::UpdateImage()
{
	m_bitmap = LoadImage(NULL, m_image, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
	
	if(!m_bitmap){
     	AfxMessageBox("There are no Error Image.");
		m_bitmap=LoadImage(NULL, m_DefaultImage, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);

		if(!m_bitmap) AfxMessageBox("There are no image Default.bmp in folder C:\\Hitvwork\\ErrorLog.");
	}

	BITMAP bm;
	if(GetObject(m_bitmap, sizeof(bm), &bm) != sizeof(bm))
	{
		DeleteObject(m_bitmap);
		return 0;
	}

	LONG style = GetWindowLong(m_hWnd, GWL_STYLE);
	LONG exstyle = GetWindowLong(m_hWnd, GWL_EXSTYLE);
	CRect rt(0, 0, bm.bmWidth<200?200:bm.bmWidth, bm.bmHeight<200?200:bm.bmHeight);
	AdjustWindowRectEx(rt, style, 0, exstyle);
	//MoveWindow(0, 0, rt.Width(), rt.Height(), 0);
	SetWindowPos(NULL, pRejImgP->WRect.right, pRejImgP->WRect.top, rt.Width(), rt.Height(), SWP_SHOWWINDOW);
	//CenterWindow();
    InvalidateRect(NULL);
	return 1;
}

void CPreviewDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	// TODO: Add your message handler code here
	if(m_bitmap) DeleteObject(m_bitmap);
	m_bitmap = NULL;
}

void CPreviewDlg::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	
	//OnCancel();

//	CDialog::OnLButtonDblClk(nFlags, point);
}



BOOL CPreviewDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	if(pMsg->wParam ==VK_ESCAPE || pMsg->wParam ==VK_RETURN) return true;
	if(GetKeyState(VK_MENU) <0) if(pMsg->wParam == VK_F4) return TRUE;
	return CDialog::PreTranslateMessage(pMsg);	
}

void CPreviewDlg::OnSysCommand(UINT nID, LPARAM lParam) 
{
	// TODO: Add your message handler code here and/or call default
	if(nID == SC_CLOSE)
	{
		DestroyWindow();

		if(pRejImgP->pPreViewDlg != NULL)
		{
			delete pRejImgP->pPreViewDlg;
			pRejImgP->pPreViewDlg =NULL;
		}

		return;
	}

	CDialog::OnSysCommand(nID, lParam);
}
