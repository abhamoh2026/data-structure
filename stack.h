#include <iostream>
#include "DLL.h"
using namespace std;

#ifndef StackDLL
#define StackDLL

template <class T>
class Stack
{
public:

    void push(T item)
    {
        data.AddToHead(item);
    }

    T pop()
    {
        return data.DeleteFromHead();
    }

    T topEl()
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

    void display()
    {
        DLNode<T>* current = data.first;

        while (current != 0)
        {
            cout << "ID: " << current->info.requestID << endl;
            cout << "Student: " << current->info.studentName << endl;
            cout << "File: " << current->info.fileName << endl;
            cout << "Pages: " << current->info.pages << endl;
            cout << "Status: " << current->info.status << endl;
            cout << "--------------------------" << endl;

            current = current->next;
        }
    }

private:

    DList<T> data;
};

#endif
