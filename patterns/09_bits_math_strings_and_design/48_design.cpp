/*
  Pattern 48: Design
  (Hash map + doubly linked list)

  Use it when : Implement a class with a required time per operation.
  Idea        : List the operations and target complexities, then combine structures to hit each one.
  Watch out   : Writing code before the operations table.

  Practice:
    146. LRU Cache (Medium)  https://leetcode.com/problems/lru-cache/
    380. Insert Delete GetRandom O(1) (Medium)  https://leetcode.com/problems/insert-delete-getrandom-o1/
    460. LFU Cache (Hard)  https://leetcode.com/problems/lfu-cache/
*/

#include <bits/stdc++.h>
using namespace std;

// Design questions: first write down every operation and the time it needs.
// Then pick the data structures that give that. Usually it is a hash map + something.

// 1) LRU Cache: get and put in O(1)
//   list (doubly linked)  -> keeps the order, front = most recently used, back = least recently used
//   map: key -> position in the list, so we can jump to any node in O(1)
class LRUCache {
    int capacity;
    list<pair<int, int>> items;                               // {key, value}
    unordered_map<int, list<pair<int, int>>::iterator> where;
public:
    LRUCache(int cap) { capacity = cap; }

    int get(int key) {
        if (!where.count(key)) return -1;
        items.splice(items.begin(), items, where[key]);       // move this node to the front
        return where[key]->second;
    }

    void put(int key, int value) {
        if (where.count(key)) {
            where[key]->second = value;
            items.splice(items.begin(), items, where[key]);
            return;
        }
        if ((int)items.size() == capacity) {                  // full, remove the least recently used
            where.erase(items.back().first);
            items.pop_back();
        }
        items.push_front({key, value});
        where[key] = items.begin();
    }
};
// In an interview they may ask you to write the doubly linked list yourself (Node with prev and next,
// a dummy head and a dummy tail). The idea is the same.

// 2) Insert, Delete, GetRandom in O(1)
//   vector -> random access for getRandom
//   map: value -> index in the vector
//   delete trick: swap with the last element, then pop_back
class RandomizedSet {
    vector<int> vals;
    unordered_map<int, int> idx;
public:
    bool insert(int val) {
        if (idx.count(val)) return false;
        idx[val] = vals.size();
        vals.push_back(val);
        return true;
    }
    bool remove(int val) {
        if (!idx.count(val)) return false;
        int last = vals.back();
        vals[idx[val]] = last;                // put the last element in the hole
        idx[last] = idx[val];
        vals.pop_back();
        idx.erase(val);
        return true;
    }
    int getRandom() { return vals[rand() % vals.size()]; }
};

int main() {
    LRUCache c(2);
    c.put(1, 1); c.put(2, 2);
    cout << c.get(1) << " ";                  // 1
    c.put(3, 3);                              // removes key 2
    cout << c.get(2) << " " << c.get(3) << "\n"; // -1 3
    RandomizedSet s;
    s.insert(1); s.insert(2); s.remove(1);
    cout << s.getRandom() << "\n";            // 2
}
