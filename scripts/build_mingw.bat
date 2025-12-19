@echo off
echo ========================================
echo Building DX9-Cheat-Base with MinGW
echo ========================================
echo.

REM Check if DirectX SDK path exists
set "C:\Program Files (x86)\Microsoft DirectX SDK (June 2010)"
if not exist "%DXSDK_PATH%" (
    echo Warning: DirectX SDK not found at: %DXSDK_PATH%
    echo Please install DirectX SDK or set DXSDK_PATH environment variable.
    echo.
    echo You can download it from:
    echo https://www.microsoft.com/en-us/download/details.aspx?id=6812
    echo.
    pause
    exit /b 1
)

echo DirectX SDK found at: %DXSDK_PATH%
echo.

REM Check if make is available
where make >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo make.exe not found!
    echo.
    echo Installing make...
    echo Option 1: Install MSYS2 and add to PATH
    echo Option 2: Install make through package manager
    echo.
    echo Trying to use g++ directly instead...
    goto :direct_build
)

echo Using Makefile...
set DXSDK_PATH=%DXSDK_PATH%
make clean
make
goto :end

:direct_build
echo Building directly with g++...
echo This is a simplified build - use Makefile for full build.
goto :end

:end
pause

