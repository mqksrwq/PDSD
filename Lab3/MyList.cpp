#include "MyList.h"
#include <cstdlib>
#include <string>

using namespace std;

MyList::MyList() : start(nullptr)
{
}

MyList::MyList(int length, int min, int max) : start(nullptr)
{
    int added = 0;
    while (added < length)
    {
        int num = rand() % (max - min + 1) + min;
        if (!F3(num))
        {
            F4(num);
            added++;
        }
    }
}

MyList::~MyList()
{
    Node *current = start;
    while (current != nullptr)
    {
        Node *next = current->next;
        delete current;
        current = next;
    }
    start = nullptr;
}

bool MyList::F2() const
{
    return start == nullptr;
}

bool MyList::F3(int num) const
{
    Node *current = start;
    while (current != nullptr)
    {
        if (num == current->value)
            return true;
        current = current->next;
    }
    return false;
}

void MyList::F4(int num)
{
    if (F3(num))
        return;

    Node *newNode = new Node();
    newNode->value = num;
    newNode->next = start;
    start = newNode;
}

int MyList::F6() const
{
    int count = 0;
    Node *current = start;
    while (current != nullptr)
    {
        count++;
        current = current->next;
    }
    return count;
}

string MyList::F7(char del) const
{
    if (start == nullptr)
        return "Множество пусто!";

    string output = "";
    Node *current = start;
    while (current != nullptr)
    {
        output += std::to_string(current->value) + del;
        current = current->next;
    }
    return output.substr(0, output.length() - 1);
}

bool MyList::F9(const MyList &subset) const
{
    Node *current = subset.start;
    while (current != nullptr)
    {
        if (!F3(current->value))
            return false;
        current = current->next;
    }
    return true;
}

bool MyList::F10(const MyList &other) const
{
    return F9(other) && other.F9(*this);
}

MyList MyList::F11(const MyList &other) const
{
    MyList result;

    Node *current = start;
    while (current != nullptr)
    {
        result.F4(current->value);
        current = current->next;
    }

    current = other.start;
    while (current != nullptr)
    {
        result.F4(current->value);
        current = current->next;
    }

    return result;
}

MyList MyList::F12(const MyList &other) const
{
    MyList result;
    Node *current = start;
    while (current != nullptr)
    {
        if (other.F3(current->value))
            result.F4(current->value);
        current = current->next;
    }
    return result;
}

MyList MyList::F13(const MyList &other) const
{
    MyList result;
    Node *current = start;
    while (current != nullptr)
    {
        if (!other.F3(current->value))
            result.F4(current->value);
        current = current->next;
    }
    return result;
}

MyList MyList::F14(const MyList &other) const
{
    MyList unific = F11(other);
    MyList intersec = F12(other);
    return unific.F13(intersec);
}
