@echo off
chcp 65001 >nul
cls
echo ========================================
echo Building DX9-Cheat-Base.dll with MinGW
echo ========================================
echo.

REM Set compiler paths
set "GCC_PATH=C:\TDM-GCC-64\bin"
set "GCC=%GCC_PATH%\gcc.exe"
set "GPP=%GCC_PATH%\g++.exe"

REM Create directories
if not exist build\obj mkdir build\obj 2>nul
if not exist build\bin mkdir build\bin 2>nul

REM Compile MinHook C files (32-bit)
echo [1/6] Compiling MinHook (32-bit)...
echo   - buffer.c...
"%GCC%" -m32 -O2 -I. -c Libs/MinHook/buffer.c -o build\obj\buffer.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   - hook.c...
"%GCC%" -m32 -O2 -I. -c Libs/MinHook/hook.c -o build\obj\hook.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   - trampoline.c...
"%GCC%" -m32 -O2 -I. -c Libs/MinHook/trampoline.c -o build\obj\trampoline.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   - hde32.c...
"%GCC%" -m32 -O2 -I. -c Libs/MinHook/hde/hde32.c -o build\obj\hde32.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   - hde64.c...
"%GCC%" -m32 -O2 -I. -c Libs/MinHook/hde/hde64.c -o build\obj\hde64.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   [OK] MinHook compiled
echo.

REM Compile C++ files (32-bit)
echo [2/6] Compiling C++ sources (32-bit)...
echo   - D3D.cpp...
"%GPP%" -m32 -std=c++20 -O2 -Wall -fpermissive -I. -c D3D.cpp -o build\obj\D3D.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   - EntryPoint.cpp...
"%GPP%" -m32 -std=c++20 -O2 -Wall -fpermissive -I. -c EntryPoint.cpp -o build\obj\EntryPoint.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   - GlobalVars.cpp...
"%GPP%" -m32 -std=c++20 -O2 -Wall -fpermissive -I. -c GlobalVars.cpp -o build\obj\GlobalVars.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   - Hacks.cpp...
"%GPP%" -m32 -std=c++20 -O2 -Wall -fpermissive -I. -c Hacks.cpp -o build\obj\Hacks.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   - SDK.cpp...
"%GPP%" -m32 -std=c++20 -O2 -Wall -fpermissive -I. -c SDK.cpp -o build\obj\SDK.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   - Utils.cpp...
"%GPP%" -m32 -std=c++20 -O2 -Wall -fpermissive -I. -c Utils.cpp -o build\obj\Utils.o
if %ERRORLEVEL% NEQ 0 goto :error
echo   [OK] C++ sources compiled
echo.

REM Link DLL
echo [3/6] Linking DLL...
set "DXSDK_PATH=C:\Program Files (x86)\Microsoft DirectX SDK (June 2010)"
REM Для 32-bit используем x86 библиотеки
"%GPP%" -m32 -shared -static-libgcc -static-libstdc++ -Wl,--subsystem,windows -o build\bin\DX9-Cheat-Base.dll build\obj\*.o -L"%DXSDK_PATH%\Lib\x86" -ld3d9 -ld3dx9 -lpsapi
if %ERRORLEVEL% NEQ 0 goto :error

echo.
echo ========================================
echo [SUCCESS] Build complete!
echo ========================================
echo DLL: build\bin\DX9-Cheat-Base.dll
if exist build\bin\DX9-Cheat-Base.dll (
    for %%A in (build\bin\DX9-Cheat-Base.dll) do echo Size: %%~zA bytes
)
echo.
pause
exit /b 0

:error
echo.
echo ========================================
echo [ERROR] Build failed!
echo ========================================
echo Check error messages above.
echo.
pause
exit /b 1

