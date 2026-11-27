#ifndef PRINTREQUEST_H
#define PRINTREQUEST_H

#include <iostream>
#include <string>
using namespace std;

class PrintRequest
{
public:
    int requestID;
    string studentName;
    string fileName;
    int pages;
    string status;

    PrintRequest()
    {
        requestID = 0;
        studentName = "";
        fileName = "";
        pages = 0;
        status = "Waiting";
    }

    PrintRequest(int id, string name, string file, int p, string s = "Waiting")
    {
        requestID = id;
        studentName = name;
        fileName = file;
        pages = p;
        status = s;
    }
    bool operator!=(const PrintRequest& other)
    {
        return requestID != other.requestID;
    } 
    

    bool operator==(const PrintRequest& other) const
    {
        return requestID == other.requestID;
    }

    bool operator<(const PrintRequest& other) const
    {
        return requestID < other.requestID;
    }

    bool operator>(const PrintRequest& other) const
    {
        return requestID > other.requestID;
    }
   
};

#endif
