# Build a self-contained C++ host. Edge supplies the installed web rendering engine.
$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
$compiler = Get-Command 'g++' -ErrorAction SilentlyContinue
if (-not $compiler) {
    throw 'g++ was not found on PATH. Install a C++17 MinGW-w64 compiler, such as MSYS2 UCRT64, and add it to PATH.'
}
& $compiler.Source desktop.cpp -std=c++17 -O1 -static -mwindows -lws2_32 -lshell32 -o 'Roll Call.exe'
if ($LASTEXITCODE -ne 0) { throw 'Desktop build failed.' }
Write-Host 'Built Roll Call.exe. Keep the ui folder beside it.'
