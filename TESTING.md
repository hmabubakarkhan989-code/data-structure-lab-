# CampusLedger verification report

## Passed checks

- C++17 engine compilation (`src/database.cpp`, `src/file_manager.cpp`, `src/api.cpp`).
- Unit tests for DynamicArray, LinkedStack, CircularQueue (including wrap-around and full/empty), singly linked list, doubly linked list, BST (including two-child deletion), HashTable (collision-chain deletion and full-table deletion), MinHeap, MaxHeap, AVLTree (LL/RR/LR/RL insertion sequences and deletion), Graph BFS/DFS, and WeightedGraph Dijkstra.
- C++ command-line integration checks for student ADD, UPDATE, SEARCH, DELETE, UNDO, relationship creation, BFS, DFS, weighted relationship creation, and Dijkstra.

## Not verified

- `npm install` timed out in the execution environment, so a complete Vite production build and browser-based click-through test could not be completed here.
- The React playground is a client-side learning model. It is not a persistent UI wrapper around each C++ template class. Student management and graph requests use the C++ backend.

## Run locally

1. Install Node.js 20+ and a C++17 compiler (`g++`).
2. Run `npm install`.
3. Run `tests\\run-tests.bat` in Windows PowerShell/cmd.
4. Run `npm run build` to verify the frontend bundle.
5. Run `start.bat` to launch the app and test all 11 tabs in the browser.
