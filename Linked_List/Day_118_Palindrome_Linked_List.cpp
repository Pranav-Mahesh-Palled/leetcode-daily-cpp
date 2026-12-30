/**
 * ============================================================================
 * Problem Name : Palindrome Linked List
 * Day Number   : Day 118
 * Topic        : Linked_List
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(N) — Single-pass midpoint discovery, reversal, comparison, and restoration.
 *   - Space Complexity : O(1) auxiliary space — Strict constant memory footprint.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - Unified Even/Odd Midpoint Condition: Stopping at fast->next &&
 *     fast->next->next isolates the second half cleanly for both even and odd
 *     list lengths without parity branching.
 *   - Non-Destructive List Restoration: Re-reversing secondHalfHead and
 *     reattaching to slow->next leaves the caller's list intact.
 *   - Read-Only Comparison Pointers: const ListNode* enforces immutability
 *     during value comparison.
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
private:
    inline ListNode* reverseList(ListNode* head) {
        ListNode* prev = nullptr;
        ListNode* curr = head;

        while (curr != nullptr) {
            ListNode* nextNode = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nextNode;
        }

        return prev;
    }

public:
    bool isPalindrome(ListNode* head) {
        // Fast I/O optimization
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);

        if (head == nullptr || head->next == nullptr) {
            return true;
        }

        // Step 1: Locate the end of the first half
        ListNode* slow = head;
        ListNode* fast = head;
        while (fast->next != nullptr && fast->next->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }

        // Step 2: Reverse the second half in-place
        ListNode* secondHalfHead = reverseList(slow->next);

        // Step 3: Compare the first half and reversed second half
        const ListNode* p1 = head;
        const ListNode* p2 = secondHalfHead;
        bool isPalin = true;

        while (p2 != nullptr) {
            if (p1->val != p2->val) {
                isPalin = false;
                break;
            }
            p1 = p1->next;
            p2 = p2->next;
        }

        // Step 4: Restore the original list structure before returning
        slow->next = reverseList(secondHalfHead);

        return isPalin;
    }
};
