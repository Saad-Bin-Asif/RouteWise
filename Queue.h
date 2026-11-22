#pragma once
#define QSIZE 100
class CircularQueue
{
    // HOLDS TRACKING ID'S FOR DISPATCH

    int circularQueueID[QSIZE];
    int front;
    int rear;
    int capacity;

public:
    CircularQueue();
    bool isEmpty();
    bool isFull();
    void enqueue(int id);
    int dequeue();
};
struct pQueueID{
    int ID;
    int priority;
    int orderTime;
};
class PriorityQueue
{
     pQueueID arr[QSIZE];
    int capacity;
    int count;
    int orderCounter;
    public:
    PriorityQueue();
    bool isEmpty();
    bool isFull();
    void enqueue(int id,int p);
    int dequeue();
    bool hasHigerPriority(pQueueID a, pQueueID b);



};