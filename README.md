# CENG203_Lab – Data Structures Lab

**Student:** IDRIS FAZILOV  
**Student number:** 230304190  
**Course:** CENG203 – Data Structures (Course ID 30476), 2026–2027 Fall Semester

One Visual Studio 2022 solution and one project for the whole semester.
Every data structure has its own folder (one `.h` + one `.cpp` per class),
every lab session is a function `runWeekNN()` in `Labs/WeekNN.cpp`, and
`main.cpp` holds the only `main()` – a menu that starts each week.

## How to open and run

1. Double-click **CENG203_Lab.sln** (Visual Studio 2022, workload *Desktop development with C++*).
2. Build: **Ctrl+Shift+B** – the Output window must show `1 succeeded`.
3. Run: **Ctrl+F5**, choose a week number, `0` exits.

## Folder layout

```
CENG203_Lab/
│  CENG203_Lab.sln
│  CENG203_Lab.vcxproj
│  CENG203_Lab.vcxproj.filters
│  main.cpp                 the ONLY main(): menu for all labs
├── Labs/                   Labs.h + Week02.cpp ... Week10.cpp
├── LinkedList/             Node, LinkedList, CircularList, DNode, DoublyLinkedList
├── Stack/                  Stack (linked), ArrayStack
├── Queue/                  Queue (linked), CircularQueue
├── Recursion/              Recursion (countdown, factorial, power, fib, parser ...)
├── Tree/                   TreeNode, TreeUtils, BST, ExpressionTree
├── Heap/                   MaxHeap, PriorityQueue
├── Hash/                   HashFunctions, HashTableChaining, HashTableOpen
└── Graph/                  Graph (Week 9), WeightedGraph (BFS, Dijkstra)
```

## Weeks

| Menu | Topic | Files |
|---|---|---|
| 2 | Project structure test | `LinkedList/Node.h`, `LinkedList/LinkedList.*` |
| 3 | Linked lists: insert, search, update, insertAt, delete, merge, circular, doubly linked | `LinkedList/*` |
| 4 | Stacks and queues (linked and array versions), bracket check | `Stack/*`, `Queue/*` |
| 5 | Recursion and stack tracing | `Recursion/*`, `LinkedList` (displayBackward, reverse) |
| 6 | Trees, traversals, BST, expression trees | `Tree/*` |
| 7 | Max-heap and priority queue (+ interactive heap menu) | `Heap/*` |
| 8 | Hashing: chaining, linear / quadratic probing, double hashing, tombstones | `Hash/*` |
| 9 | Graphs: adjacency lists and matrix, degrees, cycle detection (directed / undirected), topological sort (Kahn) | `Graph/*` |
| 10 | Graph algorithms: BFS, paths from parents, connected components, path cost, Dijkstra (early exit), negative weights | `Graph/WeightedGraph.*` |
