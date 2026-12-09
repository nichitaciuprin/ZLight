@echo off
setlocal

echo y | gdb -q -ex=run -ex=backtrace -ex=quit --args build\main.exe
@REM %~dp0build\main.exe

..\..\.gif