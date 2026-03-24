/*
 * File: OpCounter.hpp
 * Description:
 *   Header file defining an instrumented wrapper type used to count
 *   elementary operations performed by sorting algorithms.
 *
 *   This class stores a value and tracks operations such as comparisons,
 *   assignments, copies, and swaps through static counters.
 *
 * Features:
 *   - Value wrapper for sortable data
 *   - Counting of comparisons
 *   - Counting of copy construction and copy assignment
 *   - Counting of swaps
 *   - Global counter reset utility
 *
 * Purpose:
 *   - Measure algorithmic cost empirically
 *   - Compare sorting implementations beyond execution time alone
 *
 * Notes:
 *   - Counter values are shared across all instances
 *   - Designed to be usable with custom sorting algorithms and STL algorithms
 *   - Uses std::size_t counters according to the report design choices
 */

#ifndef OP_COUNTER
#define OP_COUNTER

#include <algorithm>
#include <cstddef>

 /**
  * @brief Instrumented wrapper used to count elementary operations on values.
  *
  * @tparam T Underlying value type.
  */
template <typename T>
class OpCounter {
private:

    T value;
    inline static std::size_t swap_count = 0;
    inline static std::size_t copy_count = 0;
    inline static std::size_t assign_count = 0;
    inline static std::size_t compare_count = 0;

public:
    /**
     * @brief Constructs a counter object with a default-initialized value.
     */
    OpCounter() : value(T{}) {}

    /**
     * @brief Constructs a counter object from a given value.
     *
     * @param val Initial value to wrap.
     */
    OpCounter(T val) : value(val) {}

    /**
     * @brief Copy-constructs an OpCounter and increments the copy counter.
     *
     * @param other Source object to copy.
     */
    OpCounter(const OpCounter &other) : value(other.value) { ++copy_count; }

    /**
     * @brief Returns the total number of swap operations.
     *
     * @return Number of recorded swaps.
     */
    static std::size_t get_swap_count() { return swap_count; }

    /**
     * @brief Returns the total number of copy constructions.
     *
     * @return Number of recorded copies.
     */
    static std::size_t get_copy_count() { return copy_count; }

    /**
     * @brief Returns the total number of copy assignments.
     *
     * @return Number of recorded assignments.
     */
    static std::size_t get_assign_count() { return assign_count; }

    /**
     * @brief Returns the total number of comparisons.
     *
     * @return Number of recorded comparisons.
     */
    static std::size_t get_compare_count() { return compare_count; }

    /**
     * @brief Resets all operation counters to zero.
     *
     * This function clears the global counters shared by all OpCounter<T>
     * instances of the same type.
     */
    static void reset_counters() {
        swap_count = copy_count = assign_count = compare_count = 0;
    }

    /**
     * @brief Swaps the wrapped values of two OpCounter objects.
     *
     * This function increments the swap counter once.
     *
     * @param other Object to swap with.
     */
    void swap(OpCounter &other) noexcept(std::is_nothrow_swappable_v<T>) {
        using std::swap;
        std::swap(value, other.value);
        ++swap_count;
    }

    /**
     * @brief Non-member swap overload forwarding to the member swap function.
     *
     * @param lhs Left-hand object.
     * @param rhs Right-hand object.
     */
    friend void swap(OpCounter &lhs, OpCounter &rhs) noexcept(noexcept(lhs.swap(rhs))) {
        lhs.swap(rhs);
    }

    /**
     * @brief Assigns the wrapped value from another OpCounter.
     *
     * This function increments the assignment counter once.
     *
     * @param rhs Right-hand operand.
     * @return Reference to the current object.
     */
    OpCounter &operator=(const OpCounter &rhs) {
        value = rhs.value;
        ++assign_count;
        return *this;
    }

    /**
     * @brief Compares two OpCounter objects using the less-than relation.
     *
     * This function increments the comparison counter once.
     *
     * @param rhs Right-hand operand.
     * @return True if the wrapped value is less than rhs.
     */
    bool operator<(const OpCounter &rhs) const {
        ++compare_count;
        return value < rhs.value;
    }

    /**
     * @brief Compares two OpCounter objects for equality.
     *
     * This function increments the comparison counter once.
     *
     * @param rhs Right-hand operand.
     * @return True if both wrapped values are equal.
     */
    bool operator==(const OpCounter &rhs) const {
        ++compare_count;
        return value == rhs.value;
    }

    /**
     * @brief Compares two OpCounter objects using the greater-than relation.
     *
     * @param rhs Right-hand operand.
     * @return True if the wrapped value is greater than rhs.
     */
    bool operator>(const OpCounter &rhs) const { return rhs < *this; }

    /**
     * @brief Compares two OpCounter objects using the less-than-or-equal relation.
     *
     * @param rhs Right-hand operand.
     * @return True if the wrapped value is less than or equal to rhs.
     */
    bool operator<=(const OpCounter &rhs) const { return !(rhs < *this); }

    /**
     * @brief Compares two OpCounter objects using the greater-than-or-equal relation.
     *
     * @param rhs Right-hand operand.
     * @return True if the wrapped value is greater than or equal to rhs.
     */
    bool operator>=(const OpCounter &rhs) const { return !(*this < rhs); }

    /**
     * @brief Compares two OpCounter objects for inequality.
     *
     * @param rhs Right-hand operand.
     * @return True if the wrapped values are different.
     */
    bool operator!=(const OpCounter &rhs) const { return !(*this == rhs); }

    /**
     * @brief Prefix increment of the wrapped value.
     *
     * @return Reference to the current object after increment.
     */
    OpCounter &operator++() noexcept { ++value; return *this; }
};

#endif // OP_COUNTER
