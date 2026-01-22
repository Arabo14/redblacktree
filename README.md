# Red-Black Tree Implementation (C++)

This project implements a **Red-Black Tree** in C++, a self-balancing binary search tree that guarantees logarithmic time complexity for insertion, deletion, and search operations. The implementation maintains all Red-Black Tree properties through rotations and color adjustments.

## Features
- Full Red-Black Tree implementation from scratch
- Automatic rebalancing after insertion and deletion
- Supports:
  - Insert
  - Remove
  - Search
- Tree traversals:
  - Inorder
  - Preorder
  - Postorder
- Proper memory management with:
  - Destructor
  - Copy constructor
  - Assignment operator
- Uses node coloring (RED / BLACK) to preserve tree balance

## Project Structure
- `RedBlackTreeNode.h` – Node definition, color enum, and accessors
- `RedBlackTree.h` – Red-Black Tree class declaration and method prototypes
- `RedBlackTree.cpp` – Full implementation including rotations and fix-up logic
- `README.md` – Project documentation

## How It Works
Each node in the tree is colored either red or black. After every insertion or deletion, the tree automatically restores Red-Black Tree properties using **left and right rotations** and **color adjustments**. These operations ensure the tree remains approximately balanced, providing efficient performance.

## Red-Black Tree Properties
- Every node is either red or black
- The root is always black
- Red nodes cannot have red children
- Every path from a node to its descendant null nodes contains the same number of black nodes

## How to Compile and Run

### Compile
```bash
g++ RedBlackTree.cpp -o rbt
