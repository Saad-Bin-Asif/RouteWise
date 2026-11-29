#pragma once
//                       ====BST TREE====
// BST NODE
class BSTNode
{
    int trackingID;
    BSTNode *right;
    BSTNode *left;

public:
    BSTNode();
    BSTNode(int id);
    static BSTNode *insertID(BSTNode *root, int id);
    static void search(BSTNode *root, int id);
    static void traverse(BSTNode *root);
    static BSTNode *Delete(BSTNode *root);
    static int height(BSTNode *root);
    static BSTNode *deleteNode(BSTNode *root, int id);
    static void printVisual(BSTNode *root, int space);
};
// BST TREE
class BSTTree
{
    BSTNode *root;

public:
    BSTTree();
    void insertTrackingID(int id);
    void searchTrackingID(int id);
    void InOrderTraversal();
    int getHeight();
    void removeID(int id);
    void displayVisual();

    ~BSTTree();
};
//                       ====AVL TREE====
//                       ---AVL NODE---
class AVLNode
{
    int trackingID;
    AVLNode *left;
    AVLNode *right;

public:
    AVLNode(int id);
    static void printVisual(AVLNode *root, int space);
    static AVLNode *RR(AVLNode *root);
    static AVLNode *LL(AVLNode *root);
    static AVLNode *RL(AVLNode *root);
    static AVLNode *LR(AVLNode *root);
    static int height(AVLNode *root);
    static AVLNode *deleteNode(AVLNode *root, int id);
    static AVLNode *insertID(AVLNode *root, int id);
    static void search(AVLNode *root, int id);
    static int balancingFactor(AVLNode *root);
    static AVLNode *Delete(AVLNode *root);
    static void traverse(AVLNode *root);
    static AVLNode *balanceTree(AVLNode *root, int id);
};
class AVLTree
{
    AVLNode *root;

public:
    AVLTree();
    void insertTrackingID(int id);
    void searchTrackingID(int id);
    void InOrderTraversal();
    int getHeight();
    void removeID(int id);
    void displayVisual();
    ~AVLTree();
};
