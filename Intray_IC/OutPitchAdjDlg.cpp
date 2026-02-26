// OutPitchAdjDlg.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "OutPitchAdjDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// COutPitchAdjDlg dialog


COutPitchAdjDlg::COutPitchAdjDlg(CWnd* pParent /*=NULL*/)
	: CDialog(COutPitchAdjDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(COutPitchAdjDlg)
	m_OutHorPitch = 0;
	m_OutVerPitch = 0;
	m_OutXmarkCheckArea = 0;
	//}}AFX_DATA_INIT
	Cam=0;
}


void COutPitchAdjDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COutPitchAdjDlg)
	DDX_Text(pDX, IDC_OUT_HOR_PITCH, m_OutHorPitch);
	DDX_Text(pDX, IDC_OUT_VER_PITCH, m_OutVerPitch);
	DDX_Text(pDX, IDC_XMARK_OFFSET, m_OutXmarkCheckArea);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(COutPitchAdjDlg, CDialog)
	//{{AFX_MSG_MAP(COutPitchAdjDlg)
	ON_NOTIFY(UDN_DELTAPOS, IDC_OUT_HOR_PITCH_SPIN, OnDeltaposOutHorPitchSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_OUT_VER_PITCH_SPIN, OnDeltaposOutVerPitchSpin)
	ON_EN_CHANGE(IDC_OUT_HOR_PITCH, OnChangeOutHorPitch)
	ON_EN_CHANGE(IDC_OUT_VER_PITCH, OnChangeOutVerPitch)
	ON_WM_SYSCOMMAND()
	ON_NOTIFY(UDN_DELTAPOS, IDC_XMARK_OFFSET_SPIN, OnDeltaposXmarkOffsetSpin)
	ON_WM_KEYDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// COutPitchAdjDlg message handlers

BOOL COutPitchAdjDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	if(Cam == CN_FINAL)
	{
		m_OutHorPitch =theApp.MarkPkg.OutPkgPitchX;
	    m_OutVerPitch =theApp.MarkPkg.OutPkgPitchY;

	//	m_OutXmarkCheckArea =theApp.MarkPkg.OutXMarkCheckArea;    Xmark 검사 영역 
	}
	else if(Cam == CN_PRE)
	{
        m_OutHorPitch =theApp.MarkPkg.InPkgPitchX;
	    m_OutVerPitch =theApp.MarkPkg.InPkgPitchY;
	}
	
	CRect r;
	GetWindowRect(r);
	SetWindowPos(NULL, 700, 500, r.Width(), r.Height(), SWP_SHOWWINDOW);

	UpdateData(false);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void COutPitchAdjDlg::OnDeltaposOutHorPitchSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	UpdateData(true);
	
	if(pNMUpDown->iDelta < 0)
	{
		m_OutHorPitch +=1;
		//if(m_OutHorPitch >= 10000)    m_OutHorPitch =10000;
		
		UpdateData(false);
	}
	//감소 시키는 부분 
	else 
	{
		m_OutHorPitch -=1;
 		if(m_OutHorPitch <= 0) 
			m_OutHorPitch =0;

		UpdateData(false);
	}
	
	if(Cam == CN_FINAL)
	{
		

		theApp.MarkPkg.OutPkgPitchX =m_OutHorPitch;

		pImgScrnView_FIN->GraphicReset();
		//pImgScrnView_FIN->Invalidate(false);
		pFrame1->TeachProc.Cam0SetTeachData(pImgScrnView_FIN->m_nHscrollPos,
												pImgScrnView_FIN->m_nVscrollPos,
												pImgScrnView_FIN->ScrScale);
	}
	else if(Cam == CN_PRE)
	{
	
		theApp.MarkPkg.InPkgPitchX =m_OutHorPitch;
		pImgScrnView_PRE->GraphicReset();
		//pImgScrnView_PRE->Invalidate(false);
		pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos,
												pImgScrnView_PRE->m_nVscrollPos,
												pImgScrnView_PRE->ScrScale);
	}
	
	*pResult =0;
}


void COutPitchAdjDlg::OnDeltaposOutVerPitchSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	UpdateData(true);

	if(pNMUpDown->iDelta < 0)
	{
	    m_OutVerPitch +=1;

		UpdateData(false);
	}
	else    //감소 시키는 부분  
	{
		m_OutVerPitch -=1;
		if(m_OutVerPitch <= 0)
			m_OutVerPitch =0;
		UpdateData(false);
	}

	
	if(Cam == CN_FINAL)
	{
      theApp.MarkPkg.OutPkgPitchY =m_OutVerPitch;
	  pImgScrnView_FIN->GraphicReset();
	  //pImgScrnView_FIN->Invalidate(false);
 	  pFrame1->TeachProc.Cam0SetTeachData(pImgScrnView_FIN->m_nHscrollPos,
												pImgScrnView_FIN->m_nVscrollPos,
												pImgScrnView_FIN->ScrScale);
	}
	else if(Cam == CN_PRE )
	{
      theApp.MarkPkg.InPkgPitchY =m_OutVerPitch;
	  pImgScrnView_PRE->GraphicReset();
	  //pImgScrnView_PRE->Invalidate(false);
 	  pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos,
												pImgScrnView_PRE->m_nVscrollPos,
												pImgScrnView_PRE->ScrScale);
	}

	*pResult =0;

}


void COutPitchAdjDlg::OnChangeOutHorPitch() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	/*UpdateData(true);
	
	if(Cam == MARK)
	{
		theApp.MarkPkg.OutPkgPitchX =m_OutHorPitch;
		
		pImgScrnView_FIN->GraphicReset();
		pImgScrnView_FIN->Invalidate(false);

		pFrame1->TeachProc.Cam0SetTeachData(pImgScrnView_FIN->m_nHscrollPos,
													pImgScrnView_FIN->m_nVscrollPos,
													pImgScrnView_FIN->ScrScale);
	}
	else if(Cam == INLET)
	{
		theApp.MarkPkg.InPkgPitchX =m_OutHorPitch;
		
		pImgScrnView_PRE->GraphicReset();
		pImgScrnView_PRE->Invalidate(false);

		pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos,
													pImgScrnView_PRE->m_nVscrollPos,
													pImgScrnView_PRE->ScrScale);
	}*/
}


void COutPitchAdjDlg::OnChangeOutVerPitch() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	/*UpdateData(true);
	
	if(Cam == MARK)
	{
		theApp.MarkPkg.OutPkgPitchY =m_OutVerPitch;

		pImgScrnView_FIN->GraphicReset();
		pImgScrnView_FIN->Invalidate(false);

		pFrame1->TeachProc.Cam0SetTeachData(pImgScrnView_FIN->m_nHscrollPos,
												pImgScrnView_FIN->m_nVscrollPos,
												pImgScrnView_FIN->ScrScale);
	}
	else if(Cam == INLET)
	{
		theApp.MarkPkg.InPkgPitchY =m_OutVerPitch;

		pImgScrnView_PRE->GraphicReset();
		pImgScrnView_PRE->Invalidate(false);

		pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos,
												pImgScrnView_PRE->m_nVscrollPos,
												pImgScrnView_PRE->ScrScale);
	}*/

}


BOOL COutPitchAdjDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if(GetKeyState(VK_MENU) < 0)
	{
		if(pMsg->wParam == VK_F4)    return TRUE;
	}

	if((pMsg->wParam == VK_ESCAPE) || (pMsg->wParam == VK_RETURN))  
	{
		return true;
	}

	return CDialog::PreTranslateMessage(pMsg);
}


void COutPitchAdjDlg::OnSysCommand(UINT nID, LPARAM lParam) 
{
	// TODO: Add your message handler code here and/or call default
	if(nID == SC_CLOSE)
	{
		//AfxMessageBox("Parameter Setting을 종료합니다..\n파일 저장을 원하시면 File Manager에서 저장 하여주십시요");
		DestroyWindow();
		
		if(Cam == CN_FINAL)
		{
			pFrame1->TeachProc.bUnitAreaTeach =false;
			
			if(pFrame1->OutPitchAdjDlg != NULL)     
			{
				delete pFrame1->OutPitchAdjDlg;
				pFrame1->OutPitchAdjDlg =NULL;
			}
		}


		else if(Cam == CN_PRE)
		{
			pFrame1->TeachProc.bInUnitAreaTeach =false;    //티칭 박스 Disable
		
			//pImgScrnView_PRE->pChildFrame->SetChangeScreen(NORMAL);
	
			if(pFrame1->InPitchAdjDlg != NULL)
			{
				delete pFrame1->InPitchAdjDlg;
				pFrame1->InPitchAdjDlg =NULL;
			}
		}
		

		return;
	}

	CDialog::OnSysCommand(nID, lParam);
}


BEGIN_EVENTSINK_MAP(COutPitchAdjDlg, CDialog)
    //{{AFX_EVENTSINK_MAP(COutPitchAdjDlg)
	ON_EVENT(COutPitchAdjDlg, IDC_TEACH_FINISH, -600 /* Click */, OnClickTeachFinish, VTS_NONE)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

void COutPitchAdjDlg::OnClickTeachFinish() 
{
	// TODO: Add your control notification handler code here
	
	DestroyWindow();

	
	
	if(Cam == CN_FINAL)
	{
		pFrame1->TeachProc.bUnitAreaTeach =false;

		if(pFrame1->OutPitchAdjDlg != NULL)
		{
			delete pFrame1->OutPitchAdjDlg;
			pFrame1->OutPitchAdjDlg =NULL;
		}

		if(theApp.MarkPkg.bIsMarkAngle == true)
		{
			pFrame1->TeachProc.bPreAlignTeach =true;
			pImgScrnView_FIN->NextTeachPosScroll(theApp.MarkPkg.PreAlignTrack);
		}
		else
		{
			if(theApp.MarkPkg.bChkMask == true)
			{
				pFrame1->TeachProc.bMaskAreaTeach = TRUE;
				pImgScrnView_FIN->Invalidate( FALSE );
				pImgScrnView_FIN->NextTeachPosScroll( theApp.MarkPkg.MaskTrack );			
			}
		}
	}
	else if(Cam == CN_PRE)
	{
		//pFrame1->TeachProc.bXMarkTeach =false;
		pFrame1->TeachProc.bInUnitAreaTeach =false;    //티칭 박스 Disable

		//pImgScrnView_PRE->pChildFrame->SetChangeScreen(NORMAL);
		//pImgScrnView_PRE->ZoomInOutandFit(2);    //Zoom All

		if(pFrame1->InPitchAdjDlg != NULL) 
		{
			delete pFrame1->InPitchAdjDlg;
			pFrame1->InPitchAdjDlg =NULL;
		}
	}
	
}


bool COutPitchAdjDlg::ChangeXPitch()
{
	UpdateData(true);
	
	if(Cam == CN_FINAL)
	{
		theApp.MarkPkg.OutPkgPitchX =m_OutHorPitch;
		
		pImgScrnView_FIN->GraphicReset();
		//pImgScrnView_FIN->Invalidate(false);

		pFrame1->TeachProc.Cam0SetTeachData(pImgScrnView_FIN->m_nHscrollPos,
													pImgScrnView_FIN->m_nVscrollPos,
													pImgScrnView_FIN->ScrScale);
	}
	else if(Cam == CN_PRE)
	{
		theApp.MarkPkg.InPkgPitchX =m_OutHorPitch;
		
		pImgScrnView_PRE->GraphicReset();
		//pImgScrnView_PRE->Invalidate(false);

		pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos,
													pImgScrnView_PRE->m_nVscrollPos,
													pImgScrnView_PRE->ScrScale);
	}

	return true;
	
}


bool COutPitchAdjDlg::ChangeYPitch()
{
	UpdateData(true);
	
	if(Cam == CN_FINAL)
	{
		theApp.MarkPkg.OutPkgPitchY =m_OutVerPitch;

		pImgScrnView_FIN->GraphicReset();
		//pImgScrnView_FIN->Invalidate(false);

		pFrame1->TeachProc.Cam0SetTeachData(pImgScrnView_FIN->m_nHscrollPos,
												pImgScrnView_FIN->m_nVscrollPos,
												pImgScrnView_FIN->ScrScale);
	}
	else if(Cam == CN_PRE )
	{
		theApp.MarkPkg.InPkgPitchY =m_OutVerPitch;

		pImgScrnView_PRE->GraphicReset();
		//pImgScrnView_PRE->Invalidate(false);

		pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos,
												pImgScrnView_PRE->m_nVscrollPos,
												pImgScrnView_PRE->ScrScale);
	}

	return true;

}


void COutPitchAdjDlg::OnDeltaposXmarkOffsetSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	UpdateData(true);

	if(pNMUpDown->iDelta < 0)
	{
	    m_OutXmarkCheckArea +=1;
		if(m_OutXmarkCheckArea >= 500)    m_OutXmarkCheckArea =500;
		
		UpdateData(false);
	}
	//감소 시키는 부분 
	else 
	{
		m_OutXmarkCheckArea -=1;
		if(m_OutXmarkCheckArea <= 0)    m_OutXmarkCheckArea =0;
	
		UpdateData(false);
	}

	if(Cam == CN_FINAL)
	{
//		theApp.MarkPkg.OutXMarkCheckArea =m_OutXmarkCheckArea;    // 변수가 달라서 수정 
	    pImgScrnView_FIN->GraphicReset();
	    pFrame1->TeachProc.Cam0SetTeachData(pImgScrnView_FIN->m_nHscrollPos,
												pImgScrnView_FIN->m_nVscrollPos,
												pImgScrnView_FIN->ScrScale);
	}

	/*else if(Cam == INLET)
	{
		theApp.MarkPkg.InXMarkOffset =m_XMarkOffset;
	    pImgScrnView_PRE->GraphicReset();
	    pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos,
												pImgScrnView_PRE->m_nVscrollPos,
												pImgScrnView_PRE->ScrScale);
	}*/
	
	*pResult =0;	
}


