/*
  Pattern 13: Linked List Reversal
  (In-place reversal , Dummy node)

  Use it when : Reverse, reorder or relink nodes: the whole list or in groups.
  Idea        : Save next before you rewire. Use a dummy head when the head may change.
  Watch out   : Losing the rest of the list. Test with 0, 1 and 2 nodes.

  Practice:
    206. Reverse Linked List (Easy)  https://leetcode.com/problems/reverse-linked-list/
    143. Reorder List (Medium)  https://leetcode.com/problems/reorder-list/
    25. Reverse Nodes in k-Group (Hard)  https://leetcode.com/problems/reverse-nodes-in-k-group/
*/

#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(NULL) {}
};

// 1) reverse the whole list with 3 pointers: prev, cur, nxt
ListNode* reverseList(ListNode* head) {
    ListNode *prev = NULL, *cur = head;
    while (cur != NULL) {
        ListNode* nxt = cur->next;            // save next first, otherwise we lose the rest
        cur->next = prev;
        prev = cur;
        cur = nxt;
    }
    return prev;                              // prev is the new head
}

// 2) dummy node: use it whenever the head itself can change (delete, merge, insert)
ListNode* removeValue(ListNode* head, int val) {
    ListNode dummy(0);
    dummy.next = head;
    ListNode* cur = &dummy;
    while (cur->next != NULL) {
        if (cur->next->val == val) cur->next = cur->next->next;
        else cur = cur->next;
    }
    return dummy.next;
}

// 3) reverse in groups of k (the last group stays if it has less than k nodes)
ListNode* reverseKGroup(ListNode* head, int k) {
    ListNode* check = head;
    for (int i = 0; i < k; i++) {             // are there k nodes left?
        if (check == NULL) return head;
        check = check->next;
    }
    ListNode *prev = NULL, *cur = head;
    for (int i = 0; i < k; i++) {             // reverse these k nodes
        ListNode* nxt = cur->next;
        cur->next = prev;
        prev = cur;
        cur = nxt;
    }
    head->next = reverseKGroup(cur, k);       // old head is now the tail of this group
    return prev;
}

void print(ListNode* h) { while (h) { cout << h->val << " "; h = h->next; } cout << "\n"; }

int main() {
    ListNode* h = NULL;
    for (int i = 5; i >= 1; i--) { ListNode* n = new ListNode(i); n->next = h; h = n; }
    h = reverseList(h);        print(h);      // 5 4 3 2 1
    h = reverseKGroup(h, 2);   print(h);      // 4 5 2 3 1
    h = removeValue(h, 4);     print(h);      // 5 2 3 1
}
