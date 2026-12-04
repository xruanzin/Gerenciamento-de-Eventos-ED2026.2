@echo off
setlocal
title UECE - Gerenciamento de eventos
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0tools\windows.ps1" -Interativo
set "resultado=%errorlevel%"
if not "%resultado%"=="0" (
    echo.
    echo Falha ao executar o programa.
    pause
)
exit /b %resultado%
