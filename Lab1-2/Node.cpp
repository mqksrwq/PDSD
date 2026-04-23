#include "Node.h"
#include <stdlib.h>

using namespace std;

Node *F1()
{
    return nullptr;
}

bool F2(Node *start)
{
    return start == nullptr;
}

bool F3(Node *start, int num)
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

Node *F4(Node *start, int num)
{
    if (F3(start, num))
        return start;
    Node *tmp = new Node();
    tmp->value = num;
    tmp->next = start;
    return tmp;
}

Node *F5(int length, int min, int max)
{
    Node *result = F1();
    int added = 0;
    while (added < length)
    {
        int num = rand() % (max - min + 1) + min;
        Node *old = result;
        result = F4(result, num);
        if (result != old)
            added++;
    }
    return result;
}

int F6(Node *start)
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

string F7(const Node *start, char del)
{
    if (start == nullptr)
        return "Множество пусто!";

    string output = "";
    const Node *current = start;
    while (current != nullptr)
    {
        output += std::to_string(current->value) + del;
        current = current->next;
    }
    return output.substr(0, output.length() - 1);
}

void F8(Node *start)
{
    Node *current = start;
    while (current != nullptr)
    {
        Node *next = current->next;
        delete current;
        current = next;
    }
}

bool F9(Node *subset, Node *set)
{
    Node *current = subset;
    while (current != nullptr)
    {
        if (!F3(set, current->value))
            return false;
        current = current->next;
    }
    return true;
}

bool F10(Node *set1, Node *set2)
{
    return F9(set1, set2) && F9(set2, set1);
}

Node *F11(Node *set1, Node *set2)
{
    Node *result = F1();

    Node *current = set2;
    while (current != nullptr)
    {
        result = F4(result, current->value);
        current = current->next;
    }

    current = set1;
    while (current != nullptr)
    {
        result = F4(result, current->value);
        current = current->next;
    }
    return result;
}

Node *F12(Node *set1, Node *set2)
{
    Node *result = F1();
    Node *current = set1;
    while (current != nullptr)
    {
        if (F3(set2, current->value))
            result = F4(result, current->value);
        current = current->next;
    }
    return result;
}

Node *F13(Node *set1, Node *set2)
{
    Node *result = F1();
    Node *current = set1;
    while (current != nullptr)
    {
        if (!F3(set2, current->value))
            result = F4(result, current->value);
        current = current->next;
    }
    return result;
}

Node *F14(Node *set1, Node *set2)
{
    Node *unific = F11(set1, set2);
    Node *intersec = F12(set1, set2);
    Node *result = F13(unific, intersec);
    F8(unific);
    F8(intersec);
    return result;
}
