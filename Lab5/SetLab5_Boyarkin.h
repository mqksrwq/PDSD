#pragma once
#include <set>
#include <string>

class Set
{
private:
    std::set<int> _set;

public:
    Set();

    Set(int length, int min, int max, int del);

    ~Set();

    bool operator==(const Set &other) const;

    bool F2();

    bool F3(int num);

    void F4(int num);

    int F6();

    std::string F7(char del);

    bool F9(Set subset);

    bool F10(Set other);

    Set F11(Set other);

    Set F12(Set other);

    Set F13(Set other);

    Set F14(Set other);
};
