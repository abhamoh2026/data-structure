#include <iostream>
using namespace std;

#ifndef DLList
#define DLList
template <class T>
class DLNode
{
public:
	T info;
	DLNode* next;
	DLNode* prev;
	DLNode()
	{
		next = prev = 0;
	}
	DLNode(T item, DLNode* n = 0, DLNode* p = 0)
	{
		info = item;
		next = n;
		prev = p;
	}
};

template<class T>
class DList {
public:
	DLNode<T>* first;
	DLNode<T>* last;

	DList()
	{
		first = last = 0;
	}

	~DList()
	{
		clear();
	}

	void clear()
	{
		DLNode<T>* tmp = first;
		while (tmp != 0)
		{
			first = first->next;
			delete tmp;
			tmp = first;
		}
		last = first;
	}


	void AddToHead(T item)
	{
		if (isEmpty())
		{
			first = last = new DLNode<T>(item, 0, 0);
		}
		else
		{
			first->prev = new DLNode<T>(item, first, 0);
			first = first->prev;
		}
	}

	void AddToTail(T item)
	{
		if (isEmpty())
		{
			first = last = new DLNode<T>(item, 0, 0);
		}
		else
		{
			last->next = new DLNode<T>(item, 0, last);
			last = last->next;
		}
	}

	void AddInOrder(T item)
	{
		if (isEmpty())
			AddToHead(item);
		else
		{
			if (first->info > item)
				AddToHead(item);
			else if (last->info < item)
				AddToTail(item);
			else
			{
				DLNode<T>* tmp = first;
				while (tmp->next != 0 && tmp->next->info < item)
				{
					tmp = tmp->next;
				}
				tmp->next = tmp->next->prev = new DLNode<T>(item, tmp->next, tmp);
				//tmp->next->next->prev = tmp->next;
			}
		}
	}

	T DeleteFromHead()
	{
		T item;
		if (!isEmpty())
		{
			item = first->info;
			if (first == last)
			{
				delete first;
				first = last = 0;
			}
			else
			{
				DLNode<T>* tmp = first;
				first = first->next;
				first->prev = 0;
				delete tmp;
			}
		}
		return item;
	}

	T DeleteFromTail()
	{
		T item ;
		if (!isEmpty())
		{
			item = last->info;
			if (first == last)
			{
				delete first;
				first = last = 0;
			}
			else
			{
				DLNode<T>* tmp = last;
				last = last->prev;
				last->next = 0;
				delete tmp;
			}
		}
		return item;
	}

	bool DeleteNode(T item)
	{
		if (!isEmpty())
		{
			if (first->info == item)
			{
				DeleteFromHead();
				return true;
			}
			else if (last->info == item)
			{
				DeleteFromTail();
				return true;
			}
			else
			{
				DLNode<T>* tmp = Search(item);
				if (tmp != 0)
				{
					tmp->prev->next = tmp->next;
					tmp->next->prev = tmp->prev;
					delete tmp;
					return true;
				}
			}
		}
		return false;
	}

	bool isEmpty() { return first == 0; }

	DLNode<T>* Search(T item)
	{
		DLNode<T>* tmp = first;
		
		while (tmp != 0 && tmp->info != item)
		{
			tmp = tmp->next;
		}
		return tmp;
	}

	void print() {
		for (DLNode<T>* tmp = first; tmp != 0; tmp = tmp->next)
			cout << tmp->info << " ";
		cout << endl;
	}

	void ReversePrint() {
		for (DLNode<T>* tmp = last; tmp != 0; tmp = tmp->prev)
			cout << tmp->info << " ";
		cout << endl;
	}
};

#endif
