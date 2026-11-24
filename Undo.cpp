#include "Undo.h"
ParcelData::ParcelData(Parcel p,int a)
{
    action=a;
    parcel = p;
    next = nullptr;
}
Stack::Stack()
{
    root = nullptr;
  
}
void Stack::push(Parcel p, int a)
{
    if (root == nullptr)
    {
        root = new ParcelData(p,a);
        return;
    }
    ParcelData *temp = new ParcelData(p,a);
    temp->next= root;
    root = temp;
    
}
ParcelData* Stack::pop()
{
    if (root != nullptr)
    {
        
        ParcelData *temp = root;
        root= root->next;
        return temp;

    }
    return nullptr;
}
Stack::~Stack(){
if(root==nullptr)
return;
ParcelData* temp= root;
while(temp!=nullptr){
    root=root->next;
    delete temp ;
    temp = root;
}
}
