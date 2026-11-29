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

    if (root == nullptr)
    {
        cout << " Nothing is Present in BST Tree!" << endl;
        return;
    }
    BSTNode::traverse(root);
    cout << endl;
}
BSTTree::~BSTTree()
{
    root = BSTNode::Delete(root);
}
int BSTTree::getHeight()
{
    return BSTNode::height(this->root);
}
// ==== BST VISUAL ====
void BSTTree::displayVisual()
{
    if (root == nullptr)
    {
        cout << " (Empty BST)" << endl;
        return;
    }
    BSTNode::printVisual(this->root, 0);
}
void BSTTree::removeID(int id)
{
    this->root = BSTNode::deleteNode(this->root, id);
}
// BST NODE
BSTNode *BSTNode::deleteNode(BSTNode *root, int id)
{
    if (root == nullptr)
    {
        return root;
    }
    BSTNode *temp;
    if (root->trackingID == id)
    {
        if (root->left == nullptr && root->right == nullptr)
        {
            delete root;
            return nullptr;
        }
        else if (root->left == nullptr)
        {
            temp = root;
            root = root->right;
            delete temp;
        }
        else if (root->right == nullptr)
        {
            temp = root;
            root = root->left;
            delete temp;
        }
        else
        {

            BSTNode *mtemp = root->right;
            while (mtemp->left != nullptr)
            {
                mtemp = mtemp->left;
            }
            root->trackingID = mtemp->trackingID;
            root->right = deleteNode(root->right, mtemp->trackingID);
        }
    }
    else if (root->trackingID > id)
    {
        root->left = deleteNode(root->left, id);
    }
    else if (root->trackingID < id)
    {
        root->right = deleteNode(root->right, id);
    }
    return root;
}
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
BSTNode *BSTNode::Delete(BSTNode *root)
{
    if (root == nullptr)
    {
        return nullptr;
    }
    root->left = Delete(root->left);
    root->right = Delete(root->right);
    delete root;
    return nullptr;
}
int BSTNode::height(BSTNode *root)
{
    if (root == nullptr)
    {
        return 0;
    }
    return 1 + max(height(root->left), height(root->right));
}
void BSTNode::printVisual(BSTNode *root, int space)
{
    if (root == nullptr)
        return;
    space += 5;
    printVisual(root->right, space);
    cout << endl;
    for (int i = 5; i < space; i++)
        cout << " ";
    cout << root->trackingID << endl;
    printVisual(root->left, space);
}
//                      ==========AVL TREE==========
AVLTree::AVLTree()
{
    root = nullptr;
}
void AVLTree::insertTrackingID(int id)
{
    this->root = AVLNode::insertID(root, id);
}
void AVLTree::InOrderTraversal()
{

    if (root == nullptr)
    {
        cout << " Nothing is Present in AVL Tree!" << endl;
        return;
    }
    AVLNode::traverse(root);
    cout << endl;
}
void AVLTree::searchTrackingID(int id)
{
    AVLNode::search(this->root, id);
}
AVLTree::~AVLTree()
{
    this->root = AVLNode::Delete(this->root);
}
int AVLTree::getHeight()
{
    return AVLNode::height(root);
}
void AVLTree::removeID(int id)
{
    root = AVLNode::deleteNode(this->root, id);
}
// ==== AVL VISUAL ====
void AVLTree::displayVisual()
{
    if (root == nullptr)
    {
        cout << " (Empty AVL)" << endl;
        return;
    }
    AVLNode::printVisual(this->root, 0);
}

//                             ---AVL NODE---
AVLNode::AVLNode(int id)
{
    this->trackingID = id;
    right = nullptr;
    left = nullptr;
}
// LFFT-LEFT CASE
AVLNode *AVLNode::LL(AVLNode *root)
{
    AVLNode *x = root->left->right;
    AVLNode *pRoot = root;
    root = root->left;
    pRoot->left = x;
    root->right = pRoot;
    return root;
}
// RIGHT-RIGHT CASE
AVLNode *AVLNode::RR(AVLNode *root)
{
    AVLNode *x = root->right->left;
    AVLNode *pRoot = root;
    root = root->right;
    pRoot->right = x;
    root->left = pRoot;
    return root;
}
// LEFT-RIGHT CASE
AVLNode *AVLNode::LR(AVLNode *root)
{
    root->left = RR(root->left);
    return LL(root);
}
// RIGHT-LEFT CASE
AVLNode *AVLNode::RL(AVLNode *root)
{
    root->right = LL(root->right);
    return RR(root);
}
// HEIGHT OF ROOT
int AVLNode::height(AVLNode *root)
{
    if (root == nullptr)
    {
        return 0;
    }
    return 1 + max(height(root->left), height(root->right));
}
// BALANCING FACTOR
int AVLNode::balancingFactor(AVLNode *root)
{
    if (root == nullptr)
        return 0;
    return height(root->left) - height(root->right);
}
// INSERTION
AVLNode *AVLNode::insertID(AVLNode *root, int id)
{
    if (root == nullptr)
    {
        root = new AVLNode(id);
        cout << " ID : " << id << " is Added in AVL Tree" << endl;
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
    if (balancingFactor(root) > 1 && id < root->left->trackingID)
        root = LL(root);
    else if (balancingFactor(root) > 1 && id > root->left->trackingID)
        root = LR(root);
    else if (balancingFactor(root) < -1 && id > root->right->trackingID)
        root = RR(root);
    else if (balancingFactor(root) < -1 && id < root->right->trackingID)
        root = RL(root);
    return root;
}
void AVLNode::traverse(AVLNode *root)
{
    if (root == nullptr)
    {
        return;
    }
    traverse(root->left);
    cout << root->trackingID << " ";
    traverse(root->right);
}
void AVLNode::search(AVLNode *root, int id)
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
AVLNode *AVLNode::Delete(AVLNode *root)
{
    if (root == nullptr)
    {
        return nullptr;
    }
    root->left = Delete(root->left);
    root->right = Delete(root->right);
    delete root;
    return nullptr;
}
AVLNode *AVLNode::deleteNode(AVLNode *root, int id)
{
    if (root == nullptr)
    {
        return root;
    }
    AVLNode *temp;
    if (root->trackingID == id)
    {
        if (root->left == nullptr && root->right == nullptr)
        {
            delete root;
            return nullptr;
        }
        else if (root->left == nullptr)
        {
            temp = root;
            root = root->right;
            delete temp;
        }
        else if (root->right == nullptr)
        {
            temp = root;
            root = root->left;
            delete temp;
        }
        else
        {

            AVLNode *mtemp = root->right;
            while (mtemp->left != nullptr)
            {
                mtemp = mtemp->left;
            }
            root->trackingID = mtemp->trackingID;
            root->right = deleteNode(root->right, mtemp->trackingID);
        }
    }
    else if (root->trackingID > id)
    {
        root->left = deleteNode(root->left, id);
    }
    else if (root->trackingID < id)
    {
        root->right = deleteNode(root->right, id);
    }
    int bf = balancingFactor(root);
    if (bf > 1 && balancingFactor(root->left) >= 0)
        root = LL(root);
    else if (bf > 1 && balancingFactor(root->left) < 0)
        root = LR(root);
    else if (bf < -1 && balancingFactor(root->right) > 0)
        root = RL(root);
    else if (bf < -1 && balancingFactor(root->right) <= 0)
        root = RR(root);

    return root;
}
void AVLNode::printVisual(AVLNode *root, int space)
{
    if (root == nullptr)
        return;
    space += 5;
    printVisual(root->right, space);
    cout << endl;
    for (int i = 5; i < space; i++)
        cout << " ";
    cout << root->trackingID << endl;
    printVisual(root->left, space);
}
