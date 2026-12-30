/**
 * ============================================================================
 * Problem Name : Remove Linked List Elements
 * Day Number   : Day 106
 * Topic        : Linked_List
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(N) — Single pass traversal across N list nodes.
 *   - Space Complexity : O(1) auxiliary space — Strict constant extra memory footprint.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - Stack-Allocated Sentinel (ListNode dummy(0, head)): Eliminates heap
 *     allocation overhead for the sentinel while unifying head and middle-node
 *     deletions.
 *   - Proper Pointer Freeze on Deletion: Advance curr only in the else branch
 *     so consecutive matching nodes are re-evaluated cleanly.
 *   - Explicit Memory Management (delete temp): Frees unlinked heap nodes to
 *     ensure zero memory leaks in production C++.
 * ============================================================================
 */
#include <iostream>

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* removeElements(ListNode* head, int val) {
        // Fast I/O optimization
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);

        // Stack-allocated sentinel dummy node
        ListNode dummy(0, head);
        ListNode* curr = &dummy;

        while (curr->next != nullptr) {
            if (curr->next->val == val) {
                ListNode* temp = curr->next;
                curr->next = curr->next->next; // Bypass target node
                delete temp;                   // Free unlinked heap memory
            } else {
                curr = curr->next;             // Advance pointer only when no deletion occurs
            }
        }

        return dummy.next;
    }
};
