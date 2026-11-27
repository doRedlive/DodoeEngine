@echo off
setlocal
cd /d "%~dp0.."
set "CONFIG=%1"
if "%CONFIG%"=="" set "CONFIG=debug"

if /i "%CONFIG%"=="debug" (
    cmake --preset msvc-sandbox-debug
    if %ERRORLEVEL% NEQ 0 exit /b 1
    cmake --build --preset msvc-sandbox-debug
) else if /i "%CONFIG%"=="release" (
    cmake --preset msvc-sandbox-release
    if %ERRORLEVEL% NEQ 0 exit /b 1
    cmake --build --preset msvc-sandbox-release
) else if /i "%CONFIG%"=="shipping" (
    cmake --preset msvc-sandbox-shipping
    if %ERRORLEVEL% NEQ 0 exit /b 1
    cmake --build --preset msvc-sandbox-shipping
) else (
    echo Usage: build_sandbox.bat [debug^|release^|shipping]
    exit /b 1
)
endlocal
