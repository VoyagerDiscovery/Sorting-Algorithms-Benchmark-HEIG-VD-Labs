#include "sortingFramework.hpp"
#include "sortAlgorithms.hpp"

int main() {
    Algo algos[] = {
        {"bubble",    &bubble_sort<It>},
        {"insertion", &insertion_sort<It>},
        {"selection", &selection_sort<It>}
    };

    run_all(algos, 3, PRINT_TIME);
    return EXIT_SUCCESS;
}
