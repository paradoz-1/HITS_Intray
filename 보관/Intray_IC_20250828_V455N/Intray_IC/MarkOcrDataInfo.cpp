// MarkOcrDataInfo.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "HITS.h"
#include "MarkOcrDataInfo.h"
#include "afxdialogex.h"


// CMarkOcrDataInfo 대화 상자입니다.

IMPLEMENT_DYNAMIC(CMarkOcrDataInfo, CDialogEx)

CMarkOcrDataInfo::CMarkOcrDataInfo(CWnd* pParent /*=NULL*/)
	: CDialogEx(CMarkOcrDataInfo::IDD, pParent)
{

}

CMarkOcrDataInfo::~CMarkOcrDataInfo()
{
}

void CMarkOcrDataInfo::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MARK_OCR_TEXT, m_ctlMarkOcrLable);
}


BEGIN_MESSAGE_MAP(CMarkOcrDataInfo, CDialogEx)
END_MESSAGE_MAP()


// CMarkOcrDataInfo 메시지 처리기입니다.

void CMarkOcrDataInfo::SetMarkOcrDisplayData( CString strOcrData )
{
	//	strOcrData.Insert(0, _T("   "));
	m_ctlMarkOcrLable.SetCaption(_T(strOcrData));

	Invalidate(FALSE);
}

BOOL CMarkOcrDataInfo::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	SetWindowPos(NULL,922,216,355,37,SWP_SHOWWINDOW);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
