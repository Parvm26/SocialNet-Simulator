@echo off
REM Compile script for Social Network System (Batch)
REM Usage: compile.bat

echo.
echo ================================
echo Social Network System - Compiler
echo ================================
echo.

REM Kill existing main.exe process if running
taskkill /f /im main.exe >nul 2>nul

REM Check if g++ is available
where g++ >nul 2>nul
if %errorlevel% neq 0 (
    echo Error: g++ compiler not found. Please install MinGW or g++.
    exit /b 1
)

REM Compile the program
echo Compiling main.cpp...
g++ -o main.exe main.cpp

REM Check if compilation was successful
if %errorlevel% equ 0 (
    echo Compilation successful!
    echo.
    echo ================================
    echo Running the program...
    echo ================================
    echo.
    
    REM Run the program
    main.exe
) else (
    echo Compilation failed!
    exit /b 1
)