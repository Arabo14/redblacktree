// RedBlackTree.cpp
#include "RedBlackTree.h"

// Constructor
RedBlackTree::RedBlackTree() : root(nullptr) {}

// Copy Constructor
RedBlackTree::RedBlackTree(const RedBlackTree &other)
{
    root = copyTree(other.root);
}

// Destructor
RedBlackTree::~RedBlackTree()
{
    deleteTree(root);
}

// Operator Overloading
RedBlackTree &RedBlackTree::operator=(const RedBlackTree &other)
{
    if (this != &other)
    {
        deleteTree(root);
        root = copyTree(other.root);
    }
    return *this;
}

// Insert a Node
void RedBlackTree::insert(int value)
{
    RedBlackTreeNode *newNode = new RedBlackTreeNode(value, RED);
    RedBlackTreeNode *parent = nullptr;
    RedBlackTreeNode *current = root;

    // Find the position to insert
    while (current != nullptr)
    {
        parent = current;
        if (value < current->getValue())
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }
    }

    newNode->parent = parent;

    // Set the parent's child
    if (parent == nullptr)
    {
        root = newNode; // Tree was empty
    }
    else if (value < parent->getValue())
    {
        parent->left = newNode;
    }
    else
    {
        parent->right = newNode;
    }

    // Fix the Red-Black Tree property
    fixInsertion(newNode);
}

// Fix Insertion
void RedBlackTree::fixInsertion(RedBlackTreeNode *&z)
{
    while (z->parent && z->parent->color == RED)
    {
        RedBlackTreeNode *grandparent = z->parent->parent;
        if (z->parent == grandparent->left)
        {
            RedBlackTreeNode *uncle = grandparent->right;
            if (uncle && uncle->color == RED)
            { // Case 1: Uncle is red
                z->parent->color = BLACK;
                uncle->color = BLACK;
                grandparent->color = RED;
                z = grandparent;
            }
            else
            { // Case 2 or 3: Uncle is black
                if (z == z->parent->right)
                { // Case 2: Node is a right child
                    z = z->parent;
                    leftRotate(z);
                }
                // Case 3: Node is a left child
                z->parent->color = BLACK;
                grandparent->color = RED;
                rightRotate(grandparent);
            }
        }
        else
        { // Symmetric case for right child
            RedBlackTreeNode *uncle = grandparent->left;
            if (uncle && uncle->color == RED)
            { // Case 1
                z->parent->color = BLACK;
                uncle->color = BLACK;
                grandparent->color = RED;
                z = grandparent;
            }
            else
            {
                if (z == z->parent->left)
                { // Case 2
                    z = z->parent;
                    rightRotate(z);
                }
                // Case 3
                z->parent->color = BLACK;
                grandparent->color = RED;
                leftRotate(grandparent);
            }
        }
    }
    root->color = BLACK;
}

// Remove a Node
void RedBlackTree::remove(int value)
{
    RedBlackTreeNode *node = searchTree(root, value);
    if (node == nullptr)
    {
        cout << value << " not found in the tree.\n";
        return;
    }

    RedBlackTreeNode *y = node;
    RedBlackTreeNode *x;
    ColorType originalColor = y->color;

    if (node->left == nullptr)
    {
        x = node->right;
        transplant(node, node->right);
    }
    else if (node->right == nullptr)
    {
        x = node->left;
        transplant(node, node->left);
    }
    else
    {
        y = minimum(node->right);
        originalColor = y->color;
        x = y->right;
        if (y->parent == node)
        {
            if (x)
                x->parent = y;
        }
        else
        {
            transplant(y, y->right);
            y->right = node->right;
            y->right->parent = y;
        }
        transplant(node, y);
        y->left = node->left;
        y->left->parent = y;
        y->color = node->color;
    }

    delete node;

    if (originalColor == BLACK && x != nullptr)
    {
        fixDeletion(x);
    }
}

// Fix Deletion
void RedBlackTree::fixDeletion(RedBlackTreeNode *&x)
{
    while (x != root && (x == nullptr || x->color == BLACK))
    {
        if (x == x->parent->left)
        {
            RedBlackTreeNode *w = x->parent->right;
            if (w->color == RED)
            {
                w->color = BLACK;
                x->parent->color = RED;
                leftRotate(x->parent);
                w = x->parent->right;
            }
            if ((w->left == nullptr || w->left->color == BLACK) &&
                (w->right == nullptr || w->right->color == BLACK))
            {
                w->color = RED;
                x = x->parent;
            }
            else
            {
                if (w->right == nullptr || w->right->color == BLACK)
                {
                    if (w->left)
                        w->left->color = BLACK;
                    w->color = RED;
                    rightRotate(w);
                    w = x->parent->right;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK;
                if (w->right)
                    w->right->color = BLACK;
                leftRotate(x->parent);
                x = root;
            }
        }
        else
        {
            RedBlackTreeNode *w = x->parent->left;
            if (w->color == RED)
            {
                w->color = BLACK;
                x->parent->color = RED;
                rightRotate(x->parent);
                w = x->parent->left;
            }
            if ((w->right == nullptr || w->right->color == BLACK) &&
                (w->left == nullptr || w->left->color == BLACK))
            {
                w->color = RED;
                x = x->parent;
            }
            else
            {
                if (w->left == nullptr || w->left->color == BLACK)
                {
                    if (w->right)
                        w->right->color = BLACK;
                    w->color = RED;
                    leftRotate(w);
                    w = x->parent->left;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK;
                if (w->left)
                    w->left->color = BLACK;
                rightRotate(x->parent);
                x = root;
            }
        }
    }
    if (x)
        x->color = BLACK;
}

// Transplant nodes
void RedBlackTree::transplant(RedBlackTreeNode *u, RedBlackTreeNode *v)
{
    if (u->parent == nullptr)
    {
        root = v;
    }
    else if (u == u->parent->left)
    {
        u->parent->left = v;
    }
    else
    {
        u->parent->right = v;
    }
    if (v != nullptr)
    {
        v->parent = u->parent;
    }
}

// Minimum node
RedBlackTreeNode *RedBlackTree::minimum(RedBlackTreeNode *node) const
{
    while (node->left != nullptr)
    {
        node = node->left;
    }
    return node;
}

// Search for a Node
RedBlackTreeNode *RedBlackTree::search(int key) const
{
    return searchTree(root, key);
}

RedBlackTreeNode *RedBlackTree::searchTree(RedBlackTreeNode *node, int key) const
{
    if (node == nullptr || key == node->getValue())
    {
        return node;
    }
    if (key < node->getValue())
    {
        return searchTree(node->left, key);
    }
    else
    {
        return searchTree(node->right, key);
    }
}

// Print Preorder
void RedBlackTree::printPreorder() const
{
    preorderTraversal(root);
    cout << endl;
}

// Traversal Functions
void RedBlackTree::traverseInorder() const
{
    inorderTraversal(root);
    cout << endl;
}

void RedBlackTree::traversePreorder() const
{
    preorderTraversal(root);
    cout << endl;
}

void RedBlackTree::traversePostorder() const
{
    postorderTraversal(root);
    cout << endl;
}

// Utility Function Implementations
void RedBlackTree::leftRotate(RedBlackTreeNode *&x)
{
    RedBlackTreeNode *y = x->right;
    x->right = y->left;
    if (y->left)
    {
        y->left->parent = x;
    }
    y->parent = x->parent;
    if (!x->parent)
    {
        root = y;
    }
    else if (x == x->parent->left)
    {
        x->parent->left = y;
    }
    else
    {
        x->parent->right = y;
    }
    y->left = x;
    x->parent = y;
}

void RedBlackTree::rightRotate(RedBlackTreeNode *&y)
{
    RedBlackTreeNode *x = y->left;
    y->left = x->right;
    if (x->right)
    {
        x->right->parent = y;
    }
    x->parent = y->parent;
    if (!y->parent)
    {
        root = x;
    }
    else if (y == y->parent->right)
    {
        y->parent->right = x;
    }
    else
    {
        y->parent->left = x;
    }
    x->right = y;
    y->parent = x;
}

void RedBlackTree::inorderTraversal(RedBlackTreeNode *node) const
{
    if (node)
    {
        inorderTraversal(node->left);
        cout << node->getValue() << " ";
        inorderTraversal(node->right);
    }
}

void RedBlackTree::preorderTraversal(RedBlackTreeNode *node) const
{
    if (node)
    {
        cout << node->getValue() << " ";
        preorderTraversal(node->left);
        preorderTraversal(node->right);
    }
}

void RedBlackTree::postorderTraversal(RedBlackTreeNode *node) const
{
    if (node)
    {
        postorderTraversal(node->left);
        postorderTraversal(node->right);
        cout << node->getValue() << " ";
    }
}

// Copy and Delete Helper Functions
RedBlackTreeNode *RedBlackTree::copyTree(RedBlackTreeNode *node)
{
    if (node == nullptr)
        return nullptr;
    RedBlackTreeNode *newNode = new RedBlackTreeNode(node->getValue(), node->getColor());
    newNode->left = copyTree(node->left);
    newNode->right = copyTree(node->right);
    if (newNode->left)
        newNode->left->parent = newNode;
    if (newNode->right)
        newNode->right->parent = newNode;
    return newNode;
}

void RedBlackTree::deleteTree(RedBlackTreeNode *node)
{
    if (node)
    {
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }
}
