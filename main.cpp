#include <iostream>
#include <string>

#include "DLL.h"
#include "Queue.h"
#include "Stack.h"
#include "PrintRequest.h"

using namespace std;


// ==================== Input Validation ====================

int readPositiveInt(string message)
{
    int value;

    while (true)
    {
        cout << message;
        cin >> value;

        if (cin.fail() || value <= 0)
        {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Invalid input. Please enter a positive number.\n";
        }
        else
        {
            return value;
        }
    }
}


int readChoice()
{
    int choice;

    while (true)
    {
        cout << "\nEnter your choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Invalid choice. Please enter a number.\n";
        }
        else if (choice < 0 || choice > 10)
        {
            cout << "Invalid choice. Please choose from 0 to 10.\n";
        }
        else
        {
            return choice;
        }
    }
}


// ==================== Display Request ====================

void displayRequest(PrintRequest r)
{
    cout << "\nRequest ID: " << r.requestID << endl;
    cout << "Student Name: " << r.studentName << endl;
    cout << "File Name: " << r.fileName << endl;
    cout << "Pages: " << r.pages << endl;
    cout << "Status: " << r.status << endl;
}


// ==================== Display Completed Stack ====================




// ==================== Main ====================

int main()
{
    DList<PrintRequest> requests;
    Queue<PrintRequest> printQueue;
    Stack<PrintRequest> completedStack;

    int choice;

    do
    {
        cout << "\n========== Printer Management System ==========\n";
        cout << "1. Add Print Request\n";
        cout << "2. Search Print Request\n";
        cout << "3. Display All Requests\n";
        cout << "4. Update Print Request\n";
        cout << "5. Delete Print Request\n";
        cout << "6. Add Request to Print Queue\n";
        cout << "7. Print Next Request\n";
        cout << "8. Show First Request in Queue\n";
        cout << "9. Display Completed Requests\n";
        cout << "10. Cancel Print Request\n";
        cout << "0. Exit\n";
        
        
        choice = readChoice();

        if (choice == 1)
        {
            int id = readPositiveInt("Enter Request ID: ");

            if (requests.Search(PrintRequest(id, "", "", 0)) != 0)
            {
                cout << "Request ID already exists.\n";
                continue;
            }

            string name, file;
            cout << "Enter Student Name: ";
            cin >> name;

            cout << "Enter File Name: ";
            cin >> file;

            int pages = readPositiveInt("Enter Number of Pages: ");

            PrintRequest request(id, name, file, pages);
            requests.AddToTail(request);

            cout << "Request added successfully.\n";
        }

        else if (choice == 2)
        {
            int id = readPositiveInt("Enter Request ID to search: ");

            DLNode<PrintRequest>* result =
                requests.Search(PrintRequest(id, "", "", 0));

            if (result != 0)
            {
                cout << "\nRequest Found:\n";
                displayRequest(result->info);
            }
            else
            {
                cout << "Request not found.\n";
            }
        }

        else if (choice == 3)
        {
            if (requests.isEmpty())
            {
                cout << "No print requests available.\n";
            }
            else
            {
                cout << "\n========== All Print Requests ==========\n";

                DLNode<PrintRequest>* current = requests.first;

                while (current != 0)
                {
                    displayRequest(current->info);
                    current = current->next;
                }
            }
        }

        else if (choice == 4)
        {
            int id = readPositiveInt("Enter Request ID to update: ");

            DLNode<PrintRequest>* result =
                requests.Search(PrintRequest(id, "", "", 0));

            if (result == 0)
            {
                cout << "Request not found.\n";
            }
            else if (result->info.status != "Waiting")
            {
                cout << "Only Waiting requests can be updated.\n";
            }
            else
            {
                cout << "Enter new Student Name: ";
                cin >> result->info.studentName;

                cout << "Enter new File Name: ";
                cin >> result->info.fileName;

                result->info.pages =
                    readPositiveInt("Enter new Number of Pages: ");

                cout << "Request updated successfully.\n";
            }
        }

        else if (choice == 5)
        {
            int id = readPositiveInt("Enter Request ID to delete: ");

            DLNode<PrintRequest>* result =
                requests.Search(PrintRequest(id, "", "", 0));

            if (result == 0)
            {
                cout << "Request not found.\n";
            }
            else if (result->info.status != "Waiting")
            {
                cout << "Only Waiting requests can be deleted.\n";
            }
            else
            {
                requests.DeleteNode(result->info);
                cout << "Request deleted successfully.\n";
            }
        }

        else if (choice == 6)
        {
            int id = readPositiveInt("Enter Request ID to add to queue: ");
            DLNode<PrintRequest>* result =
                requests.Search(PrintRequest(id, "", "", 0));

            if (result == 0)
            {
                cout << "Request not found.\n";
            }
            else if (result->info.status != "Waiting")
            {
                cout << "Request is already in the queue or completed.\n";
            }
            else
            {
                result->info.status = "Queued";
                printQueue.enqueu(result->info);

                cout << "Request added to print queue successfully.\n";
            }
        }

        else if (choice == 7)
        {
            if (printQueue.isEmpty())
            {
                cout << "Print queue is empty.\n";
            }
            else
            {
                PrintRequest request = printQueue.dequeue();

                request.status = "Printing";

                cout << "\n========== Printing Request ==========\n";
                displayRequest(request);

                request.status = "Completed";

                requests.DeleteNode(request);

                completedStack.push(request);

                cout << "Request printed successfully and moved to Completed Stack.\n";
            }
        }

        else if (choice == 8)
        {
            if (printQueue.isEmpty())
            {
                cout << "Print queue is empty.\n";
            }
            else
            {
                cout << "\n========== First Request in Queue ==========\n";
                displayRequest(printQueue.firstEl());
            }
        }
        else if (choice == 9)
{
    if (completedStack.isEmpty())
    {
        cout << "No completed requests.\n";
    }
    else
    {
        cout << "\n========== Completed Requests ==========\n";
        completedStack.display();
    }
}
     else if (choice == 10)
{
    int id =
        readPositiveInt("Enter Request ID to cancel: ");

    PrintRequest temp(id, "", "", 0);

    DLNode<PrintRequest>* result =
        requests.Search(temp);

    if (result == 0)
    {
        cout << "Request not found.\n";
    }
    else if (result->info.status == "Waiting")
    {
        cout << "Request is still Waiting.\n";
        cout << "Use Delete instead.\n";
    }
    else if (result->info.status == "Completed")
    {
        cout << "Request is already completed.\n";
    }
    else if (result->info.status == "Printing")
    {
        cout << "Request is currently printing and cannot be cancelled.\n";
    }
    else if (result->info.status == "Queued")
    {
        if (printQueue.cancelRequest(id))
        {
            requests.DeleteNode(result->info);

            cout << "Request cancelled successfully.\n";
        }
        else
        {
            cout << "Unable to cancel request.\n";
        }
    }
}
        

        else if (choice == 0)
        {
            cout << "Exiting program...\n";
        }

    } while (choice != 0);

    return 0;
}
