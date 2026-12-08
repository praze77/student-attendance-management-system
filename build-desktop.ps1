# Build a self-contained C++ host. Edge supplies the installed web rendering engine.
$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
$env:PATH = 'C:\msys64\ucrt64\bin;' + $env:PATH
& 'C:\msys64\ucrt64\bin\g++.exe' desktop.cpp -std=c++17 -O1 -static -mwindows -lws2_32 -lshell32 -o 'Roll Call.exe'
if ($LASTEXITCODE -ne 0) { throw 'Desktop build failed.' }
Write-Host 'Built Roll Call.exe. Keep the ui folder beside it.'
