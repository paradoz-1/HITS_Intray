// MarkOcrCharUnion.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "HITS.h"
#include "MarkOcrCharUnion.h"
#include "afxdialogex.h"


// CMarkOcrCharUnion 대화 상자입니다.

IMPLEMENT_DYNAMIC(CMarkOcrCharUnion, CDialogEx)

CMarkOcrCharUnion::CMarkOcrCharUnion(CWnd* pParent /*=NULL*/)
	: CDialogEx(CMarkOcrCharUnion::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMarkOcrCharUnion)
	for(int i=0; i<9; i++)
	{
		for(int j=0; j<5; j++)
		{
			m_strCharUnion[i][j] = _T("");
		}
		m_bUnionCheck[i] = FALSE;
	}
	//}}AFX_DATA_INIT
}

CMarkOcrCharUnion::~CMarkOcrCharUnion()
{
}

void CMarkOcrCharUnion::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
		//{{AFX_DATA_MAP(CMarkOcrCharUnion)
	DDX_Text(pDX, IDC_UNION1_CHAR1, m_strCharUnion[0][0]);
	DDX_Control(pDX, IDC_UNION1_CHAR1, m_ctrCharUnion[0][0]);
	DDX_Text(pDX, IDC_UNION1_CHAR2, m_strCharUnion[0][1]);
	DDX_Control(pDX, IDC_UNION1_CHAR2, m_ctrCharUnion[0][1]);
	DDX_Text(pDX, IDC_UNION1_CHAR3, m_strCharUnion[0][2]);
	DDX_Control(pDX, IDC_UNION1_CHAR3, m_ctrCharUnion[0][2]);
	DDX_Text(pDX, IDC_UNION1_CHAR4, m_strCharUnion[0][3]);
	DDX_Control(pDX, IDC_UNION1_CHAR4, m_ctrCharUnion[0][3]);
	DDX_Text(pDX, IDC_UNION1_CHAR5, m_strCharUnion[0][4]);
	DDX_Control(pDX, IDC_UNION1_CHAR5, m_ctrCharUnion[0][4]);

	DDX_Text(pDX, IDC_UNION2_CHAR1, m_strCharUnion[1][0]);
	DDX_Control(pDX, IDC_UNION2_CHAR1, m_ctrCharUnion[1][0]);
	DDX_Text(pDX, IDC_UNION2_CHAR2, m_strCharUnion[1][1]);
	DDX_Control(pDX, IDC_UNION2_CHAR2, m_ctrCharUnion[1][1]);
	DDX_Text(pDX, IDC_UNION2_CHAR3, m_strCharUnion[1][2]);
	DDX_Control(pDX, IDC_UNION2_CHAR3, m_ctrCharUnion[1][2]);
	DDX_Text(pDX, IDC_UNION2_CHAR4, m_strCharUnion[1][3]);
	DDX_Control(pDX, IDC_UNION2_CHAR4, m_ctrCharUnion[1][3]);
	DDX_Text(pDX, IDC_UNION2_CHAR5, m_strCharUnion[1][4]);
	DDX_Control(pDX, IDC_UNION2_CHAR5, m_ctrCharUnion[1][4]);

	DDX_Text(pDX, IDC_UNION3_CHAR1, m_strCharUnion[2][0]);
	DDX_Control(pDX, IDC_UNION3_CHAR1, m_ctrCharUnion[2][0]);
	DDX_Text(pDX, IDC_UNION3_CHAR2, m_strCharUnion[2][1]);
	DDX_Control(pDX, IDC_UNION3_CHAR2, m_ctrCharUnion[2][1]);
	DDX_Text(pDX, IDC_UNION3_CHAR3, m_strCharUnion[2][2]);
	DDX_Control(pDX, IDC_UNION3_CHAR3, m_ctrCharUnion[2][2]);
	DDX_Text(pDX, IDC_UNION3_CHAR4, m_strCharUnion[2][3]);
	DDX_Control(pDX, IDC_UNION3_CHAR4, m_ctrCharUnion[2][3]);
	DDX_Text(pDX, IDC_UNION3_CHAR5, m_strCharUnion[2][4]);
	DDX_Control(pDX, IDC_UNION3_CHAR5, m_ctrCharUnion[2][4]);

	DDX_Text(pDX, IDC_UNION4_CHAR1, m_strCharUnion[3][0]);
	DDX_Control(pDX, IDC_UNION4_CHAR1, m_ctrCharUnion[3][0]);
	DDX_Text(pDX, IDC_UNION4_CHAR2, m_strCharUnion[3][1]);
	DDX_Control(pDX, IDC_UNION4_CHAR2, m_ctrCharUnion[3][1]);
	DDX_Text(pDX, IDC_UNION4_CHAR3, m_strCharUnion[3][2]);
	DDX_Control(pDX, IDC_UNION4_CHAR3, m_ctrCharUnion[3][2]);
	DDX_Text(pDX, IDC_UNION4_CHAR4, m_strCharUnion[3][3]);
	DDX_Control(pDX, IDC_UNION4_CHAR4, m_ctrCharUnion[3][3]);
	DDX_Text(pDX, IDC_UNION4_CHAR5, m_strCharUnion[3][4]);
	DDX_Control(pDX, IDC_UNION4_CHAR5, m_ctrCharUnion[3][4]);

	DDX_Text(pDX, IDC_UNION5_CHAR1, m_strCharUnion[4][0]);
	DDX_Control(pDX, IDC_UNION5_CHAR1, m_ctrCharUnion[4][0]);
	DDX_Text(pDX, IDC_UNION5_CHAR2, m_strCharUnion[4][1]);
	DDX_Control(pDX, IDC_UNION5_CHAR2, m_ctrCharUnion[4][1]);
	DDX_Text(pDX, IDC_UNION5_CHAR3, m_strCharUnion[4][2]);
	DDX_Control(pDX, IDC_UNION5_CHAR3, m_ctrCharUnion[4][2]);
	DDX_Text(pDX, IDC_UNION5_CHAR4, m_strCharUnion[4][3]);
	DDX_Control(pDX, IDC_UNION5_CHAR4, m_ctrCharUnion[4][3]);
	DDX_Text(pDX, IDC_UNION5_CHAR5, m_strCharUnion[4][4]);
	DDX_Control(pDX, IDC_UNION5_CHAR5, m_ctrCharUnion[4][4]);

	DDX_Text(pDX, IDC_UNION6_CHAR1, m_strCharUnion[5][0]);
	DDX_Control(pDX, IDC_UNION6_CHAR1, m_ctrCharUnion[5][0]);
	DDX_Text(pDX, IDC_UNION6_CHAR2, m_strCharUnion[5][1]);
	DDX_Control(pDX, IDC_UNION6_CHAR2, m_ctrCharUnion[5][1]);
	DDX_Text(pDX, IDC_UNION6_CHAR3, m_strCharUnion[5][2]);
	DDX_Control(pDX, IDC_UNION6_CHAR3, m_ctrCharUnion[5][2]);
	DDX_Text(pDX, IDC_UNION6_CHAR4, m_strCharUnion[5][3]);
	DDX_Control(pDX, IDC_UNION6_CHAR4, m_ctrCharUnion[5][3]);
	DDX_Text(pDX, IDC_UNION6_CHAR5, m_strCharUnion[5][4]);
	DDX_Control(pDX, IDC_UNION6_CHAR5, m_ctrCharUnion[5][4]);

	DDX_Text(pDX, IDC_UNION7_CHAR1, m_strCharUnion[6][0]);
	DDX_Control(pDX, IDC_UNION7_CHAR1, m_ctrCharUnion[6][0]);
	DDX_Text(pDX, IDC_UNION7_CHAR2, m_strCharUnion[6][1]);
	DDX_Control(pDX, IDC_UNION7_CHAR2, m_ctrCharUnion[6][1]);
	DDX_Text(pDX, IDC_UNION7_CHAR3, m_strCharUnion[6][2]);
	DDX_Control(pDX, IDC_UNION7_CHAR3, m_ctrCharUnion[6][2]);
	DDX_Text(pDX, IDC_UNION7_CHAR4, m_strCharUnion[6][3]);
	DDX_Control(pDX, IDC_UNION7_CHAR4, m_ctrCharUnion[6][3]);
	DDX_Text(pDX, IDC_UNION7_CHAR5, m_strCharUnion[6][4]);
	DDX_Control(pDX, IDC_UNION7_CHAR5, m_ctrCharUnion[6][4]);

	DDX_Text(pDX, IDC_UNION8_CHAR1, m_strCharUnion[7][0]);
	DDX_Control(pDX, IDC_UNION8_CHAR1, m_ctrCharUnion[7][0]);
	DDX_Text(pDX, IDC_UNION8_CHAR2, m_strCharUnion[7][1]);
	DDX_Control(pDX, IDC_UNION8_CHAR2, m_ctrCharUnion[7][1]);
	DDX_Text(pDX, IDC_UNION8_CHAR3, m_strCharUnion[7][2]);
	DDX_Control(pDX, IDC_UNION8_CHAR3, m_ctrCharUnion[7][2]);
	DDX_Text(pDX, IDC_UNION8_CHAR4, m_strCharUnion[7][3]);
	DDX_Control(pDX, IDC_UNION8_CHAR4, m_ctrCharUnion[7][3]);
	DDX_Text(pDX, IDC_UNION8_CHAR5, m_strCharUnion[7][4]);
	DDX_Control(pDX, IDC_UNION8_CHAR5, m_ctrCharUnion[7][4]);

	DDX_Text(pDX, IDC_UNION9_CHAR1, m_strCharUnion[8][0]);
	DDX_Control(pDX, IDC_UNION9_CHAR1, m_ctrCharUnion[8][0]);
	DDX_Text(pDX, IDC_UNION9_CHAR2, m_strCharUnion[8][1]);
	DDX_Control(pDX, IDC_UNION9_CHAR2, m_ctrCharUnion[8][1]);
	DDX_Text(pDX, IDC_UNION9_CHAR3, m_strCharUnion[8][2]);
	DDX_Control(pDX, IDC_UNION9_CHAR3, m_ctrCharUnion[8][2]);
	DDX_Text(pDX, IDC_UNION9_CHAR4, m_strCharUnion[8][3]);
	DDX_Control(pDX, IDC_UNION9_CHAR4, m_ctrCharUnion[8][3]);
	DDX_Text(pDX, IDC_UNION9_CHAR5, m_strCharUnion[8][4]);
	DDX_Control(pDX, IDC_UNION9_CHAR5, m_ctrCharUnion[8][4]);

	DDX_Check(pDX, IDC_CHECK_UNION1, m_bUnionCheck[0]);
	DDX_Check(pDX, IDC_CHECK_UNION2, m_bUnionCheck[1]);
	DDX_Check(pDX, IDC_CHECK_UNION3, m_bUnionCheck[2]);
	DDX_Check(pDX, IDC_CHECK_UNION4, m_bUnionCheck[3]);
	DDX_Check(pDX, IDC_CHECK_UNION5, m_bUnionCheck[4]);
	DDX_Check(pDX, IDC_CHECK_UNION6, m_bUnionCheck[5]);
	DDX_Check(pDX, IDC_CHECK_UNION7, m_bUnionCheck[6]);
	DDX_Check(pDX, IDC_CHECK_UNION8, m_bUnionCheck[7]);
	DDX_Check(pDX, IDC_CHECK_UNION9, m_bUnionCheck[8]);
	
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMarkOcrCharUnion, CDialogEx)
	//{{AFX_MSG_MAP(CMarkOcrCharUnion)
	ON_BN_CLICKED(IDD_SAVE, OnSave)
	ON_BN_CLICKED(IDC_CLOSE, OnClose)
	ON_BN_CLICKED(IDC_CHECK_UNION1, OnCheckUnion1)
	ON_BN_CLICKED(IDC_CHECK_UNION2, OnCheckUnion2)
	ON_BN_CLICKED(IDC_CHECK_UNION3, OnCheckUnion3)
	ON_BN_CLICKED(IDC_CHECK_UNION4, OnCheckUnion4)
	ON_BN_CLICKED(IDC_CHECK_UNION5, OnCheckUnion5)
	ON_BN_CLICKED(IDC_CHECK_UNION6, OnCheckUnion6)
	ON_BN_CLICKED(IDC_CHECK_UNION7, OnCheckUnion7)
	ON_BN_CLICKED(IDC_CHECK_UNION8, OnCheckUnion8)
	ON_BN_CLICKED(IDC_CHECK_UNION9, OnCheckUnion9)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


// CMarkOcrCharUnion 메시지 처리기입니다.
void CMarkOcrCharUnion::OnSave() 
{
	UpdateData(TRUE);

	for(int i=0; i<9; i++)
	{
		for(int j=0; j<5; j++)
		{
			pFrame1->m_strCharUnion[i][j] = m_strCharUnion[i][j];
		}
		pFrame1->m_bUnionCheck[i] = m_bUnionCheck[i];
	}
	
}

void CMarkOcrCharUnion::OnClose() 
{
	DestroyWindow();
	if(pFrame1->ParaWindow.pMarkEdgeParaDlg->m_OcrUnionDlg != NULL)
	{
		delete pFrame1->ParaWindow.pMarkEdgeParaDlg->m_OcrUnionDlg;
		pFrame1->ParaWindow.pMarkEdgeParaDlg->m_OcrUnionDlg =NULL;
	}
	
}

BOOL CMarkOcrCharUnion::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	DataUpdate();
	Controlinitial();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CMarkOcrCharUnion::OnCheckUnion1() 
{
	UpdateData(TRUE);
	if(m_bUnionCheck[0] == FALSE)
	{
		m_ctrCharUnion[0][0].EnableWindow(FALSE);
		m_ctrCharUnion[0][1].EnableWindow(FALSE);
		m_ctrCharUnion[0][2].EnableWindow(FALSE);
		m_ctrCharUnion[0][3].EnableWindow(FALSE);
		m_ctrCharUnion[0][4].EnableWindow(FALSE);
	}
	else
	{
		m_ctrCharUnion[0][0].EnableWindow(TRUE);
		m_ctrCharUnion[0][1].EnableWindow(TRUE);
		m_ctrCharUnion[0][2].EnableWindow(TRUE);
		m_ctrCharUnion[0][3].EnableWindow(TRUE);
		m_ctrCharUnion[0][4].EnableWindow(TRUE);
	}
//	UpdateData(FALSE);
}

void CMarkOcrCharUnion::OnCheckUnion2() 
{
	UpdateData(TRUE);
	if(m_bUnionCheck[1] == FALSE)
	{
		m_ctrCharUnion[1][0].EnableWindow(FALSE);
		m_ctrCharUnion[1][1].EnableWindow(FALSE);
		m_ctrCharUnion[1][2].EnableWindow(FALSE);
		m_ctrCharUnion[1][3].EnableWindow(FALSE);
		m_ctrCharUnion[1][4].EnableWindow(FALSE);
	}
	else
	{
		m_ctrCharUnion[1][0].EnableWindow(TRUE);
		m_ctrCharUnion[1][1].EnableWindow(TRUE);
		m_ctrCharUnion[1][2].EnableWindow(TRUE);
		m_ctrCharUnion[1][3].EnableWindow(TRUE);
		m_ctrCharUnion[1][4].EnableWindow(TRUE);
	}	
}

void CMarkOcrCharUnion::OnCheckUnion3() 
{
	UpdateData(TRUE);
	if(m_bUnionCheck[2] == FALSE)
	{
		m_ctrCharUnion[2][0].EnableWindow(FALSE);
		m_ctrCharUnion[2][1].EnableWindow(FALSE);
		m_ctrCharUnion[2][2].EnableWindow(FALSE);
		m_ctrCharUnion[2][3].EnableWindow(FALSE);
		m_ctrCharUnion[2][4].EnableWindow(FALSE);
	}
	else
	{
		m_ctrCharUnion[2][0].EnableWindow(TRUE);
		m_ctrCharUnion[2][1].EnableWindow(TRUE);
		m_ctrCharUnion[2][2].EnableWindow(TRUE);
		m_ctrCharUnion[2][3].EnableWindow(TRUE);
		m_ctrCharUnion[2][4].EnableWindow(TRUE);
	}
}

void CMarkOcrCharUnion::OnCheckUnion4() 
{
	UpdateData(TRUE);
	if(m_bUnionCheck[3] == FALSE)
	{
		m_ctrCharUnion[3][0].EnableWindow(FALSE);
		m_ctrCharUnion[3][1].EnableWindow(FALSE);
		m_ctrCharUnion[3][2].EnableWindow(FALSE);
		m_ctrCharUnion[3][3].EnableWindow(FALSE);
		m_ctrCharUnion[3][4].EnableWindow(FALSE);
	}
	else
	{
		m_ctrCharUnion[3][0].EnableWindow(TRUE);
		m_ctrCharUnion[3][1].EnableWindow(TRUE);
		m_ctrCharUnion[3][2].EnableWindow(TRUE);
		m_ctrCharUnion[3][3].EnableWindow(TRUE);
		m_ctrCharUnion[3][4].EnableWindow(TRUE);
	}
}

void CMarkOcrCharUnion::OnCheckUnion5() 
{
	UpdateData(TRUE);
	if(m_bUnionCheck[4] == FALSE)
	{
		m_ctrCharUnion[4][0].EnableWindow(FALSE);
		m_ctrCharUnion[4][1].EnableWindow(FALSE);
		m_ctrCharUnion[4][2].EnableWindow(FALSE);
		m_ctrCharUnion[4][3].EnableWindow(FALSE);
		m_ctrCharUnion[4][4].EnableWindow(FALSE);
	}
	else
	{
		m_ctrCharUnion[4][0].EnableWindow(TRUE);
		m_ctrCharUnion[4][1].EnableWindow(TRUE);
		m_ctrCharUnion[4][2].EnableWindow(TRUE);
		m_ctrCharUnion[4][3].EnableWindow(TRUE);
		m_ctrCharUnion[4][4].EnableWindow(TRUE);
	}
}

void CMarkOcrCharUnion::OnCheckUnion6() 
{
	UpdateData(TRUE);
	if(m_bUnionCheck[5] == FALSE)
	{
		m_ctrCharUnion[5][0].EnableWindow(FALSE);
		m_ctrCharUnion[5][1].EnableWindow(FALSE);
		m_ctrCharUnion[5][2].EnableWindow(FALSE);
		m_ctrCharUnion[5][3].EnableWindow(FALSE);
		m_ctrCharUnion[5][4].EnableWindow(FALSE);
	}
	else
	{
		m_ctrCharUnion[5][0].EnableWindow(TRUE);
		m_ctrCharUnion[5][1].EnableWindow(TRUE);
		m_ctrCharUnion[5][2].EnableWindow(TRUE);
		m_ctrCharUnion[5][3].EnableWindow(TRUE);
		m_ctrCharUnion[5][4].EnableWindow(TRUE);
	}
}

void CMarkOcrCharUnion::OnCheckUnion7() 
{
	UpdateData(TRUE);
	if(m_bUnionCheck[6] == FALSE)
	{
		m_ctrCharUnion[6][0].EnableWindow(FALSE);
		m_ctrCharUnion[6][1].EnableWindow(FALSE);
		m_ctrCharUnion[6][2].EnableWindow(FALSE);
		m_ctrCharUnion[6][3].EnableWindow(FALSE);
		m_ctrCharUnion[6][4].EnableWindow(FALSE);
	}
	else
	{
		m_ctrCharUnion[6][0].EnableWindow(TRUE);
		m_ctrCharUnion[6][1].EnableWindow(TRUE);
		m_ctrCharUnion[6][2].EnableWindow(TRUE);
		m_ctrCharUnion[6][3].EnableWindow(TRUE);
		m_ctrCharUnion[6][4].EnableWindow(TRUE);
	}
}

void CMarkOcrCharUnion::OnCheckUnion8() 
{
	UpdateData(TRUE);
	if(m_bUnionCheck[7] == FALSE)
	{
		m_ctrCharUnion[7][0].EnableWindow(FALSE);
		m_ctrCharUnion[7][1].EnableWindow(FALSE);
		m_ctrCharUnion[7][2].EnableWindow(FALSE);
		m_ctrCharUnion[7][3].EnableWindow(FALSE);
		m_ctrCharUnion[7][4].EnableWindow(FALSE);
	}
	else
	{
		m_ctrCharUnion[7][0].EnableWindow(TRUE);
		m_ctrCharUnion[7][1].EnableWindow(TRUE);
		m_ctrCharUnion[7][2].EnableWindow(TRUE);
		m_ctrCharUnion[7][3].EnableWindow(TRUE);
		m_ctrCharUnion[7][4].EnableWindow(TRUE);
	}
}

void CMarkOcrCharUnion::OnCheckUnion9() 
{
	UpdateData(TRUE);
	if(m_bUnionCheck[8] == FALSE)
	{
		m_ctrCharUnion[8][0].EnableWindow(FALSE);
		m_ctrCharUnion[8][1].EnableWindow(FALSE);
		m_ctrCharUnion[8][2].EnableWindow(FALSE);
		m_ctrCharUnion[8][3].EnableWindow(FALSE);
		m_ctrCharUnion[8][4].EnableWindow(FALSE);
	}
	else
	{
		m_ctrCharUnion[8][0].EnableWindow(TRUE);
		m_ctrCharUnion[8][1].EnableWindow(TRUE);
		m_ctrCharUnion[8][2].EnableWindow(TRUE);
		m_ctrCharUnion[8][3].EnableWindow(TRUE);
		m_ctrCharUnion[8][4].EnableWindow(TRUE);
	}
}

void CMarkOcrCharUnion::Controlinitial()
{
	UpdateData(TRUE);
	if(m_bUnionCheck[0] == FALSE)
	{
		m_ctrCharUnion[0][0].EnableWindow(FALSE);
		m_ctrCharUnion[0][1].EnableWindow(FALSE);
		m_ctrCharUnion[0][2].EnableWindow(FALSE);
		m_ctrCharUnion[0][3].EnableWindow(FALSE);
		m_ctrCharUnion[0][4].EnableWindow(FALSE);
	}
	else
	{
		m_ctrCharUnion[0][0].EnableWindow(TRUE);
		m_ctrCharUnion[0][1].EnableWindow(TRUE);
		m_ctrCharUnion[0][2].EnableWindow(TRUE);
		m_ctrCharUnion[0][3].EnableWindow(TRUE);
		m_ctrCharUnion[0][4].EnableWindow(TRUE);
	}

	if(m_bUnionCheck[1] == FALSE)
	{
		m_ctrCharUnion[1][0].EnableWindow(FALSE);
		m_ctrCharUnion[1][1].EnableWindow(FALSE);
		m_ctrCharUnion[1][2].EnableWindow(FALSE);
		m_ctrCharUnion[1][3].EnableWindow(FALSE);
		m_ctrCharUnion[1][4].EnableWindow(FALSE);
	}
	else
	{
		m_ctrCharUnion[1][0].EnableWindow(TRUE);
		m_ctrCharUnion[1][1].EnableWindow(TRUE);
		m_ctrCharUnion[1][2].EnableWindow(TRUE);
		m_ctrCharUnion[1][3].EnableWindow(TRUE);
		m_ctrCharUnion[1][4].EnableWindow(TRUE);
	}	

	if(m_bUnionCheck[2] == FALSE)
	{
		m_ctrCharUnion[2][0].EnableWindow(FALSE);
		m_ctrCharUnion[2][1].EnableWindow(FALSE);
		m_ctrCharUnion[2][2].EnableWindow(FALSE);
		m_ctrCharUnion[2][3].EnableWindow(FALSE);
		m_ctrCharUnion[2][4].EnableWindow(FALSE);
	}
	else
	{
		m_ctrCharUnion[2][0].EnableWindow(TRUE);
		m_ctrCharUnion[2][1].EnableWindow(TRUE);
		m_ctrCharUnion[2][2].EnableWindow(TRUE);
		m_ctrCharUnion[2][3].EnableWindow(TRUE);
		m_ctrCharUnion[2][4].EnableWindow(TRUE);
	}

	if(m_bUnionCheck[3] == FALSE)
	{
		m_ctrCharUnion[3][0].EnableWindow(FALSE);
		m_ctrCharUnion[3][1].EnableWindow(FALSE);
		m_ctrCharUnion[3][2].EnableWindow(FALSE);
		m_ctrCharUnion[3][3].EnableWindow(FALSE);
		m_ctrCharUnion[3][4].EnableWindow(FALSE);
	}
	else
	{
		m_ctrCharUnion[3][0].EnableWindow(TRUE);
		m_ctrCharUnion[3][1].EnableWindow(TRUE);
		m_ctrCharUnion[3][2].EnableWindow(TRUE);
		m_ctrCharUnion[3][3].EnableWindow(TRUE);
		m_ctrCharUnion[3][4].EnableWindow(TRUE);
	}

	if(m_bUnionCheck[4] == FALSE)
	{
		m_ctrCharUnion[4][0].EnableWindow(FALSE);
		m_ctrCharUnion[4][1].EnableWindow(FALSE);
		m_ctrCharUnion[4][2].EnableWindow(FALSE);
		m_ctrCharUnion[4][3].EnableWindow(FALSE);
		m_ctrCharUnion[4][4].EnableWindow(FALSE);
	}
	else
	{
		m_ctrCharUnion[4][0].EnableWindow(TRUE);
		m_ctrCharUnion[4][1].EnableWindow(TRUE);
		m_ctrCharUnion[4][2].EnableWindow(TRUE);
		m_ctrCharUnion[4][3].EnableWindow(TRUE);
		m_ctrCharUnion[4][4].EnableWindow(TRUE);
	}

	if(m_bUnionCheck[5] == FALSE)
	{
		m_ctrCharUnion[5][0].EnableWindow(FALSE);
		m_ctrCharUnion[5][1].EnableWindow(FALSE);
		m_ctrCharUnion[5][2].EnableWindow(FALSE);
		m_ctrCharUnion[5][3].EnableWindow(FALSE);
		m_ctrCharUnion[5][4].EnableWindow(FALSE);
	}
	else
	{
		m_ctrCharUnion[5][0].EnableWindow(TRUE);
		m_ctrCharUnion[5][1].EnableWindow(TRUE);
		m_ctrCharUnion[5][2].EnableWindow(TRUE);
		m_ctrCharUnion[5][3].EnableWindow(TRUE);
		m_ctrCharUnion[5][4].EnableWindow(TRUE);
	}

	if(m_bUnionCheck[6] == FALSE)
	{
		m_ctrCharUnion[6][0].EnableWindow(FALSE);
		m_ctrCharUnion[6][1].EnableWindow(FALSE);
		m_ctrCharUnion[6][2].EnableWindow(FALSE);
		m_ctrCharUnion[6][3].EnableWindow(FALSE);
		m_ctrCharUnion[6][4].EnableWindow(FALSE);
	}
	else
	{
		m_ctrCharUnion[6][0].EnableWindow(TRUE);
		m_ctrCharUnion[6][1].EnableWindow(TRUE);
		m_ctrCharUnion[6][2].EnableWindow(TRUE);
		m_ctrCharUnion[6][3].EnableWindow(TRUE);
		m_ctrCharUnion[6][4].EnableWindow(TRUE);
	}

	if(m_bUnionCheck[7] == FALSE)
	{
		m_ctrCharUnion[7][0].EnableWindow(FALSE);
		m_ctrCharUnion[7][1].EnableWindow(FALSE);
		m_ctrCharUnion[7][2].EnableWindow(FALSE);
		m_ctrCharUnion[7][3].EnableWindow(FALSE);
		m_ctrCharUnion[7][4].EnableWindow(FALSE);
	}
	else
	{
		m_ctrCharUnion[7][0].EnableWindow(TRUE);
		m_ctrCharUnion[7][1].EnableWindow(TRUE);
		m_ctrCharUnion[7][2].EnableWindow(TRUE);
		m_ctrCharUnion[7][3].EnableWindow(TRUE);
		m_ctrCharUnion[7][4].EnableWindow(TRUE);
	}

	if(m_bUnionCheck[8] == FALSE)
	{
		m_ctrCharUnion[8][0].EnableWindow(FALSE);
		m_ctrCharUnion[8][1].EnableWindow(FALSE);
		m_ctrCharUnion[8][2].EnableWindow(FALSE);
		m_ctrCharUnion[8][3].EnableWindow(FALSE);
		m_ctrCharUnion[8][4].EnableWindow(FALSE);
	}
	else
	{
		m_ctrCharUnion[8][0].EnableWindow(TRUE);
		m_ctrCharUnion[8][1].EnableWindow(TRUE);
		m_ctrCharUnion[8][2].EnableWindow(TRUE);
		m_ctrCharUnion[8][3].EnableWindow(TRUE);
		m_ctrCharUnion[8][4].EnableWindow(TRUE);
	}

	for(int i=0; i<9; i++)
	{
		for(int j=0; j<5; j++)
		{
			m_ctrCharUnion[i][j].SetLimitText(1);
		}
	}
}

void CMarkOcrCharUnion::DataUpdate()
{
	for(int i=0; i<9; i++)
	{
		for(int j=0; j<5; j++)
		{
			m_strCharUnion[i][j] = pFrame1->m_strCharUnion[i][j];
		}
		m_bUnionCheck[i] = pFrame1->m_bUnionCheck[i];
	}

	UpdateData(FALSE);
}