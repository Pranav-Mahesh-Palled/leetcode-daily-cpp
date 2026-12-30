/**
 * ============================================================================
 * Problem Name : Happy Number
 * Day Number   : Day 105
 * Topic        : Math
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(log n) — Bounded by O(1) operations once n < 243.
 *   - Space Complexity : O(1) auxiliary space — Strict constant memory footprint.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - Deterministic Base-10 Cycle (n = 4): Every non-happy number in base-10
 *     arithmetic enters the single fixed cycle containing 4, reducing loop
 *     evaluations to a single getNext() call per step (0ms, Beats 100.00%).
 *   - Arithmetic Convergence: For any 32-bit signed integer, the first step
 *     drops the value to at most 810, and rapidly below 243 in 1-2 iterations.
 *   - Key Takeaway: While std::unordered_set solves cycle detection in
 *     O(log n) time and Floyd's Tortoise and Hare achieves O(1) space
 *     generally, terminating at n == 4 provides a direct O(1)-space exit for
 *     base-10 digit square sums.
 * ============================================================================
 */
#include <iostream>

class Solution {
private:
    inline int getNext(int n) {
        int totalSum = 0;
        while (n > 0) {
            const int digit = n % 10;
            totalSum += digit * digit;
            n /= 10;
        }
        return totalSum;
    }

public:
    bool isHappy(int n) {
        // Fast I/O optimization
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);

        // Every non-happy number in base-10 enters the cycle containing 4
        while (n != 1 && n != 4) {
            n = getNext(n);
        }

        return n == 1;
    }
};
