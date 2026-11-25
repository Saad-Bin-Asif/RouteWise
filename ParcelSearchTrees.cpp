#include "ParcelSearchTrees.h"
#include <iostream>
using namespace std;
//                       ====BST TREE====
// BST TREE
BSTTree::BSTTree()
{
    root = nullptr;
}
void BSTTree::insertTrackingID(int id)
{

    this->root = BSTNode::insertID(root, id);
}
void BSTTree::searchTrackingID(int id)
{
    BSTNode::search(root, id);
}
void BSTTree::InOrderTraversal()
{
    
        if (root == nullptr){
            cout << " Nothing is Present in BST Tree!" << endl;
        return;
    }
    BSTNode::traverse(root);
    cout<<endl;
}
BSTTree::~BSTTree(){
root=BSTNode::Delete(root);
}
// BST NODE 
BSTNode::BSTNode()
{
    trackingID = 0;
    left = nullptr;
    right = nullptr;
}
BSTNode::BSTNode(int id)
{
    trackingID = id;
    left = nullptr;
    right = nullptr;
}
BSTNode *BSTNode::insertID(BSTNode *root, int id)
{
    if (root == nullptr)
    {
        root = new BSTNode(id);
        cout << " ID : " << id << " is Added in BST Tree" << endl;
        return root;
    }
    if (root->trackingID > id)
    {
        root->left = insertID(root->left, id);
    }
    else if (root->trackingID < id)
    {
        root->right = insertID(root->right, id);
    }
    else
    {
        cout << " Duplicate Tracking ID!" << endl;
        return root;
    }
    return root;
}
void BSTNode::search(BSTNode *root, int id)
{
    if (root == nullptr)
    {
        cout << "ID : " << id << " NOT FOUND! " << endl;
        return;
    }
    if (root->trackingID == id)
    {
        cout << "ID : " << id << " FOUND! " << endl;
        return;
    }
    else if (id > root->trackingID)
    {
        search(root->right, id);
    }
    else
    {
        search(root->left, id);
    }
}
void BSTNode::traverse(BSTNode *root)
{
    if (root == nullptr)
    {
        return;
    }
    traverse(root->left);
    cout << root->trackingID << " ";
    traverse(root->right);
}
 BSTNode* BSTNode::Delete(BSTNode* root){
    if(root==nullptr){
        return nullptr;
    }
    root->left=Delete(root->left);
    root->right=Delete(root->right);
    delete root;
    return nullptr;
    
 }
//                       ====AVL TREE====