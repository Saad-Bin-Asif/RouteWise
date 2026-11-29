#pragma once
#include "Records.h"

// SINGLY LINKED LIST NODE HOLDING ONE CUSTOMER
struct CustomerNode
{
    Customer customer;
    CustomerNode *next;
    CustomerNode(const Customer &c);
};

// CUSTOM LINKED LIST FOR CUSTOMER RECORDS (NO STL)
class CustomerList
{
    CustomerNode *head;
    CustomerNode *tail;
    int count;

public:
    CustomerList();
    void addCustomer(const Customer &c); // throws invalid_argument if ID already exists
    Customer *searchCustomer(int id);
    int getCount() const;
    ~CustomerList();
};