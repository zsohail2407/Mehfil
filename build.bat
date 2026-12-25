@echo off
REM Build with g++ (MinGW) without CMake. Run from the project root.
REM   build.bat        -> builds mehfil.exe
REM   build.bat test   -> builds and runs mehfil_tests.exe
REM Needs OpenSSL for the Google API calls. Set OPENSSL_DIR below if it isn't installed there.
setlocal enabledelayedexpansion
if not defined OPENSSL_DIR set OPENSSL_DIR=C:\Program Files\OpenSSL-Win64
set FLAGS=-std=c++17 -O2 -Wall -Isrc -Ithird_party -I"%OPENSSL_DIR%\include" -DCPPHTTPLIB_OPENSSL_SUPPORT
set LIBS=-L"%OPENSSL_DIR%\lib" -lssl -lcrypto -lws2_32 -lcrypt32
set SRCS=
for /r src %%f in (*.cpp) do (
    if /i not "%%~nxf"=="main.cpp" set SRCS=!SRCS! "%%f"
)

if "%1"=="test" (
    set TESTS=
    for %%f in (tests\*.cpp) do set TESTS=!TESTS! "%%f"
    g++ %FLAGS% !SRCS! !TESTS! -o mehfil_tests.exe %LIBS% || exit /b 1
    mehfil_tests.exe
) else (
    g++ %FLAGS% !SRCS! src\main.cpp -o mehfil.exe %LIBS% || exit /b 1
    echo Built mehfil.exe  -  run it, then open http://localhost:8080
)
