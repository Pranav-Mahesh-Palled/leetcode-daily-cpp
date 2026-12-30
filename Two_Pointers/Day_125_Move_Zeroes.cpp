/**
 * ============================================================================
 * Problem Name : Move Zeroes
 * Day Number   : Day 125
 * Topic        : Two_Pointers
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(N) — Single sequential scan with minimal memory store instructions.
 *   - Space Complexity : O(1) auxiliary space — Zero dynamic memory allocations.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - Zero-Redundant-Write Guard (if (readIdx != writeIdx)): Skips self-writes
 *     when leading elements are already non-zero.
 *   - 2-Write Swap Optimization: Since nums[writeIdx] is guaranteed to be 0
 *     whenever readIdx > writeIdx, direct assignment plus zeroing replaces a
 *     3-step std::swap (cutting writes on sparse non-zeros to 2K).
 * ============================================================================
 */
#include <vector>
#include <iostream>

class Solution {
public:
    void moveZeroes(std::vector<int>& nums) {
        // Fast I/O optimization
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);

        int writeIdx = 0;
        const int n = static_cast<int>(nums.size());

        for (int readIdx = 0; readIdx < n; ++readIdx) {
            if (nums[readIdx] != 0) {
                if (readIdx != writeIdx) {
                    nums[writeIdx] = nums[readIdx];
                    nums[readIdx] = 0;
                }
                ++writeIdx;
            }
        }
    }
};
