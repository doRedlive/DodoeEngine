@echo off
setlocal
cd /d "%~dp0.."
set "CONFIG=%1"
if "%CONFIG%"=="" set "CONFIG=debug"

if /i "%CONFIG%"=="debug" (
    cmake --preset msvc-editor-debug
    if %ERRORLEVEL% NEQ 0 exit /b 1
    cmake --build --preset msvc-editor-debug
) else if /i "%CONFIG%"=="release" (
    cmake --preset msvc-editor-release
    if %ERRORLEVEL% NEQ 0 exit /b 1
    cmake --build --preset msvc-editor-release
) else (
    echo Usage: build_cakery.bat [debug^|release]
    exit /b 1
)
endlocal
