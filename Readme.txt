# Student Record Management System (SRMS)

A C++ console application that manages student records using a **dynamic array**, with **Merge Sort**, **Bubble Sort**, **Linear Search**, and **Binary Search** implemented from scratch — built for CT077-3-2-DSTR (Data Structures & Algorithms), Asia Pacific University.

Benchmarked against datasets from 500 to 30,000 records to empirically confirm Big-O time complexity, not just claim it.

## Features

- **Add / Delete** student records, with duplicate-ID and CGPA range (0.0–4.0) validation
- **Linear Search** by Student ID or Full Name
- **Binary Search** by Student ID (requires sorting first)
- **Merge Sort** by CGPA (ascending) — guaranteed O(n log n), no worst-case degradation
- **CSV loader** with malformed-row detection (skips bad rows instead of crashing)
- **Built-in benchmark suite** — times every operation (1000-run average where relevant) and prints a formatted results table
- **Edge-case test suite** — empty structure, boundary CGPA values, duplicate deletes, not-found searches
- Interactive menu-driven interface

## Getting Started

### Requirements
- A C++17-compatible compiler (`g++`, `clang++`, or MSVC)

### Build
```bash
g++ -std=c++17 -O2 -o srms TP086416_DorjeeDhaktselLama_CT077_LW1.cpp
```

### Run
```bash
./srms
```

Then load a dataset from the menu (option `1`) using one of the included CSV files, e.g. `students_500.csv`.

## Project Structure

```
├── TP086416_DorjeeDhaktselLama_CT077_LW1.cpp   # main implementation
├── students_500.csv                             # 500 records  (benchmark tier 1)
├── students_2000.csv                            # 2,000 records (tier 2)
├── students_8000.csv                            # 8,000 records (tier 3)
├── students_30000.csv                           # 30,000 records (tier 4)
├── programmes.csv                               # 25 programme reference records
├── DATASET_README.txt                           # dataset design notes & Big-O test methodology
└── .vscode/                                      # editor build tasks
```

## Performance Results

Measured on this machine, `-O2` optimization. Values below are the **median of 3 benchmark runs** per file (individual runs vary a bit due to system scheduling noise, so a single run isn't a reliable number to report). Add, Linear Search, and Binary Search on this dataset all measured under 1 μs on average — too fast for microsecond resolution to distinguish reliably at these sizes.

| Operation        | n=500  | n=2,000 | n=8,000 | n=30,000 | Big-O     |
|-------------------|-------:|--------:|--------:|---------:|-----------|
| Load (CSV → array)| 612 μs | 3,070 μs| 7,455 μs| 29,748 μs| O(n)      |
| Add / Insert       | <1 μs | <1 μs   | <1 μs   | <1 μs    | O(1) amortised |
| Delete             | 1 μs  | 5 μs    | 23 μs   | 129 μs   | O(n)      |
| Linear Search       | <1 μs | <1 μs   | <1 μs   | <1 μs    | O(n)      |
| Merge Sort (CGPA)  | 552 μs | 2,446 μs| 11,393 μs| 48,048 μs| O(n log n) |
| Binary Search       | <1 μs | <1 μs   | <1 μs   | <1 μs    | O(log n)  |
| Display All         | 2 μs  | 20 μs   | 117 μs  | 423 μs   | O(n)      |

**Confirming Merge Sort is O(n log n), not O(n²):** going from 8,000 → 30,000 records (3.75x the data) increased sort time by ~4.2x. An O(n²) algorithm would have shown roughly a 14x increase over the same jump — the measured ratio lines up with n log n growth, not n².

### A bug I found and fixed while benchmarking

The original `addStudent()` checked for duplicate IDs by looping over the *entire* array on every single insert. That's invisible for one insert, but `loadCSV()` calls `addStudent()` once per row — so loading n records was secretly **O(n²)**, not O(n) like the code comment claimed. At n=30,000 this meant real work: a **1.94 second** load.

Fix: added a `std::unordered_set<string>` alongside the array that mirrors the current IDs, so duplicate checks are O(1) average instead of O(n). After the fix, the same 30,000-record load takes **~30 ms** — about **65x faster** — and now actually scales linearly with n, matching the documented complexity.

This is a good example of why you benchmark instead of just trusting the Big-O comment next to a function: the comment was correct about `addStudent()` in isolation, but wrong about what happens when you call it n times in a loop.

## Edge Cases Covered

- Search / delete on an empty structure
- CGPA boundary values (exactly 0.00 and exactly 4.00 — valid; 4.01 — rejected)
- Duplicate Student ID insertion (rejected)
- Deleting the same record twice (second delete correctly fails)
- Searching for an ID that never existed
- Insert → delete → display (structure correctly ends up empty)

Run these yourself via menu option `0`.

## Design Notes

- **Dynamic array over linked list:** chosen for O(1) indexed access and cache-friendly iteration, at the cost of O(n) worst-case insert/delete due to shifting. The array doubles capacity when full, so growth is amortised O(1).
- **Merge Sort over Quick Sort:** Merge Sort guarantees O(n log n) even in the worst case (already-sorted or reverse-sorted input), whereas Quick Sort can degrade to O(n²) on adversarial input. For a system handling real student data of unknown order, the predictability was worth the O(n) extra space for the merge buffer.
- **Bubble Sort as a Binary Search prerequisite:** intentionally simple since it's only sorting by ID to enable Binary Search demonstration, not the primary sort path (CGPA sorting uses Merge Sort).

## Author

**Dorjee Dhaktsel Lama** (TP086416) — Member 1: Dynamic Array, Merge Sort, Linear + Binary Search
CT077-3-2-DSTR, Asia Pacific University