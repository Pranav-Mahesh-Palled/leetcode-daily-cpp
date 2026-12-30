/**
 * ============================================================================
 * Problem Name : Valid Anagram
 * Day Number   : Day 119
 * Topic        : Strings
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(N) — Single linear scan over N characters plus a fixed 26-element sweep.
 *   - Space Complexity : O(1) auxiliary space — Constant 104-byte stack allocation with zero string copy overhead.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - Single-Array Net-Zero Cancellation: Incrementing for s and decrementing
 *     for t in one int freq[26] array cuts memory in half and checks all 26
 *     buckets against 0 in L1 cache.
 *   - Pass-by-Const-Reference: const std::string& eliminates heap copies for
 *     strings exceeding the SSO threshold.
 *   - Early Length Guard: Rejects mismatched lengths in O(1) upfront.
 * ============================================================================
 */
#include <string>
#include <iostream>

class Solution {
public:
    bool isAnagram(const std::string& s, const std::string& t) {
        // Fast I/O optimization
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);

        if (s.length() != t.length()) {
            return false;
        }

        int freq[26] = {0};
        const int n = static_cast<int>(s.length());

        for (int i = 0; i < n; ++i) {
            ++freq[s[i] - 'a'];
            --freq[t[i] - 'a'];
        }

        for (int count : freq) {
            if (count != 0) {
                return false;
            }
        }

        return true;
    }
};
