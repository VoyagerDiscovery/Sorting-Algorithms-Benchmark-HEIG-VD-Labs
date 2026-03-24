/*
 * File: sortingFramework.hpp
 * Description:
 *   Header file defining the common framework used to run sorting
 *   experiments in this project.
 *
 *   This file centralizes the shared logic required by the different
 *   executable programs:
 *   - algorithm registration,
 *   - benchmark execution,
 *   - input generation,
 *   - output formatting,
 *   - result dispatch depending on the selected mode.
 *
 * Features:
 *   - Common experiment driver
 *   - Unified handling of multiple sorting algorithms
 *   - Support for several output modes such as:
 *       * correctness checking
 *       * timing output
 *       * operation counting
 *       * CSV export
 *
 * Notes:
 *   - This file is intended to reduce duplication across the different
 *     main programs.
 *   - It acts as the orchestration layer of the project.
 */

#ifndef SORTING_FRAMEWORK
#define SORTING_FRAMEWORK

 // Standard library includes
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>
#include <string>
#include <chrono>

// Project-specific includes
#include "OpCounter.hpp"
#include "vectorGeneration.hpp"
#include "csvUtils.hpp"

// Type aliases for simplicity and readability
using T = int;
using Vec = std::vector<OpCounter<T>>;
using It = Vec::iterator;
using SortFn = void(*)(It, It);

/**
 * @brief Structure representing a sorting algorithm.
 *
 * @param name Display name of the algorithm.
 * @param fn Function pointer to the sorting implementation.
 */
struct Algo {
    const char *name;
    SortFn fn;
};

/**
 * @brief Converts a sorting_order value to a readable string.
 *
 * @param s Sorting order enumeration value.
 * @return Corresponding string representation.
 */
inline const char *order_name(sorting_order s) {
    switch (s) {
    case sorting_order::ascending:     return "ascending";
    case sorting_order::descending:    return "descending";
    case sorting_order::full_random:   return "full_random";
    case sorting_order::almost_random: return "almost_random";
    }
    return "unknown";
}


/*
Test parameters
    - ORDERS: different initial configurations
    - MAX_SIZE: max size of vector to sort
*/
inline constexpr sorting_order ORDERS[] = {
    sorting_order::ascending,
    sorting_order::descending,
    sorting_order::full_random,
    sorting_order::almost_random
};
inline constexpr int NB_ORDERS = sizeof(ORDERS) / sizeof(ORDERS[0]);
// Upper bounds chosen to keep execution time reasonable
inline constexpr int MAX_SIZE = 10'000;
inline constexpr std::size_t REPEATS = 5;

/**
 * @brief Enumeration describing the execution mode of the framework.
 *
 * - CHECK_SORTED: verifies correctness of sorting algorithms
 * - PRINT_COUNTERS: prints operation counts
 * - PRINT_TIME: measures execution time
 * - CSV_WRITE: writes benchmark results to CSV files
 */
enum Mode {
    CHECK_SORTED,
    PRINT_COUNTERS,
    PRINT_TIME,
    CSV_WRITE
};

/**
 * @brief Wrapper around std::sort with the same framework-compatible signature.
 *
 * @tparam It Iterator type.
 * @param first Iterator to the beginning of the range.
 * @param last Iterator to one past the end of the range.
 */
inline void std_sort_wrapper(It first, It last) {
    std::sort(first, last);
}
/**
 * @brief Wrapper around std::stable_sort with the same framework-compatible signature.
 *
 * @tparam It Iterator type.
 * @param first Iterator to the beginning of the range.
 * @param last Iterator to one past the end of the range.
 */
inline void std_stable_sort_wrapper(It first, It last) {
    std::stable_sort(first, last);
}

/**
 * @brief Runs the full benchmark suite on a set of sorting algorithms.
 *
 * @param algos Array of sorting algorithms.
 * @param nb_algos Number of algorithms in the array.
 * @param mode Execution mode controlling output behavior.
 */
inline void run_all(const Algo *algos, int nb_algos, Mode mode) {
    for (int a = 0; a < nb_algos; ++a) {
        for (int o = 0; o < NB_ORDERS; ++o) {
            sorting_order order = ORDERS[o];
            for (int s = 0; s <= MAX_SIZE;) {

                if (mode != CSV_WRITE) {
                    std::cout << "\nAlgo: " << algos[a].name << "\n";
                    std::cout << "\tSort type: " << order_name(order) << "\n";
                    std::cout << "\t\tSize: " << s << "\n";
                }

                Vec v = generate_vector<OpCounter<T>>((std::size_t)s, order);
                OpCounter<T>::reset_counters();

                if (mode == PRINT_TIME or mode == CSV_WRITE) {
                    std::size_t total_us = 0;

                    // Iterate multiple times to reduce noise
                    for (std::size_t r = 0; r < REPEATS; ++r) {
                        OpCounter<T>::reset_counters(); // Avoid false counters value
                        Vec copy = v; // Regenerate input to avoid sorting already sorted data

                        auto start = std::chrono::high_resolution_clock::now();
                        algos[a].fn(copy.begin(), copy.end());
                        auto end = std::chrono::high_resolution_clock::now();

                        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
                        total_us += static_cast<std::size_t>(duration.count());
                    }

                    std::size_t avg_us = total_us / REPEATS;
                    if (mode == CSV_WRITE) {
                        std::string path = std::string("../rapport/csv/") + order_name(order) + ".csv";
                        std::ofstream csv = csv_open_append(path);
                        std::size_t asign = OpCounter<T>::get_assign_count();
                        std::size_t comp = OpCounter<T>::get_compare_count();
                        std::size_t copy = OpCounter<T>::get_copy_count();
                        std::size_t swap = OpCounter<T>::get_swap_count();
                        csv_write_row(csv, algos[a].name, s, asign, comp, copy, swap, avg_us);
                    } else
                        std::cout << "\t\t\ttime(avg over " << REPEATS << "): " << avg_us << " us\n";

                } else {
                    algos[a].fn(v.begin(), v.end());
                }

                if (mode == CHECK_SORTED) {
                    std::cout << "\t\t\tStatus: ";
                    Vec v_ref = generate_vector<OpCounter<T>>((std::size_t)s, order);;
                    std::sort(v_ref.begin(), v_ref.end());
                    if (!std::is_sorted(v.begin(), v.end()) || v != v_ref) {
                        std::cout << "FAILED\n";
                        std::exit(EXIT_FAILURE);
                    }
                    std::cout << "OK\n";

                } else if (mode == PRINT_COUNTERS) {
                    std::cout << "\t\t\tasigns: " << OpCounter<T>::get_assign_count() << "\n";
                    std::cout << "\t\t\tcomps:  " << OpCounter<T>::get_compare_count() << "\n";
                    std::cout << "\t\t\tcopies: " << OpCounter<T>::get_copy_count() << "\n";
                    std::cout << "\t\t\tswaps:  " << OpCounter<T>::get_swap_count() << "\n";
                }

                // logarithmic progression
                std::size_t step = 1;
                if (s >= 10)    step = 10;
                if (s >= 100)   step = 100;
                if (s >= 1'000)  step = 1000;
                s += step;
            }
        }
    }
}

#endif // SORTING_FRAMEWORK
