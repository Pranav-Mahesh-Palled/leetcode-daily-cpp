/**
 * ============================================================================
 * Problem Name : Isomorphic Strings
 * Day Number   : Day 107
 * Topic        : Strings
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(N) — Single pass evaluation over N characters.
 *   - Space Complexity : O(1) auxiliary space — Fixed 512-int stack allocation.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - Dual Last-Seen Position Encoding: Two fixed 256-int stack arrays enforce
 *     a 1-to-1 bijection without dynamic hash map overhead.
 *   - 1-Based Indexing Trick (i + 1): Avoids ambiguity between unvisited
 *     characters (0) and characters first seen at index 0.
 *   - Safe Unsigned Casting & Const Reference Binding: Casting to unsigned
 *     char prevents negative index UB, and const std::string& eliminates copy
 *     allocations on function invocation.
 * ============================================================================
 */
#include <string>
#include <iostream>

class Solution {
public:
    bool isIsomorphic(const std::string& s, const std::string& t) {
        // Fast I/O optimization
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);

        if (s.length() != t.length()) {
            return false;
        }

        int lastSeenS[256] = {0};
        int lastSeenT[256] = {0};

        const int n = static_cast<int>(s.length());

        for (int i = 0; i < n; ++i) {
            const unsigned char charS = static_cast<unsigned char>(s[i]);
            const unsigned char charT = static_cast<unsigned char>(t[i]);

            if (lastSeenS[charS] != lastSeenT[charT]) {
                return false;
            }

            lastSeenS[charS] = i + 1;
            lastSeenT[charT] = i + 1;
        }

        return true;
    }
};
