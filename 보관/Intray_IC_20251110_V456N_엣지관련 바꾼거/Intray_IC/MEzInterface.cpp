// EzInterface.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "EzInterface.h"
#include "conio.h"
//#include "ezdll.h"
//#include "ezcard.h"
//#include "pci_io.h"


#include "driver.h"
#include "os.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEzInterface

CEzInterface::CEzInterface()
{
	m_bWait   =TRUE;
	m_nStatus =0x0000;
	TestInput =0;
	LightVal=0;
}


CEzInterface::~CEzInterface()
{

}


BEGIN_MESSAGE_MAP(CEzInterface, CWnd)
//{{AFX_MSG_MAP(CEzInterface)
	// NOTE - the ClassWizard will add and remove mapping macros here.
//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CEzInterface message handlers

LONG        DriverHandle = (LONG)NULL;          // driver handle
static      PT_ReadPortWord ptReadPortWord; // DioWritePortByte table
static      PT_WritePortWord ptWritePortWord;; // DioWritePortByte table


void CEzInterface::InitIOCard()
{
    if(pFrame1->Board.bNoBoard)    return;
	
	/*DWORD *Base;			// 반드시 포인터형 변수 선언

	EZ_Init();				// 초기화
	
	Base =(DWORD*)EZ_GetBase(0);    // 0번 카드선택
	EZ_IoModeSet(0, Base);		// 입력 출력 포트 세팅
	*/

	DRV_DeviceOpen(
    //            //DeviceList[gwDevice].dwDeviceNum,
				0,
                (LONG far *)&DriverHandle);

	
	static      PT_DioWritePortByte ptDioWritePortByte; // DioWritePortByte table
	USHORT chValue = 0;
	ptDioWritePortByte.port  = 0;
	ptDioWritePortByte.mask  = 0xFF;
	ptDioWritePortByte.state = chValue;
	
	DRV_DioWritePortByte(DriverHandle,
		(LPT_DioWritePortByte)&ptDioWritePortByte);


	ptDioWritePortByte.port  = 1;
	ptDioWritePortByte.mask  = 0xFF;
	ptDioWritePortByte.state = chValue;
	
	DRV_DioWritePortByte(DriverHandle,
		(LPT_DioWritePortByte)&ptDioWritePortByte);



}


void CEzInterface::CloseIOCard()
{
/*	WriteSignal(0);
	EZ_End();
*/
	if(pFrame1->Board.bNoBoard)    return;
	DRV_DeviceClose((LONG far *)&DriverHandle);
	
}


long CEzInterface::ReadSignal()
{
 /*   unsigned long input  =0x00;
	unsigned long xinput =0x00;
	
    if(pFrame1->Board.bNoBoard)    //No Board 인 경우 
	{
		input =TestInput;
		
		return input;
	}

	input  =EZ_ReadWord(0, 8);	// 입력 포트로 부터 16bit 읽음
	xinput =~input;
*/	


	unsigned long input  =0x00;
	//unsigned long xinput =0x00;
	
    if(pFrame1->Board.bNoBoard)    //No Board 인 경우 
	{
		input =TestInput;
		
		return input;
	}


	USHORT      gwValue; 
	PT_DioReadPortByte  ptDioReadPortByte;
    ptDioReadPortByte.port = 0;
    ptDioReadPortByte.value = (USHORT far *)&gwValue;
    DRV_DioReadPortByte(DriverHandle,(LPT_DioReadPortByte)&ptDioReadPortByte);
    input =(long)gwValue;
	return input;
}



void CEzInterface::LightOnOff(int Ch,bool OnOff)
{

	
	if(pFrame1->MBoard.bNoBoard)    return;
	static      PT_DioWritePortByte ptDioWritePortByte; // DioWritePortByte table

	
	ptDioWritePortByte.port  = 1;
	ptDioWritePortByte.mask  = 0xFF;


   if(Ch==0) //Mark
   {
	
	   if(OnOff)
	   {

		   LightVal|=_OFIN_VIS_LIGHT_VAL;
		   ptDioWritePortByte.state = LightVal;
		   DRV_DioWritePortByte(DriverHandle,
		   (LPT_DioWritePortByte)&ptDioWritePortByte);
	   }

	   else
	   {
			LightVal&=~(_OFIN_VIS_LIGHT_VAL);
		    ptDioWritePortByte.state =LightVal;// _OFIN_VIS_LIGHT_VAL;
	       DRV_DioWritePortByte(DriverHandle,
		   (LPT_DioWritePortByte)&ptDioWritePortByte);
	   }

   }

   else if(Ch==1) //Pre
   {
	
	   if(OnOff)
	   {

		   LightVal|=_OPRE_VIS_LIGHT_VAL;
		   ptDioWritePortByte.state = LightVal;
		   DRV_DioWritePortByte(DriverHandle,
		   (LPT_DioWritePortByte)&ptDioWritePortByte);
	   }

	   else
	   {
		   LightVal&=~(_OPRE_VIS_LIGHT_VAL);
		   ptDioWritePortByte.state =LightVal;// _OFIN_VIS_LIGHT_VAL;
	       DRV_DioWritePortByte(DriverHandle,
		   (LPT_DioWritePortByte)&ptDioWritePortByte);
	   }


   }


}



void CEzInterface::WriteSignal(long v)
{
	if(pFrame1->Board.bNoBoard)    return;
	
//	EZ_WriteWord(0, 0, v);	// 출력 포트로 16bit 씀

	//ptDioWritePortWord.mask=0;
	//ptWritePortWord.port =300;
	//ptWritePortWord.WordData =v;
	//DRV_WritePortWord (DriverHandle,(LPT_WritePortWord)&ptWritePortWord);
	static      PT_DioWritePortByte ptDioWritePortByte; // DioWritePortByte table

	USHORT chValue = (USHORT)v;
	ptDioWritePortByte.port  = 0;
	ptDioWritePortByte.mask  = 0xFF;
	ptDioWritePortByte.state = chValue;
	
	DRV_DioWritePortByte(DriverHandle,
		(LPT_DioWritePortByte)&ptDioWritePortByte);

}


void CEzInterface::Init()
{
   InitIOCard();
}
