#pragma once
#include"Records.h"
enum {
    ADD =1,
    DISPATCH,
    CANCEL
};
struct ParcelData{
Parcel parcel;
int action;// 1.ADD   2.DISPTACH   3.CANCEL
ParcelData * next;

ParcelData (Parcel p,int a);
};
class Stack
{
    ParcelData* root;
   
    public:
    Stack();
    void push(Parcel p,int a);
    ParcelData* pop();
    ~Stack();
};