@echo off
chcp 65001 >nul
cls
echo ========================================
echo Building with MSVC (Visual Studio)
echo ========================================
echo.

REM Try to find vcvarsall.bat
set "VCVARSALL="
REM Try Visual Studio 18 Build Tools - проверяем конкретную версию
if exist "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Tools\MSVC\14.38.33130\Auxiliary\Build\vcvarsall.bat" (
    set "VCVARSALL=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Tools\MSVC\14.38.33130\Auxiliary\Build\vcvarsall.bat"
    goto :found_vcvars
)
REM Try Visual Studio 18 Build Tools - ищем в папках MSVC (любая версия)
for /d %%i in ("C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Tools\MSVC\*") do (
    if exist "%%i\Auxiliary\Build\vcvarsall.bat" (
        set "VCVARSALL=%%i\Auxiliary\Build\vcvarsall.bat"
        goto :found_vcvars
    )
)
REM Try Visual Studio 2022 Build Tools
if exist "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" (
    set "VCVARSALL=C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat"
    goto :found_vcvars
)
if exist "C:\Program Files\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" (
    set "VCVARSALL=C:\Program Files\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat"
    goto :found_vcvars
)

echo [ERROR] C++ Build Tools not found!
echo.
echo Please install "Desktop development with C++" workload in Visual Studio Installer:
echo 1. Open Visual Studio Installer
echo 2. Modify your Build Tools installation
echo 3. Check "Desktop development with C++"
echo 4. Install
echo.
pause
exit /b 1

:found_vcvars
echo [OK] Found vcvarsall.bat: %VCVARSALL%
echo.
echo Setting up MSVC environment...
call "%VCVARSALL%" x86
if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] Failed to setup MSVC environment
    pause
    exit /b 1
)

echo.
echo [OK] MSVC environment ready
echo.
echo Building with MSBuild...
set "MSBUILD_PATH="
if exist "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\MSBuild\Current\Bin\MSBuild.exe" (
    set "MSBUILD_PATH=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\MSBuild\Current\Bin\MSBuild.exe"
)
if exist "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe" (
    set "MSBUILD_PATH=C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe"
)

if "%MSBUILD_PATH%"=="" (
    echo [ERROR] MSBuild not found
    pause
    exit /b 1
)

echo Building Release x86 (32-bit)...
cd /d "%~dp0\.."
"%MSBUILD_PATH%" DX9-Cheat-Base.sln /p:Configuration=Release /p:Platform=x86 /t:Build /m /v:minimal

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ========================================
    echo [SUCCESS] Build complete!
    echo ========================================
    echo DLL location: Release\DX9-Cheat-Base.dll
    if exist "Release\DX9-Cheat-Base.dll" (
        for %%A in (Release\DX9-Cheat-Base.dll) do echo Size: %%~zA bytes
    )
    echo ========================================
) else (
    echo.
    echo ========================================
    echo [ERROR] Build failed!
    echo ========================================
)

pause

