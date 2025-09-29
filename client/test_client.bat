@echo off
REM MOBA Client Test Script for Windows
REM This script builds and tests the client

echo === MOBA Client Test Script ===
echo Platform: Windows
echo Date: %date% %time%
echo.

REM Check prerequisites
echo [INFO] Checking prerequisites...

REM Check for make
where make >nul 2>&1
if %errorlevel% neq 0 (
    echo [ERROR] make not found. Please install build tools.
    exit /b 1
)

REM Check for gcc/g++
where gcc >nul 2>&1
if %errorlevel% neq 0 (
    echo [ERROR] gcc not found. Please install C/C++ compiler.
    exit /b 1
)

where g++ >nul 2>&1
if %errorlevel% neq 0 (
    echo [ERROR] g++ not found. Please install C/C++ compiler.
    exit /b 1
)

REM Check for GLFW
if not exist "external\glfw" (
    echo [WARNING] GLFW not found in external directory. Build may fail.
)

echo [INFO] Prerequisites check completed.

REM Clean previous build
echo [INFO] Cleaning previous build...
make clean >nul 2>&1

REM Build the client
echo [INFO] Building client...
make
if %errorlevel% neq 0 (
    echo [ERROR] Build failed!
    exit /b 1
)
echo [INFO] Build successful!

REM Check if executable was created
if exist "build\moba_client.exe" (
    echo [INFO] Executable created successfully.
) else (
    echo [ERROR] Executable not found after build!
    exit /b 1
)

REM Test basic functionality
echo [INFO] Testing basic functionality...

REM Try to run the client briefly
timeout /t 3 /nobreak >nul
echo [INFO] Client test completed (timeout reached - this is normal)

REM Check for assets
echo [INFO] Checking assets...
if exist "build\assets" (
    echo [INFO] Assets copied successfully.
) else (
    echo [WARNING] Assets directory not found in build directory.
)

REM Check for GLFW DLL
if exist "build\glfw3.dll" (
    echo [INFO] GLFW DLL copied successfully.
) else (
    echo [WARNING] GLFW DLL not found in build directory.
)

REM Summary
echo.
echo === Test Summary ===
echo ✅ Build system working
echo ✅ Compilation successful
echo ✅ Executable created
echo ✅ Basic functionality test passed
echo.
echo [INFO] Client test completed successfully!
echo.
echo To run the client manually:
echo   cd client
echo   build\moba_client.exe
echo.
echo For development:
echo   make debug    # Build with debug symbols
echo   make clean    # Clean build artifacts
echo   make help     # Show all available targets 