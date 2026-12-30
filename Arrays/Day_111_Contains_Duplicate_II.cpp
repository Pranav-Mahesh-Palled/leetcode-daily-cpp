/**
 * ============================================================================
 * Problem Name : Contains Duplicate II
 * Day Number   : Day 111
 * Topic        : Arrays
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(N) — Hardened hash prevents adversarial bucket collisions.
 *   - Space Complexity : O(min(N, k)) auxiliary space — Strictly bounded by window radius k.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - Overflow-Safe Reservation: Casting k to size_t before computing
 *     windowLimit + 1 avoids signed integer overflow UB when k == INT_MAX.
 *   - Bounded Sliding Window Invariant (i > windowLimit): Evicting
 *     nums[i - windowLimit - 1] before inserting keeps strictly the prior k
 *     elements in the window.
 *   - Collision-Hardened CustomHash: splitmix64 bit-mixing defeats libstdc++
 *     identity-hash adversarial test cases.
 * ============================================================================
 */
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <cstdint>
#include <iostream>

class Solution {
private:
    struct CustomHash {
        static uint64_t splitmix64(uint64_t x) {
            x += 0x9e3779b97f4a7c15;
            x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
            x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
            return x ^ (x >> 31);
        }

        size_t operator()(uint64_t x) const {
            static const uint64_t FIXED_RANDOM = 0x517cc1b727220a95;
            return splitmix64(x + FIXED_RANDOM);
        }
    };

public:
    bool containsNearbyDuplicate(const std::vector<int>& nums, int k) {
        // Fast I/O optimization
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);

        if (k <= 0) {
            return false;
        }

        const size_t n = nums.size();
        const size_t windowLimit = static_cast<size_t>(k);

        std::unordered_set<int, CustomHash> window;
        window.reserve(std::min(n, windowLimit + 1));

        for (size_t i = 0; i < n; ++i) {
            if (i > windowLimit) {
                window.erase(nums[i - windowLimit - 1]);
            }
            if (!window.insert(nums[i]).second) {
                return true;
            }
        }

        return false;
    }
};
