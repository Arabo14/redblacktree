// Driver.cpp
#include "RedBlackTree.h"
#include <iostream>
using namespace std;

int main()
{
    RedBlackTree tree;

    cout << "Inserting nodes into the Red-Black Tree...\n";
    tree.insert(10);
    tree.insert(20);
    tree.insert(30);
    tree.insert(15);
    tree.insert(25);

    cout << "Tree contents (inorder traversal): ";
    tree.traverseInorder();

    cout << "Tree contents (preorder traversal): ";
    tree.traversePreorder();

    cout << "Tree contents (postorder traversal): ";
    tree.traversePostorder();

    cout << "\nSearching for value 20...\n";
    if (tree.search(20))
    {
        cout << "Value 20 found in the tree.\n";
    }
    else
    {
        cout << "Value 20 not found in the tree.\n";
    }

    cout << "\nDeleting node with value 20...\n";
    tree.remove(20);

    cout << "Tree contents after deletion (inorder traversal): ";
    tree.traverseInorder();

    cout << "Tree contents after deletion (preorder traversal): ";
    tree.traversePreorder();

    cout << "Tree contents after deletion (postorder traversal): ";
    tree.traversePostorder();

    cout << "\nSearching for value 20 again...\n";
    if (tree.search(20))
    {
        cout << "Value 20 found in the tree.\n";
    }
    else
    {
        cout << "Value 20 not found in the tree.\n";
    }

    return 0;
}
