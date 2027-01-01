@echo off
setlocal

call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
if errorlevel 1 exit /b 1

if not exist ".\build" mkdir ".\build"
pushd "%.\build" || exit /b 1

cl.exe /nologo /W4 /D_CRT_SECURE_NO_WARNINGS /Zi /TC /Fe:xxd.exe "..\xxd.c"
set "BUILD_RESULT=%ERRORLEVEL%"

popd
exit /b %BUILD_RESULT%
