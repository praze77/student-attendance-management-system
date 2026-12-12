# Roll Call!! desktop edition

Double-click **Roll Call.exe**. Microsoft Edge must be installed. The application opens its own Edge app window and runs offline using a C++ server bound only to this computer.

Keep `ui/` beside the executable. The existing students, attendance, requests, and alerts text files remain in the project folder. Use **Exit application** in the sidebar to stop the server, then close the window. Closing only the window currently leaves the server running; avoid opening multiple copies against the same data files.

## Build and understand

Build in PowerShell with a C++17 MinGW-w64 `g++` compiler on `PATH` (MSYS2 UCRT64 is tested). From the repository folder, run `.\build-desktop.ps1`. To build the separate console version, run `.\build-console.ps1` from `Roll Call Console/`.

- `main.cpp`: original console program, shared record functions, calculations, and the new streak function.
- `desktop.cpp`: starts the local server and desktop window, validates GUI actions, calls C++ calculations and storage functions, and returns JSON.
- `ui/index.html`: persistent navigation and screen container.
- `ui/style.css`: colors, typography, layouts, responsive behavior, and reduced-motion support.
- `ui/app.js`: screen templates, form handling, and requests to C++. It does not save records in browser storage.

Streaks count consecutive full-credit sessions. Existing files cannot distinguish present from excused-before attendance, so both count. Half credit and absence break a streak. Corrections recalculate streaks automatically. Streak ties use attendance percentage and roll number. Bonus awards retain the original top-five attendance ranking and are cumulative.

This remains a supervised classroom project without authentication. Local activity messages are not external notifications. The current file-saving approach writes separate text files rather than an atomic transaction.

## Validation

`desktop-test.cpp` exercises record validation, attendance percentages, streak breaks and restoration, corrections, bonuses, forecasts, and persistence. Compile it with `g++ desktop-test.cpp -std=c++17 -static -lws2_32 -lshell32 -o desktop-test.exe` and run it only from an empty temporary directory. The test executable and its generated data files should not be committed.
