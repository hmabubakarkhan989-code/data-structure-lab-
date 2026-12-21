# CampusLedger — Student Record Management System

A student-record management project built with a React interface, a Node.js/Express API,
and a C++17 data engine. The administrator display name is Hafiz Muhammad Abubakar.

## Requirements (one-time installation)
- Windows 10/11
- Node.js 20 or newer (includes npm)
- A C++17 compiler available as `g++` in PATH (MinGW-w64 / MSYS2 UCRT64)

You do not need to edit source code.

## Run
1. Extract this ZIP.
2. Open the extracted `CampusLedger` folder.
3. Double-click `start.bat`.
4. Wait for dependencies to install (first run) and for the C++ engine to compile.
5. Open http://localhost:5173 in your browser.
6. Keep the terminal window open while using the app. Press Ctrl+C to stop.

If PowerShell blocks `npm.ps1`, use `npm.cmd` from a terminal:
`npm.cmd install` then `npm.cmd run dev`.

If port 5173 is already occupied, close the other Vite/dev-server terminal before starting CampusLedger.

## Main data operations
- Add, view, search, update and delete student records.
- Undo the latest add/update/delete operation.
- Sort student records by name and IDs.
- View recent activity.
- Use the interactive DSA playground for all 11 structures: Stack, Queue, Circular Queue, Linked List, Doubly Linked List, Hash Table, BST, AVL Tree, Min Heap, Max Heap and Graph.
- Run graph BFS, DFS and weighted Dijkstra operations through the C++ backend.
- Student records are stored in `data/students.txt`.

## Data structures in the C++ source
Dynamic Array, Linked List, Linked Stack, Circular Queue, Hash Table, Binary Search Tree,
AVL Tree, Min Heap, Max Heap, Graph and Weighted Graph. Searching/sorting algorithms
are in `include/algorithms.hpp`.

## Important project scope note
The dashboard's DSA playground provides interactive insert, remove, search and clear demonstrations for the listed linear structures, hash table, trees and heaps. Graph relationship creation, BFS, DFS and Dijkstra requests use the C++ backend. The C++ data-structure implementations are maintained in include/structures.hpp; the frontend playground is a learning interface and should not be described as a persistent C++ operation for every tab.

## Project group
- Hafiz Muhammad Abubakar — 2502069 (Administrator)
- Muhammad Faizan — 2502049
- Ahmed Farman — 2502071

## Verification and tests
- Run `tests\\run-tests.bat` on Windows with a C++17 compiler (`g++`) available on PATH to test DynamicArray, LinkedStack, CircularQueue, singly/doubly linked lists, BST, AVL (including LL/RR/LR/RL insertion sequences and deletion), hash-table collision/deletion behavior, min/max heaps, Graph BFS/DFS, and WeightedGraph Dijkstra.
- The C++ engine was compiled with `g++ -std=c++17 -O2 -Wall -Wextra` and its student CRUD/search/sort/undo and graph command flows were exercised in an isolated test data file.
- The React playground is a client-side teaching visualization. Its displayed operations do not persist data to the C++ structures. Student records and graph traversals/shortest paths use the C++ backend.
- A full Vite production build was not verified in this environment because `npm install` did not complete. Run `npm install` and `npm run build` locally before deployment/submission.
