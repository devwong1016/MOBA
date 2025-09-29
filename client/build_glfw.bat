@echo off
REM Build GLFW static library for Windows
echo Building GLFW static library...

cd external\glfw\src

REM Clean previous object files
del *.o 2>nul

REM Compile Windows-specific GLFW source files
echo Compiling GLFW source files...

gcc -c -O2 -DGLFW_BUILD_WIN32 -D_GLFW_WIN32 -I..\include -I..\deps -DWIN32_LEAN_AND_MEAN -D_CRT_SECURE_NO_WARNINGS ^
    init.c ^
    window.c ^
    input.c ^
    monitor.c ^
    context.c ^
    vulkan.c ^
    platform.c ^
    win32_init.c ^
    win32_joystick.c ^
    win32_module.c ^
    win32_monitor.c ^
    win32_thread.c ^
    win32_time.c ^
    win32_window.c ^
    wgl_context.c

if %errorlevel% neq 0 (
    echo [ERROR] GLFW compilation failed!
    exit /b 1
)

echo Compilation successful!

REM Create static library
echo Creating static library...
ar rcs ..\lib-mingw-w64\libglfw3.a *.o

if %errorlevel% neq 0 (
    echo [ERROR] Failed to create static library!
    exit /b 1
)

REM Clean up object files
del *.o

REM Check library size
for %%A in (..\lib-mingw-w64\libglfw3.a) do set size=%%~zA
echo Library size: %size% bytes

if %size% lss 1000 (
    echo [WARNING] Library seems too small, may be incomplete
) else (
    echo [SUCCESS] GLFW static library built successfully!
)

echo Library location: external\glfw\lib-mingw-w64\libglfw3.a 