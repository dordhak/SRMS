//
// Student Record Management System:
// Member: Dorjee Dhaktsel Lama
// ID: TP086416
// Course: CT077-3-2-DSTR
// Part: Member 1 - Dynamic Array, Merge Sort, Linear + Binary Search
//

#include <iostream>
#include <fstream> // Allows user to read from and write to external file (.txt files).
#include <sstream> // Allows uesr to treat a regualr string as a stream (like cin and cout) useful for parsing and converting data
#include <chrono>  // C++ library for working with time, can use it to measure how long a piece of code takes to run, create delays or work with dates and clocks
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

// Dynamic Array Wrapper: Memory adjusts automatically so that we donot have to worry about memory allocation
struct StudentArray
{
    Student *data; // heap allocated array
    int size;      // Number of Records
    int capacity;  // Current allocated capacity

    // Constructore:
    StudentArray() : data(nullptr), size(0), capacity(64)
    {
        data = new Student[capacity];
    }

    // Destructors: Free the heap memory:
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
// Helper - trim whitespace / carraige returns from a string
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
// Big-O Time: 0(1) amortised (grow() is 0(n) but rare)
// Big-O Space: 0(1) per call
//===========================================

bool addStudent(StudentArray &arr, const Student &s)
{
    // Error: Duplicate Stduent ID
    for (int i = 0; i < arr.size; i++)
    {
        if (arr.data[i].studentID == s.studentID)
        {
            cout << "[Error]: Duplicate Student ID: " << s.studentID << "\n";
            return false;
        }
    }

    // Error: CGPA out of valid range
    if (s.cgpa < 0.0f || s.cgpa > 4.0f)
    {
        cout << "[Error]: CGPA Invalid " << s.cgpa << " for " << s.studentID << " (must be 0.0 - 4.0 )\n";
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
// Big-O time: 0(n) - must scan + shift
// Big-O Space: 0(1)
// ====================================
bool deleteStudent(StudentArray &arr, const string &studentID)
{
    // Error: Empty Array
    if (arr.size == 0)
    {
        cout << "[Error]: Cannot Delete - No records were loaded." << "\n";
        return false;
    }
    for (int i = 0; i < arr.size; i++)
    {
        if (arr.data[i].studentID == studentID)
        {
            // Shift everything left by one
            for (int j = i; j < arr.size - 1; j++)
            {
                arr.data[j] = arr.data[j + 1];
            }
            arr.size--;
            cout << "  [OK] Deleted Record: " << studentID << "\n";
            return true;
        }
    }
    cout << " [Error] Student ID not found: " << studentID << "\n";
    return false;
}

//====================================================================
// Operation 3A: Search: Linear Search (Either by ID or Name)
//  Big-O Time : O(n)
//  Big-O Space: O(1)
//====================================================================\

// The code below returns the index of the first result found, if not returns -1;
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

// ============================================================
//  Operation 4 – Sort by CGPA: Merge Sort  (ascending)
//  Big-O Time : O(n log n) – always; no worst-case degradation
//  Big-O Space: O(n)       – temporary merge buffer on each level
// ============================================================

//Merge two sorted subarrays arr[left..mid] and arr[mid+1..right]
void merge(Studen *arr, int left, int mid, int right) {
    int n1 = mid -  left + 1;
    int n2 = right - mid;

    //Temporary arrays(heap allocated to avoid stack overflow for larger n)
    Student *L = new Student[n1];
    Student *R = new Student[n2];

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];


}