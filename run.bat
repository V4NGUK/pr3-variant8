@echo off
setlocal
cd /d "%~dp0"
where cmake >nul 2>nul
if errorlevel 1 (
    set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
    call :find_cmake
)
where cmake >nul 2>nul
if errorlevel 1 (
    echo CMake not found. Install Visual Studio C++ tools with CMake or add CMake to PATH.
    exit /b 1
)
cmake -S . -B build
if errorlevel 1 exit /b 1
cmake --build build --config Debug
if errorlevel 1 exit /b 1
ctest --test-dir build -C Debug --output-on-failure
exit /b %errorlevel%

:find_cmake
if not exist "%VSWHERE%" exit /b
for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -property installationPath`) do (
    set "VSROOT=%%i"
)
if defined VSROOT set "PATH=%VSROOT%\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin;%PATH%"
exit /b
