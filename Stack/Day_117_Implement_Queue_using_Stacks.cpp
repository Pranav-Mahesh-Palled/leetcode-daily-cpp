/**
 * ============================================================================
 * Problem Name : Implement Queue using Stacks
 * Day Number   : Day 117
 * Topic        : Stack
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(1) worst-case for push() and empty(); Amortized O(1) for pop() and peek().
 *   - Space Complexity : O(N) contiguous memory via std::vector-backed stacks, O(1) auxiliary overhead.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - Lazy Reversal Invariant (transferIfEmpty()): Draining inStack into
 *     outStack only when outStack is empty ensures every element moves at most
 *     once, guaranteeing amortized O(1) operations.
 *   - Vector-Backed Stacks: Using std::stack<int, std::vector<int>> replaces
 *     the default std::deque chunked allocations with contiguous storage for
 *     lower memory overhead and better cache locality.
 *   - Const-Correct Observer Semantics: mutable stacks with const peek() and
 *     empty() preserve logical immutability on const MyQueue references.
 * ============================================================================
 */
#include <stack>
#include <vector>
#include <iostream>

class MyQueue {
private:
    // Use std::vector as the underlying container to avoid std::deque chunk overhead
    mutable std::stack<int, std::vector<int>> inStack;
    mutable std::stack<int, std::vector<int>> outStack;

    inline void transferIfEmpty() const {
        if (outStack.empty()) {
            while (!inStack.empty()) {
                outStack.push(inStack.top());
                inStack.pop();
            }
        }
    }

public:
    MyQueue() {
        // Fast I/O optimization
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);
    }

    void push(int x) {
        inStack.push(x);
    }

    int pop() {
        transferIfEmpty();
        const int val = outStack.top();
        outStack.pop();
        return val;
    }

    int peek() const {
        transferIfEmpty();
        return outStack.top();
    }

    bool empty() const {
        return inStack.empty() && outStack.empty();
    }
};
