/*
  Pattern 27: Trie
  (Prefix tree)

  Use it when : Many prefix lookups, or a dictionary of words.
  Idea        : Share prefixes along a path. Mark where each word ends.
  Watch out   : Memory. A hash set is enough if you never query prefixes.

  Practice:
    208. Implement Trie (Prefix Tree) (Medium)  https://leetcode.com/problems/implement-trie-prefix-tree/
    211. Design Add and Search Words Data Structure (Medium)  https://leetcode.com/problems/design-add-and-search-words-data-structure/
    212. Word Search II (Hard)  https://leetcode.com/problems/word-search-ii/
*/

#include <bits/stdc++.h>
using namespace std;

// Trie = tree of characters. Words with the same prefix share the same path.
// insert / search / startsWith are all O(length of word).
struct TrieNode {
    TrieNode* child[26];
    bool isEnd;                               // does a word end at this node?
    TrieNode() {
        isEnd = false;
        for (int i = 0; i < 26; i++) child[i] = NULL;
    }
};

class Trie {
    TrieNode* root;
public:
    Trie() { root = new TrieNode(); }

    void insert(string word) {
        TrieNode* cur = root;
        for (char c : word) {
            int i = c - 'a';
            if (cur->child[i] == NULL) cur->child[i] = new TrieNode();
            cur = cur->child[i];
        }
        cur->isEnd = true;
    }

    bool search(string word) {                // the full word must be present
        TrieNode* cur = root;
        for (char c : word) {
            cur = cur->child[c - 'a'];
            if (cur == NULL) return false;
        }
        return cur->isEnd;
    }

    bool startsWith(string prefix) {          // same as search, but we don't check isEnd
        TrieNode* cur = root;
        for (char c : prefix) {
            cur = cur->child[c - 'a'];
            if (cur == NULL) return false;
        }
        return true;
    }
};
// if characters are not only a-z, use unordered_map<char, TrieNode*> child instead of the array

int main() {
    Trie t;
    t.insert("apple");
    cout << t.search("apple") << " " << t.search("app") << " " << t.startsWith("app") << "\n"; // 1 0 1
    t.insert("app");
    cout << t.search("app") << "\n";          // 1
}
