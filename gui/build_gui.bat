@echo off
REM Builds the window version with g++ (MSYS2) and raylib
REM Install raylib once with: pacman -S mingw-w64-ucrt-x86_64-raylib
cd /d "%~dp0"
if not exist ..\gui_app mkdir ..\gui_app
g++ -std=c++17 -Wall *.cpp ../data.cpp ../utils.cpp ../auth.cpp ../admin.cpp ../booking.cpp ../customer.cpp ../fileio.cpp ../reports.cpp -o ../gui_app/cinema_gui.exe -lraylib -mwindows
if errorlevel 1 (
    echo Build FAILED.
    exit /b 1
)
REM Copy the DLLs beside the exe, so it opens with a double click on any PC
for %%i in (g++.exe) do set BIN=%%~dp$PATH:i
for %%d in (libraylib.dll glfw3.dll libstdc++-6.dll libgcc_s_seh-1.dll libwinpthread-1.dll) do copy /y "%BIN%%%d" ..\gui_app >nul
REM Copy the posters and logos
xcopy /y /i /q images ..\gui_app\images >nul
echo Build OK. Run: gui_app\cinema_gui.exe
