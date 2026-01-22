// RedBlackTreeNode.h
#ifndef REDBLACKTREENODE_H
#define REDBLACKTREENODE_H

enum ColorType
{
    RED,
    BLACK
};

class RedBlackTreeNode
{
    friend class RedBlackTree;

private:
    int value;
    ColorType color;
    RedBlackTreeNode *parent;
    RedBlackTreeNode *left;
    RedBlackTreeNode *right;

public:
    // Default Constructor
    RedBlackTreeNode()
        : value(0), color(RED), parent(nullptr), left(nullptr), right(nullptr) {}

    // Parameterized Constructor
    RedBlackTreeNode(int inValue, ColorType inColor, RedBlackTreeNode *inLeft = nullptr,
                     RedBlackTreeNode *inRight = nullptr, RedBlackTreeNode *inParent = nullptr)
        : value(inValue), color(inColor), left(inLeft), right(inRight), parent(inParent) {}

    // Accessor Methods
    inline int getValue() const { return value; }
    inline ColorType getColor() const { return color; }

    // Mutator Methods
    inline void setValue(int newValue) { value = newValue; }
    inline void setColor(ColorType newColor) { color = newColor; }
};

#endif // REDBLACKTREENODE_H
