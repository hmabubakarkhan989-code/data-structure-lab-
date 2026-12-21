@echo off
title CampusLedger - Student Record Management System
cd /d "%~dp0"

echo ================================================
echo       CAMPUSLEDGER - STUDENT RECORD SYSTEM
echo ================================================
echo.

where node >nul 2>nul
if errorlevel 1 (
  echo ERROR: Node.js is not installed or not in PATH.
  echo Install Node.js LTS from https://nodejs.org/
  pause
  exit /b 1
)

where npm >nul 2>nul
if errorlevel 1 (
  echo ERROR: npm is not available. Reinstall Node.js with npm.
  pause
  exit /b 1
)

where g++ >nul 2>nul
if errorlevel 1 (
  echo ERROR: g++ C++17 compiler is not installed or not in PATH.
  echo Install MinGW-w64 / MSYS2 UCRT64 and add its bin folder to PATH.
  pause
  exit /b 1
)

if not exist node_modules (
  echo Installing project packages for first run...
  call npm.cmd install
  if errorlevel 1 (
    echo Package installation failed.
    pause
    exit /b 1
  )
)

echo Starting CampusLedger...
echo Browser: http://localhost:5173
echo Keep this window open while using the application.
echo Press Ctrl+C to stop.
echo.
call npm.cmd run dev
pause
