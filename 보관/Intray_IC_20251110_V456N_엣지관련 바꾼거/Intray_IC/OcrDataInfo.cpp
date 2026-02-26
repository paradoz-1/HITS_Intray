// OcrDataInfo.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "HITS.h"
#include "OcrDataInfo.h"
#include "afxdialogex.h"


// COcrDataInfo 대화 상자입니다.

IMPLEMENT_DYNAMIC(COcrDataInfo, CDialogEx)

COcrDataInfo::COcrDataInfo(CWnd* pParent /*=NULL*/)
	: CDialogEx(COcrDataInfo::IDD, pParent)
{

}

COcrDataInfo::~COcrDataInfo()
{
}

void COcrDataInfo::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, IDC_OCR_TEXT, m_ctlOcrLable);
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(COcrDataInfo, CDialogEx)
END_MESSAGE_MAP()


// COcrDataInfo 메시지 처리기입니다.

void COcrDataInfo::SetOcrDisplayData( CString strOcrData )
{
	//	strOcrData.Insert(0, _T("   "));
	m_ctlOcrLable.SetCaption(_T(strOcrData));

	Invalidate(FALSE);
}
