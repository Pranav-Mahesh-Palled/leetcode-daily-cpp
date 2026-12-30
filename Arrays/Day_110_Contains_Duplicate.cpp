/**
 * ============================================================================
 * Problem Name : Contains Duplicate
 * Day Number   : Day 110
 * Topic        : Arrays
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(N log N) — Dominated by std::sort, followed by a single O(N) linear scan.
 *   - Space Complexity : O(log N) auxiliary stack space — Zero dynamic heap allocations.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - Cache-Optimal In-Place Sorting: Eliminates std::unordered_set's per-node
 *     heap allocation overhead and libstdc++ identity hash collision risk by
 *     leveraging contiguous L1/L2 cache-friendly Introsort.
 *   - Trade-off Note: If the input must remain immutable (const reference),
 *     pair std::unordered_set with a bit-mixing custom hasher to preserve
 *     O(N) expected time without mutating nums.
 * ============================================================================
 */
#include <vector>
#include <algorithm>
#include <iostream>

class Solution {
public:
    bool containsDuplicate(std::vector<int>& nums) {
        // Fast I/O optimization
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);

        // Sort in-place using Introsort (contiguous cache-friendly memory)
        std::sort(nums.begin(), nums.end());

        const int n = static_cast<int>(nums.size());
        for (int i = 1; i < n; ++i) {
            if (nums[i] == nums[i - 1]) {
                return true;
            }
        }

        return false;
    }
};
