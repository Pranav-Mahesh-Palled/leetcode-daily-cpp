/**
 * ============================================================================
 * Problem Name : Ugly Number
 * Day Number   : Day 122
 * Topic        : Math
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(log n) — Bounded by at most log5(n) + log3(n) <= 19 integer divisions for 32-bit int.
 *   - Space Complexity : O(1) auxiliary space — Strict constant register usage.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - C++20 Portability (std::countr_zero): Replaces GCC/Clang-specific
 *     __builtin_ctz(n) with standard <bit> std::countr_zero, stripping all
 *     factors of 2 in a single O(1) hardware instruction (TZCNT/BSF).
 *   - UB-Safe Zero Guard (if (n <= 0)): Prevents undefined behavior on 0 and
 *     excludes negative numbers before right-shifting.
 *   - Larger Factor First: Dividing by 5 before 3 shrinks n slightly faster.
 * ============================================================================
 */
#include <bit>
#include <iostream>

class Solution {
public:
    bool isUgly(int n) {
        // Fast I/O optimization
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);

        // Ugly numbers are strictly positive; also guards against countr_zero(0)
        if (n <= 0) {
            return false;
        }

        // Strip all factors of 2 in a single O(1) hardware instruction
        n >>= std::countr_zero(static_cast<unsigned int>(n));

        // Strip remaining factors of 5 and 3
        while (n % 5 == 0) {
            n /= 5;
        }
        while (n % 3 == 0) {
            n /= 3;
        }

        return n == 1;
    }
};
