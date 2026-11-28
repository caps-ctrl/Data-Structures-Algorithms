# Data Structures & Algorithms in C++

A collection of custom data structure implementations in C++, focusing on memory management, algorithmic efficiency, time complexity analysis, and performance benchmarking.

## Implemented Data Structures

### 1. Doubly Linked List
`pointerList.cpp`

A doubly linked list with bidirectional node connections and direct access to the first and last elements.

- Insertion and deletion at both ends: **O(1)**
- Search and indexed access: **O(n)**
- Deletion by index: **O(n)**

### 2. Dynamic Array
`dynamicList.cpp`

A dynamically resizable array with automatic capacity doubling and an optimized Bubble Sort implementation.

- Indexed access and modification: **O(1)**
- Append: **O(1)** amortized, **O(n)** worst case
- Bubble Sort: **O(n²)** worst case

### 3. Binary Search Tree (BST)
`treeBST.cpp`

A binary search tree supporting insertion, deletion, searching, and recursive tree traversals.

- Insertion, deletion and search: **O(log n)** average, **O(n)** worst case
- Tree traversal: **O(n)**
- Height calculation: **O(n)**

### 4. Red-Black Tree (RBT)
`treeRBT.cpp`

A self-balancing binary search tree using rotations and node recoloring to maintain logarithmic height.

- Insertion and search: **O(log n)** worst case
- Left and right rotations: **O(1)**
- Height calculation: **O(n)**

### 5. Binary Max Heap
`binaryHeap.cpp`

An array-based max heap built on a custom dynamic array, using sift-up and sift-down operations.

- Insertion: **O(log n)** amortized, **O(n)** worst case during reallocation
- Maximum element removal: **O(log n)**
- Maximum element access: **O(1)**

## Technologies & Features

- C++17
- Templates and generic programming
- Manual memory management
- Performance benchmarking
- Amortized complexity analysis
- Graphviz visualization (BST, RBT, Binary Heap)

