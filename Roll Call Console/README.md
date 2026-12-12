# Roll Call Console

This is the standalone console version of the attendance system.

## Run

On Windows, run `Roll Call Console.exe`. The program reads and writes its `students.txt`, `attendance.txt`, `requests.txt`, and `alerts.txt` files in this folder. Data files are created as records are saved.

## Build

Install a C++17 `g++` compiler and make sure it is on `PATH`. Open PowerShell in this folder and run:

```powershell
.\build-console.ps1
```

The script builds `mainconsolewala.cpp` into `Roll Call Console.exe`.
