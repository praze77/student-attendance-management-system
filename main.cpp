#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <ctime>

using namespace std;

const int MAX_STUDENTS = 100;
const int MAX_SESSIONS = 500;
const int MAX_REQUESTS = 100;
const double ATTENDANCE_THRESHOLD = 75.0;

struct Student {
    int rollNo;
    string name;
    double bonusPoints;
};

struct CorrectionRequest {
    int rollNo;
    int sessionNum;
    string timing;
    string reason;
    string status;
};

bool readInteger(const string &prompt, int &value);
bool readDouble(const string &prompt, double &value);
void saveAttendance(double attendance[MAX_STUDENTS][MAX_SESSIONS],
                    int studentCount, int sessionCount);
void logSimulatedAlert(const string &message);

// Loads records stored as three lines each: roll number, name, and bonus points.
void loadStudents(Student students[MAX_STUDENTS], int &studentCount) {
    ifstream inputFile("students.txt");
    studentCount = 0;

    // A missing file is normal the first time the program is run.
    if (!inputFile.is_open()) {
        return;
    }

    while (studentCount < MAX_STUDENTS) {
        Student student;
        if (!(inputFile >> student.rollNo)) {
            break;
        }
        inputFile.ignore(numeric_limits<streamsize>::max(), '\n');

        if (!getline(inputFile, student.name) ||
            !(inputFile >> student.bonusPoints)) {
            cout << "Warning: an incomplete student record was ignored.\n";
            break;
        }
        inputFile.ignore(numeric_limits<streamsize>::max(), '\n');

        if (student.rollNo <= 0 ||
            student.name.find_first_not_of(" \t\r\n") == string::npos) {
            cout << "Warning: an invalid student record was ignored.\n";
            continue;
        }

        bool duplicateRollNo = false;
        for (int i = 0; i < studentCount; i++) {
            if (students[i].rollNo == student.rollNo) {
                duplicateRollNo = true;
                break;
            }
        }

        if (!duplicateRollNo) {
            students[studentCount] = student;
            studentCount++;
        } else {
            cout << "Warning: a duplicate roll number in students.txt was ignored.\n";
        }
    }

    if (studentCount == MAX_STUDENTS) {
        cout << "Maximum capacity reached; additional records were not loaded.\n";
    }
}

// Saves the current student list in the same three-line format used by loadStudents.
bool saveStudents(Student students[MAX_STUDENTS], int studentCount) {
    ofstream outputFile("students.txt");
    if (!outputFile.is_open()) {
        cout << "Error: could not open students.txt for saving.\n";
        return false;
    }

    for (int i = 0; i < studentCount; i++) {
        outputFile << students[i].rollNo << '\n'
                   << students[i].name << '\n'
                   << students[i].bonusPoints << '\n';
    }

    outputFile.close();
    if (!outputFile) {
        cout << "Error: a problem occurred while saving students.txt.\n";
        return false;
    }
    return true;
}

// Prompts for a valid student, adds them, and saves the updated list.
void addStudent(Student students[MAX_STUDENTS], int &studentCount,
                double attendance[MAX_STUDENTS][MAX_SESSIONS], int sessionCount) {
    if (studentCount >= MAX_STUDENTS) {
        cout << "The student list is full; no more students can be added.\n";
        return;
    }

    Student student;
    if (!readInteger("Enter roll number: ", student.rollNo)) {
        return;
    }

    if (student.rollNo <= 0) {
        cout << "Roll number must be a positive whole number.\n";
        return;
    }

    for (int i = 0; i < studentCount; i++) {
        if (students[i].rollNo == student.rollNo) {
            cout << "A student with that roll number already exists.\n";
            return;
        }
    }

    cout << "Enter student name: ";
    if (!getline(cin, student.name)) {
        return;
    }
    if (student.name.find_first_not_of(" \t\r\n") == string::npos) {
        cout << "Name cannot be empty.\n";
        return;
    }

    student.bonusPoints = 0.0;
    for (int session = 0; session < MAX_SESSIONS; session++) {
        attendance[studentCount][session] = 0.0;
    }
    students[studentCount] = student;
    studentCount++;
    bool studentsSaved = saveStudents(students, studentCount);
    saveAttendance(attendance, studentCount, sessionCount);
    if (studentsSaved) {
        cout << "Student added successfully.\n";
    } else {
        cout << "Student was added in memory but could not be saved to students.txt.\n";
    }
}

// Prints every student, or explains when there are no records yet.
void displayStudents(Student students[MAX_STUDENTS], int studentCount) {
    if (studentCount == 0) {
        cout << "No students have been added yet.\n";
        return;
    }

    cout << "\nStudent List\n";
    cout << "------------\n";
    for (int i = 0; i < studentCount; i++) {
        cout << "Roll number: " << students[i].rollNo
            << " | Name: " << students[i].name
            << " | Bonus points: " << students[i].bonusPoints << '\n';
    }
}

// Reads a whole number and keeps prompting after invalid text.
bool readInteger(const string &prompt, int &value) {
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (cin.eof()) {
                return true;
            }

            string remainingInput;
            getline(cin, remainingInput);
            if (remainingInput.find_first_not_of(" \t\r") ==
                string::npos) {
                return true;
            }

            cout << "Please enter a whole number without extra characters.\n";
            continue;
        }

        if (cin.eof()) {
            return false;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a whole number.\n";
    }
}

// Reads one complete decimal number and retries after invalid input.
bool readDouble(const string &prompt, double &value) {
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (cin.eof()) {
                return true;
            }

            string remainingInput;
            getline(cin, remainingInput);
            if (remainingInput.find_first_not_of(" \t\r") ==
                string::npos) {
                return true;
            }

            cout << "Please enter a number without extra characters.\n";
            continue;
        }

        if (cin.eof()) {
            return false;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a number.\n";
    }
}

void clearAttendance(double attendance[MAX_STUDENTS][MAX_SESSIONS]) {
    for (int student = 0; student < MAX_STUDENTS; student++) {
        for (int session = 0; session < MAX_SESSIONS; session++) {
            attendance[student][session] = 0.0;
        }
    }
}

// Loads the session count and student rows; missing or empty files mean no sessions.
void loadAttendance(double attendance[MAX_STUDENTS][MAX_SESSIONS],
                    int studentCount, int &sessionCount) {
    clearAttendance(attendance);
    sessionCount = 0;

    ifstream inputFile("attendance.txt");
    if (!inputFile.is_open()) {
        return;
    }

    int savedSessionCount;
    if (!(inputFile >> savedSessionCount)) {
        if (!inputFile.eof()) {
            cout << "Warning: attendance.txt has an invalid session count.\n";
        }
        return;
    }

    if (savedSessionCount < 0 || savedSessionCount > MAX_SESSIONS) {
        cout << "Warning: attendance.txt has an invalid session count; "
             << "attendance was not loaded.\n";
        return;
    }

    for (int student = 0; student < studentCount; student++) {
        for (int session = 0; session < savedSessionCount; session++) {
            double credit;
            if (!(inputFile >> credit) ||
                (credit != 0.0 && credit != 0.5 && credit != 1.0)) {
                clearAttendance(attendance);
                cout << "Warning: attendance.txt contains an incomplete or "
                     << "invalid record; attendance was not loaded.\n";
                return;
            }
            attendance[student][session] = credit;
        }
    }

    sessionCount = savedSessionCount;
}

// Saves the session count followed by one row of credits for each student.
void saveAttendance(double attendance[MAX_STUDENTS][MAX_SESSIONS],
                    int studentCount, int sessionCount) {
    ofstream outputFile("attendance.txt");
    if (!outputFile.is_open()) {
        cout << "Error: could not open attendance.txt for saving.\n";
        return;
    }

    outputFile << sessionCount << '\n';
    if (sessionCount > 0) {
        for (int student = 0; student < studentCount; student++) {
            for (int session = 0; session < sessionCount; session++) {
                outputFile << attendance[student][session];
                if (session + 1 < sessionCount) {
                    outputFile << ' ';
                }
            }
            outputFile << '\n';
        }
    }

    if (!outputFile) {
        cout << "Error: a problem occurred while saving attendance.txt.\n";
    }
}

// Loads each request from five lines; missing or empty files start with no requests.
void loadRequests(CorrectionRequest requests[MAX_REQUESTS], int &requestCount) {
    ifstream inputFile("requests.txt");
    requestCount = 0;
    if (!inputFile.is_open()) {
        return;
    }

    while (requestCount < MAX_REQUESTS) {
        CorrectionRequest request;
        if (!(inputFile >> request.rollNo)) {
            break;
        }
        inputFile.ignore(numeric_limits<streamsize>::max(), '\n');

        if (!(inputFile >> request.sessionNum)) {
            cout << "Warning: an incomplete correction request was ignored.\n";
            break;
        }
        inputFile.ignore(numeric_limits<streamsize>::max(), '\n');

        if (!getline(inputFile, request.timing) ||
            !getline(inputFile, request.reason) ||
            !getline(inputFile, request.status)) {
            cout << "Warning: an incomplete correction request was ignored.\n";
            break;
        }

        if (request.rollNo <= 0 || request.sessionNum <= 0 ||
            (request.timing != "BEFORE" && request.timing != "AFTER") ||
            request.reason.find_first_not_of(" \t\r\n") == string::npos ||
            (request.status != "PENDING" && request.status != "APPROVED" &&
             request.status != "REJECTED")) {
            cout << "Warning: an invalid correction request was ignored.\n";
            continue;
        }

        requests[requestCount] = request;
        requestCount++;
    }

    if (requestCount == MAX_REQUESTS) {
        cout << "Maximum correction-request capacity reached; "
             << "additional requests were not loaded.\n";
    }
}

// Saves each request as five lines: roll number, session, timing, reason, status.
void saveRequests(CorrectionRequest requests[MAX_REQUESTS], int requestCount) {
    ofstream outputFile("requests.txt");
    if (!outputFile.is_open()) {
        cout << "Error: could not open requests.txt for saving.\n";
        return;
    }

    for (int i = 0; i < requestCount; i++) {
        outputFile << requests[i].rollNo << '\n'
                   << requests[i].sessionNum << '\n'
                   << requests[i].timing << '\n'
                   << requests[i].reason << '\n'
                   << requests[i].status << '\n';
    }

    if (!outputFile) {
        cout << "Error: a problem occurred while saving requests.txt.\n";
    }
}

// Adds one session after collecting a valid attendance status for every student.
void markAttendance(Student students[MAX_STUDENTS], int studentCount,
                    double attendance[MAX_STUDENTS][MAX_SESSIONS],
                    int &sessionCount) {
    if (studentCount == 0) {
        cout << "Add students before marking attendance.\n";
        return;
    }
    if (sessionCount >= MAX_SESSIONS) {
        cout << "The attendance grid is full; no more sessions can be recorded.\n";
        return;
    }

    cout << "\nMarking attendance for session " << sessionCount + 1 << '\n';
    for (int student = 0; student < studentCount; student++) {
        cout << "\n" << students[student].name
             << " (roll number " << students[student].rollNo << ")\n";
        cout << "1. Present (1.0 credit)\n";
        cout << "2. Absent (0.0 credit)\n";
        cout << "3. Excused before class (1.0 credit)\n";
        cout << "4. Excused after class (0.5 credit)\n";

        int status;
        while (true) {
            if (!readInteger("Choose attendance status: ", status)) {
                cout << "\nInput ended; the incomplete session was not saved.\n";
                return;
            }
            if (status >= 1 && status <= 4) {
                break;
            }
            cout << "Choose a status from 1 to 4.\n";
        }

        if (status == 1 || status == 3) {
            attendance[student][sessionCount] = 1.0;
        } else if (status == 2) {
            attendance[student][sessionCount] = 0.0;
        } else {
            attendance[student][sessionCount] = 0.5;
        }
    }

    sessionCount++;
    saveAttendance(attendance, studentCount, sessionCount);
    logSimulatedAlert("Attendance was recorded for session " +
                      to_string(sessionCount) + ".");
    cout << "Attendance for the session was saved.\n";
}

double calculateAttendedCredits(
    double attendance[MAX_STUDENTS][MAX_SESSIONS],
    int studentIndex, int sessionCount) {
    double credits = 0.0;
    for (int session = 0; session < sessionCount; session++) {
        credits += attendance[studentIndex][session];
    }
    return credits;
}

// Returns a percentage from 0 to 100; no recorded sessions produce 0.0.
double calculatePercentage(double attendance[MAX_STUDENTS][MAX_SESSIONS],
                           int studentIndex, int sessionCount) {
    if (sessionCount == 0) {
        return 0.0;
    }
    return calculateAttendedCredits(attendance, studentIndex, sessionCount) *
           100.0 / sessionCount;
}

// Shows each student's earned credit and whether their percentage is below 75%.
void displayAttendanceSummary(
    Student students[MAX_STUDENTS], int studentCount,
    double attendance[MAX_STUDENTS][MAX_SESSIONS], int sessionCount) {
    if (studentCount == 0) {
        cout << "No students are available for an attendance summary.\n";
        return;
    }

    cout << "\nAttendance Summary (shortage threshold: "
         << ATTENDANCE_THRESHOLD << "%)\n";
    cout << "---------------------------------------------\n";
    for (int student = 0; student < studentCount; student++) {
        double credits =
            calculateAttendedCredits(attendance, student, sessionCount);
        double percentage =
            calculatePercentage(attendance, student, sessionCount);

        cout << students[student].name << " (roll number "
             << students[student].rollNo << "): "
             << credits << " / " << sessionCount
             << " attended credits, " << percentage << "%";
        if (sessionCount == 0) {
            cout << " | No sessions recorded\n";
        } else if (percentage < ATTENDANCE_THRESHOLD) {
            cout << " | Attendance shortage\n";
        } else {
            cout << " | No attendance shortage\n";
        }
    }
}

// Builds a descending attendance ranking using indexes, leaving student order unchanged.
void buildAttendanceRanking(
    double attendance[MAX_STUDENTS][MAX_SESSIONS], int studentCount,
    int sessionCount, int rankingOrder[MAX_STUDENTS],
    double percentages[MAX_STUDENTS]) {
    for (int i = 0; i < studentCount; i++) {
        rankingOrder[i] = i;
        percentages[i] = calculatePercentage(attendance, i, sessionCount);
    }

    for (int pass = 0; pass < studentCount - 1; pass++) {
        for (int i = 0; i < studentCount - pass - 1; i++) {
            if (percentages[rankingOrder[i]] <
                percentages[rankingOrder[i + 1]]) {
                int temporaryIndex = rankingOrder[i];
                rankingOrder[i] = rankingOrder[i + 1];
                rankingOrder[i + 1] = temporaryIndex;
            }
        }
    }
}

// Displays up to five students by attendance percentage without reordering students.
void rankTopStudents(
    Student students[MAX_STUDENTS], int studentCount,
    double attendance[MAX_STUDENTS][MAX_SESSIONS], int sessionCount) {
    if (studentCount == 0) {
        cout << "No students are available to rank.\n";
        return;
    }

    int rankingOrder[MAX_STUDENTS];
    double percentages[MAX_STUDENTS];
    buildAttendanceRanking(attendance, studentCount, sessionCount,
                           rankingOrder, percentages);

    if (sessionCount == 0) {
        cout << "No sessions have been recorded; all students currently have "
             << "0% attendance.\n";
    }

    int topCount = (studentCount < 5) ? studentCount : 5;
    cout << "\nTop " << topCount << " Most Consistent Students\n";
    cout << "------------------------------------\n";
    for (int rank = 0; rank < topCount; rank++) {
        int studentIndex = rankingOrder[rank];
        cout << rank + 1 << ". " << students[studentIndex].name
             << " (roll number " << students[studentIndex].rollNo
             << ") - " << percentages[studentIndex] << "% attendance\n";
    }
}

// Adds the chosen bonus to the top five students and saves the updated student records.
void applyConsistencyBonus(
    Student students[MAX_STUDENTS], int studentCount,
    double attendance[MAX_STUDENTS][MAX_SESSIONS], int sessionCount) {
    if (studentCount == 0) {
        cout << "No students are available for a consistency bonus.\n";
        return;
    }
    if (sessionCount == 0) {
        cout << "Record at least one session before applying a consistency bonus.\n";
        return;
    }

    double bonusAmount;
    while (true) {
        if (!readDouble("Bonus points per student (0.1 to 5.0): ",
                        bonusAmount)) {
            return;
        }
        if (bonusAmount >= 0.1 && bonusAmount <= 5.0) {
            break;
        }
        cout << "Bonus must be between 0.1 and 5.0 points.\n";
    }

    int rankingOrder[MAX_STUDENTS];
    double percentages[MAX_STUDENTS];
    buildAttendanceRanking(attendance, studentCount, sessionCount,
                           rankingOrder, percentages);

    int topCount = (studentCount < 5) ? studentCount : 5;
    cout << "\nApplying " << bonusAmount << " bonus points to the Top "
         << topCount << " student(s):\n";
    for (int rank = 0; rank < topCount; rank++) {
        int studentIndex = rankingOrder[rank];
        students[studentIndex].bonusPoints += bonusAmount;
        cout << rank + 1 << ". " << students[studentIndex].name
             << " - " << percentages[studentIndex] << "% attendance, "
             << students[studentIndex].bonusPoints
             << " total bonus points\n";
        logSimulatedAlert("Consistency bonus of " + to_string(bonusAmount) +
                          " points awarded to roll number " +
                          to_string(students[studentIndex].rollNo) + ".");
    }

    if (saveStudents(students, studentCount)) {
        cout << "Bonus points were saved to students.txt.\n";
    } else {
        cout << "Bonus points were changed in memory but could not be saved.\n";
    }
}

int findStudentIndex(Student students[MAX_STUDENTS], int studentCount,
                     int rollNo) {
    for (int student = 0; student < studentCount; student++) {
        if (students[student].rollNo == rollNo) {
            return student;
        }
    }
    return -1;
}

// Reports how many upcoming classes can be missed without falling below target.
void showLeaveAllowance(
    const Student &student, int studentIndex,
    double attendance[MAX_STUDENTS][MAX_SESSIONS], int sessionCount,
    double threshold = 75.0) {
    if (threshold < 0.0 || threshold > 100.0) {
        cout << "The attendance target must be between 0% and 100%.\n";
        return;
    }
    if (threshold == 0.0) {
        cout << "A 0% target allows any number of missed classes.\n";
        return;
    }
    if (sessionCount == 0) {
        cout << "No attendance sessions are recorded for " << student.name
             << "; leave allowance cannot be estimated yet.\n";
        return;
    }

    double credits =
        calculateAttendedCredits(attendance, studentIndex, sessionCount);
    double percentage = calculatePercentage(attendance, studentIndex, sessionCount);
    if (percentage <= threshold) {
        cout << student.name << " is already at or below the "
             << threshold << "% limit (" << percentage
             << "%). There is no safe class to miss right now.\n";
        return;
    }

    int classesThatCanBeMissed = 0;
    while ((credits * 100.0 /
            (sessionCount + classesThatCanBeMissed + 1)) >= threshold) {
        classesThatCanBeMissed++;
    }

    cout << student.name << " can miss up to " << classesThatCanBeMissed
         << " upcoming class(es) and stay at or above "
         << threshold << "%.\n";
}

// Estimates the attendance impact of missing all classes scheduled on one day.
void simulateSkipImpact(
    const Student &student, int studentIndex,
    double attendance[MAX_STUDENTS][MAX_SESSIONS], int sessionCount,
    double threshold = 75.0) {
    if (threshold < 0.0 || threshold > 100.0) {
        cout << "The attendance target must be between 0% and 100%.\n";
        return;
    }
    int classesOnDay;
    if (!readInteger("How many classes are scheduled that day? ", classesOnDay)) {
        return;
    }
    if (classesOnDay <= 0) {
        cout << "Enter at least one scheduled class.\n";
        return;
    }

    double currentPercentage =
        calculatePercentage(attendance, studentIndex, sessionCount);
    double credits =
        calculateAttendedCredits(attendance, studentIndex, sessionCount);
    double projectedPercentage =
        credits * 100.0 / (sessionCount + classesOnDay);
    double percentageDrop = currentPercentage - projectedPercentage;

    cout << student.name << "'s current attendance: "
         << currentPercentage << "%\n";
    cout << "If " << classesOnDay << " class(es) are skipped, it would be about "
         << projectedPercentage << "%.\n";

    if (projectedPercentage >= threshold) {
        cout << "This is currently within the " << threshold
             << "% target, but missed classes still reduce the buffer.\n";
        if (classesOnDay >= 2) {
            cout << "This is a heavy class day, so consider the impact carefully.\n";
        } else {
            cout << "Advice: skipping one class appears safe based on current records.\n";
        }
    } else if (classesOnDay >= 2 || percentageDrop >= 5.0) {
        cout << "High risk: this skip would put attendance below "
             << threshold << "%";
        if (classesOnDay >= 2) {
            cout << " on a heavy class day";
        }
        cout << ".\n";
    } else {
        cout << "Moderate risk: attendance would fall below the "
             << threshold << "% target.\n";
    }
}

// Counts how many consecutive attended classes are needed to meet the target.
void classesNeededForTarget(
    const Student &student, int studentIndex,
    double attendance[MAX_STUDENTS][MAX_SESSIONS], int sessionCount,
    double threshold = 75.0) {
    if (threshold < 0.0 || threshold > 100.0) {
        cout << "The attendance target must be between 0% and 100%.\n";
        return;
    }
    double credits =
        calculateAttendedCredits(attendance, studentIndex, sessionCount);
    double currentPercentage =
        calculatePercentage(attendance, studentIndex, sessionCount);

    if (currentPercentage >= threshold) {
        cout << student.name << " is already at or above "
             << threshold << "% (" << currentPercentage << "%).\n";
        return;
    }
    if (threshold == 0.0) {
        cout << "The attendance target is already satisfied.\n";
        return;
    }
    if (threshold == 100.0 && sessionCount > 0 && credits < sessionCount) {
        cout << "The target cannot be reached by attending future classes alone.\n";
        return;
    }

    int classesNeeded = 0;
    while (true) {
        int futureSessionCount = sessionCount + classesNeeded;
        double projectedPercentage = 0.0;
        if (futureSessionCount > 0) {
            projectedPercentage =
                (credits + classesNeeded) * 100.0 / futureSessionCount;
        }
        if (projectedPercentage >= threshold) {
            break;
        }
        classesNeeded++;
    }

    cout << "Attend the next " << classesNeeded
         << " class(es) consecutively to reach " << threshold << "%.\n";
}

// Finds a student by roll number and opens their Leave & Risk Companion menu.
void runLeaveCompanion(
    Student students[MAX_STUDENTS], int studentCount,
    double attendance[MAX_STUDENTS][MAX_SESSIONS], int sessionCount) {
    if (studentCount == 0) {
        cout << "Add students before opening the Leave & Risk Companion.\n";
        return;
    }

    int rollNo;
    if (!readInteger("Enter the student's roll number: ", rollNo)) {
        return;
    }
    int studentIndex = findStudentIndex(students, studentCount, rollNo);
    if (studentIndex < 0) {
        cout << "No student was found with that roll number.\n";
        return;
    }

    int choice = -1;
    do {
        cout << "\nStudent Attendance & Leave Companion: "
             << students[studentIndex].name << '\n';
        cout << "1. Show leave allowance\n";
        cout << "2. Simulate skipping classes\n";
        cout << "3. Classes needed to reach 75%\n";
        cout << "0. Return to main menu\n";

        if (!readInteger("Enter your choice: ", choice)) {
            return;
        }

        switch (choice) {
            case 1:
                showLeaveAllowance(students[studentIndex], studentIndex,
                                   attendance, sessionCount);
                break;
            case 2:
                simulateSkipImpact(students[studentIndex], studentIndex,
                                   attendance, sessionCount);
                break;
            case 3:
                classesNeededForTarget(students[studentIndex], studentIndex,
                                       attendance, sessionCount);
                break;
            case 0:
                break;
            default:
                cout << "Choose 0, 1, 2, or 3.\n";
        }
    } while (choice != 0);
}

// Lets a valid student request a correction for one recorded class session.
void submitCorrectionRequest(
    Student students[MAX_STUDENTS], int studentCount, int sessionCount,
    CorrectionRequest requests[MAX_REQUESTS], int &requestCount) {
    if (requestCount >= MAX_REQUESTS) {
        cout << "The correction-request queue is full.\n";
        return;
    }

    int rollNo;
    if (!readInteger("Enter your roll number: ", rollNo)) {
        return;
    }
    if (findStudentIndex(students, studentCount, rollNo) < 0) {
        cout << "No student was found with that roll number.\n";
        return;
    }

    int sessionNum;
    if (!readInteger("Enter the class session number: ", sessionNum)) {
        return;
    }
    if (sessionNum < 1 || sessionNum > sessionCount) {
        cout << "Session number must be between 1 and "
             << sessionCount << ".\n";
        return;
    }

    cout << "1. Application submitted BEFORE class\n";
    cout << "2. Application submitted AFTER class\n";
    int timingChoice;
    while (true) {
        if (!readInteger("Choose application timing: ", timingChoice)) {
            return;
        }
        if (timingChoice == 1 || timingChoice == 2) {
            break;
        }
        cout << "Choose 1 for BEFORE or 2 for AFTER.\n";
    }

    string reason;
    cout << "Enter the reason for the correction: ";
    if (!getline(cin, reason)) {
        return;
    }
    if (reason.find_first_not_of(" \t\r\n") == string::npos) {
        cout << "A reason is required to submit a request.\n";
        return;
    }

    CorrectionRequest request;
    request.rollNo = rollNo;
    request.sessionNum = sessionNum;
    request.timing = (timingChoice == 1) ? "BEFORE" : "AFTER";
    request.reason = reason;
    request.status = "PENDING";

    requests[requestCount] = request;
    requestCount++;
    saveRequests(requests, requestCount);
    logSimulatedAlert("Correction request submitted by roll number " +
                      to_string(rollNo) + " for session " +
                      to_string(sessionNum) + ".");
    cout << "Correction request submitted with PENDING status.\n";
}

// Shows pending requests in submission order and applies the teacher/HOD decision.
void reviewCorrectionRequests(
    Student students[MAX_STUDENTS], int studentCount,
    double attendance[MAX_STUDENTS][MAX_SESSIONS], int sessionCount,
    CorrectionRequest requests[MAX_REQUESTS], int requestCount) {
    bool hasPendingRequests = false;
    for (int i = 0; i < requestCount; i++) {
        if (requests[i].status == "PENDING") {
            hasPendingRequests = true;
            break;
        }
    }
    if (!hasPendingRequests) {
        cout << "There are no pending correction requests.\n";
        return;
    }

    for (int i = 0; i < requestCount; i++) {
        if (requests[i].status != "PENDING") {
            continue;
        }

        int studentIndex =
            findStudentIndex(students, studentCount, requests[i].rollNo);
        cout << "\nCorrection request " << i + 1 << '\n';
        cout << "Roll number: " << requests[i].rollNo;
        if (studentIndex >= 0) {
            cout << " | Student: " << students[studentIndex].name;
        }
        cout << "\nSession: " << requests[i].sessionNum
             << " | Timing: " << requests[i].timing
             << "\nReason: " << requests[i].reason
             << "\nStatus: " << requests[i].status << '\n';
        cout << "1. Approve\n";
        cout << "2. Reject\n";
        cout << "0. Leave pending and return\n";

        int choice;
        while (true) {
            if (!readInteger("Review decision: ", choice)) {
                return;
            }
            if (choice >= 0 && choice <= 2) {
                break;
            }
            cout << "Choose 0, 1, or 2.\n";
        }
        if (choice == 0) {
            return;
        }

        if (choice == 1) {
            if (studentIndex < 0 || requests[i].sessionNum < 1 ||
                requests[i].sessionNum > sessionCount) {
                cout << "This request refers to a missing student or session "
                     << "and cannot be approved.\n";
                continue;
            }

            int sessionIndex = requests[i].sessionNum - 1;
            if (requests[i].timing == "BEFORE") {
                attendance[studentIndex][sessionIndex] = 1.0;
            } else {
                attendance[studentIndex][sessionIndex] = 0.5;
            }
            requests[i].status = "APPROVED";
            saveAttendance(attendance, studentCount, sessionCount);
            saveRequests(requests, requestCount);
            logSimulatedAlert("Correction request approved for roll number " +
                              to_string(requests[i].rollNo) + ", session " +
                              to_string(requests[i].sessionNum) + ".");
            cout << "Request approved; attendance and request files were updated.\n";
        } else {
            requests[i].status = "REJECTED";
            saveRequests(requests, requestCount);
            logSimulatedAlert("Correction request rejected for roll number " +
                              to_string(requests[i].rollNo) + ", session " +
                              to_string(requests[i].sessionNum) + ".");
            cout << "Request rejected and saved.\n";
        }
    }
}

// Appends a timestamped text-style alert to alerts.txt.
void logSimulatedAlert(const string &message) {
    ofstream outputFile("alerts.txt", ios::app);
    if (!outputFile.is_open()) {
        cout << "Error: could not open alerts.txt for writing.\n";
        return;
    }

    time_t currentTime = time(0);
    string timestamp = ctime(&currentTime);
    if (!timestamp.empty() && timestamp[timestamp.length() - 1] == '\n') {
        timestamp.erase(timestamp.length() - 1);
    }
    outputFile << timestamp << " | " << message << '\n';

    if (!outputFile) {
        cout << "Error: a problem occurred while writing alerts.txt.\n";
    }
}

// Displays the ten most recent simulated alerts using a fixed-size array.
void viewAlerts() {
    const int MAX_RECENT_ALERTS = 10;
    string recentAlerts[MAX_RECENT_ALERTS];
    int alertCount = 0;

    ifstream inputFile("alerts.txt");
    if (!inputFile.is_open()) {
        cout << "No alert log exists yet.\n";
        return;
    }

    string alert;
    while (getline(inputFile, alert)) {
        if (alertCount < MAX_RECENT_ALERTS) {
            recentAlerts[alertCount] = alert;
            alertCount++;
        } else {
            for (int i = 1; i < MAX_RECENT_ALERTS; i++) {
                recentAlerts[i - 1] = recentAlerts[i];
            }
            recentAlerts[MAX_RECENT_ALERTS - 1] = alert;
        }
    }

    if (alertCount == 0) {
        cout << "The alert log is empty.\n";
        return;
    }

    cout << "\nRecent Simulated Alerts\n";
    cout << "-----------------------\n";
    for (int i = 0; i < alertCount; i++) {
        cout << recentAlerts[i] << '\n';
    }
}

// A streak counts consecutive full-credit sessions. BEFORE excuses also earn
// full credit in our existing file format, so they count toward this streak.
int calculateStreak(double attendance[MAX_STUDENTS][MAX_SESSIONS],
                    int studentIndex, int sessionCount) {
    int streak = 0;
    for (int session = sessionCount - 1; session >= 0; session--) {
        if (attendance[studentIndex][session] != 1.0) break;
        streak++;
    }
    return streak;
}

// The desktop program includes the same functions but supplies its own entry point.
#ifndef ROLL_CALL_DESKTOP
int main() {
    Student students[MAX_STUDENTS];
    double attendance[MAX_STUDENTS][MAX_SESSIONS];
    CorrectionRequest requests[MAX_REQUESTS];
    int studentCount = 0;
    int sessionCount = 0;
    int requestCount = 0;
    int choice = -1;

    loadStudents(students, studentCount);
    loadAttendance(attendance, studentCount, sessionCount);
    loadRequests(requests, requestCount);

    do {
        cout << "\nStudent Attendance Management System\n";
        cout << "1. Add student\n";
        cout << "2. Display students\n";
        cout << "3. Mark attendance for a new session\n";
        cout << "4. Display attendance summary\n";
        cout << "5. Student Attendance & Leave Companion\n";
        cout << "6. Submit attendance correction request\n";
        cout << "7. Review correction requests (Teacher/HOD)\n";
        cout << "8. View recent simulated alerts\n";
        cout << "9. Rank top students by attendance\n";
        cout << "10. Apply bonus points to top students\n";
        cout << "0. Exit\n";

        if (!readInteger("Enter your choice: ", choice)) {
            cout << "\nInput ended. Exiting program.\n";
            break;
        }

        switch (choice) {
            case 1:
                addStudent(students, studentCount, attendance, sessionCount);
                break;
            case 2:
                displayStudents(students, studentCount);
                break;
            case 3:
                markAttendance(students, studentCount, attendance, sessionCount);
                break;
            case 4:
                displayAttendanceSummary(students, studentCount, attendance,
                                         sessionCount);
                break;
            case 5:
                runLeaveCompanion(students, studentCount, attendance,
                                  sessionCount);
                break;
            case 6:
                submitCorrectionRequest(students, studentCount, sessionCount,
                                        requests, requestCount);
                break;
            case 7:
                reviewCorrectionRequests(students, studentCount, attendance,
                                         sessionCount, requests, requestCount);
                break;
            case 8:
                viewAlerts();
                break;
            case 9:
                rankTopStudents(students, studentCount, attendance,
                                sessionCount);
                break;
            case 10:
                applyConsistencyBonus(students, studentCount, attendance,
                                      sessionCount);
                break;
            case 0:
                cout << "Goodbye.\n";
                break;
            default:
                cout << "Invalid choice. Please choose a number from 0 to 10.\n";
        }
    } while (choice != 0);

    return 0;
}
#endif
