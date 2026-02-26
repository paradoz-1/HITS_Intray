// RecDataAnalizeProc.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "RecDataAnalizeProc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CRecDataAnalizeProc

CRecDataAnalizeProc::CRecDataAnalizeProc()
{
	bWaitACK =FALSE;
	
}

CRecDataAnalizeProc::~CRecDataAnalizeProc()
{
//	AfxMessageBox("CRecDataAnalizeProc");
}


BEGIN_MESSAGE_MAP(CRecDataAnalizeProc, CWnd)
	//{{AFX_MSG_MAP(CRecDataAnalizeProc)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CRecDataAnalizeProc message handlers


void CRecDataAnalizeProc::OtherFrameRecieve()
{
  int ncnt1=pFrame1->CommProc.m_CommInfo[1].InBufferCount;
  int ncnt2=pFrame1->CommProc.m_CommInfo[3].InBufferCount;
  //char ch; 
  if(ncnt1>0)
  {
	  DeviceNumReceive();
  }

  if(ncnt2>0)
	  PrsVisionConfirm();
  
}

CString CRecDataAnalizeProc::GetDay()
{
	CTime t=CTime::GetCurrentTime();
    CString stryear,strmonth,strday;
	int year,month,day;

	year  =t.GetYear();
	month =t.GetMonth();
	day   =t.GetDay();
    stryear.Format("%d",year);
    strmonth.Format("%d",month);
	strday.Format("%d",day);
	//day=1;
    year*=10000;
	month*=100;
	day*=1;
	CString strnalja;
	strnalja.Format("%d",year+month+day);
	//CString nalja =stryear+strmonth+strday;
	
	return strnalja;

}

void CRecDataAnalizeProc::DeviceNumReceive()
{
  int ncnt=pFrame1->CommProc.m_CommInfo[1].InBufferCount;
  char ch[2]; 
  if(ncnt<=0) return;
  char buf[4];
  CString strDay;
  char SendBuf[10];
  int DevNum;
  for(int i=0; i<ncnt; i++)
  {
	 if(i>990) return;
	 ch[0]=pFrame1->CommProc.m_CommInfo[1].BufferQue[i];
	 ch[1]=pFrame1->CommProc.m_CommInfo[1].BufferQue[i+4];
     if(ch[0]=='M' && ch[1]==0x0D && !bDeviceRecStarting)
	 {

		 bDeviceRecStarting=true;
		 buf[0]=pFrame1->CommProc.m_CommInfo[1].BufferQue[i+1];
		 buf[1]=pFrame1->CommProc.m_CommInfo[1].BufferQue[i+2];
		 buf[2]=pFrame1->CommProc.m_CommInfo[1].BufferQue[i+3];
		 buf[3]='\0';
		 pFrame1->FileManager.DeviceChange(buf);
		 strDay=GetDay();

		int k = 0;
         for(k=0; k<strDay.GetLength(); k++)
		   SendBuf[k] =strDay.GetAt(k);
		 SendBuf[k] =0x0D;
		 SendBuf[k+1] ='\0';
         //pFrame1->WriteProc.Send 
		 pFrame1->WriteProc.TransmitDeviceData(k+1,SendBuf,1);
		 //Sleep(300);
         DevNum=atoi(buf);
		 //pFrame1->WriteProc.PrsVisionDevChange(DevNum);
		 pFrame1->CommProc.m_CommInfo[1].BufferQue[i]='0';
		 pFrame1->CommProc.m_CommInfo[1].BufferQue[i+4]='0';
		 //pFrame1->CommProc.m_CommInfo[1].BufferQue[i+3]='0';
		 ch[0]='0';  ch[1]='0';  

		 bDeviceRecStarting=false;
		 break;
	 }
  }


}


void CRecDataAnalizeProc::PrsInfoDataReceieve()
{
  //if()
  int test=0;
  int ncnt=pFrame1->CommProc.m_CommInfo[1].InBufferCount;
  char ch; 
  if(ncnt<=0) return;
  //if(ncnt<20) 
	  //test=0;

  for(int i=ReadIndex; i<ncnt; i++)
  {
	 ch=pFrame1->CommProc.m_CommInfo[1].BufferQue[i];
     
     if(ch=='(' && !bPrsInfoWaiting) 
	 {
		 bPrsInfoWaiting=true; 
	     ReadIndex=i;
	 }
		 //continue;
	 
	 //if(bPrsInfoWaiting && ch =='(')
     //     bPrsInfoWaiting2=true;

	 if(bPrsInfoWaiting)
	 {
		 PrsInfoData[PrsInDataReadCnt]=ch;
		 if(ch==')')
		 {
          	 bPrsInfoWaiting=false;
			 bPrsInfoWaiting2=false;
			 
			 //pFrame1->CommTest.AddString(PrsInfoData);
			//PrsInfoFinalCnt=PrsInDataReadCnt;
		
			 pFrame1->CommProc.m_CommInfo[1].InBufferCount=0;
			 memset(pFrame1->CommProc.m_CommInfo[1].BufferQue,0,1000);
			 PrsInfoData[PrsInDataReadCnt+1]  =')';
			 pFrame1->WriteProc.TransmitDeviceData(PrsInDataReadCnt+1,PrsInfoData,3);
			 memset(PrsInfoData,0,1000);
			 PrsInDataReadCnt=0;
			 ReadIndex=0;
			 Reset(1);
		 }
		 
		 else {
			 PrsInDataReadCnt++;
			 ReadIndex++;
		 }
	 }
  } 
 
}



void CRecDataAnalizeProc::Init()
{
   bPortAccess[0]=false;
   bPortAccess[1]=true;
   bPortAccess[2]=false;
   bPortAccess[3]=true;
   bPortAccess[4]=false;
   bPrsInfoWaiting=false;
   PrsInDataReadCnt=0;
   PrsInfoFinalCnt=0;
   bPrsInfoWaiting2=false;
   bDeviceRecStarting=false;
   ReadIndex=0;

   //SetTimer(0,10,NULL);
}

void CRecDataAnalizeProc::Reset(int ComPort)
{

	pFrame1->CommProc.m_CommInfo[ComPort].InBufferCount=0;
    memset(pFrame1->CommProc.m_CommInfo[ComPort].BufferQue,0,1000);
	pFrame1->CommProc.m_CommInfo[ComPort].BufferW=0;
	//bDeviceRecStarting=false;
	ReadIndex=0;
	bPrsInfoWaiting=false;
    bPrsInfoWaiting2=false;
			 
}

bool CRecDataAnalizeProc::PrsVisionConfirm()
{
 
    char ch[10];
	int ncnt=pFrame1->CommProc.m_CommInfo[3].InBufferCount;
    for(int i=0; i<ncnt; i++)
	{
       ch[0]=pFrame1->CommProc.m_CommInfo[3].BufferQue[i];
	   ch[1]=pFrame1->CommProc.m_CommInfo[3].BufferQue[i+1];
	   ch[2]=pFrame1->CommProc.m_CommInfo[3].BufferQue[i+2];
	   ch[3]=pFrame1->CommProc.m_CommInfo[3].BufferQue[i+3];
	   ch[4]=pFrame1->CommProc.m_CommInfo[3].BufferQue[i+4];
	   ch[5]=pFrame1->CommProc.m_CommInfo[3].BufferQue[i+5];

	   if(ch[0]=='{' && ch[1]=='A' && ch[2]=='U' && ch[3]=='T' && ch[4]=='O')
	   {
		   pFrame1->DebugDlg.Trace("PrsVis Auto Ok");
		   pFrame1->AutoProc.PrsAutoRunStart();
		   break;
	       //return true;
	   }
	   else if(ch[0]=='{' && ch[1]=='A' && ch[2]=='S' && ch[3]=='T' && ch[4]=='O' && ch[5]=='P')
	   {
          pFrame1->DebugDlg.Trace("PrsVis Auto Stop");
		  pFrame1->AutoProc.PrsVisionAutoStop();
		  break;
	      //return false;
	   }

	   
	}
    pFrame1->CommProc.m_CommInfo[3].InBufferCount=0;
    memset(pFrame1->CommProc.m_CommInfo[3].BufferQue,0,1000);
	pFrame1->CommProc.m_CommInfo[3].BufferW=0;
 return false;
}


//COMM Receive Data 확인 루틴 
void CRecDataAnalizeProc::Rs232cReading()
{
	Piofunc io;
//	char FileName[100],strLenth[3];
	int strLen=0;
	int comPortNum =1;
//	char buf[300];
	CString msg;
	int BufCnt =0;

}
