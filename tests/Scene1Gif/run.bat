@echo off
setlocal

set root=%~dp0..\..

echo y | gdb -q -ex=run -ex=backtrace -ex=quit --args build\main.exe
@REM %~dp0build\main.exe

%root%\.gif
