# Student Attendance Management System

A C++ attendance project with two separate Windows applications:

- **GUI:** a desktop app hosted locally and displayed in Microsoft Edge.
- **Console:** a menu-driven terminal application in `Roll Call Console/`.

## Run the applications

The repository includes ready-to-run Windows executables. Download the repository as a ZIP and extract it first.

- **GUI:** run `Roll Call.exe` from the repository folder. Keep the `ui/` folder beside it and install Microsoft Edge.
- **Console:** run `Roll Call Console/Roll Call Console.exe`.

The apps are separate and keep their data files beside their own executable. They start with an empty roster; data files are created as records are saved. Do not share real student records publicly.

## Build from source

Install a C++17 `g++` compiler. On Windows, MSYS2 UCRT64 is a tested option; make sure its `g++` is available on `PATH`.

From PowerShell in the repository folder:

```powershell
.\build-desktop.ps1
Push-Location '.\Roll Call Console'
.\build-console.ps1
Pop-Location
```

The GUI needs Windows networking/shell libraries and Microsoft Edge. Its build script creates `Roll Call.exe`. The console build script creates `Roll Call Console.exe`.

## Project files

- `main.cpp`: shared console logic, calculations, and file storage used by the desktop app.
- `desktop.cpp`: local Windows server and desktop-window launcher.
- `ui/`: GUI assets.
- `Roll Call Console/mainconsolewala.cpp`: standalone console version.
- `DESKTOP.md`: desktop implementation notes and test instructions.

Runtime records and generated test/build files are excluded from Git so classroom data is not accidentally published.
