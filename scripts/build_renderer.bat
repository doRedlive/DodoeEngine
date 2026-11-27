@echo off
setlocal
cd /d "%~dp0.."
set "CONFIG=%1"
if "%CONFIG%"=="" set "CONFIG=debug"

if /i "%CONFIG%"=="debug" (
    cmake --preset msvc-renderer-debug
    if %ERRORLEVEL% NEQ 0 exit /b 1
    cmake --build --preset msvc-renderer-debug
) else if /i "%CONFIG%"=="release" (
    cmake --preset msvc-renderer-release
    if %ERRORLEVEL% NEQ 0 exit /b 1
    cmake --build --preset msvc-renderer-release
) else (
    echo Usage: build_renderer.bat [debug^|release]
    exit /b 1
)
endlocal
