// RedBlackTree.h
#ifndef REDBLACKTREE_H
#define REDBLACKTREE_H

#include "RedBlackTreeNode.h"
#include <iostream>
using namespace std;

class RedBlackTree
{
private:
    RedBlackTreeNode *root;

    // Utility Functions
    void leftRotate(RedBlackTreeNode *&x);
    void rightRotate(RedBlackTreeNode *&y);
    void fixInsertion(RedBlackTreeNode *&z);
    void fixDeletion(RedBlackTreeNode *&x);
    void transplant(RedBlackTreeNode *u, RedBlackTreeNode *v);
    void inorderTraversal(RedBlackTreeNode *node) const;
    void preorderTraversal(RedBlackTreeNode *node) const;
    void postorderTraversal(RedBlackTreeNode *node) const;
    RedBlackTreeNode *searchTree(RedBlackTreeNode *node, int key) const;
    RedBlackTreeNode *minimum(RedBlackTreeNode *node) const;

    // Copy Constructor Helper
    RedBlackTreeNode *copyTree(RedBlackTreeNode *node);

    // Destructor Helper
    void deleteTree(RedBlackTreeNode *node);

public:
    // Constructors and Destructor
    RedBlackTree();
    RedBlackTree(const RedBlackTree &other);
    ~RedBlackTree();

    // Operator Overloading
    RedBlackTree &operator=(const RedBlackTree &other);

    // Public Methods
    void insert(int value);
    void remove(int value);
    RedBlackTreeNode *search(int key) const;
    void printPreorder() const;
    void traverseInorder() const;
    void traversePreorder() const;
    void traversePostorder() const;
};

#endif // REDBLACKTREE_H
