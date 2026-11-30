#include "Queue.h"
#include <iostream>
using namespace std;

CircularQueue::CircularQueue()
{
    front = -1;
    rear = -1;
    capacity = QSIZE;
}
bool CircularQueue::isEmpty()
{
    if (front == -1 || rear == -1)
    {
        return true;
    }
    return false;
}
bool CircularQueue::isFull()
{
    if (rear == capacity - 1 && front == 0)
        return true;
    else if (rear == front - 1)
        return true;
    return false;
}
void CircularQueue::enqueue(int id)
{
    if (isFull())
    {
        cout << " N0 Space is Available! ";
        return;
    }

    if (isEmpty())
    {
        front = (front + 1) % capacity;
        rear = (rear + 1) % capacity;
        circularQueueID[rear] = id;
        return;
    }
    rear = (rear + 1) % capacity;
    circularQueueID[rear] = id;
}
int CircularQueue::dequeue()
{
    if (isEmpty())
    {
        cout << " NO Parcel is Available! ";
        return -1;
    }
    int id = circularQueueID[front];
    if (front == rear)
    {
        front = -1;
        rear = -1;
        return id;
    }
    front = (front + 1) % capacity;
    return id;
}
bool CircularQueue::contains(int id)
{
    if (isEmpty() == true)
        return false;
    int i = front;
    while (i != rear)
    {
        if (circularQueueID[i] == id)
        {
            return true;
        }
        i = (i + 1) % capacity;
    }
    if (circularQueueID[rear] == id)
        return true;
    return false;
}
bool CircularQueue::remove(int id)
{
    if (isEmpty())
        return false;

    int tempArr[QSIZE];
    int n = 0;
    bool found = false;

    while (!isEmpty())
    {
        int curr = dequeue();
        if (!found && curr == id)
            found = true;
        else
            tempArr[n++] = curr;
    }
    for (int i = 0; i < n; i++)
        enqueue(tempArr[i]);

    return found;
}
// PRIORITY QUEUE

PriorityQueue::PriorityQueue()
{
    capacity = QSIZE;
    count = 0;
    orderCounter = 0;
}
bool PriorityQueue::isEmpty()
{
    return count == 0;
}
// IS PRIORITY QUEUE FULL
bool PriorityQueue::isFull()
{
    if (count >= capacity)
        return true;
    return false;
}
// ADD PARCEL
bool PriorityQueue::contains(int id) const
{
    for (int i = 0; i < count; i++)
    {
        if (id == arr[i].ID)
        {
            return true;
        }
    }
    return false;
}
void PriorityQueue::enqueue(int id, int p)
{
    if (count < capacity)
    {

        arr[count].ID = id;
        arr[count].priority = p;
        orderCounter++;
        arr[count].orderTime = orderCounter;
        if (count == 0)
        {
            count++;
            return;
        }
        int index = count;

        while (index > 0 && arr[index].priority > arr[(index - 1) / 2].priority)
        {
            swap(arr[index], arr[(index - 1) / 2]);
            index = (index - 1) / 2;
        }
        count++;
    }
    else
    {
        cout << " Space is Not Available!" << endl;
    }
}
// CHECKS PRIORITY OF CHILD A AND ITS PARENT B IF A HAS HIGH PRIORITY THEN IT WILL RETURN TURE
bool PriorityQueue::hasHigerPriority(pQueueID a, pQueueID b)
{
    if (a.priority != b.priority)
        return (a.priority > b.priority);
    // IF PRIORITY IS EQUAL THEN IT WILL DECIDE ON IT'S TIME ORDER
    return a.orderTime < b.orderTime;
}
int PriorityQueue::dequeue()
{
    if (count == 0)
    {

        return -1;
    }
    if (count == 1)
    {

        int id = arr[0].ID;
        count--;
        return id;
    }
    int id = arr[0].ID;
    count--;
    swap(arr[0], arr[count]);
    int index = 0;

    while (index < count)
    {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        if (left < count)
        {
            // IF LEFT CHILD IS HAS HIGH PRIORITY THEN IT WILL BE SWAP BY IT'S PARENT
            if (hasHigerPriority(arr[left], arr[largest]))
            {
                largest = left;
            }
        }
        if (right < count)
        {
            // IF RIGHT CHILD HAS HIGHT PRIORIYT THEN IT WILL BE SWAP BY IT'S PARENT
            if (hasHigerPriority(arr[right], arr[largest]))
            {
                largest = right;
            }
        }
        if (largest == index)
            break;
        swap(arr[index], arr[largest]);
        index = largest;
    }
    return id;
}
bool PriorityQueue::remove(int id)
{
    int idx = -1;
    for (int i = 0; i < count; i++)
    {
        if (arr[i].ID == id)
        {
            idx = i;
            break;
        }
    }
    if (idx == -1)
        return false;

    count--;
    if (idx == count)
        return true;

    arr[idx] = arr[count];
    while (idx > 0 && hasHigerPriority(arr[idx], arr[(idx - 1) / 2]))
    {
        swap(arr[idx], arr[(idx - 1) / 2]);
        idx = (idx - 1) / 2;
    }
    while (true)
    {
        int largest = idx;
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;
        if (left < count && hasHigerPriority(arr[left], arr[largest]))
            largest = left;
        if (right < count && hasHigerPriority(arr[right], arr[largest]))
            largest = right;
        if (largest == idx)
            break;
        swap(arr[idx], arr[largest]);
        idx = largest;
    }
    return true;
}