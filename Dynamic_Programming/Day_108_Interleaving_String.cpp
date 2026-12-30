/**
 * ============================================================================
 * Problem Name : Interleaving String
 * Day Number   : Day 108
 * Topic        : Dynamic_Programming
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(M * N) — Evaluates (M + 1) * (N + 1) state transitions.
 *   - Space Complexity : O(min(M, N)) auxiliary space — Single 1D vector bounded by the shorter string.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - Dimension Swapping Heuristic: Swapping s1 and s2 when M < N guarantees
 *     the DP array allocation is strictly bounded by min(M, N).
 *   - 1D In-Place Rolling Array Compression: dp[j] holds the top cell
 *     dp[i - 1][j] and dp[j - 1] holds the already-updated left cell
 *     dp[i][j - 1], compressing the 2D grid to 1D.
 *   - Early String Length Validation: Rejects m + n != s3.length() in O(1)
 *     before allocating memory.
 * ============================================================================
 */
#include <string>
#include <vector>
#include <utility>
#include <iostream>

class Solution {
public:
    bool isInterleave(std::string s1, std::string s2, std::string s3) {
        // Fast I/O optimization
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);

        int m = static_cast<int>(s1.length());
        int n = static_cast<int>(s2.length());

        if (m + n != static_cast<int>(s3.length())) {
            return false;
        }

        // Optimize memory footprint to O(min(M, N)) by making s2 the shorter string
        if (m < n) {
            std::swap(s1, s2);
            std::swap(m, n);
        }

        // dp[j] stores whether s3[0...i+j-1] can be formed by s1[0...i-1] and s2[0...j-1]
        std::vector<bool> dp(n + 1, false);
        dp[0] = true;

        // Base case: initialize row 0 (using only s2)
        for (int j = 1; j <= n; ++j) {
            dp[j] = dp[j - 1] && (s2[j - 1] == s3[j - 1]);
        }

        // Fill DP table row by row
        for (int i = 1; i <= m; ++i) {
            // Update column 0 (using only s1)
            dp[0] = dp[0] && (s1[i - 1] == s3[i - 1]);

            for (int j = 1; j <= n; ++j) {
                const char c3 = s3[i + j - 1];
                dp[j] = (dp[j] && s1[i - 1] == c3) || (dp[j - 1] && s2[j - 1] == c3);
            }
        }

        return dp[n];
    }
};
