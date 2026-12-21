/*
  Pattern 12: Fast & Slow Pointers
  (Floyd's cycle detection (tortoise and hare))

  Use it when : A cycle, the middle node, or a sequence that may loop.
  Idea        : One pointer moves 1 step, the other 2. If they meet, there is a cycle.
  Watch out   : Null checks on fast and fast.next.

  Practice:
    141. Linked List Cycle (Easy)  https://leetcode.com/problems/linked-list-cycle/
    142. Linked List Cycle II (Medium)  https://leetcode.com/problems/linked-list-cycle-ii/
    287. Find the Duplicate Number (Medium)  https://leetcode.com/problems/find-the-duplicate-number/
*/

#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(NULL) {}
};

// 1) is there a cycle? slow moves 1 step, fast moves 2. If they meet, there is a cycle.
bool hasCycle(ListNode* head) {
    ListNode *slow = head, *fast = head;
    while (fast != NULL && fast->next != NULL) {   // always check both before fast->next->next
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return true;
    }
    return false;
}

// 2) where does the cycle start?
// after they meet, put one pointer back at head and move both 1 step. They meet at the start.
ListNode* cycleStart(ListNode* head) {
    ListNode *slow = head, *fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            slow = head;
            while (slow != fast) { slow = slow->next; fast = fast->next; }
            return slow;
        }
    }
    return NULL;
}

// 3) middle of the list (for even length this gives the second middle)
ListNode* middle(ListNode* head) {
    ListNode *slow = head, *fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

int main() {
    ListNode* a = new ListNode(1);
    a->next = new ListNode(2);
    a->next->next = new ListNode(3);
    a->next->next->next = new ListNode(4);
    cout << middle(a)->val << "\n";               // 3
    a->next->next->next->next = a->next;          // make a cycle back to node 2
    cout << hasCycle(a) << " " << cycleStart(a)->val << "\n"; // 1 2
}
