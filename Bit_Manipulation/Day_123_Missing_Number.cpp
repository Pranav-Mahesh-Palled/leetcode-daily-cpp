/**
 * ============================================================================
 * Problem Name : Missing Number
 * Day Number   : Day 123
 * Topic        : Bit_Manipulation
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(N) — Single sequential pass over contiguous memory.
 *   - Space Complexity : O(1) auxiliary space — Zero heap or stack container allocations.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - Overflow-Free Bitwise Reduction: XORing all indices [0, n] with all
 *     values in nums cancels every present number via x ^ x = 0, eliminating
 *     the signed overflow risk of Gauss's summation formula.
 *   - Auto-Vectorization Friendly: Associativity and commutativity of XOR let
 *     modern compilers SIMD-vectorize the loop across contiguous cache lines.
 *   - Const Correctness: const std::vector<int>& prevents accidental mutation.
 * ============================================================================
 */
#include <vector>
#include <iostream>

class Solution {
public:
    int missingNumber(const std::vector<int>& nums) {
        // Fast I/O optimization
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);

        const int n = static_cast<int>(nums.size());
        int missing = n;

        for (int i = 0; i < n; ++i) {
            missing ^= i ^ nums[i];
        }

        return missing;
    }
};
