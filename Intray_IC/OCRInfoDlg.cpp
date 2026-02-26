// OCRInfoDlg.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "OCRInfoDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// COCRInfoDlg dialog


COCRInfoDlg::COCRInfoDlg(CWnd* pParent /*=NULL*/)
	: CDialog(COCRInfoDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(COCRInfoDlg)
	m_MaxCharHeight = 0;
	m_MaxCharWidth = 0;
	m_MinCharHeight = 0;
	m_MinCharWidth = 0;
	m_TeachChar = _T("");
	m_chkBlackonWhite = FALSE;
	m_chkWhiteonBlack = FALSE;
	m_charSpace = 0;
	m_charThresh = 0;
	m_inspLineNum = 0;
	//}}AFX_DATA_INIT
}


void COCRInfoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COCRInfoDlg)
	DDX_Control(pDX, IDC_SLIDER, m_slider);
	DDX_Text(pDX, IDC_MAX_CHAR_HEIGHT, m_MaxCharHeight);
	DDX_Text(pDX, IDC_MAX_CHAR_WIDTH, m_MaxCharWidth);
	DDX_Text(pDX, IDC_MIN_CHAR_HEIGHT, m_MinCharHeight);
	DDX_Text(pDX, IDC_MIN_CHAR_WIDTH, m_MinCharWidth);
	DDX_Text(pDX, IDC_EDIT_TEACHING_CHAR, m_TeachChar);
	DDX_Check(pDX, IDC_CHK_BLACKONWHITE, m_chkBlackonWhite);
	DDX_Check(pDX, IDC_CHK_WHITEONBLACK, m_chkWhiteonBlack);
	DDX_Text(pDX, IDC_EDIT_CHAR_SPACE, m_charSpace);
	DDX_Text(pDX, IDC_EDIT_CHAR_THRES, m_charThresh);
	DDX_Text(pDX, IDC_EDIT_INSP_LINE_NUM, m_inspLineNum);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(COCRInfoDlg, CDialog)
	//{{AFX_MSG_MAP(COCRInfoDlg)
	ON_WM_SYSCOMMAND()
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MIN_CHAR_WIDTH, OnDeltaposSpinMinCharWidth)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MIN_CHAR_HEIGHT, OnDeltaposSpinMinCharHeight)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAX_CHAR_WIDTH, OnDeltaposSpinMaxCharWidth)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAX_CHAR_HEIGHT, OnDeltaposSpinMaxCharHeight)
	ON_BN_CLICKED(IDC_CHK_BLACKONWHITE, OnChkBlackonwhite)
	ON_BN_CLICKED(IDC_CHK_WHITEONBLACK, OnChkWhiteonblack)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CHAR_SPACE, OnDeltaposSpinCharSpace)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_INSP_LINE_NUM, OnDeltaposSpinInspLineNum)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_INSP_LINE_NUM2, OnDeltaposSpinInspLineNum2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// COCRInfoDlg message handlers

BEGIN_EVENTSINK_MAP(COCRInfoDlg, CDialog)
    //{{AFX_EVENTSINK_MAP(COCRInfoDlg)
	ON_EVENT(COCRInfoDlg, IDC_APPLY, -600 /* Click */, OnClickApply, VTS_NONE)
	ON_EVENT(COCRInfoDlg, IDC_FINISH, -600 /* Click */, OnClickFinish, VTS_NONE)
	ON_EVENT(COCRInfoDlg, IDC_FM_LABEL_WHITEONBLACK, -600 /* Click */, OnClickFmLabelWhiteonblack, VTS_NONE)
	ON_EVENT(COCRInfoDlg, IDC_FM_LABEL_BLACKONWHITE, -600 /* Click */, OnClickFmLabelBlackonwhite, VTS_NONE)
	ON_EVENT(COCRInfoDlg, IDC_DEFAULT, -600 /* Click */, OnClickDefault, VTS_NONE)
	ON_EVENT(COCRInfoDlg, IDC_FONT_SAVE, -600 /* Click */, OnClickFontSave, VTS_NONE)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

void COCRInfoDlg::OnClickApply() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);


	
}


void COCRInfoDlg::OnClickFinish() 
{
	// TODO: Add your control notification handler code here
	DestroyWindow();
//	if(pImgScrnView_PRE->pChildFrame->OcrInfoDlg != NULL)    delete pImgScrnView_PRE->pChildFrame->OcrInfoDlg;
//	pImgScrnView_PRE->pChildFrame->OcrInfoDlg =NULL;
	
}


void COCRInfoDlg::OnSysCommand(UINT nID, LPARAM lParam) 
{
	// TODO: Add your message handler code here and/or call default
	if(nID == SC_CLOSE)
	{
		DestroyWindow();

	//	if(pImgScrnView_PRE->pChildFrame->OcrInfoDlg != NULL)    delete pImgScrnView_PRE->pChildFrame->OcrInfoDlg;
	//	pImgScrnView_PRE->pChildFrame->OcrInfoDlg=NULL;

		return;
	}	

	CDialog::OnSysCommand(nID, lParam);

}


BOOL COCRInfoDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	


	UpdateData(false);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void COCRInfoDlg::OnDeltaposSpinMinCharWidth(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_MIN_CHAR_WIDTH, this);
	*pResult = 0;
}

void COCRInfoDlg::OnDeltaposSpinMinCharHeight(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_MIN_CHAR_HEIGHT, this);
	
	*pResult = 0;
}

void COCRInfoDlg::OnDeltaposSpinMaxCharWidth(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
		pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_MAX_CHAR_WIDTH, this);

	*pResult = 0;
}

void COCRInfoDlg::OnDeltaposSpinMaxCharHeight(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
		pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_MAX_CHAR_HEIGHT, this);

	*pResult = 0;
}

void COCRInfoDlg::OnChkBlackonwhite() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);   

	m_chkBlackonWhite =true;
	m_chkWhiteonBlack =false;

	UpdateData(false);
}

void COCRInfoDlg::OnChkWhiteonblack() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);   

	m_chkBlackonWhite =false;
	m_chkWhiteonBlack =true;
	
	UpdateData(false);	
}

void COCRInfoDlg::OnClickFmLabelWhiteonblack() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);    

	m_chkBlackonWhite =false;
	m_chkWhiteonBlack =true;

	UpdateData(false);	
}

void COCRInfoDlg::OnClickFmLabelBlackonwhite() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);   

	m_chkBlackonWhite =true;
	m_chkWhiteonBlack =false;

	UpdateData(false);	
}

void COCRInfoDlg::OnDeltaposSpinCharSpace(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_EDIT_CHAR_SPACE, this);

	*pResult = 0;
}

void COCRInfoDlg::OnDeltaposSpinInspLineNum(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_EDIT_INSP_LINE_NUM, this);
	
	*pResult = 0;
}

void COCRInfoDlg::OnDeltaposSpinInspLineNum2(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc2(pNMUpDown, IDC_EDIT_CHAR_THRES, this);
	
	*pResult = 0;
}

void COCRInfoDlg::OnClickDefault() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);    

	m_MinCharWidth  =10;
	m_MinCharHeight =10;
	m_MaxCharWidth  =100;
	m_MaxCharHeight =100;
	
	m_chkBlackonWhite =false;
	m_chkWhiteonBlack =true;

	m_charSpace   =3;
	m_inspLineNum =1;
	m_charThresh  =100;	

	UpdateData(false);

}



void COCRInfoDlg::OnClickFontSave() 
{

}
