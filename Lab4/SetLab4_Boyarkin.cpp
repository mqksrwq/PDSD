#include "SetLab4_Boyarkin.h"
#include <algorithm>

using namespace std;

Set::Set()
{
    _list = {};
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
    _list.clear();
}

bool Set::F2() const
{
    return _list.empty();
}

bool Set::F3(int num) const
{
    auto it = find(_list.begin(), _list.end(), num);
    return it != _list.end();
}

void Set::F4(int num)
{
    if (!F3(num))
        _list.push_front(num);
}

int Set::F6() const
{
    return _list.size();
}

string Set::F7(char del) const
{
    if (F2())
        return "Множество пусто!";

    string output = "";
    for (auto iter = _list.begin(); iter != _list.end(); iter++)
    {
        output += to_string(*iter) + del;
    }
    if (output.empty()) return output;
    return output.substr(0, output.length() - 1);
}

bool Set::F9(const Set &subset) const
{
    for (auto iter = subset._list.begin(); iter != subset._list.end(); iter++)
    {
        if (!(F3(*iter)))
            return false;
    }
    return true;
}

bool Set::F10(const Set &other) const
{
    return F9(other) && other.F9(*this);
}

Set Set::F11(const Set &other) const
{
    Set result;
    for (auto iter = _list.begin(); iter != _list.end(); iter++)
    {
        result.F4(*iter);
    }
    for (auto iter2 = other._list.begin(); iter2 != other._list.end(); iter2++)
    {
        result.F4(*iter2);
    }
    return result;
}

Set Set::F12(const Set &other) const
{
    Set result;
    for (auto iter = _list.begin(); iter != _list.end(); iter++)
    {
        if (other.F3(*iter))
            result.F4(*iter);
    }
    return result;
}

Set Set::F13(const Set &other) const
{
    Set result;
    for (auto iter = _list.begin(); iter != _list.end(); iter++)
    {
        if (!other.F3(*iter))
            result.F4(*iter);
    }
    return result;
}

Set Set::F14(const Set &other) const
{
    Set unific = F11(other);
    Set intersec = F12(other);
    return unific.F13(intersec);
}
