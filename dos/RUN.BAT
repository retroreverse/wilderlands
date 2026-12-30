@echo off
b:\bin\bcc @W02.CFG W02.C > W02.LOG
b:\bin\bcc @D04.CFG D04.C > D04.LOG
b:\bin\implib GALIMP.LIB MAJORBBS.DEF > GALIMP.LOG
b:\bin\implib GSBLIMP.LIB GALGSBL.DEF > GSBLIMP.LOG
b:\bin\tlink @BUILD.LNK > LINK.LOG
if errorlevel 1 goto failed
echo 0 > LINK.RC
goto done
:failed
echo 1 > LINK.RC
:done
exit
