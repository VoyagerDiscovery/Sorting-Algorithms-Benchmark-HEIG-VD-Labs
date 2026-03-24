/*
 * File: vectorGeneration.hpp
 * Description:
 *   Header file containing helper functions to generate test vectors
 *   for sorting experiments.
 *
 *   This file provides generic vector generation utilities for different
 *   types of input distributions required by the benchmarks.
 *
 * Supported input types:
 *   - Ascending sorted data
 *   - Descending sorted data
 *   - Fully random data
 *   - Almost sorted data
 *
 * Features:
 *   - Deterministic generation through a seed parameter
 *   - Generic support for multiple element types
 *   - Reusable input preparation for timing and counting experiments
 *
 * Notes:
 *   - The generated datasets are used by the experiment framework
 *     to compare sorting algorithms under different conditions.
 *   - STL utilities such as std::iota, shuffle, and reverse may be used.
 */

#ifndef VECTOR_GENERATION
#define VECTOR_GENERATION

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

inline constexpr unsigned default_seed = 42;
inline constexpr std::size_t default_max_displacement = 3;

/**
 * @brief Enumeration describing the type of input data to generate.
 */
enum class sorting_order { ascending, descending, full_random, almost_random };

/**
 * @brief Generates a vector with a chosen input distribution.
 *
 * @tparam T Element type.
 * @param n Number of elements to generate.
 * @param seed Seed used for deterministic random generation.
 * @param inputType Distribution type to generate.
 * @return Generated vector.
 */
template<typename T>
std::vector<T> generate_vector(
    std::size_t nb_element,
    sorting_order sort_type,
    unsigned seed = default_seed,
    std::size_t max_displacement = default_max_displacement
) {

    std::vector<T> result(nb_element);
    std::iota(result.begin(), result.end(), T{});

    if (nb_element == 0) return result;

    std::default_random_engine generator(seed);

    switch (sort_type) {
    case sorting_order::ascending:
        break;
    case sorting_order::descending:
        std::reverse(result.begin(), result.end());
        break;
    case sorting_order::full_random:
        std::shuffle(result.begin(), result.end(), generator);
        break;

        // "k-sorted" algorithm: bounded local swaps keep elements near their original positions
    case sorting_order::almost_random:
        for (std::size_t i = 0; i < nb_element; ++i) {
            const std::size_t upper = std::min(nb_element - 1, i + max_displacement);
            std::uniform_int_distribution<std::size_t> dist(i, upper);
            std::swap(result[i], result[dist(generator)]);
        }
        break;

    default:
        std::cerr << "Error: vector could not be generated\n";
        return std::vector<T> {};
    }
    return result;
}

#endif //VECTOR_GENERATION
