@echo off
REM run.bat        builds and starts the server
REM run.bat test   builds and runs the tests
cd /d "%~dp0"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul
set SSL=C:\Program Files\OpenSSL-Win64
set FLAGS=/nologo /std:c++17 /EHsc /MD /Isrc /Ithird_party /I"%SSL%\include"
set LIBS=/link /LIBPATH:"%SSL%\lib" libcrypto.lib
set PATH=%PATH%;%SSL%\bin
if not exist build mkdir build
if "%1"=="test" (
    cl %FLAGS% tests\*.cpp /Fobuild\ /Fe:build\tests.exe %LIBS% && build\tests.exe
) else (
    cl %FLAGS% src\main.cpp /Fobuild\ /Fe:build\mehfil.exe %LIBS% && build\mehfil.exe
)
