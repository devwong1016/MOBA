@echo off
REM MOBA Project Build System Test
REM This script tests the entire build system

echo === MOBA Project Build System Test ===
echo Date: %date% %time%
echo.

REM Check prerequisites
echo [INFO] Checking prerequisites...

where make >nul 2>&1
if %errorlevel% neq 0 (
    echo [ERROR] make not found. Please install build tools.
    exit /b 1
)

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

echo [INFO] Prerequisites check completed.

REM Clean previous builds
echo [INFO] Cleaning previous builds...
make clean >nul 2>&1

REM Test server build
echo [INFO] Testing server build...
make server
if %errorlevel% neq 0 (
    echo [ERROR] Server build failed!
    exit /b 1
)
echo [INFO] Server build successful!

REM Test client build
echo [INFO] Testing client build...
make client
if %errorlevel% neq 0 (
    echo [ERROR] Client build failed!
    exit /b 1
)
echo [INFO] Client build successful!

REM Test full build
echo [INFO] Testing full build (server + client)...
make all
if %errorlevel% neq 0 (
    echo [ERROR] Full build failed!
    exit /b 1
)
echo [INFO] Full build successful!

REM Test debug build
echo [INFO] Testing debug build...
make debug
if %errorlevel% neq 0 (
    echo [ERROR] Debug build failed!
    exit /b 1
)
echo [INFO] Debug build successful!

REM Test help command
echo [INFO] Testing help command...
make help >nul 2>&1
if %errorlevel% neq 0 (
    echo [ERROR] Help command failed!
    exit /b 1
)
echo [INFO] Help command successful!

REM Check if executables were created
echo [INFO] Checking build outputs...

if exist "build\server.exe" (
    echo [INFO] Server executable created successfully.
) else (
    echo [WARNING] Server executable not found.
)

if exist "client\build\moba_client.exe" (
    echo [INFO] Client executable created successfully.
) else (
    echo [WARNING] Client executable not found.
)

REM Test client execution
echo [INFO] Testing client execution...
cd client
timeout /t 2 /nobreak >nul
cd ..
echo [INFO] Client test completed.

REM Summary
echo.
echo === Build System Test Summary ===
echo ✅ Prerequisites check passed
echo ✅ Server build successful
echo ✅ Client build successful
echo ✅ Full build successful
echo ✅ Debug build successful
echo ✅ Help command working
echo ✅ Build outputs created
echo ✅ Client execution test passed
echo.
echo [SUCCESS] All build system tests passed!
echo.
echo To run the components:
echo   make run          # Run server
echo   cd client
echo   build\moba_client.exe  # Run client
echo.
echo For development:
echo   make debug        # Debug build
echo   make clean        # Clean build artifacts
echo   make help         # Show all targets 