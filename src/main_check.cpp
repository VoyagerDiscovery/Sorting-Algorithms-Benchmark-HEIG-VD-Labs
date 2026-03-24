#include "sortingFramework.hpp"
#include "sortAlgorithms.hpp"

int main() {
    Algo algos[] = {
        {"bubble",    &bubble_sort<It>},
        {"insertion", &insertion_sort<It>},
        {"selection", &selection_sort<It>}
    };

    run_all(algos, 3, CHECK_SORTED);
    return EXIT_SUCCESS;
}
