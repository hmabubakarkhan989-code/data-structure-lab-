@echo off
setlocal
if not exist build mkdir build
g++ -std=c++17 -O2 -Wall -Wextra -I include tests\structures_test.cpp -o build\structures_test.exe
if errorlevel 1 exit /b 1
build\structures_test.exe
if errorlevel 1 exit /b 1
echo All C++ data-structure tests passed.
