@echo off
REM Cryptography Application Build Script for Windows

echo Building Cryptography Application...

REM Create build directory
if not exist "build" mkdir build
cd build

REM Run CMake
echo Running CMake...
cmake ..

REM Build the project
echo Building project...
cmake --build . --config Release

echo Build completed successfully!
echo To run the application: CryptographyApp.exe
pause
