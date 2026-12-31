@echo off
cd /d "%~dp0.."

echo Compiling start.

call "%~dp0build_transpiler.bat"

if %errorlevel% neq 0 (
    echo Compiling Error!
    pause
    exit /b %errorlevel%
)

echo Compiling end.

chcp 65001 > nul
output\retron.exe