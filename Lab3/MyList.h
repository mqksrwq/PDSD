#pragma once
#include "Node.h"
#include <string>

class MyList
{
private:
    Node *start;

public:
    MyList();

    MyList(int length, int min, int max);

    ~MyList();

    bool F2() const;

    bool F3(int num) const;

    void F4(int num);

    int F6() const;

    std::string F7(char del) const;

    bool F9(const MyList &subset) const;

    bool F10(const MyList &other) const;

    MyList F11(const MyList &other) const;

    MyList F12(const MyList &other) const;

    MyList F13(const MyList &other) const;

    MyList F14(const MyList &other) const;
};
