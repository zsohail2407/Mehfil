@echo off
REM Build with g++ (MinGW) without CMake. Run from the project root.
REM   build.bat        -> builds mehfil.exe
REM   build.bat test   -> builds and runs mehfil_tests.exe
setlocal enabledelayedexpansion
set FLAGS=-std=c++17 -O2 -Wall -Isrc -Ithird_party
set SRCS=
for /r src %%f in (*.cpp) do (
    if /i not "%%~nxf"=="main.cpp" set SRCS=!SRCS! "%%f"
)

if "%1"=="test" (
    set TESTS=
    for %%f in (tests\*.cpp) do set TESTS=!TESTS! "%%f"
    g++ %FLAGS% !SRCS! !TESTS! -o mehfil_tests.exe -lws2_32 || exit /b 1
    mehfil_tests.exe
) else (
    g++ %FLAGS% !SRCS! src\main.cpp -o mehfil.exe -lws2_32 || exit /b 1
    echo Built mehfil.exe  -  run it, then open http://localhost:8080
)
