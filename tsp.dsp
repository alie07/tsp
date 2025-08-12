# Microsoft Developer Studio Project File - Name="tsp" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=tsp - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "tsp.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "tsp.mak" CFG="tsp - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "tsp - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "tsp - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "tsp - Win32 Release"

# PROP BASE Use_MFC 5
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir ".\Release"
# PROP BASE Intermediate_Dir ".\Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 0
# PROP Output_Dir ".\Release"
# PROP Intermediate_Dir ".\Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /Yu"stdafx.h" /c
# ADD CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_AFXDLL" /FR /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386
# ADD LINK32 /nologo /subsystem:windows /machine:I386

!ELSEIF  "$(CFG)" == "tsp - Win32 Debug"

# PROP BASE Use_MFC 5
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir ".\Debug"
# PROP BASE Intermediate_Dir ".\Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 5
# PROP Use_Debug_Libraries 1
# PROP Output_Dir ".\Debug"
# PROP Intermediate_Dir ".\Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MTd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /Yu"stdafx.h" /c
# ADD CPP /nologo /MTd /W3 /GX /ZI /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /FR /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "_DEBUG" /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /debug /machine:I386
# ADD LINK32 /nologo /subsystem:windows /debug /machine:I386

!ENDIF 

# Begin Target

# Name "tsp - Win32 Release"
# Name "tsp - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat;for;f90"
# Begin Source File

SOURCE=.\AcmeSetup.cpp
# End Source File
# Begin Source File

SOURCE=.\AlarmBin.cpp
# End Source File
# Begin Source File

SOURCE=.\ArretFinWafer.cpp
# End Source File
# Begin Source File

SOURCE=.\BinningView.cpp
# End Source File
# Begin Source File

SOURCE=.\CheckProductInfo.cpp
# End Source File
# Begin Source File

SOURCE=.\ConfigStation.cpp
# End Source File
# Begin Source File

SOURCE=.\CreateNewCAP.cpp
# End Source File
# Begin Source File

SOURCE=.\DiesMap.cpp
# End Source File
# Begin Source File

SOURCE=.\Dual.cpp
# End Source File
# Begin Source File

SOURCE=.\DualForString.cpp
# End Source File
# Begin Source File

SOURCE=.\Fab.cpp
# End Source File
# Begin Source File

SOURCE=.\FeLotWafMap.cpp
# End Source File
# Begin Source File

SOURCE=.\HardwareInfo.cpp
# End Source File
# Begin Source File

SOURCE=.\LimitesProbe.cpp
# End Source File
# Begin Source File

SOURCE=.\MapCod.cpp
# End Source File
# Begin Source File

SOURCE=.\PasswordLimites.cpp
# End Source File
# Begin Source File

SOURCE=.\PrbCard.cpp
# End Source File
# Begin Source File

SOURCE=.\PRBCARDCODWRKSTREAM.cpp
# End Source File
# Begin Source File

SOURCE=.\PrbCardFamily.cpp
# End Source File
# Begin Source File

SOURCE=.\PrbMarkInsp.cpp
# End Source File
# Begin Source File

SOURCE=.\PrbTstMap.cpp
# End Source File
# Begin Source File

SOURCE=.\ProbCardDefInfo.cpp
# End Source File
# Begin Source File

SOURCE=.\ProbConfig.cpp
# End Source File
# Begin Source File

SOURCE=.\Probe.cpp
# End Source File
# Begin Source File

SOURCE=.\Prober.cpp
# End Source File
# Begin Source File

SOURCE=.\ProberConfig.cpp
# End Source File
# Begin Source File

SOURCE=.\Product_Data.cpp
# End Source File
# Begin Source File

SOURCE=.\ProductInfo.cpp
# End Source File
# Begin Source File

SOURCE=.\Pwd.cpp
# End Source File
# Begin Source File

SOURCE=.\ReadMe.txt
# End Source File
# Begin Source File

SOURCE=.\Recipe.cpp
# End Source File
# Begin Source File

SOURCE=.\SaisieTrsCode.cpp
# End Source File
# Begin Source File

SOURCE=.\SetupPrb.cpp
# End Source File
# Begin Source File

SOURCE=.\SetupRecipe.cpp
# End Source File
# Begin Source File

SOURCE=.\SetupSkippedDiceLst.cpp
# End Source File
# Begin Source File

SOURCE=.\StdAfx.cpp
# ADD CPP /Yc"stdafx.h"
# End Source File
# Begin Source File

SOURCE=.\Tester.cpp
# End Source File
# Begin Source File

SOURCE=.\TesterTyp.cpp
# End Source File
# Begin Source File

SOURCE=.\TestProgram.cpp
# End Source File
# Begin Source File

SOURCE=.\TransfetBar.cpp
# End Source File
# Begin Source File

SOURCE=.\tsp.cpp
# End Source File
# Begin Source File

SOURCE=.\tsp.odl
# End Source File
# Begin Source File

SOURCE=.\tsp.rc
# End Source File
# Begin Source File

SOURCE=.\tspDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\TstStation.cpp
# End Source File
# Begin Source File

SOURCE=.\WaitMav.cpp
# End Source File
# Begin Source File

SOURCE=.\WSInfoProbe.cpp
# End Source File
# Begin Source File

SOURCE=.\WsPrb.cpp
# End Source File
# Begin Source File

SOURCE=.\WsWaf.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl;fi;fd"
# Begin Source File

SOURCE=.\AcmeSetup.h
# End Source File
# Begin Source File

SOURCE=.\aes.h
# End Source File
# Begin Source File

SOURCE=.\AlarmBin.h
# End Source File
# Begin Source File

SOURCE=.\ArretFinWafer.h
# End Source File
# Begin Source File

SOURCE=.\BinningView.h
# End Source File
# Begin Source File

SOURCE=.\CheckProductInfo.h
# End Source File
# Begin Source File

SOURCE=.\ConfigStation.h
# End Source File
# Begin Source File

SOURCE=.\CreateNewCAP.h
# End Source File
# Begin Source File

SOURCE=.\define.h
# End Source File
# Begin Source File

SOURCE=.\DiesMap.h
# End Source File
# Begin Source File

SOURCE=.\Dual.h
# End Source File
# Begin Source File

SOURCE=.\DualForString.h
# End Source File
# Begin Source File

SOURCE=.\Fab.h
# End Source File
# Begin Source File

SOURCE=.\FeLotWafMap.h
# End Source File
# Begin Source File

SOURCE=.\HardwareInfo.h
# End Source File
# Begin Source File

SOURCE=.\LimitesProbe.h
# End Source File
# Begin Source File

SOURCE=.\MapCod.h
# End Source File
# Begin Source File

SOURCE=.\PasswordLimites.h
# End Source File
# Begin Source File

SOURCE=.\PrbCard.h
# End Source File
# Begin Source File

SOURCE=.\PRBCARDCODWRKSTREAM.h
# End Source File
# Begin Source File

SOURCE=.\PrbCardFamily.h
# End Source File
# Begin Source File

SOURCE=.\PrbMarkInsp.h
# End Source File
# Begin Source File

SOURCE=.\PrbTstMap.h
# End Source File
# Begin Source File

SOURCE=.\ProbCardDefInfo.h
# End Source File
# Begin Source File

SOURCE=.\ProbConfig.h
# End Source File
# Begin Source File

SOURCE=.\Probe.h
# End Source File
# Begin Source File

SOURCE=.\ProbeOne.h
# End Source File
# Begin Source File

SOURCE=.\Prober.h
# End Source File
# Begin Source File

SOURCE=.\ProberConfig.h
# End Source File
# Begin Source File

SOURCE=.\Product_Data.h
# End Source File
# Begin Source File

SOURCE=.\ProductInfo.h
# End Source File
# Begin Source File

SOURCE=.\Pwd.h
# End Source File
# Begin Source File

SOURCE=.\Recipe.h
# End Source File
# Begin Source File

SOURCE=.\resource.h
# End Source File
# Begin Source File

SOURCE=.\SaisieTrsCode.h
# End Source File
# Begin Source File

SOURCE=.\SetupPrb.h
# End Source File
# Begin Source File

SOURCE=.\SetupRecipe.h
# End Source File
# Begin Source File

SOURCE=.\SetupSkippedDiceLst.h
# End Source File
# Begin Source File

SOURCE=.\StdAfx.h
# End Source File
# Begin Source File

SOURCE=.\Tester.h
# End Source File
# Begin Source File

SOURCE=.\TesterTyp.h
# End Source File
# Begin Source File

SOURCE=.\TestProgram.h
# End Source File
# Begin Source File

SOURCE=.\TransfetBar.h
# End Source File
# Begin Source File

SOURCE=.\tsp.h
# End Source File
# Begin Source File

SOURCE=.\tspDlg.h
# End Source File
# Begin Source File

SOURCE=.\TstStation.h
# End Source File
# Begin Source File

SOURCE=.\WaitMav.h
# End Source File
# Begin Source File

SOURCE=.\WSInfoProbe.h
# End Source File
# Begin Source File

SOURCE=.\WsPrb.h
# End Source File
# Begin Source File

SOURCE=.\WsWaf.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;cnt;rtf;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=.\res\bitmap1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bitmap2.bmp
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

SOURCE=.\corporate1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Logo.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SSQ_s.bmp
# End Source File
# Begin Source File

SOURCE=.\res\tsp.ico
# End Source File
# Begin Source File

SOURCE=.\res\tsp.rc2
# End Source File
# End Group
# Begin Source File

SOURCE=.\Modifications_list.txt
# End Source File
# Begin Source File

SOURCE=".\Gpib-32.obj"
# End Source File
# End Target
# End Project
# Section OLE Controls
# 	{53104C33-D766-11D0-ABCF-00A02411EBE6}
# End Section
# Section tsp : {175551C1-F24A-11D0-ABDB-00A02411EBE6}
# 	2:5:Class:CCWTokens
# 	2:10:HeaderFile:cwtokens.h
# 	2:8:ImplFile:cwtokens.cpp
# End Section
# Section tsp : {8FC4CA40-F158-11D0-ABDA-00A02411EBE6}
# 	2:5:Class:CCWTask
# 	2:10:HeaderFile:cwtask.h
# 	2:8:ImplFile:cwtask.cpp
# End Section
# Section tsp : {53104C31-D766-11D0-ABCF-00A02411EBE6}
# 	2:5:Class:CCWGPIB
# 	2:10:HeaderFile:cwgpib.h
# 	2:8:ImplFile:cwgpib.cpp
# End Section
# Section tsp : {175551C0-F24A-11D0-ABDB-00A02411EBE6}
# 	2:5:Class:CCWToken
# 	2:10:HeaderFile:cwtoken.h
# 	2:8:ImplFile:cwtoken.cpp
# End Section
# Section tsp : {E2B89D71-F198-11D0-ABDB-00A02411EBE6}
# 	2:5:Class:CCWPattern
# 	2:10:HeaderFile:cwpattern.h
# 	2:8:ImplFile:cwpattern.cpp
# End Section
# Section tsp : {E2B89D70-F198-11D0-ABDB-00A02411EBE6}
# 	2:5:Class:CCWPatterns
# 	2:10:HeaderFile:cwpatterns.h
# 	2:8:ImplFile:cwpatterns.cpp
# End Section
# Section tsp : {58F5B8C0-EF2E-11D0-ABDA-00A02411EBE6}
# 	2:5:Class:CCWTasks
# 	2:10:HeaderFile:cwtasks.h
# 	2:8:ImplFile:cwtasks.cpp
# End Section
# Section tsp : {53104C33-D766-11D0-ABCF-00A02411EBE6}
# 	0:8:CWGPIB.h:D:\Prgm\Tsp\CWGPIB.h
# 	0:12:CWPatterns.h:D:\Prgm\Tsp\CWPatterns.h
# 	0:11:CWPattern.h:D:\Prgm\Tsp\CWPattern.h
# 	0:8:CWTask.h:D:\Prgm\Tsp\CWTask.h
# 	0:10:CWGPIB.cpp:D:\Prgm\Tsp\CWGPIB.cpp
# 	0:11:CWToken.cpp:D:\Prgm\Tsp\CWToken.cpp
# 	0:13:CWPattern.cpp:D:\Prgm\Tsp\CWPattern.cpp
# 	0:12:CWTokens.cpp:D:\Prgm\Tsp\CWTokens.cpp
# 	0:10:CWTask.cpp:D:\Prgm\Tsp\CWTask.cpp
# 	0:9:CWToken.h:D:\Prgm\Tsp\CWToken.h
# 	0:11:CWTasks.cpp:D:\Prgm\Tsp\CWTasks.cpp
# 	0:9:CWTasks.h:D:\Prgm\Tsp\CWTasks.h
# 	0:14:CWPatterns.cpp:D:\Prgm\Tsp\CWPatterns.cpp
# 	0:10:CWTokens.h:D:\Prgm\Tsp\CWTokens.h
# 	2:21:DefaultSinkHeaderFile:cwgpib.h
# 	2:16:DefaultSinkClass:CCWGPIB
# End Section
