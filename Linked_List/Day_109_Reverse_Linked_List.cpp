/**
 * ============================================================================
 * Problem Name : Reverse Linked List
 * Day Number   : Day 109
 * Topic        : Linked_List
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(N) — Single pass traversal across N nodes.
 *   - Space Complexity : O(1) auxiliary space — Strict constant extra memory footprint.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - Standard 3-Pointer Link Inversion: Caching curr->next in nextNode
 *     before reversing curr->next = prev preserves the remaining list.
 *   - Stack Memory & Heap Safety: Iterative mutation avoids call-stack
 *     overflow risks (unlike recursion) and performs zero heap allocations.
 *   - Clean Sentinel-Free Head Handling: Initializing prev = nullptr turns
 *     the original head into the new tail cleanly.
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
    ListNode* reverseList(ListNode* head) {
        // Fast I/O optimization
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);

        ListNode* prev = nullptr;
        ListNode* curr = head;

        while (curr != nullptr) {
            ListNode* nextNode = curr->next; // Cache next pointer
            curr->next = prev;               // Reverse directional link
            prev = curr;                     // Step prev forward
            curr = nextNode;                 // Step curr forward
        }

        return prev; // New head of the reversed list
    }
};
