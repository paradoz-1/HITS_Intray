#ifndef     CONFIG_H
#define     CONFIG_H
typedef struct  {
	CString strIoDesc[4][16];
 	int IoFileNum;
	CString RecentFile;
	int DeviceNum;
	bool ChkAccount[2];
	bool ChkAutoRun[2] ;
	bool ChkAutoStop[2];
	bool ChkDio[2];
	bool ChkDryRun[2];
	bool ChkExit[2];
	bool ChkFileManager[2];
	bool ChkOption[2];
	bool ChkParameter[2];
	bool ChkOutTeach[2];
	bool ChkInTeach[2];
	bool ChkOutTest[2];
	bool ChkInTest[2];
	bool ChkModeChange;
	int ChangeTime;
	bool bPrsAutoMode;
	int nErrorNameNum[10];
    CRect InResChart;
	CRect OutResChart;
	CRect MarkReferImgRect;
	CRect DescRect;
	CRect Cam0PosRect;
	CRect Cam1PosRect;
	CRect Cam2PosRect;
	CRect Cam3PosRect;
	CRect ErrMsgRect;
	CRect AutoTeachRect;
	CString RecentLogFile;
	CString RecentLogPath;
	int LastChDay;
	bool bDefectImgSave;
	CRect ThresholdRect;
	CRect OcrReferImgRect;
	CString ServerFilePath;
	CString OpenUserWantFilePath;

	CString strFvDataPath;
	CString strPvDataPath;
	CString strErrorDataPath;
	CString strToviPath;
	int nAutoTeachRatioFinal;
	CString strImageSaveUse;
	CString strImageSavePath;
	int nInMarkSkipPos;
	CString strInMarkSkipChar;

	int nGrabber;		//ALPHA , METEUR
	float fPreAngle;
	float fFinAngle;
	
}_WCONFIG;  


typedef struct  {
	int scaleVis1Index;
	int scaleVis2Index;
	int scaleVis3Index;
}_SYSINFOCNFG;





#endif