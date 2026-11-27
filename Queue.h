#include <iostream>
#include "DLL.h"
using namespace std;

#ifndef QueueDLL
#define QueueDLL

template <class T>
class Queue
{
public:

    void enqueu(T item)
    {
        data.AddToTail(item);
    }

    T dequeue()
    {
        return data.DeleteFromHead();
    }

    T firstEl()
    {
        return data.first->info;
    }

    bool isEmpty()
    {
        return data.isEmpty();
    }

    void clear()
    {
        data.clear();
    }

    // Cancel a request from the queue
    bool cancelRequest(int id)
    {
        DLNode<T>* current = data.first;

        while (current != 0)
        {
            if (current->info.requestID == id)
            {
                if (current == data.first)
                {
                    data.DeleteFromHead();
                }
                else if (current == data.last)
                {
                    data.DeleteFromTail();
                }
                else
                {
                    current->prev->next = current->next;
                    current->next->prev = current->prev;
                    delete current;
                }

                return true;
            }

            current = current->next;
        }

        return false;
    }

private:
    DList<T> data;
};

#endif
