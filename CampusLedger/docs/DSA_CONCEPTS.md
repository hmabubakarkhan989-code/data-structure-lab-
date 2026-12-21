# CampusLedger — DSA Guide

CampusLedger is a student-record application built to demonstrate common Data Structures and Algorithms using readable C++17 code. The web screen is a small interface; the main learning material is in `include/` and `src/`.

## Student record

Each record stores an ID, name, department, semester and CGPA. The C++ `Database` class coordinates record operations and rebuilds its indexes when records change.

## Data structures used

| Structure | CampusLedger use | Main operations | Typical complexity |
|---|---|---|---|
| Dynamic array | Main student records | append O(1) amortized, access O(1), erase O(n) | O(1)/O(n) |
| Singly linked list | Recent activity history | add at head O(1), traverse O(n) | O(1)/O(n) |
| Doubly linked list | Reusable forward/backward navigation structure | add at tail O(1), remove front O(1), traverse O(n) | O(1)/O(n) |
| Stack | Undo actions (LIFO) | push/pop O(1) | O(1) |
| Circular queue | Lookup requests (FIFO) | enqueue/dequeue O(1) | O(1) |
| Hash table | Student ID index | average lookup/insert O(1), worst O(n) | average O(1) |
| Binary search tree | Ordered student IDs | insert/search O(h), inorder O(n) | average O(log n), worst O(n) |
| AVL tree | Balanced ID index demonstration | insert O(log n), inorder O(n) | O(log n) |
| Min heap | Smallest-priority item first | push/pop O(log n) | O(log n) |
| Max heap | Largest-priority item first | push/pop O(log n) | O(log n) |
| Graph | Student connections | add edge O(degree), BFS/DFS O(V+E) | O(V+E) |
| Weighted graph | Weighted connections and shortest routes | Dijkstra with priority queue O((V+E) log V) | O((V+E) log V) |

`CircularQueue`, `LinkedStack`, `LinkedList`, `DoublyLinkedList`, `BinarySearchTree`, `AVLTree`, `HashTable`, `MinHeap`, `MaxHeap`, `Graph` and `WeightedGraph` are implemented in `include/structures.hpp`. The main application currently uses the dynamic array, hash table, BST, stack, singly linked history list, circular queue and graph. The additional structures are reusable course demonstrations, not all active parts of the student CRUD flow.

## Algorithms

- **Linear search:** checks records one by one. O(n).
- **Binary search:** repeatedly halves a sorted range. O(log n).
- **Recursive binary search:** same idea using function calls. O(log n) time and O(log n) call stack.
- **Selection sort:** selects the smallest remaining item. O(n²).
- **Bubble sort:** swaps adjacent out-of-order values. O(n²).
- **Insertion sort:** inserts each item into its sorted position. O(n²) worst case.
- **Merge sort:** divides and merges sorted halves. O(n log n) time and O(n) extra memory.
- **Quick sort:** partitions around a pivot and recursively sorts both sides. Average O(n log n), worst O(n²).
- **Inorder traversal:** visits left subtree, root, right subtree. O(n).
- **Recursion:** used by BST operations, AVL helper operations and DFS.
- **BFS:** visits graph vertices level by level using a queue. O(V+E).
- **DFS:** explores one path before backtracking; this implementation uses recursion. O(V+E).
- **Dijkstra:** finds shortest distances from one start vertex when edge weights are non-negative. O((V+E) log V) with a priority queue.

## How to run

1. Install Node.js LTS and a C++17 compiler (`g++`).
2. Open this folder in PowerShell.
3. Run `npm install`.
4. Run `npm run dev` or double-click `start.bat`.
5. Open `http://localhost:5173`.

## Important implementation notes

- Student CRUD, undo, ID lookup, queue processing, unweighted BFS/DFS and weighted Dijkstra use the C++ process through the local Node server.
- The DSA playground includes simplified visual examples for learning. A visual example is not claimed to be a separate production feature.
- Relationship graphs are kept in memory for the current server session; student records are stored in `data/students.txt`.
- Dijkstra requires non-negative edge weights. `-1` in its result means a student is unreachable from the chosen start.

## Viva questions

1. Why is an array useful for storing student records?
2. What is the difference between a stack and a queue?
3. Why is a hash table useful for searching by student ID?
4. What is the BST ordering rule?
5. How does an AVL tree remain balanced?
6. What is the difference between a min heap and a max heap?
7. How does BFS differ from DFS?
8. Why does Dijkstra require non-negative weights?
9. Why must binary search use sorted data?
10. What is the role of recursion in tree traversal?
