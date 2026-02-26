// EDGE_BOXSIZE.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "HITS.h"
#include "EDGE_BOXSIZE.h"
#include "afxdialogex.h"


// EDGE_BOXSIZE 대화 상자입니다.

IMPLEMENT_DYNAMIC(EDGE_BOXSIZE, CDialogEx)

EDGE_BOXSIZE::EDGE_BOXSIZE(CWnd* pParent /*=NULL*/)
	: CDialogEx(EDGE_BOXSIZE::IDD, pParent)
{
	m_EdgeLength = 0;
	m_EdgeLength2 = 0;
	m_EdgeWidth = 0;
	m_EdgeHorPitch = 0;
	m_EdgeVerPitch = 0;
	m_EdgeCol0 = 0;
	m_EdgeCol1 = 0;
	m_EdgeCol2 = 0;
	Cam = 0;
}

EDGE_BOXSIZE::~EDGE_BOXSIZE()
{
}

void EDGE_BOXSIZE::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDGE_LENGTH, m_EdgeLength);
	DDX_Text(pDX, IDC_EDGE_LENGTH2, m_EdgeLength2);
	DDX_Text(pDX, IDC_EDGE_WIDTH, m_EdgeWidth);
	DDX_Text(pDX, IDC_EDGE_HOR_PITCH, m_EdgeHorPitch);
	DDX_Text(pDX, IDC_EDGE_VER_PITCH, m_EdgeVerPitch);
	DDX_Text(pDX, IDC_EDGE_COL0, m_EdgeCol0);
	DDX_Text(pDX, IDC_EDGE_COL1, m_EdgeCol1);
	DDX_Text(pDX, IDC_EDGE_COL2, m_EdgeCol2);
}


BEGIN_MESSAGE_MAP(EDGE_BOXSIZE, CDialogEx)
	ON_BN_CLICKED(IDC_EDGE_TEACH_FINISH, &EDGE_BOXSIZE::OnBnClickedEdgeTeachFinish)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LENGTH, OnDeltaposSpinLength)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LENGTH2, OnDeltaposSpinLength2)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_WIDTH, OnDeltaposSpinWidth)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_HOR_PITCH, OnDeltaposSpinHorPitch)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_VER_PITCH, OnDeltaposSpinVerPitch)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_COL0, OnDeltaposSpinCol0)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_COL1, OnDeltaposSpinCol1)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_COL2, OnDeltaposSpinCol2)
END_MESSAGE_MAP()


// EDGE_BOXSIZE 메시지 처리기입니다.


BOOL EDGE_BOXSIZE::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	if(Cam == CN_PRE)
	{
		if (theApp.MarkPkg.nPreEdgePara1 < 40 || theApp.MarkPkg.nPreEdgePara1 > 120)
			theApp.MarkPkg.nPreEdgePara1 = m_EdgeLength = 60;
		else
			m_EdgeLength = theApp.MarkPkg.nPreEdgePara1;

		if (theApp.MarkPkg.nPreEdgeLength2 < 40 || theApp.MarkPkg.nPreEdgeLength2 > 120)
			theApp.MarkPkg.nPreEdgeLength2 = m_EdgeLength2 = 60;
		else
			m_EdgeLength2 = theApp.MarkPkg.nPreEdgeLength2;

		if(theApp.MarkPkg.nPreEdgePara2 < 20 || theApp.MarkPkg.nPreEdgePara2 > 100)
			theApp.MarkPkg.nPreEdgePara2 = m_EdgeWidth = 30;
		else
			m_EdgeWidth = theApp.MarkPkg.nPreEdgePara2;
	
		if (theApp.MarkPkg.nPreEdgePara3 < 40 || theApp.MarkPkg.nPreEdgePara3 > 500)
			theApp.MarkPkg.nPreEdgePara3 = m_EdgeHorPitch = 90;
		else
			m_EdgeHorPitch = theApp.MarkPkg.nPreEdgePara3;
	
		if (theApp.MarkPkg.nPreEdgePara4 < 40 || theApp.MarkPkg.nPreEdgePara4 > 450)
			theApp.MarkPkg.nPreEdgePara4 = m_EdgeVerPitch = 70;
		else
			m_EdgeVerPitch = theApp.MarkPkg.nPreEdgePara4;

		if( theApp.MarkPkg.nPreEdgeCol0 > 100 || theApp.MarkPkg.nPreEdgeCol0 < -100 )
			theApp.MarkPkg.nPreEdgeCol0 = m_EdgeCol0 = 0;
		else
			m_EdgeCol0 = theApp.MarkPkg.nPreEdgeCol0;

		if( theApp.MarkPkg.nPreEdgeCol1 > 100 || theApp.MarkPkg.nPreEdgeCol1 < -100 )
			theApp.MarkPkg.nPreEdgeCol1 = m_EdgeCol1 = 0;
		else
			m_EdgeCol1 = theApp.MarkPkg.nPreEdgeCol1;

		if( theApp.MarkPkg.nPreEdgeCol2 > 100 || theApp.MarkPkg.nPreEdgeCol2 < -100 )
			theApp.MarkPkg.nPreEdgeCol2 = m_EdgeCol0 = 2;
		else
			m_EdgeCol2 = theApp.MarkPkg.nPreEdgeCol2;
	}
	if(Cam == CN_FINAL)
	{
		if (theApp.MarkPkg.nPreEdgePara5 < 40 || theApp.MarkPkg.nPreEdgePara5 > 120)
			theApp.MarkPkg.nPreEdgePara5 = m_EdgeLength = 60;
		else
			m_EdgeLength = theApp.MarkPkg.nPreEdgePara5;

		if (theApp.MarkPkg.nFinEdgeLength2 < 40 || theApp.MarkPkg.nFinEdgeLength2 > 120)
			theApp.MarkPkg.nFinEdgeLength2 = m_EdgeLength2 = 60;
		else
			m_EdgeLength2 = theApp.MarkPkg.nFinEdgeLength2;

		if(theApp.MarkPkg.nPreEdgePara6 < 20 || theApp.MarkPkg.nPreEdgePara6 > 100)
			theApp.MarkPkg.nPreEdgePara6 = m_EdgeWidth = 30;
		else
			m_EdgeWidth = theApp.MarkPkg.nPreEdgePara6;

		if (theApp.MarkPkg.nPreEdgePara7 < 40 || theApp.MarkPkg.nPreEdgePara7 > 500)
			theApp.MarkPkg.nPreEdgePara7 = m_EdgeHorPitch = 90;
		else
			m_EdgeHorPitch = theApp.MarkPkg.nPreEdgePara7;

		if (theApp.MarkPkg.nPreEdgePara8 < 40 || theApp.MarkPkg.nPreEdgePara8 > 450)
			theApp.MarkPkg.nPreEdgePara8 = m_EdgeVerPitch = 70;
		else
			m_EdgeVerPitch = theApp.MarkPkg.nPreEdgePara8;

		if( theApp.MarkPkg.nFinEdgeCol0 > 100 || theApp.MarkPkg.nFinEdgeCol0 < -100 )
			theApp.MarkPkg.nFinEdgeCol0 = m_EdgeCol0 = 0;
		else
			m_EdgeCol0 = theApp.MarkPkg.nFinEdgeCol0;

		if( theApp.MarkPkg.nFinEdgeCol1 > 100 || theApp.MarkPkg.nFinEdgeCol1 < -100 )
			theApp.MarkPkg.nFinEdgeCol1 = m_EdgeCol1 = 0;
		else
			m_EdgeCol1 = theApp.MarkPkg.nFinEdgeCol1;

		if( theApp.MarkPkg.nFinEdgeCol2 > 100 || theApp.MarkPkg.nFinEdgeCol2 < -100 )
			theApp.MarkPkg.nFinEdgeCol2 = m_EdgeCol0 = 2;
		else
			m_EdgeCol2 = theApp.MarkPkg.nFinEdgeCol2;
	}

	CRect r;
	GetWindowRect(r);
	SetWindowPos(NULL, 700, 500, r.Width(), r.Height(), SWP_SHOWWINDOW);

	UpdateData(false);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void EDGE_BOXSIZE::OnBnClickedEdgeTeachFinish()
{
	DestroyWindow();

	if(Cam == CN_PRE)
	{
		pFrame1->TeachProc.bInUnitEdgeTeach =false;    //티칭 박스 Disable

		if(pFrame1->EdgeBoxSizeDlg != NULL) 
		{
			delete pFrame1->EdgeBoxSizeDlg;
			pFrame1->EdgeBoxSizeDlg =NULL;
		}
		pImgScrnView_PRE->Invalidate(false);
	}
	else if(Cam == CN_FINAL)
	{
		pFrame1->TeachProc.bOutUnitEdgeTeach =false;    //티칭 박스 Disable

		if(pFrame1->OutEdgeBoxSizeDlg != NULL) 
		{
			delete pFrame1->OutEdgeBoxSizeDlg;
			pFrame1->OutEdgeBoxSizeDlg =NULL;
		}
		pImgScrnView_FIN->Invalidate(false);
	}
}

void EDGE_BOXSIZE::OnDeltaposSpinLength(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	UpdateData(true);

	if(pNMUpDown->iDelta < 0)
	{
		m_EdgeLength +=10;
		if(m_EdgeLength >= 120)    m_EdgeLength =120;

		UpdateData(false);
	}

	//감소 시키는 부분 
	else 
	{
		m_EdgeLength -=10;
		if(m_EdgeLength <= 40)	  m_EdgeLength = 40;
		UpdateData(false);
	}

	if(Cam == CN_PRE)
	{
		theApp.MarkPkg.nPreEdgePara1 =m_EdgeLength;
		pImgScrnView_PRE->GraphicReset();
		//pImgScrnView_FIN->Invalidate(false);
		pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos, pImgScrnView_PRE->m_nVscrollPos, pImgScrnView_PRE->ScrScale);
	}
	if(Cam == CN_FINAL)
	{
		theApp.MarkPkg.nPreEdgePara5 =m_EdgeLength;
		pImgScrnView_FIN->GraphicReset();
		//pImgScrnView_FIN->Invalidate(false);
		pFrame1->TeachProc.Cam0SetTeachData(pImgScrnView_FIN->m_nHscrollPos, pImgScrnView_FIN->m_nVscrollPos, pImgScrnView_FIN->ScrScale);
	}

	*pResult = 0;
}

void EDGE_BOXSIZE::OnDeltaposSpinLength2(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	UpdateData(true);

	if(pNMUpDown->iDelta < 0)
	{
		m_EdgeLength2 +=10;
		if(m_EdgeLength2 >= 120)    m_EdgeLength2 =120;

		UpdateData(false);
	}

	//감소 시키는 부분 
	else 
	{
		m_EdgeLength2 -=10;
		if(m_EdgeLength2 <= 40)	  m_EdgeLength2 = 40;
		UpdateData(false);
	}

	if(Cam == CN_PRE)
	{
		theApp.MarkPkg.nPreEdgeLength2 =m_EdgeLength2;
		pImgScrnView_PRE->GraphicReset();
		//pImgScrnView_FIN->Invalidate(false);
		pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos, pImgScrnView_PRE->m_nVscrollPos, pImgScrnView_PRE->ScrScale);
	}
	if(Cam == CN_FINAL)
	{
		theApp.MarkPkg.nFinEdgeLength2 =m_EdgeLength2;
		pImgScrnView_FIN->GraphicReset();
		//pImgScrnView_FIN->Invalidate(false);
		pFrame1->TeachProc.Cam0SetTeachData(pImgScrnView_FIN->m_nHscrollPos, pImgScrnView_FIN->m_nVscrollPos, pImgScrnView_FIN->ScrScale);
	}

	*pResult = 0;
}

void EDGE_BOXSIZE::OnDeltaposSpinWidth(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	UpdateData(true);

	if(pNMUpDown->iDelta < 0)
	{
		m_EdgeWidth +=10;
		if(m_EdgeWidth >= 100)    m_EdgeWidth =100;

		UpdateData(false);
	}

	//감소 시키는 부분 
	else 
	{
		m_EdgeWidth -=10;
		if(m_EdgeWidth <= 20) m_EdgeWidth = 20;
		UpdateData(false);
	}

	if(Cam == CN_PRE)
	{
		theApp.MarkPkg.nPreEdgePara2 =m_EdgeWidth;
		pImgScrnView_PRE->GraphicReset();
		//pImgScrnView_FIN->Invalidate(false);
		pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos, pImgScrnView_PRE->m_nVscrollPos, pImgScrnView_PRE->ScrScale);
	}
	if(Cam == CN_FINAL)
	{
		theApp.MarkPkg.nPreEdgePara6 =m_EdgeWidth;
		pImgScrnView_FIN->GraphicReset();
		//pImgScrnView_FIN->Invalidate(false);
		pFrame1->TeachProc.Cam0SetTeachData(pImgScrnView_FIN->m_nHscrollPos, pImgScrnView_FIN->m_nVscrollPos, pImgScrnView_FIN->ScrScale);
	}


	*pResult = 0;
}

void EDGE_BOXSIZE::OnDeltaposSpinHorPitch(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	UpdateData(true);

	if(pNMUpDown->iDelta < 0)
	{
		m_EdgeHorPitch +=10;
		if(m_EdgeHorPitch >= 500)    m_EdgeHorPitch =500;

		UpdateData(false);
	}

	//감소 시키는 부분 
	else 
	{
		m_EdgeHorPitch -=10;
		if(m_EdgeHorPitch <= 40)	  m_EdgeHorPitch = 40;
		UpdateData(false);
	}

	if(Cam == CN_PRE)
	{
		theApp.MarkPkg.nPreEdgePara3 =m_EdgeHorPitch;
		pImgScrnView_PRE->GraphicReset();
		//pImgScrnView_FIN->Invalidate(false);
		pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos, pImgScrnView_PRE->m_nVscrollPos, pImgScrnView_PRE->ScrScale);
	}
	if(Cam == CN_FINAL)
	{
		theApp.MarkPkg.nPreEdgePara7 =m_EdgeHorPitch;
		pImgScrnView_FIN->GraphicReset();
		//pImgScrnView_FIN->Invalidate(false);
		pFrame1->TeachProc.Cam0SetTeachData(pImgScrnView_FIN->m_nHscrollPos, pImgScrnView_FIN->m_nVscrollPos, pImgScrnView_FIN->ScrScale);
	}

	*pResult = 0;
}

void EDGE_BOXSIZE::OnDeltaposSpinVerPitch(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	UpdateData(true);

	if(pNMUpDown->iDelta < 0)
	{
		m_EdgeVerPitch +=10;
		if(m_EdgeVerPitch >= 450)    m_EdgeVerPitch =450;

		UpdateData(false);
	}

	//감소 시키는 부분 
	else 
	{
		m_EdgeVerPitch -=10;
		if(m_EdgeVerPitch <= 40)	  m_EdgeVerPitch = 40;
		UpdateData(false);
	}

	if(Cam == CN_PRE)
	{
		theApp.MarkPkg.nPreEdgePara4 =m_EdgeVerPitch;
		pImgScrnView_PRE->GraphicReset();
		//pImgScrnView_FIN->Invalidate(false);
		pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos, pImgScrnView_PRE->m_nVscrollPos, pImgScrnView_PRE->ScrScale);
	}
	if(Cam == CN_FINAL)
	{
		theApp.MarkPkg.nPreEdgePara8 =m_EdgeVerPitch;
		pImgScrnView_FIN->GraphicReset();
		//pImgScrnView_FIN->Invalidate(false);
		pFrame1->TeachProc.Cam0SetTeachData(pImgScrnView_FIN->m_nHscrollPos, pImgScrnView_FIN->m_nVscrollPos, pImgScrnView_FIN->ScrScale);
	}

	*pResult = 0;
}

void EDGE_BOXSIZE::OnDeltaposSpinCol0(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	UpdateData(true);

	if(pNMUpDown->iDelta < 0)
	{
		m_EdgeCol0 +=1;
		if(m_EdgeCol0 >= 100)    m_EdgeCol0 =100;

		UpdateData(false);
	}

	//감소 시키는 부분 
	else 
	{
		m_EdgeCol0 -=1;
		if(m_EdgeCol1 <= -100)	  m_EdgeCol1 = -100;
		UpdateData(false);
	}

	// 	if(Cam == INLET)
	// 	{
	// 		theApp.MarkPkg.nPreEdgePara4 =m_EdgeVerPitch;
	// 		pImgScrnView_PRE->GraphicReset();
	// 		//pImgScrnView_FIN->Invalidate(false);
	// 		pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos, pImgScrnView_PRE->m_nVscrollPos, pImgScrnView_PRE->ScrScale);
	// 	}

	if(Cam == CN_PRE)
	{
		theApp.MarkPkg.nPreEdgeCol0 =m_EdgeCol0;
		pImgScrnView_PRE->GraphicReset();
		//pImgScrnView_FIN->Invalidate(false);
		pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos, pImgScrnView_PRE->m_nVscrollPos, pImgScrnView_PRE->ScrScale);
	}
	if(Cam == CN_FINAL)
	{
		theApp.MarkPkg.nFinEdgeCol0 =m_EdgeCol0;
		pImgScrnView_FIN->GraphicReset();
		//pImgScrnView_FIN->Invalidate(false);
		pFrame1->TeachProc.Cam0SetTeachData(pImgScrnView_FIN->m_nHscrollPos, pImgScrnView_FIN->m_nVscrollPos, pImgScrnView_FIN->ScrScale);
	}

	*pResult = 0;
}

void EDGE_BOXSIZE::OnDeltaposSpinCol1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	UpdateData(true);

	if(pNMUpDown->iDelta < 0)
	{
		m_EdgeCol1 +=1;
		if(m_EdgeCol1 >= 100)    m_EdgeCol1 =100;

		UpdateData(false);
	}

	//감소 시키는 부분 
	else 
	{
		m_EdgeCol1 -=1;
		if(m_EdgeCol1 <= -100)	  m_EdgeCol1 = -100;
		UpdateData(false);
	}

	// 	if(Cam == INLET)
	// 	{
	// 		theApp.MarkPkg.nPreEdgePara4 =m_EdgeVerPitch;
	// 		pImgScrnView_PRE->GraphicReset();
	// 		//pImgScrnView_FIN->Invalidate(false);
	// 		pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos, pImgScrnView_PRE->m_nVscrollPos, pImgScrnView_PRE->ScrScale);
	// 	}
	if(Cam == CN_PRE)
	{
		theApp.MarkPkg.nPreEdgeCol1 =m_EdgeCol1;
		pImgScrnView_PRE->GraphicReset();
		//pImgScrnView_FIN->Invalidate(false);
		pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos, pImgScrnView_PRE->m_nVscrollPos, pImgScrnView_PRE->ScrScale);
	}
	if(Cam == CN_FINAL)
	{
		theApp.MarkPkg.nFinEdgeCol1 =m_EdgeCol1;
		pImgScrnView_FIN->GraphicReset();
		//pImgScrnView_FIN->Invalidate(false);
		pFrame1->TeachProc.Cam0SetTeachData(pImgScrnView_FIN->m_nHscrollPos, pImgScrnView_FIN->m_nVscrollPos, pImgScrnView_FIN->ScrScale);
	}

	*pResult = 0;
}

void EDGE_BOXSIZE::OnDeltaposSpinCol2(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	UpdateData(true);

	if(pNMUpDown->iDelta < 0)
	{
		m_EdgeCol2 +=1;
		if(m_EdgeCol2 >= 100)    m_EdgeCol2 =100;

		UpdateData(false);
	}

	//감소 시키는 부분 
	else 
	{
		m_EdgeCol2 -=1;
		if(m_EdgeCol2 <= -100)	  m_EdgeCol2 = -100;
		UpdateData(false);
	}

// 	if(Cam == INLET)
// 	{
// 		theApp.MarkPkg.nPreEdgePara4 =m_EdgeVerPitch;
// 		pImgScrnView_PRE->GraphicReset();
// 		//pImgScrnView_FIN->Invalidate(false);
// 		pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos, pImgScrnView_PRE->m_nVscrollPos, pImgScrnView_PRE->ScrScale);
// 	}
	if(Cam == CN_PRE)
	{
		theApp.MarkPkg.nPreEdgeCol2 =m_EdgeCol2;
		pImgScrnView_PRE->GraphicReset();
		//pImgScrnView_FIN->Invalidate(false);
		pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos, pImgScrnView_PRE->m_nVscrollPos, pImgScrnView_PRE->ScrScale);
	}
	if(Cam == CN_FINAL)
	{
		theApp.MarkPkg.nFinEdgeCol2 =m_EdgeCol2;
		pImgScrnView_FIN->GraphicReset();
		//pImgScrnView_FIN->Invalidate(false);
		pFrame1->TeachProc.Cam0SetTeachData(pImgScrnView_FIN->m_nHscrollPos, pImgScrnView_FIN->m_nVscrollPos, pImgScrnView_FIN->ScrScale);
	}

	*pResult = 0;
}