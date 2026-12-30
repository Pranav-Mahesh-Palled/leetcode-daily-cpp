/**
 * ============================================================================
 * Problem Name : Summary Ranges
 * Day Number   : Day 115
 * Topic        : Intervals
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(N) — Single linear scan across all N sorted integers.
 *   - Space Complexity : O(1) auxiliary space — Constant extra memory footprint beyond the output container.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - Overflow-Safe Comparison: Checking nums[i + 1] - 1 == nums[i] (safe
 *     since nums[i + 1] > nums[i] >= INT_MIN) avoids signed 32-bit overflow.
 *   - Single-Pass Linear Progression: Index i advances monotonically across
 *     both loops, visiting every element strictly once.
 *   - Const Correctness & Move Semantics: const std::vector<int>& prevents
 *     mutation and std::move(range) eliminates redundant string copies.
 * ============================================================================
 */
#include <vector>
#include <string>
#include <iostream>

class Solution {
public:
    std::vector<std::string> summaryRanges(const std::vector<int>& nums) {
        // Fast I/O optimization
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);

        const int n = static_cast<int>(nums.size());
        if (n == 0) {
            return {};
        }

        std::vector<std::string> result;
        result.reserve(n);

        for (int i = 0; i < n; ++i) {
            const int start = nums[i];

            // Advance i to the end of the contiguous sequence
            // Safe from overflow: nums[i + 1] > nums[i] >= INT_MIN, so nums[i + 1] - 1 cannot underflow
            while (i + 1 < n && nums[i + 1] - 1 == nums[i]) {
                ++i;
            }

            if (start == nums[i]) {
                result.push_back(std::to_string(start));
            } else {
                std::string range = std::to_string(start);
                range += "->";
                range += std::to_string(nums[i]);
                result.push_back(std::move(range));
            }
        }

        return result;
    }
};
