#include "sortingFramework.hpp"
#include "sortAlgorithms.hpp"
#include <algorithm>

int main() {
    Algo algos[] = {
        {"bubble",        &bubble_sort<It>},
        {"insertion",     &insertion_sort<It>},
        {"selection",     &selection_sort<It>},
        {"std::sort",     &std_sort_wrapper},
        {"std::stable_sort", &std_stable_sort_wrapper}
    };

    run_all(algos, 5, PRINT_COUNTERS);
    return EXIT_SUCCESS;
}
