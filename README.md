# student-attendance-management-system
# Student Attendance Management System (C++)

A console-based **Student Attendance Management System** developed in C++ for **Programming Fundamentals Lab (CS111L)** (Project #20), built around practical day-to-day attendance tracking, leave/risk forecasting, and persistent file storage.

## Module 1
- Adds and displays student records with unique positive roll numbers and names.
- Stores each student in `students.txt` using three lines: roll number, name, and bonus points.
- Supports up to 100 students; a new record starts with 0 bonus points.

## Modules 2 and 3
- Records up to 500 attendance sessions for each student in `attendance.txt`.
- Attendance credit is 1.0 for present or excused-before-class, 0.5 for excused-after-class, and 0.0 for absent.
- Displays attendance percentages and flags records below 75%.
- The Student Attendance & Leave Companion estimates leave allowance, the impact of skipping scheduled classes, and classes needed to reach 75%.

## Module 4
- Students can submit attendance correction requests for recorded sessions; teachers/HODs can approve or reject pending requests in queue order.
- Approved requests update attendance using 1.0 credit for BEFORE applications and 0.5 for AFTER applications.
- Requests are stored in `requests.txt`; timestamped simulated alerts are appended to `alerts.txt`, with the ten most recent available in the menu.

## Module 5
- Ranks the five highest attendance percentages using a separate index array, preserving the original student order.
- Awards a chosen 0.1–5.0 bonus points to the Top 5 students and saves the updated totals in `students.txt`.

## Planned & Core Features
- **Student & Attendance Records:** Add/manage students, record class attendance, and store data persistently using files.
- **Leave & Risk Calculator:** Estimate how skipping a single class or an entire day affects attendance percentage, highlight heavy/risky class days, and show how many upcoming classes are needed to reach target thresholds (such as 75%).
- **Excused Attendance & Timing Rules:** Support excused absences with clear rules (such as full credit for pre-class applications and 50% credit for post-class/reason-backed applications).
- **Correction Request Queue:** Allow students to submit attendance correction requests for teacher/HOD review and automatic record updates upon approval.
- **Alert Log & Top-5 Consistency:** Log simulated attendance/request notifications and rank the top 5 most consistent students.
- **Future Roadmap:** Optional GUI layer and further polish after the core console build.

## Tech Stack & Concepts
- **Language:** C++ (Console Application)
- **Tools:** VS Code, Git / GitHub (multi-machine workflow across laptop, lab PC, and home PC)
- **Concepts:** `struct` / `enum`, arrays & 2-D grids, functions, loops & input validation, file handling (`<fstream>`), searching, and sorting.