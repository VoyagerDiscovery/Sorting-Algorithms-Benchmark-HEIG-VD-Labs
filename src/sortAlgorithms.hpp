/*
 * File: sortAlgorithms.hpp
 * Description:
 *   Header file containing the sorting algorithms implemented in this project.
 *
 *   This file provides generic implementations of the simple sorting
 *   algorithms studied in the assignment, including bubble sort,
 *   insertion sort, and selection sort.
 *
 * Features:
 *   - Generic sorting functions
 *   - Iterator-based design compatible with STL-like usage
 *   - Ascending order sorting
 *   - Compatibility with both standard types and instrumented types
 *     such as OpCounter
 *
 * Algorithms:
 *   - Bubble sort
 *   - Insertion sort
 *   - Selection sort
 *   - Optional wrappers for std::sort and std::stable_sort
 *
 * Notes:
 *   - These algorithms are used both for correctness checks and
 *     experimental benchmarking.
 *   - The functions are intended to work with the common framework
 *     defined in sortingFramework.hpp.
 */

#ifndef SORT_ALGORITHMS
#define SORT_ALGORITHMS

#include <algorithm>
#include <iterator>
#include <vector>

 /**
  * @brief Sorts a range in ascending order using bubble sort.
  *
  * @tparam It Iterator type.
  * @param first Iterator to the beginning of the range.
  * @param last Iterator to one past the end of the range.
  */
template <typename Iterator>
void bubble_sort(Iterator first, Iterator last) {
    if (first == last) return;
    bool swapped;
    do {
        swapped = false;
        Iterator i, j;
        for (i = first, j = std::next(i); j not_eq last; ++i, ++j)
            if (*j < *i) {
                swap(*i, *j);
                swapped = true;
            }
        last = i;
    }
    while (swapped and last != first);
}

/**
 * @brief Sorts a range in ascending order using insertion sort.
 *
 * @tparam It Iterator type.
 * @param first Iterator to the beginning of the range.
 * @param last Iterator to one past the end of the range.
 */
template <typename Iterator>
void insertion_sort(Iterator begin, Iterator end) {
    if (begin == end) return;

    for (Iterator it = std::next(begin); it != end; ++it) {
        auto key = *it; // Avoids a very long typename
        Iterator j = it;
        while (j != begin && key < *std::prev(j)) {
            *j = *std::prev(j);
            --j;
        }
        *j = key;
    }
}

/**
 * @brief Sorts a range in ascending order using selection sort.
 *
 * @tparam It Iterator type.
 * @param first Iterator to the beginning of the range.
 * @param last Iterator to one past the end of the range.
 */
template <typename Iterator>
void selection_sort(Iterator begin, Iterator end) {

    if (begin == end)
        return;

    for (Iterator i = begin; i != end; ++i) {
        Iterator min_it = i;

        for (Iterator j = std::next(i); j != end; ++j) {
            if (*j < *min_it)
                min_it = j;
        }
        if (min_it != i)
            swap(*i, *min_it);
    }
}

#endif //SORT_ALGORITHMS
