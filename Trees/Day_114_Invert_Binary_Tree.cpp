/**
 * ============================================================================
 * Problem Name : Invert Binary Tree
 * Day Number   : Day 114
 * Topic        : Trees
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(N) — Visits each of the N nodes once with zero redundant I/O setup overhead.
 *   - Space Complexity : O(H) auxiliary space — Bounded strictly by recursion stack depth H.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - Isolate Fast I/O Outside Recursion: Moving sync_with_stdio/cin.tie out
 *     of the recursive call via a private invertDFS() helper ensures O(1)
 *     entry-point initialization instead of N repeated calls.
 *   - Pointer-Level Swapping: std::swap(node->left, node->right) mirrors
 *     subtrees in-place in O(1) without mutating node payloads.
 * ============================================================================
 */
#include <utility>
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
    void invertDFS(TreeNode* node) {
        if (node == nullptr) {
            return;
        }

        std::swap(node->left, node->right);
        invertDFS(node->left);
        invertDFS(node->right);
    }

public:
    TreeNode* invertTree(TreeNode* root) {
        // Fast I/O optimization (executed once at entry point)
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);

        invertDFS(root);
        return root;
    }
};
