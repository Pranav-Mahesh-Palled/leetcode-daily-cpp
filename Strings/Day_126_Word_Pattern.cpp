/**
 * ============================================================================
 * Problem Name : Word Pattern
 * Day Number   : Day 126
 * Topic        : Strings
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(N + M) — Single linear scan across pattern and s with zero substring copies.
 *   - Space Complexity : O(1) auxiliary space — Bounded by a fixed 26-int array and at most 26 std::string_view entries in wordLastSeen.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - Zero-Copy Tokenization (std::string_view): Slices words directly over
 *     s.data() to eliminate dynamic substring allocations.
 *   - Single-Probe Reference Binding: int& lastWordPos = wordLastSeen[word]
 *     combines lookup and default-zero initialization in one hash probe.
 *   - Pigeonhole Bound & Const Reference: Reserving std::min(n, 26) caps hash
 *     bucket allocations, and const std::string& avoids copying input strings.
 * ============================================================================
 */
#include <string>
#include <string_view>
#include <unordered_map>
#include <algorithm>
#include <iostream>

class Solution {
public:
    bool wordPattern(const std::string& pattern, const std::string& s) {
        // Fast I/O optimization
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);

        const int n = static_cast<int>(pattern.length());
        const int m = static_cast<int>(s.length());

        int charLastSeen[26] = {0};

        // At most 26 unique words can form a valid bijection with lowercase ASCII letters
        std::unordered_map<std::string_view, int> wordLastSeen;
        wordLastSeen.reserve(std::min(n, 26));

        int pos = 0;
        for (int i = 0; i < n; ++i) {
            if (pos >= m) {
                return false; // Fewer words in s than characters in pattern
            }

            const int start = pos;
            while (pos < m && s[pos] != ' ') {
                ++pos;
            }

            // Zero-copy slice directly over s's buffer
            const std::string_view word(s.data() + start, pos - start);
            ++pos; // Advance past the single space delimiter

            const int c = pattern[i] - 'a';
            int& lastWordPos = wordLastSeen[word];

            if (charLastSeen[c] != lastWordPos) {
                return false;
            }

            charLastSeen[c] = i + 1;
            lastWordPos = i + 1;
        }

        // Ensure no extra unconsumed words remain in s
        return pos >= m;
    }
};
