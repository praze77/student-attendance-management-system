$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
$compiler = Get-Command 'g++' -ErrorAction SilentlyContinue
if (-not $compiler) {
    throw 'g++ was not found on PATH. Install a C++17 MinGW-w64 compiler, such as MSYS2 UCRT64, and add it to PATH.'
}
& $compiler.Source mainconsolewala.cpp -std=c++17 -O2 -static -o 'Roll Call Console.exe'
if ($LASTEXITCODE -ne 0) { throw 'Console build failed.' }
Write-Host 'Built Roll Call Console.exe.'
