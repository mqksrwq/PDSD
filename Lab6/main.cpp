#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>
#include <list>
#include <random>
#include <set>
#include <string>
#include <unordered_set>
#include <vector>

#include "Table.h"

namespace lab1
{
#include "../Lab1-2/Node.h"
#include "../Lab1-2/Node.cpp"
}

namespace lab3
{
#include "../Lab3/MyList.h"
#include "../Lab3/MyList.cpp"
}

namespace lab4
{
#include "../Lab4/SetLab4_Boyarkin.h"
#include "../Lab4/SetLab4_Boyarkin.cpp"
}

namespace lab5
{
#include "../Lab5/SetLab5_Boyarkin.h"
#include "../Lab5/SetLab5_Boyarkin.cpp"
}

namespace
{
    volatile std::size_t g_sink = 0;

    class ValueGenerator
    {
    public:
        explicit ValueGenerator(int maxValue)
            : distribution_(0, maxValue),
              maxValue_(maxValue)
        {
        }

        std::vector<int> makeUnique(std::size_t count, const std::unordered_set<int> &forbidden = {})
        {
            std::unordered_set<int> used = forbidden;
            std::vector<int> result;
            result.reserve(count);

            while (result.size() < count)
            {
                const int value = distribution_(engine_);
                if (used.insert(value).second)
                {
                    result.push_back(value);
                }
            }

            return result;
        }

        int maxValue() const noexcept
        {
            return maxValue_;
        }

    private:
        std::mt19937 engine_{std::random_device{}()};
        std::uniform_int_distribution<int> distribution_;
        int maxValue_;
    };

    template<typename Func>
    double measureAverageMilliseconds(Func &&func)
    {
        using namespace std::chrono;

        std::size_t repetitions = 1;
        auto elapsed = nanoseconds::zero();

        while (true)
        {
            const auto start = steady_clock::now();
            for (std::size_t i = 0; i < repetitions; ++i)
            {
                func();
            }
            elapsed = duration_cast<nanoseconds>(steady_clock::now() - start);

            if (elapsed.count() >= 20'000'000 || repetitions >= 256)
            {
                break;
            }

            repetitions *= 2;
        }

        return static_cast<double>(elapsed.count()) / static_cast<double>(repetitions) / 1'000'000.0;
    }

    void benchmarkLab1(Table &table, const std::vector<int> &valuesA, const std::vector<int> &valuesB)
    {
        table.setValue(Table::ContainerType::SinglyLinkedList, Table::Operation::CreateSet, measureAverageMilliseconds(
                           [&]()
                           {
                               lab1::Node *created = lab1::F1();
                               for (const int value: valuesA)
                               {
                                   created = lab1::F4(created, value);
                               }
                               g_sink += static_cast<std::size_t>(lab1::F6(created));
                               lab1::F8(created);
                           }));

        lab1::Node *setA = lab1::F1();
        for (const int value: valuesA)
        {
            setA = lab1::F4(setA, value);
        }

        lab1::Node *setB = lab1::F1();
        for (const int value: valuesB)
        {
            setB = lab1::F4(setB, value);
        }

        table.setValue(Table::ContainerType::SinglyLinkedList, Table::Operation::Size, measureAverageMilliseconds([&]()
        {
            g_sink += static_cast<std::size_t>(lab1::F6(setA));
        }));

        table.setValue(Table::ContainerType::SinglyLinkedList, Table::Operation::SubsetAA, measureAverageMilliseconds(
                           [&]()
                           {
                               g_sink += static_cast<std::size_t>(lab1::F9(setA, setA));
                           }));

        table.setValue(Table::ContainerType::SinglyLinkedList, Table::Operation::SubsetBA, measureAverageMilliseconds(
                           [&]()
                           {
                               g_sink += static_cast<std::size_t>(lab1::F9(setB, setA));
                           }));

        table.setValue(Table::ContainerType::SinglyLinkedList, Table::Operation::EqualAA, measureAverageMilliseconds(
                           [&]()
                           {
                               g_sink += static_cast<std::size_t>(lab1::F10(setA, setA));
                           }));

        table.setValue(Table::ContainerType::SinglyLinkedList, Table::Operation::EqualBA, measureAverageMilliseconds(
                           [&]()
                           {
                               g_sink += static_cast<std::size_t>(lab1::F10(setB, setA));
                           }));

        table.setValue(Table::ContainerType::SinglyLinkedList, Table::Operation::Union, measureAverageMilliseconds([&]()
        {
            lab1::Node *result = lab1::F11(setA, setB);
            g_sink += static_cast<std::size_t>(lab1::F6(result));
            lab1::F8(result);
        }));

        table.setValue(Table::ContainerType::SinglyLinkedList, Table::Operation::Intersection,
                       measureAverageMilliseconds([&]()
                       {
                           lab1::Node *result = lab1::F12(setA, setB);
                           g_sink += static_cast<std::size_t>(lab1::F6(result));
                           lab1::F8(result);
                       }));

        table.setValue(Table::ContainerType::SinglyLinkedList, Table::Operation::DifferenceAB,
                       measureAverageMilliseconds([&]()
                       {
                           lab1::Node *result = lab1::F13(setA, setB);
                           g_sink += static_cast<std::size_t>(lab1::F6(result));
                           lab1::F8(result);
                       }));

        table.setValue(Table::ContainerType::SinglyLinkedList, Table::Operation::DifferenceBA,
                       measureAverageMilliseconds([&]()
                       {
                           lab1::Node *result = lab1::F13(setB, setA);
                           g_sink += static_cast<std::size_t>(lab1::F6(result));
                           lab1::F8(result);
                       }));

        table.setValue(Table::ContainerType::SinglyLinkedList, Table::Operation::SymmetricDifference,
                       measureAverageMilliseconds([&]()
                       {
                           lab1::Node *result = lab1::F14(setA, setB);
                           g_sink += static_cast<std::size_t>(lab1::F6(result));
                           lab1::F8(result);
                       }));

        lab1::F8(setA);
        lab1::F8(setB);
    }

    void benchmarkLab3(Table &table, const std::vector<int> &valuesA, const std::vector<int> &valuesB)
    {
        table.setValue(Table::ContainerType::CustomList, Table::Operation::CreateSet, measureAverageMilliseconds([&]()
        {
            lab3::MyList created;
            for (const int value: valuesA)
            {
                created.F4(value);
            }
            g_sink += static_cast<std::size_t>(created.F6());
        }));

        lab3::MyList setA;
        for (const int value: valuesA)
        {
            setA.F4(value);
        }

        lab3::MyList setB;
        for (const int value: valuesB)
        {
            setB.F4(value);
        }

        table.setValue(Table::ContainerType::CustomList, Table::Operation::Size, measureAverageMilliseconds([&]()
        {
            g_sink += static_cast<std::size_t>(setA.F6());
        }));

        table.setValue(Table::ContainerType::CustomList, Table::Operation::SubsetAA, measureAverageMilliseconds([&]()
        {
            g_sink += static_cast<std::size_t>(setA.F9(setA));
        }));

        table.setValue(Table::ContainerType::CustomList, Table::Operation::SubsetBA, measureAverageMilliseconds([&]()
        {
            g_sink += static_cast<std::size_t>(setA.F9(setB));
        }));

        table.setValue(Table::ContainerType::CustomList, Table::Operation::EqualAA, measureAverageMilliseconds([&]()
        {
            g_sink += static_cast<std::size_t>(setA.F10(setA));
        }));

        table.setValue(Table::ContainerType::CustomList, Table::Operation::EqualBA, measureAverageMilliseconds([&]()
        {
            g_sink += static_cast<std::size_t>(setB.F10(setA));
        }));

        table.setValue(Table::ContainerType::CustomList, Table::Operation::Union, measureAverageMilliseconds([&]()
        {
            lab3::MyList result = setA.F11(setB);
            g_sink += static_cast<std::size_t>(result.F6());
        }));

        table.setValue(Table::ContainerType::CustomList, Table::Operation::Intersection, measureAverageMilliseconds(
                           [&]()
                           {
                               lab3::MyList result = setA.F12(setB);
                               g_sink += static_cast<std::size_t>(result.F6());
                           }));

        table.setValue(Table::ContainerType::CustomList, Table::Operation::DifferenceAB, measureAverageMilliseconds(
                           [&]()
                           {
                               lab3::MyList result = setA.F13(setB);
                               g_sink += static_cast<std::size_t>(result.F6());
                           }));

        table.setValue(Table::ContainerType::CustomList, Table::Operation::DifferenceBA, measureAverageMilliseconds(
                           [&]()
                           {
                               lab3::MyList result = setB.F13(setA);
                               g_sink += static_cast<std::size_t>(result.F6());
                           }));

        table.setValue(Table::ContainerType::CustomList, Table::Operation::SymmetricDifference,
                       measureAverageMilliseconds([&]()
                       {
                           lab3::MyList result = setA.F14(setB);
                           g_sink += static_cast<std::size_t>(result.F6());
                       }));
    }

    void benchmarkLab4(Table &table, const std::vector<int> &valuesA, const std::vector<int> &valuesB)
    {
        table.setValue(Table::ContainerType::StdList, Table::Operation::CreateSet, measureAverageMilliseconds([&]()
        {
            lab4::Set created;
            for (const int value: valuesA)
            {
                created.F4(value);
            }
            g_sink += static_cast<std::size_t>(created.F6());
        }));

        lab4::Set setA;
        for (const int value: valuesA)
        {
            setA.F4(value);
        }

        lab4::Set setB;
        for (const int value: valuesB)
        {
            setB.F4(value);
        }

        table.setValue(Table::ContainerType::StdList, Table::Operation::Size, measureAverageMilliseconds([&]()
        {
            g_sink += static_cast<std::size_t>(setA.F6());
        }));

        table.setValue(Table::ContainerType::StdList, Table::Operation::SubsetAA, measureAverageMilliseconds([&]()
        {
            g_sink += static_cast<std::size_t>(setA.F9(setA));
        }));

        table.setValue(Table::ContainerType::StdList, Table::Operation::SubsetBA, measureAverageMilliseconds([&]()
        {
            g_sink += static_cast<std::size_t>(setA.F9(setB));
        }));

        table.setValue(Table::ContainerType::StdList, Table::Operation::EqualAA, measureAverageMilliseconds([&]()
        {
            g_sink += static_cast<std::size_t>(setA.F10(setA));
        }));

        table.setValue(Table::ContainerType::StdList, Table::Operation::EqualBA, measureAverageMilliseconds([&]()
        {
            g_sink += static_cast<std::size_t>(setB.F10(setA));
        }));

        table.setValue(Table::ContainerType::StdList, Table::Operation::Union, measureAverageMilliseconds([&]()
        {
            lab4::Set result = setA.F11(setB);
            g_sink += static_cast<std::size_t>(result.F6());
        }));

        table.setValue(Table::ContainerType::StdList, Table::Operation::Intersection, measureAverageMilliseconds([&]()
        {
            lab4::Set result = setA.F12(setB);
            g_sink += static_cast<std::size_t>(result.F6());
        }));

        table.setValue(Table::ContainerType::StdList, Table::Operation::DifferenceAB, measureAverageMilliseconds([&]()
        {
            lab4::Set result = setA.F13(setB);
            g_sink += static_cast<std::size_t>(result.F6());
        }));

        table.setValue(Table::ContainerType::StdList, Table::Operation::DifferenceBA, measureAverageMilliseconds([&]()
        {
            lab4::Set result = setB.F13(setA);
            g_sink += static_cast<std::size_t>(result.F6());
        }));

        table.setValue(Table::ContainerType::StdList, Table::Operation::SymmetricDifference, measureAverageMilliseconds(
                           [&]()
                           {
                               lab4::Set result = setA.F14(setB);
                               g_sink += static_cast<std::size_t>(result.F6());
                           }));
    }

    void benchmarkLab5(Table &table, const std::vector<int> &valuesA, const std::vector<int> &valuesB)
    {
        table.setValue(Table::ContainerType::StdSet, Table::Operation::CreateSet, measureAverageMilliseconds([&]()
        {
            lab5::Set created;
            for (const int value: valuesA)
            {
                created.F4(value);
            }
            g_sink += static_cast<std::size_t>(created.F6());
        }));

        lab5::Set setA;
        for (const int value: valuesA)
        {
            setA.F4(value);
        }

        lab5::Set setB;
        for (const int value: valuesB)
        {
            setB.F4(value);
        }

        table.setValue(Table::ContainerType::StdSet, Table::Operation::Size, measureAverageMilliseconds([&]()
        {
            g_sink += static_cast<std::size_t>(setA.F6());
        }));

        table.setValue(Table::ContainerType::StdSet, Table::Operation::SubsetAA, measureAverageMilliseconds([&]()
        {
            g_sink += static_cast<std::size_t>(setA.F9(setA));
        }));

        table.setValue(Table::ContainerType::StdSet, Table::Operation::SubsetBA, measureAverageMilliseconds([&]()
        {
            g_sink += static_cast<std::size_t>(setA.F9(setB));
        }));

        table.setValue(Table::ContainerType::StdSet, Table::Operation::EqualAA, measureAverageMilliseconds([&]()
        {
            g_sink += static_cast<std::size_t>(setA.F10(setA));
        }));

        table.setValue(Table::ContainerType::StdSet, Table::Operation::EqualBA, measureAverageMilliseconds([&]()
        {
            g_sink += static_cast<std::size_t>(setB.F10(setA));
        }));

        table.setValue(Table::ContainerType::StdSet, Table::Operation::Union, measureAverageMilliseconds([&]()
        {
            lab5::Set result = setA.F11(setB);
            g_sink += static_cast<std::size_t>(result.F6());
        }));

        table.setValue(Table::ContainerType::StdSet, Table::Operation::Intersection, measureAverageMilliseconds([&]()
        {
            lab5::Set result = setA.F12(setB);
            g_sink += static_cast<std::size_t>(result.F6());
        }));

        table.setValue(Table::ContainerType::StdSet, Table::Operation::DifferenceAB, measureAverageMilliseconds([&]()
        {
            lab5::Set result = setA.F13(setB);
            g_sink += static_cast<std::size_t>(result.F6());
        }));

        table.setValue(Table::ContainerType::StdSet, Table::Operation::DifferenceBA, measureAverageMilliseconds([&]()
        {
            lab5::Set result = setB.F13(setA);
            g_sink += static_cast<std::size_t>(result.F6());
        }));

        table.setValue(Table::ContainerType::StdSet, Table::Operation::SymmetricDifference, measureAverageMilliseconds(
                           [&]()
                           {
                               lab5::Set result = setA.F14(setB);
                               g_sink += static_cast<std::size_t>(result.F6());
                           }));
    }

    std::pair<std::vector<int>, std::vector<int> > makeInputSets(std::size_t count)
    {
        ValueGenerator generator(static_cast<int>(count * 10));

        auto valuesA = generator.makeUnique(count);
        std::unordered_set<int> used(valuesA.begin(), valuesA.end());

        std::vector<int> valuesB;
        valuesB.reserve(count);

        const std::size_t overlapCount = count / 2;
        valuesB.insert(valuesB.end(), valuesA.begin(), valuesA.begin() + static_cast<std::ptrdiff_t>(overlapCount));

        auto tail = generator.makeUnique(count - overlapCount, used);
        valuesB.insert(valuesB.end(), tail.begin(), tail.end());

        std::mt19937 engine(std::random_device{}());
        std::shuffle(valuesA.begin(), valuesA.end(), engine);
        std::shuffle(valuesB.begin(), valuesB.end(), engine);

        return {valuesA, valuesB};
    }

    std::size_t readElementCount()
    {
        std::size_t count = 0;
        while (true)
        {
            std::cout << "Введите N (100 <= N <= 10000): ";
            if ((std::cin >> count) && count >= 100 && count <= 10'000)
            {
                return count;
            }

            std::cout << "Некорректный ввод. Нужно целое число от 100 до 10000.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

int main()
{
    const std::size_t elementCount = readElementCount();
    const auto [valuesA, valuesB] = makeInputSets(elementCount);

    Table table(elementCount);

    benchmarkLab1(table, valuesA, valuesB);
    benchmarkLab3(table, valuesA, valuesB);
    benchmarkLab4(table, valuesA, valuesB);
    benchmarkLab5(table, valuesA, valuesB);

    table.print(std::cout);

    if (g_sink == std::numeric_limits<std::size_t>::max())
    {
        std::cerr << "ignore: " << g_sink << '\n';
    }

    return 0;
}
