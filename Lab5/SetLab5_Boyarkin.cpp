#include "SetLab5_Boyarkin.h"
#include <cmath>

using namespace std;

Set::Set()
{
    _set = {};
}

Set::Set(int length, int min, int max, int maxLastDigit)
{
    if (maxLastDigit < 0) maxLastDigit = 4;
    if (maxLastDigit > 9) maxLastDigit = 7;

    while (F6() != length)
    {
        int num = rand() % (max - min + 1) + min;
        int lastDigit = num % 10;

        if (lastDigit < maxLastDigit)
        {
            F4(num);
        }
    }
}

Set::~Set()
{
    _set.clear();
}

bool Set::operator==(const Set &other) const
{
    return _set == other._set;
}

bool Set::F2()
{
    return _set.empty();
}

bool Set::F3(int num)
{
    return _set.count(num) > 0;
}

void Set::F4(int num)
{
    _set.insert(num);
}

int Set::F6()
{
    return _set.size();
}

string Set::F7(char del)
{
    if (F2())
        return "Множество пусто!";

    string output = "";
    for (auto iter = _set.begin(); iter != _set.end(); iter++)
    {
        output += to_string(*iter) + del;
    }
    return output.substr(0, output.length() - 1);
}

bool Set::F9(Set subset)
{
    for (auto iter = subset._set.begin(); iter != subset._set.end(); iter++)
    {
        if (!(F3(*iter)))
            return false;
    }
    return true;
}

bool Set::F10(Set other)
{
    return *this == other;
}

Set Set::F11(Set other)
{
    Set result = Set();
    for (auto iter = _set.begin(); iter != _set.end(); iter++)
    {
        result.F4(*iter);
    }
    for (auto iter2 = other._set.begin(); iter2 != other._set.end(); iter2++)
    {
        result.F4(*iter2);
    }
    return result;
}

Set Set::F12(Set other)
{
    Set result = Set();
    for (auto iter = _set.begin(); iter != _set.end(); iter++)
    {
        if (other.F3(*iter))
            result.F4(*iter);
    }
    return result;
}

Set Set::F13(Set other)
{
    Set result = Set();
    for (auto iter = _set.begin(); iter != _set.end(); iter++)
    {
        if (!other.F3(*iter))
            result.F4(*iter);
    }
    return result;
}

Set Set::F14(Set other)
{
    Set unific = F11(other);
    Set intersec = F12(other);
    return unific.F13(intersec);
}
