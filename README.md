# Sorting Algorithms Benchmark in C++

## Overview

This project is a C++ framework for implementing, testing, and benchmarking several sorting algorithms.

It focuses on:
- simple quadratic sorting algorithms:
  - bubble sort
  - insertion sort
  - selection sort
- standard library sorting algorithms:
  - `std::sort`
  - `std::stable_sort`

The goal of the project is to compare these algorithms experimentally by measuring:
- correctness,
- execution time,
- number of elementary operations,
- behavior on different input distributions.

The project is structured around reusable components for sorting, vector generation, operation counting, CSV export, and experiment orchestration.

## Project structure

- `sortAlgorithms.hpp`
  Implements the sorting algorithms used in the project.

- `OpCounter.hpp`
  Defines an instrumented wrapper type used to count operations such as comparisons, assignments, copies, and swaps.

- `vectorGeneration.hpp`
  Provides helper functions to generate test vectors with different input distributions.

- `csvUtils.hpp`
  Contains utilities to export benchmark results to CSV files.

- `sortingFramework.hpp`
  Centralizes the common logic used by the different executable programs:
  dataset generation, experiment execution, result formatting, and output modes.

- `main_check.cpp`
  Verifies that the custom sorting algorithms correctly sort the data.

- `main_time.cpp`
  Measures execution time for the implemented sorting algorithms.

- `main_count.cpp`
  Measures the number of operations using the `OpCounter` type.

- `main_csv.cpp`
  Runs the benchmark suite and writes the collected data to CSV files.

## Input configurations

The experiments are performed on several categories of input data:
- already sorted data,
- reverse sorted data,
- fully random data,
- almost sorted data.

These input families make it possible to observe:
- best-case behavior,
- worst-case behavior,
- average-case behavior,
- algorithm adaptivity to partially ordered data.

## Experimental analysis

The experimental results confirm the theoretical complexity of the studied algorithms.

### Already sorted input
On already sorted data:
- bubble sort with early stopping behaves linearly,
- insertion sort is also close to linear,
- selection sort remains quadratic because it always performs the same comparison pattern.

This shows that bubble sort and insertion sort are adaptive, while selection sort is not.

### Reverse sorted input
On reverse sorted data:
- bubble sort becomes very expensive due to many swaps,
- insertion sort also reaches quadratic behavior because of repeated shifts,
- selection sort remains quadratic but performs fewer swaps.

This corresponds to the worst case for bubble sort and insertion sort.

### Fully random input
On fully random data:
- the three simple sorting algorithms behave in `O(n²)`,
- insertion sort is usually more efficient than bubble sort in practice,
- selection sort keeps a stable comparison count but still remains globally inefficient.

### Almost sorted input
On almost sorted data:
- insertion sort becomes very efficient and close to linear,
- bubble sort improves but is still affected by local disorder,
- selection sort remains unchanged.

This highlights the strong adaptivity of insertion sort on nearly sorted sequences.

### Standard library algorithms
The results also show that:
- `std::sort`
- `std::stable_sort`

clearly outperform the quadratic algorithms on larger inputs thanks to their `O(n log n)` complexity.

`std::stable_sort` is slightly more costly in memory usage and copies, while `std::sort` is generally the fastest in practice.

## Design notes

The project includes several implementation improvements highlighted in the report:
- shared logic was moved into `sortingFramework.hpp` to reduce duplication,
- CSV writing was isolated in `csvUtils.hpp`,
- the position of counter resets was corrected,
- operation counting was refined with additional counters,
- `std::size_t` was used for counters for portability and to avoid negative values,
- the project was reorganized around short, focused `main` programs.

## Build and run

You can use the provided `CmakeLists.txt` to compile the project using:
```Bash
cmake CmakeLists.txt && make
```

This will generate the following executables:
- `main_check` checks is the final vector is sorted
- `main_time` tracks the median time a sort takes
- `main_count` count the number of operations a sort takes
- `main_csv` tracks operations and operations in a csv file

## Data and graphs

The csv files are stored in `./data/csv` and the svg files are in `./data/svg`.

Here are the graphs generated from the csv files :

![Ascending - assignments](./data/svg/ascending_asign.svg)
![Ascending - copies](./data/svg/ascending_copy.svg)
![Ascending - comparisons](./data/svg/ascending_comp.svg)
![Ascending - swaps](./data/svg/ascending_swap.svg)
![Ascending - time](./data/svg/ascending_time_ms.svg)
---
![Descending - assignments](./data/svg/descending_asign.svg)
![Descending - copies](./data/svg/descending_copy.svg)
![Descending - comparisons](./data/svg/descending_comp.svg)
![Descending - swaps](./data/svg/descending_swap.svg)
![Descending - time](./data/svg/descending_time_ms.svg)

---

![Full random - assignments](./data/svg/full_random_asign.svg)
![Full random - copies](./data/svg/full_random_copy.svg)
![Full random - comparisons](./data/svg/full_random_comp.svg)
![Full random - swaps](./data/svg/full_random_swap.svg)
![Full random - time](./data/svg/full_random_time_ms.svg)

---

![Almost random - assignments](./data/svg/almost_random_asign.svg)
![Almost random - copies](./data/svg/almost_random_copy.svg)
![Almost random - comparisons](./data/svg/almost_random_comp.svg)
![Almost random - swaps](./data/svg/almost_random_swap.svg)
![Almost random - time](./data/svg/almost_random_time_ms.svg)
