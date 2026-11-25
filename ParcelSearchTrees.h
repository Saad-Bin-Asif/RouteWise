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
   static BSTNode *insertID(BSTNode *root, int id) ;
   static void search(BSTNode *root,int id);
   static void traverse(BSTNode* root);
   static BSTNode* Delete(BSTNode* root);
};
// BST TREE
class BSTTree{
BSTNode * root;
public:
BSTTree();
void insertTrackingID(int id);
void searchTrackingID(int id);
void InOrderTraversal();

~BSTTree();

};
//                       ====AVL TREE====
