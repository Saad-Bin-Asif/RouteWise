
#include "CustomerList.h"
#include <stdexcept>
using namespace std;
 
CustomerNode::CustomerNode(const Customer &c)
{
    customer = c;
    next = nullptr;
}
 
CustomerList::CustomerList()
{
    head = nullptr;
    tail = nullptr;
    count = 0;
}
 
void CustomerList::addCustomer(const Customer &c)
{
    if (searchCustomer(c.customerID) != nullptr)
        throw invalid_argument("Customer ID already exists.");
 
    CustomerNode *node = new CustomerNode(c);
    if (head == nullptr)
    {
        head = node;
        tail = node;
    }
    else
    {
        tail->next = node; // ADD AT THE END (ARRIVAL ORDER)
        tail = node;
    }
    count++;
}
 
Customer *CustomerList::searchCustomer(int id)
{
    CustomerNode *temp = head;
    while (temp != nullptr)
    {
        if (temp->customer.customerID == id)
            return &temp->customer;
        temp = temp->next;
    }
    return nullptr;
}
 
int CustomerList::getCount() const
{
    return count;
}
 
CustomerList::~CustomerList()
{
    CustomerNode *temp = head;
    while (head != nullptr)
    {
        head = head->next;
        delete temp;
        temp = head;
    }
    tail = nullptr;
}
 
