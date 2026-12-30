/**
 * ============================================================================
 * Problem Name : Add Digits
 * Day Number   : Day 121
 * Topic        : Math
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(1) — Single constant-time modulo reduction.
 *   - Space Complexity : O(1) auxiliary space — Strict constant memory footprint.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - Closed-Form Digital Root Formula: Because 10^k === 1 (mod 9), summing
 *     base-10 digits preserves the remainder mod 9; shifting by -1 via
 *     1 + (num - 1) % 9 maps multiples of 9 cleanly to 9 without extra branching.
 *   - Zero-Input Guard: Returning 0 when num == 0 avoids (0 - 1) % 9 yielding
 *     -1 under C++ truncated division semantics.
 * ============================================================================
 */
#include <iostream>

class Solution {
public:
    int addDigits(int num) {
        // Fast I/O optimization
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);

        // Digital root in base 10: dr(0) = 0; dr(n) = 1 + ((n - 1) mod 9) for n > 0
        return num == 0 ? 0 : 1 + (num - 1) % 9;
    }
};
