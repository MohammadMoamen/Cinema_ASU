@echo off
REM Builds ASU CINEMA SYSTEM with g++ (MinGW / MSYS2)
g++ -std=c++17 -Wall *.cpp -o cinema
if errorlevel 1 (
    echo Build FAILED.
    exit /b 1
)
echo Build OK. Run: cinema.exe
