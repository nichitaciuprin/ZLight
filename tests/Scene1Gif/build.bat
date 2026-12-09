@echo off
setlocal

set root=%~dp0..\..
set build=%~dp0build
set deps=%root%\deps

set flags=%flags% -Werror -Wall
set flags=%flags% -std=c99 -m64

set flags=%flags% -g0 -O3 -D NDEBUG
@REM set flags=%flags% -g3 -Og -D_GLIBCXX_DEBUG

set depslib=%depslib% -isystem%deps%\msfgif\include
set depslib=%depslib% -I%root%

if exist %build% rmdir /S /Q %build%
   mkdir %build%

gcc %~dp0main.c -o %build%/main.exe %depslib% %flags% -lgdi32 -lwinmm
