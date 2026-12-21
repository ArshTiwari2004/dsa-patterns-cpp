# DSA Patterns in C++

Template code for 50 common DSA patterns, written in C++ with comments.

Most interview questions are built on a small set of patterns. This repo has one file for each pattern with the basic template, the common variations, and three LeetCode questions to practise it on.

The goal is simple: when you are solving a question and you know it is, say, a sliding window, you can open that file and see how the template looks.

## How to use it

1. Pick one pattern. Read the comment at the top of the file: when to use it, the idea, and what to watch out for.
2. Read the code. Every file has a small `main()` so you can run it and see the output.
3. Solve the three practice questions yourself. Try brute force first, then use the template.
4. Come back after a few days and write the template from memory.

Don't try to finish everything at once. One family at a time is enough.

## Running a file

```bash
g++ -std=c++17 patterns/01_arrays_and_strings/03_sliding_window.cpp -o run
./run
```

The expected output is written as a comment next to each line in `main()`.

## A few things to know

- Files use `#include <bits/stdc++.h>` and `using namespace std;`, the same as most people do on LeetCode. This works with g++. If your compiler does not have it, include the headers you need.
- Where a pattern has more than one standard way of writing it, the file has both. For example BFS (level by level with queue size, and with a distance array), topological sort (Kahn and DFS), knapsack (2D and 1D), LIS (O(n^2) and O(n log n)), MST (Kruskal and Prim).
- The practice questions go from easier to harder. All of them are free on LeetCode.
- A pattern is a guess, not a rule. Always check the condition written under "Watch out" before using it.

## Patterns


### Arrays & Strings

| # | Pattern | Practice |
| --- | --- | --- |
| 1 | [Arrays & Hashing](patterns/01_arrays_and_strings/01_arrays_and_hashing.cpp) | [1. Two Sum](https://leetcode.com/problems/two-sum/) · [49. Group Anagrams](https://leetcode.com/problems/group-anagrams/) · [128. Longest Consecutive Sequence](https://leetcode.com/problems/longest-consecutive-sequence/) |
| 2 | [Two Pointers](patterns/01_arrays_and_strings/02_two_pointers.cpp) | [125. Valid Palindrome](https://leetcode.com/problems/valid-palindrome/) · [15. 3Sum](https://leetcode.com/problems/3sum/) · [11. Container With Most Water](https://leetcode.com/problems/container-with-most-water/) |
| 3 | [Sliding Window](patterns/01_arrays_and_strings/03_sliding_window.cpp) | [3. Longest Substring Without Repeating Characters](https://leetcode.com/problems/longest-substring-without-repeating-characters/) · [424. Longest Repeating Character Replacement](https://leetcode.com/problems/longest-repeating-character-replacement/) · [76. Minimum Window Substring](https://leetcode.com/problems/minimum-window-substring/) |
| 4 | [Prefix Sum & Difference Array](patterns/01_arrays_and_strings/04_prefix_sum_and_difference_array.cpp) | [560. Subarray Sum Equals K](https://leetcode.com/problems/subarray-sum-equals-k/) · [238. Product of Array Except Self](https://leetcode.com/problems/product-of-array-except-self/) · [1109. Corporate Flight Bookings](https://leetcode.com/problems/corporate-flight-bookings/) |
| 5 | [Kadane's Algorithm](patterns/01_arrays_and_strings/05_kadanes_algorithm.cpp) | [53. Maximum Subarray](https://leetcode.com/problems/maximum-subarray/) · [152. Maximum Product Subarray](https://leetcode.com/problems/maximum-product-subarray/) · [918. Maximum Sum Circular Subarray](https://leetcode.com/problems/maximum-sum-circular-subarray/) |
| 6 | [Cyclic Sort](patterns/01_arrays_and_strings/06_cyclic_sort.cpp) | [268. Missing Number](https://leetcode.com/problems/missing-number/) · [442. Find All Duplicates in an Array](https://leetcode.com/problems/find-all-duplicates-in-an-array/) · [41. First Missing Positive](https://leetcode.com/problems/first-missing-positive/) |
| 7 | [Sorting & Custom Comparators](patterns/01_arrays_and_strings/07_sorting_and_custom_comparators.cpp) | [75. Sort Colors](https://leetcode.com/problems/sort-colors/) · [179. Largest Number](https://leetcode.com/problems/largest-number/) · [215. Kth Largest Element in an Array](https://leetcode.com/problems/kth-largest-element-in-an-array/) |
| 8 | [Intervals & Line Sweep](patterns/01_arrays_and_strings/08_intervals_and_line_sweep.cpp) | [56. Merge Intervals](https://leetcode.com/problems/merge-intervals/) · [435. Non-overlapping Intervals](https://leetcode.com/problems/non-overlapping-intervals/) · [1094. Car Pooling](https://leetcode.com/problems/car-pooling/) |
| 9 | [Matrix Traversal](patterns/01_arrays_and_strings/09_matrix_traversal.cpp) | [54. Spiral Matrix](https://leetcode.com/problems/spiral-matrix/) · [48. Rotate Image](https://leetcode.com/problems/rotate-image/) · [73. Set Matrix Zeroes](https://leetcode.com/problems/set-matrix-zeroes/) |

### Searching

| # | Pattern | Practice |
| --- | --- | --- |
| 10 | [Binary Search](patterns/02_searching/10_binary_search.cpp) | [704. Binary Search](https://leetcode.com/problems/binary-search/) · [33. Search in Rotated Sorted Array](https://leetcode.com/problems/search-in-rotated-sorted-array/) · [34. Find First and Last Position of Element in Sorted Array](https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/) |
| 11 | [Binary Search on Answer](patterns/02_searching/11_binary_search_on_answer.cpp) | [875. Koko Eating Bananas](https://leetcode.com/problems/koko-eating-bananas/) · [1011. Capacity To Ship Packages Within D Days](https://leetcode.com/problems/capacity-to-ship-packages-within-d-days/) · [410. Split Array Largest Sum](https://leetcode.com/problems/split-array-largest-sum/) |

### Linked Lists

| # | Pattern | Practice |
| --- | --- | --- |
| 12 | [Fast & Slow Pointers](patterns/03_linked_lists/12_fast_and_slow_pointers.cpp) | [141. Linked List Cycle](https://leetcode.com/problems/linked-list-cycle/) · [142. Linked List Cycle II](https://leetcode.com/problems/linked-list-cycle-ii/) · [287. Find the Duplicate Number](https://leetcode.com/problems/find-the-duplicate-number/) |
| 13 | [Linked List Reversal](patterns/03_linked_lists/13_linked_list_reversal.cpp) | [206. Reverse Linked List](https://leetcode.com/problems/reverse-linked-list/) · [143. Reorder List](https://leetcode.com/problems/reorder-list/) · [25. Reverse Nodes in k-Group](https://leetcode.com/problems/reverse-nodes-in-k-group/) |

### Stacks, Queues & Heaps

| # | Pattern | Practice |
| --- | --- | --- |
| 14 | [Stack](patterns/04_stacks_queues_and_heaps/14_stack.cpp) | [20. Valid Parentheses](https://leetcode.com/problems/valid-parentheses/) · [155. Min Stack](https://leetcode.com/problems/min-stack/) · [394. Decode String](https://leetcode.com/problems/decode-string/) |
| 15 | [Monotonic Stack](patterns/04_stacks_queues_and_heaps/15_monotonic_stack.cpp) | [739. Daily Temperatures](https://leetcode.com/problems/daily-temperatures/) · [503. Next Greater Element II](https://leetcode.com/problems/next-greater-element-ii/) · [84. Largest Rectangle in Histogram](https://leetcode.com/problems/largest-rectangle-in-histogram/) |
| 16 | [Queue & Monotonic Deque](patterns/04_stacks_queues_and_heaps/16_queue_and_monotonic_deque.cpp) | [239. Sliding Window Maximum](https://leetcode.com/problems/sliding-window-maximum/) · [1438. Longest Continuous Subarray With Absolute Diff Less Than or Equal to Limit](https://leetcode.com/problems/longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit/) · [862. Shortest Subarray with Sum at Least K](https://leetcode.com/problems/shortest-subarray-with-sum-at-least-k/) |
| 17 | [Heap: Top K & K-way Merge](patterns/04_stacks_queues_and_heaps/17_heap_top_k_and_k_way_merge.cpp) | [347. Top K Frequent Elements](https://leetcode.com/problems/top-k-frequent-elements/) · [973. K Closest Points to Origin](https://leetcode.com/problems/k-closest-points-to-origin/) · [23. Merge k Sorted Lists](https://leetcode.com/problems/merge-k-sorted-lists/) |
| 18 | [Two Heaps](patterns/04_stacks_queues_and_heaps/18_two_heaps.cpp) | [295. Find Median from Data Stream](https://leetcode.com/problems/find-median-from-data-stream/) · [480. Sliding Window Median](https://leetcode.com/problems/sliding-window-median/) · [502. IPO](https://leetcode.com/problems/ipo/) |

### Greedy, Recursion & Backtracking

| # | Pattern | Practice |
| --- | --- | --- |
| 19 | [Greedy](patterns/05_greedy_recursion_and_backtracking/19_greedy.cpp) | [55. Jump Game](https://leetcode.com/problems/jump-game/) · [134. Gas Station](https://leetcode.com/problems/gas-station/) · [763. Partition Labels](https://leetcode.com/problems/partition-labels/) |
| 20 | [Recursion & Divide and Conquer](patterns/05_greedy_recursion_and_backtracking/20_recursion_divide_and_conquer.cpp) | [50. Pow(x, n)](https://leetcode.com/problems/powx-n/) · [148. Sort List](https://leetcode.com/problems/sort-list/) · [241. Different Ways to Add Parentheses](https://leetcode.com/problems/different-ways-to-add-parentheses/) |
| 21 | [Backtracking: Subsets, Permutations, Combinations](patterns/05_greedy_recursion_and_backtracking/21_backtracking_subsets_permutations.cpp) | [78. Subsets](https://leetcode.com/problems/subsets/) · [46. Permutations](https://leetcode.com/problems/permutations/) · [39. Combination Sum](https://leetcode.com/problems/combination-sum/) |
| 22 | [Backtracking: Constraint Search](patterns/05_greedy_recursion_and_backtracking/22_backtracking_with_constraints.cpp) | [79. Word Search](https://leetcode.com/problems/word-search/) · [131. Palindrome Partitioning](https://leetcode.com/problems/palindrome-partitioning/) · [51. N-Queens](https://leetcode.com/problems/n-queens/) |

### Trees

| # | Pattern | Practice |
| --- | --- | --- |
| 23 | [Tree DFS](patterns/06_trees/23_tree_dfs.cpp) | [104. Maximum Depth of Binary Tree](https://leetcode.com/problems/maximum-depth-of-binary-tree/) · [543. Diameter of Binary Tree](https://leetcode.com/problems/diameter-of-binary-tree/) · [124. Binary Tree Maximum Path Sum](https://leetcode.com/problems/binary-tree-maximum-path-sum/) |
| 24 | [Tree BFS](patterns/06_trees/24_tree_bfs.cpp) | [102. Binary Tree Level Order Traversal](https://leetcode.com/problems/binary-tree-level-order-traversal/) · [199. Binary Tree Right Side View](https://leetcode.com/problems/binary-tree-right-side-view/) · [103. Binary Tree Zigzag Level Order Traversal](https://leetcode.com/problems/binary-tree-zigzag-level-order-traversal/) |
| 25 | [Binary Search Tree](patterns/06_trees/25_binary_search_tree.cpp) | [98. Validate Binary Search Tree](https://leetcode.com/problems/validate-binary-search-tree/) · [230. Kth Smallest Element in a BST](https://leetcode.com/problems/kth-smallest-element-in-a-bst/) · [235. Lowest Common Ancestor of a Binary Search Tree](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-search-tree/) |
| 26 | [Tree Construction & LCA](patterns/06_trees/26_tree_construction_and_lca.cpp) | [105. Construct Binary Tree from Preorder and Inorder Traversal](https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/) · [236. Lowest Common Ancestor of a Binary Tree](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree/) · [297. Serialize and Deserialize Binary Tree](https://leetcode.com/problems/serialize-and-deserialize-binary-tree/) |
| 27 | [Trie](patterns/06_trees/27_trie.cpp) | [208. Implement Trie (Prefix Tree)](https://leetcode.com/problems/implement-trie-prefix-tree/) · [211. Design Add and Search Words Data Structure](https://leetcode.com/problems/design-add-and-search-words-data-structure/) · [212. Word Search II](https://leetcode.com/problems/word-search-ii/) |

### Graphs

| # | Pattern | Practice |
| --- | --- | --- |
| 28 | [Graph DFS](patterns/07_graphs/28_graph_dfs.cpp) | [200. Number of Islands](https://leetcode.com/problems/number-of-islands/) · [133. Clone Graph](https://leetcode.com/problems/clone-graph/) · [785. Is Graph Bipartite?](https://leetcode.com/problems/is-graph-bipartite/) |
| 29 | [Graph BFS](patterns/07_graphs/29_graph_bfs.cpp) | [994. Rotting Oranges](https://leetcode.com/problems/rotting-oranges/) · [542. 01 Matrix](https://leetcode.com/problems/01-matrix/) · [127. Word Ladder](https://leetcode.com/problems/word-ladder/) |
| 30 | [Topological Sort](patterns/07_graphs/30_topological_sort.cpp) | [207. Course Schedule](https://leetcode.com/problems/course-schedule/) · [210. Course Schedule II](https://leetcode.com/problems/course-schedule-ii/) · [802. Find Eventual Safe States](https://leetcode.com/problems/find-eventual-safe-states/) |
| 31 | [Union-Find](patterns/07_graphs/31_union_find.cpp) | [547. Number of Provinces](https://leetcode.com/problems/number-of-provinces/) · [684. Redundant Connection](https://leetcode.com/problems/redundant-connection/) · [721. Accounts Merge](https://leetcode.com/problems/accounts-merge/) |
| 32 | [Shortest Path: Dijkstra](patterns/07_graphs/32_dijkstra.cpp) | [743. Network Delay Time](https://leetcode.com/problems/network-delay-time/) · [1631. Path With Minimum Effort](https://leetcode.com/problems/path-with-minimum-effort/) · [1514. Path with Maximum Probability](https://leetcode.com/problems/path-with-maximum-probability/) |
| 33 | [Shortest Path: Beyond Dijkstra](patterns/07_graphs/33_bellman_ford_floyd_warshall_01_bfs.cpp) | [787. Cheapest Flights Within K Stops](https://leetcode.com/problems/cheapest-flights-within-k-stops/) · [1334. Find the City With the Smallest Number of Neighbors at a Threshold Distance](https://leetcode.com/problems/find-the-city-with-the-smallest-number-of-neighbors-at-a-threshold-distance/) · [1368. Minimum Cost to Make at Least One Valid Path in a Grid](https://leetcode.com/problems/minimum-cost-to-make-at-least-one-valid-path-in-a-grid/) |
| 34 | [Minimum Spanning Tree](patterns/07_graphs/34_minimum_spanning_tree.cpp) | [1584. Min Cost to Connect All Points](https://leetcode.com/problems/min-cost-to-connect-all-points/) · [1579. Remove Max Number of Edges to Keep Graph Fully Traversable](https://leetcode.com/problems/remove-max-number-of-edges-to-keep-graph-fully-traversable/) · [1489. Find Critical and Pseudo-Critical Edges in Minimum Spanning Tree](https://leetcode.com/problems/find-critical-and-pseudo-critical-edges-in-minimum-spanning-tree/) |

### Dynamic Programming

| # | Pattern | Practice |
| --- | --- | --- |
| 35 | [1D DP](patterns/08_dynamic_programming/35_1d_dp.cpp) | [70. Climbing Stairs](https://leetcode.com/problems/climbing-stairs/) · [198. House Robber](https://leetcode.com/problems/house-robber/) · [139. Word Break](https://leetcode.com/problems/word-break/) |
| 36 | [Grid DP](patterns/08_dynamic_programming/36_grid_dp.cpp) | [62. Unique Paths](https://leetcode.com/problems/unique-paths/) · [64. Minimum Path Sum](https://leetcode.com/problems/minimum-path-sum/) · [221. Maximal Square](https://leetcode.com/problems/maximal-square/) |
| 37 | [0/1 Knapsack](patterns/08_dynamic_programming/37_01_knapsack.cpp) | [416. Partition Equal Subset Sum](https://leetcode.com/problems/partition-equal-subset-sum/) · [494. Target Sum](https://leetcode.com/problems/target-sum/) · [474. Ones and Zeroes](https://leetcode.com/problems/ones-and-zeroes/) |
| 38 | [Unbounded Knapsack](patterns/08_dynamic_programming/38_unbounded_knapsack.cpp) | [322. Coin Change](https://leetcode.com/problems/coin-change/) · [518. Coin Change II](https://leetcode.com/problems/coin-change-ii/) · [279. Perfect Squares](https://leetcode.com/problems/perfect-squares/) |
| 39 | [Longest Increasing Subsequence](patterns/08_dynamic_programming/39_longest_increasing_subsequence.cpp) | [300. Longest Increasing Subsequence](https://leetcode.com/problems/longest-increasing-subsequence/) · [673. Number of Longest Increasing Subsequence](https://leetcode.com/problems/number-of-longest-increasing-subsequence/) · [354. Russian Doll Envelopes](https://leetcode.com/problems/russian-doll-envelopes/) |
| 40 | [LCS & Two-String DP](patterns/08_dynamic_programming/40_lcs_and_two_string_dp.cpp) | [1143. Longest Common Subsequence](https://leetcode.com/problems/longest-common-subsequence/) · [72. Edit Distance](https://leetcode.com/problems/edit-distance/) · [115. Distinct Subsequences](https://leetcode.com/problems/distinct-subsequences/) |
| 41 | [Palindrome DP](patterns/08_dynamic_programming/41_palindrome_dp.cpp) | [5. Longest Palindromic Substring](https://leetcode.com/problems/longest-palindromic-substring/) · [647. Palindromic Substrings](https://leetcode.com/problems/palindromic-substrings/) · [516. Longest Palindromic Subsequence](https://leetcode.com/problems/longest-palindromic-subsequence/) |
| 42 | [Partition / Interval DP](patterns/08_dynamic_programming/42_partition_interval_dp.cpp) | [1547. Minimum Cost to Cut a Stick](https://leetcode.com/problems/minimum-cost-to-cut-a-stick/) · [312. Burst Balloons](https://leetcode.com/problems/burst-balloons/) · [132. Palindrome Partitioning II](https://leetcode.com/problems/palindrome-partitioning-ii/) |
| 43 | [DP on Stocks](patterns/08_dynamic_programming/43_dp_on_stocks.cpp) | [121. Best Time to Buy and Sell Stock](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/) · [309. Best Time to Buy and Sell Stock with Cooldown](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-with-cooldown/) · [188. Best Time to Buy and Sell Stock IV](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iv/) |
| 44 | [DP on Trees](patterns/08_dynamic_programming/44_dp_on_trees.cpp) | [337. House Robber III](https://leetcode.com/problems/house-robber-iii/) · [968. Binary Tree Cameras](https://leetcode.com/problems/binary-tree-cameras/) · [834. Sum of Distances in Tree](https://leetcode.com/problems/sum-of-distances-in-tree/) |
| 45 | [Bitmask DP](patterns/08_dynamic_programming/45_bitmask_dp.cpp) | [698. Partition to K Equal Sum Subsets](https://leetcode.com/problems/partition-to-k-equal-sum-subsets/) · [847. Shortest Path Visiting All Nodes](https://leetcode.com/problems/shortest-path-visiting-all-nodes/) · [1986. Minimum Number of Work Sessions to Finish the Tasks](https://leetcode.com/problems/minimum-number-of-work-sessions-to-finish-the-tasks/) |

### Bits, Math, Strings & Design

| # | Pattern | Practice |
| --- | --- | --- |
| 46 | [Bit Manipulation](patterns/09_bits_math_strings_and_design/46_bit_manipulation.cpp) | [136. Single Number](https://leetcode.com/problems/single-number/) · [338. Counting Bits](https://leetcode.com/problems/counting-bits/) · [371. Sum of Two Integers](https://leetcode.com/problems/sum-of-two-integers/) |
| 47 | [Math & Number Theory](patterns/09_bits_math_strings_and_design/47_math_and_number_theory.cpp) | [204. Count Primes](https://leetcode.com/problems/count-primes/) · [1071. Greatest Common Divisor of Strings](https://leetcode.com/problems/greatest-common-divisor-of-strings/) · [172. Factorial Trailing Zeroes](https://leetcode.com/problems/factorial-trailing-zeroes/) |
| 48 | [Design](patterns/09_bits_math_strings_and_design/48_design.cpp) | [146. LRU Cache](https://leetcode.com/problems/lru-cache/) · [380. Insert Delete GetRandom O(1)](https://leetcode.com/problems/insert-delete-getrandom-o1/) · [460. LFU Cache](https://leetcode.com/problems/lfu-cache/) |
| 49 | [String Matching](patterns/09_bits_math_strings_and_design/49_string_matching.cpp) | [28. Find the Index of the First Occurrence in a String](https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/) · [187. Repeated DNA Sequences](https://leetcode.com/problems/repeated-dna-sequences/) · [1392. Longest Happy Prefix](https://leetcode.com/problems/longest-happy-prefix/) |
| 50 | [Segment Tree & Fenwick Tree](patterns/09_bits_math_strings_and_design/50_segment_tree_and_fenwick_tree.cpp) | [307. Range Sum Query - Mutable](https://leetcode.com/problems/range-sum-query-mutable/) · [315. Count of Smaller Numbers After Self](https://leetcode.com/problems/count-of-smaller-numbers-after-self/) · [493. Reverse Pairs](https://leetcode.com/problems/reverse-pairs/) |

## Which pattern should I use?

A rough guide. It will not always be right, but it is a good first guess.

| If the question has... | Think about |
| --- | --- |
| a sorted array | Binary search, two pointers |
| a subarray or substring (continuous) | Sliding window, prefix sum, Kadane |
| numbers from 1 to n, find missing or duplicate | Cyclic sort |
| "top k", "k largest", "k closest" | Heap |
| "next greater" or "next smaller" | Monotonic stack |
| "minimum X such that..." | Binary search on answer |
| "generate all..." with small n | Backtracking |
| a grid or connected things | Graph DFS / BFS |
| shortest path, all steps cost the same | BFS |
| shortest path with weights | Dijkstra (Bellman-Ford if negative weights) |
| prerequisites or dependencies | Topological sort |
| merging groups, "are these connected" | Union-Find |
| "count the ways", "minimum cost", "longest" with choices | Dynamic programming |
| n is 20 or less | Bitmask DP or backtracking |

## Constraints are a hint

| n up to | Complexity that usually passes |
| --- | --- |
| 20 | O(2^n) |
| 500 | O(n^3) |
| 5,000 | O(n^2) |
| 10^5 | O(n log n) |
| 10^6 | O(n) |
| 10^9 or more | O(log n) or O(1) |

## Found a mistake?

Open an issue or a pull request. If something in a file is confusing, that counts as a mistake too, so please tell me.
# dsa-patterns-cpp
