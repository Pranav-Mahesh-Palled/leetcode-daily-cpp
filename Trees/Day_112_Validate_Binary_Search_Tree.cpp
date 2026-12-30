/**
 * ============================================================================
 * Problem Name : Validate Binary Search Tree
 * Day Number   : Day 112
 * Topic        : Trees
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(N) — Single top-down traversal visiting each node once.
 *   - Space Complexity : O(H) auxiliary space — Call stack depth bounded by tree height H.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - Pointer-Based Range Bounds: Passing const TreeNode* ancestor pointers
 *     (minNode, maxNode) instead of numeric sentinels eliminates INT_MIN and
 *     INT_MAX overflow edge cases cleanly.
 *   - Strict Inequality Enforcement: Using <= and >= rejects duplicate keys
 *     per the strict BST invariant (left < root < right).
 *   - Const Correctness: Marking pointers and validate() const enforces
 *     read-only tree traversal at compile time.
 * ============================================================================
 */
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
    bool validate(const TreeNode* node, const TreeNode* minNode, const TreeNode* maxNode) const {
        if (node == nullptr) {
            return true;
        }

        // Enforce strict BST bounds inherited from ancestor nodes
        if ((minNode != nullptr && node->val <= minNode->val) ||
            (maxNode != nullptr && node->val >= maxNode->val)) {
            return false;
        }

        // Narrow upper bound for left subtree; narrow lower bound for right subtree
        return validate(node->left, minNode, node) &&
               validate(node->right, node, maxNode);
    }

public:
    bool isValidBST(const TreeNode* root) {
        // Fast I/O optimization
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);

        return validate(root, nullptr, nullptr);
    }
};
