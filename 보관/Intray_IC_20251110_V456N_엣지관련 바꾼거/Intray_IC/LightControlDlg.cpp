// LightControlDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "HITS.h"
#include "LightControlDlg.h"
#include "afxdialogex.h"
#include "HitsLightCtrl.h"


// CLightControlDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CLightControlDlg, CDialogEx)

CLightControlDlg::CLightControlDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CLightControlDlg::IDD, pParent)
{
	m_PreEdgeLightVal = 0;
	m_FinEdgeLightVal = 0;
	m_PreLightVal = 0;
	m_FinLightVal = 0;
	m_FinCrackLightVal = 0;
}

CLightControlDlg::~CLightControlDlg()
{
}

void CLightControlDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SLD_PRE_EDGE_LIGHT_VAL, m_SldPreEdgeLight);
	DDX_Control(pDX, IDC_SLD_FIN_EDGE_LIGHT_VAL, m_SldFinEdgeLight);
	DDX_Control(pDX, IDC_SLD_PRE_LIGHT_VAL, m_SldPreLight);
	DDX_Control(pDX, IDC_SLD_FIN_LIGHT_VAL, m_SldFinLight);
	DDX_Control(pDX, IDC_SLD_FIN_CRACK_LIGHT_VAL, m_SldFinCrackLight);
	DDX_Text(pDX, IDC_PRE_EDGE_LIGHT_VAL, m_PreEdgeLightVal);
	DDX_Text(pDX, IDC_FIN_EDGE_LIGHT_VAL, m_FinEdgeLightVal);
	DDX_Text(pDX, IDC_PRE_LIGHT_VAL, m_PreLightVal);
	DDX_Text(pDX, IDC_FIN_LIGHT_VAL, m_FinLightVal);
	DDX_Text(pDX, IDC_FIN_CRACK_LIGHT_VAL, m_FinCrackLightVal);
}


BEGIN_MESSAGE_MAP(CLightControlDlg, CDialogEx)
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_SAVE, &CLightControlDlg::OnBnClickedSave)
	ON_BN_CLICKED(IDC_CLOSE, &CLightControlDlg::OnBnClickedClose)
END_MESSAGE_MAP()


// CLightControlDlg 메시지 처리기입니다.


BOOL CLightControlDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CComboBox* preLightCombo = (CComboBox*)GetDlgItem(IDC_PRE_LIGHT_PORT);
	preLightCombo->AddString("_COM0");
	preLightCombo->AddString("_COM1");
	preLightCombo->AddString("_COM2");
	preLightCombo->AddString("_COM3");
	preLightCombo->AddString("_COM4");
	preLightCombo->AddString("_COM5");
	preLightCombo->AddString("_COM6");
	preLightCombo->AddString("_COM7");
	preLightCombo->AddString("_COM8");
	preLightCombo->AddString("_COM9");
	preLightCombo->AddString("COM10");
	preLightCombo->AddString("COM11");
	preLightCombo->AddString("COM12");
	preLightCombo->AddString("COM13");
	preLightCombo->AddString("COM14");

	CComboBox* finLightCombo = (CComboBox*)GetDlgItem(IDC_FIN_LIGHT_PORT);

	finLightCombo->AddString("_COM0");
	finLightCombo->AddString("_COM1");
	finLightCombo->AddString("_COM2");
	finLightCombo->AddString("_COM3");
	finLightCombo->AddString("_COM4");
	finLightCombo->AddString("_COM5");
	finLightCombo->AddString("_COM6");
	finLightCombo->AddString("_COM7");
	finLightCombo->AddString("_COM8");
	finLightCombo->AddString("_COM9");
	finLightCombo->AddString("COM10");
	finLightCombo->AddString("COM11");
	finLightCombo->AddString("COM12");
	finLightCombo->AddString("COM13");
	finLightCombo->AddString("COM14");

	preLightCombo->SetCurSel(theApp.MarkPkg.nPreLTPort);
	finLightCombo->SetCurSel(theApp.MarkPkg.nFinLTPort);

	// 	preLightCombo->SetCurSel(1);
	// 	finLightCombo->SetCurSel(2);
	// 	int l = finLightCombo->GetCurSel();

	//  Pre Edge Light
	m_SldPreEdgeLight.SetRange(0, 255, TRUE);
	for(int i = 0; i <= 255; i++)
		m_SldPreEdgeLight.SetTic(i);

	m_PreEdgeLightVal = theApp.MarkPkg.nPreEdgeLTVal;
	m_SldPreEdgeLight.SetPos(m_PreEdgeLightVal);    //슬라이더 정수 표현 

	//  Fin Edge Light
	m_SldFinEdgeLight.SetRange(0, 255, TRUE);
	for(int i = 0; i <= 255; i++)
		m_SldFinEdgeLight.SetTic(i);

	m_FinEdgeLightVal = theApp.MarkPkg.nFinEdgeLTVal;
	m_SldFinEdgeLight.SetPos(m_FinEdgeLightVal);    //슬라이더 정수 표현

	//  Pre Light
	m_SldPreLight.SetRange(0, 255, TRUE);
	for(int i = 0; i <= 255; i++)
		m_SldPreLight.SetTic(i);

	m_PreLightVal = theApp.MarkPkg.nPreLTVal;
	m_SldPreLight.SetPos(m_PreLightVal);    //슬라이더 정수 표현 

	//  Fin Light
	m_SldFinLight.SetRange(0, 255, TRUE);
	for(int i = 0; i <= 255; i++)
		m_SldFinLight.SetTic(i);

	m_FinLightVal = theApp.MarkPkg.nFinLTVal;
	m_SldFinLight.SetPos(m_FinLightVal);    //슬라이더 정수 표현 

	//  Fin Crack Light
	m_SldFinCrackLight.SetRange(0, 255, TRUE);
	for(int i = 0; i <= 255; i++)
		m_SldFinCrackLight.SetTic(i);

	m_FinCrackLightVal = theApp.MarkPkg.nFinCrackLTVal;
	m_SldFinCrackLight.SetPos(m_FinCrackLightVal);    //슬라이더 정수 표현

	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CLightControlDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if((CSliderCtrl*)pScrollBar == &m_SldPreEdgeLight)// 3번째인자로 움직인 스크롤바 확인함
	{
		switch(nSBCode)
		{
		case SB_LINELEFT:
			if(m_PreEdgeLightVal > 0)
				m_PreEdgeLightVal -= 1;
			else
				m_PreEdgeLightVal = 0;
			break;
		case SB_LINERIGHT:
			if(m_PreEdgeLightVal < 255) 
				m_PreEdgeLightVal += 1;
			else
				m_PreEdgeLightVal = 255;
			break;
		case SB_PAGELEFT:
			if(m_PreEdgeLightVal > 0) 
				m_PreEdgeLightVal -= 10;
			else
				m_PreEdgeLightVal = 0;
			break;
		case SB_PAGERIGHT:
			if(m_PreEdgeLightVal < 255) 
				m_PreEdgeLightVal += 10;
			else
				m_PreEdgeLightVal =255;
			break;
			//case SB_THUMBPOSITION:
		case SB_THUMBTRACK:
			m_PreEdgeLightVal = nPos;
			break;

		}
		UpdateData(FALSE);
		m_SldPreEdgeLight.SetPos(m_PreEdgeLightVal);// 단추의 위치 변경
		theApp.MarkPkg.nPreEdgeLTVal = m_PreEdgeLightVal;
		CHitsLightCtrl::GetInstance().SetHitsLight( 1, TRUE, Grab_Default );

	}
	//Fin Edge Light
	else if((CSliderCtrl*)pScrollBar == &m_SldFinEdgeLight)// 3번째인자로 움직인 스크롤바 확인함
	{
		switch(nSBCode)
		{
		case SB_LINELEFT:
			if(m_FinEdgeLightVal > 0)
				m_FinEdgeLightVal -= 1;
			else
				m_FinEdgeLightVal = 0; 
			break;
		case SB_LINERIGHT:
			if(m_FinEdgeLightVal < 255) 
				m_FinEdgeLightVal += 1;
			else
				m_FinEdgeLightVal = 255;
			break;
		case SB_PAGELEFT:
			if(m_FinEdgeLightVal > 0) 
				m_FinEdgeLightVal -= 10;
			else
				m_FinEdgeLightVal = 0;
			break;
		case SB_PAGERIGHT:
			if(m_FinEdgeLightVal < 255) 
				m_FinEdgeLightVal += 10;
			else
				m_FinEdgeLightVal =255;
			break;
			//case SB_THUMBPOSITION:
		case SB_THUMBTRACK:
			m_FinEdgeLightVal = nPos;
			break;
		}
		UpdateData(FALSE);
		m_SldFinEdgeLight.SetPos(m_FinEdgeLightVal);// 단추의 위치 변경
		theApp.MarkPkg.nFinEdgeLTVal = m_FinEdgeLightVal;
		CHitsLightCtrl::GetInstance().SetHitsLight( 0, TRUE, Grab_Edge );
	}
	//Pre Light
	if((CSliderCtrl*)pScrollBar == &m_SldPreLight)// 3번째인자로 움직인 스크롤바 확인함
	{
		switch(nSBCode)
		{
		case SB_LINELEFT:
			if(m_PreLightVal > 0)
				m_PreLightVal -= 1;
			else
				m_PreLightVal = 0; 
			break;
		case SB_LINERIGHT:
			if(m_PreLightVal < 255) 
				m_PreLightVal += 1;
			else
				m_PreLightVal = 255;
			break;
		case SB_PAGELEFT:
			if(m_PreLightVal > 0) 
				m_PreLightVal -= 10;
			else
				m_PreLightVal = 0;
			break;
		case SB_PAGERIGHT:
			if(m_PreLightVal < 255) 
				m_PreLightVal += 10;
			else
				m_PreLightVal =255;
			break;
			//case SB_THUMBPOSITION:
		case SB_THUMBTRACK:
			m_PreLightVal = nPos;
			break;

		}
		UpdateData(FALSE);
		m_SldPreLight.SetPos(m_PreLightVal);// 단추의 위치 변경
		theApp.MarkPkg.nPreLTVal = m_PreLightVal;
		CHitsLightCtrl::GetInstance().SetHitsLight( 1, TRUE, Grab_Default );

	}
	//Fin Light
	else if((CSliderCtrl*)pScrollBar == &m_SldFinLight)// 3번째인자로 움직인 스크롤바 확인함
	{
		switch(nSBCode)
		{
		case SB_LINELEFT:
			if(m_FinLightVal > 0)
				m_FinLightVal -= 1;
			else
				m_FinLightVal = 0; 
			break;
		case SB_LINERIGHT:
			if(m_FinLightVal < 255) 
				m_FinLightVal += 1;
			else
				m_FinLightVal = 255;
			break;
		case SB_PAGELEFT:
			if(m_FinLightVal > 0) 
				m_FinLightVal -= 10;
			else
				m_FinLightVal = 0;
			break;
		case SB_PAGERIGHT:
			if(m_FinLightVal < 255) 
				m_FinLightVal += 10;
			else
				m_FinLightVal =255;
			break;
			//case SB_THUMBPOSITION:
		case SB_THUMBTRACK:
			m_FinLightVal = nPos;
			break;
		}
		UpdateData(FALSE);
		m_SldFinLight.SetPos(m_FinLightVal);// 단추의 위치 변경
		theApp.MarkPkg.nFinLTVal = m_FinLightVal;
		CHitsLightCtrl::GetInstance().SetHitsLight( 0, TRUE, Grab_Default );
	}

	//Fin Crack Light
	else if((CSliderCtrl*)pScrollBar == &m_SldFinCrackLight)// 3번째인자로 움직인 스크롤바 확인함
	{
		switch(nSBCode)
		{
		case SB_LINELEFT:
			if(m_FinCrackLightVal > 0)
				m_FinCrackLightVal -= 1;
			else
				m_FinCrackLightVal = 0; 
			break;
		case SB_LINERIGHT:
			if(m_FinCrackLightVal < 255) 
				m_FinCrackLightVal += 1;
			else
				m_FinCrackLightVal = 255;
			break;
		case SB_PAGELEFT:
			if(m_FinCrackLightVal > 0) 
				m_FinCrackLightVal -= 10;
			else
				m_FinCrackLightVal = 0;
			break;
		case SB_PAGERIGHT:
			if(m_FinCrackLightVal < 255) 
				m_FinCrackLightVal += 10;
			else
				m_FinCrackLightVal =255;
			break;
			//case SB_THUMBPOSITION:
		case SB_THUMBTRACK:
			m_FinCrackLightVal = nPos;
			break;
		}
		UpdateData(FALSE);
		m_SldFinCrackLight.SetPos(m_FinCrackLightVal);// 단추의 위치 변경
		theApp.MarkPkg.nFinCrackLTVal = m_FinCrackLightVal;
		CHitsLightCtrl::GetInstance().SetHitsLight( 0, TRUE, Grab_Crack );
	}

	CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);
}


void CLightControlDlg::OnBnClickedSave()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);

	CComboBox* preLightCombo = (CComboBox*)GetDlgItem(IDC_PRE_LIGHT_PORT);
	CComboBox* finLightCombo = (CComboBox*)GetDlgItem(IDC_FIN_LIGHT_PORT);

	theApp.MarkPkg.nPreLTPort = preLightCombo->GetCurSel();
	theApp.MarkPkg.nFinLTPort = finLightCombo->GetCurSel();

	theApp.MarkPkg.nPreEdgeLTVal = m_PreEdgeLightVal;
	theApp.MarkPkg.nFinEdgeLTVal= m_FinEdgeLightVal;
	theApp.MarkPkg.nPreLTVal = m_PreLightVal;
	theApp.MarkPkg.nFinLTVal= m_FinLightVal;
	theApp.MarkPkg.nFinCrackLTVal= m_FinCrackLightVal;


	CHitsLightCtrl::GetInstance().InitComportConnet(theApp.MarkPkg.nFinLTPort, theApp.MarkPkg.nPreLTPort);
}


void CLightControlDlg::OnBnClickedClose()
{
	// TODO: Add your control notification handler code here
	DestroyWindow();
	if(pFrame1->ParaWindow.pCommonParaDlg->m_LightDlg != NULL)
	{
		delete pFrame1->ParaWindow.pCommonParaDlg->m_LightDlg;
		pFrame1->ParaWindow.pCommonParaDlg->m_LightDlg =NULL;
	}
}
