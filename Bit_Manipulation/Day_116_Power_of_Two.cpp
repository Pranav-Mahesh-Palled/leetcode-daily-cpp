/**
 * ============================================================================
 * Problem Name : Power of Two
 * Day Number   : Day 116
 * Topic        : Bit_Manipulation
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(1) — Constant-time single bitwise evaluation.
 *   - Space Complexity : O(1) auxiliary space — Strict constant memory footprint.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - Positivity Guard & Overflow Safety (n > 0): Short-circuiting before
 *     evaluating n - 1 excludes non-positive numbers and prevents signed
 *     underflow UB when n == INT_MIN.
 *   - Single-Bit Property ((n & (n - 1)) == 0): Clears the lowest set bit;
 *     positive powers of two contain exactly one 1 bit, so the result is 0.
 *   - Operator Precedence: Parentheses around (n & (n - 1)) are required
 *     because == binds tighter than bitwise &.
 * ============================================================================
 */
#include <iostream>

class Solution {
public:
    bool isPowerOfTwo(int n) {
        // Fast I/O optimization
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);

        // Positive integers with a single set bit satisfy (n & (n - 1)) == 0
        return n > 0 && (n & (n - 1)) == 0;
    }
};
