//
// Student Record Management System:
// Member: Dorjee Dhaktsel Lama
// ID: TP086416
// Course: CT077-3-2-DSTR
// Part: Member 1 - Dynamic Array, Merge Sort, Linear + Binary Search
//

#include <iostream>
#include <fstream> // Allows user to read from and write to external file (.txt files).
#include <sstream> // Allows user to treat a regular string as a stream (like cin and cout) useful for parsing and converting data
#include <chrono>  // C++ library for working with time, can use it to measure how long a piece of code takes to run
#include <string>

using namespace std;
using namespace chrono;

struct Student
{
    string studentID;
    string fullName;
    string programmeCode;
    int yearOfStudy;
    float cgpa;
    string contactNumber;
};

// Dynamic Array Wrapper: Memory adjusts automatically so that we do not have to worry about memory allocation
struct StudentArray
{
    Student *data; // heap allocated array
    int size;      // Number of Records
    int capacity;  // Current allocated capacity

    // Constructor:
    StudentArray() : data(nullptr), size(0), capacity(64)
    {
        data = new Student[capacity];
    }

    // Destructor: Free the heap memory
    ~StudentArray()
    {
        delete[] data;
    };

    // Internal: double capacity when needed
    void grow()
    {
        capacity *= 2;
        Student *newData = new Student[capacity];
        for (int i = 0; i < size; i++)
        {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
    }
};

//
// Helper - Printing a single Record
//
void printRecord(const Student &s)
{
    cout << " ID        : " << s.studentID << "\n"
         << " Name      : " << s.fullName << "\n"
         << " Prog      : " << s.programmeCode << "\n"
         << " Year      : " << s.yearOfStudy << "\n"
         << " CGPA      : " << s.cgpa << "\n"
         << " Contact   : " << s.contactNumber << "\n"
         << "-------------------------------------------- \n";
}

//
// Helper - trim whitespace / carriage returns from a string
//
string trim(const string &s)
{
    int start = 0, end = (int)s.size() - 1;
    while (start <= end && (s[start] == ' ' || s[start] == '\t' ||
                            s[start] == '\r' || s[start] == '\n'))
        start++;
    while (end >= start && (s[end] == ' ' || s[end] == '\t' ||
                            s[end] == '\r' || s[end] == '\n'))
        end--;
    return s.substr(start, end - start + 1);
}

//===========================================
// Operation 1: Adding a student Record
// Big-O Time:  O(1) amortised (grow() is O(n) but rare)
// Big-O Space: O(1) per call
//===========================================
bool addStudent(StudentArray &arr, const Student &s, bool showLog = true)
{
    // Error: Duplicate Student ID
    for (int i = 0; i < arr.size; i++)
    {
        if (arr.data[i].studentID == s.studentID)
        {
            if (showLog) cout << " [Error] Duplicate Student ID: " << s.studentID << "\n";
            return false;
        }
    }

    // Error: CGPA out of valid range
    if (s.cgpa < 0.0f || s.cgpa > 4.0f)
    {
        if (showLog) cout << " [Error] CGPA Invalid " << s.cgpa << " for " << s.studentID << " (must be 0.0 - 4.0)\n";
        return false;
    }

    // Grow backing array if needed
    if (arr.size == arr.capacity)
        arr.grow();
    arr.data[arr.size++] = s;
    return true;
}

// ====================================
// Operation 2: Deleting a record using StudentID
// Big-O Time:  O(n) — must scan + shift
// Big-O Space: O(1)
// ====================================
bool deleteStudent(StudentArray &arr, const string &studentID, bool showLog = true)
{
    // Error: Empty Array
    if (arr.size == 0)
    {
        if (showLog) cout << " [Error] Cannot Delete — No records were loaded.\n";
        return false;
    }
    for (int i = 0; i < arr.size; i++)
    {
        if (arr.data[i].studentID == studentID)
        {
            // Shift everything left by one to close the gap
            for (int j = i; j < arr.size - 1; j++)
            {
                arr.data[j] = arr.data[j + 1];
            }
            arr.size--;
            if (showLog) cout << " [OK] Deleted Record: " << studentID << "\n";
            return true;
        }
    }
    if (showLog) cout << " [Error] Student ID not found: " << studentID << "\n";
    return false;
}

//====================================================================
// Operation 3A: Linear Search (by ID or Name)
//  Big-O Time : O(n)
//  Big-O Space: O(1)
//====================================================================

// Returns the index of the first match found, or -1 if not found
int linearSearchByID(const StudentArray &arr, const string &studentID)
{
    for (int i = 0; i < arr.size; i++)
    {
        if (arr.data[i].studentID == studentID)
            return i;
    }
    return -1;
}

int linearSearchByName(const StudentArray &arr, const string &fullName)
{
    for (int i = 0; i < arr.size; i++)
    {
        if (arr.data[i].fullName == fullName)
            return i;
    }
    return -1;
}

//====================================================================
// Helper: Sort by ID using Bubble Sort (prerequisite for Binary Search)
// Big-O Time:  O(n^2)
// Big-O Space: O(1)
//====================================================================
void sortByID(StudentArray &arr)
{
    for (int i = 0; i < arr.size - 1; i++)
    {
        for (int j = 0; j < arr.size - i - 1; j++)
        {
            if (arr.data[j].studentID > arr.data[j + 1].studentID)
            {
                Student temp = arr.data[j];
                arr.data[j] = arr.data[j + 1];
                arr.data[j + 1] = temp;
            }
        }
    }
}

//====================================================================
// Operation 3B: Binary Search by ID
//  Precondition: array MUST be sorted by studentID first (call sortByID)
//  Big-O Time : O(log n) — halves the search space on every step
//  Big-O Space: O(1)
//====================================================================
int binarySearchByID(const StudentArray &arr, const string &studentID)
{
    int left = 0;
    int right = arr.size - 1;

    while (left <= right)
    {
        int mid = left + (right - left) / 2;

        if (arr.data[mid].studentID == studentID)
            return mid;

        if (arr.data[mid].studentID < studentID)
            left = mid + 1;
        else
            right = mid - 1;
    }

    return -1;
}

// ============================================================
//  Operation 4 — Sort by CGPA: Merge Sort (ascending)
//  Big-O Time : O(n log n) — always; no worst-case degradation
//  Big-O Space: O(n)       — temporary merge buffer on each level
// ============================================================

// Merge two sorted subarrays arr[left..mid] and arr[mid+1..right]
void merge(Student *arr, int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    // Temporary arrays (heap allocated to avoid stack overflow for large n)
    Student *L = new Student[n1];
    Student *R = new Student[n2];

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2)
    {
        if (L[i].cgpa <= R[j].cgpa) { arr[k] = L[i]; i++; }
        else                         { arr[k] = R[j]; j++; }
        k++;
    }
    while (i < n1) { arr[k] = L[i]; i++; k++; }
    while (j < n2) { arr[k] = R[j]; j++; k++; }

    // Free temporary arrays to avoid memory leak
    delete[] L;
    delete[] R;
}

void mergeSort(Student *arr, int left, int right)
{
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

void sortByCGPA(StudentArray &arr)
{
    if (arr.size <= 1) return;
    mergeSort(arr.data, 0, arr.size - 1);
}

// ═══════════════════════════════════════════════════════════════════════════
//  Operation 5 — Display All Records
//  Big-O Time : O(n) — visits every element exactly once
//  Big-O Space: O(1) — no extra memory; just prints
// ═══════════════════════════════════════════════════════════════════════════
void displayAll(const StudentArray &arr)
{
    if (arr.size == 0)
    {
        cout << " [Info] No Records to Display\n";
        return;
    }

    cout << "\n ===== All " << arr.size << " Student Record(s) =====\n";
    for (int i = 0; i < arr.size; i++)
    {
        cout << " Record #" << (i + 1) << "\n";
        printRecord(arr.data[i]);
    }
}

// ═══════════════════════════════════════════════════════════════════════════
//  CSV LOADER
//  Big-O Time : O(n)
//  Big-O Space: O(n)
// ═══════════════════════════════════════════════════════════════════════════
bool loadCSV(StudentArray &arr, const string &filename)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        cout << " [Error] Cannot open file: " << filename << "\n";
        return false;
    }

    string line;
    int lineNum = 0, loaded = 0, skipped = 0;

    while (getline(file, line))
    {
        lineNum++;
        if (lineNum == 1) continue; // skip header

        line = trim(line);
        if (line.empty()) continue;

        istringstream ss(line);
        string fields[6];
        int fieldCount = 0;

        while (fieldCount < 6 && getline(ss, fields[fieldCount], ','))
        {
            fields[fieldCount] = trim(fields[fieldCount]);
            fieldCount++;
        }

        if (fieldCount < 6)
        {
            cout << " [Warning] Line " << lineNum << " has only " << fieldCount << " fields — skipped.\n";
            skipped++;
            continue;
        }

        Student s;
        s.studentID     = fields[0];
        s.fullName      = fields[1];
        s.programmeCode = fields[2];

        try
        {
            s.yearOfStudy = stoi(fields[3]);
            s.cgpa        = stof(fields[4]);
        }
        catch (...)
        {
            cout << " [Warning] Line " << lineNum << " has non-numeric year/CGPA — skipped.\n";
            skipped++;
            continue;
        }

        s.contactNumber = fields[5];

        if (addStudent(arr, s, false)) loaded++;
        else skipped++;
    }

    file.close();
    cout << " [OK] Loaded " << loaded << " records from '" << filename
         << "' (" << skipped << " skipped).\n";
    return true;
}

// ═══════════════════════════════════════════════════════════════════════════
//  TIMING HELPER
// ═══════════════════════════════════════════════════════════════════════════
using TimePoint = high_resolution_clock::time_point;

TimePoint now() { return high_resolution_clock::now(); }

long long microsSince(const TimePoint &start)
{
    return duration_cast<microseconds>(now() - start).count();
}

// ═══════════════════════════════════════════════════════════════════════════
//  BENCHMARK
// ═══════════════════════════════════════════════════════════════════════════
void runBenchmark(StudentArray &arr)
{
    if (arr.size == 0)
    {
        cout << " [Info] Please load a dataset first (option 1).\n";
        return;
    }

    const int REPS = 1000; // number of repetitions per operation

    cout << "\n ╔══════════════════════════════════════════════════════════╗\n";
    cout << " ║           BENCHMARK RESULTS  (avg of " << REPS << " runs)          ║\n";
    cout << " ║         Dataset size: " << arr.size << " records"
         << string(arr.size < 10000 ? 24 : 23, ' ') << "║\n";
    cout << " ╠══════════════════════════════════════════════════════════╣\n";
    cout << " ║  Operation                        Avg Time      Big-O  ║\n";
    cout << " ╠══════════════════════════════════════════════════════════╣\n";

    // ── 1. Add / Insert ──────────────────────────────────────────────────
    {
        long long total = 0;
        for (int r = 0; r < REPS; r++)
        {
            Student dummy;
            dummy.studentID     = "TP_BENCH_ADD";
            dummy.fullName      = "Benchmark User";
            dummy.programmeCode = "CT101";
            dummy.yearOfStudy   = 1;
            dummy.cgpa          = 3.00f;
            dummy.contactNumber = "011-00000000";

            TimePoint t = now();
            addStudent(arr, dummy, false); // pass false to hide inner log print statements
            total += microsSince(t);

            deleteStudent(arr, "TP_BENCH_ADD", false); // pass false to hide inner log print statements
        }
        long long avg = total / REPS;
        cout << " ║  ADD / Insert Operation (1000 avg) " << avg
             << " μs" << string(avg < 10 ? 9 : avg < 100 ? 8 : avg < 1000 ? 7 : 6, ' ')
             << "O(1)* ║\n";
    }

    // ── 2. Delete ────────────────────────────────────────────────────────
    {
        string targetID = arr.data[arr.size - 1].studentID;
        Student targetCopy = arr.data[arr.size - 1];

        long long total = 0;
        for (int r = 0; r < REPS; r++)
        {
            TimePoint t = now();
            deleteStudent(arr, targetID, false); // pass false to hide inner log print statements
            total += microsSince(t);

            addStudent(arr, targetCopy, false); // pass false to hide inner log print statements
        }
        long long avg = total / REPS;
        cout << " ║  DELETE Operation (1000 avg)       " << avg
             << " μs" << string(avg < 10 ? 9 : avg < 100 ? 8 : avg < 1000 ? 7 : 6, ' ')
             << "O(n)    ║\n";
    }

    // ── 3. Linear Search ─────────────────────────────────────────────────
    {
        long long total = 0;
        for (int r = 0; r < REPS; r++)
        {
            TimePoint t = now();
            linearSearchByID(arr, "TP000001"); 
            total += microsSince(t);
        }
        long long avg = total / REPS;
        cout << " ║  LINEAR SEARCH (1000 avg)         " << avg
             << " μs" << string(avg < 10 ? 9 : avg < 100 ? 8 : avg < 1000 ? 7 : 6, ' ')
             << "O(n)    ║\n";
    }

    // ── 4. Sort by CGPA (Merge Sort) ─────────────────────────────────────
    {
        TimePoint t = now();
        sortByCGPA(arr);
        long long us = microsSince(t);
        cout << " ║  MERGE SORT (Deterministic, 1 run) " << us
             << " μs" << string(us < 10 ? 9 : us < 100 ? 8 : us < 1000 ? 7 : 6, ' ')
             << "O(nlogn)║\n";
    }

    // ── 5. Binary Search ─────────────────────────────────────────────────
    {
        sortByID(arr); 
        string existingID = arr.data[arr.size / 2].studentID;

        long long totalFound = 0;
        for (int r = 0; r < REPS; r++)
        {
            TimePoint t1 = now();
            binarySearchByID(arr, existingID);
            totalFound += microsSince(t1);
        }
        long long avgFound = totalFound / REPS;
        cout << " ║  BINARY SEARCH (1000 avg)         " << avgFound
             << " μs" << string(avgFound < 10 ? 9 : avgFound < 100 ? 8 : avgFound < 1000 ? 7 : 6, ' ')
             << "O(logn) ║\n";
    }

    // ── 6. Display All (Traversal Only) ──────────────────────────────────
    {
        TimePoint t = now();
        for (int i = 0; i < arr.size; i++)
        {
            volatile string touch = arr.data[i].studentID;
            (void)touch;
        }
        long long us = microsSince(t);
        cout << " ║  DISPLAY ALL (Traversal 1 run)    " << us
             << " μs" << string(us < 10 ? 9 : us < 100 ? 8 : us < 1000 ? 7 : 6, ' ')
             << "O(n)    ║\n";
    }

    cout << " ╠══════════════════════════════════════════════════════════╣\n";
    cout << " ║  * Add is O(1) amortised — grow() is O(n) but rare      ║\n";
    cout << " ╚══════════════════════════════════════════════════════════╝\n\n";
}

// ═══════════════════════════════════════════════════════════════════════════
//  EDGE-CASE TESTS
// ═══════════════════════════════════════════════════════════════════════════
void runEdgeCaseTests()
{
    cout << "\n ╔══════════════════════════════════════════╗\n";
    cout << " ║          EDGE-CASE TESTS                 ║\n";
    cout << " ╚══════════════════════════════════════════╝\n";

    StudentArray t;

    // ── Test 1 ──────────────────────────────────────────────────────────
    cout << "\n [Test 1] Search on empty array\n";
    int idx = linearSearchByID(t, "TP000001");
    cout << " Result: " << idx << "  (expected: -1)\n";

    // ── Test 2 ──────────────────────────────────────────────────────────
    cout << "\n [Test 2] Delete from empty array\n";
    deleteStudent(t, "TP000001");

    // ── Test 3 ──────────────────────────────────────────────────────────
    cout << "\n [Test 3] Insert CGPA = 4.00  (valid maximum boundary)\n";
    Student s1 = {"TP999000", "Max Grade", "CT101", 1, 4.00f, "011-1111111"};
    bool ok3 = addStudent(t, s1);
    cout << " Result: " << (ok3 ? "Inserted successfully" : "Rejected") << "\n";

    // ── Test 4 ──────────────────────────────────────────────────────────
    cout << "\n [Test 4] Insert CGPA = 1.00  (valid minimum boundary)\n";
    Student s2 = {"TP999001", "Min Grade", "CT101", 1, 1.00f, "011-2222222"};
    bool ok4 = addStudent(t, s2);
    cout << " Result: " << (ok4 ? "Inserted successfully" : "Rejected") << "\n";

    // ── Test 5 ──────────────────────────────────────────────────────────
    cout << "\n [Test 5] Insert CGPA = 4.01  (invalid — just above maximum)\n";
    Student s3 = {"TP999002", "Over Grade", "CT101", 1, 4.01f, "011-3333333"};
    bool ok5 = addStudent(t, s3);
    cout << " Result: " << (ok5 ? "Inserted (UNEXPECTED)" : "Correctly rejected") << "\n";

    // ── Test 6 ──────────────────────────────────────────────────────────
    cout << "\n [Test 6] Insert duplicate Student ID (TP999000)\n";
    Student s4 = {"TP999000", "Duplicate", "CT101", 1, 3.00f, "011-4444444"};
    bool ok6 = addStudent(t, s4);
    cout << " Result: " << (ok6 ? "Inserted (UNEXPECTED)" : "Correctly rejected") << "\n";

    // ── Test 7 ──────────────────────────────────────────────────────────
    cout << "\n [Test 7] Delete a record that exists (TP999000)\n";
    deleteStudent(t, "TP999000");

    // ── Test 8 ──────────────────────────────────────────────────────────
    cout << "\n [Test 8] Delete the same record again (already removed)\n";
    deleteStudent(t, "TP999000");

    // ── Test 9 ──────────────────────────────────────────────────────────
    cout << "\n [Test 9] Search for an ID that never existed (TP000001)\n";
    idx = linearSearchByID(t, "TP000001");
    cout << " Result: " << idx << "  (expected: -1)\n";

    // ── Test 10 ─────────────────────────────────────────────────────────
    cout << "\n [Test 10] Insert a record, delete it, then Display All\n";
    cout << "           (array should be empty after delete)\n";
    Student s5 = {"TP999003", "Temp Student", "CT102", 2, 2.50f, "011-5555555"};
    addStudent(t, s5);
    deleteStudent(t, "TP999003");
    displayAll(t);

    cout << "\n ══════════════════════════════════════════════\n";
    cout << "  EDGE-CASE TESTS COMPLETE\n";
    cout << " ══════════════════════════════════════════════\n\n";
}

// ═══════════════════════════════════════════════════════════════════════════
//  INTERACTIVE MENU
// ═══════════════════════════════════════════════════════════════════════════
void printMenu()
{
    cout << "\n ┌──────────────────────────────────────────┐\n";
    cout << " │  Student Record Management System        │\n";
    cout << " │  Member 1 — Dynamic Array + Merge Sort   │\n";
    cout << " ├──────────────────────────────────────────┤\n";
    cout << " │  1. Load dataset (choose file)           │\n";
    cout << " │  2. Add new student                      │\n";
    cout << " │  3. Delete student by ID                 │\n";
    cout << " │  4. Linear Search (ID)                   │\n";
    cout << " │  5. Linear Search (Name)                 │\n";
    cout << " │  6. Sort by CGPA (Merge Sort ↑)          │\n";
    cout << " │  7. Binary Search by ID (sort first!)    │\n";
    cout << " │  8. Display All                          │\n";
    cout << " │  9. Run Benchmark                        │\n";
    cout << " │  0. Run Edge-Case Tests                  │\n";
    cout << " │  Q. Quit                                 │\n";
    cout << " └──────────────────────────────────────────┘\n";
    cout << " Choice: ";
}

string readLine()
{
    string line;
    getline(cin, line);
    return trim(line);
}

// ═══════════════════════════════════════════════════════════════════════════
//  MAIN
// ═══════════════════════════════════════════════════════════════════════════
int main()
{
    StudentArray arr;

    cout << "\n Welcome to the Student Record Management System\n";
    cout << " ID: TP086416 | Dorjee Dhaktsel Lama | CT077-3-2-DSTR\n";

    string choice;
    while (true)
    {
        printMenu();
        choice = readLine();

        // ── 1. Load dataset ──────────────────────────────────────────────
        if (choice == "1")
        {
            cout << " Enter dataset filename (e.g. students_500.csv): ";
            string filename = readLine();

            delete[] arr.data;
            arr.data     = new Student[64];
            arr.size     = 0;
            arr.capacity = 64;

            TimePoint t = now();
            bool ok = loadCSV(arr, filename);
            long long us = microsSince(t);

            if (ok)
                cout << " Load time: " << us << " μs\n";
        }

        // ── 2. Add new student ───────────────────────────────────────────
        else if (choice == "2")
        {
            Student s;
            cout << " Student ID      : "; s.studentID     = readLine();
            cout << " Full Name       : "; s.fullName       = readLine();
            cout << " Programme Code  : "; s.programmeCode  = readLine();
            cout << " Year of Study   : "; cin >> s.yearOfStudy; cin.ignore();
            cout << " CGPA            : "; cin >> s.cgpa;        cin.ignore();
            cout << " Contact Number  : "; s.contactNumber  = readLine();

            TimePoint t = now();
            bool ok = addStudent(arr, s);
            long long us = microsSince(t);

            if (ok) cout << " [OK] Added in " << us << " μs\n";
        }

        // ── 3. Delete student ────────────────────────────────────────────
        else if (choice == "3")
        {
            cout << " Enter Student ID to delete: ";
            string id = readLine();
            TimePoint t = now();
            deleteStudent(arr, id);
            cout << " Delete time: " << microsSince(t) << " μs\n";
        }

        // ── 4. Linear Search by ID ───────────────────────────────────────
        else if (choice == "4")
        {
            cout << " Enter Student ID to search: ";
            string id = readLine();
            TimePoint t = now();
            int idx = linearSearchByID(arr, id);
            long long us = microsSince(t);
            cout << " Search time: " << us << " μs\n";
            if (idx == -1)
                cout << " [Not Found] No student with ID: " << id << "\n";
            else
                printRecord(arr.data[idx]);
        }

        // ── 5. Linear Search by Name ─────────────────────────────────────
        else if (choice == "5")
        {
            cout << " Enter Full Name to search: ";
            string name = readLine();
            TimePoint t = now();
            int idx = linearSearchByName(arr, name);
            long long us = microsSince(t);
            cout << " Search time: " << us << " μs\n";
            if (idx == -1)
                cout << " [Not Found] No student named: " << name << "\n";
            else
                printRecord(arr.data[idx]);
        }

        // ── 6. Sort by CGPA ──────────────────────────────────────────────
        else if (choice == "6")
        {
            if (arr.size == 0) { cout << " [Info] Array is empty.\n"; continue; }
            TimePoint t = now();
            sortByCGPA(arr);
            long long us = microsSince(t);
            cout << " Sorted " << arr.size << " records by CGPA in " << us << " μs\n";
            cout << " Lowest CGPA : " << arr.data[0].cgpa          << " (" << arr.data[0].studentID << ")\n";
            cout << " Highest CGPA: " << arr.data[arr.size-1].cgpa << " (" << arr.data[arr.size-1].studentID << ")\n";
        }

        // ── 7. Binary Search by ID ───────────────────────────────────────
        else if (choice == "7")
        {
            if (arr.size == 0) { cout << " [Info] Array is empty.\n"; continue; }
            cout << " Sorting by ID first (required for binary search)...\n";
            sortByID(arr);
            cout << " Enter Student ID to search: ";
            string id = readLine();
            TimePoint t = now();
            int idx = binarySearchByID(arr, id);
            long long us = microsSince(t);
            cout << " Binary search time: " << us << " μs\n";
            if (idx == -1)
                cout << " [Not Found]\n";
            else
                printRecord(arr.data[idx]);
        }

        // ── 8. Display All ───────────────────────────────────────────────
        else if (choice == "8")
        {
            if (arr.size == 0)
            {
                cout << " [Info] No records to display.\n";
            }
            else
            {
                TimePoint t = now();
                displayAll(arr);         
                long long us = microsSince(t);
                cout << " Display All time (" << arr.size << " records): " << us << " μs\n";
            }
        }

        // ── 9. Benchmark ─────────────────────────────────────────────────
        else if (choice == "9")
        {
            runBenchmark(arr);
        }

        // ── 0. Edge-case tests ───────────────────────────────────────────
        else if (choice == "0")
        {
            runEdgeCaseTests();
        }

        // ── Q. Quit ──────────────────────────────────────────────────────
        else if (choice == "q" || choice == "Q")
        {
            cout << "\n Goodbye!\n\n";
            break;
        }

        else
        {
            cout << " [Info] Invalid option. Please try again.\n";
        }
    }

    return 0;
}