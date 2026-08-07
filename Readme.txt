# Student Record Management System (SRMS)

> A C++ console application for managing student records with a dynamic array, custom sorting, and custom searching.

Built for CT077-3-2-DSTR (Data Structures & Algorithms), Asia Pacific University.

---

## What It Does

- Add and delete student records with duplicate-ID and CGPA validation
- Search by Student ID or Full Name using Linear Search
- Search by Student ID using Binary Search after sorting
- Sort by CGPA using Merge Sort in ascending order
- Load CSV files with malformed-row detection
- Run benchmark and edge-case test scenarios from the menu

---

## Quick Start

### Requirements

- A C++17-compatible compiler such as `g++`, `clang++`, or MSVC

### Build

```bash
g++ -std=c++17 -O2 -o srms TP086416_DorjeeDhaktselLama_CT077_LW1.cpp
```

### Run

```bash
./srms
```

Then choose menu option `1` and load one of the included CSV files, such as `students_500.csv`.

---

## Project Files

```
TP086416_DorjeeDhaktselLama_CT077_LW1.cpp   main implementation
students_500.csv                            500 records (benchmark tier 1)
students_2000.csv                           2,000 records (tier 2)
students_8000.csv                           8,000 records (tier 3)
students_30000.csv                          30,000 records (tier 4)
programmes.csv                              programme reference records
DATASET_README.txt                          dataset design notes and Big-O methodology
.vscode/                                    editor build tasks
```

---

## Performance Snapshot

Measured on this machine with `-O2`. The table below shows the median of 3 benchmark runs per file.

| Operation | n=500 | n=2,000 | n=8,000 | n=30,000 | Big-O |
|---|---:|---:|---:|---:|---|
| Load (CSV -> array) | 612 us | 3,070 us | 7,455 us | 29,748 us | O(n) |
| Add / Insert | <1 us | <1 us | <1 us | <1 us | O(1) amortised |
| Delete | 1 us | 5 us | 23 us | 129 us | O(n) |
| Linear Search | <1 us | <1 us | <1 us | <1 us | O(n) |
| Merge Sort (CGPA) | 552 us | 2,446 us | 11,393 us | 48,048 us | O(n log n) |
| Binary Search | <1 us | <1 us | <1 us | <1 us | O(log n) |
| Display All | 2 us | 20 us | 117 us | 423 us | O(n) |

Merge Sort scales as expected: going from 8,000 to 30,000 records increased sort time by about 4.2x, which matches n log n growth far better than n^2.

### Benchmark Fix

While benchmarking, I found that `addStudent()` originally checked for duplicate IDs by scanning the full array on every insert. That made repeated loads behave like O(n^2) instead of O(n).

The fix was to maintain a `std::unordered_set<string>` alongside the array so duplicate checks are O(1) on average. After the change, loading 30,000 records dropped from about 1.94 seconds to about 30 ms.

---

## Edge Cases Covered

- Search and delete on an empty structure
- CGPA boundary values: 0.00 and 4.00 accepted, 4.01 rejected
- Duplicate Student ID insertion rejected
- Deleting the same record twice
- Searching for an ID that does not exist
- Insert, delete, then display to confirm the structure becomes empty

Run these through menu option `0`.

---

## Design Notes

- Dynamic array: chosen for O(1) indexed access and cache-friendly iteration, with amortised O(1) growth
- Merge Sort: chosen because it guarantees O(n log n) even in the worst case
- Bubble Sort: used only as a simple prerequisite for demonstrating Binary Search by ID

---

## Author

**Dorjee Dhaktsel Lama** (TP086416)

Member 1: Dynamic Array, Merge Sort, Linear Search, Binary Search

CT077-3-2-DSTR, Asia Pacific University