// RecDataAnalizeProc.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "WriDataAnalizeProc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#define CR 0x0D
/////////////////////////////////////////////////////////////////////////////
// CWriDataAnalizeProc

CWriDataAnalizeProc::CWriDataAnalizeProc()
{
}

CWriDataAnalizeProc::~CWriDataAnalizeProc()
{
//	AfxMessageBox("CWriDataAnalizeProc");
}


BEGIN_MESSAGE_MAP(CWriDataAnalizeProc, CWnd)
	//{{AFX_MSG_MAP(CWriDataAnalizeProc)
	ON_WM_TIMER()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CWriDataAnalizeProc message handlers

void CWriDataAnalizeProc::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	

	CWnd::OnTimer(nIDEvent);
}

void CWriDataAnalizeProc::Init()
{
   bPortAccess[0]=false;
   bPortAccess[1]=true;
   bPortAccess[2]=false;
   bPortAccess[3]=true;
   bPortAccess[4]=false;

}

void CWriDataAnalizeProc::TransmitDeviceData(int cnt, char *ch, int port)
{
     pFrame1->CommProc.WritecommBlock(ch,cnt,port);
}

/*
void CWriDataAnalizeProc::TransmitData()
{
// Data Sending 

	int count=0;
	int no,i,j,k, nDataNum, Num=0;
	//char buf;
	char DataBuffer[5], Buffer[5], SendBuffer[1000];

	int sindex=0;
//	ZeroMemory(SendBuffer);
	memset( SendBuffer,0,1000);
	for(int i=0; i<1000; i++ ) 
		SendBuffer[i] = '1';
	nDataNum = 	theApp.MarkPkg.InPkgRow * theApp.MarkPkg.InPkgCol * theApp.MarkPkg.InShutNum;

	SendBuffer[0]='(';
	SendBuffer[1] ='C';
	SendBuffer[2] ='O';

	
    for(int i=0; i<3; i++)
	   Buffer[i]='0';

	
    _itoa(nDataNum, DataBuffer, 10);
	no = strlen(DataBuffer);



	for(int i=no-1, j=0; i>=0; i--,j++)
		Buffer[j] = DataBuffer[i];

	SendBuffer[3] = Buffer[2];
	SendBuffer[4] = Buffer[1];
	SendBuffer[5] = Buffer[0];

	Num=5;
	//pView1->IdHoleDlg.m_DataList.ResetContent();
	CString strmsg; sindex=0;
	for(k=0; k<theApp.MarkPkg.InShutNum; k++)
	{
//		if(k==0) sindex=3;
//		else if(k==1) sindex=2;
//		else if(k==2) sindex=1;
//		else if(k==3) sindex=0;

        strmsg="";
		for(int i=0; i<theApp.MarkPkg.InPkgCol; i++)
		{
		  for( j=0; j<theApp.MarkPkg.InPkgRow; j++)
			{
				Num++;
				count++;
				///자재 진행방향이 왼쪽에서 오른쪽으로 
				//찍는 순서와 레이저의 마캉하는 방향이 다름..
				//그래서 데이타를 바꾸어 줘야됨..
//				if(Wconfig.bLaserDataDir==0)
//				{
//				  if(Interface_Buffer[sindex][i][j])
//					SendBuffer[Num] = '1';
//				  else
//					SendBuffer[Num] = '0';
//				}
//              else//들어오는 방향과 레이저가 찍는 방향이 일치됨..바끌 필요없음.
//				{
                   if(Interface_Buffer[k][i][j])
					SendBuffer[Num] = '1';
				   else
					SendBuffer[Num] = '0';
//				}
               strmsg+= SendBuffer[Num];
			}
		       strmsg+="  ";
		}
		//pView1->IdHoleDlg.AddMessage(strmsg);
	}

	++Num;

//////////////////////////////////////////////////////
//	Check sum
//////////////////////////////////////////////////////
	unsigned char Sum=0;
	short int temp;
	char Buf[5];

	//m = (str[start]);

	for( i = 1 ; i < Num; i++ )
		Sum ^= SendBuffer[i];

//	temp = ( Sum & 0xf0) >> 4;
//	sprintf_s(Buf,"%1X",temp);
//	SendBuffer[Num++] = '0';
//	SendBuffer[Num++] = Buf[0];

	temp = ( Sum & 0xf0) >> 4;
	sprintf_s(Buf,"%1X",temp);
	SendBuffer[Num++] = Buf[0];

	temp = (Sum & 0xf);
	sprintf_s(Buf,"%1X",temp);
	SendBuffer[Num++] = Buf[0];
////////////////////////////////////////////////////////////////


	SendBuffer[Num++] = ')';
	SendBuffer[Num++] = CR;
	SendBuffer[Num++] = '\0';


	
		//WritecommBlock(SendBuffer,Num);
	    pFrame1->CommProc.WritecommBlock(SendBuffer,Num,1);
		//WritecommBlock("부시삽좃만아",12);
		if(pFrame1->FrameDlg.m_ChkOrgFrame)
		   pFrame1->FrameDlg.AddMessage(SendBuffer);
		else
		   pFrame1->FrameDlg.AddMessage(SendBuffer+6);

		PurgeComm(pFrame1->CommProc.m_CommInfo[1].hDev,PURGE_TXCLEAR);
	//}

//	}
//	SendBuffer[pkgnum+1]=')';
//	WritecommBlock(SendBuffer,5);
//	SendBuffer[5]=NULL;

	//pView1->MsgDisp.AddMessage(SendBuffer);
	//PurgeComm(theApp.m_CommInfo.hDev,PURGE_TXCLEAR);
}
*/



//RS232 Data 맵핑 루틴 
void CWriDataAnalizeProc::TransmitData()
{

}

