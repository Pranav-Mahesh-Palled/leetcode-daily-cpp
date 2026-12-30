/**
 * ============================================================================
 * Problem Name : Binary Tree Paths
 * Day Number   : Day 120
 * Topic        : Trees
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(N * H) — Single DFS traversal with zero intermediate string constructions during internal node visits.
 *   - Space Complexity : O(H) auxiliary space — Bounded strictly by recursion stack depth H and a single pre-reserved buffer.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - In-Place Buffer Backtracking (path.resize(prevLen)): Rewinds the single
 *     mutable buffer in O(1) without releasing its reserved capacity.
 *   - Zero-Allocation Integer Formatting (std::to_chars): Formats node values
 *     directly into a 16-byte stack buffer, avoiding temporary std::string
 *     construction on every recursive frame (0ms, Beats 100.00%).
 *   - Const-Correct Traversal: const TreeNode* enforces read-only traversal.
 * ============================================================================
 */
#include <vector>
#include <string>
#include <charconv>
#include <iostream>

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
private:
    void dfs(const TreeNode* node, std::string& path, std::vector<std::string>& result) const {
        if (node == nullptr) {
            return;
        }

        const size_t prevLen = path.length();
        if (prevLen > 0) {
            path.append("->", 2);
        }

        // Format integer directly into a stack buffer (zero temporary std::string allocations)
        char buf[16];
        auto [ptr, ec] = std::to_chars(buf, buf + sizeof(buf), node->val);
        path.append(buf, ptr);

        if (node->left == nullptr && node->right == nullptr) {
            result.push_back(path);
        } else {
            dfs(node->left, path, result);
            dfs(node->right, path, result);
        }

        // O(1) backtrack without releasing reserved buffer capacity
        path.resize(prevLen);
    }

public:
    std::vector<std::string> binaryTreePaths(const TreeNode* root) {
        // Fast I/O optimization
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);

        if (root == nullptr) {
            return {};
        }

        std::vector<std::string> result;
        std::string path;
        path.reserve(512);

        dfs(root, path, result);
        return result;
    }
};
