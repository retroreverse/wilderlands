@echo off
rem Native Windows Borland C++ 5.0 (BCC32 + TLINK32) build for WLD.DLL (Worldgroup 3.x NT)
if "%BC5%"=="" set BC5=C:\BC5
if "%WGDEV%"=="" set WGDEV=C:\WGDEV
if not exist obj mkdir obj
if not exist out mkdir out
set CFLAGS=-c -3 -Od -k- -WM -D_RTLDLL -K -w- -DGCWINNT -Dfar= -D_far= -D__far= -Dnear= -Dhuge=
%BC5%\BIN\BCC32 %CFLAGS% -a1 -I. -I..\dos -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\W02.obj ..\dos\W02.C
if errorlevel 1 exit /b 1
%BC5%\BIN\BCC32 %CFLAGS% -a1 -I. -I..\dos -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\D04.obj ..\dos\D04.C
if errorlevel 1 exit /b 1
%BC5%\BIN\BCC32 %CFLAGS% -a4 -I. -I..\dos -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\wg3_compat.obj wg3_compat.c
if errorlevel 1 exit /b 1
%BC5%\BIN\TLINK32 -V3.10 -Tpd -ap -m -s -L%BC5%\LIB %BC5%\LIB\C0D32.OBJ obj\W02.obj+obj\D04.obj+obj\wg3_compat.obj,out\WLD.DLL,out\WLD.MAP,%BC5%\LIB\CW32MTI.LIB+%BC5%\LIB\IMPORT32.LIB+%WGDEV%\LIB\wgserver.lib+%WGDEV%\LIB\galgsbl.lib+%WGDEV%\LIB\galme.lib,WLD.DEF
if errorlevel 1 exit /b 1
if exist WLDMSG.MSG %WGDEV%\BIN\WGSMSX.EXE WLDMSG.MSG
echo Built out\WLD.DLL
