@echo off
chcp 65001 >nul
cls
echo ========================================
echo Building with Clang (LLVM)
echo ========================================
echo.

REM Set Clang paths (adjust if needed)
set "CLANG_PATH=C:\Program Files\LLVM\bin"
set "CLANG=%CLANG_PATH%\clang.exe"
set "CLANGXX=%CLANG_PATH%\clang++.exe"

REM Check if Clang exists
if not exist "%CLANG%" (
    echo [ERROR] Clang not found at: %CLANG%
    echo.
    echo Please install LLVM/Clang:
    echo 1. Download from: https://releases.llvm.org/download.html
    echo 2. Or install via Visual Studio Installer (Individual components - Clang)
    echo 3. Update CLANG_PATH in this script if installed elsewhere
    echo.
    pause
    exit /b 1
)

echo [OK] Found Clang at: %CLANG%
echo.

REM Create directories
if not exist build\obj mkdir build\obj 2>nul
if not exist build\bin mkdir build\bin 2>nul

REM Compile MinHook C files
echo [1/6] Compiling MinHook (32-bit)...
echo   - buffer.c...
"%CLANG%" -target i386-pc-windows-msvc -O2 -I. -c Libs/MinHook/buffer.c -o build\obj\buffer.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   - hook.c...
"%CLANG%" -target i386-pc-windows-msvc -O2 -I. -c Libs/MinHook/hook.c -o build\obj\hook.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   - trampoline.c...
"%CLANG%" -target i386-pc-windows-msvc -O2 -I. -c Libs/MinHook/trampoline.c -o build\obj\trampoline.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   - hde32.c...
"%CLANG%" -target i386-pc-windows-msvc -O2 -I. -c Libs/MinHook/hde/hde32.c -o build\obj\hde32.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   - hde64.c...
"%CLANG%" -target i386-pc-windows-msvc -O2 -I. -c Libs/MinHook/hde/hde64.c -o build\obj\hde64.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   [OK] MinHook compiled
echo.

REM Compile C++ files
echo [2/6] Compiling C++ sources (32-bit)...
echo   - D3D.cpp...
"%CLANGXX%" -target i386-pc-windows-msvc -std=c++20 -O2 -Wall -Wno-pragma-pack -I. -c D3D.cpp -o build\obj\D3D.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   - EntryPoint.cpp...
"%CLANGXX%" -target i386-pc-windows-msvc -std=c++20 -O2 -Wall -Wno-pragma-pack -I. -c EntryPoint.cpp -o build\obj\EntryPoint.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   - GlobalVars.cpp...
"%CLANGXX%" -target i386-pc-windows-msvc -std=c++20 -O2 -Wall -Wno-pragma-pack -I. -c GlobalVars.cpp -o build\obj\GlobalVars.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   - Hacks.cpp...
"%CLANGXX%" -target i386-pc-windows-msvc -std=c++20 -O2 -Wall -Wno-pragma-pack -I. -c Hacks.cpp -o build\obj\Hacks.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   - SDK.cpp...
"%CLANGXX%" -target i386-pc-windows-msvc -std=c++20 -O2 -Wall -Wno-pragma-pack -I. -c SDK.cpp -o build\obj\SDK.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   - Utils.cpp...
"%CLANGXX%" -target i386-pc-windows-msvc -std=c++20 -O2 -Wall -Wno-pragma-pack -I. -c Utils.cpp -o build\obj\Utils.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   [OK] C++ sources compiled
echo.

REM Link DLL
echo [3/6] Linking DLL...
set "DXSDK_PATH=C:\Program Files (x86)\Microsoft DirectX SDK (June 2010)"

lld-link -dll -machine:x86 -out:build\bin\DX9-Cheat-Base.dll -entry:DllMain build\obj\*.o "%DXSDK_PATH%\Lib\x86\d3d9.lib" "%DXSDK_PATH%\Lib\x86\d3dx9.lib" "C:\Windows\System32\psapi.dll"

if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] Linking failed. Trying alternative method...
    "%CLANGXX%" -target i386-pc-windows-msvc -shared -o build\bin\DX9-Cheat-Base.dll build\obj\*.o -L"%DXSDK_PATH%\Lib\x86" -ld3d9 -ld3dx9 -lpsapi
    if %ERRORLEVEL% NEQ 0 goto :error
)

echo.
echo ========================================
echo [SUCCESS] Build complete!
echo ========================================
echo DLL: build\bin\DX9-Cheat-Base.dll
if exist build\bin\DX9-Cheat-Base.dll (
    for %%A in (build\bin\DX9-Cheat-Base.dll) do echo Size: %%~zA bytes
)
echo ========================================
pause
exit /b 0

:error
echo.
echo ========================================
echo [ERROR] Build failed!
echo ========================================
echo Check error messages above.
pause
exit /b 1
