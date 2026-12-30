@echo off
rem Top-level native DOS/Windows build script for wilderlands
rem Usage:
rem   BUILD.BAT        - build all available targets
rem   BUILD.BAT DOS    - build DOS target only
rem   BUILD.BAT NT     - build Windows NT target only
rem   BUILD.BAT UTILS  - build support utilities only

set TARGET=%1
if "%TARGET%"=="" set TARGET=ALL

if /i "%TARGET%"=="ALL" goto do_dos
if /i "%TARGET%"=="DOS" goto do_dos
goto check_nt
:do_dos
pushd dos
call BUILD.BAT
if errorlevel 1 (popd & exit /b 1)
popd
if /i "%TARGET%"=="DOS" goto end
:check_nt

:end
echo Done.
