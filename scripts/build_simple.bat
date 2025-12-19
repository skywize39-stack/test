@echo off
chcp 65001 >nul
echo ========================================
echo Building DX9-Cheat-Base DLL with MinGW
echo ========================================
echo.

REM Set DirectX SDK path
set "DXSDK_PATH=D:\Microsoft DirectX SDK (June 2010)"
if not exist "%DXSDK_PATH%" (
    echo [ERROR] DirectX SDK not found at: %DXSDK_PATH%
    echo.
    echo Please install DirectX SDK June 2010 from:
    echo https://www.microsoft.com/en-us/download/details.aspx?id=6812
    echo.
    echo Or set DXSDK_PATH environment variable to your DirectX SDK path.
    pause
    exit /b 1
)

echo [OK] DirectX SDK found: %DXSDK_PATH%
echo.

REM Create build directories
if not exist "build\obj" mkdir "build\obj"
if not exist "build\obj\Libs\MinHook" mkdir "build\obj\Libs\MinHook"
if not exist "build\obj\Libs\MinHook\hde" mkdir "build\obj\Libs\MinHook\hde"
if not exist "build\bin" mkdir "build\bin"

echo [1/8] Compiling MinHook buffer.c...
gcc -O2 -I"%DXSDK_PATH%\Include" -I. -c Libs/MinHook/buffer.c -o build\obj\buffer.o
if %ERRORLEVEL% NEQ 0 goto :error

echo [2/8] Compiling MinHook hook.c...
gcc -O2 -I"%DXSDK_PATH%\Include" -I. -c Libs/MinHook/hook.c -o build\obj\hook.o
if %ERRORLEVEL% NEQ 0 goto :error

echo [3/8] Compiling MinHook trampoline.c...
gcc -O2 -I"%DXSDK_PATH%\Include" -I. -c Libs/MinHook/trampoline.c -o build\obj\trampoline.o
if %ERRORLEVEL% NEQ 0 goto :error

echo [4/8] Compiling MinHook hde32.c...
gcc -O2 -I"%DXSDK_PATH%\Include" -I. -c Libs/MinHook/hde/hde32.c -o build\obj\hde32.o
if %ERRORLEVEL% NEQ 0 goto :error

echo [5/8] Compiling MinHook hde64.c...
gcc -O2 -I"%DXSDK_PATH%\Include" -I. -c Libs/MinHook/hde/hde64.c -o build\obj\hde64.o
if %ERRORLEVEL% NEQ 0 goto :error

echo [6/8] Compiling C++ sources...
g++ -std=c++20 -O2 -Wall -fpermissive -I"%DXSDK_PATH%\Include" -I. -c D3D.cpp -o build\obj\D3D.o
if %ERRORLEVEL% NEQ 0 goto :error
g++ -std=c++20 -O2 -Wall -fpermissive -I"%DXSDK_PATH%\Include" -I. -c EntryPoint.cpp -o build\obj\EntryPoint.o
if %ERRORLEVEL% NEQ 0 goto :error
g++ -std=c++20 -O2 -Wall -fpermissive -I"%DXSDK_PATH%\Include" -I. -c GlobalVars.cpp -o build\obj\GlobalVars.o
if %ERRORLEVEL% NEQ 0 goto :error
g++ -std=c++20 -O2 -Wall -fpermissive -I"%DXSDK_PATH%\Include" -I. -c Hacks.cpp -o build\obj\Hacks.o
if %ERRORLEVEL% NEQ 0 goto :error
g++ -std=c++20 -O2 -Wall -fpermissive -I"%DXSDK_PATH%\Include" -I. -c SDK.cpp -o build\obj\SDK.o
if %ERRORLEVEL% NEQ 0 goto :error
g++ -std=c++20 -O2 -Wall -fpermissive -I"%DXSDK_PATH%\Include" -I. -c Utils.cpp -o build\obj\Utils.o
if %ERRORLEVEL% NEQ 0 goto :error

echo [7/8] Linking DLL...
g++ -shared -static-libgcc -static-libstdc++ -Wl,--subsystem,windows -o build\bin\DX9-Cheat-Base.dll ^
    build\obj\*.o ^
    -L"%DXSDK_PATH%\Lib\x64" -ld3d9 -ld3dx9 -lpsapi
if %ERRORLEVEL% NEQ 0 goto :error

echo.
echo ========================================
echo [SUCCESS] Build complete!
echo ========================================
echo DLL location: build\bin\DX9-Cheat-Base.dll
echo.
pause
exit /b 0

:error
echo.
echo ========================================
echo [ERROR] Build failed!
echo ========================================
pause
exit /b 1

