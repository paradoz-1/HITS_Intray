# Microsoft Developer Studio Project File - Name="HITS" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=HITS - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "HITS.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "HITS.mak" CFG="HITS - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "HITS - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "HITS - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "HITS - Win32 Release"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 5
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "c:\hitvwork\Release"
# PROP Intermediate_Dir "c:\hitvwork\Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /Yu"stdafx.h" /FD /c
# ADD CPP /nologo /MT /W3 /GX /Zi /O2 /I ".\IPL\include" /I ".\OpenCV\include" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /Fr /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x412 /d "NDEBUG" /d "_AFXDLL"
# ADD RSC /l 0x412 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386
# ADD LINK32 multicam.lib Vfw32.lib winmm.lib EImgMs60.lib cv.lib cxcore.lib EInsMs60.lib EFndMs60.lib Emchms60.lib EOcrMS60.lib EasyMs60.lib ezdll.lib EObjMs60.lib EMsrMS60.lib EMsrMS60.lib MIL.LIB Adsapi32.lib /nologo /subsystem:windows /incremental:yes /map /debug /machine:I386 /out:"C:\HitvWork\hitech_151113_336.exe" /libpath:".\IPL\lib\msvc" /libpath:".\OpenCV\lib"

!ELSEIF  "$(CFG)" == "HITS - Win32 Debug"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 5
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "C:\HitvWork\Debug"
# PROP Intermediate_Dir "C:\HitvWork\Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /Yu"stdafx.h" /FD /GZ /c
# ADD CPP /nologo /MTd /W3 /GX /ZI /Od /I ".\IPL\include" /I ".\OpenCV\include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /FR /Yu"stdafx.h" /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x412 /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# ADD LINK32 multicam.lib Vfw32.lib winmm.lib EImgMs60d.lib cvd.lib cxcored.lib EInsMs60d.lib EFndMs60d.lib Emchms60d.lib EOcrMS60d.lib EasyMs60d.lib EObjMs60d.lib EMsrMS60d.lib EMsrMS60d.lib ezdll.lib MIL.LIB Adsapi32.lib /nologo /subsystem:windows /map /debug /machine:I386 /out:"C:\HitvWork\HITSd.exe" /pdbtype:sept /libpath:".\IPL\lib\msvc" /libpath:".\OpenCV\lib"
# SUBTRACT LINK32 /incremental:no

!ENDIF 

# Begin Target

# Name "HITS - Win32 Release"
# Name "HITS - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Group "ACTIVEX_CPP"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\font.cpp
# End Source File
# Begin Source File

SOURCE=.\mdctogglebutton.cpp
# End Source File
# Begin Source File

SOURCE=.\msflexgrid.cpp
# End Source File
# Begin Source File

SOURCE=.\picture.cpp
# End Source File
# Begin Source File

SOURCE=.\rowcursor.cpp
# End Source File
# End Group
# Begin Group "BOARD_CPP"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\ALPHA.cpp
# End Source File
# End Group
# Begin Group "CHART_CPP"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\ChrtCreate.cpp
# End Source File
# Begin Source File

SOURCE=.\DescCreate.cpp
# End Source File
# Begin Source File

SOURCE=.\DescDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgChrt1.cpp
# End Source File
# End Group
# Begin Group "INSPPROC_CPP"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\AutoProc.cpp
# End Source File
# Begin Source File

SOURCE=.\CommProc.cpp
# End Source File
# Begin Source File

SOURCE=.\EasyFind.cpp
# End Source File
# Begin Source File

SOURCE=.\EasyObject.cpp
# End Source File
# Begin Source File

SOURCE=.\Insp1.cpp
# End Source File
# Begin Source File

SOURCE=.\Insp2.cpp
# End Source File
# Begin Source File

SOURCE=.\Insp3.cpp
# End Source File
# Begin Source File

SOURCE=.\Insp4.cpp
# End Source File
# Begin Source File

SOURCE=.\InspMain.cpp
# End Source File
# Begin Source File

SOURCE=.\Proc.cpp
# End Source File
# Begin Source File

SOURCE=.\RecDataAnalizeProc.cpp
# End Source File
# Begin Source File

SOURCE=.\TeachProc.cpp
# End Source File
# Begin Source File

SOURCE=.\WriDataAnalizeProc.cpp
# End Source File
# End Group
# Begin Group "IOINFACE_CPP"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\Dio.cpp
# End Source File
# Begin Source File

SOURCE=.\IoInterface.cpp
# End Source File
# Begin Source File

SOURCE=.\IoPStatus.cpp
# End Source File
# Begin Source File

SOURCE=.\mmTimers.cpp
# End Source File
# Begin Source File

SOURCE=.\Piofunc.cpp
# End Source File
# Begin Source File

SOURCE=.\WorkFileNamChange.cpp
# End Source File
# End Group
# Begin Group "SCREEN_CPP"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\BaseImage.cpp
# End Source File
# Begin Source File

SOURCE=.\BitmapEx2.cpp
# End Source File
# Begin Source File

SOURCE=.\Dib.cpp
# End Source File
# Begin Source File

SOURCE=.\Dib2.cpp
# End Source File
# Begin Source File

SOURCE=.\DrawDib.cpp
# End Source File
# Begin Source File

SOURCE=.\ExceptLib.cpp
# End Source File
# Begin Source File

SOURCE=.\FlatScrollBar.cpp
# End Source File
# Begin Source File

SOURCE=.\HITSView.cpp
# End Source File
# Begin Source File

SOURCE=.\ImgScrnView1.cpp
# End Source File
# Begin Source File

SOURCE=.\ImgScrnView2.cpp
# End Source File
# Begin Source File

SOURCE=.\ImgScrnView3.cpp
# End Source File
# Begin Source File

SOURCE=.\ImgScrnView4.cpp
# End Source File
# Begin Source File

SOURCE=.\InfoBar.cpp
# End Source File
# Begin Source File

SOURCE=.\MenuDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\Scrn1ChildFrm.cpp
# End Source File
# Begin Source File

SOURCE=.\Scrn2ChildFrm.cpp
# End Source File
# Begin Source File

SOURCE=.\Scrn3ChildFrm.cpp
# End Source File
# Begin Source File

SOURCE=.\Scrn4ChildFrm.cpp
# End Source File
# End Group
# Begin Group "SUBCLASS_CPP"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\BitButton.cpp
# End Source File
# Begin Source File

SOURCE=.\BUTTON.cpp
# End Source File
# Begin Source File

SOURCE=.\ButtonEx2.cpp
# End Source File
# Begin Source File

SOURCE=.\clickbox.cpp
# End Source File
# Begin Source File

SOURCE=.\Graphic.cpp
# End Source File
# Begin Source File

SOURCE=.\Label.cpp
# End Source File
# Begin Source File

SOURCE=.\MyListBox.cpp
# End Source File
# Begin Source File

SOURCE=.\MyTracker.cpp
# End Source File
# Begin Source File

SOURCE=.\MyTracker2.cpp
# End Source File
# Begin Source File

SOURCE=.\Splash.cpp
# End Source File
# End Group
# Begin Group "PARAMETER_CPP"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\FileManagePage.cpp
# End Source File
# Begin Source File

SOURCE=.\ParaSheet.cpp
# End Source File
# Begin Source File

SOURCE=.\ParaWindow.cpp
# End Source File
# End Group
# Begin Group "ACCESS_CPP"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\LevelChange.cpp
# End Source File
# Begin Source File

SOURCE=.\LevelDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\PassDlg.cpp
# End Source File
# End Group
# Begin Source File

SOURCE=.\Algorithm.cpp
# End Source File
# Begin Source File

SOURCE=.\AniDialog.cpp
# End Source File
# Begin Source File

SOURCE=.\BallParaCtrl.cpp
# End Source File
# Begin Source File

SOURCE=.\CaliDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\ChildFrm.cpp
# End Source File
# Begin Source File

SOURCE=.\CommonPara.cpp
# End Source File
# Begin Source File

SOURCE=.\DataSocket.cpp
# End Source File
# Begin Source File

SOURCE=.\DebugDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\DemoPopupDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\Dib3.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgChrt2.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgCommTest.cpp
# End Source File
# Begin Source File

SOURCE=.\DryRunDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\EasyGauge.cpp
# End Source File
# Begin Source File

SOURCE=.\EditEx.cpp
# End Source File
# Begin Source File

SOURCE=.\ErrLogDb.cpp
# End Source File
# Begin Source File

SOURCE=.\ErrMsg.cpp
# End Source File
# Begin Source File

SOURCE=.\ErrorDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\EzInterface.cpp
# End Source File
# Begin Source File

SOURCE=.\FileWarnDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\FrameMonitorDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\FtpDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\GridCtrl.cpp
# End Source File
# Begin Source File

SOURCE=.\GridDropTarget.cpp
# End Source File
# Begin Source File

SOURCE=.\HITS.cpp
# End Source File
# Begin Source File

SOURCE=.\HITS.rc
# End Source File
# Begin Source File

SOURCE=.\HITSDoc.cpp
# End Source File
# Begin Source File

SOURCE=.\ImgSave8.cpp
# End Source File
# Begin Source File

SOURCE=.\InOcrPara.cpp
# End Source File
# Begin Source File

SOURCE=.\InOcrParaPage1.cpp
# End Source File
# Begin Source File

SOURCE=.\InOcrParaPage2.cpp
# End Source File
# Begin Source File

SOURCE=.\InPlaceEdit.cpp
# End Source File
# Begin Source File

SOURCE=.\InPlaceList.cpp
# End Source File
# Begin Source File

SOURCE=.\labelcontrol.cpp
# End Source File
# Begin Source File

SOURCE=.\LanInterface.cpp
# End Source File
# Begin Source File

SOURCE=.\Logger.cpp
# End Source File
# Begin Source File

SOURCE=.\MainFrm.cpp
# End Source File
# Begin Source File

SOURCE=.\MarkAutoTeachDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\MarkPara2.cpp
# End Source File
# Begin Source File

SOURCE=.\Markproc.cpp
# End Source File
# Begin Source File

SOURCE=.\MarkReferImg.cpp
# End Source File
# Begin Source File

SOURCE=.\MaskNumDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\Matrox.cpp
# End Source File
# Begin Source File

SOURCE=.\MenuEdigDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\MiniDumper.cpp
# End Source File
# Begin Source File

SOURCE=.\Mskelton.cpp
# End Source File
# Begin Source File

SOURCE=.\MyComBoBox.cpp
# End Source File
# Begin Source File

SOURCE=.\MyEditEx.cpp
# End Source File
# Begin Source File

SOURCE=.\NetWallTalk.cpp
# End Source File
# Begin Source File

SOURCE=.\Ocr.cpp
# End Source File
# Begin Source File

SOURCE=.\OCRInfoDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\OcrReferImg.cpp
# End Source File
# Begin Source File

SOURCE=.\OutPitchAdjDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\Pixel.cpp
# End Source File
# Begin Source File

SOURCE=.\PreviewDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\PROF.cpp
# End Source File
# Begin Source File

SOURCE=.\RejImgDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\ResultValue.cpp
# End Source File
# Begin Source File

SOURCE=.\SdProc.cpp
# End Source File
# Begin Source File

SOURCE=.\Segment.cpp
# End Source File
# Begin Source File

SOURCE=.\SetTh.cpp
# End Source File
# Begin Source File

SOURCE=.\StdAfx.cpp
# ADD CPP /Yc"stdafx.h"
# End Source File
# Begin Source File

SOURCE=.\SysDialogBar.cpp
# End Source File
# Begin Source File

SOURCE=.\SysStatus.cpp
# End Source File
# Begin Source File

SOURCE=.\TestBar.cpp
# End Source File
# Begin Source File

SOURCE=.\ThreadCtrl.cpp
# End Source File
# Begin Source File

SOURCE=.\TimeDefProc.cpp
# End Source File
# Begin Source File

SOURCE=.\TimerDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\TitleTip.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Group "ACTIVEX_H"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\font.h
# End Source File
# Begin Source File

SOURCE=.\mdctogglebutton.h
# End Source File
# Begin Source File

SOURCE=.\msflexgrid.h
# End Source File
# Begin Source File

SOURCE=.\picture.h
# End Source File
# Begin Source File

SOURCE=.\rowcursor.h
# End Source File
# Begin Source File

SOURCE=.\spinbutton.h
# End Source File
# End Group
# Begin Group "BOARD_H"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\ALPHA.h
# End Source File
# End Group
# Begin Group "CHART_H"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\ChrtCreate.h
# End Source File
# Begin Source File

SOURCE=.\DescCreate.h
# End Source File
# Begin Source File

SOURCE=.\DescDlg.h
# End Source File
# Begin Source File

SOURCE=.\DescDlg1.h
# End Source File
# Begin Source File

SOURCE=.\DescDlg2.h
# End Source File
# Begin Source File

SOURCE=.\DlgChrt1.h
# End Source File
# End Group
# Begin Group "INSPPROC_H"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\AutoProc.h
# End Source File
# Begin Source File

SOURCE=.\CommProc.h
# End Source File
# Begin Source File

SOURCE=.\EasyFind.h
# End Source File
# Begin Source File

SOURCE=.\EasyObject.h
# End Source File
# Begin Source File

SOURCE=.\Insp1.h
# End Source File
# Begin Source File

SOURCE=.\Insp2.h
# End Source File
# Begin Source File

SOURCE=.\Insp3.h
# End Source File
# Begin Source File

SOURCE=.\Insp4.h
# End Source File
# Begin Source File

SOURCE=.\Proc.h
# End Source File
# Begin Source File

SOURCE=.\PrsProc.h
# End Source File
# Begin Source File

SOURCE=.\RecDataAnalizeProc.h
# End Source File
# Begin Source File

SOURCE=.\TeachProc.h
# End Source File
# Begin Source File

SOURCE=.\WriDataAnalizeProc.h
# End Source File
# End Group
# Begin Group "IOINFACE_H"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\Dio.h
# End Source File
# Begin Source File

SOURCE=.\InspMain.h
# End Source File
# Begin Source File

SOURCE=.\Iodef.h
# End Source File
# Begin Source File

SOURCE=.\IoInterface.h
# End Source File
# Begin Source File

SOURCE=.\IoPStatus.h
# End Source File
# Begin Source File

SOURCE=.\mmTimers.h
# End Source File
# Begin Source File

SOURCE=.\Piofunc.h
# End Source File
# Begin Source File

SOURCE=.\WorkFileNamChange.h
# End Source File
# End Group
# Begin Group "SCREEN_H"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\BaseImage.h
# End Source File
# Begin Source File

SOURCE=.\BitmapEx2.h
# End Source File
# Begin Source File

SOURCE=.\Dib.h
# End Source File
# Begin Source File

SOURCE=.\Dib2.h
# End Source File
# Begin Source File

SOURCE=.\DrawDib.h
# End Source File
# Begin Source File

SOURCE=.\ExceptLib.h
# End Source File
# Begin Source File

SOURCE=.\FlatScrollBar.h
# End Source File
# Begin Source File

SOURCE=.\HITSView.h
# End Source File
# Begin Source File

SOURCE=.\ImgScrnView1.h
# End Source File
# Begin Source File

SOURCE=.\ImgScrnView2.h
# End Source File
# Begin Source File

SOURCE=.\ImgScrnView3.h
# End Source File
# Begin Source File

SOURCE=.\ImgScrnView4.h
# End Source File
# Begin Source File

SOURCE=.\InfoBar.h
# End Source File
# Begin Source File

SOURCE=.\MenuDlg.h
# End Source File
# Begin Source File

SOURCE=.\Scrn1ChildFrm.h
# End Source File
# Begin Source File

SOURCE=.\Scrn2ChildFrm.h
# End Source File
# Begin Source File

SOURCE=.\Scrn3ChildFrm.h
# End Source File
# Begin Source File

SOURCE=.\Scrn4ChildFrm.h
# End Source File
# End Group
# Begin Group "SUBCLASS_H"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\BitButton.h
# End Source File
# Begin Source File

SOURCE=.\BUTTON.h
# End Source File
# Begin Source File

SOURCE=.\ButtonEx2.h
# End Source File
# Begin Source File

SOURCE=.\clickbox.h
# End Source File
# Begin Source File

SOURCE=.\Label.h
# End Source File
# Begin Source File

SOURCE=.\MyListBox.h
# End Source File
# Begin Source File

SOURCE=.\MyTracker.h
# End Source File
# Begin Source File

SOURCE=.\MyTracker2.h
# End Source File
# Begin Source File

SOURCE=.\Splash.h
# End Source File
# End Group
# Begin Group "PARAMETER_H"

# PROP Default_Filter ""
# Begin Group "ACCESS_H"

# PROP Default_Filter ""
# End Group
# Begin Source File

SOURCE=.\BallParaCtrl.h
# End Source File
# Begin Source File

SOURCE=.\FileManagePage.h
# End Source File
# Begin Source File

SOURCE=.\ParaSheet.h
# End Source File
# Begin Source File

SOURCE=.\ParaWindow.h
# End Source File
# End Group
# Begin Group "ACCESS_H No. 1"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\LevelChange.h
# End Source File
# Begin Source File

SOURCE=.\LevelDlg.h
# End Source File
# Begin Source File

SOURCE=.\PassDlg.h
# End Source File
# End Group
# Begin Source File

SOURCE=.\Algorithm.h
# End Source File
# Begin Source File

SOURCE=.\AniDialog.h
# End Source File
# Begin Source File

SOURCE=.\CaliDlg.h
# End Source File
# Begin Source File

SOURCE=.\ChildFrm.h
# End Source File
# Begin Source File

SOURCE=.\Commondef.h
# End Source File
# Begin Source File

SOURCE=.\CommonPara.h
# End Source File
# Begin Source File

SOURCE=.\Config.h
# End Source File
# Begin Source File

SOURCE=.\DataSocket.h
# End Source File
# Begin Source File

SOURCE=.\DebugDlg.h
# End Source File
# Begin Source File

SOURCE=.\DemoPopupDlg.h
# End Source File
# Begin Source File

SOURCE=.\Dib3.h
# End Source File
# Begin Source File

SOURCE=.\DlgChrt2.h
# End Source File
# Begin Source File

SOURCE=.\DryRunDlg.h
# End Source File
# Begin Source File

SOURCE=.\EasyGauge.h
# End Source File
# Begin Source File

SOURCE="C:\Program Files\Euresys\eVision\Include\EBGA.h"
# End Source File
# Begin Source File

SOURCE=.\EditEx.h
# End Source File
# Begin Source File

SOURCE=.\ErrLogDb.h
# End Source File
# Begin Source File

SOURCE=.\ErrMsg.h
# End Source File
# Begin Source File

SOURCE=.\ErrMsgDef.h
# End Source File
# Begin Source File

SOURCE=.\ErrorDlg.h
# End Source File
# Begin Source File

SOURCE=.\EzInterface.h
# End Source File
# Begin Source File

SOURCE=.\FileWarnDlg.h
# End Source File
# Begin Source File

SOURCE=.\FrameMonitorDlg.h
# End Source File
# Begin Source File

SOURCE=.\FtpDlg.h
# End Source File
# Begin Source File

SOURCE=.\Gendif.h
# End Source File
# Begin Source File

SOURCE=.\Graphic.h
# End Source File
# Begin Source File

SOURCE=.\GridCtrl.h
# End Source File
# Begin Source File

SOURCE=.\GridDropTarget.h
# End Source File
# Begin Source File

SOURCE=.\HITS.h
# End Source File
# Begin Source File

SOURCE=.\HITSDoc.h
# End Source File
# Begin Source File

SOURCE=.\ImgSave8.h
# End Source File
# Begin Source File

SOURCE=.\InOcrPara.h
# End Source File
# Begin Source File

SOURCE=.\InOcrParaPage1.h
# End Source File
# Begin Source File

SOURCE=.\InOcrParaPage2.h
# End Source File
# Begin Source File

SOURCE=.\InPlaceEdit.h
# End Source File
# Begin Source File

SOURCE=.\InPlaceList.h
# End Source File
# Begin Source File

SOURCE=.\labelcontrol.h
# End Source File
# Begin Source File

SOURCE=.\LanInterface.h
# End Source File
# Begin Source File

SOURCE=.\Logger.h
# End Source File
# Begin Source File

SOURCE=.\MainFrm.h
# End Source File
# Begin Source File

SOURCE=.\MarkAutoTeachDlg.h
# End Source File
# Begin Source File

SOURCE=.\MarkPara2.h
# End Source File
# Begin Source File

SOURCE=.\Markproc.h
# End Source File
# Begin Source File

SOURCE=.\MarkReferImg.h
# End Source File
# Begin Source File

SOURCE=.\MaskNumDlg.h
# End Source File
# Begin Source File

SOURCE=.\Matrox.h
# End Source File
# Begin Source File

SOURCE=.\MenuEdigDlg.h
# End Source File
# Begin Source File

SOURCE=.\MiniDumper.h
# End Source File
# Begin Source File

SOURCE=.\Mskelton.h
# End Source File
# Begin Source File

SOURCE=.\MyComBoBox.h
# End Source File
# Begin Source File

SOURCE=.\MyEditEx.h
# End Source File
# Begin Source File

SOURCE=.\myVECTOR.h
# End Source File
# Begin Source File

SOURCE=.\NetWallTalk.h
# End Source File
# Begin Source File

SOURCE=.\Ocr.h
# End Source File
# Begin Source File

SOURCE=.\OCRInfoDlg.h
# End Source File
# Begin Source File

SOURCE=.\OcrReferImg.h
# End Source File
# Begin Source File

SOURCE=.\OutPitchAdjDlg.h
# End Source File
# Begin Source File

SOURCE=.\Pixel.h
# End Source File
# Begin Source File

SOURCE=.\PreviewDlg.h
# End Source File
# Begin Source File

SOURCE=.\RejImgDlg.h
# End Source File
# Begin Source File

SOURCE=.\Resource.h
# End Source File
# Begin Source File

SOURCE=.\ResultValue.h
# End Source File
# Begin Source File

SOURCE=.\Scrn5ChildFrm.h
# End Source File
# Begin Source File

SOURCE=.\SdProc.h
# End Source File
# Begin Source File

SOURCE=.\Segment.h
# End Source File
# Begin Source File

SOURCE=.\SetTh.h
# End Source File
# Begin Source File

SOURCE=.\StdAfx.h
# End Source File
# Begin Source File

SOURCE=.\SysDialogBar.h
# End Source File
# Begin Source File

SOURCE=.\SysStatus.h
# End Source File
# Begin Source File

SOURCE=.\TestBar.h
# End Source File
# Begin Source File

SOURCE=.\ThreadCtrl.h
# End Source File
# Begin Source File

SOURCE=.\TimeDefProc.h
# End Source File
# Begin Source File

SOURCE=.\TimerDlg.h
# End Source File
# Begin Source File

SOURCE=.\TitleTip.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=.\MenuRes\AutoRunD.bmp
# End Source File
# Begin Source File

SOURCE=.\MenuRes\AutoRunDF.bmp
# End Source File
# Begin Source File

SOURCE=.\MenuRes\AutoRunU.bmp
# End Source File
# Begin Source File

SOURCE=.\MenuRes\AutoRunUF.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bitmap1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bitmap2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bkdlg.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00001.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00002.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00003.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00019.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00020.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00022.bmp
# End Source File
# Begin Source File

SOURCE=.\res\cursor1.cur
# End Source File
# Begin Source File

SOURCE=.\res\cursor2.cur
# End Source File
# Begin Source File

SOURCE=.\res\cursor3.cur
# End Source File
# Begin Source File

SOURCE=.\res\dir_pin2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\good.bmp
# End Source File
# Begin Source File

SOURCE=.\res\HanChangeLevel.bmp
# End Source File
# Begin Source File

SOURCE=.\res\HanPasswordSave.bmp
# End Source File
# Begin Source File

SOURCE=.\res\hitlogo.bmp
# End Source File
# Begin Source File

SOURCE=.\res\HITS.ico
# End Source File
# Begin Source File

SOURCE=.\res\HITS.rc2
# End Source File
# Begin Source File

SOURCE=.\res\HITSDoc.ico
# End Source File
# Begin Source File

SOURCE=.\res\icon1.ico
# End Source File
# Begin Source File

SOURCE=.\res\LOGIN.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Account.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Account_Down.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Account_Gray.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Account_Up.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_AutoRun.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_AutoRun_Down.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_AutoRun_Gray.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_AutoRun_Up.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_BaTang.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_DIO.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Dio_Down.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Dio_Gray.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Dio_Up.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_DryRun.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_DryRun_Down.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_DryRun_Gray.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_DryRun_Up.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Exit.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Exit_Down.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Exit_Gray.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Exit_Up.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_FileManager_Down.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_FileManager_Gray.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_FileManager_Up.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_FinalAutoRun_Down.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_FinalAutoRun_Gray.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_FinalAutoRun_Up.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Option.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Option_Down.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Option_Gray.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Option_Up.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Parameter.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Parameter_Down.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Parameter_Gray.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Parameter_Up.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_PreAutoRun_Down.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_PreAutoRun_Gray.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_PreAutoRun_Up.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Stop.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Stop_Down.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Stop_Gray.bmp
# End Source File
# Begin Source File

SOURCE=.\res\m_Stop_Up.bmp
# End Source File
# Begin Source File

SOURCE=.\res\menufocu.bmp
# End Source File
# Begin Source File

SOURCE=.\res\move4way.cur
# End Source File
# Begin Source File

SOURCE=.\res\nodrop.cur
# End Source File
# Begin Source File

SOURCE=.\res\ok.bmp
# End Source File
# Begin Source File

SOURCE=.\MenuRes\OpenD.bmp
# End Source File
# Begin Source File

SOURCE=.\MenuRes\OpenDF.bmp
# End Source File
# Begin Source File

SOURCE=.\MenuRes\OpenU.bmp
# End Source File
# Begin Source File

SOURCE=.\MenuRes\OpenUF.bmp
# End Source File
# Begin Source File

SOURCE=.\res\sarrows.cur
# End Source File
# Begin Source File

SOURCE=.\res\Splash2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\splitv.cur
# End Source File
# Begin Source File

SOURCE=.\res\Splsh16.bmp
# End Source File
# Begin Source File

SOURCE=.\res\system2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\trck4way.cur
# End Source File
# Begin Source File

SOURCE=.\res\trcknesw.cur
# End Source File
# Begin Source File

SOURCE=.\res\trckns.cur
# End Source File
# Begin Source File

SOURCE=.\res\trcknwse.cur
# End Source File
# Begin Source File

SOURCE=.\res\trckwe.cur
# End Source File
# Begin Source File

SOURCE=.\res\zoom.bmp
# End Source File
# Begin Source File

SOURCE=.\res\zoomfit1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\zoomfit2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\zoomin1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\zoomind1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\zoomout1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\zoomoutd.bmp
# End Source File
# Begin Source File

SOURCE=.\res\zoomoutf.bmp
# End Source File
# End Group
# Begin Source File

SOURCE=.\Readme_150522.txt
# End Source File
# End Target
# End Project
# Section HITS : {3044215A-4489-46F1-8DED-8A35A022E177}
# 	2:10:TitleTip.h:TitleTip.h
# 	2:16:CLASS: CTitleTip:CTitleTip
# 	2:12:TitleTip.cpp:TitleTip.cpp
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {2FEA5270-3610-4610-8C6F-8A5B15C48E45}
# 	2:21:DefaultSinkHeaderFile:comitoggleswitch.h
# 	2:16:DefaultSinkClass:CComiToggleSwitch
# End Section
# Section HITS : {72ADFD62-2C39-11D0-9903-00A0C91BC942}
# 	2:27:ActiveX Control Containment:1
# End Section
# Section HITS : {C0854A17-DAAE-4F80-9223-6A54A81DCE97}
# 	2:15:CLASS: CInfoBar:CInfoBar
# 	2:11:InfoBar.cpp:InfoBar.cpp
# 	2:9:InfoBar.h:InfoBar.h
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {7C519692-C2C7-4223-BF5B-1ABEFF5F1285}
# 	1:16:IDD_LEVEL_CHANGE:115
# 	2:16:Resource Include:resource.h
# 	2:19:CLASS: CLevelChange:CLevelChange
# 	2:10:ENUM: enum:enum
# 	2:16:IDD_LEVEL_CHANGE:IDD_LEVEL_CHANGE
# 	2:13:LevelChange.h:LevelChange.h
# 	2:15:LevelChange.cpp:LevelChange.cpp
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {188E3F45-5380-4166-ADFD-3F7B9520CCB5}
# 	1:18:IDD_DLG_WORKCHANGE:108
# 	2:16:Resource Include:resource.h
# 	2:25:CLASS: CWorkFileNamChange:CWorkFileNamChange
# 	2:19:WorkFileNamChange.h:WorkFileNamChange.h
# 	2:10:ENUM: enum:enum
# 	2:21:WorkFileNamChange.cpp:WorkFileNamChange.cpp
# 	2:19:Application Include:hits.h
# 	2:18:IDD_DLG_WORKCHANGE:IDD_DLG_WORKCHANGE
# End Section
# Section HITS : {40103391-A5BC-4B88-9BD8-E2BB9DEC05AF}
# 	2:12:GridCtrl.cpp:GridCtrl1.cpp
# 	2:21:CLASS: tagGV_DISPINFO:tagGV_DISPINFO
# 	2:10:GridCtrl.h:GridCtrl1.h
# 	2:16:CLASS: CGridCtrl:CGridCtrl
# 	2:16:TYPEDEF: GV_ITEM:GV_ITEM
# 	2:20:TYPEDEF: NM_GRIDVIEW:NM_GRIDVIEW
# 	2:20:TYPEDEF: GV_DISPINFO:GV_DISPINFO
# 	2:15:CLASS: _GV_ITEM:_GV_ITEM
# 	2:17:TYPEDEF: GRID_ROW:GRID_ROW
# 	2:16:CLASS: CGridCell:CGridCell
# 	2:19:Application Include:hits.h
# 	2:21:CLASS: tagNM_GRIDVIEW:tagNM_GRIDVIEW
# End Section
# Section HITS : {667A05DF-4840-4A7E-95DF-1C146669D971}
# 	2:11:BaseImage.h:BaseImage.h
# 	2:17:CLASS: CBaseImage:CBaseImage
# 	2:12:CLASS: COLOR:COLOR
# 	2:19:Application Include:hits.h
# 	2:13:BaseImage.cpp:BaseImage.cpp
# End Section
# Section HITS : {1DF16A2B-C095-41CF-92A0-5839E11F4B7A}
# 	1:21:IDD_DLG_FRAME_MONITOR:127
# 	2:16:Resource Include:resource.h
# 	2:17:FrameMonitorDlg.h:FrameMonitorDlg.h
# 	2:21:IDD_DLG_FRAME_MONITOR:IDD_DLG_FRAME_MONITOR
# 	2:23:CLASS: CFrameMonitorDlg:CFrameMonitorDlg
# 	2:19:FrameMonitorDlg.cpp:FrameMonitorDlg.cpp
# 	2:10:ENUM: enum:enum
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {04598FC1-866C-11CF-AB7C-00AA00C08FCF}
# 	2:5:Class:CLabelControl
# 	2:10:HeaderFile:labelcontrol.h
# 	2:8:ImplFile:labelcontrol.cpp
# End Section
# Section HITS : {7DB81C23-179D-4B9F-8EB2-06C3027BAF14}
# 	1:9:IDD_DEBUG:167
# 	2:16:Resource Include:resource.h
# 	2:16:CLASS: CDebugDlg:CDebugDlg
# 	2:10:DebugDlg.h:DebugDlg.h
# 	2:10:ENUM: enum:enum
# 	2:9:IDD_DEBUG:IDD_DEBUG
# 	2:19:Application Include:hits.h
# 	2:12:DebugDlg.cpp:DebugDlg.cpp
# End Section
# Section HITS : {C0B97AC2-22BD-4E40-B4F2-1D936E397B95}
# 	1:12:IDD_DESC_DLG:105
# 	2:16:Resource Include:resource.h
# 	2:11:DescDlg.cpp:DescDlg.cpp
# 	2:9:DescDlg.h:DescDlg.h
# 	2:10:ENUM: enum:enum
# 	2:12:IDD_DESC_DLG:IDD_DESC_DLG
# 	2:15:CLASS: CDescDlg:CDescDlg
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {72ADFD76-2C39-11D0-9903-00A0C91BC942}
# 	1:26:CG_IDS_SOCKETS_INIT_FAILED:199
# 	2:17:WinSocketsApplied:WinSocketsApplied
# End Section
# Section HITS : {8BD21D60-EC42-11CE-9E0D-00AA006002F3}
# 	2:21:DefaultSinkHeaderFile:mdctogglebutton.h
# 	2:16:DefaultSinkClass:CMdcToggleButton
# End Section
# Section HITS : {FE0E8159-C946-4E8B-A6F8-7FA48A4EDC07}
# 	2:10:clickbox.h:clickbox.h
# 	2:16:CLASS: CClickbox:CClickbox
# 	2:12:clickbox.cpp:clickbox.cpp
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {91964B82-698C-42B0-B0D1-7A808E3F3523}
# 	2:19:CLASS: CInPlaceEdit:CInPlaceEdit
# 	2:15:InPlaceEdit.cpp:InPlaceEdit.cpp
# 	2:19:Application Include:hits.h
# 	2:13:InPlaceEdit.h:InPlaceEdit.h
# End Section
# Section HITS : {08887ED1-8D6D-41AB-813A-FB1CEFA6C663}
# 	2:13:BitmapEx2.cpp:BitmapEx2.cpp
# 	2:17:CLASS: CBitmapEx2:CBitmapEx2
# 	2:11:BitmapEx2.h:BitmapEx2.h
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {FC716CB1-DE7A-4B02-A330-80D8491EAB27}
# 	2:14:DescCreate.cpp:DescCreate.cpp
# 	2:18:CLASS: CDescCreate:CDescCreate
# 	2:19:Application Include:hits.h
# 	2:12:DescCreate.h:DescCreate.h
# End Section
# Section HITS : {22F60ADE-1942-4564-97B4-E5978E378146}
# 	2:14:ChrtCreate.cpp:ChrtCreate.cpp
# 	2:18:CLASS: CChrtCreate:CChrtCreate
# 	2:19:Application Include:hits.h
# 	2:12:ChrtCreate.h:ChrtCreate.h
# End Section
# Section HITS : {C154A070-A74C-40DA-A6E7-0506CABEFACF}
# 	2:8:Splash.h:Splash.h
# 	2:10:Splash.cpp:Splash.cpp
# 	2:19:Application Include:hits.h
# 	2:17:CLASS: CSplashWnd:CSplashWnd
# End Section
# Section HITS : {3B9C0C23-8898-4818-8E41-D50DA7251EAA}
# 	1:12:IDD_MENU_DLG:113
# 	2:16:Resource Include:resource.h
# 	2:12:IDD_MENU_DLG:IDD_MENU_DLG
# 	2:9:MenuDlg.h:MenuDlg.h
# 	2:10:ENUM: enum:enum
# 	2:15:CLASS: CMenuDlg:CMenuDlg
# 	2:11:MenuDlg.cpp:MenuDlg.cpp
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {A47A563F-17AD-4801-82A1-C618E02F41F2}
# 	1:14:IDD_DLG_ARRAYS:111
# 	2:16:Resource Include:resource.h
# 	2:11:PArrays.cpp:PArrays.cpp
# 	2:10:ENUM: enum:enum
# 	2:9:PArrays.h:PArrays.h
# 	2:19:Application Include:hits.h
# 	2:14:IDD_DLG_ARRAYS:IDD_DLG_ARRAYS
# 	2:15:CLASS: CPArrays:CPArrays
# End Section
# Section HITS : {074FBEA8-A5FF-49D6-97C6-99893972C100}
# 	1:14:IDD_INOCR_PARA:198
# 	2:16:Resource Include:resource.h
# 	2:13:InOcrPara.cpp:InOcrPara.cpp
# 	2:10:ENUM: enum:enum
# 	2:17:CLASS: CInOcrPara:CInOcrPara
# 	2:19:Application Include:hits.h
# 	2:14:IDD_INOCR_PARA:IDD_INOCR_PARA
# 	2:11:InOcrPara.h:InOcrPara.h
# End Section
# Section HITS : {CC2C1D0A-8334-4756-969C-82E1142DF128}
# 	1:13:IDD_DESC_DLG1:125
# 	2:16:Resource Include:resource.h
# 	2:11:DescDlg.cpp:DescDlg1.cpp
# 	2:9:DescDlg.h:DescDlg1.h
# 	2:10:ENUM: enum:enum
# 	2:12:IDD_DESC_DLG:IDD_DESC_DLG1
# 	2:15:CLASS: CDescDlg:CDescDlg
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {05BE2E1B-891D-43C6-8B51-988A76123818}
# 	1:14:IDD_DLG_CHART1:106
# 	2:16:Resource Include:resource.h
# 	2:16:CLASS: CDlgChrt1:CDlgChrt1
# 	2:10:ENUM: enum:enum
# 	2:14:IDD_DLG_CHART1:IDD_DLG_CHART1
# 	2:10:DlgChrt1.h:DlgChrt1.h
# 	2:12:DlgChrt1.cpp:DlgChrt1.cpp
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {269E41C2-C72D-4628-BEBB-9AA96CEE484E}
# 	1:17:IDD_DLG_COMM_TEST:126
# 	2:16:Resource Include:resource.h
# 	2:19:CLASS: CDlgCommTest:CDlgCommTest
# 	2:10:ENUM: enum:enum
# 	2:17:IDD_DLG_COMM_TEST:IDD_DLG_COMM_TEST
# 	2:19:Application Include:hits.h
# 	2:15:DlgCommTest.cpp:DlgCommTest.cpp
# 	2:13:DlgCommTest.h:DlgCommTest.h
# End Section
# Section HITS : {C94D88F5-3089-4165-AFE0-1F79A4DD1B6A}
# 	2:14:CLASS: _LINEAR:_LINEAR
# 	2:16:TYPEDEF: _LINEAR:_LINEAR
# 	2:8:SdProc.h:SdProc.h
# 	2:10:SdProc.cpp:SdProc.cpp
# 	2:19:Application Include:hits.h
# 	2:14:CLASS: CSdProc:CSdProc
# End Section
# Section HITS : {9F6AA700-D188-11CD-AD48-00AA003C9CB6}
# 	2:5:Class:CRowCursor
# 	2:10:HeaderFile:rowcursor.h
# 	2:8:ImplFile:rowcursor.cpp
# End Section
# Section HITS : {6138DA45-ED93-46E9-B467-62AB38564122}
# 	2:13:ExceptLib.cpp:ExceptLib.cpp
# 	2:11:ExceptLib.h:ExceptLib.h
# 	2:17:CLASS: CExceptLib:CExceptLib
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {80D3C57C-B91D-4357-8ACF-65C0BAC7E506}
# 	2:9:Piofunc.h:Piofunc.h
# 	2:14:CLASS: Piofunc:Piofunc
# 	2:19:Application Include:hits.h
# 	2:11:Piofunc.cpp:Piofunc.cpp
# End Section
# Section HITS : {770347C5-8101-4DEE-95B8-8FC45651ED7A}
# 	1:14:IDD_PREVIEWDLG:189
# 	2:16:Resource Include:resource.h
# 	2:12:PreviewDlg.h:PreviewDlg.h
# 	2:18:CLASS: CPreviewDlg:CPreviewDlg
# 	2:14:PreviewDlg.cpp:PreviewDlg.cpp
# 	2:10:ENUM: enum:enum
# 	2:14:IDD_PREVIEWDLG:IDD_PREVIEWDLG
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {DCF3EC0D-7B75-4E41-A35F-379E4049E496}
# 	2:15:CLASS: CDrawDib:CDrawDib
# 	2:11:DrawDib.cpp:DrawDib.cpp
# 	2:19:Application Include:hits.h
# 	2:9:DrawDib.h:DrawDib.h
# End Section
# Section HITS : {9999880C-7AC2-4B5D-A43E-430AFBE8CB5B}
# 	2:27:CLASS: CExtStatusControlBar:CExtStatusControlBar
# 	2:21:extstatuscontrolbar.h:extstatuscontrolbar.h
# 	2:19:Application Include:hits.h
# 	2:23:extstatuscontrolbar.cpp:extstatuscontrolbar.cpp
# End Section
# Section HITS : {84DE12AE-B63C-49CC-90AC-92486E9729E5}
# 	2:20:CLASS: CBallParaCtrl:CBallParaCtrl
# 	2:14:BallParaCtrl.h:BallParaCtrl2.h
# 	2:16:BallParaCtrl.cpp:BallParaCtrl1.cpp
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {05C8A988-947E-4024-93FC-4E7BD0AF7E0B}
# 	2:19:CLASS: CIoInterface:CIoInterface
# 	2:19:Application Include:hits.h
# 	2:13:IoInterface.h:IoInterface.h
# 	2:15:IoInterface.cpp:IoInterface.cpp
# End Section
# Section HITS : {04598FC4-866C-11CF-AB7C-00AA00C08FCF}
# 	2:5:Class:CCommandButton
# 	2:10:HeaderFile:commandbutton1.h
# 	2:8:ImplFile:commandbutton1.cpp
# End Section
# Section HITS : {B3B5C6D0-9A24-49C0-86A0-7F160DC14BD2}
# 	1:12:IDD_ERRORDLG:114
# 	2:16:Resource Include:resource.h
# 	2:16:CLASS: CErrorDlg:CErrorDlg
# 	2:10:ENUM: enum:enum
# 	2:12:ErrorDlg.cpp:ErrorDlg.cpp
# 	2:10:ErrorDlg.h:ErrorDlg.h
# 	2:19:Application Include:hits.h
# 	2:12:IDD_ERRORDLG:IDD_ERRORDLG
# End Section
# Section HITS : {B4F4831A-BAAF-40AF-93DC-89A36369129F}
# 	1:16:IDD_DLG_OCR_INFO:197
# 	2:16:Resource Include:resource.h
# 	2:18:CLASS: COCRInfoDlg:COCRInfoDlg
# 	2:14:OCRInfoDlg.cpp:OCRInfoDlg.cpp
# 	2:10:ENUM: enum:enum
# 	2:19:Application Include:hits.h
# 	2:12:OCRInfoDlg.h:OCRInfoDlg.h
# 	2:16:IDD_DLG_OCR_INFO:IDD_DLG_OCR_INFO
# End Section
# Section HITS : {62395D7A-7935-45AD-83E1-767CD69E80F9}
# 	2:12:CLASS: ALPHA:ALPHA
# 	2:19:Application Include:hits.h
# 	2:7:ALPHA.h:ALPHA.h
# 	2:9:ALPHA.cpp:ALPHA.cpp
# End Section
# Section HITS : {978C9E23-D4B0-11CE-BF2D-00AA003F40D0}
# 	2:21:DefaultSinkHeaderFile:labelcontrol.h
# 	2:16:DefaultSinkClass:CLabelControl
# End Section
# Section HITS : {3C1BA4CD-6DE2-46E0-BA04-5EFD1DFA53A2}
# 	2:13:InPlaceList.h:InPlaceList.h
# 	2:17:CLASS: CComboEdit:CComboEdit
# 	2:19:CLASS: CInPlaceList:CInPlaceList
# 	2:19:Application Include:hits.h
# 	2:15:InPlaceList.cpp:InPlaceList.cpp
# End Section
# Section HITS : {C66580FB-A5DF-48F1-9EAC-8A7F189AA5B5}
# 	2:7:Label.h:Label.h
# 	2:13:CLASS: CLabel:CLabel
# 	2:15:ENUM: FlashType:FlashType
# 	2:9:Label.cpp:Label.cpp
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {89C97B7F-E17D-4699-B444-4F5615187B5F}
# 	1:12:IDD_PASS_DLG:117
# 	2:16:Resource Include:resource.h
# 	2:15:CLASS: CPassDlg:CPassDlg
# 	2:10:ENUM: enum:enum
# 	2:9:PassDlg.h:PassDlg.h
# 	2:12:IDD_PASS_DLG:IDD_PASS_DLG
# 	2:11:PassDlg.cpp:PassDlg.cpp
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {8BD21D63-EC42-11CE-9E0D-00AA006002F3}
# 	2:5:Class:CMdcToggleButton
# 	2:10:HeaderFile:mdctogglebutton.h
# 	2:8:ImplFile:mdctogglebutton.cpp
# End Section
# Section HITS : {79176FB0-B7F2-11CE-97EF-00AA006D2776}
# 	2:21:DefaultSinkHeaderFile:spinbutton.h
# 	2:16:DefaultSinkClass:CSpinbutton
# End Section
# Section HITS : {0305D8ED-29FD-497E-B3B5-8E7CDD955767}
# 	2:21:CLASS: CFlatScrollBar:CFlatScrollBar
# 	2:15:FlatScrollBar.h:FlatScrollBar.h
# 	2:19:Application Include:hits.h
# 	2:17:FlatScrollBar.cpp:FlatScrollBar.cpp
# End Section
# Section HITS : {D7C5EF59-DABE-43E2-9C4E-9404124E436E}
# 	2:11:BitButton.h:BitButton.h
# 	2:17:CLASS: CBitButton:CBitButton
# 	2:19:Application Include:hits.h
# 	2:13:BitButton.cpp:BitButton.cpp
# End Section
# Section HITS : {0F661CCE-2006-4AA8-A52F-227D2B9627E8}
# 	1:11:IDD_DIO_PAN:109
# 	2:16:Resource Include:resource.h
# 	2:7:Dio.cpp:Dio.cpp
# 	2:11:CLASS: CDio:CDio
# 	2:11:IDD_DIO_PAN:IDD_DIO_PAN
# 	2:10:ENUM: enum:enum
# 	2:5:Dio.h:Dio.h
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {5A863150-ABEA-4EBF-A9AE-CD39966CD86B}
# 	1:13:IDD_LEVEL_DLG:116
# 	2:16:Resource Include:resource.h
# 	2:10:ENUM: enum:enum
# 	2:16:CLASS: CLevelDlg:CLevelDlg
# 	2:13:IDD_LEVEL_DLG:IDD_LEVEL_DLG
# 	2:19:Application Include:hits.h
# 	2:10:LevelDlg.h:LevelDlg.h
# 	2:12:LevelDlg.cpp:LevelDlg.cpp
# End Section
# Section HITS : {D424C243-A595-4DB7-B445-445C32947500}
# 	2:12:GridCtrl.cpp:GridCtrl.cpp
# 	2:21:CLASS: tagGV_DISPINFO:tagGV_DISPINFO
# 	2:10:GridCtrl.h:GridCtrl.h
# 	2:16:CLASS: CGridCtrl:CGridCtrl
# 	2:16:TYPEDEF: GV_ITEM:GV_ITEM
# 	2:20:TYPEDEF: NM_GRIDVIEW:NM_GRIDVIEW
# 	2:20:TYPEDEF: GV_DISPINFO:GV_DISPINFO
# 	2:15:CLASS: _GV_ITEM:_GV_ITEM
# 	2:17:TYPEDEF: GRID_ROW:GRID_ROW
# 	2:16:CLASS: CGridCell:CGridCell
# 	2:19:Application Include:hits.h
# 	2:21:CLASS: tagNM_GRIDVIEW:tagNM_GRIDVIEW
# End Section
# Section HITS : {5F4DF280-531B-11CF-91F6-C2863C385E30}
# 	2:5:Class:CMSFlexGrid
# 	2:10:HeaderFile:msflexgrid.h
# 	2:8:ImplFile:msflexgrid.cpp
# End Section
# Section HITS : {99484499-8A02-4885-A256-92C2B829A6BD}
# 	2:11:Algorithm.h:Algorithm.h
# 	2:17:CLASS: CAlgorithm:CAlgorithm
# 	2:19:Application Include:hits.h
# 	2:13:Algorithm.cpp:Algorithm.cpp
# End Section
# Section HITS : {6262D3A0-531B-11CF-91F6-C2863C385E30}
# 	2:21:DefaultSinkHeaderFile:msflexgrid.h
# 	2:16:DefaultSinkClass:CMSFlexGrid
# End Section
# Section HITS : {400CB105-4AF6-4CC4-8A2E-EF7DAB6B6A47}
# 	2:7:Insp1.h:Insp1.h
# 	2:13:CLASS: CInsp1:CInsp1
# 	2:9:Insp1.cpp:Insp1.cpp
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {B49B46E9-A67B-491A-81EB-8CF220232BCA}
# 	2:5:Dib.h:Dib.h
# 	2:7:Dib.cpp:Dib.cpp
# 	2:11:CLASS: CDib:CDib
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {BEF6E003-A874-101A-8BBA-00AA00300CAB}
# 	2:5:Class:COleFont
# 	2:10:HeaderFile:font.h
# 	2:8:ImplFile:font.cpp
# End Section
# Section HITS : {FEFA0F21-1266-4DA3-9B8C-24CF1C132680}
# 	2:12:mmTimers.cpp:mmTimers.cpp
# 	2:10:mmTimers.h:mmTimers.h
# 	2:16:CLASS: CMMTimers:CMMTimers
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {9FB80F5B-C1DD-4002-833A-2238DB0C368F}
# 	1:13:IDD_ERRORDLG1:166
# 	2:16:Resource Include:resource.h
# 	2:16:CLASS: CErrorDlg:CErrorDlg
# 	2:13:ErrorDlg1.cpp:ErrorDlg1.cpp
# 	2:10:ENUM: enum:enum
# 	2:19:Application Include:hits.h
# 	2:11:ErrorDlg1.h:ErrorDlg1.h
# 	2:12:IDD_ERRORDLG:IDD_ERRORDLG1
# End Section
# Section HITS : {69C7B0D8-4A64-4D94-AFE0-32D24C863290}
# 	2:7:Insp2.h:Insp2.h
# 	2:13:CLASS: CInsp2:CInsp2
# 	2:9:Insp2.cpp:Insp2.cpp
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {9C1ED22E-535D-4E11-B8E1-DD7FE8EEF460}
# 	1:14:IDD_DRYRUN_DLG:177
# 	2:16:Resource Include:resource.h
# 	2:17:CLASS: CDryRunDlg:CDryRunDlg
# 	2:10:ENUM: enum:enum
# 	2:11:DryRunDlg.h:DryRunDlg.h
# 	2:14:IDD_DRYRUN_DLG:IDD_DRYRUN_DLG
# 	2:19:Application Include:hits.h
# 	2:13:DryRunDlg.cpp:DryRunDlg.cpp
# End Section
# Section HITS : {13357295-6BDA-49B5-915D-02F4E0AC3BA2}
# 	2:13:MyTracker.cpp:MyTracker.cpp
# 	2:17:CLASS: CMyTracker:CMyTracker
# 	2:11:MyTracker.h:MyTracker.h
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {EAAAC94F-732A-488B-B73D-28CBED426EE3}
# 	2:13:ButtonEx2.cpp:ButtonEx2.cpp
# 	2:17:CLASS: CButtonEx2:CButtonEx2
# 	2:11:ButtonEx2.h:ButtonEx2.h
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {63A25B0C-10EC-4D4C-8292-A535DC415917}
# 	2:12:EasyFind.cpp:EasyFind.cpp
# 	2:10:EasyFind.h:EasyFind.h
# 	2:16:CLASS: CEasyFind:CEasyFind
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {4806E3BD-8961-4CE7-8F12-977C0F955041}
# 	2:18:GridDropTarget.cpp:GridDropTarget.cpp
# 	2:16:GridDropTarget.h:GridDropTarget.h
# 	2:22:CLASS: CGridDropTarget:CGridDropTarget
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {79176FB3-B7F2-11CE-97EF-00AA006D2776}
# 	2:5:Class:CSpinbutton
# 	2:10:HeaderFile:spinbutton.h
# 	2:8:ImplFile:spinbutton.cpp
# End Section
# Section HITS : {4CBA7FB7-D6CC-4745-8D3A-EC5B65D28ED4}
# 	2:6:Dib2.h:Dib2.h
# 	2:19:Application Include:hits.h
# 	2:8:Dib2.cpp:Dib2.cpp
# 	2:12:CLASS: CDib2:CDib2
# End Section
# Section HITS : {9EDA3ED2-0F33-4EC3-A7CB-777ADC08F1A2}
# 	1:15:IDD_BALLMAP_DLG:110
# 	2:16:Resource Include:resource.h
# 	2:15:IDD_BALLMAP_DLG:IDD_BALLMAP_DLG
# 	2:14:BallMapDlg.cpp:BallMapDlg.cpp
# 	2:10:ENUM: enum:enum
# 	2:18:CLASS: CBallMapDlg:CBallMapDlg
# 	2:19:Application Include:hits.h
# 	2:12:BallMapDlg.h:BallMapDlg.h
# End Section
# Section HITS : {D7053240-CE69-11CD-A777-00DD01143C57}
# 	2:21:DefaultSinkHeaderFile:commandbutton1.h
# 	2:16:DefaultSinkClass:CCommandButton
# End Section
# Section HITS : {7BF80981-BF32-101A-8BBB-00AA00300CAB}
# 	2:5:Class:CPicture
# 	2:10:HeaderFile:picture.h
# 	2:8:ImplFile:picture.cpp
# End Section
# Section HITS : {4608A0EC-B88C-4442-8AA1-E37EE6FCC327}
# 	2:20:CLASS: CBallParaCtrl:CBallParaCtrl
# 	2:16:BallParaCtrl.cpp:BallParaCtrl.cpp
# 	2:14:BallParaCtrl.h:BallParaCtrl.h
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {03F368C7-5B60-4DE9-8F6D-F031FA6E13C3}
# 	2:13:InPlaceList.h:InPlaceList1.h
# 	2:17:CLASS: CComboEdit:CComboEdit
# 	2:19:CLASS: CInPlaceList:CInPlaceList
# 	2:19:Application Include:hits.h
# 	2:15:InPlaceList.cpp:InPlaceList1.cpp
# End Section
# Section HITS : {3A82E2D1-9DBC-43E0-89B6-C17E0E51CEB0}
# 	2:8:BUTTON.h:BUTTON.h
# 	2:14:CLASS: BUTTON2:BUTTON2
# 	2:10:BUTTON.cpp:BUTTON.cpp
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {ECABEE55-2DAF-456F-B663-AB18E9A72B66}
# 	1:18:IDD_DLG_COMPONENTS:112
# 	2:16:Resource Include:resource.h
# 	2:18:IDD_DLG_COMPONENTS:IDD_DLG_COMPONENTS
# 	2:19:CLASS: CPComponents:CPComponents
# 	2:10:ENUM: enum:enum
# 	2:19:Application Include:hits.h
# 	2:15:PComponents.cpp:PComponents.cpp
# 	2:13:PComponents.h:PComponents.h
# End Section
# Section HITS : {76E56CF1-F3E7-435C-A385-823C759403F0}
# 	2:12:DataSocket.h:DataSocket.h
# 	2:18:CLASS: CDataSocket:CDataSocket
# 	2:14:DataSocket.cpp:DataSocket.cpp
# 	2:19:Application Include:hits.h
# End Section
# Section HITS : {C37E2B7B-FA0C-4093-8103-61ABC4FADFB9}
# 	2:5:Class:CComiToggleSwitch
# 	2:10:HeaderFile:comitoggleswitch.h
# 	2:8:ImplFile:comitoggleswitch.cpp
# End Section
