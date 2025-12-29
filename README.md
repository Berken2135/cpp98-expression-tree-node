# cpp98-expression-tree-node

A C++98 implementation of a binary expression tree node (`CNode`), designed as a building block for expression parsing and evaluation.
This project highlights clean OOP structure, pointer ownership, and safe recursive cleanup in a C++98 codebase.

---

## What This Project Demonstrates

- C++98 class design with clear initialization
- Raw-pointer ownership model (`left` / `right`)
- Recursive cleanup in the destructor (deleting the root deletes the whole tree)
- A practical building block for:
    - expression parsing
    - expression evaluation
    - prefix/infix/postfix trees

---

## Key Implementation Detail

`CNode::~CNode()` deletes `left` and `right`, meaning the node owns its children.
This ensures there are no memory leaks as long as the tree structure is a proper tree (no shared child nodes).

> Important: Since ownership is exclusive, the same child pointer must not be shared across multiple parents.

---

## Example Usage (Concept)

```cpp
CNode* root = new CNode();
// root->left = ...
// root->right = ...
delete root; // recursively deletes entire subtree
```