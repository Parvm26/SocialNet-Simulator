@echo off
REM Compile script for Social Network System (Command Prompt)
REM Usage: compile.cmd

setlocal enabledelayedexpansion

echo.
echo ================================
echo Social Network System - Compiler
echo ================================
echo.

REM Kill existing main.exe process if running
taskkill /f /im main.exe >nul 2>nul

REM Check if g++ is available
where g++ >nul 2>nul
if errorlevel 1 (
    echo Error: g++ compiler not found. Please install MinGW or g++.
    pause
    exit /b 1
)

REM Compile the program
echo Compiling main.cpp...
g++ -o main.exe main.cpp

REM Check if compilation was successful
if errorlevel 1 (
    echo Compilation failed!
    pause
    exit /b 1
)

echo Compilation successful!
echo.
echo ================================
echo Running the program...
echo ================================
echo.

REM Run the program
main.exe

REM Pause to keep window open
pause
endlocal