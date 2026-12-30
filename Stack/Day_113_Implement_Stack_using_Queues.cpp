/**
 * ============================================================================
 * Problem Name : Implement Stack using Queues
 * Day Number   : Day 113
 * Topic        : Stack
 * ----------------------------------------------------------------------------
 * Complexity Analysis:
 *   - Time Complexity  : O(N) for push(), O(1) for pop(), top(), and empty().
 *   - Space Complexity : O(1) auxiliary space beyond the O(N) elements stored in q.
 * ----------------------------------------------------------------------------
 * Key Refactoring Notes & Insights (Gemini):
 *   - Single-Queue In-Place Rotation: Cycling the preceding sz - 1 elements
 *     behind each newly pushed element keeps the LIFO top at q.front() using
 *     only one queue.
 *   - Push-Heavy vs. Pop-Heavy Trade-Off: Front-loading rotation into push()
 *     keeps repeated top() and pop() calls strictly O(1).
 *   - Const-Qualified Observer Methods: Marking top() and empty() const allows
 *     querying MyStack instances via const references.
 * ============================================================================
 */
#include <queue>
#include <iostream>

class MyStack {
private:
    std::queue<int> q;

public:
    MyStack() {
        // Fast I/O optimization
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);
    }

    void push(int x) {
        q.push(x);
        const int sz = static_cast<int>(q.size());

        // Rotate all preceding elements behind the newly inserted element
        for (int i = 0; i < sz - 1; ++i) {
            q.push(q.front());
            q.pop();
        }
    }

    int pop() {
        const int val = q.front();
        q.pop();
        return val;
    }

    int top() const {
        return q.front();
    }

    bool empty() const {
        return q.empty();
    }
};
