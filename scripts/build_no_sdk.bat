@echo off
chcp 65001 >nul
echo ========================================
echo Building DX9-Cheat-Base DLL with MinGW
echo (Using system DirectX libraries)
echo ========================================
echo.

REM Try to find DirectX SDK in common locations
set "DXSDK_PATH="
if exist "D:\Microsoft DirectX SDK (June 2010)" (
    set "DXSDK_PATH=D:\Microsoft DirectX SDK (June 2010)"
)
if exist "C:\Program Files (x86)\Microsoft DirectX SDK (June 2010)" (
    set "DXSDK_PATH=C:\Program Files (x86)\Microsoft DirectX SDK (June 2010)"
)
if defined DXSDK_PATH (
    echo [OK] DirectX SDK found: %DXSDK_PATH%
    set "DX_INCLUDE=-I"%DXSDK_PATH%\Include""
    set "DX_LIB=-L"%DXSDK_PATH%\Lib\x64" -ld3d9 -ld3dx9"
) else (
    echo [INFO] DirectX SDK not found, using system libraries...
    echo [WARNING] d3dx9.lib might not be available - compilation may fail
    echo.
    set "DX_INCLUDE="
    set "DX_LIB=-ld3d9"
)

REM Create build directories
if not exist "build\obj" mkdir "build\obj"
if not exist "build\obj\Libs\MinHook" mkdir "build\obj\Libs\MinHook"
if not exist "build\obj\Libs\MinHook\hde" mkdir "build\obj\Libs\MinHook\hde"
if not exist "build\bin" mkdir "build\bin"

echo [1/8] Compiling MinHook buffer.c...
gcc -O2 %DX_INCLUDE% -I. -c Libs/MinHook/buffer.c -o build\obj\buffer.o
if %ERRORLEVEL% NEQ 0 goto :error

echo [2/8] Compiling MinHook hook.c...
gcc -O2 %DX_INCLUDE% -I. -c Libs/MinHook/hook.c -o build\obj\hook.o
if %ERRORLEVEL% NEQ 0 goto :error

echo [3/8] Compiling MinHook trampoline.c...
gcc -O2 %DX_INCLUDE% -I. -c Libs/MinHook/trampoline.c -o build\obj\trampoline.o
if %ERRORLEVEL% NEQ 0 goto :error

echo [4/8] Compiling MinHook hde32.c...
gcc -O2 %DX_INCLUDE% -I. -c Libs/MinHook/hde/hde32.c -o build\obj\hde32.o
if %ERRORLEVEL% NEQ 0 goto :error

echo [5/8] Compiling MinHook hde64.c...
gcc -O2 %DX_INCLUDE% -I. -c Libs/MinHook/hde/hde64.c -o build\obj\hde64.o
if %ERRORLEVEL% NEQ 0 goto :error

echo [6/8] Compiling C++ sources...
g++ -std=c++20 -O2 -Wall -fpermissive %DX_INCLUDE% -I. -c D3D.cpp -o build\obj\D3D.o
if %ERRORLEVEL% NEQ 0 goto :error
g++ -std=c++20 -O2 -Wall -fpermissive %DX_INCLUDE% -I. -c EntryPoint.cpp -o build\obj\EntryPoint.o
if %ERRORLEVEL% NEQ 0 goto :error
g++ -std=c++20 -O2 -Wall -fpermissive %DX_INCLUDE% -I. -c GlobalVars.cpp -o build\obj\GlobalVars.o
if %ERRORLEVEL% NEQ 0 goto :error
g++ -std=c++20 -O2 -Wall -fpermissive %DX_INCLUDE% -I. -c Hacks.cpp -o build\obj\Hacks.o
if %ERRORLEVEL% NEQ 0 goto :error
g++ -std=c++20 -O2 -Wall -fpermissive %DX_INCLUDE% -I. -c SDK.cpp -o build\obj\SDK.o
if %ERRORLEVEL% NEQ 0 goto :error
g++ -std=c++20 -O2 -Wall -fpermissive %DX_INCLUDE% -I. -c Utils.cpp -o build\obj\Utils.o
if %ERRORLEVEL% NEQ 0 goto :error

echo [7/8] Linking DLL...
g++ -shared -static-libgcc -static-libstdc++ -Wl,--subsystem,windows -o build\bin\DX9-Cheat-Base.dll ^
    build\obj\*.o ^
    %DX_LIB% -lpsapi
if %ERRORLEVEL% NEQ 0 goto :error

echo.
echo ========================================
echo [SUCCESS] Build complete!
echo ========================================
echo DLL location: build\bin\DX9-Cheat-Base.dll
echo.
echo Note: If you get d3dx9.dll errors at runtime, install DirectX End-User Runtime:
echo https://www.microsoft.com/en-us/download/details.aspx?id=35
echo.
pause
exit /b 0

:error
echo.
echo ========================================
echo [ERROR] Build failed!
echo ========================================
echo.
echo Common issues:
echo 1. Missing DirectX SDK - install from:
echo    https://www.microsoft.com/en-us/download/details.aspx?id=6812
echo 2. Missing d3dx9.lib - need DirectX SDK
echo 3. Check error messages above
echo.
pause
exit /b 1

