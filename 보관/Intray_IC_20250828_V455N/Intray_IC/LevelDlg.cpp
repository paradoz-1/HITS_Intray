// LevelDlg.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "LevelDlg.h"
#include "HitsDoc.h"
#include "HitsView.h"
#include "MainFrm.h"
#include "ErrorDlg.h"
#include "LevelChange.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLevelDlg dialog

CLevelDlg::CLevelDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CLevelDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLevelDlg)
	m_NowLevel = -1;
	m_chPass = _T("");
	//}}AFX_DATA_INIT
}


void CLevelDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLevelDlg)
	DDX_Control(pDX, IDC_CHANGE_LEVEL, m_ChangeLevel);
	DDX_Control(pDX, IDOK, m_Ok);
	DDX_Control(pDX, IDC_STATIC1, m_Password);
	DDX_Control(pDX, IDC_STATIC2, m_LevelSelect);
	DDX_Radio(pDX, IDC_OPER_LEVEL1, m_NowLevel);
	DDX_Text(pDX, IDC_EDIT_PASS, m_chPass);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLevelDlg, CDialog)
	//{{AFX_MSG_MAP(CLevelDlg)
	ON_BN_CLICKED(IDC_CHANGE_LEVEL, OnChangeLevel)
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLevelDlg message handlers

BOOL CLevelDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	// TODO: Add extra initialization here
	m_pBmp = NULL;
	//SetBitmap(IDB_PANNEL_BK);
	//pDoc1->ReadPassFile();
	m_NowLevel=pFrame1->nOperationLevel;
	
	m_Password.SetFontBold(TRUE);
	m_Password.SetTextColor(F_MAGENTA);

	m_LevelSelect.SetFontBold(TRUE);
	m_LevelSelect.SetTextColor(F_MAGENTA);

	m_bmpChangeLevel.LoadBitmap(IDB_CHANELEVEL);
	m_ChangeLevel.SetBitmap(m_bmpChangeLevel);

	m_bmpOk.LoadBitmap(IDB_OK);
	m_Ok.SetBitmap(m_bmpOk);

	
	UpdateData(false);
	Passdlg.ReadPassFile();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CLevelDlg::OnChangeLevel() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
	//CErrorDlg dlg;
	CString strOrigPasswd;	

  //strOrigPasswd.Compare( m_strPasswd ) 

    if(m_NowLevel ==0){
	//	if(m_chPass == Passdlg.strpass.chLevel0){
		strOrigPasswd = Passdlg.strpass.chLevel0;
		if(0 ==m_chPass.Compare(strOrigPasswd)){

// 			pFrame1->AutoProc.PreAutoRunStop();
// 			pFrame1->AutoProc.FinAutoRunStop();	

			pFrame1->nOperationLevel=0;
//			AfxMessageBox("Success! Level Change");

//////////////////////////////////////////////////////////////////////////
			
			
//////////////////////////////////////////////////////////////////////////
			OnOK();
			CLevelChange* pParent = (CLevelChange*)GetParent();
			pParent->Ok();

		}
		else{
			AfxMessageBox("Password is not correct");

			
		}
	}
	else if(m_NowLevel ==1){
		//if(m_chPass == Passdlg.strpass.chLevel1) {
		strOrigPasswd = Passdlg.strpass.chLevel1;
		if(0 == m_chPass.Compare(strOrigPasswd) ){

// 			pFrame1->AutoProc.PreAutoRunStop();
// 			pFrame1->AutoProc.FinAutoRunStop();	

			pFrame1->nOperationLevel=1;
//			AfxMessageBox("Success! Level Change");
//////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////
			OnOK();
			CLevelChange* pParent = (CLevelChange*)GetParent();
			pParent->Ok();
		}
		else{
			AfxMessageBox("Password is not correct");
		}
	}
	else if(m_NowLevel ==2){
	//	if(m_chPass == Passdlg.strpass.chLevel2) {
		strOrigPasswd = Passdlg.strpass.chLevel2;
		if(0 == m_chPass.Compare(strOrigPasswd)) {

// 			pFrame1->AutoProc.PreAutoRunStop();
// 			pFrame1->AutoProc.FinAutoRunStop();	

			pFrame1->nOperationLevel=2;
//			AfxMessageBox("Success! Level Change");
//////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////
			OnOK();
			CLevelChange* pParent = (CLevelChange*)GetParent();
			pParent->Ok();
		}
		else{
			AfxMessageBox("Password is not correct");
		}
	}
	else if(m_NowLevel ==3){
		if(m_chPass == "hits") {
					pFrame1->AutoProc.PreAutoRunStop();
			pFrame1->AutoProc.FinAutoRunStop();	

			pFrame1->nOperationLevel=3;
//			AfxMessageBox("Success! Level Change");
//////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////
			OnOK();
			CLevelChange* pParent = (CLevelChange*)GetParent();
			pParent->Ok();
		}
		else{
			AfxMessageBox("Password is not correct");
		}
	}
}


bool CLevelDlg::SetBitmap(UINT ID)
{
	BOOL bResult = true;
	LockWindowUpdate();
	if (m_pBmp != NULL)
	{
		m_pBmp->DeleteObject();
		delete m_pBmp;
		m_pBmp = NULL;
	}

	m_pBmp = new CBitmap();
	bResult = m_pBmp->LoadBitmap(ID);
	UnlockWindowUpdate();
	bResult = false;
	return false;
}

HBRUSH CLevelDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here
	if(nCtlColor==CTLCOLOR_DLG)
	return hbr;
	
	else if(nCtlColor ==CTLCOLOR_STATIC )
	{
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)::GetStockObject(NULL_BRUSH);
		return hbr;
	}	
	// TODO: Return a different brush if the default is not desired
	return hbr;
}

void CLevelDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	if (m_pBmp)
	{
		m_pBmp->DeleteObject();
		delete m_pBmp;
		m_pBmp = NULL;

	}
	
}

void CLevelDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	CRect rect;
	GetClientRect(&rect);
	dc.SetBkMode(TRANSPARENT);
	if (m_pBmp != NULL)
	{
		BITMAP bm;
		CDC dcMem;
		VERIFY(m_pBmp->GetObject(sizeof(BITMAP), (LPVOID)&bm));
		dcMem.CreateCompatibleDC(NULL);
		CBitmap* pOldBitmap = dcMem.SelectObject(m_pBmp);
		
		for (register int nX = 0; nX < rect.Width(); nX += bm.bmWidth)
			for (register int nY = 0; nY < rect.Height(); nY += bm.bmHeight)
				dc.BitBlt(nX, nY, bm.bmWidth, bm.bmHeight, &dcMem, 0, 0, SRCCOPY);
			
			dcMem.SelectObject(pOldBitmap);
	}	
	// Do not call CDialog::OnPaint() for painting messages
}
