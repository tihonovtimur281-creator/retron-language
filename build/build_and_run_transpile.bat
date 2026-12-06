@echo off

call "%~dp0build_transpile.bat"

if %errorlevel% neq 0 (
    echo Compiling Error!
    pause
    exit /b %errorlevel%
)

output\main.exe