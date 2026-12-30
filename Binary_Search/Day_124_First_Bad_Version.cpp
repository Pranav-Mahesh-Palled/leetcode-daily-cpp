/**
 * ============================================================================
 * Problem Name : First Bad Version
 * Day Number   : Day 124
 * Topic        : Binary_Search
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(log N) — Strictly ceil(log2(N)) predicate evaluations.
 *   - Space Complexity : O(1) auxiliary space — Constant register footprint.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - Overflow-Safe Midpoint (std::midpoint): Uses C++20 std::midpoint from
 *     <numeric> to compute the round-down midpoint without signed 32-bit
 *     overflow when n approaches INT_MAX.
 *   - Lower-Bound Template (while (left < right)): Setting right = mid on true
 *     and left = mid + 1 on false converges cleanly to the first bad version
 *     with zero off-by-one infinite loops.
 * ============================================================================
 */
#include <numeric>
#include <iostream>

// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {
public:
    int firstBadVersion(int n) {
        // Fast I/O optimization
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);

        int left = 1;
        int right = n;

        while (left < right) {
            // C++20 std::midpoint avoids signed overflow (equivalent to left + (right - left) / 2)
            const int mid = std::midpoint(left, right);

            if (isBadVersion(mid)) {
                right = mid;     // mid could be the first bad version
            } else {
                left = mid + 1;  // first bad version must be strictly after mid
            }
        }

        return left;
    }
};
