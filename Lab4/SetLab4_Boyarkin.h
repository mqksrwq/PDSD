#pragma once
#include <list>
#include <string>

class Set
{
private:
    std::list<int> _list;

public:
    Set();

    Set(int length, int min, int max, int del);

    ~Set();

    bool F2() const;

    bool F3(int num) const;

    void F4(int num);

    int F6() const;

    std::string F7(char del) const;

    bool F9(const Set &subset) const;

    bool F10(const Set &other) const;

    Set F11(const Set &other) const;

    Set F12(const Set &other) const;

    Set F13(const Set &other) const;

    Set F14(const Set &other) const;
};
