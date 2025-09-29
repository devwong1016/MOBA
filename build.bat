@echo off
REM MOBA Game Build Script for Windows
REM Alternative to Makefile for users without make

setlocal enabledelayedexpansion

REM Compiler settings
set CC=gcc
set CFLAGS=-Wall -Wextra -std=c99 -O2
set LDFLAGS=-lenet -lws2_32 -lwinmm

REM Directories
set SERVER_DIR=server
set SHARED_DIR=shared
set BUILD_DIR=build

REM Create build directory
if not exist %BUILD_DIR% mkdir %BUILD_DIR%

REM Check if gcc is available
where gcc >nul 2>&1
if %errorlevel% neq 0 (
    echo Error: gcc not found. Please install MinGW or another C compiler.
    echo You can download MinGW from: https://www.mingw-w64.org/
    pause
    exit /b 1
)

REM Check if ENet library is available
echo Checking for ENet library...
gcc -lenet -o nul 2>&1
if %errorlevel% neq 0 (
    echo Warning: ENet library not found. You may need to install it.
    echo You can download ENet from: https://github.com/lsalzman/enet
    echo.
)

echo Building MOBA server...

REM Compile shared sources
echo Compiling shared sources...
%CC% %CFLAGS% -I%SHARED_DIR%/include -c %SHARED_DIR%/src/callbacks.c -o %BUILD_DIR%/callbacks.o
%CC% %CFLAGS% -I%SHARED_DIR%/include -c %SHARED_DIR%/src/compress.c -o %BUILD_DIR%/compress.o
%CC% %CFLAGS% -I%SHARED_DIR%/include -c %SHARED_DIR%/src/host.c -o %BUILD_DIR%/host.o
%CC% %CFLAGS% -I%SHARED_DIR%/include -c %SHARED_DIR%/src/list.c -o %BUILD_DIR%/list.o
%CC% %CFLAGS% -I%SHARED_DIR%/include -c %SHARED_DIR%/src/packet.c -o %BUILD_DIR%/packet.o
%CC% %CFLAGS% -I%SHARED_DIR%/include -c %SHARED_DIR%/src/peer.c -o %BUILD_DIR%/peer.o
%CC% %CFLAGS% -I%SHARED_DIR%/include -c %SHARED_DIR%/src/protocol.c -o %BUILD_DIR%/protocol.o
%CC% %CFLAGS% -I%SHARED_DIR%/include -c %SHARED_DIR%/src/win32.c -o %BUILD_DIR%/win32.o

REM Compile server sources
echo Compiling server sources...
%CC% %CFLAGS% -I%SERVER_DIR%/include -I%SHARED_DIR%/include -c %SERVER_DIR%/main.c -o %BUILD_DIR%/main.o
%CC% %CFLAGS% -I%SERVER_DIR%/include -I%SHARED_DIR%/include -c %SERVER_DIR%/modules/ai.c -o %BUILD_DIR%/ai.o
%CC% %CFLAGS% -I%SERVER_DIR%/include -I%SHARED_DIR%/include -c %SERVER_DIR%/modules/buffs.c -o %BUILD_DIR%/buffs.o
%CC% %CFLAGS% -I%SERVER_DIR%/include -I%SHARED_DIR%/include -c %SERVER_DIR%/modules/config.c -o %BUILD_DIR%/config.o
%CC% %CFLAGS% -I%SERVER_DIR%/include -I%SHARED_DIR%/include -c %SERVER_DIR%/modules/game.c -o %BUILD_DIR%/game.o
%CC% %CFLAGS% -I%SERVER_DIR%/include -I%SHARED_DIR%/include -c %SERVER_DIR%/modules/items.c -o %BUILD_DIR%/items.o
%CC% %CFLAGS% -I%SERVER_DIR%/include -I%SHARED_DIR%/include -c %SERVER_DIR%/modules/logging.c -o %BUILD_DIR%/logging.o
%CC% %CFLAGS% -I%SERVER_DIR%/include -I%SHARED_DIR%/include -c %SERVER_DIR%/modules/network.c -o %BUILD_DIR%/network.o
%CC% %CFLAGS% -I%SERVER_DIR%/include -I%SHARED_DIR%/include -c %SERVER_DIR%/modules/obstacle.c -o %BUILD_DIR%/obstacle.o
%CC% %CFLAGS% -I%SERVER_DIR%/include -I%SHARED_DIR%/include -c %SERVER_DIR%/modules/player.c -o %BUILD_DIR%/player.o
%CC% %CFLAGS% -I%SERVER_DIR%/include -I%SHARED_DIR%/include -c %SERVER_DIR%/modules/neutrals.c -o %BUILD_DIR%/neutrals.o

REM Link everything together
echo Linking server executable...
%CC% %BUILD_DIR%/main.o %BUILD_DIR%/ai.o %BUILD_DIR%/buffs.o %BUILD_DIR%/config.o %BUILD_DIR%/game.o %BUILD_DIR%/items.o %BUILD_DIR%/logging.o %BUILD_DIR%/network.o %BUILD_DIR%/obstacle.o %BUILD_DIR%/player.o %BUILD_DIR%/neutrals.o %BUILD_DIR%/callbacks.o %BUILD_DIR%/compress.o %BUILD_DIR%/host.o %BUILD_DIR%/list.o %BUILD_DIR%/packet.o %BUILD_DIR%/peer.o %BUILD_DIR%/protocol.o %BUILD_DIR%/win32.o -o %BUILD_DIR%/server.exe %LDFLAGS%

if %errorlevel% equ 0 (
    echo.
    echo Build successful! Server executable created at: %BUILD_DIR%/server.exe
    echo.
    echo To run the server, use: %BUILD_DIR%/server.exe
    echo.
) else (
    echo.
    echo Build failed! Please check the error messages above.
    echo.
)

pause 