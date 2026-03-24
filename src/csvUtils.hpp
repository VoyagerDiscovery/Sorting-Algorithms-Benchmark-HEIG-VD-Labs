/*
 * File: csvUtils.hpp
 * Description:
 *   Header file containing CSV export utilities for benchmark results.
 *
 *   This file centralizes the logic used to write measurements to CSV files
 *   so that they can later be plotted and analyzed externally.
 *
 * Features:
 *   - CSV file creation
 *   - Writing headers and rows
 *   - Export of benchmark metrics such as time, comparisons,
 *     assignments, copies, and swaps
 *
 * Purpose:
 *   - Keep CSV-related code separate from algorithm and benchmark logic
 *   - Simplify generation of result files for plotting tools
 *
 * Notes:
 *   - Used by the CSV-oriented main program
 *   - Intended to reduce code duplication across executables
 */

#ifndef CSV_UTILS
#define CSV_UTILS

#include <fstream>
#include <iostream>
#include <string>
#include <cstdlib>

 /**
  * @brief Check if CSV file exists.
  *
  * @param path Path to file.
  *
  * @return True if file exists or false if not.
  */
bool csv_file_exists(const std::string &path) {
    std::ifstream f(path);
    return f.good();
}

/**
 * @brief Open CSV in append mode and if file does not exist creates and write headers
 *
 * @param path Path to file.
 *
 * @return Output filestream on a csv file.
 */
std::ofstream csv_open_append(const std::string &path) {
    const bool existed = csv_file_exists(path);

    std::ofstream out(path, std::ios::out | std::ios::app);
    if (!out) {
        std::cerr << "Cannot open CSV file: " << path << "\n";
        std::exit(EXIT_FAILURE);
    }

    if (!existed) {
        out << "algo,size,asign,comp,copy,swap,time_avg_us\n";
    }

    return out;
}

/**
 * @brief Writes a single row of benchmark results to a CSV file.
 *
 * @param out Output file stream.
 * @param algo Name of the sorting algorithm.
 * @param size Size of the input dataset.
 * @param asign Number of assignment operations.
 * @param comp Number of comparison operations.
 * @param copy Number of copy operations.
 * @param swap Number of swap operations.
 * @param time_avg_us Average execution time in microseconds.
 */
void csv_write_row(std::ofstream &out,
    const char *algo,
    int size,
    std::size_t asign,
    std::size_t comp,
    std::size_t copy,
    std::size_t swap,
    std::size_t time_avg_us) {
    out << algo << ","
        << size << ","
        << asign << ","
        << comp << ","
        << copy << ","
        << swap << ","
        << time_avg_us << "\n";
}

#endif // CSV_UTILS
